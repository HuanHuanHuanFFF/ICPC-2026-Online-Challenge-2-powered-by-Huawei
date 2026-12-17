"""T51. Integer validation of the sorted-gap formula and joint charging.
Uses an LCM scaling so every adjusted pair and every comparison is integral.
"""
from shoulder import batch
from lab import HERE, write, math, np, itertools
def losses(w,q):
    a=q[:,None]*w[None,:]-w[:,None]*q[None,:]
    d=np.maximum(0,a);n=len(w);x=np.zeros_like(a)
    for i in range(n):
        for j in range(n):
            l,h=(i,j) if a[i,j]<=0 else (j,i)
            x[i,j]=np.minimum(d[:,l],d[h,:]).sum()
    return d,x
def fast(w,q):
    n=len(w)
    by=sorted(range(n),key=lambda j:sum(int(q[i])*int(w[j])<int(q[j])*int(w[i]) for i in range(n)))
    q1=np.r_[0,np.cumsum(q[by])].astype(np.int64)
    w1=np.r_[0,np.cumsum(w[by])].astype(np.int64)
    L=np.zeros((n,n),dtype=np.int64)
    for a,i in enumerate(by):
        for b in range(a+1,n):
            j=by[b];l=a;r=b
            while r-l>1:
                k=(l+r)//2;t=by[k]
                if int(q[t])*int(w[i]+w[j])<=int(w[t])*int(q[i]+q[j]):l=k
                else:r=k
            L[i,j]=L[j,i]=(w[i]*(q1[l+1]-q1[a+1])-q[i]*(w1[l+1]-w1[a+1])+
                         q[j]*(w1[b+1]-w1[l+1])-w[j]*(q1[b+1]-q1[l+1]))
    return L
def micro():
    rng=np.random.default_rng(4158627)
    inputs=[]
    for n in range(2,9):
        for i in range(18):
            p=rng.integers(1,6,n);o=rng.integers(0,16,n)
            if i==0:o=p*3
            arcs=np.argwhere(np.triu(rng.random((n,n))<(.082*(i%7)),1))
            inputs.append((p,o,arcs))
    out,t=batch(inputs,'rankloss',0)
    result=[]
    for ix,((p,o,arcs),(v,g,delta,price)) in enumerate(zip(inputs,out,strict=True)):
        n=len(o);perms=np.array(list(itertools.permutations(range(n))),dtype=np.int32)
        s=perms.argsort(axis=1);valid=np.ones(len(s),dtype=bool)
        for i,j in arcs:valid&=s[:,i]<s[:,j]
        z=perms[valid]
        cost=2*((np.cumsum(o[z],axis=1)-o[z])*p[z]).sum(axis=1)+v['diag']-v['root']
        for k in [0,1]:
            w=o+5*p if k else p
            den=[int(w[g==j].sum()) for j in range(v['groups'])]
            vol=[int(o[g==j].sum()) for j in range(v['groups'])]
            h=math.lcm(*den);mult=5 if k else 1
            assert 10*10**5*h<2**63
            q=np.array([int(w[i])*vol[j]*(h//den[j]) for i,j in enumerate(g)],np.int64)
            d,x=losses(w,q)
            assert np.array_equal(fast(w,q),x)
            total=(d[z[:,:,None],z[:,None,:]]*np.triu(np.ones((n,n),np.int64),1)).sum((1,2))
            direct=d[z[:,:-1],z[:,1:]].sum(1);gap=x[z[:,:-1],z[:,1:]].sum(1)
            adj=2*direct+gap
            assert np.all(4*total>=adj) and np.all(cost*mult*h>=2*total)
            # Exhaustively force every possible ordered pair in the relaxation.
            all_inv=(d[perms[:,:,None],perms[:,None,:]]*np.triu(np.ones((n,n),np.int64),1)).sum((1,2))
            exact=np.full((n,n),2**62,dtype=np.int64)
            np.minimum.at(exact,(perms[:,:-1],perms[:,1:]),all_inv[:,None])
            np.fill_diagonal(exact,0);assert np.array_equal(exact,d+x)
            result.append(dict(id=ix,n=n,kind=k,scale=h,groups=len(den),orders=len(z),pairs=n*(n-1),candidates=len(perms),
                     strict=int(np.sum(cost*mult*h>2*total)),over3=int(np.sum(direct+gap>3*total)),tight=int(np.sum((adj==4*total)&(adj>0))),
                     max_ratio=float(np.max(adj/np.maximum(1,total)))))
    write(HERE/'evidence/t51-micro.csv',result)
    print(len(result),sum(x['orders'] for x in result),sum(x['pairs'] for x in result),sum(x['candidates'] for x in result))
def examples():
    rows=[]
    for k in [1,2,3,5,10,50,100,111,1000,100000]:
        w=np.array([k+1,k,1,1,k,k+1],dtype=np.int64)
        rate=np.array([0,2*k+1,k,3*k+1,2*k,4*k+1],dtype=np.int64)
        q=w*rate;d,x=losses(w,q)
        cost=np.triu(d,1).sum();a=np.diag(d,1).sum();b=np.diag(x,1).sum()
        assert cost==3*k*k+2*k and a==2*k*k+2*k and a+b==10*k*k+4*k
        rows.append(dict(k=k,within=int(w.max()<=10000 and q.max()<=50000),regret=cost,direct=a,gap=b,unscaled=(a+b)/cost,enhanced=(2*a+b)/cost))
    write(HERE/'evidence/t51-counter.csv',rows)
    print(rows[-3:])
if __name__=='__main__':examples();micro()
