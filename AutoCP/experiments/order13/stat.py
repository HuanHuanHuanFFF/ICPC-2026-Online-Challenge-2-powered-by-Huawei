import os
os.environ["OPENBLAS_NUM_THREADS"]="1"
os.environ["OMP_NUM_THREADS"]="1"
import numpy as np
from pathlib import Path
from sys import argv
base=Path("build/cf2291")
def read(f):
    with f.open() as g:
        n,i,b=map(int,g.readline().split())
        a=np.loadtxt(g,max_rows=n)
        q,l,w,v=a.T
        G=np.loadtxt(g,max_rows=n)
        R=np.loadtxt(g,max_rows=n)
        m=int(g.readline())
        E=np.loadtxt(g,dtype=int,max_rows=m,ndmin=2)-1 if m else np.empty((0,2),int)
        L,U=np.loadtxt(g,dtype=int).T-1
    return n,i,b,q,l,w,v,G,R,E,L,U
def report(f):
    n,i,b,q,l,w,v,G,R,E,L,U=read(f)
    S=l/w
    P=np.outer(l,w)/b
    fix=(i*w.sum()+l@v)/b
    T=np.triu(P,1)
    C=np.minimum(P,P.T)
    prec=np.zeros((n,n),bool)
    prec[tuple(E.T)]=1
    prec|=U[:,None]<L
    for x in range(n):prec[prec[:,x],:]|=prec[x,:]
    H=np.minimum(P-P.T,0)
    gain=G/(q.sum()+95*(n-1))-.002*R
    mask=~(prec.T|np.eye(n,dtype=bool)|(U[None,:]<=L[:,None])|(L[None,:]>U[:,None]+1))
    gain[~mask]=-np.inf
    H=1000*(np.minimum(P,P.T)+np.maximum(0,P-P.T)*prec)
    def cost(ids):return fix+np.triu(P[ids][:,ids],1).sum()
    sid=S.argsort()
    orig=np.arange(n)
    print(f.stem,'n',n,'m',len(E),'prec %.3f'% (prec.mean()*2),'range',round(np.mean(U-L)),'idfeas',bool((L<=orig).all() and (U>=orig).all() and np.triu(prec).sum()==prec.sum()))
    print('cost random/id/lb/lb-pre/const %.4f %.4f %.4f %.4f %.4f'%(fix+(P.sum()-P.trace())*.5,cost(orig),cost(sid),cost(sid)+np.maximum(0,P-P.T)[prec].sum(),fix))
    ids=gain.argmax(axis=1); valid=gain.max(axis=1)>-np.inf
    g=G[orig,ids][valid]; r=R[orig,ids][valid]
    print('G,R mean/std %.2f %.2f %.3f %.3f top %.3f %.4f %.4f abs S %.3f id %.3f'%(G.mean(),G.std(),R.mean(),R.std(),g.mean(),r.mean(),.002*r.sum(),np.mean(abs(sid.argsort()-sid.argsort()[ids]))/n,np.mean(abs(orig-ids))/n))
    for tag in argv[1:]:
        a=(base/'order13'/tag/(f.stem+'.out'))
        if not a.is_file():continue
        sol=np.loadtxt(a,dtype=int).flatten()-1
        gs=G[sol[:-1],sol[1:]].sum();rs=R[sol[:-1],sol[1:]].sum()
        cs=cost(sol)
        pts=100*(q.sum()+gs)/(q.sum()+100*(n-1))*np.exp(-cs-.002*rs)
        print(tag,"%.6f C %.5f lossG %.4f lossR %.4f distS %.4f"%(pts,cs,-np.log((q.sum()+gs)/(q.sum()+100*(n-1))),.002*rs,np.mean(abs(sid.argsort()[sol]-orig))/n))
if __name__=='__main__':
    for f in sorted(base.glob("bench0-*.in")):report(f)
