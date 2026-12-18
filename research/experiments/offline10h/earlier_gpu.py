"""T57. CUDA worker with explicit context, compilation, copies, and outputs."""
from pathlib import Path
import sys,time
import numpy as np
from nv import Device,u64
def go(src,dest):
    with open(src,'rb') as fp:
        def take(k):return np.fromfile(fp,dtype='<i4',count=k)
        n,m,g,b,full=map(int,take(5))
        data,w,end,part=take(13*n),take(b*10),take(m+1),take(g+1)
        assert len(part)==g+1 and fp.read(1)==b''
    dev=Device()
    kernel,=dev.build(Path(__file__).with_name('earlier.cpp').read_text(),['evaluate'])
    v=list(map(dev.upload,[data,w,end,part]))
    out=np.empty((b,g,7),dtype=np.int32);log=np.empty((b,m if full else 0),dtype=np.int32)
    q=dev.buf(out.nbytes);z=dev.buf(log.nbytes) if full else u64(0)
    t=time.perf_counter()
    for h in range(0,b,256):
        dev.launch(kernel,(min(256,b-h),g,1),128,[*v,q,g,h,z])
        dev.sync()
    print('%.9f'%(time.perf_counter()-t))
    dev.download(q,out)
    if full:dev.download(z,log)
    dev.close()
    with open(dest,'wb') as fp:out.tofile(fp);log.tofile(fp)
if __name__=='__main__':go(sys.argv[1],sys.argv[2])
