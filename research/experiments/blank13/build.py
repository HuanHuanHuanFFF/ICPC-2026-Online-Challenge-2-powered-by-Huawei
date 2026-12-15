import ctypes as c,ctypes.wintypes as w,os,subprocess as sp,sys,pathlib as p
root=p.Path("build/cf2291/blank13")
os.environ["TMP"]=os.environ["TEMP"]=os.environ["TMPDIR"]=str(root.absolute())
lib=c.WinDLL("kernel32",use_last_error=True)
sz=c.c_size_t
class Job(c.Structure):
    _fields_=[("p",c.c_longlong),("j",c.c_longlong),("flags",w.DWORD),("min",sz),("max",sz),("act",w.DWORD),("aff",sz),("pr",w.DWORD),("sc",w.DWORD),("io",c.c_ulonglong*6),("pm",sz),("jm",sz),("peak",sz),("all",sz)]
lib.CreateJobObjectW.restype=w.HANDLE
lib.GetCurrentProcess.restype=w.HANDLE
lib.AssignProcessToJobObject.argtypes=[w.HANDLE,w.HANDLE]
lib.SetInformationJobObject.argtypes=[w.HANDLE,c.c_int,c.c_void_p,w.DWORD]
lib.QueryInformationJobObject.argtypes=[w.HANDLE,c.c_int,c.c_void_p,w.DWORD,c.c_void_p]
job=lib.CreateJobObjectW(None,None)
data=Job(flags=0x200|0x100|0x10,aff=1<<(int(os.environ.get("B13_CPU","0"))),pm=256<<20,jm=256<<20)
if not lib.SetInformationJobObject(job,9,c.byref(data),c.sizeof(data)):raise c.WinError(c.get_last_error())
if not lib.AssignProcessToJobObject(job,lib.GetCurrentProcess()):raise c.WinError(c.get_last_error())
src,exe=sys.argv[1:3]
path=(root if src=="standalone" else p.Path("research/experiments/blank13"))/(src+".cpp")
args=["g++","-std=c++23","-O3","--param=ggc-min-expand=15","--param=ggc-min-heapsize=16384",*sys.argv[3:],str(path),"-o",str(root/(exe+".exe"))]
sp.run(args,check=True)
lib.QueryInformationJobObject(job,9,c.byref(data),c.sizeof(data),None)
print("Job peak:",data.all//1024,"KiB",flush=True)
