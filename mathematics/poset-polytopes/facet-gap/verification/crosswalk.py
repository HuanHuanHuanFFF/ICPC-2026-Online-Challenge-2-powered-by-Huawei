#!/usr/bin/env python3
"""Match the raw marked eight-point witnesses printed by the earlier enumerator."""
import argparse, itertools, json, pathlib

def iso(E,A,F,B):
    E=set(map(tuple,E));F=set(map(tuple,F)); A=set(A); B=set(B)
    def classes(edges,mark):
        d={}
        for i in range(8):
            t=(sum(q==i for p,q in edges),sum(p==i for p,q in edges),i in mark)
            d.setdefault(t,[]).append(i)
        return d
    P=classes(E,A);Q=classes(F,B)
    if set(P)!=set(Q) or any(len(v)!=len(Q[k]) for k,v in P.items()):return
    for parts in itertools.product(*(itertools.permutations(Q[k]) for k in P)):
        f=dict(zip(itertools.chain.from_iterable(P.values()),itertools.chain.from_iterable(parts)))
        if {(f[i],f[j]) for i,j in E}==F:return tuple(f[i] for i in range(8))

def main():
    p=argparse.ArgumentParser(description=__doc__);p.add_argument('original',type=pathlib.Path);p.add_argument('independent',type=pathlib.Path);args=p.parse_args()
    rows=list(map(json.loads,args.independent.read_text().splitlines()))
    seen=set()
    print('original_output_line\tmckay_catalogue_line\tmap_original_vertices_0_through_7')
    for number,line in enumerate(args.original.read_text().splitlines(),1):
        if not line.startswith('covers: '):continue
        raw,remaining=line.split(' A: ')
        covers=[tuple(map(int,k.split('<'))) for k in raw.split()[1:]]
        marked,fields=remaining.split(' gap=',1)
        A=list(map(int,marked.split()))
        attr={k:int(v) for k,v in (kv.split('=') for kv in ('gap='+fields).split())}
        found=[]
        for r in rows:
            for w in r['failures']:
                f=iso(covers,A,r['covers'],w['A'])
                if f is not None:
                    got=dict(gap=r['delta'],upper=w['U'],missed=w['M'],edges=len(r['covers']),pure=int(r['pure']),width=r['width'],maximum=int(len(w['A'])==r['width']))
                    assert attr==got
                    found.append((r['line'],f))
        assert len(found)==1
        key,f=found[0];assert key not in seen;seen.add(key)
        print(f'{number}\t{key}\t'+','.join(map(str,f)))
    assert len(seen)==len(rows)==25
if __name__=='__main__':main()
