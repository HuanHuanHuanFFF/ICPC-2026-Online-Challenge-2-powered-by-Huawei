"""Process boundary used in T03 includes imports, context, NVRTC, transfers and wait."""
import sys
import time
import numpy as np
from nv import Device,u64
def compute(name,out,rep):
    from pathlib import Path
    with open(name,'rb') as file:
        def take(n):return np.fromfile(file,'<i4',int(n))
        n,d,groups,r,full=map(int,take(5))
        f,y,end,pol=take(n*d),take(n),take(groups+1),take(6*r)
        assert len(pol)==6*r
    ctx=Device()
    kernel,=ctx.build(Path(__file__).with_name('policy.cpp').read_text(),['score'])
    score=np.empty(r*groups*3,dtype=np.int32)
    flags=np.empty(r*n if full else 0,dtype=np.int32)
    vf,vy,ve,vp=map(ctx.upload,[f,y,end,pol])
    so=ctx.buf(score.nbytes);fg=ctx.buf(flags.nbytes) if full else u64(0)
    t=time.perf_counter()
    for _ in range(rep):
        for i in range(0,r,4096):
            ctx.launch(kernel,(min(r-i,4096),groups,1),128,[vf,vy,ve,vp,so,n,groups,i,fg])
            ctx.sync()
        t1=time.perf_counter();print('%.7f'%(t1-t));t=t1
    ctx.download(so,score)
    if full:ctx.download(fg,flags)
    with open(out,'wb') as file:score.tofile(file);flags.tofile(file)
    ctx.close()
if __name__=='__main__':compute(*sys.argv[1:3],int(sys.argv[3]))
