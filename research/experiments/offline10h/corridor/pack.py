"""Local, hash-checked test inputs for the offline diagnostic only."""
from scan import *
def store(version,mode,only=None):
    d=out/(version+'-'+mode)
    d.mkdir(exist_ok=True)
    for case,z,a,arr,pts,cost,g,e in series(version,mode,only):
        # Int32 fields are written in little endian, independent of Python object alignment.
        with open(d/(case+'.bin'),'wb') as f:
            def emit(type,*v):
                for q in v:np.asarray(q,type).tofile(f)
            emit('<i4',z.n,z.Q)
            emit('<i8',z.B,z.o@z.q+z.p.sum()*z.L)
            emit('<i4',z.o,z.p,z.windows+1)
            emit('<i4',np.stack((z.s,z.r),axis=2))
            emit('<i4',len(z.edges),z.edges+1,len(arr))
            for i,v in enumerate(a):
                emit('<f8',arr['t'][i],pts[i])
                emit('<i8',cost[i]);emit('<i4',g[i],e[i])
                emit('<u2',v+1)
if __name__=='__main__':
    q=argparse.ArgumentParser()
    q.add_argument('--mode',default='after')
    q.add_argument('--version',default='AL262')
    args=q.parse_args()
    store(args.version,args.mode)
