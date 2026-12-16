from common import *
def labels(z):
    w=z.s-(z.Q+z.n*85000)*2.e-6*z.r
    np.fill_diagonal(w,np.nan)
    # Midpoint of observed range, applied to the combined payoff.
    a=(w>=(np.nanmax(w)+np.nanmin(w))/2)
    n=z.n
    tail=np.full(n,-1)
    head=np.full(n,-1)
    order=np.argsort(-a.sum(axis=1))
    j=0
    for v in order:
        if tail[v]>=0:continue
        row=a[v]
        overlap=(a&row).sum(axis=1)
        group=((tail<0)&(3*overlap>=a.sum(axis=1)+row.sum())&(overlap>1))
        if group.sum()<2 or j>=32:return None
        col=(a[group].sum(axis=0)*2>=group.sum())
        if (col&(head>=0)).any() or col.sum()<2:return None
        tail[group]=j;head[col]=j;j+=1
    if (head<0).any() or j<2:return None
    match=tail[:,None]==head[None,:]
    np.fill_diagonal(match,False)
    if (match!=a).sum()>.02*match.sum():return None
    return tail,head,w,match,a
def metrics(z,c):
    data=labels(z)
    if data is None:return dict(case=c,classes=0)
    t,h,w,match,a=data
    b=np.bincount(t)-np.bincount(h)
    return dict(case=c,classes=len(b),off=int((match!=a).sum()),mass=int(b.clip(0).sum()),spread=np.nanmean(w[match])-np.nanmean(w[~match]))
def measure(z,P):
    data=labels(z)
    if data is None:return {}
    t,h,w,match,a=data
    b=np.bincount(t)-np.bincount(h)
    v=np.sign(b)*.5
    x=t[P[:-1]];y=h[P[1:]]
    d=v[x]-v[y]
    miss=(x!=y)
    return dict(miss=int(miss.sum()),necessary=int((d==1).sum()),back=int((d<0).sum()),extra=float((miss-d).sum()))
if __name__=='__main__':
    rec=[]
    for c,z,P,R in inputs():
        m=metrics(z,c)
        if m['classes']:print(m,measure(z,P),measure(z,R))
        rec.append(m|{f'short_{k}':v for k,v in measure(z,P).items()}|{f'long_{k}':v for k,v in measure(z,R).items()})
    print(len(rec),sum(bool(r['classes']) for r in rec),time.process_time())
    writecsv(HERE/'palette.csv',rec)
