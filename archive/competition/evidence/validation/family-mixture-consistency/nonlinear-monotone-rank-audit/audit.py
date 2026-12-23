#!/usr/bin/env python3
"""Read-only exact-decimal audit of one immutable 21 by 6 score matrix."""
import collections as C, csv, hashlib, itertools as I, json, sys
from decimal import Decimal as D, getcontext
from pathlib import Path

MATRIX_SHA = '233f50d8a0375c74115d0851d0b6f3d297a71472333a1d599c964f2865942541'
MATRIX_BLOB = 'c9ce4ac04ddd390e8da7643fc1618b45bb588d01'
OLD_BLOB = '8f633c73aed60aa668259dc8e22682ac3a18eb29'
SUMMARY_BLOB = '2092c3aaca4aabee5ac5dd62eebb857b284f0ea4'
EPS = tuple(map(D, ('0','.001','.0025','.005','.010','.020')))
getcontext().prec = 80
HEX = set('0123456789abcdef')
def digest64(s): return len(s)==64 and not(set(s)-HEX)
def blob(b): return hashlib.sha1(f'blob {len(b)}\0'.encode()+b).hexdigest()
b, ob, sb = [Path(p).read_bytes() for p in sys.argv[1:]]
assert hashlib.sha256(b).hexdigest()==MATRIX_SHA and blob(b)==MATRIX_BLOB
assert blob(ob)==OLD_BLOB and blob(sb)==SUMMARY_BLOB
tbl = list(csv.DictReader(b.decode().splitlines()))
rows = {(r['name'],r['case']):r for r in tbl}
names, cases = sorted({x for x,_ in rows}), sorted({g for _,g in rows})
assert len(tbl)==len(rows)==126 and len(names)==21 and len(cases)==6
assert set(rows)==set(I.product(names,cases))
assert all(r['output_legal']==r['process_within_caps']=='1' and r['local_original_score']==r['local_timed_score'] and D(r['local_original_score'])>0 and D(r['cpu_ms'])>0 and D(r['rss_kib'])<256*1024 for r in tbl)
assert all(digest64(r[k]) for r in tbl for k in ('source_sha256','binary_sha256','input_sha256'))
assert all(len({rows[n,g][k] for n in names})==1 for g in cases for k in ('family','input_sha256'))
assert all(len({rows[n,g][k] for g in cases})==1 for n in names for k in ('source_sha256','binary_sha256','online_total_points','online_submission_id'))
assert len({rows[n,cases[0]]['source_sha256'] for n in names})==len(names)
assert len({rows[n,cases[0]]['online_submission_id'] for n in names})==len(names)
assert len({rows[n,cases[0]]['binary_sha256'] for n in names})==len(names)
assert len({r['stdout_receipt'] for r in tbl})==126
Y={n:D(rows[n,cases[0]]['online_total_points']) for n in names}
X={n:tuple(D(rows[n,g]['local_original_score']) for g in cases) for n in names}
summary=json.loads(sb,parse_float=D)
assert Y==summary['official_score']
old=json.loads(ob,parse_float=D)
assert all(r['legal'] and r['within_process_limits'] and r['original_source']==rows[r['name'],r['case']]['source_sha256'] for r in old['checks'])
old_keys={(r['name'],r['case']) for r in old['checks']}
ledger_rows={(r['name'],r['case']) for r in tbl if 'old-44-stdout.jsonl.gz' in r['stdout_receipt']}
assert len(old_keys)==old['n']==len(old['checks'])==44 and old_keys==ledger_rows
old_maxdiff=max(abs(r['checked_original_score']-D(rows[r['name'],r['case']]['local_original_score'])) for r in old['checks'])
old_origins=C.Counter(rows[k]['row_origin'] for k in old_keys)
full_gaps=[(Y[h]-Y[l],l,h,tuple(a-b for a,b in zip(X[l],X[h]))) for l,h in I.permutations(names,2) if Y[h]>Y[l]]
pairs=sorted([(gap,l,h,min(ds),ds) for gap,l,h,ds in full_gaps],reverse=True)
tied=[(l,h,str(Y[l])) for l,h in I.combinations(names,2) if Y[l]==Y[h]]
assert len(pairs)+len(tied)==len(names)*(len(names)-1)//2

def describe(p):
    gap,l,h,m,ds=p
    return dict(lower_official=l,higher_official=h,official_gap=str(gap),minimum_local_low_minus_high=str(m),local_low_minus_high=[str(x) for x in ds])
def collect(P): return [describe(p) for p in P]
def maxgap(P): return max((p[0] for p in P),default=D(0))

# A genuine order, not only graph-exclusive pairs, for any nonnegative threshold.
# Matching -> path (chain) cover plus verified independent antichain.
def certify(E):
    adj={u:sorted(v for a,v in E if u==a) for u in names}
    assert all((x,z) in E for x,y in E for k,z in E if y==k)
    M={}
    def visit(u, seen):
        for v in adj[u]:
            if v in seen: continue
            seen.add(v)
            if v not in M or visit(M[v],seen): M[v]=u; return True
        return False
    for u in names: visit(u,set())
    nxt={u:v for v,u in M.items()}
    cover=[]
    for u in names:
        if u in M: continue
        c=[u]
        while c[-1] in nxt: c.append(nxt[c[-1]])
        cover.append(c)
    assert set(sum(cover,[]))==set(names) and sum(map(len,cover))==len(names)
    assert all((u,v) in E for c in cover for u,v in I.combinations(c,2))
    # Alternating-reachable copies give a minimum vertex cover; delete names
    # represented in that cover to obtain a vertex antichain with same lower bound.
    L=set(names)-set(nxt); R=set()
    frontier=sorted(L)
    while frontier:
        u=frontier.pop()
        for v in adj[u]:
            if nxt.get(u)==v or v in R: continue
            R.add(v)
            assert v in M
            if M[v] not in L: L.add(M[v]); frontier.append(M[v])
    anti=sorted(L-R)
    assert all(not(u in anti and v in anti) for u,v in E)
    assert len(anti)==len(cover)==len(names)-len(M)
    return {'size_largest_exact_label_subset':len(anti),'min_source_deletions':len(M),'cover':cover,'antichain':anti}

def fit(Z,t):
    # Representation is an existence certificate, never used to predict.
    E={(l,h) for _,l,h,_,_ in pairs if all(a>=b for a,b in zip(Z[l],Z[h]))}
    F={n:max(Y[k]-t for k in names if all(a<=b for a,b in zip(Z[k],Z[n]))) for n in names}
    worst=max(abs(F[n]-Y[n]) for n in names)
    assert worst<=t
    return E, worst

front=[]
for e in EPS:
    lo=[p for p in pairs if p[3]>=2*e]
    hi=[p for p in pairs if p[3]>=-2*e]
    tl,th=maxgap(lo)/2,maxgap(hi)/2
    q=certify({(l,h) for _,l,h,_,_ in lo})
    # One common level-cut perturbation only. It cannot introduce new reverse
    # dominance because its shift is nondecreasing in the official score.
    cut=None
    for k in sorted(set(Y.values())):
        Z={n:tuple(x+(e if Y[n]>=k else -e) for x in X[n]) for n in names}
        active=[p for p in pairs if all(a>=b for a,b in zip(Z[p[1]],Z[p[2]]))]
        if maxgap(active)/2!=tl: continue
        E,w=fit(Z,tl)
        assert E=={(l,h) for _,l,h,_,_ in active} and w==tl
        cut={'official_threshold':str(k),'low_shift':str(-e),'upper_shift':str(e),'remaining':collect(active)}
        break
    # The upper bound is sharp: adversarially increase only the observed lower
    # version's six cells by e, decrease only the higher version's by e.
    if hi:
        _,l,h,_,_=hi[0]
        Z={n:tuple(x+(e if n==l else -e if n==h else D(0)) for x in X[n]) for n in names}
        E,w=fit(Z,th); assert ((l,h) in E and w==th)
    front.append({'eps':str(e),'robust_count':len(lo),'possible_count':len(hi),
                  'guaranteed_minimum_uniform_official_error':str(tl),
                  'sharp_maximum_uniform_official_error':str(th),
                  'robust_pair':describe(lo[0]) if lo else None,
                  'possible_pair':describe(hi[0]) if hi else None,
                  'minimum_robust_source_deletions':q['min_source_deletions'],
                  'sharp_lower_witness':cut})
fixed=[p for p in pairs if p[3]>=0]
same_x=[(a,b) for a,b in I.combinations(names,2) if X[a]==X[b]]
fixed_cert=certify({(l,h) for _,l,h,_,_ in fixed})
k=fixed_cert['min_source_deletions']
min_deleted=[list(K) for K in I.combinations(names,k)
             if all(l in K or h in K for _,l,h,_,_ in fixed)]
assert min_deleted and not any(all(l in K or h in K for _,l,h,_,_ in fixed)
                               for K in I.combinations(names,k-1))
jmin=max(Y[l] for _,l,_,_,_ in fixed)
jmax=min(Y[h] for _,_,h,_,_ in fixed)
e_star=max(p[3] for p in fixed)/2
e_end=next(p for p in fixed if p[3]==2*e_star)
assert jmin<jmax and e_end[0]==maxgap(fixed)
switch=next(k for k in sorted(set(Y.values())) if jmin<k<=jmax)
for e,ow in ((e_star,e_end[0]/2),(e_star+D('1e-27'),D(0))):
    Z={n:tuple(x+(e if Y[n]>=switch else -e) for x in X[n]) for n in names}
    _,w=fit(Z,ow)
    assert w==ow
out=dict(rows=len(rows),coordinate_order=cases,origin_counts=dict(C.Counter(r['row_origin'] for r in tbl)),
         residual_checker_delta_archived=str(summary['max_independent_score_gap']),
         old_historical_same_rows={'n':len(old_keys),'origins':dict(old_origins),'max_decimal_score_gap':str(old_maxdiff)},
         pairs=len(pairs),displayed_ties=tied,identical_local_vectors=same_x,
         fixed_conflicts=collect(fixed),certificate=fixed_cert, exact_minimal_deletion_sets=min_deleted,
         best_case_local_error_full_interpolation={'infimum':str(e_star),
             'infimum_attained':False,'cut_lower_open':str(jmin),'cut_upper_closed':str(jmax),
             'cut_witness':str(switch),'endpoint_conflict':describe(e_end),
             'exact_min_uniform_official_residual_for_0_through_infimum':str(e_end[0]/2),
             'exact_min_uniform_official_residual_above_infimum':'0'},
         sensitivity=front)
print(json.dumps(out,indent=2,ensure_ascii=False))
