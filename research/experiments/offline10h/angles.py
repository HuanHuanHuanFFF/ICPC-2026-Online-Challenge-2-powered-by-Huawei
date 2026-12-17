"""T98. Retain a permutation shape and some cut positions. Recover unknowns
with a noninterleaving matching and an exact integer window-shift chart.
"""
from junction import *
from functools import lru_cache
E=HERE/'evidence'
def encode(x,y):
    n=len(x);b=np.r_[0,np.argsort(np.array(x)-1)[np.array(y)-1]+1]
    B=np.roll(b,-1)[np.argsort(b)];f=(B-1)%(n+1)
    corners=np.where(f!=np.arange(n+1))[0].tolist();k=len(corners)
    idx={t:j for j,t in enumerate(corners)};order=[0]
    while order[-1]!=k:
        order.append(idx[int(f[corners[order[-1]]])]+1)
        assert len(order)<=k+1
    assert sorted(order)==list(range(k+1))
    return order,corners
def blind(order,cuts):
    k=len(cuts);loc=np.argsort(order).tolist()
    # Chord i joins the last slot of piece i and the piece just preceding i+1.
    candidates=[[]for _ in range(k)]
    cost=[0.]*k
    for i in range(1,k-1):
        a,b=sorted((loc[i],loc[i+1]-1))
        assert a<b
        gap=cuts[i+1]-cuts[i-1]-1
        if gap>1:
            candidates[a].append((b,i));cost[i]=math.log2(gap)
    def match(admit):
        @lru_cache(None)
        def solve(a,b):
            if a>=b:return (0.,())
            top=solve(a+1,b)
            for h,i in candidates[a]:
                if h>=b or i not in admit:continue
                p=solve(a+1,h);q=solve(h+1,b)
                cur=(cost[i]+p[0]+q[0],(i,)+p[1]+q[1])
                if cur>top:top=cur
            return top
        return solve(0,k)
    even=match(set(range(2,k-1,2)));odd=match(set(range(1,k-1,2)))
    raw=set(match(set(range(k)))[1])
    best=prev=(0.,())
    for i in range(k):
        prev,best=best,max(best,(cost[i]+prev[0],prev[1]+(i,))) if i in raw else best
    chosen=set(max(even,odd,best)[1])
    return [(-1 if i in chosen else j) for i,j in enumerate(cuts)]
def spell(x,order,cut):
    g=[0]+cut+[len(x)]
    return [u for j in order for u in x[g[j]:g[j+1]]]
def decode(z,x,order,cut,brute=False):
    """Decoder never receives hidden positions or a target score."""
    begin=time.perf_counter_ns()
    k=len(cut);n=z.n;old=sol(z,x)
    assert sorted(order)==list(range(k+1)) and order[0]==0 and order[-1]==k
    loc=np.argsort(order).tolist();opened={i for i,y in enumerate(cut) if y<0}
    assert 0 not in opened and k-1 not in opened
    pairs=[];who={};ways=1;options={};base=cut.copy()
    for i in sorted(opened):
        assert i-1 not in opened
        a,b=sorted((loc[i],loc[i+1]-1))
        assert all(a not in (l,r) and b not in (l,r) and not (l<a<r<b or a<l<b<r) for l,r in pairs)
        pairs.append((a,b))
        start,end=sorted([loc[i],loc[i+1]])
        who[start]=who[end]=(i,start,end)
        options[i]=range(cut[i-1]+1,cut[i+1])
        ways*=len(options[i]);base[i]=options[i].start
    def evaluate(p):
        a=np.array(p)-1;idx=np.argsort(a)
        g=z.s[a[:-1],a[1:]].sum()+z.Q;r=z.r[a[:-1],a[1:]].sum()
        q=z.o[a];c=(z.L+q.cumsum()-q)@z.p[a]+q@z.q[a]
        return tangent(z,old,(int(g),int(r),int(c),0)),idx[z.edges[:,0]]<idx[z.edges[:,1]]
    def window(L,R):
        # 0-based start of this old half-open interval in the output.
        if L==R:return 0,n
        ids=np.array(x[L:R])-1;j=np.arange(R-L)
        return int((z.windows[ids,0]-j).max()),int((z.windows[ids,1]-j).min())
    initial,valid=evaluate(spell(x,order,base))
    fixed=np.ones(len(z.edges),bool)
    settings={};active=0
    for i in sorted(opened):
        t=base.copy();q=[];bits=[]
        for u in options[i]:
            t[i]=u;g,ok=evaluate(spell(x,order,t));bits.append(ok)
            a,b=(cut[i-1],u),(u,cut[i+1])
            if loc[i]>loc[i+1]:a,b=b,a
            q.append((u,g-initial,window(*a),window(*b),a[1]-a[0],b[1]-b[0]))
        bits=np.asarray(bits,dtype=bool)
        changed=(bits!=valid).any(axis=0)
        assert np.all(fixed[changed])
        fixed[changed]=False
        settings[i]=[a for a,m in zip(q,bits) if m[changed].all()]
        active+=len(settings[i])
    hard=bool(valid[fixed].all())
    assert hard
    e=[0]+base+[n]
    spans={}
    def compile0(a,b):
        jobs=[];prefix=0
        while a<b:
            j=order[a]
            if a not in who:
                l=e[j];r=e[j+1]
                jobs.append((prefix,None,window(l,r)));prefix+=r-l;a+=1
            else:
                i,h,t=who[a];assert h==a<t<b
                inside=compile0(h+1,t)
                jobs.append((prefix,i,inside));prefix+=inside[1]+cut[i+1]-cut[i-1]
                a=t+1
        spans[len(spans)]=jobs
        return len(spans)-1,prefix
    seq,length=compile0(0,k+1);assert length==n
    # position -> best integer price, number of feasible placements, optimizing choices
    cells=0
    @lru_cache(None)
    def dp(part,start):
        nonlocal cells
        cells+=1;best=0;count=1;path=[]
        for prefix,i,spec in spans[part]:
            l=start+prefix
            if i is None:
                if not spec[0]<=l<=spec[1]:return 0,0,()
                continue
            child,w=spec;ycase=None;poss=0
            for a,g,u,v,L,R in settings[i]:
                if not (u[0]<=l<=u[1] and v[0]<=l+L+w<=v[1]):continue
                h,c,sub=dp(child,l+L)
                if c:
                    poss+=c;u0=(h+g,((i,a),)+sub)
                    if ycase is None or u0>ycase:ycase=u0
            if ycase is None:return 0,0,()
            best+=ycase[0];count*=poss;path.extend(ycase[1])
        return best,count,tuple(path)
    price,count,path=dp(seq,0)
    assert 1<=count<=ways and set(i for i,u in path)==opened
    opt=cut.copy()
    for i,u in path:opt[i]=u
    y=spell(x,order,opt);v=sol(z,y);assert v
    assert tangent(z,old,v)==initial+price
    elapsed=(time.perf_counter_ns()-begin)*1.e-6
    if brute:
        check=0;h=None;free=sorted(opened)
        for t in itertools.product(*(options[i] for i in free)):
            q=cut.copy()
            for i,j in zip(free,t):q[i]=j
            score=sol(z,spell(x,order,q))
            if score:
                check+=1;value=tangent(z,old,score)
                if h is None or value>h:h=value
        assert count==check and price+initial==h,(count,check,price+initial,h)
    return y,v,dict(k=k,hidden=len(opened),marked=k-len(opened),bits=math.log2(ways),choices=ways,valid=count,legal_bits=math.log2(count),
        active=active,states=cells,ms=elapsed,over=int(v[2]>z.B),proposed=v[3],delta=initial+price)
def tiny():
    import laminar
    rng=np.random.default_rng(10371729)
    rows=[]
    for n in [6,8,11,15,18,21,27]:
        for trial in range(80):
            z,a=laminar.cases_micro(n,rng)
            m=min(n,rng.integers(3,10))
            cuts=sorted(rng.choice(np.arange(n+1),m,replace=False))
            perm=[0]+rng.permutation(np.arange(1,m)).tolist()+[m]
            x=(a+1).tolist();y=spell(x,perm,cuts)
            A=np.argsort(x);B=np.argsort(y);g=np.arange(n)
            z.windows=np.array([[rng.integers(min(u,v)+1),rng.integers(max(u,v),n)] for u,v in zip(A,B)])
            z.edges=np.argwhere((A[:,None]<A)&(B[:,None]<B)&(rng.random((n,n))<.09))
            order,truth=encode(x,y)
            if not truth:continue
            mask=blind(order,truth)
            w=sol(z,y);z.B=max(sol(z,x)[2],w[2])
            out,v,t=decode(z,x,order,mask,True)
            assert tangent(z,sol(z,x),w)<=t['delta']
            rows.append(dict(n=n,j=trial,**t))
    write(E/'t98-small.csv',rows)
    print('tiny',len(rows),sum(x['choices'] for x in rows),sum(x['valid'] for x in rows),max(x['hidden']for x in rows))
def batch(all0):
    cold=read(E/'novelty.csv')
    new=list(map(json.loads,(E/'t59-proof.jsonl').read_text().splitlines()))
    records=[];saved=[];proof=[]
    for c in dev():
        z,h=run.readcase(c)
        def one(tag,key,x,y):
            o,truth=encode(x,y);masked=blind(o,truth)
            a,v,t=decode(z,x,o,masked);b=sol(z,y);old=sol(z,x)
            assert t['delta']>=tangent(z,old,b)
            hit=v[2]<=z.B and v[-1]>=b[-1]-1.e-9
            g=v[3]-b[3] if hit else 0.
            records.append(dict(case=c,key=key,group=tag,old=old[-1],target=b[-1],same=int(a==y),hit=int(hit),extra=g,**t))
            if tag=='strong' or c=='dev0-local450' and key==942:
                proof.append(dict(case=c,key=key,group=tag,sha=h,root=x,order=o,mask=masked))
            if g>1.e-9:saved.append(dict(case=c,key=key,input_sha=h,score=v[3],extra=g,order=' '.join(map(str,a))))
        selected=[x for x in cold if x['case']==c and (all0 or float(x['interval'])>=10)]
        if selected:
            data=loadraw(c,100,7,z.n)['a']
            for x in selected:
                i=int(x['index']);one('late' if float(x['interval'])>=10 else x['kind'],i,data[i-1].astype(int).tolist(),data[i].astype(int).tolist())
        for d in new:
            if d['case']==c:one('strong',d['tag'],d['root'],d['target'])
    write(E/'t98-events.csv',records)
    if saved:write(E/'t98-ahead.csv',saved)
    (E/'t98-inputs.jsonl').write_text(''.join(json.dumps(x,separators=(',',':'))+'\n' for x in proof),encoding='utf-8',newline='\n')
    for tag in sorted({x['group'] for x in records}):
        q=[x for x in records if x['group']==tag]
        print(tag,len(q),*[sum(x[k] for x in q) for k in ['k','hidden','same','hit','extra','over']],*[np.median([x[k] for x in q]) for k in ['bits','legal_bits','ms']])
if __name__=='__main__':
    a=argparse.ArgumentParser();a.add_argument('--test',action='store_true');a.add_argument('--run',action='store_true');a.add_argument('--all',action='store_true')
    v=a.parse_args()
    if v.test:tiny()
    if v.run:batch(v.all)
