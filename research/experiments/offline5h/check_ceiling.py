"""Check the submitted price vectors as inequalities, without the C++ Hungarian solver.
All costs and thresholds in the validity test use exact integers.
"""
from ceiling import *
from affine import tighten
def check(r,prices,ref):
    z,h=readcase(ref['case'])
    n=z.n
    assert h==r['input_sha']==ref['input_sha'] and n==int(r['n']) and z.B==int(r['B'])
    seq=np.array(ref['order'])-1
    val=bench.inspect(z,' '.join(map(str,seq+1)))
    assert val['status']=='ok' and abs(val['score']-float(r['reference']))<1e-8
    Q=int(z.Q);D=int(Q+z.s[seq[:-1],seq[1:]].sum())
    assert D==int(r['D']) and Q==int(r['Q']) and D>0 and int(r['C'])==val['cost']
    assert int(r['E'])==int(z.r[seq[:-1],seq[1:]].sum())
    B=int(z.B)
    pred,l0,r0=tighten(z)
    l=np.asarray(l0)+1;right=np.asarray(r0)+1
    forced=right[:,None]<=l[None,:];np.fill_diagonal(forced,False)
    for i,S in enumerate(pred):
        for j in S:forced[j,i]=True
    assert not np.any(forced&forced.T)
    # Actual directed cost is the forced direction or the cheaper orientation plus a nonnegative excess.
    A=z.o.astype(np.int64)[:,None]*z.p.astype(np.int64)[None,:]
    fixed=np.where(forced,A,np.where(forced.T,A.T,np.minimum(A,A.T)))
    base=int(z.L)*int(z.p.sum())+int(z.o@z.q)+int(np.triu(fixed,1).sum())
    assert base==int(r['base'])
    debt=np.maximum(0,A-fixed)
    np.fill_diagonal(debt,0)
    P=np.array(prices,dtype=np.int64).reshape((n+1,3))
    assert np.max(abs(P))<10**14 and P[0,2]==0
    u,v,s=P.T
    assert int(u.sum()+v.sum())==int(r['strong'])
    active=0;tests=0
    def scale(a):return int(a)*Z//(4*B)
    for x in range(n):
        if l[x]==1 and not forced[:,x].any():
            assert u[0]+v[x+1]<=scale(debt[x].sum())-s[x+1]
        if right[x]==n and not forced[x,:].any():
            assert u[x+1]+v[0]<=scale(debt[:,x].sum())+n*s[x+1]
    # First reject reverse and impossible arcs and certify every cut whose
    # nonnegative charge may be dropped entirely, including all possible ranks.
    raw=z.r.astype(np.int64)*(Z//500000)-((z.s.astype(np.int64)*Z+D-1)//D)
    slope=s[1:,None]-s[None,1:]
    L=np.maximum(l[:,None],l[None,:]-1);R=np.minimum(right[:,None],right[None,:]-1)
    rhs=u[1:,None]+v[None,1:]-raw+s[None,1:]
    candidate=(rhs>slope*np.where(slope>=0,L,R))&(L<=R)&~forced.T
    np.fill_diagonal(candidate,False)
    xs,ys=np.where(candidate)
    for t in range(0,len(xs),300):
        x=xs[t:t+300];y=ys[t:t+300];k=len(x)
        before=forced.T[x]|forced.T[y];after=forced[x]|forced[y]
        index=np.arange(k)
        before[index,x]=before[index,y]=after[index,x]=after[index,y]=False
        movable=~(before|after);movable[index,x]=movable[index,y]=False
        prefix=before.sum(axis=1);free=movable.sum(axis=1)
        first=np.maximum.reduce([L[x,y],prefix+1,(before*l).max(axis=1)+1])
        last=np.minimum.reduce([R[x,y],prefix+free+1,np.where(after,right,n+2).min(axis=1)-2])
        use=~(before&after).any(axis=1)&(last>=first)
        loc=np.flatnonzero(use)
        if not len(loc):continue
        # Rather than enumerate t, include all flexible jobs with nonpositive
        # incremental charge after the price shift and clamp the resulting rank.
        left=debt.T[x]+debt.T[y];other=debt[x]+debt[y]
        fee=2*debt[x,y]+(left*before).sum(axis=1)+(other*(after|movable)).sum(axis=1)
        difference=left-other
        pivot=np.array([(-int(slope[i,j])*4*B)//Z for i,j in zip(x,y)],dtype=np.int64)
        take=((difference<=pivot[:,None])&movable).sum(axis=1)
        t_star=np.maximum(first,np.minimum(last,1+prefix+take))
        need=t_star-1-prefix
        sorted_cost=np.sort(np.where(movable,difference,10**15),axis=1)
        for j0 in loc:
            i=int(x[j0]);j=int(y[j0]);m=int(need[j0]);assert 0<=m<=free[j0]
            full=int(fee[j0])+int(sorted_cost[j0,:m].sum())
            assert full>=0
            z0=scale(full)+int(t_star[j0])*int(slope[i,j])
            assert z0>=int(rhs[i,j]),(r['case'],i,j,t_star[j0],z0,int(rhs[i,j]))
        active+=len(loc);tests+=int((last-first+1)[loc].sum())
    upper=boundval(Q,n,D,B,base,int(r['strong']))
    assert abs(upper-float(r['strong_ceiling']))<1e-8
    return dict(case=r['case'],priced_arcs=active,ranks=tests,upper=upper,gap=upper-val['score'])
def verify(cache=False,save=False):
    refs={r['case']:r for r in ref_rows()}
    if cache:
        rows=[json.loads(p.read_text())for p in sorted(CERTDIR.glob('*.json'))]
        certs={r['case']:sum(r['duals'],[])for r in rows}
    else:
        rows=list(csv.DictReader((DEST/'gaps.csv').open()))
        certs={}
        for line in (DEST/'prices.txt').read_text().splitlines():
            k,*v=line.split();certs[k]=list(map(int,v))
        assert len(rows)==len(certs)==len(refs)==64
    out=[]
    for r in rows:
        t=check(r,certs[r['case']],refs[r['case']]);out.append(t)
        if len(out)%8==0:print('checked',len(out),t,flush=True)
    print('total',len(out),sum(t['priced_arcs']for t in out),sum(t['ranks']for t in out),flush=True)
    if save:
        assert len(out)==64
        table(DEST/'verified.csv',out)
if __name__=='__main__':
    p=argparse.ArgumentParser();p.add_argument('--cache',action='store_true');p.add_argument('--save',action='store_true')
    o=p.parse_args();verify(o.cache,o.save)
