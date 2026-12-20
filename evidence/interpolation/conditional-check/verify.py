"""Independent archived conditional-controls check. No optimizer or production analysis imported."""
import os
for name in ('OPENBLAS_NUM_THREADS','OMP_NUM_THREADS','MKL_NUM_THREADS','NUMEXPR_NUM_THREADS'):
    os.environ[name]='1'
from collections import Counter,defaultdict
from decimal import Decimal as D, getcontext
from functools import lru_cache
from hashlib import sha256
from random import Random
import csv
import json
import io
import sys
import numpy as np
from endpoints import HERE,ATLAS,ROOT,SOURCE,ORDER,RUNS,SEED,load,data,predefined,manifest,archived_bench

getcontext().prec=82
TRIALS=256
TALLY=Counter()
NEAR=[]
COMPONENTS=[]


def digest(content):
    return sha256(content).hexdigest()


def raw_bench(item):
    path=ROOT/'build'/'cf2291'/(item['name']+'.in')
    if path.exists():
        blob=path.read_bytes()
    else:
        sys.path.insert(0,str(SOURCE))
        from family import family
        blob=family(item['name'].split('-')[1],item['seed']).encode('ascii')
        if digest(blob)!=item['sha256']:
            blob=blob.replace(b'\n',b'\r\n')
    assert digest(blob)==item['sha256']
    return blob


class Graph:
    """Read original matrices on the milli-grid, independent of the production Graph class."""
    def __init__(self,blob):
        self.sha=digest(blob)
        rows=blob.splitlines()
        n,self.initial,self.limit=map(int,rows[0].split())
        self.n=n
        tasks=[r.split() for r in rows[1:1+n]]
        self.q=sum(int(D(r[0].decode('ascii'))*1000) for r in tasks)
        self.denom=self.q+100000*(n-1)
        self.o,self.p,self.out=np.array([[0,0,0]]+[list(map(int,r[1:])) for r in tasks],dtype=np.int64).T
        def matrix(start,cap):
            buf=b' '.join(rows[start:start+n])
            x=np.fromstring(buf,dtype=np.float64,sep=' ').reshape(n,n)*1000
            scaled=np.rint(x).astype(np.int32)
            assert np.max(abs(scaled-x))<1e-7 and not scaled.diagonal().any()
            assert scaled.max()<=cap and scaled.min()>=0
            return np.pad(scaled,((1,0),(1,0)))
        self.gain=matrix(n+1,100000)
        self.risk=matrix(2*n+1,1000)
        off=1+3*n
        m=int(rows[off])
        self.from_,self.to=np.array([x.split() for x in rows[off+1:off+1+m]],dtype=np.int32).reshape(-1,2).T
        self.l,self.r=np.array([x.split() for x in rows[off+1+m:]],dtype=np.int32).T
        assert len(self.l)==n

    def points(self,c,h,r):
        if c>self.limit: return D(0)
        return D(100)*int(h)/self.denom*(-D(int(r))/500000).exp()*(-D(int(c))/self.limit).exp()

    def complete_row_permutation(self,draw,parents):
        # Images of target columns are donor columns. Close every directed
        # path into a cycle. Disjoint cycles already present need no changes.
        gain,risk=self.gain.copy(),self.risk.copy()
        assignments={}
        for x,row in draw.items():
            image=dict(row)
            assert len(image)==len(row)==len(set(image.values()))
            for start in sorted(set(image)-set(image.values())):
                end=start
                while end in image: end=image[end]
                image[end]=start
            assert set(image)==set(image.values()) and x not in image
            assert all((x,y) not in parents for y in image)
            for target,donor in image.items():
                gain[x,target]=self.gain[x,donor]
                risk[x,target]=self.risk[x,donor]
            def row_pairs(G,R):
                return Counter(zip(G[x,1:].tolist(),R[x,1:].tolist()))
            assert row_pairs(gain,risk)==row_pairs(self.gain,self.risk)
            assignments[x]=sorted(image.items())
        assert not gain.diagonal().any() and not risk.diagonal().any()
        for x,y in parents:
            assert (gain[x,y],risk[x,y])==(self.gain[x,y],self.risk[x,y])
        return gain,risk,assignments


def scheduled_draws(g,e,rng):
    # Derive the ordered injection with an explicit uniform integer rejection
    # stream. Both population and remaining eligibility are independently built.
    pool={x:set(range(1,g.n+1))-{x} for x in e.wants}
    for x,y in e.parents:
        if x in pool: pool[x].remove(y)
    columns={}
    for x in sorted(pool):
        choices=sorted(pool[x])
        count=len(choices)
        assert count>21 and len(e.wants[x]) in (1,2)
        draws=[]
        for _ in range(TRIALS):
            donors=[]
            for dst,_ in e.wants[x]:
                assert dst in pool[x]
                while True:
                    index=rng.getrandbits(count.bit_length())
                    if index<count and choices[index] not in donors:
                        break
                donors.append(choices[index])
                TALLY['assignments']+=1
                TALLY['identity_assignment']+=int(dst==donors[-1])
            draws.append(donors)
        columns[x]=np.asarray(draws,dtype=np.int32)
        TALLY['two_target_rows']+=int(len(e.wants[x])==2)
    return columns


def actual_draw(e,columns,run):
    return {x:[(dst,int(col[run,j])) for j,(dst,_) in enumerate(e.wants[x])]
            for x,col in columns.items()}


def account(g,e,physical):
    """Assemble complete words and price each physical matrix with the original tokens."""
    size=1<<e.k
    bits=np.asarray([1<<s if s>=0 else 0 for s in e.ids],dtype=np.int32)
    left=np.asarray(e.word_a,dtype=np.int32)
    right=np.asarray(e.word_b,dtype=np.int32)
    matrices={-1:(g.gain,g.risk),**physical}
    ledger={i:np.empty((size,3),dtype=np.int64) for i in matrices}
    hits={x:np.empty((len(q),size),np.bool_) for x,q in e.wants.items()}
    ids=np.arange(1,g.n+1,dtype=np.int32)
    for lo in range(0,size,512):
        hi=min(lo+512,size)
        order=np.where(np.arange(lo,hi,dtype=np.int32)[:,None]&bits,right,left)
        reverse=np.zeros((hi-lo,g.n+1),np.int32)
        reverse[np.arange(hi-lo)[:,None],order]=ids
        assert np.all(reverse[:,1:]>=g.l) and np.all(reverse[:,1:]<=g.r)
        assert np.all(reverse[:,g.from_]<reverse[:,g.to])
        output=g.o[order]
        length=g.initial+np.cumsum(output,axis=1)-output
        cost=(length*g.p[order]+output*g.out[order]).sum(axis=1)
        for run,(S,R) in matrices.items():
            ledger[run][lo:hi,0]=cost
            ledger[run][lo:hi,1]=g.q+S[order[:,:-1],order[:,1:]].sum(axis=1)
            ledger[run][lo:hi,2]=R[order[:,:-1],order[:,1:]].sum(axis=1)
        # Use actual positions of the source and destination tasks, not a
        # bit-pair activation rule from the study being checked.
        for x,options in e.wants.items():
            for j,(y,slot) in enumerate(options):
                hits[x][j,lo:hi]=(reverse[:,x]+1==reverse[:,y])
                assert np.array_equal(hits[x][j,lo:hi],(order[:,slot]==x)&(order[:,slot+1]==y))
    for x in hits:
        assert np.all(hits[x].sum(axis=0)<=1)
        assert np.all(hits[x].sum(axis=1)==size//4)
    base=ledger[-1]
    for key in ledger:
        assert np.array_equal(ledger[key][[0,-1]],base[[0,-1]])
    assert max(base[0,0],base[-1,0])<=g.limit and min(base[:,1])>0
    return ledger,{x:[np.flatnonzero(q) for q in hits[x]] for x in hits}


def packed(boolean):
    return int.from_bytes(np.packbits(boolean,bitorder='little').tobytes(),'little')


@lru_cache(None)
def planes(k):
    # Axis i alternates runs of size 2**i, starting in the lower half.
    n=1<<k
    return [(d,((1<<n)-1)//((1<<d)+1)) for d in (1<<i for i in range(k))]


def walk(k,active):
    # One state bit per vertex in one trial. Sweep coordinates until the
    # start component stops changing. Both directions are allowed.
    seen=1
    target=1<<((1<<k)-1)
    assert active&seen and active&target
    while not seen&target:
        prior=seen
        for d,lower in planes(k):
            adj=((seen&lower)<<d)|((seen>>d)&lower)
            seen|=adj&active
        if seen==prior: return False
    return True


def cuts_for(e):
    coords={(min(e.ids[i],e.ids[i+1]),max(e.ids[i],e.ids[i+1])) for i in e.arcs}
    return {pair:planes(e.k)[pair[0]][1]^planes(e.k)[pair[1]][1] for pair in sorted(coords)}


class Threshold:
    def __init__(self,g,e,ledger):
        self.g=g
        self.e=e
        self.base=ledger
        self.cuts=cuts_for(e)
        self.good=ledger[:,0]<=g.limit
        self.start=g.points(*ledger[0])
        self.end=g.points(*ledger[-1])
        self.low=min(self.start,self.end)
        self.anchor=ledger[0 if self.start<=self.end else -1].tolist()
        self.fee=(ledger[:,0]-self.anchor[0])/g.limit
        self.min_nonzero=D('Infinity')

    def classify(self,h,r,trial=None):
        # Remove the endpoint scale analytically. Near 0, use an independent
        # 82-digit expression, or exact integer arithmetic for equal quality.
        c0,h0,r0=self.anchor
        assert h.min()>0
        change=np.log1p((h-h0)/h0)-self.fee-(r-r0)/500000
        allowed=(change>=0)&self.good
        close=np.flatnonzero((abs(change)<=1e-10)&self.good)
        for ii in close:
            C,H,R=int(self.base[ii,0]),int(h[ii]),int(r[ii])
            if H==h0:
                diff=(c0-C)*500000+(r0-R)*self.g.limit
                allowed[ii]=diff>=0
                TALLY['exact_ties']+=int(diff==0)
            else:
                points=self.g.points(C,H,R)
                assert abs(points-self.low)>D('1e-60')
                allowed[ii]=points>self.low
                self.min_nonzero=min(self.min_nonzero,abs(points-self.low))
                TALLY['high_precision']+=1
                if trial is not None:
                    NEAR.append(dict(group=self.e.tag,name=self.e.name,trial=trial,mask=int(ii),
                                     candidate=[C,H,R],anchor=self.anchor,
                                     score_diff=str(points-self.low),allowed=bool(allowed[ii])))
        mask=packed(allowed)
        lost=not walk(self.e.k,mask)
        locked=[pair for pair,mixed in self.cuts.items() if mask&mixed==0]
        assert not locked or lost
        return lost,locked,mask

    def depth(self,table):
        # Confirm higher barriers on the original and extreme controls.
        # The integer ranking quantum is 10^-17 log unit.
        cost,H,R=table.T
        scale=10**17
        uniq,inv=np.unique(H,return_inverse=True)
        @lru_cache(None)
        def key(h):
            return int(D(int(h)).ln()*scale)
        scaled=np.fromiter((key(t) for t in uniq),dtype=np.int64)
        fee=np.fromiter((int(c)*scale//self.g.limit if ok else 0
                         for c,ok in zip(cost,self.good)),dtype=np.int64)
        z=scaled[inv]-fee-R*(scale//500000)
        viable=np.flatnonzero(self.good)
        order=viable[np.argsort(z[viable])]
        for i in np.flatnonzero(np.diff(z[order])<=4):
            a,b=order[i:i+2]
            assert H[a]==H[b] and (int(cost[a])-int(cost[b]))*500000==(int(R[b])-int(R[a]))*self.g.limit
            assert z[a]==z[b]
        ceiling=min(z[0],z[-1])
        reached=packed((z>=ceiling)&self.good)
        if walk(self.e.k,reached): return D(0),0,0
        lo,hi=0,int(np.searchsorted(z[order],ceiling))
        assert hi and walk(self.e.k,packed(self.good))
        while lo+1<hi:
            mid=(lo+hi)//2
            if walk(self.e.k,packed((z>=z[order[mid]])&self.good)): lo=mid
            else: hi=mid
        index=order[lo]
        strict=packed((z>z[index])&self.good)
        available=packed((z>=z[index])&self.good)
        gap=self.low-self.g.points(*table[index])
        assert gap>D('1e-50')
        assert walk(self.e.k,available) and not walk(self.e.k,strict)
        lock=sum(not reached&m for m in self.cuts.values())
        tight=sum(not strict&m for m in self.cuts.values())
        return gap,lock,tight


def hexmask(n):
    return format(n,'064x')


def compare(calc,ref):
    assert calc.keys()==ref.keys(),(calc.keys(),ref.keys())
    for key,v in calc.items():
        if str(v)==ref[key]: continue
        if key in {'start','end','difference','depth'}:
            assert abs(v-D(ref[key]))<D('5e-56'),(key,v,ref[key])
        elif key in {'gap','best','worst'}:
            assert D(v)==D(ref[key]),(key,v,ref[key])
        else:
            raise AssertionError((key,v,ref[key]))


def trace(check,table,trial,active,blocked):
    """Second traversal for physical samples. Visit vertices explicitly."""
    e=check.e
    g=check.g
    c,h,r=table.T
    points=100*(h/g.denom)*np.exp(-r/500000)*np.exp(-c/g.limit)
    good=(c<=g.limit)&(points>=float(check.low))
    for j in np.flatnonzero((c<=g.limit)&(np.abs(points-float(check.low))<1e-9)):
        good[j]=g.points(*table[j])>=check.low
    assert packed(good)==active
    eligible=np.flatnonzero(good)
    certified=sorted({tuple(sorted(e.ids[j:j+2])) for j in e.arcs
                      if np.array_equal((eligible>>e.ids[j])&1,(eligible>>e.ids[j+1])&1)})
    assert blocked==certified
    trail={0:0}
    queue=[0]
    target=len(table)-1
    for u in queue:
        for j in range(e.k):
            v=u^(1<<j)
            if good[v] and v not in trail:
                trail[v]=u
                queue.append(v)
    assert (target in trail)==walk(e.k,active)
    path=[]
    if target in trail:
        path=[target]
        while path[-1]:
            path.append(trail[path[-1]])
        path.reverse()
    COMPONENTS.append(dict(group=e.tag,name=e.name,trial=trial,route=path,
                           size=len(trail),closed=digest(np.asarray(sorted(trail),dtype='<i4').tobytes())))


def verify_near(g,e,columns):
    for item in NEAR:
        if (item['group'],item['name'])!=e.key: continue
        if item['trial']>=0:
            G,R,edits=g.complete_row_permutation(actual_draw(e,columns,item['trial']),e.parents)
        else:
            G,R,edits=g.gain,g.risk,{}
        seq=[b if u>=0 and (item['mask']>>u)&1 else a for u,a,b in zip(e.ids,e.word_a,e.word_b)]
        tokens=g.initial
        cost=0
        for v in seq:
            cost+=tokens*int(g.p[v])+int(g.o[v])*int(g.out[v])
            tokens+=int(g.o[v])
        h=g.q+sum(int(G[x,y]) for x,y in zip(seq,seq[1:]))
        r=sum(int(R[x,y]) for x,y in zip(seq,seq[1:]))
        assert item['candidate']==[cost,h,r]
        item.update(moved=edits,word=digest((' '.join(map(str,seq))+'\n').encode('ascii')))


def stage(g,e,chosen,rng,samples):
    columns=scheduled_draws(g,e,rng)
    physical={}
    assignments={}
    if chosen:
        for t in RUNS:
            S,R,edits=g.complete_row_permutation(actual_draw(e,columns,t),e.parents)
            assignments[t]=edits
            physical[t]=(S,R)
    extra={}
    if e.calibration:
        for label,best in ((-2,True),(-3,False)):
            S,R=g.gain.copy(),g.risk.copy()
            for x,options in e.wants.items():
                for y,_ in options:
                    S[x,y]=100000 if best else 0
                    R[x,y]=0 if best else 1000
            extra[label]=(S,R)
    ledger,indices=account(g,e,{**physical,**extra})
    base=ledger[-1]
    check=Threshold(g,e,base)
    loss,cert,tight=check.depth(base)
    raw,locks,rawmask=check.classify(base[:,1],base[:,2],-1)
    assert raw==(loss>0) and len(locks)==cert
    replay=sha256()
    pattern=certpattern=0
    for trial in range(256):
        h,r=base[:,1].copy(),base[:,2].copy()
        for x,donors in columns.items():
            for j,(dst,_) in enumerate(e.wants[x]):
                take=indices[x][j]
                y=int(donors[trial,j])
                h[take]+=int(g.gain[x,y])-int(g.gain[x,dst])
                r[take]+=int(g.risk[x,y])-int(g.risk[x,dst])
        bad,blocked,active=check.classify(h,r,trial) if columns else (raw,locks,rawmask)
        replay.update(active.to_bytes((len(base)+7)//8,'little'))
        pattern+=int(bad)<<trial
        certpattern+=int(bool(blocked))<<trial
        if trial in physical:
            # Check every integer entry after moving whole donor rows.
            actual=ledger[trial]
            assert np.array_equal(h,actual[:,1]) and np.array_equal(r,actual[:,2])
            assert np.array_equal(base[:,0],actual[:,0])
            assert check.classify(actual[:,1],actual[:,2])==(bad,blocked,active)
            trace(check,actual,trial,active,blocked)
            rec=dict(group=e.tag,name=e.name,trial=trial,permutation=assignments[trial],
                     corners=len(base),ledger=digest(actual.astype('<i8',copy=False).tobytes()),
                     active=digest(active.to_bytes((len(base)+7)//8,'little')),
                     kept=active.bit_count(),dip=int(bad),locked=blocked)
            samples.append(rec)
    verify_near(g,e,columns)
    if e.calibration:
        best=check.depth(ledger[-2])[0]
        worst=check.depth(ledger[-3])[0]
        diff=abs(check.start-check.end)
        obs=dict(name=e.name,kind=e.tag,k=e.k,seams=len(e.arcs),start=check.start,end=check.end,
                 gap_bin=sum(diff>=D(q) for q in ['0.01','0.1','1']),depth=loss,
                 mixed2=cert,tight2=tight,best=round(best,24),worst=round(worst,24),
                 null_count=pattern.bit_count(),nullmask=hexmask(pattern))
    else:
        obs=dict(group=e.tag,name=e.name,k=e.k,seams=len(e.arcs),gap=round(loss,24),
                 difference=abs(check.start-check.end),observed=int(raw),cert=int(bool(locks)),
                 seed=e.digest,count=pattern.bit_count(),cert_count=certpattern.bit_count(),
                 mask=hexmask(pattern),cert_mask=hexmask(certpattern))
    return obs,dict(tag=e.tag,name=e.name,seams=len(e.arcs),k=e.k,
                    endpoint_a=e.a_hash,endpoint_b=e.b_hash,graph=e.graph_sha,
                    physical=int(chosen),true_dip=int(raw),orig_cert=cert,orig_tight=tight,
                    true_gap=str(round(loss,24)),dips=pattern.bit_count(),
                    certified=certpattern.bit_count(),control_dip=hexmask(pattern),
                    control_cert=hexmask(certpattern),eligible_sha=replay.hexdigest(),
                    trial_donors=digest(b''.join(d.astype('<i4',copy=False).tobytes()
                                               for d in columns.values())))


def published(rows):
    result={}
    for label in ['record','4','6','H','P','all']:
        source=[row for row in rows if row['seams'] and (label=='all' or row['group']==label)]
        frequencies=Counter()
        changed=0
        for row in source:
            for j in range(256):
                dip=(int(row['mask'],16)>>j)&1
                changed+=dip!=row['observed']
                frequencies[j]+=dip
        ordered=sorted(frequencies.values())
        result[label]=dict(with_seams=len(source),observed=sum(r['observed'] for r in source),
                           observed_cert=sum(r['cert'] for r in source),
                           null=sum(ordered)/256,null_cert=sum(r['cert_count'] for r in source)/256,
                           q025_q975=[ordered[6],ordered[-7]],changed=changed/256)
    return result


def calibrated(rows):
    result={}
    labels=['','S','Z']+[k for k,_,_ in ORDER]+['S_k3','Z_k3']+['gap'+str(i) for i in range(4)]
    for label in labels:
        if label.startswith('gap'):
            cohort=[r for r in rows if r['gap_bin']==int(label[3:])]
        elif label.endswith('_k3'):
            cohort=[r for r in rows if r['k']>=3 and r['kind'][0]==label[0]]
        else:
            cohort=[r for r in rows if r['kind'].startswith(label)]
        touch=[r for r in cohort if r['seams']>0]
        votes=[sum((int(r['nullmask'],16)>>j)&1 for r in touch) for j in range(256)]
        result[label]=dict(total=len(cohort),with_seam=len(touch),
                           dip=sum(r['depth']>0 for r in cohort),
                           dip_seam=sum(r['depth']>0 for r in touch),
                           dip_cert=sum(bool(r['mixed2']) for r in cohort),
                           tight_cert=sum(bool(r['tight2']) for r in cohort),
                           force_best=sum(r['best']>0 for r in cohort),
                           force_worst=sum(r['worst']>0 for r in cohort),
                           null=sum(votes),null_range=[min(votes),max(votes)])
    return result


def outcome(entries):
    selected=predefined(entries)
    assert (HERE/'selection.tsv').read_bytes()==manifest(entries,selected)
    old={(r['group'],r['name']):r for r in load(SOURCE/'conditional.tsv')}
    new={(r['kind'],r['name']):r for r in load(SOURCE/'calibration.tsv')}
    assert len(old)==727 and len(new)==216
    # Processing in graph order is arbitrary in the old per-pair stream.
    # Preserve the unmodified bench order and the nine within-graph labels.
    old_inputs=sorted((e for e in entries if not e.calibration),key=lambda e:e.graph)
    bench_inputs=[e for e in entries if e.calibration]
    bench={i['name']:i for i in archived_bench()}
    rng=Random(SEED)
    rows=[]
    samples=[]
    prev=''
    records=[]
    calibrations=[]
    for e in old_inputs+bench_inputs:
        if prev!=e.graph:
            if e.calibration:
                inputs=raw_bench(bench[e.graph])
            else:
                cache=ROOT/'build'/'given-routes'
                origin=cache/('probes' if e.tag=='record' else 'dev')/(e.graph+'.in')
                from native_input import native_bytes
                inputs,_=native_bytes(origin.read_bytes(),e.word_a)
            g=Graph(inputs)
            prev=e.graph
            print('graph',prev,'complete_before',len(rows),flush=True)
        assert g.sha==e.graph_sha and len(e.ids)==g.n
        try:
            current=rng if e.calibration else Random(int(e.digest,16))
            checked,details=stage(g,e,e.key in selected,current,samples)
            ref=(new if e.calibration else old).pop(e.key)
            compare(checked,ref)
        except Exception:
            print('first discrepancy:',e.key,flush=True)
            raise
        (calibrations if e.calibration else records).append(checked)
        rows.append(details)
    assert not old and not new and len(samples)==4*len(selected)
    p,c=published(records),calibrated(calibrations)
    assert p==json.loads((SOURCE/'conditional.json').read_bytes())
    assert c==json.loads((SOURCE/'calibration.json').read_bytes())
    summary=dict(entries=len(entries),populated=sum(bool(e.arcs) for e in entries),
                 controls=256*len(entries),perturbed=256*sum(bool(e.arcs) for e in entries),
                 corners=sum(1<<e.k for e in entries),
                 physical_pairs=len(selected),physical_replays=len(samples),
                 physical_corners=sum(s['corners'] for s in samples),
                 physical_with_seams=sum(bool(e.arcs) for e in entries if e.key in selected),
                 stats=dict(TALLY),conditional=p,calibration=c)
    body=io.StringIO()
    writer=csv.DictWriter(body,fieldnames=list(rows[0]),delimiter='\t',lineterminator='\n')
    writer.writeheader();writer.writerows(rows)
    return {'summary.json':(json.dumps(summary,indent=2)+'\n').encode('utf-8'),
            'physical.jsonl':''.join(json.dumps(r,separators=(',',':'))+'\n' for r in samples).encode(),
            'replay.tsv':body.getvalue().encode('utf-8'),
            'paths.jsonl':''.join(json.dumps(r,separators=(',',':'))+'\n' for r in COMPONENTS).encode(),
            'boundary.json':(json.dumps(NEAR,indent=2)+'\n').encode()}


if __name__=='__main__':
    for name,content in outcome(list(data())).items():
        if sys.argv[1:]==['--record'] and not (HERE/name).exists(): (HERE/name).write_bytes(content)
        else: assert (HERE/name).read_bytes()==content
        print(name,digest(content))
