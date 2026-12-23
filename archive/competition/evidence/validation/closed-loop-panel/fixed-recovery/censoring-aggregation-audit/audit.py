#!/usr/bin/env python3
"""Only parse the fixed prior 15M archive; ascertain support before aggregation."""
import base64, collections as C, hashlib, io, itertools as I, json, sys, tarfile,zlib
from decimal import Decimal as D, getcontext
from fractions import Fraction as F
from pathlib import Path
getcontext().prec=48
P='evidence/validation/closed-loop-panel/fixed-recovery/'
OLD='0257c6176d6faabef8db74312c40ec354eea0086a533f7f3f8b151f4b69857f2'
NEW='7170ce13e1634410ed5a314dfc3690c0645c733cf79fd3f83267dd3e6dbcb84b'
TAR='881a4a2b322d5bddcf5f668d544bb4d4bd3a79ac5daae15e23ff407f977643ea'
PLAN='86758cc572f858605c7803e13dcf603fb404592c'
ELF='05e99a193a32eac5c9ce5be6abbca394f3b7a38655d79b54ddd9291a819f248b'
if sys.argv[1]=='--stream':
    b=base64.b64decode(sys.stdin.buffer.read(230280),validate=True)
    pb=sys.argv[2].encode()
else:
    b,pb=map(lambda a:Path(a).read_bytes(),sys.argv[1:])
sha=lambda b:hashlib.sha256(b).hexdigest()
git=lambda b:hashlib.sha1((f'blob {len(b)}\0').encode()+b).hexdigest()
assert sha(b)==TAR and git(pb)==PLAN
plan=json.loads(pb)
with tarfile.open(fileobj=io.BytesIO(b),mode='r:gz') as a:
    old_gz=a.extractfile(P+'old-truncated-exact.jsonl.gz').read()
    new_raw=a.extractfile(P+'new-raw.jsonl').read()
assert sha(old_gz)==OLD and sha(new_raw)==NEW and plan['archive_sha256']==OLD
z=zlib.decompressobj(31)
old_raw=z.decompress(old_gz)+z.flush()
assert not z.eof and old_raw.endswith(b'\n') and new_raw.endswith(b'\n')
load=lambda b:[json.loads(s) for s in b.splitlines()]
old=load(old_raw);new=load(new_raw)
key=lambda x:(x['case'],int(x['seed']),int(x['arm']))
ok={key(r):r for r in old}
nk={key(r):r for r in new}
assert len(ok)==len(old)==plan['known_rows']==232 and len(nk)==len(new)==203
dup=set(ok)&set(nk); K=set(ok)|set(nk)
assert {tuple(v) for v in plan['overlap']}==dup and len(dup)==3
assert {tuple(v) for v in plan['missing_cells']}==set(nk)-set(ok) and len(K)==432
def final(r):return r['check']['final'] if 'check' in r else r['score']
for k in dup:
    a,b=ok[k],nk[k]
    assert b['source']=='new_overlap' and b['matches_old_except_cpu']
    assert a['words']['final']==b['final_word'] and final(a)==final(b)
    assert {x:v for x,v in a['work'].items() if x!='elapsedCPU'}=={x:v for x,v in b['work'].items() if x!='elapsedCPU'}
    assert {x:v for x,v in a['contact'].items() if x!='elapsed'}=={x:v for x,v in b['contact'].items() if x!='elapsed'}
R=ok|{k:v for k,v in nk.items() if k not in dup}
T={k:F(D(final(r)['score'])) for k,r in R.items()}
Y={(g,s) for g,s,a in K}; G=sorted({g for g,s in Y})
assert set(K)=={(g,s,a) for g,s in Y for a in (1,4,6)}
seeds={g:sorted(s for G0,s in Y if G0==g) for g in G}
assert len(G)==12 and len(set(map(tuple,seeds.values())))==1 and len(Y)==144
for k,r in R.items():
    w=r['work'];c=r['contact'];q=final(r)
    assert r['binary_sha256']==plan['replay_binary_sha256']==ELF
    assert r['budget']==w['requested']==w['actual']==c['nativeWork']==15000000
    assert q['legal'] and 0<=q['C']<=q['B']
assert all(len({R[g,s,a][f] for s in seeds[g] for a in (1,4,6)})==1 for g in G for f in ('input_sha256','past_sha256'))
assert len({R[g,seeds[g][0],1]['input_sha256'] for g in G})==12

O={a:{(g,s) for g,s,k in ok if k==a} for a in (1,4,6)}
Ct=set.intersection(*O.values())
FULL_G={g for g in G if all((g,s) in Ct for s in seeds[g])}
def fmt(x): return str(D(x.numerator)/D(x.denominator))
mean=lambda X:sum(X,F(0))/len(X)
def sig(v,t=F(0)):return 1 if v>t else -1 if v<-t else 0
def out_rows(S,a,b):
    if not S:return {'n':0}
    D0=[T[g,s,a]-T[g,s,b] for g,s in S]
    assert all(sig(x)==sig(x,F(1,10**12)) for x in D0)
    return dict(n=len(D0),graphs=len({g for g,s in S}),mean=fmt(mean(D0)),sum=fmt(sum(D0,F(0))),
        WTL=[sum(sig(x)==test for x in D0) for test in (1,0,-1)])
def by_g(S,a,b):
    return {g:out_rows({(k,s) for k,s in S if k==g},a,b) for g in G}
def equal_graph_mean(S,a,b):
    return mean([mean([T[k,s,a]-T[k,s,b] for k,s in S if k==g]) for g in {g for g,s in S}])
oldcase={g:{str(a):sum(k==g for k,s in O[a]) for a in (1,4,6)} for g in G}
seq=[]
for r in old:
    if not seq or seq[-1][0]!=r['case']:seq.append([r['case'],0])
    seq[-1][1]+=1
results={};common_means={};full_means={};available_means={};naivemeans={}
for a,b in ((4,6),(4,1),(6,1)):
    paired=O[a]&O[b]
    nA=mean([T[g,s,a] for g,s in O[a]]); nB=mean([T[g,s,b] for g,s in O[b]])
    pA=mean([T[g,s,a] for g,s in paired]); pB=mean([T[g,s,b] for g,s in paired])
    delta=(a,b); cl=pA-pB
    assert nA-nB-cl==(nA-pA)-(nB-pB)
    origins=C.defaultdict(set)
    for g,s in Y:
        orig=(('old' if (g,s) in O[a] else 'new')+'×'+('old' if (g,s) in O[b] else 'new'))
        origins[orig].add((g,s))
    assert set().union(*origins.values())==Y
    assert sum(map(len,origins.values()))==144
    assert sum((sum((T[g,s,a]-T[g,s,b] for g,s in P0),F(0)) for P0 in origins.values()),F(0))==sum((T[g,s,a]-T[g,s,b] for g,s in Y),F(0))
    support_old={g for g,s in Ct}
    missing_only={g for g in G if not sum(oldcase[g].values())}
    f_old={p for p in Ct if p[0] in FULL_G}
    results[f'{a}-{b}']={
        'old_unpaired_n':[len(O[a]),len(O[b])],
        'old_unpaired_raw_arm_means':[fmt(nA),fmt(nB)],'old_unpaired_raw_difference':fmt(nA-nB),
        'bias_old_unpaired_minus_matching':fmt(nA-nB-cl),
        'per_arm_support_composition_shift':[fmt(nA-pA),fmt(nB-pB)],
        'left_only_old_pairs':[[g,str(s)] for g,s in sorted(O[a]-O[b])],
        'right_only_old_pairs':[[g,str(s)] for g,s in sorted(O[b]-O[a])],
        'old_pairwise_available':out_rows(paired,a,b),
        'old_complete_triples':out_rows(Ct,a,b),
        'old_equal_graph_mean_over_observed_support':fmt(equal_graph_mean(Ct,a,b)),
        'old_fully_covered_graphs':out_rows(f_old,a,b),
        'completed_same_old_supported_graphs':out_rows({k for k in Y if k[0] in support_old},a,b),
        'new_in_previously_seen_graphs':out_rows({k for k in Y-paired if k[0] in support_old},a,b),
        'completed_cells_missing_from_old_pairs':out_rows(Y-paired,a,b),
        'completed_graphs_with_zero_old_rows':out_rows({k for k in Y if k[0] in missing_only},a,b),
        'completed_all':out_rows(Y,a,b),
        'completed_by_origin':{nm:out_rows(P0,a,b) for nm,P0 in sorted(origins.items())},
        'old_pairwise_by_graph':by_g(paired,a,b),'complete_by_graph':by_g(Y,a,b)}
    common_means[delta]=mean([T[g,s,a]-T[g,s,b] for g,s in Ct])
    full_means[delta]=mean([T[g,s,a]-T[g,s,b] for g,s in Y])
    available_means[delta]=cl
    naivemeans[delta]=nA-nB
def closure(d): return fmt(d[4,1]-d[4,6]-d[6,1])
assert closure(common_means)==closure(full_means)==closure(naivemeans)=='0'
Extra={k:sorted([(g,str(s),fmt(T[g,s,k])) for g,s in O[k]-Ct]) for k in (1,4,6)}
def order(d):
    return sorted((1,4,6),key=lambda a:({1:F(0),4:d[4,1],6:d[6,1]}[a],-a),reverse=True)
fully_old_means={d:mean([T[g,s,d[0]]-T[g,s,d[1]] for g,s in Ct if g in FULL_G]) for d in full_means}
out=dict(ranking_order_by_mean={'unpaired_old':order(naivemeans),'paired_old':order(common_means),
    'old_complete_graphs_only':order(fully_old_means),'completed_all':order(full_means)},old_rows=len(ok),new_unique_rows=len(K)-len(ok),new_raw_rows=len(nk),duplicate_control_rows=len(dup),
    old_row_order_runs=seq,old_row_support_counts=oldcase,old_complete_triples=len(Ct),fully_covered_old_graphs=sorted(FULL_G),
    old_extras_outside_complete_triples=Extra,closure_d41_minus_d46_minus_d61={'complete_triple':closure(common_means),
      'completed':closure(full_means),'pairwise_available':closure(available_means),'old_unpaired':closure(naivemeans)},
    contrasts=results)
print(json.dumps(out,ensure_ascii=False,indent=2))
