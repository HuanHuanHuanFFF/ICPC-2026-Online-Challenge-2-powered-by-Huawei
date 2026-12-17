"""T278. Check the literal parameter order directly, independently of M's test driver."""
from lab import *
def check(n):
    fillers=list(range(n-8));items=dict(zip('abczxyef',[(1,1),(2501,4501),(1,5),(4,8),(2,14),(31,251),(4,32),(9,73)]))
    items.update((x,(1,9)) for x in fillers);ix={x:1<<i for i,x in enumerate(items)}
    def read0(word):
        p=list(word[:4])+fillers+list(word[4:]);assert len(set(p))==n
        assert 4<=1+p.index('x')<=n-2 and 1+p.index('f')>=n-1
        cost=0;a=1;prefix=[0]
        for x in p:
            u,v=items[x];cost+=u*a+v;a+=v;prefix.append(prefix[-1]|ix[x])
        return cost,prefix
    base,_=read0('baczxyef');bud=base-4;p,hist=read0('abcyxzef')
    fee,z=read0('azbxcyef')
    s=set(hist);cut=n-3
    l=max(i for i in range(cut) if z[i] in s);r=min(i for i in range(cut+1,n+1) if z[i] in s)
    lag=width=0
    for u in z:
        lag=0 if u in s else lag+1;width=max(width,lag)
    left=(4-l,24+fee-base);right=(4-(r-cut),20)
    pts=[(1,28),(3,16),(2,20)]
    covered=any(all(a<=b<=c for a,b,c in zip(left,y,right)) for y in pts)
    assert p==base-1136 and fee==bud and width==n-4 and left==right==(3,20) and not covered
    return dict(n=n,base=base,P=p,cap=bud,fee=fee,width=width,cut=cut,before=l,after=r,covered=int(covered))
if __name__=='__main__':
    w=[check(n) for n in range(8,501)]
    print(len(w),w[0],w[-1])
    write(HERE/'evidence/m21-witness.csv',w)
