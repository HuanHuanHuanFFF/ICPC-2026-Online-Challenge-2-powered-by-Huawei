"""Rebuild the explicit tables in this note and check with two existing readers."""
from hashlib import sha256
from itertools import combinations
from pathlib import Path
import json
import sys

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[1]
INPUT = HERE/'inputs'
sys.path.insert(0,str(ROOT/'structural-discovery'/'scripts'))
sys.path.insert(0,str(ROOT/'given-routes'))
from judge import Instance
from native_input import native_bytes


def number(milli):
    i,r = divmod(milli,1000)
    return f'{i}.{r:03d}' if r else str(i)


def certify(name,t,active,expected_count,expected_floor,prices=None,budget=10**15):
    n = len(t)
    s = tuple(range(1,n+1))
    arcs = [(x,y) for x,y in combinations(s,2) if t.index(x)<t.index(y)]
    bands = [sorted((x,t.index(x)+1)) for x in s]
    items = prices if prices else [(0,1)]*n
    data = [f'{n} 1 {budget}']+[f'0 {o} {p} 1' for o,p in items]
    data += [' '.join(number(active.get((x,y),0)) for y in s) for x in s]
    data += [' '.join('0' for _ in s) for _ in s]
    data += [str(len(arcs))]+[f'{x} {y}' for x,y in arcs]+[f'{x} {y}' for x,y in bands]
    raw = ('\n'.join(data)+'\n').encode('ascii')
    assert all(native_bytes(raw,w)==(raw,(0,0)) for w in (s,t))
    path = INPUT/(name+'.in')
    assert path.read_bytes()==raw
    problem = Instance(path)
    # Assign tasks to their allowed slots in increasing interval length.
    # The independent reader checks every complete assignment and every edge.
    line = [0]*n
    levels = {}
    order = sorted(s,key=lambda v:bands[v-1][1]-bands[v-1][0])
    def visit(i):
        if i==n:
            value = problem.judge(' '.join(map(str,line)))
            if value['valid']:
                assert value['risk_milli']==0
                levels[tuple(line)] = value
            return
        x = order[i]
        a,b = bands[x-1]
        for pos in range(a-1,b):
            if line[pos]==0:
                line[pos]=x
                visit(i+1)
                line[pos]=0
    visit(0)
    assert len(levels)==expected_count
    # Independent graph connectivity at each score threshold via union of components.
    def value(w):
        return -levels[w]['cost'] if prices else levels[w]['quality_milli']
    groups = {}
    for w in sorted(levels,key=value,reverse=True):
        groups[w] = {w}
        for i,j in combinations(range(n),2):
            v = list(w)
            v[i],v[j]=v[j],v[i]
            v=tuple(v)
            if v in groups and groups[v] is not groups[w]:
                union = groups[v]|groups[w]
                for u in union:
                    groups[u]=union
        if s in groups and t in groups[s]:
            assert value(w)==expected_floor
            return dict(name=name,n=n,second=t,sha256=sha256(raw).hexdigest(),
                        words=len(levels),endpoint_points=[f"{levels[v]['score']:.10f}" for v in (s,t)],
                        floor_points=f"{levels[w]['score']:.10f}",floor_cost=levels[w]['cost'],
                        floor_gain_milli=levels[w]['quality_milli'])
    raise AssertionError(name)


def run():
    report = []
    fixtures = json.loads((HERE/'margins.json').read_text(encoding='utf-8'))
    for row in fixtures['examples']:
        for i,mat in enumerate(row['matrices']):
            gains = {(x+1,y+1):1000*v for x,r in enumerate(mat) for y,v in enumerate(r) if v}
            report.append(certify(row['label']+'_'+str(i),tuple(row['second_endpoint']),gains,
                                  row['full_count'],row['floors'][i]*1000))
    for p in [1,50000]:
        core = {(6,7):p,(3,8):p,(3,4):100000-p,(6,1):100000-p,(6,5):100000-p}
        for j,gate in enumerate(({(1,3):100000,(4,6):100000},{(1,6):100000,(4,3):100000})):
            report.append(certify(f'profile_{p}_{j}',(4,2,6,1,5,3,8,7),core|gate,12,(p,100000)[j]))
    report.append(certify('chain_3',(3,5,1,6,2,4),
                          {(2,3):100000,(5,1):100000,(4,5):100000,(6,2):100000},18,0))
    report.append(certify('pivot',(2,3,1),{(i,j):100000 for i in (1,2,3) for j in (1,2,3) if i!=j},
                          3,-15021154,[(50000,10000),(745,1),(0,148)],15021154))
    report.append(certify('central',(3,4,1,2),
                          {(i,j):100000 for i in range(1,5) for j in range(1,5) if i!=j},6,-2000170002,
                          [(50000,1),(0,10000)]*2,2000170002))
    return report


if __name__=='__main__':
    data = run()
    for row in data:
        print(row['name'],row['words'],row['endpoint_points'],row['floor_points'])
    assert Path(__file__).with_suffix('.json').read_text(encoding='utf-8')==json.dumps(data,indent=2)+'\n'
