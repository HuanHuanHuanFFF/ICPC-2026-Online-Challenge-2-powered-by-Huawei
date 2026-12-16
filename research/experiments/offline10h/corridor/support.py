"""C54. Ask which specific observations are necessary to express a known target."""
from minimum import *
def coverage(rank,seq):
    n=len(rank)-1
    z=rank[seq]
    expected=np.arange(1,n+1,dtype=np.int16)
    seen=np.zeros((5,n),dtype=bool)
    observed=z[:,1:]==z[:,:-1]+1
    seen[0,z[:,:-1][observed]-1]=True
    seen[0,-1]=True
    seen[1]=(z==expected).any(axis=0)
    part=np.maximum.accumulate(z,axis=1)==expected
    seen[2]=part.any(axis=0)
    part[:,1:]&=part[:,:-1].copy()
    seen[3]=part.any(axis=0)
    part[:,1:]&=part[:,:-1].copy()
    seen[4]=part.any(axis=0)
    assert ((~seen[4])|seen[3]).all() and ((~seen[3])|seen[1]).all()
    assert ((~seen[4,1:])|seen[0,:-1]).all()
    return seen
def inspect(case,entry,base,meta,name):
    goal=np.array(entry['order'].split(),dtype=int)
    rank=np.zeros(len(goal)+1,dtype=np.int16);rank[goal]=np.arange(1,len(goal)+1)
    root=coverage(rank,np.array([base['order']]))
    states={k:root.copy() for k in ['champion','terminals','each32','short','all']}
    for r in meta:
        source=dict(master='focus' if r['seconds']=='300' else 'ref',repeat='repeat100',far900='far900',retry='farRetry')[r['batch']]
        p=old/'runs'/source/('__'.join(r[k] for k in ('case','version','seconds','seed'))+'.trz')
        index=json.loads(p.with_suffix('.json').read_text());raw=p.read_bytes()
        assert sha(raw)==index['trace_sha'] and index['input_sha']==entry['input_sha']
        seq=np.frombuffer(zlib.decompress(raw),dtype=np.dtype([('t','<f8'),('loops','<i8'),('work','<i8'),('phase','<u2'),('a','<u2',len(goal))]))['a']
        allrows=coverage(rank,seq)
        states['all']|=allrows
        states['terminals']|=coverage(rank,seq[-1:])
        states['each32']|=coverage(rank,seq[-32:])
        if r['seconds']=='5' and r['version']=='AL262':states['short']|=allrows
    attrs='arc slot prefix move transition'.split()
    return [dict(case=case,origin=name,material=kind,**dict(zip(attrs,(~h).sum(axis=1)))) for kind,h in states.items()]
def check():
    a={r['case']:r for r in map(json.loads,(field/'frontier.jsonl').read_text().splitlines())}
    wide={x['case']:x for x in read(out/'width.csv') if x['k']=='3'}
    runs=read(out/'oldpairs.csv');best={};ans=[]
    for label in ['c39','c48','c50']:
        for r in read(out/(label+'-verified.csv')):best[r['case']]=(label,r)
    assert set(best)==set(wide)
    for case,(label,r) in sorted(best.items()):
        frames=inspect(case,r,a[case],[z for z in runs if z['case']==case],label)
        for z in frames:
            if z['material']=='all':assert z['arc']==int(wide[case]['newarcs']) and z['prefix']==int(wide[case]['newcuts'])
            if z['material']=='terminals':assert z['arc']==int(wide[case]['outside'])
        ans+=frames
    save(out/'support.csv',ans)
    for tag in ['champion','terminals','each32','short','all']:
        rows=[r for r in ans if r['material']==tag]
        print(tag,*[(x,sum(r[x]==0 for r in rows),sum(r[x] for r in rows)) for x in 'arc slot prefix move transition'.split()])
if __name__=='__main__':check()
