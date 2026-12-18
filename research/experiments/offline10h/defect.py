"""Verify rank-defect certificates on small instances by integer cycle augmentation and brute force."""
from lab import *
def dual(n,lo,hi,edges,arcs):
    """Unbounded hard arcs are represented by None. Labels satisfy t[v]>=t[u]+d."""
    m=n+2
    hard=[(0,i+1,lo[i]) for i in range(n)]+[(i+1,0,-hi[i]) for i in range(n)]
    hard+=[(u,v,1) for u,v in edges]+[(0,n+1,n+1),(n+1,0,-n-1)]
    ee=hard+[(u,v,1) for u,v in arcs]
    k=len(hard)
    f=[0]*len(ee)
    z=0
    while True:
        a=[0]*m;pred=[None]*m
        for _ in range(m):
            u=-1
            for i,(x,y,w) in enumerate(ee):
                if (i<k or not f[i]) and a[x]+w>a[y]:
                    a[y]=a[x]+w;pred[y]=(i,1,x);u=y
                if f[i] and a[y]-w>a[x]:
                    a[x]=a[y]-w;pred[x]=(i,-1,y);u=x
            if u<0:break
        if u<0:
            t=[x-a[0] for x in a]
            assert all(t[v]>=t[u]+d for u,v,d in hard)
            assert all(0<=f[i] and (i<k or f[i]<=1) for i in range(len(ee)))
            balance=[0]*m
            for j,(x,y,w) in enumerate(ee):balance[x]+=f[j];balance[y]-=f[j]
            assert not any(balance)
            assert z==sum(f[i]*e[2] for i,e in enumerate(ee))==loss(arcs,t)
            return z,t
        for _ in range(m):u=pred[u][2]
        x=u;gain=0
        while True:
            i,r,x=pred[x];gain+=r*ee[i][2];f[i]+=r
            if x==u:break
        assert gain>0
        z+=gain
def loss(arcs,t):return sum(max(0,1+t[u]-t[v]) for u,v in arcs)
def test():
    rand=random.Random(397051)
    rows=[]
    for n in [2,3,4,5,6]:
        for trial in range(8 if n<=5 else 5):
            lo=[rand.randint(1,i) for i in range(1,n+1)]
            hi=[rand.randint(i,n) for i in range(1,n+1)]
            edges=[(i,j) for i in range(1,n) for j in range(i+1,n+1) if rand.random()<.21]
            if trial==0:lo=[1]*n;hi=[n]*n;edges=[]
            slots=[(0,*t,n+1) for t in itertools.product(*(range(i,j+1) for i,j in zip(lo,hi))) if all(t[u-1]<t[v-1] for u,v in edges)]
            ts=np.array(slots,dtype=np.int16)
            p=np.array([0]+[rand.randint(1,14) for _ in lo]+[0])
            o=np.array([0]+[rand.randrange(46) for _ in lo]+[0])
            total=cycles=legal=rank1=checked=0
            for nxt in itertools.permutations(range(1,n+2)):
                if any(i==v for i,v in enumerate(nxt)):continue
                arcs=list(enumerate(nxt));total+=1
                u=0;path=[]
                while nxt[u]!=n+1:u=nxt[u];path.append(u)
                extra=sorted(set(range(1,n+1))-set(path))
                cycles+=bool(extra)
                z,t=dual(n,lo,hi,edges,arcs)
                assert len(extra)<=z
                pos={v:i for i,v in enumerate(path,1)}
                ok=not extra and all(lo[i-1]<=pos[i]<=hi[i-1] for i in path) and all(pos[i]<pos[j] for i,j in edges)
                assert ok==(z==0)
                legal+=ok;rank1+=z==1
                assert max(abs(sum(t[i]<=j for i in range(1,n+1))-j) for j in range(n+1))<=z
                assert all(i-z+len(extra)<=t[v]<=i+z for i,v in enumerate(path,1))
                # Brute search of all (also repeated) labels on every n<=5, then one in 13 for n=6.
                if n<=5 or total%13==1:
                    tmp=ts[:,:-1]-ts[:,nxt]+1
                    assert np.maximum(tmp,0).sum(axis=1).min()==z
                    checked+=1
                # The weighted axis certificate. Shift the whole missing mass before the served chain.
                P=int(p.sum());cost=sum(int(o[x]*p[y]) for a,x in enumerate(path) for y in path[a+1:])
                mass=sum(int(p[x]) for x in extra)
                t=[P]*(n+2);t[0]=0;s=mass
                for v in path:s+=int(p[v]);t[v]=s
                val=sum(int(o[i])*(P-t[i]) for i in range(1,n+1))
                r=sum(max(0,t[i]+int(p[j])-t[j]) for i,j in arcs)
                assert r==mass and val==cost
            rows.append(dict(n=n,trial=trial,arcs=len(edges),labels=len(slots),assignments=total,disconnected=cycles,feasible=legal,one=rank1,brute=checked))
    write(HERE/'evidence'/'defect.csv',rows)
    print({k:sum(r[k] for r in rows) for k in rows[0]})
if __name__=='__main__':test()
