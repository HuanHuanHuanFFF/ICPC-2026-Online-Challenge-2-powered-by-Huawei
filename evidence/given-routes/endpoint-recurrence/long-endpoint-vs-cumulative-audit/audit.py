#!/usr/bin/env python3
"""Read existing 24x4 raw outputs/score receipts; no solver, generator, or replay."""
import csv,collections as C,hashlib,itertools as I,json,sys,tarfile
from decimal import Decimal as D,getcontext
from pathlib import Path
getcontext().prec=75
root,bills,dev=map(Path,sys.argv[1:])
sha=lambda b:hashlib.sha256(b).hexdigest()
assert sha(root.read_bytes())=='df2fd66c23ed614b3bd06788bc9910dbf84c05bff3187d045b8102b33ae01b1a'
assert sha(bills.read_bytes())=='1c38ea6e6a6013c55cb9440d65a07d232ae8be104f08d3cfbc04cc06ae39a266'
assert sha(dev.read_bytes())=='f224cf1bc427a29c7eccc39e7482d1b3ea40c7ef3b69ec7efa96d7b6d0e9b985'
F=['A','B','2x','8x']; ks=set(I.product(range(24),F))
paths={(i,label):f'replay/outputs/{i:02d}-{label}.out' for i,label in ks}
with tarfile.open(root,'r:gz') as a:
    other=sorted(set(a.getnames())-set(paths.values()))
    assert other==['replay/generator.py','replay/inputs.json','replay/judge.py','replay/timing.json']
    assert len(a.getmembers())==100
    m=json.load(a.extractfile('replay/inputs.json'))
    t=json.load(a.extractfile('replay/timing.json'),parse_float=D)
    ops={k:a.extractfile(path).read() for k,path in paths.items()}
assert len(m)==len(t)==24 and [z['index'] for z in m]==[z['i'] for z in t]==list(range(24))
assert len({z['sha256'] for z in m})==24 and len({z['seed'] for z in m})==24
devm=json.loads(dev.read_bytes())['cases'];assert len(devm)==len({z['id'] for z in devm})==len({z['sha256'] for z in devm})==12
inter=set(z['sha256'] for z in m)&set(z['sha256'] for z in devm)
rows=list(csv.DictReader(bills.read_text().splitlines(),delimiter='\t'))
r={(int(x['i']),x['label']):x for x in rows}
assert set(r)==ks and len(r)==len(rows)==96
df={'A':'score1','B':'scoreprev','2x':'score2','8x':'score8'}
err=[]; X={}
for i,l in sorted(r):
    v=r[i,l];n=int(v['n']);q,b,h,c,s=map(D,(v['Q'],v['B'],v['h'],v['c'],v['r']))
    assert n==m[i]['n']==t[i]['n'] and v['input_sha']==m[i]['sha256'] and v['family']==m[i]['family']==t[i]['f']
    w=list(map(int,ops[i,l].split()));assert len(w)==n and set(w)==set(range(1,n+1)) and sha(ops[i,l])==v['order_sha']
    assert D(v['original_timing_score'])==t[i][df[l]]
    assert 0<=c<=b
    p=(100*h/(q+100000*(n-1)))*(-c/b-s/500000).exp()
    err.append(abs(p-D(v['archived_score_decimal'])))
    X[i,l]=D(v['archived_score_decimal'])
assert max(err)<D('1e-55')
def st(M):
    P=[i for i,x in M.items() if x>D('1e-12')];L=[i for i,x in M.items() if x<D('-1e-12')];T=[i for i in M if i not in P and i not in L]
    assert all(abs(M[i])<=D('1e-12') for i in T)
    return {'n':len(M),'WTL':[len(P),len(T),len(L)],'net_sum':str(sum(M.values())),
       'positive_sum':str(sum(M[i] for i in P)),'negative_sum':str(sum(M[i] for i in L)),
       'loss_indices':L,'win_indices':P}
D0={}; rawchecks=C.Counter(); T0={}; envelope={}
for i in range(24):
    A,B,T,L=[X[i,x] for x in F];W=max(A,B); M=min(A,B);Q=max(W,T)
    D0[i]={'T-A':T-A,'T-B':T-B,'T-W':T-W,'T-M':T-M,'L-A':L-A,'L-B':L-B,
           'L-W':L-W,'L-M':L-M,'L-T':L-T,'L-Q':L-Q}
    t0=t[i];a,b,s,l=[t0[df[y]] for y in F]
    expected={'g2':s-a,'g8':l-a,'g82':l-s,'gprev':l-b,'gprevbest':l-max(a,b),'repeat':abs(b-a)}
    for k,z in expected.items():
        assert abs(z-t0[k])<D('1e-13')
        rawchecks[k]+=1
    T0[i]={'A':A,'B':B,'T':T,'L':L,'W':W,'M':M,
           'legacy_wall_cell_s':t0['wall']}
    env2=max(W,T);env8=max(env2,L)
    envelope[i]={'new_vs_normal_the_cut_2x':env2-W,'additional_at_cut_8x':env8-env2,'retrospective_portfolio_total':env8-W,
                 'final_role':'8x' if L>env2 else ('2x' if T>W else ('A' if A>B else 'B'))}
    assert (T-A)+(L-T)==(L-A) and (T-W)+(L-T)==(L-W)
def obstruction(lefts,right):
    ok={}; down={}
    tol=D('1e-12')
    for label,l in lefts.items():
        B=[i for i in T0 if T0[i][l]-T0[i]['T']>tol]
        E=[i for i in T0 if T0[i]['T']-T0[i][right]>tol]
        U=sorted(set(B)|set(E))
        ok[label]={'first_step_descending':B,'second_step_descending':E,
             'cannot_be_one_monotone_incumbent':U,'could_not_reject_only_from_endpoint_order':sorted(set(T0)-set(U))}
    return ok
P=obstruction({'A→T→L':'A','B→T→L':'B','best(A,B)→T→L':'W','optimistic_choose_either_A_or_B→T→L':'M'},'L')
out={
 'endpoint_archive_members':100,'non_output_members':other,'unique_physical_graphs':24,
 'distinct_word_count_within_input':len({(i,v['order_sha']) for (i,j),v in r.items()}),
 'as_ordered_original_synthetic_manifest_overlaps_gale_named_dev_set':sorted(inter),
 'old_named_gale_dev_input_count':len(devm),
 'timing_record_fields':sorted(set().union(*(x.keys() for x in t))),
 'timing_record_delta_equalities_validated':dict(rawchecks),
 'max_bill_formula_score_difference':str(max(err)),
 'paired_endpoint_contrasts':{k:st({i:y[k] for i,y in sorted(D0.items())}) for k in D0[0]},
 'hypothetical_monotone_chain_tests':P,
 'retrospective_archive_envelope_only':{**{j:st({i:y[j] for i,y in envelope.items()}) for j in envelope[0] if j!='final_role'},
    'final_role_counts':dict(C.Counter(y['final_role'] for y in envelope.values()))},
 'minimum_observed_down_step_magnitude_for_flexible_monotone_test':str(min(
     -v for i,y in D0.items() for v in (y['T-M'],y['L-T']) if v<0)),
 'hypothetical_after_t1_is_unobserved_in_long_process':True,
 'per_index':{i:{k:str(v) for k,v in z.items()} for i,z in T0.items()}}
print(json.dumps(out,indent=2,ensure_ascii=False))
