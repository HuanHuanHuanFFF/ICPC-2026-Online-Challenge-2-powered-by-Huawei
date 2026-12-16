"""Search a two-permutation obstruction to monotone rank prices. All tasks have p=q=1."""
import itertools,random,argparse
import os
os.environ['OPENBLAS_NUM_THREADS']='1'
import numpy as np
def search(lim):
    r=random.Random(39133)
    for n in [4,5,6,7,8]:
        perm=np.array(list(itertools.permutations(range(n))),dtype=np.int16)
        for case in range(lim):
            w=np.array([(r.randrange(i+1),r.randrange(i,n)) for i in range(n)])
            if any(x==y for x,y in w):continue
            if case%3==0:w[:]=[0,n-1]
            a,b=[],[]
            for i in range(n):
                for j in range(i+1,n):
                    if r.random()<.22:a.append(i);b.append(j)
            if not a:continue
            p=perm[((perm>=w[:,0])&(perm<=w[:,1])).all(1)]
            h=p[(p[:,a]<p[:,b]).all(1)]
            if len(h)<3 or (h.max(0)==h.min(0)).any():continue
            ok=np.zeros((n,n),bool);ok[np.arange(n),h]=1
            v=p[ok[np.arange(n),p].all(1)]
            x,y=np.where((h[:,:,None]<h[:,None,:]).all(0))
            invalid=v[~(v[:,x]<v[:,y]).all(1)]
            if not len(invalid):continue
            for _ in range(6):
                o=np.array([r.randrange(12) for i in range(n)],dtype=np.int16)
                best=np.max(h@o);bad=invalid[(invalid@o)>best]
                if not len(bad):continue
                for z in bad[:min(32,len(bad))]:
                    alt=v[v@o>2*best-z@o]
                    u=alt[(np.minimum(alt[:,x],z[x])<np.minimum(alt[:,y],z[y])).all(1)&
                          (np.maximum(alt[:,x],z[x])<np.maximum(alt[:,y],z[y])).all(1)]
                    if not len(u):continue
                    print('size',n,'case',case,'windows',w.tolist(),'arcs',list(zip(a,b)),'O',o.tolist())
                    print('orders',z.tolist(),u[0].tolist(),'true-best',best,'witness',h[np.argmax(h@o)].tolist())
                    return
        print('none',n,lim,flush=True)
if __name__=='__main__':
    p=argparse.ArgumentParser();p.add_argument('--search',type=int,default=1000)
    opt=p.parse_args();search(opt.search)
