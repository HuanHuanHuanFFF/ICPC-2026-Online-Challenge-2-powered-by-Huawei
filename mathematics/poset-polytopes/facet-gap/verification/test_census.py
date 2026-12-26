#!/usr/bin/env python3
"""Adversarial tests using literal subsets, not Bron--Kerbosch."""
import argparse, itertools, pathlib, random, subprocess
from census import analyse, datafile

def brute(n, covers):
    V=set(range(n)); edges=set(covers); reach=set(edges)
    while True:
        more={(i,j) for i,m in reach for k,j in edges if m==k}-reach
        if not more: break
        reach.update(more)
    def comp(i,j): return (i,j) in reach or (j,i) in reach
    subsets=[frozenset(s) for k in range(1,n+1) for s in itertools.combinations(range(n),k)]
    def maximal(test):
        a={s for s in subsets if all(test(i,j) for i,j in itertools.combinations(s,2))}
        return [s for s in a if not any(s|{v} in a for v in V-s)]
    chains=maximal(comp); ants=maximal(lambda i,j:not comp(i,j))
    gap=len(chains)+n-len(edges)-sum(not any(q==i for p,q in edges) for i in V)-sum(not any(p==i for p,q in edges) for i in V)
    f=[]; lower_failing=0
    for a in ants:
        upper=lower=0
        for i in a:
            through=[s for s in chains if i in s]
            u=len({frozenset(j for j in s if (i,j) in reach) for s in through})
            d=len({frozenset(j for j in s if (j,i) in reach) for s in through})
            upper+=len(through)-1; lower+=(u-1)*(d-1)
        lower_failing+=lower>gap
        if upper<gap: f.append((tuple(sorted(a)),upper,lower,sum(not s&a for s in chains)))
    return (len(chains),gap,max(map(len,ants)),len(set(map(len,chains)))==1,len(ants),lower_failing,sorted(f))

def normalized(r):
    return r['c'],r['delta'],r['width'],r['pure'],r['antichain_count'],r['lower_failures'],sorted((tuple(w['A']),w['U'],w['L'],w['M']) for w in r['failures'])

def check(n,edges):
    got=normalized(analyse(n,edges)); expected=brute(n,edges)
    if got!=expected: raise AssertionError((n,edges,got,expected))
    return got

def deletion_scan(out):
    import json, collections
    count=collections.Counter(); examples=[]
    for row in map(json.loads,(out/'violations-9.jsonl').read_text().splitlines()):
        edges=set(map(tuple,row['covers'])); T=set(edges)
        while True:
            new={(i,j) for i,m in T for k,j in edges if m==k}-T
            if not new: break
            T|=new
        witnesses=[]
        for x in range(9):
            R={(i,j) for i,j in T if i!=x and j!=x}
            E=[(i-(i>x),j-(j>x)) for i,j in R if not any((i,k) in R and (k,j) in R for k in range(9))]
            info=analyse(8,E)
            if info['failures']: witnesses.append(x)
        count[len(witnesses)]+=1
        if not witnesses: examples.append(row['line'])
    result=dict(n=9,histogram_by_number_of_failing_vertex_deletions=dict(sorted(count.items())),catalogue_lines_with_no_failing_deletion=examples)
    (out/'deletions-9.json').write_text(json.dumps(result,indent=2)+'\n')
    return count

def main():
    p=argparse.ArgumentParser(description=__doc__);p.add_argument('--inputs',type=pathlib.Path,default=pathlib.Path('inputs'));p.add_argument('--certifier',type=pathlib.Path);p.add_argument('--deletions',type=pathlib.Path,help='optional directory with violations-9.jsonl for one-vertex deletion scan');args=p.parse_args()
    checks=0
    for n in range(1,7):
        for row in datafile(n,args.inputs):
            check(n,[tuple(map(int,e)) for e in row.split()[2:]]); checks+=1
    original=[(0,2),(1,2),(2,5),(2,6),(2,7),(0,3),(3,6),(1,4),(4,7)]
    tree=[(0,2),(1,2),(2,3),(2,4),(2,5),(6,4),(7,5)]
    rng=random.Random(21463)
    for E in (original,tree):
        ref=check(8,E)
        assert ref[1]==2 and len(ref[-1])==1 and ref[-1][0][1:]==(1,0,4)
        for _ in range(40):
            perm=list(range(8));rng.shuffle(perm)
            relabeled=[(perm[i],perm[j]) for i,j in E]
            if rng.random()<.5: relabeled=[(j,i) for i,j in relabeled]
            obj=check(8,relabeled)
            assert obj[:6]==ref[:6]
            assert obj[-1]==[(tuple(sorted(perm[i] for i in w[0])),*w[1:]) for w in ref[-1]]
            checks+=1
    # The tree above fails, but adjoining a single maximal point over s (vertex 6)
    # yields a passing host. Its displayed U-table uses names abvxyzstw (0..8).
    host=check(9,tree+[(6,8)])
    assert host==(9,2,4,False,8,0,[])
    for invalid in [[(0,1),(0,1)],[(0,0)],[(0,1),(1,0)],[(0,1),(1,2),(0,2)]]:
        try: analyse(3,invalid)
        except ValueError: pass
        else: raise AssertionError(f'accepted {invalid}')
    print(f'literal-subset crosschecks: {checks+3} (including relabelings, duals, and a passing nine-point extension); malformed graph tests: 4')
    if args.certifier:
        prog=str(args.certifier.resolve())
        base='1 0\n2 0\n2 1 01\n'
        tests=[(base,0),(base.replace('2 0\n',''),1),(base+'2 1 10\n',1),(base+'3 3 01 12 02\n',1),(base+'3 2 01 10\n',1)]
        for data,ec in tests:
            p=subprocess.run([prog],input=data.encode(),capture_output=True)
            if p.returncode!=ec: raise AssertionError((ec,p,data))
        print('catalogue fault injection: tiny good instance passes; omitted type, relabeled duplicate, redundant cover, and cycle rejected')
    if args.deletions: print('one-deletion distribution:',dict(sorted(deletion_scan(args.deletions).items())))
if __name__=='__main__': main()
