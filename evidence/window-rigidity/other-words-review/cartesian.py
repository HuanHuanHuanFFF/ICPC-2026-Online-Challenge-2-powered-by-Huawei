"""Only the Cartesian product of the two already fixed local word lists of pair 165."""
from readback import (ARCH,HERE,Pair,Graph,local,sources,word_sha,movement,combinations,
                      sha256,D,np,json,sys,io,csv)
from fractions import Fraction as F


def rational(h,c,r,h0,c0,r0,budget):
    """Positive-quality comparison from exact bounds on exp(p); p may have either sign."""
    if c>budget: return False
    z=F(c-c0,budget)+F(r-r0,500000)
    if not z: return h>=h0
    # Swap when the exponent would be negative.
    ratio=F(h,h0) if z>0 else F(h0,h)
    t=abs(z)
    low=term=F(1)
    for j in range(1,50):
        term*=t/j
        low+=term
        if t>=j+2: continue
        high=low+term*t/(j+1)/(1-t/(j+2))
        if low>ratio: return z<0
        if high<ratio: return z>0
    raise ArithmeticError('comparison unresolved')


def halves(p,side,states):
    g=p.g
    split=263
    root=p.a[:split] if side==0 else p.a[split:]
    result=np.tile(np.asarray(root,dtype=np.int32),(len(states),1))
    positions=np.asarray(p.groups[side])-side*split
    result[:,positions]=states
    assert np.all(np.sort(result,axis=1)==np.sort(root)[None,:])
    # All common cross-half precedence is automatic. Still check every
    # half combined with the first parent before relying on independence.
    tested=np.tile(p.a,(len(states),1))
    tested[:,positions+side*split]=states
    ref=p.account(tested)
    prices=g.p[result]
    opens=g.O[result]
    tokens=g.L+np.cumsum(opens,axis=1)-opens
    if side==1: tokens+=int(g.O[list(p.a[:split])].sum())
    cost=(prices*tokens+opens*g.q[result]).sum(axis=1)
    h=g.G[result[:,:-1],result[:,1:]].sum(axis=1)
    r=g.R[result[:,:-1],result[:,1:]].sum(axis=1)
    last=result[:,-1] if side==0 else result[:,0]
    return result,np.column_stack([h,cost,r]),last,ref


def assess(p,loc,high):
    g=p.g
    assert p.k==2 and max(p.groups[0])==262 and min(p.groups[1])==263
    assert set(p.a[:263])==set(p.b[:263])
    menus=[[p.view(p.a,i),p.view(p.b,i)]+list(z.keys()) for i,z in enumerate(loc)]
    a,l,tail,ref_L=halves(p,0,menus[0])
    b,r,head,ref_R=halves(p,1,menus[1])
    assert len(a)==2001 and len(b)==1668
    # The minimum-window cuts fix membership of both halves.
    assert all(p.hi[x-1]<=263 for x in a[0])
    assert all(p.lo[x-1]>=264 for x in b[0])
    h0,c0,r0=map(int,p.base)
    scale=10**10
    assert scale%500000==0
    v1=np.array([(int(c)-c0)*scale//g.B for c in l[:,1]],dtype=np.int64)
    v2=np.array([int(c)*scale//g.B for c in r[:,1]],dtype=np.int64)
    out={}
    all_bill=sha256()
    statistics=dict(total=len(a)*len(b),held=0,refined=0,min_cost=10**20,max_cost=0)
    for first in range(0,len(a),128):
        sl=slice(first,first+128)
        # [quality, cost, risk] per concatenation. Each physical seam is
        # read once, without any assumption on its off-parent values.
        H=g.Q+l[sl,None,0]+r[None,:,0]+g.G[tail[sl,None],head[None,:]]
        C=l[sl,None,1]+r[None,:,1]
        R=l[sl,None,2]+r[None,:,2]+g.R[tail[sl,None],head[None,:]]
        bill=np.stack((H,C,R),axis=-1)
        all_bill.update(bill.astype('<i8',copy=False).tobytes())
        assert np.array_equal(bill[:,0,:],ref_L[sl])
        if first==0: assert np.array_equal(bill[0,:,:],ref_R)
        assert H.min()>0 and H.max()<100000000
        statistics['held']+=int(np.count_nonzero(C<=g.B))
        statistics['min_cost']=min(statistics['min_cost'],int(C.min()))
        statistics['max_cost']=max(statistics['max_cost'],int(C.max()))
        # All inequalities are integer and outward. Scaled penalty is in
        # [u,u+2). lbd <= scale*log(H/h0) < ubd+1.
        u=v1[sl,None]+v2[None,:]+(R-r0)*(scale//500000)
        numerator=(H-h0)*scale
        lbd=numerator//H
        ubd=numerator//h0
        good=(C<=g.B)&(lbd>=u+2)
        doubtful=(C<=g.B)&(~good)&(ubd>=u)
        statistics['refined']+=int(doubtful.sum())
        for i,j in zip(*np.nonzero(doubtful)):
            good[i,j]=rational(*map(int,bill[i,j]),h0,c0,r0,g.B)
        for i,j in zip(*np.nonzero(good)):
            h,c,v=map(int,bill[i,j])
            assert rational(h,c,v,h0,c0,r0,g.B)
            index=(first+int(i),int(j))
            w=tuple(a[index[0]].tolist()+b[index[1]].tolist())
            assert p.account([w])[0].tolist()==[h,c,v]
            digest=word_sha(w)
            assert digest not in out
            out[digest]=dict(index=index,word=w,H=h,C=c,R=v,score=g.score((h,c,v)))
    assert set(high)<=set(out)
    statistics.update(high=len(out),ledger=all_bill.hexdigest(),
                      left_sha=sha256(a.astype('<i4',copy=False).tobytes()).hexdigest(),
                      right_sha=sha256(b.astype('<i4',copy=False).tobytes()).hexdigest())
    return out,statistics


def joins(data,start,goal):
    """Direct connectivity in the *reported* small set of high words."""
    points=list(data.values())
    index={v['sha']:i for i,v in enumerate(points)}
    start,goal=index[start],index[goal]
    gap={(i,j):movement(u['word'],v['word'])
         for i,u in enumerate(points) for j,v in enumerate(points) if i!=j}
    def visible(i,j):
        s,t=points[i]['index'],points[j]['index']
        return s[0]==t[0] or s[1]==t[1]
    # Inspect all and only edges of the finite high table.
    def component(pred):
        nodes={start}
        while True:
            next_set=nodes|{j for i,j in gap if i in nodes and pred(i,j)}
            if next_set==nodes: return sorted(nodes)
            nodes=next_set
    summary={}
    for only in (False,True):
        use=lambda i,j:not only or visible(i,j)
        restrict=lambda i,j:use(i,j) and points[i]['score']<=points[j]['score']
        hop=lambda i,j:use(i,j) and gap[i,j][0]==2
        r=dict(score_nondecreasing=component(restrict),transpositions=component(hop))
        for m,key in enumerate(['slots','arcs','inversions','with_sentinel']):
            candidates=sorted({d[m] for e,d in gap.items() if use(*e)})
            limit=next(x for x in candidates
                       if goal in component(lambda i,j:use(i,j) and gap[i,j][m]<=x))
            r[key]=limit
            r[key+'_below']=component(lambda i,j:use(i,j) and gap[i,j][m]<limit)
        summary['one_side' if only else 'arbitrary_pairs']=r
    return dict(source=start,target=goal,measurements=summary)


def run():
    main,inv,trajectory,(p,loc,high)=sources()
    out,stats=assess(p,loc,high)
    print('Cartesian product',stats,flush=True)
    for sha,q in out.items():q['sha']=sha
    names={v['sha']:name for name,v in json.loads((ARCH/'example.json').read_text())['routes'].items()}
    baseline={k:v for k,v in out.items() if k in names}
    assert len(baseline)==5
    a,b=word_sha(p.a),word_sha(p.b)
    first=joins(baseline,a,b)
    further=joins(out,a,b)
    for r in first['measurements'].values():
        assert (r['slots'],r['arcs'],r['inversions'])==(150,88,728)
    print('verified',main['verified'],'high words',main['distinct'],'unique')
    print('original',first,'product',further)
    details=dict(statistics=stats,base=first,product=further)
    contents=[]
    for j,(key,item) in enumerate(out.items()):
        contents.append(dict(id=j,label=names.get(key,'extra'),
                             score=str(item['score']),**{k:v for k,v in item.items() if k!='score'}))
    return {
        'review.json':(json.dumps(main,indent=2)+'\n').encode(),
        'projection.jsonl':''.join(json.dumps(r)+'\n' for r in inv).encode(),
        'tracks.tsv':trajectory.encode(),
        'cartesian.json':(json.dumps(details,indent=2)+'\n').encode(),
        'accepted.jsonl':''.join(json.dumps(r)+'\n' for r in contents).encode(),
    }


if __name__=='__main__':
    for name,body in run().items():
        if sys.argv[1:]==['--record'] and not (HERE/name).exists(): (HERE/name).write_bytes(body)
        else: assert (HERE/name).read_bytes()==body
        print(name,sha256(body).hexdigest())
