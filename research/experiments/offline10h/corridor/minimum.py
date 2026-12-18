"""Exact post-hoc coverage for the designated best order in the raw prefix union."""
from scan import *
import json,functools

def bits(v):
    while v:
        b=v&-v
        yield b.bit_length()-1
        v^=b
def maximal(row):
    found=[]
    for v in sorted(set(row),key=lambda x:(-x.bit_count(),x)):
        if v and not any(v&~u==0 for u in found):found.append(v)
    return found
def minimum(need,choices):
    if not need:return [],[],0,0
    options=maximal(choices)
    by={i:0 for i in bits(need)}
    for j,v in enumerate(options):
        for i in bits(v):by[i]|=1<<j
    if not all(by.values()):return None,None,len(options),0
    order=sorted(by,key=lambda i:by[i].bit_count())
    def packing(v):
        x=[];used=0
        for i in order:
            if v>>i&1 and not used&by[i]:x.append(i);used|=by[i]
        return x
    @functools.cache
    def visit(v):
        if not v:return ()
        lb=len(packing(v))
        p=next(i for i in order if v>>i&1)
        prefixes=maximal([options[j]&v for j in bits(by[p])])
        best=None
        for q in prefixes:
            full=next(j for j in bits(by[p]) if options[j]&v==q)
            rem=v&~q
            if best is not None and 1+len(packing(rem))>=len(best):continue
            z=(full,)+visit(rem)
            if best is None or len(z)<len(best):best=z
            if len(best)==lb:break
        return best
    sol=visit(need)
    witness=[choices[options[j]] for j in sol]
    disjoint=packing(need)
    merged=0
    for j in sol:merged|=options[j]
    assert merged==need
    # Every original option hits at most one packed cut, not just the maximal options.
    mask=sum(1<<x for x in disjoint)
    assert all((v&mask).bit_count()<=1 for v in choices)
    return witness,[i+1 for i in disjoint],len(options),visit.cache_info().currsize
def mask(x):return int.from_bytes(np.packbits(x,bitorder='little').tobytes(),'little')
def run(case,row,meta,front):
    goal=np.array(row['order'].split(),dtype=int)
    n=len(goal);rank=np.empty(n+1,dtype=np.uint16)
    expected=np.arange(1,n+1,dtype=np.uint16)
    rank[goal]=expected
    need=mask(np.maximum.accumulate(rank[front['order']])!=expected)
    assert need
    want=list(bits(need));per={};trails={};term={};sources={};available={}
    absolute=np.full(n,np.inf);relative=absolute.copy();suffix=absolute.copy()
    tmax=absolute.copy()
    total=0
    for r in meta:
        source=dict(master='focus' if r['seconds']=='300' else 'ref',repeat='repeat100',far900='far900',retry='farRetry')[r['batch']]
        p=old/'runs'/source/('__'.join(r[k] for k in ('case','version','seconds','seed'))+'.trz')
        index=json.loads(p.with_suffix('.json').read_text());raw=p.read_bytes()
        assert sha(raw)==index['trace_sha'] and index['input_sha']==row['input_sha']
        a=np.frombuffer(zlib.decompress(raw),dtype=np.dtype([('t','<f8'),('loops','<i8'),('work','<i8'),('phase','<u2'),('a','<u2',n)]))
        j=int(r['j']);total+=len(a);sources[j]=a
        match=np.maximum.accumulate(rank[a['a']],axis=1)==expected
        ok=match.any(axis=0)
        first=a['t'][match.argmax(axis=0)]
        absolute=np.minimum(absolute,np.where(ok,first,np.inf))
        relative=np.minimum(relative,np.where(ok,first/int(r['seconds']),np.inf))
        suffix=np.minimum(suffix,np.where(ok,1+match[::-1].argmax(axis=0),np.inf))
        tmax=np.minimum(tmax,np.where(ok,int(r['seconds']),np.inf))
        v=mask(ok)&need;trails[v]=j;available[j]=v
        terminal=mask(match[-1])&need;term[terminal]=j
        for h,b in enumerate(np.packbits(match,axis=1,bitorder='little')):
            g=int.from_bytes(b.tobytes(),'little')&need
            if g:per[g]=(j,h)
    a,pa,na,sa=minimum(need,per)
    b,pb,nb,sb=minimum(need,trails)
    c,pc,nc,sc=minimum(need,term)
    assert b and a and all(np.isfinite(v[want]).all() for v in [absolute,relative,suffix,tmax])
    # Direct sorted-prefix check of each selected witness, independent of max-prefix criterion.
    for i in want:
        key=set(goal[:i+1])
        assert any(set(sources[j]['a'][t,:i+1])==key for j,t in a)
        assert any(available[j]>>i&1 for j in b)
    attr=dict(case=case,cuts=len(want),total=total,patterns=len(per),maximal=na,states=sa,minimum=len(a),packing=len(pa),paths=len(b),pathlb=len(pb),terminals=len(c) if c else -1,last=int(max(suffix[want])),time=max(absolute[want]),progress=max(relative[want]),budget=int(max(tmax[want])),donors=' '.join(f'{j}.{i}' for j,i in a),lower=' '.join(map(str,pa)),trajectories=' '.join(map(str,b)),lowerTraj=' '.join(map(str,pb)),lastOnly=' '.join(map(str,c or [])))
    print(case,*[attr[k] for k in ['cuts','patterns','maximal','states','minimum','packing','paths','pathlb','terminals','last','time','budget']],flush=True)
    return attr
def check():
    bp={r['case']:r for r in map(json.loads,(field/'frontier.jsonl').read_text().splitlines())}
    v=read(out/'c39-verified.csv');meta=read(out/'oldpairs.csv')
    rows=[]
    for r in v:
        c=r['case'];rows.append(run(c,r,[q for q in meta if q['case']==c],bp[c]))
    save(out/'minimum.csv',rows)
    print('results',len(rows),'exact packing',sum(r['packing']==r['minimum'] for r in rows))
    for k in ['minimum','paths','terminals','last','budget']:
        print(k,sorted(collections.Counter(r[k] for r in rows).items()))
if __name__=='__main__':check()
