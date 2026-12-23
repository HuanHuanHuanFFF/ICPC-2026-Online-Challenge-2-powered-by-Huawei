"""Independent physical-slot check of the author's fixed nested-budget examples."""
from hashlib import sha256
from pathlib import Path
import json
import sys

HERE = Path(__file__).resolve().parent
EVIDENCE = HERE.parents[1]
DATA = EVIDENCE/'interpolation'/'nested-budget'
sys.path.insert(0,str(EVIDENCE/'structural-discovery'/'scripts'))
from judge import Instance


def fee_test(nest,values):
    n = 2*len(values)
    pairs = [(i,n-1-i) if nest else (2*i,2*i+1) for i in range(n//2)]
    jobs = [None]*n
    for c,(left,right) in reversed(list(zip(values,pairs))):
        inside = jobs[left+1:right]
        P = sum(p for _,p in inside)
        W = sum(x for x,_ in inside)
        d = (abs(c)+W+P)//(P+1)
        x = d*(P+1)-abs(c)-W
        two = [(x,1),(x+d,2)]
        assert 0<=x<=P and x+d<=50000 and (not P or d<=37500)
        jobs[left],jobs[right] = two if c>=0 else reversed(two)

    def direct(w):
        tokens,c=200000,0
        for i in w:
            o,p=jobs[i]
            c += tokens*p + o*10000
            tokens += o
        assert 1<=c<=10**15
        return c

    start=list(range(n))
    c0=direct(start)
    for i,j in enumerate(pairs):
        a,b=j
        w=start.copy()
        w[a],w[b]=w[b],w[a]
        assert direct(w)-c0==values[i]
    w=start.copy()
    change=0
    for i in list(range(0,n//2,2))+list(range(1,n//2,2)):
        a,b=pairs[i]
        w[a],w[b]=w[b],w[a]
        change += values[i]
        assert direct(w)-c0==change
    return c0,direct(w)


def verify(ref):
    path = DATA/(f"comb-{ref['s']}.in" if ref['s'] in (8,10) else 'dense.in')
    assert sha256(path.read_bytes()).hexdigest()==ref['sha256']
    p = Instance(path)
    n = p.n
    pairs = sorted({(a-1,b-1) for a,b in p.windows})
    assert sorted(i for pair in pairs for i in pair)==list(range(n))
    bits = [(1<<i)|(1<<j) for i,j in pairs]
    last = (1<<len(pairs))-1
    def physical(flips):
        w=list(range(1,n+1))
        for i in flips:
            x,y=pairs[i]
            w[x],w[y]=w[y],w[x]
        return p.judge(' '.join(map(str,w)))
    zero=physical([])
    end=physical(range(len(pairs)))
    assert zero['valid'] and end['valid'] and end['cost']==zero['cost']==p.B
    coeff = [physical([i])['cost']-p.B for i in range(len(pairs))]
    assert coeff==ref['c']
    def losses(colors):
        broken = ((colors^(colors>>1)) & ((1<<(n-1))-1)).bit_count()
        assert broken%2==0
        return broken//2
    c=h=peak=natural_peak=0
    trajectory=ref['natural']['flips']
    assert sorted(trajectory)==list(range(len(pairs)))
    totals=[0]
    for i in trajectory:
        h^=bits[i]
        natural_peak=max(natural_peak,losses(h))
        totals.append(totals[-1]+coeff[i])
    at=totals.index(max(totals))
    changed=trajectory[at:]+trajectory[:at]
    h=0
    for j,i in enumerate(changed,1):
        c+=coeff[i]
        h^=bits[i]
        raw=physical(changed[:j])
        assert c<=0 and raw['valid'] and raw['cost']==p.B+c
        assert raw['risk_milli']==2000*losses(h)
        assert raw['quality_milli']==100000*(n-1-2*losses(h))
        peak=max(peak,losses(h))
    assert (natural_peak,peak)==(2,4)
    result = dict(n=n,natural=natural_peak,rotation=peak)
    for layer in ref.get('caps',[]):
        cap=layer['cap']
        for name in ('monotone','backtrack'):
            reached = {0}
            stack = [(0,0,0)]
            while stack:
                active,colors,cost = stack.pop()
                for j,pair in enumerate(bits):
                    mask=1<<j
                    if name=='monotone' and active & mask:
                        continue
                    other=active^mask
                    if other in reached:
                        continue
                    new_cost=cost+(coeff[j] if other & mask else -coeff[j])
                    if new_cost<=0 and losses(colors^pair)<=cap:
                        reached.add(other)
                        stack.append((other,colors^pair,new_cost))
            word=' '.join(map(str,sorted(reached))).encode('ascii')
            assert sha256(word).hexdigest()==layer[name]['reachable_sha256']
            result[f'{cap}_{name}']=[len(reached),last in reached]
    return result


if __name__=='__main__':
    patterns=[[50000]*250,[-50000]*250,[0]*250,[50000,-50000]*125,
              [((i*7919+37)%100001)-50000 for i in range(250)]]
    src=json.loads((DATA/'fixtures.json').read_text(encoding='utf-8'))
    data = dict(vectors=[fee_test(flag,v) for flag in (True,False) for v in patterns],
                examples=[verify(case) for case in src['examples']])
    print(data)
    assert Path(__file__).with_suffix('.json').read_text(encoding='utf-8')==json.dumps(data,indent=2)+'\n'
