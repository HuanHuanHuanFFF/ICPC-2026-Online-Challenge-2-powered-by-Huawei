"""C52. Number of historical records actually needed when up to k consecutive jobs can move."""
from minimum import *

def width(v):
    levels=1
    while v:
        levels+=1
        v&=v>>1
    return levels

def expand(v,k):
    z=v
    for _ in range(k-1):
        v>>=1
        z|=v
    return z

def identifier(v):return ' '.join(map(str,v or []))
def count(v):return len(v) if v is not None else -1

def fixed(goal,base,case,runs,sha256):
    n=len(goal);rank=np.zeros(n+1,dtype=np.int16)
    expected=np.arange(1,n+1,dtype=np.int16);rank[goal]=expected
    need=mask(np.maximum.accumulate(rank[base])!=expected)
    assert need
    per={};trails={};term={}
    arc=np.zeros(n+1,dtype=bool);lastarc=arc.copy()
    allseen=0;endseen=0
    for r in runs:
        source=dict(master='focus' if r['seconds']=='300' else 'ref',repeat='repeat100',far900='far900',retry='farRetry')[r['batch']]
        p=old/'runs'/source/('__'.join(r[k] for k in ('case','version','seconds','seed'))+'.trz')
        meta=json.loads(p.with_suffix('.json').read_text());raw=p.read_bytes()
        assert sha(raw)==meta['trace_sha'] and meta['input_sha']==sha256
        a=np.frombuffer(zlib.decompress(raw),dtype=np.dtype([('t','<f8'),('loops','<i8'),('work','<i8'),('phase','<u2'),('a','<u2',n)]))
        j=int(r['j'])
        l=rank[a['a']]
        match=np.maximum.accumulate(l,axis=1)==expected
        changed=l[:,1:]==l[:,:-1]+1
        arc[l[:,:-1][changed]]=True
        lastarc[l[-1,:-1][changed[-1]]]=True
        here=mask(match.any(axis=0))&need;last=mask(match[-1])&need
        trails[here]=j;term[last]=j;allseen|=here;endseen|=last
        for h,b in enumerate(np.packbits(match,axis=1,bitorder='little')):
            v=int.from_bytes(b.tobytes(),'little')&need
            if v:per[v]=(j,h)
    assert all(not x or (x&~need)==0 for x in per)
    missing=need&~allseen
    stats=dict(kroot=width(need),kterminal=width(need&~endseen),karchive=width(missing),
        cuts=need.bit_count(),newcuts=missing.bit_count(),newarcs=n-1-int(arc.sum()),outside=n-1-int(lastarc.sum()),
        unstored=identifier([x+1 for x in bits(missing)]),novel=identifier(list(np.where(~arc[1:n])[0]+1)))
    return need,per,trails,term,stats

def compress(k,need,pool):
    g=need
    for i in range(1,k):g&=need>>i
    opts={expand(v,k)&g:t for v,t in pool.items()}
    sol,lb,N,steps=minimum(g,opts)
    if sol is None:
        assert width(need&~functools.reduce(int.__or__,pool,0))>k
    else:
        assert width(need&~functools.reduce(int.__or__,(v for v,t in pool.items() if t in sol),0))<=k
    return sol,lb

def check_wide():
    bp={r['case']:r for r in map(json.loads,(field/'frontier.jsonl').read_text().splitlines())}
    meta=read(out/'oldpairs.csv')
    prior={r['case']:r for r in read(out/'minimum.csv')}
    candidates={}
    for name in ['c39','c48','c50']:
        p=out/(name+'-verified.csv')
        if not p.exists():continue
        for x in read(p):
            c=x['case']
            assert c not in candidates or float(candidates[c][1]['score'])<float(x['score'])
            candidates[c]=(name,x)
    ans=[]
    for c,(name,r) in sorted(candidates.items()):
        goal=np.array(r['order'].split(),dtype=int)
        need,per,trails,term,stats=fixed(goal,bp[c]['order'],c,[q for q in meta if q['case']==c],r['input_sha'])
        assert stats['karchive']==dict(c39=1,c48=2,c50=3)[name]
        for k in [1,2,3,4,6,8]:
            a,lower=compress(k,need,per)
            b,_=compress(k,need,trails)
            d,_=compress(k,need,term)
            if k==1 and name=='c39':assert count(a)==int(prior[c]['minimum'])
            ans.append(dict(case=c,source=name,k=k,records=count(a),packing=count(lower),trails=count(b),terminal=count(d),
                chosen=identifier([f'{i}.{j}' for i,j in a or []]),packed=identifier(lower),**stats))
        print(c,name,stats['kroot'],stats['kterminal'],stats['karchive'],stats['newarcs'],flush=True)
    save(out/'width.csv',ans)
    for k in [1,2,3,4,6,8]:
        block=[r for r in ans if r['k']==k]
        print(k,*(dict(collections.Counter(r[s] for r in block)) for s in ['records','trails','terminal']))
if __name__=='__main__':check_wide()
