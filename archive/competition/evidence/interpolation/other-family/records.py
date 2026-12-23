"""Frozen old output words. No solver execution or label re-ordering."""
from pathlib import Path
from hashlib import sha256
import gzip
import csv
import json
import sys
from family import family, names

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[2]
sys.path.insert(0,str(HERE.parent))
from slots import decompose, seams, route_sha
from given_routes import Graph
from native_input import native_bytes
from route_sources import verified

SERIES = [
    ('schedule', 'p1', 'p2'),
    ('schedule', 'p2', 'p3'),
    ('schedule', 'joined', 'three'),
    ('schedule', 'one', 'three'),
    ('schedule', 'one', 'repeat'),
    ('zeroStudy', 'construct', 'beam'),
    ('zeroStudy', 'beam', 'sa_raw'),
    ('zeroStudy', 'sa_raw', 'sa'),
    ('zeroStudy', 'climb_raw', 'climb')]
PAIRS = {('S'+str(i+1) if i<5 else 'Z'+str(i-4)): (f'{kind}-{l}',f'{kind}-{r}')
         for i,(kind,l,r) in enumerate(SERIES)}
NAMES = sorted(set().union(*map(set, PAIRS.values())))


def original():
    for rep in (0,1):
        for i,name in enumerate(names):
            tag='bench'+str(rep)+'-'+name
            raw=ROOT/'build'/'cf2291'/tag
            data=raw.with_suffix('.in').read_bytes()
            seed=287840+rep*100+i
            assert all(raw.with_suffix(f'.{n}.out').is_file() for n in NAMES)
            files={key:raw.with_suffix(f'.{key}.out').read_bytes() for key in NAMES}
            yield dict(name=tag,seed=seed,sha256=sha256(data).hexdigest(),
                       raw_sha={k:sha256(v).hexdigest() for k,v in files.items()},
                       routes={k:v.decode('ascii') for k,v in files.items()})


def generate(rec):
    tag=rec['name']
    raw=family(tag.split('-')[1],rec['seed']).encode('ascii')
    if sha256(raw).hexdigest()!=rec['sha256']:
        raw=raw.replace(b'\n',b'\r\n')
    return verified(raw,rec['sha256'])


def panels(local=False):
    rows=json.loads(gzip.decompress((HERE/'routes.json.gz').read_bytes()))
    assert len(rows)==24
    for rec in rows:
        tag=rec['name']
        data=verified((ROOT/'build'/'cf2291'/(tag+'.in')).read_bytes(),rec['sha256']) if local else generate(rec)
        routes={k:tuple(map(int,verified(v.encode('ascii'),rec['raw_sha'][k]).split()))
                for k,v in rec['routes'].items()}
        data,fix=native_bytes(data.replace(b'\r\n',b'\n'),routes[NAMES[0]])
        assert fix==(0,0) or list(fix)==[0,0]
        g=Graph.parse(data)
        for name,r in routes.items():
            assert g.judge(r).legal,(tag,name)
        yield tag,g,routes


def check(local=False):
    rows=[]
    for tag,g,routes in panels(local):
        for arm,(x,y) in PAIRS.items():
            a,b=routes[x],routes[y]
            cycles,groups,who=decompose(a,b)
            rows.append(dict(case=tag,pair=arm,left=route_sha(a),right=route_sha(b),
                             n=g.n,s=len(cycles),k=len(groups),corners=2**len(groups),seams=len(seams(who))))
    out=HERE/'structure.tsv'
    with out.open('w',encoding='utf8',newline='') as f:
        w=csv.DictWriter(f,fieldnames=rows[0],delimiter='\t',lineterminator='\n')
        w.writeheader()
        w.writerows(rows)
    print(len(rows),max(x['k'] for x in rows),sum(x['corners'] for x in rows))
    print([x for x in rows if x['k']>=18][:5])


if __name__=='__main__':
    if sys.argv[1:]==['freeze-local']:
        assert not (HERE/'routes.json.gz').exists()
        (HERE/'routes.json.gz').write_bytes(gzip.compress(
            json.dumps(list(original()),separators=(',',':')).encode('ascii'),mtime=0))
    check(sys.argv[1:]==['local'])
