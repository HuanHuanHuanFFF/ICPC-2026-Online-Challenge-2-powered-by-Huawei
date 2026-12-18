"""T27. Successor distance, noncrossing interpolation and trace containment."""
from lab import *
import life_report as life
import argparse
def nxt(a):
    a=[0]+list(a);r=[None]*len(a)
    for i,j in zip(a,a[1:]+[0]):r[i]=j
    assert None not in r
    return r
def relative(a,b):
    inv=[0]*len(a)
    for i,j in enumerate(a):inv[j]=i
    return [inv[x] for x in b]
def length(f):
    m=len(f);v=[False]*m
    for i in range(m):
        if v[i]:continue
        m-=1
        while not v[i]:v[i]=True;i=f[i]
    return m
def metric(a,b):
    x=length(relative(a,b));assert not x%2
    return x//2
def poly(abc):
    a,b,c=abc
    return sum(int(z!=x and z!=y) for x,y,z in zip(a,b,c))
def cycle_shapes(a,b):
    f=relative(a,b);n=len(f);v=[False]*n
    for i in range(n):
        if v[i] or f[i]==i:continue
        q=[]
        while not v[i]:q.append(i);v[i]=True;i=f[i]
        yield q
def expand(A,B,vertices=None,mask=None):
    # Work with whole arrays, recomputing the live correspondence from remaining labels.
    if vertices is None:vertices=set(range(len(A)))
    if not vertices:yield tuple(A);return
    u=min(vertices) if mask is None else min(vertices,key=lambda x:mask[x])
    candidates=[u];z=u;iA={A[x]:x for x in vertices}
    # Deleting tail u also deletes the head assigned to u. Skip deleted tails
    # in B through their recorded matches in A.
    inv=[None]*len(A)
    for w,q in enumerate(A):inv[q]=w
    while True:
        z=inv[B[z]]
        if z==u:break
        if z in vertices:candidates.append(z)
    for z in candidates:
        T=A.copy();T[u],T[z]=T[z],T[u]
        yield from expand(T,B,vertices-{u},mask)
def split_verify():
    rng=random.Random(712637);rows=[]
    for n,trials in zip(range(1,9),[3,12,21,30,24,20,8,3]):
        for t in range(trials):
            p=list(range(n));a=rng.sample(p,n);b=rng.sample(p,n)
            if t==0:b=a.copy()
            if t==1:b=a[1:]+a[:1]
            d=length(relative(a,b));cnt=1
            for c in cycle_shapes(a,b):cnt*=math.comb(2*len(c),len(c))//(len(c)+1)
            raw=[v for v in itertools.permutations(range(n)) if length(relative(a,v))+length(relative(v,b))==d]
            for mask in (None,rng.sample(p,n)):
                t1=list(expand(a,b,mask=mask))
                assert len(t1)==len(set(t1))==len(raw)==cnt and set(t1)==set(raw),(n,t,a,b)
            assert all(v in set(raw) for v in itertools.permutations(range(n)) if poly([a,b,v])<=1)
            rows.append(dict(n=n,trial=t,d=d,raw=math.factorial(n),geodesic=cnt))
    write(HERE/'evidence/geodesic-small.csv',rows)
    print('tiny',len(rows),sum(x['raw'] for x in rows),sum(x['geodesic'] for x in rows))
def samples(path,cut=.05):
    j,a,times,cur,rec,s=life.arrays(path)
    start=rec['k'][:-1].astype(int);end=rec['k'][1:].astype(int)
    for i,(t0,t1) in enumerate(zip(start,end)):
        w0=times[t0];w1=times[t1-1]
        if a['progress'][t0]<.045 or a['progress'][t1]>.845 or a['best'][t1]<=a['best'][t0]:continue
        if w1-w0<cut:continue
        begin=cur['k'].searchsorted(t0,side='right')-1
        stop=cur['k'].searchsorted(t1,side='left')
        count=stop-begin
        if count<2:continue
        old,new=rec['a'][i:i+2].astype(int)
        full=cur['a'][begin:stop].astype(int);tm=times[cur['k'][begin:stop]]
        delta=s*(math.exp(a['best'][t1])-math.exp(a['best'][t0]))
        meta=dict(case=j['case'],seconds=j['seconds'],index=int(i),interval=w1-w0,count=count,gain=delta)
        yield meta,old.tolist(),new.tolist(),full,tm,w0,w1
def keys(j,tm,w0,w1):
    for u in [0.,.25,.5,.75,.9,.99,-1,-2,-8,-64]:
        k=(tm.searchsorted(w0+u*(w1-w0),side='right')-1 if u>=0 else j['count']+int(u))
        if k>=0:yield u,int(k)
def profile():
    rows=[]
    for f in sorted(life.living.DIR.glob('*.json')):
        for j,old,new,full,tm,w0,w1 in samples(f):
            a=nxt(old);x=nxt(new);d=metric(a,x)
            count=sum(u!=v for u,v in zip(a,x))
            for u,k in keys(j,tm,w0,w1):
                b=nxt(full[k].tolist());ab=metric(a,b);bx=metric(b,x);ex=d+bx-ab
                assert ex>=0
                z=poly([a,b,x]);q=poly([a,x,b])
                fsh=[len(v) for v in cycle_shapes(a,b)]
                rows.append(dict(**j,position=u,k=k,target=d,changed=count,ab=ab,bx=bx,novel=z,inbetween_extra=q,excess=ex,distinct=int(a!=x and b!=x),cycles=len(fsh),lg10=sum(math.log10(math.comb(t*2,t)//(t+1)) for t in fsh),parent_bonus=int(ab>0 and bx>0 and ab+bx==d)))
    write(WORK/'t27-profile.csv',rows)
    summary=[]
    for seconds in [4.52,25.]:
        for minimum in [.05,1.]:
            for u in sorted({x['position'] for x in rows}):
                d=[r for r in rows if r['position']==u and r['seconds']==seconds and r['interval']>=minimum]
                if not d:continue
                summary.append(dict(seconds=seconds,minimum=minimum,lag=u,n=len(d),edge0=sum(x['novel']==0 for x in d),edge1=sum(x['novel']<=1 for x in d),geo=sum(x['excess']==0 for x in d),geo1=sum(x['excess']<=1 for x in d),via=sum(x['parent_bonus'] for x in d),via_new=sum(x['parent_bonus'] and x['inbetween_extra']>1 for x in d),via_distinct=sum(x['inbetween_extra']>1 for x in d),**{k:np.mean([x[k] for x in d]) for k in ['target','changed','ab','bx','novel','excess','cycles','lg10']}))
    write(HERE/'evidence/geodesic-profile.csv',summary)
    print('profile',len(rows))
if __name__=='__main__':
    a=argparse.ArgumentParser();a.add_argument('--test',action='store_true');a.add_argument('--profile',action='store_true');p=a.parse_args()
    if p.test:split_verify()
    if p.profile:profile()
