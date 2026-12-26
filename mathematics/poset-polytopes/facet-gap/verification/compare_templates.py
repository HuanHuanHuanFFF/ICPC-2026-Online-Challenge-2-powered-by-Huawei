#!/usr/bin/env python3
"""Cross-match structural families with independently enumerated failures."""
import itertools, json, pathlib, sys
from check_templates import templates
V = range(8)
def mapping(E,A,F,B):
    E,F=set(map(tuple,E)),set(map(tuple,F)); A,B=set(A),set(B)
    def partition(G,S):
        out={}
        for v in V:
            key=((v in S),sum(i==v for i,j in G),sum(j==v for i,j in G))
            out.setdefault(key,[]).append(v)
        return out
    P,Q=partition(E,A),partition(F,B)
    if {k:len(s) for k,s in P.items()}!={k:len(s) for k,s in Q.items()}:
        return None
    for perms in itertools.product(*(itertools.permutations(Q[k]) for k in P)):
        f={u:v for k,perm in zip(P,perms) for u,v in zip(P[k],perm)}
        if {(f[i],f[j]) for i,j in E}==F: return [f[i] for i in V]
    return None
def main():
    rows=[json.loads(x) for x in pathlib.Path(sys.argv[1]).read_text().splitlines()]
    result=[];seen=set()
    for name,covers,mark in templates():
        hits=[]
        for row in rows:
            for w in row['failures']:
                f=mapping(covers,mark,row['covers'],w['A'])
                if f is not None: hits.append((row['line'],f))
        assert len(hits)==1,(name,hits)
        line,f=hits[0];assert line not in seen;seen.add(line)
        result.append(dict(template=name,mckay_line=line,vertex_images=f))
    assert len(result)==len(rows)==len(seen)==25
    print(json.dumps(result,indent=2))
if __name__=='__main__': main()
