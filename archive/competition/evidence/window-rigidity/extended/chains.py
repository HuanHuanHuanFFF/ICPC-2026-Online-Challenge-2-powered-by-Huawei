"""Truth tables for fixed alternating-chain examples, no input or search interface."""
from collections import Counter
from itertools import combinations,product
from pathlib import Path
import json
from margins import full_domain,edges


def check(k):
    n = 2*k
    R = [max(1,2*i) for i in range(k)]
    L = [min(n,2*i+3) for i in range(k)]
    terminal = [0]*n
    for i,j in zip(R,L):
        terminal[i-1],terminal[j-1]=j,i
    terminal = tuple(terminal)
    start,slots,F = full_domain(terminal)
    assert len(F)==2*3**(k-1) and slots=={start,terminal}
    positive = set(R)
    marks = [(R[i+1],L[i]) for i in range(k-1)]
    marks += [(L[i+1],R[i]) for i in range(k-1)]
    signatures,features,losses = {},{},{}
    total = Counter()
    for w in F:
        heights = [sum(1 if j in positive else -1 for j in w[:i]) for i in range(1,n)]
        odd = tuple(heights[::2])
        even = tuple(x//2 for x in heights[1::2])
        assert all(x in {-1,1} for x in odd)
        assert all(x==0 or x==odd[i]==odd[i+1] for i,x in enumerate(even))
        assert all((w.index(r)<w.index(l))==(x==1) for r,l,x in zip(R,L,odd))
        used = edges(w)
        bits = [int(x<0) for x in odd]
        lost = set()
        for p,e in enumerate(marks):
            i = p%(k-1)
            sign = 1 if p<k-1 else -1
            assert (e in used)==(even[i]==sign)
            if e in used:
                assert used.index(e)==2*i+1
            bits.append(int(e not in used) if sign==1 else int(e in used))
            if even[i]==0:
                lost.add(i)
        signatures[w] = tuple(heights)
        features[w] = sum(b<<i for i,b in enumerate(bits))
        losses[w] = lost
        total[odd] += 1
    assert len(set(features.values()))==len(F)
    for b in product((-1,1),repeat=k):
        assert total[b]==2**sum(i==j for i,j in zip(b,b[1:]))
    inc = [set() for _ in range(5)]
    words = sorted(F)
    for p,w in enumerate(words):
        for z in words[p+1:]:
            changed = [i for i,(x,y) in enumerate(zip(w,z)) if x!=y]
            h = len(changed)
            if h==2:
                assert changed[1]==changed[0]+1
                assert (features[w]^features[z]).bit_count()==1
            if h<=4:
                inc[h].add((w,z))

    def connected(G,step):
        okay = set(G)
        if start not in okay or terminal not in okay:
            return False
        reached = {start}
        while True:
            last = len(reached)
            for h in range(2,min(step,4)+1):
                for w,z in inc[h]:
                    if w in okay and z in okay and (w in reached or z in reached):
                        reached.update((w,z))
            if len(reached)==last:
                return terminal in reached

    def projected(G,mask):
        allowed = {features[w]&mask for w in G}
        reached = {0}
        while True:
            nxt = {x for x in allowed-reached if any((x^y).bit_count()==1 for y in reached)}
            if not nxt:
                return mask in reached
            reached |= nxt

    result = dict(k=k,words=len(F),adjacent_pairs=len(inc[2]))
    for tag,weights in [('ones',[1]*(k-1)),('varied',[1+(13*i+7*k)%29 for i in range(k-1)])]:
        loss = {w:sum(weights[i] for i in losses[w]) for w in words}
        padded = [0]+weights+[0]
        gap = max(x+y for x,y in zip(padded,padded[1:]))
        peak = max(weights)
        for step in (2,3):
            assert not connected([w for w in words if loss[w]<gap],step)
            assert connected([w for w in words if loss[w]<=gap],step)
        if tag=='ones':
            assert connected([w for w in words if not losses[w] or len(losses[w])==1],4)
        signs = (1<<k)-1
        assert projected([w for w in words if loss[w]<=peak],signs)
        assert not projected([w for w in words if loss[w]<peak],signs)
        if k>=3:
            above = [w for w in words if loss[w]<gap]
            want = {'mixed':set(),'edges':set()}
            for i in range(1,k-1):
                if weights[i-1]+weights[i]!=gap:
                    continue
                plus = (k+i-1,k+i)
                minus = (2*k+i-2,2*k+i-1)
                want['mixed'].update({(i,)+plus,(i,)+minus})
                want['edges'].add(plus+minus)
            counts = {}
            for name,allow,limit in [('mixed',range(3*k-2),3),('edges',range(k,3*k-2),4)]:
                witnesses = [{sel for sel in combinations(allow,j)
                              if not projected(above,sum(1<<i for i in sel))} for j in range(1,limit+1)]
                assert witnesses[-1]==want[name]
                counts[name] = list(map(len,witnesses))
                assert not any(counts[name][:-1]) and counts[name][-1]>0
            result[tag] = dict(weights=weights,loss=gap,sign_loss=peak,
                               exact_witness_counts_by_cardinality=counts)
        else:
            result[tag] = dict(weights=weights,loss=gap,sign_loss=peak)
    for i in range(k-1):
        high = [w for w in words if i not in losses[w]]
        assert not connected(high,3)
        assert connected(high,4)
    return result


if __name__=='__main__':
    data = [check(k) for k in range(2,7)]
    for row in data:
        print(row)
    assert Path(__file__).with_suffix('.json').read_text(encoding='utf-8')==json.dumps(data,indent=2)+'\n'
