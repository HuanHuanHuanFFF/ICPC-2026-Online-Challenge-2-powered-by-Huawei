"""Fixed native endpoint measurements on the H/P records and grid-valued controls."""
import os
for key in ('OMP_NUM_THREADS','OPENBLAS_NUM_THREADS','MKL_NUM_THREADS','NUMEXPR_NUM_THREADS'):
    os.environ[key]='1'
import sys
from collections import Counter,defaultdict
import csv
import io
from decimal import Decimal as D
from hashlib import sha256
import json
from pathlib import Path
import numpy as np

sys.dont_write_bytecode=True
from independent import HERE, REFERENCE, split, direct, check_edges, word_sha, logarithm, reachable
sys.path.insert(0,str(REFERENCE.parent/'given-routes'))
from given_routes import Graph
from native_input import native_bytes

NAMES = ('real','add','floor','ceil','mid_floor','mid_ceil')
SCALE=10**17


class Data:
    """Raw task arrays, retaining one-based task labels."""
    def __init__(self,g):
        self.g=g
        self.open=np.asarray(g.O,dtype=np.int64)
        self.in_price=np.asarray(g.p,dtype=np.int64)
        self.own=np.asarray(g.q,dtype=np.int64)*self.open
        self.l,self.r=np.asarray(g.windows,dtype=np.int32).T
        self.x,self.y=np.asarray(g.edges,dtype=np.int32).reshape(-1,2).T
        self.G=np.asarray(g.G,dtype=np.int32)*2
        self.R=np.asarray(g.R,dtype=np.int32)*2
        self.den=sum(g.quality)+100000*(g.n-1)
        assert sum(g.quality)==g.Q and self.den>0
        assert not self.G.diagonal().any() and not self.R.diagonal().any()


def evaluate(data,a,b,expected=None):
    """Materialize both physical matrices per calibration, then score every specified mask."""
    g=data.g
    labels,raw,prefix=split(a,b)
    k=max(labels)+1
    assert 0<=k<=17
    edges=[]
    count=Counter()
    protected=set(zip(a,a[1:])) | set(zip(b,b[1:]))
    entries=set()
    maps=[(data.G,data.R)] + [(data.G.copy(),data.R.copy()) for _ in NAMES[1:]]
    for i in range(g.n-1):
        x,y=labels[i:i+2]
        if min(x,y)<0 or x==y: continue
        edges.append((x,y))
        ab=(a[i],b[i+1])
        ba=(b[i],a[i+1])
        for entry in (ab,ba):
            assert entry not in protected and entry not in entries and entry[0]!=entry[1]
            entries.add(entry)
        for j,(matrix,cap) in enumerate(((g.G,100000),(g.R,1000))):
            s=matrix[a[i]][a[i+1]]+matrix[b[i]][b[i+1]]
            p=s+matrix[ab[0]][ab[1]]-matrix[ba[0]][ba[1]]
            nearest=max(2*max(0,s-cap),min(p,2*min(s,cap)))
            count['clip_gain' if j==0 else 'clip_risk']+=(nearest!=p)
            count['off_grid']+=nearest%2
            for z,t in enumerate((nearest,nearest//2*2,(nearest+1)//2*2,s//2*2,(s+1)//2*2),1):
                assert 0<=t<=2*cap and 0<=2*s-t<=2*cap
                assert z==1 or t%2==0
                maps[z][j][ab]=t
                maps[z][j][ba]=2*s-t
    check_edges(k,edges)
    assert len(entries)==2*len(edges)
    rows=np.empty((1<<k,1+2*len(NAMES)),dtype=np.int64)
    bit=np.array([0 if x<0 else 1<<x for x in labels],dtype=np.int32)
    A,B=np.array(a,dtype=np.int32),np.array(b,dtype=np.int32)
    ids=np.arange(1,g.n+1,dtype=np.int32)
    for low in range(0,len(rows),512):
        high=min(len(rows),low+512)
        masks=np.arange(low,high,dtype=np.int32)[:,None]
        w=np.where(masks & bit,B,A)
        ranks=np.zeros((len(w),g.n+1),dtype=np.int32)
        ranks[np.arange(len(w))[:,None],w]=ids
        assert np.all(ranks[:,1:]>0)
        assert np.all(ranks[:,1:]>=data.l[1:]) and np.all(ranks[:,1:]<=data.r[1:])
        assert np.all(ranks[:,data.x]<ranks[:,data.y])
        opens=data.open[w]
        tokens=g.L+np.cumsum(opens,axis=1)-opens
        rows[low:high,0]=np.sum(tokens*data.in_price[w]+data.own[w],axis=1)
        u,v=w[:,:-1],w[:,1:]
        for j,(gain,risk) in enumerate(maps):
            rows[low:high,2*j+1]=2*g.Q+gain[u,v].sum(axis=1)
            rows[low:high,2*j+2]=risk[u,v].sum(axis=1)
    assert np.min(rows[:,1::2])>0 and np.min(rows[:,2::2])>=0
    for ix,word in [(0,a),(-1,b)]:
        c,h,r=direct(g,word)
        assert c<=g.B and rows[ix,0]==c
        assert np.all(rows[ix,1::2]==h) and np.all(rows[ix,2::2]==r)
    assert np.all(rows[:,5:]%2==0)
    if expected is not None:
        # Old ledger ordering: true, add, unclipped, symmetric, low, high, floor, ceil.
        assert np.array_equal(rows[:,:9],expected[:,[0,1,2,3,4,13,14,15,16]])
    coeff=rows.copy()
    for i in range(k):
        chunks=coeff.reshape((-1,2,1<<i,rows.shape[1]))
        chunks[:,1]-=chunks[:,0]
    switches=np.arange(1<<k,dtype=np.int32)
    higher=(switches & (switches-1))!=0
    assert not coeff[higher,0].any() and not coeff[higher,3:].any()
    unique=sorted(set((1<<x)|(1<<y) for x,y in edges))
    active=np.flatnonzero(higher & ((coeff[:,1]!=0)|(coeff[:,2]!=0)))
    assert set(active.tolist()).issubset(unique)
    meta=dict(k=k,raw=raw,prefix=prefix,corners=len(rows),illegal=int((rows[:,0]>g.B).sum()),
              seams=len(edges),cuts=len(unique),nonzero=len(active),off_grid=int(count['off_grid']>0),
              clip_gain=count['clip_gain'],clip_risk=count['clip_risk'],
              ledger=sha256(rows.astype('<i8',copy=False).tobytes()).hexdigest())
    return rows,meta,unique


def thresholds(data,rows,meta,cuts,old=False):
    """Rank finite readings with verified separation, then check each Boolean threshold."""
    g=data.g
    k=meta['k']
    allowed=rows[:,0]<=g.B
    prices=np.fromiter((int(c)*SCALE//g.B if ok else 0 for c,ok in zip(rows[:,0],allowed)),
                       dtype=np.int64,count=len(rows))
    labels=np.arange(len(rows),dtype=np.int32)
    def point(i,j):
        c,h,r=int(rows[i,0]),int(rows[i,2*j+1]),int(rows[i,2*j+2])
        return D(50)*h/data.den*(-D(c)/g.B-D(r)/1000000).exp()
    low=min(point(0,0),point(-1,0))
    meta.update(start=str(round(point(0,0),24)),end=str(round(point(-1,0),24)))
    if not old: assert point(-1,0)>point(0,0)
    for j,name in enumerate(NAMES):
        h=rows[:,2*j+1]
        r=rows[:,2*j+2]
        hs,inverse=np.unique(h,return_inverse=True)
        # The log is evaluated at 78 digits. Dropping each fractional part after
        # scaling changes the rank by less than 2. Check every neighboring rank.
        lg=np.fromiter((int(logarithm(int(x))*SCALE) for x in hs),dtype=np.int64,count=len(hs))
        z=lg[inverse]-prices-r*(SCALE//1000000)
        z[~allowed]=np.iinfo(np.int64).min//2
        order=np.argsort(z)
        order=order[allowed[order]]
        diffs=np.diff(z[order])
        for pos in np.flatnonzero(diffs<=4):
            a,b=order[pos:pos+2]
            assert h[a]==h[b] and int(rows[a,0]-rows[b,0])*1000000==int(r[b]-r[a])*g.B
            assert z[a]==z[b]
        if len(diffs) and (diffs>0).any():
            meta['min_step']=min(meta.get('min_step',2**63),int(diffs[diffs>0].min()))
        floor=min(z[0],z[-1])
        def connects(t,mono):
            bits=int.from_bytes(np.packbits(z>=t,bitorder='little').tobytes(),'little')
            return reachable(k,bits,mono)
        def threshold(mono):
            if connects(floor,mono):
                return floor,low
            left,right=0,int(np.searchsorted(z[order],floor))
            assert right and connects(z[order[0]],mono)
            while left+1<right:
                mid=(left+right)//2
                if connects(z[order[mid]],mono): left=mid
                else: right=mid
            q=order[left]
            return z[q],point(q,j)
        zm,pm=threshold(True)
        zr,pr=(zm,pm) if zm==floor else threshold(False)
        assert zm<=zr<=floor and pm<=pr<=low
        meta[name+'_m']=str(round(low-pm,24))
        meta[name+'_r']=str(round(low-pr,24))
        assert (D(meta[name+'_r'])>0)==(zr<floor)
        if j==0:
            meta['display_r']=str(round(low,10)-round(pr,10))
            caps=[]
            for mask in cuts:
                mixed=(labels&mask)
                witnesses=np.where((mixed!=0)&(mixed!=mask)&allowed)[0]
                assert len(witnesses)
                arg=witnesses[np.argmax(z[witnesses])]
                assert z[arg]>=zr
                caps.append((z[arg],mask,int(arg)))
            meta['dip_seams']=sum(bool(cap<floor) for cap,_,_ in caps)
            meta['exact_seams']=sum(bool(cap==zr<floor) for cap,_,_ in caps)
            meta['best_cut']=meta['best_arg']='na'
            meta['lo_minus_cut']='na'
            if caps:
                _,mask,arg=min(caps)
                meta.update(best_cut=mask,best_arg=arg,lo_minus_cut=str(round(low-point(arg,j),24)))
    return meta


def stats(entries):
    ret=dict(total=len(entries),corners=sum(r['corners'] for r in entries),
             unverified=0,k=dict(sorted(Counter(r['k'] for r in entries).items())),
             illegal=sum(r['illegal'] for r in entries),
             budget_sensitive=sum(r['illegal']>0 for r in entries),
             min_step_units=min(r['min_step'] for r in entries if 'min_step' in r),
             off_grid=sum(r['off_grid'] for r in entries),
             clip_gain=sum(r['clip_gain'] for r in entries),clip_risk=sum(r['clip_risk'] for r in entries),
             with_seam=sum(bool(r['cuts']) for r in entries),
             dip_seam=sum(bool(r['dip_seams']) for r in entries),
             exact_seam=sum(bool(r['exact_seams']) for r in entries),
             display=sum(D(r['display_r'])>0 for r in entries),
             largest=str(max(D(r['real_r']) for r in entries)))
    for label in NAMES:
        ret[label]=dict(monotone=sum(D(r[label+'_m'])>0 for r in entries),
                        returns=sum(D(r[label+'_r'])>0 for r in entries),
                        improved=sum(D(r[label+'_m'])>D(r[label+'_r']) for r in entries),
                        removed=sum(D(r['real_r'])>0==D(r[label+'_r']) for r in entries),
                        created=sum(D(r['real_r'])==0<D(r[label+'_r']) for r in entries))
    return ret


def writeout(label,entries,report):
    buf=io.StringIO()
    cols=list(dict.fromkeys(k for item in entries for k in item))
    writer=csv.DictWriter(buf,fieldnames=cols,delimiter='\t',lineterminator='\n',restval='na')
    writer.writeheader()
    writer.writerows(entries)
    for file,data in [(label+'.tsv',buf.getvalue().encode()),
                      (label+'.json',(json.dumps(report,indent=2)+'\n').encode())]:
        print(file,sha256(data).hexdigest())
        if '--record' in sys.argv: (HERE/file).write_bytes(data)
        else: assert (HERE/file).read_bytes()==data


def legacy():
    import gzip
    from given_routes import panels
    with gzip.open(HERE/'corners.tsv.gz','rt',encoding='ascii') as fp:
        stored=iter(fp)
        next(stored)
        original={(r['case'],r['arm'],r['index']):r for r in
                  csv.DictReader((REFERENCE/'observed.tsv').read_text().splitlines(),delimiter='\t')}
        gen=iter(csv.DictReader((HERE/'pairs.tsv').read_text().splitlines(),delimiter='\t'))
        entries=[]
        for tag in ('probes','dev'):
            for case in panels(tag,native=True):
                d=Data(case.graph)
                for arm in ([4] if tag=='probes' else [4,6]):
                    for i,a,b in case.pairs(arm):
                        ref=next(gen)
                        assert ref['case']==case.name and ref['index']==str(i)
                        assert ref['A']==word_sha(a) and ref['B']==word_sha(b)
                        assert ref['graph']==case.sha256
                        lines=[next(stored) for _ in range(int(ref['corners']))]
                        assert sha256(''.join(lines).encode()).hexdigest()==ref['corners_sha256']
                        expected=np.array([[int(x) for x in row.split()[2:]] for row in lines],dtype=np.int64)
                        table,meta,cuts=evaluate(d,a,b,expected)
                        report=thresholds(d,table,meta,cuts,True)
                        check=original.pop((ref['case'],ref['arm'],ref['index']))
                        for key in ('k','prefix','raw','corners','illegal','clip_gain','clip_risk','off_grid'):
                            assert str(report[key])==(check if key in ('prefix','raw') else ref)[key]
                        for mode in ('real','add','floor','ceil'):
                            for suffix in ('_m','_r'):
                                assert D(report[mode+suffix])==D(ref[mode+suffix])
                        entries.append(dict(pair=ref['pair'],case=case.name,arm=ref['arm'],index=i,**report))
        assert next(gen,None) is None and next(stored,None) is None and not original and len(entries)==433
        writeout('physical',entries,stats(entries))


def holdout():
    sys.path.insert(0,str(REFERENCE.parent/'receipt-audit'/'circle-review'))
    from pairs import additions,archives,inputs
    meta={}
    frames=list(additions(meta))
    assert len(frames)==294
    files,_=archives()
    raw=inputs(files)
    del files
    old=list(csv.DictReader((HERE/'pairs.tsv').read_text().splitlines(),delimiter='\t'))
    original={r['graph'] for r in old}
    endpoints={(r['graph'],r[x]) for r in old for x in ('A','B')}
    links={(r['graph'],*sorted((r['A'],r['B']))) for r in old}
    stages=defaultdict(dict)
    entries=[]
    changes={}
    bycase=defaultdict(list)
    for tags,a,b in frames:
        bycase[tags['case']].append((tags,a,b))
    for name,items in sorted(bycase.items()):
        payload,changed=native_bytes(raw[name],items[0][1])
        digest=sha256(payload).hexdigest()
        changes[name]=dict(raw=sha256(raw[name]).hexdigest(),native=digest,diagonal=changed)
        g=Graph.parse(payload)
        d=Data(g)
        for tags,a,b in items:
            u,v=word_sha(a),word_sha(b)
            key=(name,tags['panel'],tags['arm'],tags['stage'])
            stages[key][tags['member']]=(u,v)
            table,record,cuts=evaluate(d,a,b)
            result=thresholds(d,table,record,cuts)
            entries.append(dict(**tags,graph=digest,source=u,target=v,n=g.n,budget=g.B,
                                old_graph=int(digest in original),old_source=int((digest,u) in endpoints),
                                old_target=int((digest,v) in endpoints),
                                old_pair=int((digest,*sorted((u,v))) in links),**result))
        print(name,len(entries),flush=True)
    assert len(stages)==147 and all(x['H'][1]==x['P'][1] for x in stages.values())
    report={'inputs':changes,'raw_records':meta,
            'stages':len(stages),'same_source':sum(x['H'][0]==x['P'][0] for x in stages.values()),
            'distinct_unordered':len({(x['graph'],*sorted((x['source'],x['target']))) for x in entries})}
    for key in ('H','P'):
        sub=[x for x in entries if x['member']==key]
        assert len(sub)==147 and len({r['source']+r['target'] for r in sub})==147
        part=stats(sub)
        part.update({k:sum(x[k] for x in sub) for k in ('old_graph','old_source','old_target','old_pair')})
        report[key]=part
        print(key,part)
    writeout('holdout',entries,report)


if __name__=='__main__':
    if sys.argv[1:2]==['holdout']: holdout()
    elif sys.argv[1:2]==['legacy']: legacy()
    else: raise SystemExit('select legacy or holdout')
