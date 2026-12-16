"""C55. Blind archive one-way feasibility checks against the C50 restricted frontier."""
from support import *
def check_all():
    originals={x['case']:x for x in map(json.loads,(field/'frontier.jsonl').read_text().splitlines())}
    parents=read(out/'oldpairs.csv')
    checks={x['case']:x for x in read(out/'c50.csv')}
    assert set(checks)==set(originals) and len(checks)==64
    remains={x['case']:x for x in read(out/'c51.csv')}
    goals={c:('H5',r) for c,r in originals.items()}
    for name in ['c39','c48','c50']:
        for x in read(out/(name+'-verified.csv')):
            c=x['case']
            assert float(x['score'])>float(goals[c][1]['score']) and x['input_sha']==originals[c]['input_sha']
            goals[c]=(name,x)
    best={c:float(x['score']) for c,(_,x) in goals.items()}
    for name in ['portfolio','c37','c38','c47','c53']:
        for x in read(out/(name+'-verified.csv')):
            c=x['case']
            if float(x['score'])>best[c]+1.e-8:print('independent better',name,c,x['score'],best[c])
    allrows=[];front=[]
    for c,(label,goal) in sorted(goals.items()):
        z=checks[c]
        assert abs(best[c]-float(z['root']))<1.e-8
        assert (z['certified']=='1')^(c in remains)
        if c in remains:
            assert remains[c]['diff']==z['difference'] and int(remains[c]['runner'])<=0 and int(remains[c]['degree'])==3
        order=goal['order'] if label=='H5' else list(map(int,goal['order'].split()))
        target=np.asarray(order,dtype=int);n=len(target);rank=np.zeros(n+1,dtype=np.int16)
        assert sorted(order)==list(range(1,n+1));rank[target]=np.arange(1,n+1)
        tags=['single32','single','short5','short15','to25','to100','all']
        seen={t:np.zeros((5,n),dtype=bool) for t in tags}
        counts=collections.Counter()
        for r in parents:
            if r['case']!=c:continue
            source=dict(master='focus' if r['seconds']=='300' else 'ref',repeat='repeat100',far900='far900',retry='farRetry')[r['batch']]
            p=old/'runs'/source/('__'.join(r[k] for k in ('case','version','seconds','seed'))+'.trz')
            index=json.loads(p.with_suffix('.json').read_text());raw=p.read_bytes()
            assert sha(raw)==index['trace_sha'] and index['input_sha']==goal['input_sha']
            seq=np.frombuffer(zlib.decompress(raw),dtype=np.dtype([('t','<f8'),('loops','<i8'),('work','<i8'),('phase','<u2'),('a','<u2',n)]))['a']
            h=coverage(rank,seq)
            subset=['all'];seconds=int(r['seconds'])
            if seconds<=100:subset.append('to100')
            if seconds<=25:subset.append('to25')
            if seconds==5:
                subset.append('short15')
                if r['version']=='AL262':
                    subset.append('short5')
                    if r['seed']=='7189214737':
                        subset.append('single');counts['single32']+=1
                        seen['single32']|=coverage(rank,seq[-32:])
            for name in subset:
                seen[name]|=h;counts[name]+=1
        assert [counts[k] for k in tags[:5]]==[1,1,5,15,21]
        attrs='arc slot prefix move transition'.split()
        starter=float(originals[c]['score'])
        front.append(dict(case=c,origin=label,original=starter,score=best[c],gain=best[c]-starter,input_sha=goal['input_sha'],certificate='c51' if c in remains else 'c50'))
        for i,t in enumerate(tags):
            h=seen[t]
            if i:assert ((~seen[tags[i-1]])|h).all()
            assert t!='all' or h[0].all() and h[1].all()
            allrows.append(dict(case=c,origin=label,stage=t,n=n,count=counts[t],**dict(zip(attrs,(~h).sum(axis=1)))))
    save(out/'limits.csv',allrows);save(out/'frontier-index.csv',front)
    print('restricted score increase',sum(x['gain'] for x in front),collections.Counter(x['origin'] for x in front))
    for tag in tags:
        rows=[r for r in allrows if r['stage']==tag]
        print(tag,*[(x,int(sum(r[x]==0 for r in rows)),int(sum(r[x] for r in rows))) for x in attrs])
if __name__=='__main__':check_all()
