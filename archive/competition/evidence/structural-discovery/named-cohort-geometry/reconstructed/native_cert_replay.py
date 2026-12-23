"""Independent small verifier. Uses only Python stdlib, original .in and certificate; no solver module."""
from pathlib import Path
from itertools import product
from hashlib import sha256
import json,sys
D=Path(__file__).resolve().parent
def verify(input_path,certificate):
    src=Path(input_path).read_bytes();J=json.loads(Path(certificate).read_text())
    assert sha256(src).hexdigest()==J['source_sha256']
    it=iter(src.splitlines());n,L,B=map(int,next(it).split());assert B==J['B']
    tasks=[tuple(map(int,next(it).split())) for _ in range(n)];p=tasks[0][2];assert all(t[2]==p for t in tasks)
    for _ in range(2*n):next(it) # adjacency not needed for a hard-cost impossibility
    arrows=[tuple(int(q)-1 for q in next(it).split()) for _ in range(int(next(it)))]
    w=[tuple(int(q)-1 for q in next(it).split()) for _ in range(n)];assert next(it,None) is None
    blocks=[[v-1 for v in b] for b in J['marked_words_1based']]
    dom=[range(max(w[v][0]-j for j,v in enumerate(b)),1+min(w[v][1]-j for j,v in enumerate(b))) for b in blocks]
    cases={x for x in product(*dom) if all(x[i]+len(blocks[i])<=x[i+1] for i in range(len(x)-1))}
    def fixed(s):return {v:t+j for t,b in zip(s,blocks) for j,v in enumerate(b)}
    no=set();yes=set();dual_edges=0;original_arc_checks=0;delta=[]
    for c in J['other_native_candidate_pairs_with_Hall_witness']:
        s=tuple(c['starts_0based']);assert s in cases and s not in no;no.add(s)
        pin=fixed(s);a,b=c['interval_0based'];ids=[x-1 for x in c['row_IDs_1based']]
        assert 0<=a<=b<n and len(set(ids))==len(ids)>b-a+1
        for i in ids:
            l,r=(pin[i],pin[i]) if i in pin else w[i];assert a<=l<=r<=b
    C0=L*sum(t[2] for t in tasks)+sum(t[1]*t[3] for t in tasks)
    for c in J['all_projected_pairs']:
        s=tuple(c['starts_0based']);assert s in cases and s not in yes|no;yes.add(s);pin=fixed(s);taken=set(pin.values())
        U,V=c['row_potentials'],c['seat_potentials'];assert len(U)==len(V)==n
        for i,(l,r) in enumerate(w):
            for t in ([pin[i]] if i in pin else range(l,r+1)):
                if i not in pin and t in taken:continue
                assert U[i]+V[t]<=p*tasks[i][1]*(n-1-t);dual_edges+=1
        word=[v-1 for v in c['permutation_1based']];assert sorted(word)==list(range(n));pos=[0]*n
        actual=0;length=L
        for t,i in enumerate(word):
            pos[i]=t;_,o,pp,q=tasks[i];actual+=pp*length+o*q;length+=o
            assert w[i][0]<=t<=w[i][1] and (i not in pin or pin[i]==t)
        for i,j in arrows:assert pos[i]<pos[j];original_arc_checks+=1
        assert C0+sum(U)+sum(V)==actual==c['exact_assignment_min']>B
        delta.append(actual-B)
    assert yes|no==cases
    return dict(original_input_sha256=J['source_sha256'],raw_window_candidates=len(cases),infeasible_by_short_raw_Hall_sets=len(no),exact_original_cost_pairs=len(yes),
                original_DAG_edges_per_witness=len(arrows),native_arc_checks=original_arc_checks,raw_assignment_dual_edge_checks=dual_edges,exact_fee_excesses=delta)
if __name__=='__main__':print(json.dumps(verify(D/'field-owned/raw/narrow-zip-0.in',D/'new-owned-narrow-dual.json'),indent=2))
