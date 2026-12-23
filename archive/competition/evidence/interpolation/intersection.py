"""Two recorded endpoint supports; exhaustive small-words checks of the bridge statement."""
from collections import Counter
from itertools import permutations, combinations
import csv
import json

from slots import HERE, decompose, seams, panels


def relations(seq):
    return set(combinations(seq, 2))


def route(a_next, b_next, active):
    p = []
    t = a_next[0] if 0 not in active else b_next[0]
    while t:
        p.append(t)
        t = b_next[t] if t in active else a_next[t]
    return tuple(p) if len(p)+1 == len(a_next) else None


def slot_blocks(a,b):
    _, blocks,who = decompose(a,b)
    root = list(range(len(blocks)))
    for x,y in seams(who):
        x,y = root[x],root[y]
        root = [x if z==y else z for z in root]
    parts = sorted(set(root))
    tag = {v:i for i,v in enumerate(parts)}
    return [tag[root[t]] if t>=0 else -1 for t in who], len(parts)


def profile(a,b):
    a0,b0 = (0,)+a,(0,)+b
    A=dict(zip(a0,a0[1:]+(0,)))
    B=dict(zip(b0,b0[1:]+(0,)))
    pos_b={t:i for i,t in enumerate(b0)}
    raw,blocks,owner=decompose(tuple(A[t] for t in a0),tuple(B[t] for t in a0))
    edges=[{a0[i] for i in bl} for bl in raw]
    each = {t:j for j,part in enumerate(edges) for t in part}
    bits = [sum(1 << j for j in {each[a0[i]] for i in bl}) for bl in blocks]
    boss = []
    groups = {}
    cluster = []
    for j,block in enumerate(blocks):
        u,v=block[0],block[-1]
        parent=next((z for z in range(j-1,-1,-1) if blocks[z][-1]>v),-1)
        boss.append(parent)
        delta=pos_b[a0[u]]-u
        assert delta==(pos_b[a0[v+1]]-(v+1) if v+1<len(a0) else 0)
        if delta:
            assert parent>=0
            cluster.append(cluster[parent])
        else: cluster.append(j)
        groups.setdefault(cluster[-1],set()).update(a0[i] for i in block)
    slot, c = slot_blocks(a,b)
    assert len(groups)==c
    expected = {}
    for u in each:
        i = a0.index(u)
        if i==0 or a0[i]==b0[i]:
            j=slot[i]
        else: j=slot[i-1]
        assert j>=0
        expected.setdefault(j,set()).add(u)
    assert sorted(map(sorted,groups.values()))==sorted(map(sorted,expected.values()))
    return A,B,edges,bits,boss,cluster,slot,c


def small(N=8):
    out=[]
    first={}
    for n in range(1,N+1):
        a=tuple(range(1,n+1))
        stat=Counter()
        for b in permutations(a):
            A,B,edges,bits,boss,cluster,slot,c = profile(a,b)
            stat['parents']+=1
            endpoints = relations(a)&relations(b)
            bb={u:i+1 for i,u in enumerate(b)}
            full=(1<<len(edges))-1
            good=set()
            fits=set()
            total=0
            for m in range(full+1):
                t=route(A,B,{t for i,e in enumerate(edges) if m >> i & 1 for t in e})
                closed=all((z&m) in (0,z) for z in bits)
                assert t is not None or not closed
                stat['masks']+=1
                if t is None: continue
                stat['single']+=1
                consensus = endpoints <= relations(t)
                fit=all(min(u,bb[u])<=i<=max(u,bb[u]) for i,u in enumerate(t,1))
                strict=all(u==i or u==b[i-1] for i,u in enumerate(t,1))
                if closed:
                    assert consensus
                    tied=all((m&z>0)==(m&bits[cluster[i]]>0) for i,z in enumerate(bits))
                    assert tied==fit==strict
                    stat['closed']+=1
                if consensus:
                    good.add(m)
                    if fit: fits.add(m)
                if strict and consensus:
                    assert closed
                    total+=1
                if not closed:
                    for tag,claim in [('common',consensus),('both',consensus and fit),('window',fit),('slot',strict)]:
                        if claim:
                            first.setdefault(tag,[a,b,t])
                            stat[tag]+=1
            assert total==1<<c
            for m in good:
                if full^m in good and not all((z&m) in (0,z) for z in bits):
                    t=route(A,B,{t for i,e in enumerate(edges) if m >> i & 1 for t in e})
                    u=route(A,B,{t for i,e in enumerate(edges) if not (m >> i & 1) for t in e})
                    first.setdefault('complements',[a,b,t,u])
                    stat['complements']+=1
                    if m in fits and (full^m) in fits:
                        first.setdefault('tight_both',[a,b,t,u])
                        stat['tight_both']+=1
        print(n,dict(stat))
        out.append(dict(stat))
    print('first',first)
    (HERE/'intersection-small.json').write_bytes((json.dumps(dict(totals=out,first=first),indent=2)+'\n').encode())


if __name__ == '__main__':
    small(9)
