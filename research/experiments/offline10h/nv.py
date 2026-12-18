"""Local offline numerical kernels through the installed Windows toolkit. No package install."""
import os,ctypes as c
from pathlib import Path
u64=c.c_uint64
P=c.c_void_p
i32=c.c_int
def check(code):
    if code:raise RuntimeError(f'CUDA result {code}')
class Device:
    def __init__(self):
        self.bin=Path(os.environ['CUDA_PATH'])/'bin'
        self.dir=os.add_dll_directory(str(self.bin))
        self.nv=c.WinDLL(str(next(p for p in self.bin.glob('nvrtc64_*.dll') if not '.alt.' in str(p))))
        self.cu=c.WinDLL('nvcuda.dll')
        self.allocs=[];self.mod=[];d=i32()
        check(self.cu.cuInit(0));check(self.cu.cuDeviceGet(c.byref(d),0))
        self.d=d;self.ctx=P()
        check(self.cu.cuDevicePrimaryCtxRetain(c.byref(self.ctx),d))
        check(self.cu.cuCtxSetCurrent(self.ctx))
        a=i32();b=i32()
        check(self.cu.cuDeviceComputeCapability(c.byref(a),c.byref(b),d))
        self.arch=str(a.value)+str(b.value)
    def build(self,src,names,opts=()):
        h=P()
        check(self.nv.nvrtcCreateProgram(c.byref(h),src.encode(),b'offline.cu',0,None,None))
        options=[f'--gpu-architecture=sm_{self.arch}'.encode(),b'--std=c++17',*opts]
        try:
            a=self.nv.nvrtcCompileProgram(h,len(options),(c.c_char_p*len(options))(*options))
            n=c.c_size_t()
            if a:
                check(self.nv.nvrtcGetProgramLogSize(h,c.byref(n)))
                log=c.create_string_buffer(n.value);self.nv.nvrtcGetProgramLog(h,log)
                raise RuntimeError(log.value.decode(errors='replace'))
            check(self.nv.nvrtcGetCUBINSize(h,c.byref(n)))
            buf=c.create_string_buffer(n.value)
            check(self.nv.nvrtcGetCUBIN(h,buf))
            mod=P();check(self.cu.cuModuleLoadData(c.byref(mod),buf));self.mod.append(mod)
            functions=[]
            for name in names:
                f=P();check(self.cu.cuModuleGetFunction(c.byref(f),mod,name.encode()))
                functions.append(f)
            return functions
        finally:self.nv.nvrtcDestroyProgram(c.byref(h))
    def buf(self,n):
        v=u64();check(self.cu.cuMemAlloc_v2(c.byref(v),u64(n)));self.allocs.append(v)
        return v
    def upload(self,a,v=None):
        assert a.flags['C_CONTIGUOUS']
        if v is None:v=self.buf(a.nbytes)
        check(self.cu.cuMemcpyHtoD_v2(v,P(a.ctypes.data),u64(a.nbytes)))
        return v
    def download(self,v,a):
        assert a.flags['C_CONTIGUOUS']
        check(self.cu.cuMemcpyDtoH_v2(P(a.ctypes.data),v,u64(a.nbytes)))
    def launch(self,f,blocks,threads,items,sh=0):
        args=[i32(x) if type(x)==int else x for x in items]
        pointers=(P*len(items))(*[c.addressof(x) for x in args])
        if type(blocks)==int:blocks=(blocks,1,1)
        if type(threads)==int:threads=(threads,1,1)
        check(self.cu.cuLaunchKernel(f,*blocks,*threads,sh,None,pointers,None))
    def sync(self):check(self.cu.cuCtxSynchronize())
    def close(self):
        for x in self.allocs:check(self.cu.cuMemFree_v2(x))
        for m in self.mod:check(self.cu.cuModuleUnload(m))
        check(self.cu.cuDevicePrimaryCtxRelease_v2(self.d))
        self.allocs.clear();self.mod.clear();self.dir.close()
