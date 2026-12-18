"""T90. Minimal noncrossing factor supports of an arbitrary change."""
from junction import *
from bisect import bisect_left

def factors(perm):
    n=len(perm)
    # perm has old task indices 1..n in the new order.
    f=[0]*(n+1)
    for a,b in zip([0]+perm,perm+[n+1]):f[a]=b-1
    groups=[];seen=set()
    for k in range(n+1):
        if k in seen or k==f[k]:continue
        cycle=[];p=k
        while p not in seen:
            seen.add(p);cycle.append(p);p=f[p]
        assert p==k;groups.append(sorted(cycle))
    def link(a,b):
        # Equal to strict alternation a b a b around the circle.
        return len({bisect_left(a,i)%len(a) for i in b})>1
    limit=len(groups);cc=list(range(limit))
    def root(i):
        while i!=cc[i]:cc[i]=cc[cc[i]];i=cc[i]
        return i
    for i in range(limit):
        for j in range(i):
            if link(groups[i],groups[j]):cc[root(i)]=root(j)
    items=collections.defaultdict(list)
    for i in range(limit):items[root(i)].extend(groups[i])
    parts=sorted(sorted(row) for row in items.values())
    # Build single supports and their insertion nesting order.
    info=[]
    for i,s in enumerate(parts):
        a,b=s[0],s[-1];active=set(s)
        for t in parts[:i]:assert not link(s,t)
        depth=sum(t[0]<a<b<t[-1] for t in parts)
        q=[];x=a
        while True:
            assert len(q)<=b-a
            x=(f[x] if x in active else x)+1
            if x==b+1:break
            q.append(x)
        assert sorted(q)==list(range(a+1,b+1))
        slots={x:j+a+1 for j,x in enumerate(q)}
        desc=sum(slots[j]>slots[j+1] for j in range(a+1,b))
        direct=(len(s)%2==1 and all(f[x]==s[(j+len(s)//2)%len(s)] for j,x in enumerate(s)))
        assert desc>=1 and (desc==1)==direct
        info.append((s,q,depth,desc))
    return f,groups,info
def checked(perm,root,z,meta,proof=False):
    n=len(root);f,cycles,info=factors(perm)
    assert [root[x-1] for x in perm]==meta['target']
    ids=np.array(root)-1
    o=z.o[ids];p=z.p[ids]
    lo=z.windows[ids,0]+1;hi=z.windows[ids,1]+1
    need=np.empty(n,dtype=int);need[ids]=np.arange(n)
    source=need[z.edges[:,0]];dest=need[z.edges[:,1]]
    pos=np.argsort(perm)+1
    disp=pos-np.arange(1,n+1)
    mass=np.r_[0,o.cumsum()];tariff=np.r_[0,p.cumsum()]
    left=sol(z,root);right=sol(z,meta['target']);assert left and right
    assert right[2]<=z.B and left[2]<=z.B
    loss=right[2]-left[2];delta=right[3]-left[3];assert abs(delta-meta['gain'])<1.e-8
    linear=int(tariff@mass[f]-mass@tariff[f])
    a=np.zeros(n,int);v=w=fee=0;breach=0;high=0.;best=0.;positive=0
    qroot=np.arange(1,n+1)
    for s,q,depth,desc in info:
        l,r=s[0],s[-1]
        ind=np.r_[0,ids+1,0]
        x=qroot.copy();x[l:r]=q
        ix=np.argsort(x)+1
        a+=ix-qroot
        assert (ix[source]<ix[dest]).all()
        ok=(ix>=lo)&(ix<=hi);breach+=not ok.all()
        g=int(z.s[ids[x[:-1]-1],ids[x[1:]-1]].sum()+z.Q)-left[0]
        e=int(z.r[ids[x[:-1]-1],ids[x[1:]-1]].sum())-left[1]
        diff=int(p[x-1]@(o[x-1].cumsum()-o[x-1])-p@(mass[:-1]))
        v+=g;w+=e;fee+=diff
        step=int(z.B)*(500000*g-left[0]*e)-500000*left[0]*diff
        positive+=step>0
        if ok.all() and left[2]+diff<=z.B:
            value=100.*(left[0]+g)/(z.Q+100000*(n-1))*math.exp(-(left[2]+diff)/z.B-.000002*(left[1]+e))
            high=max(high,value-left[3])
            if not depth:best=max(best,value-left[3])
    assert np.array_equal(a,disp)
    assert (v,w,fee)==(right[0]-left[0],right[1]-left[1],loss)
    # A boundary shift is constant within each old component gap apart from
    # its children. Their composition is checked by the offset identity above.
    widths=[len(e[0]) for e in info]
    inv=sum(pos[:-1]>pos[1:]);assert inv==sum(t[-1] for t in info)
    assert not all(e[3]==1 for e in info) or linear==loss
    return dict(gain=delta,cuts=sum(widths),cycles=len(cycles),max_cycle=max(map(len,cycles),default=0),parts=len(info),
                outer=sum(not t[2] for t in info),depth=max([t[2]+1 for t in info]+[0]),largest=max(widths,default=0),
                rises=1+int(inv),layers=int(inv).bit_length(),sum_diagonal=linear,fee=loss,miss=loss-linear,active=positive,blocked=breach,
                single_high=high,outer_high=best,linear=int(all(e[3]==1 for e in info)),triangular=int(all(x==3 for x in widths)),
                top_mix=int(all((e[2]==0 and e[3]==1) or (e[2] and len(e[0])==3) for e in info)),
                prime=int(len(info)==1),largest_info=max((x[3] for x in info),default=0))
def audit():
    stats=[]
    for n in range(1,10):
        whole=multi=support=inside=direct=0
        for p in itertools.permutations(range(1,n+1)):
            f,groups,info=factors(list(p));whole+=1;multi+=len(info)>1
            support+=len(info);inside+=any(x[2] for x in info);direct+=all(x[3]==1 for x in info)
            pos=[0]*(n+1)
            for i,x in enumerate(p):pos[x]=i+1
            restore=list(range(n+1));reversed0=set()
            for s,q,d,c in info:
                for j,x in enumerate(q,s[0]+1):restore[x]+=j-x
                for a,b in zip(q,q[1:]):assert a!=b
                for j,x in enumerate(q):
                    for y in q[j+1:]:
                        if x>y:
                            assert (x,y) not in reversed0
                            reversed0.add((x,y))
            assert pos==restore and reversed0=={(x,y) for j,x in enumerate(p) for y in p[j+1:] if x>y}
        print(n,whole,multi,inside,direct,flush=True)
        stats.append(dict(n=n,total=whole,multiple=multi,components=support,nested=inside,linear=direct))
    write(HERE/'evidence/t90-small.csv',stats)
def run_actual():
    E=HERE/'evidence'
    late=read(E/'novelty.csv')
    new=list(map(json.loads,(E/'t59-proof.jsonl').read_text().splitlines()))
    target={(x['case'],x['tag']):x for x in read(E/'t59-records.csv')}
    records=[]
    for c in dev():
        z,h=run.readcase(c)
        old=[x for x in late if x['case']==c];data=loadraw(c,100,7,z.n) if old else None
        def add(tag,key,interval,root,child,gain):
            slot={t:j for j,t in enumerate(root,1)}
            q=[slot[t] for t in child]
            r=checked(q,root,z,dict(target=child,gain=gain))
            records.append(dict(case=c,group=tag,key=key,wait=interval,**r))
            return r
        for x in old:
            i=int(x['index']);a=data['a']
            q=add(x['kind'],i,float(x['interval']),a[i-1].astype(int).tolist(),a[i].astype(int).tolist(),float(x['gain']))
            assert q['cuts']==int(x['miss1'])
        for x in new:
            if x['case']!=c:continue
            a=target[c,x['tag']];assert x['input']==h
            q=add('strong',x['tag'],float(a['wait']),x['root'],x['target'],float(a['target_gain']))
            assert q['cuts']==int(a['cuts'])
    write(E/'t90-components.csv',records)
    summary=[]
    for tag in ['wait','burst','other','late','strong','all']:
        a=[x for x in records if x['group']==tag or tag=='late' and x['group']!='strong' and x['wait']>=10 or tag=='all' and x['group']!='strong']
        gain=sum(x['gain'] for x in a)
        b=dict(group=tag,n=len(a),gain=gain,middle_cuts=statistics.median(x['cuts'] for x in a),middle_largest=statistics.median(x['largest'] for x in a),
               middle_rises=statistics.median(x['rises'] for x in a),depth=max(x['depth'] for x in a))
        for name,test in [('prime',lambda x:x['prime']),('tri',lambda x:x['triangular']),('mix',lambda x:x['top_mix']),('linear',lambda x:x['linear']),
                          ('blocked',lambda x:x['blocked']>0),('single',lambda x:x['single_high']>=x['gain']-1.e-9),
                          ('k6',lambda x:x['largest']<=6),('k12',lambda x:x['largest']<=12),('k24',lambda x:x['largest']<=24),
                          ('layer2',lambda x:x['layers']<=2),('layer3',lambda x:x['layers']<=3),('layer4',lambda x:x['layers']<=4)]:
            q=[x for x in a if test(x)]
            b[name]=len(q);b[name+'_share']=sum(x['gain'] for x in q)/gain
        b['partial']=sum(min(x['gain'],x['single_high']) for x in a)/gain
        print(tag,len(a),gain,*[b[k] for k in ['middle_cuts','middle_largest','middle_rises','prime','k6','k12','linear','partial']],flush=True)
        summary.append(b)
    write(E/'t90-summary.csv',summary)
if __name__=='__main__':
    a=argparse.ArgumentParser();a.add_argument('--test',action='store_true');a.add_argument('--run',action='store_true')
    p=a.parse_args()
    if p.test:audit()
    if p.run:run_actual()
