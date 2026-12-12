import os
os.environ['OMP_NUM_THREADS']=os.environ['OPENBLAS_NUM_THREADS']='1'
import numpy as np
from sys import argv
from pathlib import Path
from collections import defaultdict
from run import out,base
def assess(f,tags):
    with f.open() as g:
        n,i,b=map(int,g.readline().split())
        q,l,w,v=np.loadtxt(g,max_rows=n).T
        G=np.loadtxt(g,max_rows=n);R=np.loadtxt(g,max_rows=n)
        m=int(g.readline())
        E=np.loadtxt(g,dtype=int,max_rows=m,ndmin=2)-1 if m else np.empty((0,2),int)
        L,U=np.loadtxt(g,dtype=int).T-1
    result={}
    for t in tags:
        p=out/t/(f.stem+'.out')
        if not p.is_file():continue
        a=np.loadtxt(p,dtype=int).reshape(-1)-1
        assert len(a)==n and np.array_equal(np.sort(a),np.arange(n)),p
        pos=np.argsort(a)
        assert np.all((L<=pos)&(pos<=U)) and np.all(pos[E[:,0]]<pos[E[:,1]]),p
        c=i*w.sum()+v@l+np.cumsum(l[a])[:-1]@w[a[1:]]
        assert c<=b,p
        g=G[a[:-1],a[1:]].sum();r=R[a[:-1],a[1:]].sum()
        s=100*(q.sum()+g)/(q.sum()+100*(n-1))*np.exp(-c/b-.002*r)
        result[t]=s,c/b,g/(n-1),r/(n-1)
    return result
if __name__=='__main__':
    tags=argv[1:]
    A=defaultdict(list)
    print('%-15s %10s %7s %7s %7s'%('name',tags[0],'cost','gain','risk'),*['%10s'%t for t in tags[1:]])
    for f in sorted(base.glob('bench[01]-*.in')):
        d=assess(f,tags)
        if tags[0] not in d:continue
        top=d[tags[0]]
        V=[]
        for t in tags[1:]:
            if t in d:
                z=d[t][0]-top[0]
                A[t].append(z);V.append('%+10.5f'%z)
            else:V.append(' '*10)
        print('%-15s %10.5f %7.4f %7.3f %7.4f'%((f.stem,)+top),*V)
    for t in tags[1:]:
        v=np.array(A[t]);print(t,len(v),np.sum(v>1e-8),np.sum(v< -1e-8),'sum %.5f mean %.5f sd %.5f'%(sum(v),np.mean(v),np.std(v)))
