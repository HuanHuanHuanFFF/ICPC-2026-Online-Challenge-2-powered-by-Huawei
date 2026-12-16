"""T40. Decompose the change in true fees of consecutive archived records."""
from junction import *
def decompose(z,old,new):
    a=np.array(old)-1;b=np.array(new)-1
    n=z.n;f=np.argsort(a)[b]+1
    ids=np.r_[0,f];dest=np.r_[f-1,n].astype(int)
    p=z.p[a];o=z.o[a]
    PP=np.r_[0,p.cumsum()];OO=np.r_[0,o.cumsum()]
    # Traverse changed tails in the actual new physical order.
    keep=ids!=dest;u=ids[keep];v=dest[keep]
    dp=PP[v]-PP[u];do=OO[v]-OO[u]
    assert dp.sum()==do.sum()==0
    first=int(PP[u]@OO[v]-PP[v]@OO[u])
    second=int(dp.cumsum()@do-do.cumsum()@dp)
    d=int((z.o[b].cumsum()-z.o[b])@z.p[b]-(z.o[a].cumsum()-z.o[a])@z.p[a])
    assert first-second==2*d
    per=np.empty(n+1,np.int32);per[ids]=dest;used=set();sizes=[]
    for k in u:
        if k in used:continue
        t=k;s=0
        while t not in used:
            used.add(t);t=per[t];s+=1
        sizes.append(s)
    r=int(len(u)-len(sizes));assert not r%2
    return dict(ports=len(u),cycles=len(sizes),largest=max(sizes),rank=r,dist=r//2,fee=d,first=first,jump=second,
                delta=d/z.B,port=first/z.B,area=second/z.B,scale=float(np.linalg.norm(dp)*np.linalg.norm(do)/z.B))
def main():
    rows=[]
    for c in dev():
        x=sections(c,501)
        if not x:continue
        z,h,perms,adj,samples=x
        for q,a,b,v in samples:
            t=decompose(z,a,b);assert t['ports']==len(v)
            rows.append(dict(case=c,index=q['index'],wait=float(q['interval']),group=q['kind'],gain=q['gain'],**t))
    out=[]
    for kind,p in [('all',rows),('one',[q for q in rows if q['dist']==1]),('wait',[q for q in rows if q['wait']>=1]),('long',[q for q in rows if q['wait']>=10]),('many',[q for q in rows if q['dist']>=5])]:
        if not p:continue
        x=np.array([q['port'] for q in p]);y=np.array([q['delta'] for q in p])
        b=x@y/max(x@x,1.e-40)
        rec=dict(subset=kind,n=len(p),rank_med=np.median([q['rank'] for q in p]),ports_med=np.median([q['ports'] for q in p]),d2=sum(q['rank']==2 for q in p),
                 exact=sum(q['first']==q['fee'] for q in p),silent=sum(q['first']==0 and q['fee']!=0 for q in p),
                 sign=int(np.sum(x*y>0)),fit=float(b),R2=1.-float((x*b-y)@(x*b-y)/(y@y)),
                 raw=float(np.sqrt(np.mean(y*y))),errhalf=float(np.sqrt(np.mean((x*.5-y)**2))),errfull=float(np.sqrt(np.mean((x-y)**2))))
        print(rec,flush=True);out.append(rec)
    write(WORK/'area-records.csv',rows);write(HERE/'evidence/area-stats.csv',out)
if __name__=='__main__':main()
