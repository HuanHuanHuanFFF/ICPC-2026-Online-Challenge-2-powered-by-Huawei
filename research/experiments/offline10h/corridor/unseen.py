"""C56. Frozen ranking controls for arcs never used by a single short run."""
from scan import *
from drive import run
import json
def build():
    original={x['case']:x for x in map(json.loads,(field/'frontier.jsonl').read_text().splitlines())}
    target={c:q['order'] for c,q in original.items()}
    for tag in ['c39','c48','c50']:
        for r in read(out/(tag+'-verified.csv')):target[r['case']]=list(map(int,r['order'].split()))
    source={x['case']:x for x in read(out/'oldpairs.csv') if x['version']=='AL262' and x['seconds']=='5' and x['seed']=='7189214737'}
    missing={x['case']:x for x in read(out/'limits.csv') if x['stage']=='single'}
    with (out/'unseen.txt').open('w') as f:
        for case,seq in sorted(target.items()):
            s=source[case];n=len(seq)
            p=old/'runs/ref'/('__'.join(s[k] for k in ('case','version','seconds','seed'))+'.trz')
            index=json.loads(p.with_suffix('.json').read_text());raw=p.read_bytes()
            assert sha(raw)==index['trace_sha'] and index['input_sha']==original[case]['input_sha']
            a=np.frombuffer(zlib.decompress(raw),dtype=np.dtype([('t','<f8'),('loops','<i8'),('work','<i8'),('phase','<u2'),('a','<u2',n)]))['a']
            freq=np.zeros((n+1,n+1),dtype=bool)
            freq[a[:,:-1],a[:,1:]]=True
            x,y=np.nonzero(freq)
            print(case,n,missing[case]['arc'],len(x),file=f)
            print(*seq,file=f);print(*a[-1],file=f)
            print(' '.join(map(str,x*(n+1)+y)),file=f)
    exe=out/'unseen.exe'
    assert not run(['g++','-std=gnu++23','-O3','unseen.cpp','-o',str(exe)],28)
    assert not run([str(exe),str(out/'AL262-roots'),str(out/'unseen.txt'),str(out/'unseen.csv')],38)
def check():
    a=read(out/'unseen.csv');summary=[]
    for model in range(6):
        for k in [1,3,10]:
            x=[r for r in a if int(r['model'])==model and int(r['k'])==k]
            assert len(x)==64
            v=lambda name:np.array([float(r[name]) for r in x])
            r=dict(model=model,k=k,n=len(x),missing=v('missing').sum(),tested=v('eligible').sum(),proposed=v('picks').sum(),hit=v('found').sum(),exact=(v('found')==v('missing')).sum(),ms=(v('geometry')+v('compute')+v('rank')).mean()/1.e6)
            summary.append(r);print(*(round(float(y),5) for y in list(r.values())))
    save(out/'unseen-summary.csv',summary)
if __name__=='__main__':
    if '--build' in sys.argv:build()
    check()
