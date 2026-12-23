"""Independent replay of explicitly specified finite words. Never calls the optimizer."""
import os
for key in ('OPENBLAS_NUM_THREADS','MKL_NUM_THREADS','OMP_NUM_THREADS'):
    os.environ[key]='1'
import csv
from collections import defaultdict, Counter
from decimal import Decimal as D,getcontext
import gzip
import io
import json
from hashlib import sha256
from pathlib import Path
from itertools import combinations,product
import sys
import numpy as np

sys.dont_write_bytecode=True
HERE=Path(__file__).resolve().parent
ROOT=HERE.parents[2]
ARCH=HERE.parent/'other-words'
PANEL=ROOT/'evidence/interpolation'
sys.path.insert(0,str(ROOT/'evidence/given-routes'))
sys.path.insert(0,str(PANEL/'crosscheck'))
from independent import split,word_sha
from route_sources import prepare,probe_rows,dev_rows
from native_input import native_bytes
getcontext().prec=84
FOCUS={165,245,283,300,389}


def read(path):
    return list(csv.DictReader(path.read_text('utf8').splitlines(),delimiter='\t'))


def rows(path):
    return [json.loads(t) for t in path.read_text('utf8').splitlines()]


def words():
    out={}
    for kind,fn in (('probes',probe_rows),('dev',dev_rows)):
        for name,recs in fn(prepare(kind)):
            for seq,_ in recs.values():
                out[name,word_sha(seq)]=seq
    return out


class Graph:
    def __init__(self,name,digest,witness):
        kind='dev' if name.startswith('dev-') else 'probes'
        raw=(ROOT/'build'/'given-routes'/kind/(name+'.in')).read_bytes()
        data,fixed=native_bytes(raw,witness)
        assert sha256(data).hexdigest()==digest
        self.raw=sha256(raw).hexdigest()
        self.sha,self.fixed=digest,fixed
        lines=data.splitlines()
        n,self.L,self.B=map(int,lines[0].split())
        self.n=n
        jobs=[x.split() for x in lines[1:n+1]]
        self.Q=sum(int(D(x[0].decode())*1000) for x in jobs)
        self.O,self.p,self.q=np.array([[0]*3]+[x[1:] for x in jobs],dtype=np.int64).T
        self.scale=D(100)/(self.Q+100000*(n-1))
        def mat(start):
            a=np.fromstring(b' '.join(lines[start:start+n]),dtype=np.float64,sep=' ').reshape(n,n)*1000
            scaled=np.rint(a).astype(np.int64)
            assert abs(a-scaled).max()<1e-7 and not scaled.diagonal().any()
            return np.pad(scaled,((1,0),(1,0)))
        self.G,self.R=mat(n+1),mat(2*n+1)
        end=3*n+1
        m=int(lines[end])
        self.f,self.t=np.array([s.split() for s in lines[end+1:end+1+m]],np.int32).reshape(-1,2).T
        self.l,self.r=np.array([s.split() for s in lines[end+1+m:]],np.int32).T
        self.base=self.L*int(self.p.sum())+int((self.O*self.q).sum())

    def score(self,bill):
        h,c,r=map(int,bill)
        assert h>0
        return self.scale*h*(-D(c)/self.B).exp()*(-D(r)/500000).exp()


def inv(a):
    pos=np.zeros(len(a)+1,dtype=np.int32)
    pos[np.asarray(a)]=np.arange(1,len(a)+1)
    assert (pos[1:]>0).all()
    return pos


def sparse_precedence(a,b):
    # Keep the covers of the known intersection of two linear orders.
    # Prove by row-by-row closure that no actual requirement has been lost.
    p=inv(b)
    successors=[0]*(len(a)+1)
    kept=[]
    for i in range(len(a)-1,-1,-1):
        u=a[i]
        desired=0
        for v in a[i+1:]:
            if p[u]<p[v]:
                desired |= 1<<v
                if not successors[u] & (1<<v):
                    kept.append((u,v))
                    successors[u] |= (1<<v)|successors[v]
        assert desired==successors[u]
    return np.asarray(kept,np.int32).reshape(-1,2).T,sum(x.bit_count() for x in successors)


class Pair:
    def __init__(self,g,a,b,watch):
        self.g=g
        self.a,self.b=a,b
        ids,_,_=split(a,b)
        self.ids=ids
        self.k=max(ids)+1
        self.groups=[tuple(j for j,t in enumerate(ids) if t==i) for i in range(self.k)]
        self.watch=tuple(watch)
        self.joins=[j for j in range(g.n-1) if tuple(sorted(ids[j:j+2]))==self.watch]
        assert self.joins
        self.va,self.vb=inv(a),inv(b)
        self.lo=np.minimum(self.va,self.vb)[1:]
        self.hi=np.maximum(self.va,self.vb)[1:]
        assert np.all(self.lo>=g.l) and np.all(self.hi<=g.r)
        (self.x,self.y),self.nc=sparse_precedence(a,b)
        self.corners=np.where(
            np.arange(1<<self.k)[:,None]&np.array([0 if t<0 else 1<<t for t in ids]),b,a).astype(np.int32)
        self.obs=self.account(self.corners)
        self.low=min(g.score(self.obs[0]),g.score(self.obs[-1]))
        self.base=self.obs[0] if g.score(self.obs[0])<=g.score(self.obs[-1]) else self.obs[-1]
        assert self.obs[[0,-1],1].max()<=g.B
        self.pass_corner=self.high(self.obs)
        m=np.arange(1<<self.k)
        u,v=self.watch
        wrong=(m>>u^m>>v)&1
        assert not np.any(self.pass_corner[wrong==1])

    def account(self,w):
        """Exact direct legality and integer evaluation. Prices are suffix sums."""
        g=self.g
        n=g.n
        w=np.asarray(w,dtype=np.int32).reshape(-1,n)
        out=[]
        assert w.min()>=1 and w.max()<=n
        for off in range(0,len(w),512):
            u=w[off:off+512]
            pos=np.zeros((len(u),n+1),dtype=np.int32)
            pos[np.arange(len(u))[:,None],u]=np.arange(1,n+1)
            assert (pos[:,1:]>0).all()
            assert np.all(pos[:,1:]>=g.l) and np.all(pos[:,1:]<=g.r)
            assert np.all(pos[:,1:]>=self.lo) and np.all(pos[:,1:]<=self.hi)
            assert np.all(pos[:,g.f]<pos[:,g.t])
            assert np.all(pos[:,self.x]<pos[:,self.y])
            p=g.p[u]
            after=np.cumsum(p[:,::-1],axis=1)[:,::-1]-p
            c=g.base+(g.O[u]*after).sum(axis=1)
            h=g.Q+g.G[u[:,:-1],u[:,1:]].sum(axis=1)
            r=g.R[u[:,:-1],u[:,1:]].sum(axis=1)
            out.append(np.column_stack((h,c,r)))
        return np.concatenate(out)

    def high(self,bills):
        h,c,r=bills.T
        h0,c0,r0=self.base
        diff=np.log1p((h-h0)/h0)-(c-c0)/self.g.B-(r-r0)/500000
        test=(diff>0)&(c<=self.g.B)
        for j in np.flatnonzero((np.abs(diff)<=1e-9)&(c<=self.g.B)):
            if h[j]==h0:
                test[j]=int(c[j]-c0)*500000+int(r[j]-r0)*self.g.B<=0
            else:
                exact=self.g.score(bills[j])-self.low
                assert abs(exact)>D('1e-65')
                test[j]=exact>0
        return test

    def view(self,w,group):
        return tuple(w[j] for j in self.groups[group])

    def orientation(self,w,j):
        return 0 if w[j]==self.a[j] else 1 if w[j]==self.b[j] else -1

    def labels(self,w):
        records=[]
        for j in self.joins:
            orientations=[self.orientation(w,j),self.orientation(w,j+1)]
            if self.ids[j]!=self.watch[0]: orientations.reverse()
            records.append(orientations)
        gap=any(min(x,y)>=0 and x!=y for x,y in records)
        return records,gap,gap and all(r==records[0] for r in records)


def fixed_script(start,end,mirror):
    """Apply the verbal extreme-index rule afresh at each prescribed step."""
    if mirror:
        for seq in fixed_script(start[::-1],end[::-1],False):
            yield seq[::-1]
        return
    where={v:j for j,v in enumerate(end)}
    state=list(start)
    while tuple(state)!=end:
        i=max(j for j,v in enumerate(state) if where[v]>j)
        j=next(t for t in range(i+1,len(state)) if where[state[t]]<=i)
        state[i],state[j]=state[j],state[i]
        yield tuple(state)


def local(p,block):
    """All and only the single transpositions and the four published paths."""
    out={}
    endpoints=[p.view(w,block) for w in (p.a,p.b)]
    assert set(endpoints[0])==set(endpoints[1])
    def add(w,flag):
        if w not in endpoints:
            out[w]=out.get(w,0)|flag
    for origin in (0,1):
        a,b=endpoints[origin],endpoints[1-origin]
        pos={v:i for i,v in enumerate(b)}
        # For a single transposition both moved tasks must span the two
        # chosen slots and reverse their order relative to each interior task.
        for i,j in combinations(range(len(a)),2):
            s,t=pos[a[i]],pos[a[j]]
            if s>=j and t<=i and all(t<pos[v]<s for v in a[i+1:j]):
                w=list(a)
                w[i],w[j]=w[j],w[i]
                add(tuple(w),1<<origin)
        for m in (0,1):
            for w in fixed_script(a,b,m):
                add(w,1<<(2+2*origin+m))
    return out


def authored_orbit(p,idx,expected):
    table=[]
    totals=Counter()
    discovered={}
    for j,slots in enumerate(p.groups):
        loc=local(p,j)
        table.append(loc)
        if not loc: continue
        states=np.asarray(list(loc),dtype=np.int32)
        flags=np.asarray(list(loc.values()))
        for m,w in enumerate(p.corners):
            if (m>>j)&1: continue
            batch=np.tile(w,(len(states),1))
            batch[:,slots]=states
            bills=p.account(batch)
            above=p.high(bills)
            totals['unique']+=len(states)
            totals['budget_ok']+=int(np.sum(bills[:,1]<=p.g.B))
            for field,tag in [('single',3),('script',60)]:
                b=(flags&tag)!=0
                totals[field]+=int(b.sum())
                totals[field+'_high']+=int(np.sum(above & b))
            for t in np.flatnonzero(above):
                route=tuple(batch[t].tolist())
                key=word_sha(route)
                assert key not in discovered
                discovered[key]=(j,m,int(flags[t]),bills[t].tolist())
                totals['high']+=1
    assert all(totals[k]==expected['statistics'].get(k,0) for k in set(totals)|set(expected['statistics']))
    return table,dict(totals),discovered


def projected(words,view):
    # One visible side is unchanged at each step. Use actual tuple equality.
    keys=[tuple(tuple(w[i] for i in slots) for slots in view) for w in words]
    seen={0}
    while True:
        extended=seen | {j for j,(x,y) in enumerate(keys)
                         if any(x==keys[h][0] or y==keys[h][1] for h in seen)}
        if extended==seen: return 1 in seen
        seen=extended


def projection(p,high,ref,report):
    seq=[p.a,p.b]+list(high.values())
    slots=[p.groups[x] for x in p.watch]
    touches=[[i+(p.ids[i]!=x) for i in p.joins] for x in p.watch]
    tests=dict(whole=projected(seq,slots),contact=projected(seq,touches),
               some_join=any(projected(seq,[[i],[i+1]]) for i in p.joins),
               head=projected(seq,[[c[0]] for c in slots]),
               tail=projected(seq,[[c[-1]] for c in slots]))
    for k,v in tests.items(): assert ref[k]==v
    assert tests['whole']==report['no_local_extension']
    if ref['id'] in FOCUS:
        totals=sum(projected(seq,([i],[j])) for i in slots[0] for j in slots[1])
        assert totals==ref['slot_refuted']
        tests.update(slot_pairs=len(slots[0])*len(slots[1]),slot_passages=totals)
        # Enumerate changing task comparisons on each side. Signature bitsets
        # index exactly those words that reverse the old comparison.
        out=[]
        for group in slots:
            keys=Counter()
            positions=[inv(w) for w in seq]
            for i,j in combinations(group,2):
                x,y=p.a[i],p.a[j]
                if positions[1][x]>positions[1][y]:
                    bits=sum(1<<h for h,rank in enumerate(positions) if rank[x]>rank[y])
                    keys[bits]+=1
            out.append(keys)
        # On two binary projections a single mixed direction suffices.
        actual=sum(c*d for bit,c in out[0].items() for flag,d in out[1].items() if bit!=flag)
        assert actual==report['order_refuted']
        tests.update(order_pairs=report['order_tests'],order_passages=actual)
    return tests


def movement(u,v):
    x,y=inv(u),inv(v)
    labels=x[list(v)]
    items=int(np.count_nonzero(x!=y))
    r=int(np.triu(labels[:,None]>labels[None,:],1).sum())
    # Compare by the next actual position in v, no implicit last-to-first arc.
    lost=int(np.count_nonzero(np.diff(labels)!=1))
    bounded=lost+int(u[0]!=v[0])+int(u[-1]!=v[-1])
    return [items,lost,r,bounded]


def cases165(p,high,loc):
    example=json.loads((ARCH/'example.json').read_text())
    named={key:tuple(map(int,(ARCH/'worked'/(key+'.txt')).read_text().split())) for key in example['routes']}
    assert named['A']==p.a and named['B']==p.b
    assert named['AB']==tuple(p.corners[2]) and named['BA']==tuple(p.corners[1])
    assert set(named.values())==set(map(tuple,p.corners))|set(high.values())
    assert p.k==2 and p.joins==[262] and max(p.groups[0])==262 and min(p.groups[1])==263
    assert p.g.B==example['budget'] and p.g.Q==example['base_milli']
    assert list(map(len,p.groups))==[example['first_size'],example['second_size']]
    frozen=set(zip(p.a,p.a[1:]))|set(zip(p.b,p.b[1:]))
    parentslots=[{x,y} for x,y in zip(p.a,p.b)]
    labels={}
    for name,w in named.items():
        h,c,r=map(int,p.account([w])[0])
        val=p.g.score((h,c,r))
        claim=example['routes'][name]
        assert claim['sha']==word_sha(w)
        assert [h,c,r]==[claim[k] for k in ('H','C','R')]
        assert c<=p.g.B and abs(val-D(claim['score']))<D('5e-67')
        slots=[j+1 for j,x in enumerate(w) if x not in parentslots[j]]
        arcs=sorted(set(zip(w,w[1:]))-frozen)
        assert slots==claim['new_positions'] and arcs==sorted(tuple(v) for v in claim['new_arcs'])
        assert list(w[262:264])==claim['join']
        labels[name]=dict(H=h,C=c,R=r,score=str(val),margin=str(val-p.low),
                          budget_slack=p.g.B-c,off_slots=slots,new_arcs=arcs,join=w[262:264])
    for x,y,g,r in example['physical_joins']:
        assert p.g.G[x,y]==g and p.g.R[x,y]==r
    assert named['P'][:263]==named['Q'][:263]
    assert named['P'][263:]==p.a[263:] and named['Q'][263:]==p.b[263:]
    steps=[movement(named[x],named[y]) for x,y in zip('APQ','PQB')]
    assert [s[:3] for s in steps]==example['steps']
    for x,y in [('P','A'),('Q','AB')]:
        diff=[labels[x][k]-labels[y][k] for k in ('H','C','R')]
        assert diff==example['delta']
    penalty=D(diff[1])/p.g.B+D(diff[2])/500000
    assert abs(penalty-D(example['penalty_change']))<D('1e-27')
    assert movement(p.a,p.b)[:3]==example['whole']
    assert [movement(p.a,named['AB'])[:3],movement(named['AB'],p.b)[:3]]==example['slot_steps']
    script=[p.view(p.b,0)]+list(fixed_script(p.view(p.b,0),p.view(p.a,0),False))
    paths=[]
    readings=['right\tstep\tH\tC\tR\tscore\tkept\tsha256']
    for rhs,tag in enumerate(['A','B']):
        origins=np.tile(p.corners[2*rhs],(len(script),1))
        origins[:,p.groups[0]]=script
        info=p.account(origins)
        v=[p.g.score(u) for u in info]
        for j,(w,z,s) in enumerate(zip(origins,info,v)):
            readings.append('\t'.join(map(str,[tag,j,*z,f'{s:.18f}',int(s>=p.low),word_sha(w)])))
        assert tuple(origins[315])==named['PQ'[rhs]]
        assert all(np.count_nonzero(origins[j]!=origins[j+1])==2 for j in range(len(origins)-1))
        truth=example['tracks'][rhs]
        assert len(v)==truth['positions'] and sum(q>=p.low for q in v)==truth['through_high']
        assert np.count_nonzero(info[:,1]>p.g.B)==truth['over_budget']==0
        for nums,key in [(v[:316],'first315_min'),(v[315:],'last177_min')]:
            assert abs(min(nums)-D(truth[key]))<D('5e-67')
        paths.append(dict(right=tag,first_min=str(min(v[:316])),last_min=str(min(v[315:])),
                          above=[i for i,x in enumerate(v) if x>=p.low]))
    jumps=[str(D(labels[y]['score'])-D(labels[x]['score'])) for x,y in zip('APQ','PQB')]
    return dict(routes=labels,steps=steps,score_changes=jumps,penalty_change=str(penalty),
                track=paths,all_edges=len(p.g.t),all_common=p.nc),'\n'.join(readings)+'\n'


def sources():
    index=read(PANEL/'observed.tsv')
    cert=read(PANEL/'certificates.tsv')
    logs={r['id']:r for r in rows(ARCH/'audit.jsonl')}
    labels={r['id']:r for r in json.loads((ARCH/'projection.json').read_text())['rows']}
    hits=defaultdict(dict)
    for r in rows(ARCH/'witnesses.jsonl'):
        assert r['word_sha'] not in hits[r['id']]
        hits[r['id']][r['word_sha']]=r
    high=defaultdict(dict)
    with gzip.open(ARCH/'high-words.tsv.gz','rt') as fp:
        for r in csv.DictReader(fp,delimiter='\t'):
            w=tuple(map(int,r['word'].split()))
            assert word_sha(w)==r['sha']
            high[int(r['id'])][r['sha']]=(w,D(r['score']))
    assert set(logs)==set(labels)=={i for i,r in enumerate(cert) if int(r['dip_seams'])}
    assert len(logs)==209
    assert set(high)<=set(logs) and set(hits)<=set(logs)
    orig=words()
    checked=0
    focus={}
    physical=[]
    inventory=[]
    totals=Counter()
    hs=set()
    prior=''
    for i in sorted(logs,key=lambda k:index[k]['case']):
        meta=index[i]
        case=meta['case']
        note=logs[i]
        assert all(str(meta[f])==str(note[f]) for f in ('case','arm','index'))
        assert all(meta[t]==cert[i][t] for t in ('case','arm','index','k'))
        a,b=(orig[case,meta[z]] for z in ('A','B'))
        if case!=prior:
            g=Graph(case,meta['graph'],a)
            prior=case
        assert g.sha==meta['graph']
        chosen=[j for j in range(int(meta['k'])) if (int(cert[i]['dip_mask'])>>j)&1]
        p=Pair(g,a,b,chosen)
        assert p.k==int(meta['k']) and list(p.watch)==note['watch'] and p.joins==note['joins']
        assert list(p.base)==note['low']
        assert set(high[i])==set(hits[i])
        projected_high={k:w for k,(w,_) in high[i].items()}
        verdict=projection(p,projected_high,labels[i],note)
        totals.update({k:int(v) for k,v in verdict.items() if isinstance(v,bool)})
        if projected_high:
            bills=p.account(list(projected_high.values()))
            assert p.high(bills).all()
        for (sha,w),vals in zip(projected_high.items(),bills if projected_high else []):
            kept=hits[i][sha]
            assert list(vals)==[kept[q] for q in ('H','C','R')]
            expected=g.score(vals)
            assert expected>=p.low and abs(expected-high[i][sha][1])<D('5e-67')
            assert int(vals[1])<=g.B
            base=p.corners[kept['others']]
            block=kept['block']
            assert all(x==y for t,x,y in zip(p.ids,w,base) if t!=block)
            assert p.view(w,block) not in (p.view(a,block),p.view(b,block))
            view,physical_hit,both=p.labels(w)
            assert physical_hit==('physical' in kept['types'])
            assert both==('all_physical' in kept['types'])
            if physical_hit:
                physical.append(dict(id=i,sha=sha,joins=p.joins,aligned=view,
                                     tasks=[w[t:t+2] for t in p.joins],
                                     margin=str(expected-p.low),budget_slack=g.B-int(vals[1])))
            checked+=1
            hs.add(sha)
        assert len(high[i])==note['statistics'].get('high',0)
        inventory.append(dict(id=i,name=case,watch=chosen,high=len(high[i]),**verdict))
        if i not in FOCUS: continue
        loc,counts,found=authored_orbit(p,i,note)
        assert set(found)==set(projected_high)
        for h,(j,m,badge,bill) in found.items():
            meta2=hits[i][h]
            assert (j,m,badge)==tuple(meta2[k] for k in ['block','others','badge'])
        focus[i]=dict(case=case,arm=meta['arm'],seed=meta['index'],graph=g.sha,original=g.raw,
                      a=meta['A'],b=meta['B'],n=g.n,k=p.k,watch=p.watch,
                      local=[len(x) for x in loc],joins=p.joins,common=p.nc,
                      dag=len(g.t),budget=g.B,threshold=str(p.low),**counts,**verdict)
        if i==165:
            worked,trajectory=cases165(p,projected_high,loc)
            anchor=(p,loc,projected_high)
    assert checked==1148 and len(hs)==1131
    assert {r['id'] for r in physical}==FOCUS
    assert focus[245]['a']==focus[389]['a'] and focus[245]['b']==focus[389]['b']
    summary=dict(verified=checked,distinct=len(hs),projections=dict(totals),focus=focus,
                 physical=physical,worked=worked)
    return summary,inventory,trajectory,anchor
