#!/usr/bin/env python3
"""Read archived contact endpoints and arithmetic only; never execute a solver."""
import base64, collections as C, csv, gzip, hashlib, io, itertools as I, json
import sys, tarfile, zlib
from decimal import Decimal as D, getcontext
from pathlib import Path
getcontext().prec=70
P='evidence/validation/closed-loop-panel/fixed-recovery/'
CSV_SHA='9d1d1fec7fafee426f16ea91521662d98f8d7fb8beabacc38e6f68e0f5fb100f'
NEW_SHA='7170ce13e1634410ed5a314dfc3690c0645c733cf79fd3f83267dd3e6dbcb84b'
OLD_SHA='0257c6176d6faabef8db74312c40ec354eea0086a533f7f3f8b151f4b69857f2'
TAR_SHA='881a4a2b322d5bddcf5f668d544bb4d4bd3a79ac5daae15e23ff407f977643ea'
SUMMARY_BLOB='39b5eca3f11a158089bac2ed40ba9b32ab8b0113'
ELF='05e99a193a32eac5c9ce5be6abbca394f3b7a38655d79b54ddd9291a819f248b'
sha=lambda b:hashlib.sha256(b).hexdigest()
git=lambda b:hashlib.sha1((f'blob {len(b)}\0').encode()+b).hexdigest()
if len(sys.argv)>1 and sys.argv[1]=='--stream':
    csvraw=gzip.decompress(base64.b64decode(sys.argv[2],validate=True))
    summary=base64.b64decode(sys.argv[3],validate=True)
    archive=base64.b64decode(sys.stdin.buffer.read(230280),validate=True)
else:
    assert len(sys.argv)==4, 'audit.py matched-arc-survival.csv raw-evidence-1700-02.tar.gz matched-arc-survival.json'
    csvraw,archive,summary=[Path(fn).read_bytes() for fn in sys.argv[1:]]
assert sha(csvraw)==CSV_SHA and git(summary)==SUMMARY_BLOB and sha(archive)==TAR_SHA
meta=json.loads(summary)
assert meta['raw_csv_sha256']==CSV_SHA and meta['rescored_final']==432 and meta['true_treatments']==12
with tarfile.open(fileobj=io.BytesIO(archive),mode='r:gz') as t:
    oldb=t.extractfile(P+'old-truncated-exact.jsonl.gz').read()
    newb=t.extractfile(P+'new-raw.jsonl').read()
assert sha(oldb)==OLD_SHA and sha(newb)==NEW_SHA
z=zlib.decompressobj(31)
oldraw=z.decompress(oldb)+z.flush()
assert not z.eof and oldraw.endswith(b'\n') and newb.endswith(b'\n')
old=[json.loads(s) for s in oldraw.splitlines()]
new=[json.loads(s) for s in newb.splitlines()]
def key(r): return r['case'],int(r['seed']),int(r['arm'])
oldby={key(r):r for r in old}
newby={key(r):r for r in new}
assert len(oldby)==len(old)==232 and len(newby)==len(new)==203
overlap=set(oldby)&set(newby)
assert len(overlap)==3 and {k[2] for k in overlap}=={1,4,6}
for k in overlap:
    a,b=oldby[k],newby[k]
    assert b['source']=='new_overlap' and b['matches_old_except_cpu']
    assert a['words']['final']==b['final_word'] and a['check']['final']==b['score']
    assert {x:v for x,v in a['work'].items() if x!='elapsedCPU'}=={x:v for x,v in b['work'].items() if x!='elapsedCPU'}
    assert {x:v for x,v in a['contact'].items() if x!='elapsed'}=={x:v for x,v in b['contact'].items() if x!='elapsed'}
R=oldby.copy()
R.update({k:v for k,v in newby.items() if k not in overlap})
assert len(R)==432
tbl=list(csv.DictReader(csvraw.decode().splitlines()))
K={key(r):r for r in tbl}
assert len(tbl)==len(K)==len(R)==432 and set(K)==set(R)
Gs=sorted({g for g,_,_ in K})
assert len(Gs)==12
seeds={g:sorted({s for G,s,_ in K if G==g}) for g in Gs}
assert len(set(map(tuple,seeds.values())))==1 and all(len(x)==12 for x in seeds.values())
assert all((g,s,a) in K for g in Gs for s in seeds[g] for a in (1,4,6))
assert sum(meta['root_childs'][g]['new_edges'] for g in Gs)==60

def word(r,part='final'):
    if 'words' in r: return r['words'][part]
    assert part=='final'
    return r['final_word']
def ints(w): return tuple(map(int,w.split()))
def arc(a): return set(zip(a,a[1:]))
def verify_word(w,h):
    a=ints(w)
    # Canonical checker hash: IDs with single spaces and a final newline.
    x=(' '.join(map(str,a))+'\n').encode()
    assert sha(x)==h
    return a
E={}
for g in Gs:
    n=meta['root_childs'][g]['n']
    aa=[r for (G,s,A),r in oldby.items() if G==g and A in (1,6)]
    bb=[r for (G,s,A),r in oldby.items() if G==g and A==4]
    if not(aa and bb): continue
    h=meta['root_childs'][g]
    roots={verify_word(word(r,'start'),h['root']) for r in aa}
    children={verify_word(word(r,'child'),h['child']) for r in bb}
    assert len(roots)==len(children)==1
    er=arc(next(iter(roots))); ec=arc(next(iter(children)))
    E[g]=(ec-er,er-ec)
    assert len(E[g][0])==h['new_edges']
errors=[]; csv_errors=[]; root_is_final={}; costs={}; score={}; target={}; fallback={}
for k in K:
    g,s,a=k
    r=R[k]; c=K[k]; h=meta['root_childs'][g]; n=h['n']; contact=r['contact']
    assert r['binary_sha256']==ELF and r['budget']==r['work']['requested']==r['work']['actual']==contact['nativeWork']==15000000
    assert int(c['new_edges'])==h['new_edges'] and c['protected'] in ('True','False') and (c['protected']=='True')==bool(contact['protected'])==(a==4)
    assert c['oldfallback'] in ('True','False') and (c['oldfallback']=='True')==bool(contact['oldfallback'])
    assert int(c['target_alive_here'])==int(contact['alive'])
    sc=r['check']['final'] if 'check' in r else r['score']
    p=verify_word(word(r),sc['order_sha256'])
    assert sc['order_sha256']==c['final_word_sha'] and len(p)==n and set(p)==set(range(1,n+1))
    assert sc['legal'] and 0<=sc['C']<=sc['B'] and sc['budget_slack']==sc['B']-sc['C']
    if 'base' in r: assert r['base']['order_sha256']==h['root']
    if 'check' in r and a==4: assert r['check']['child']['order_sha256']==h['child']
    if 'process' in r: assert r['process']['exit']==0
    if g in E:
        e,r0=E[g]; ap=arc(p)
        assert len(e&ap)==int(c['new_retained']) and len(r0&ap)==int(c['removed_root_rediscovered'])
    v=D(sc['score']); score[k]=v
    rec=(D(100)*D(sc['Q_milli']+sc['G_milli'])/(D(sc['Q_milli'])+100000*(n-1)))*(-D(sc['C'])/sc['B']-D(sc['R_milli'])/500000).exp()
    errors.append(abs(rec-v)); csv_errors.append(abs(D(c['score'])-v))
    target[k]=int(c['new_retained'])
    assert 0<=target[k]<=h['new_edges']
    fallback[k]=int(c['oldfallback']=='True')
    root_is_final[k]=(sc['order_sha256']==h['root'])
assert max(errors)<D('1e-23') and max(csv_errors)<D('1e-13')
assert all(len({R[g,s,a][f] for s in seeds[g] for a in (1,4,6)})==1 for g in Gs for f in ('input_sha256','past_sha256'))
assert len({R[g,seeds[g][0],1]['input_sha256'] for g in Gs})==12
assert len({(g,R[g,s,4]['contact']['rootkey'],R[g,s,4]['contact']['childkey']) for g in Gs for s in seeds[g]})==12
assert all(len({R[g,s,a]['contact']['rootkey'] for s in seeds[g] for a in (1,4,6)})==1 for g in Gs)
assert len({K[k]['raw_origin'] for k in oldby})==1 and len({K[k]['raw_origin'] for k in set(R)-set(oldby)})==1
assert {K[k]['raw_origin'] for k in oldby}!={K[k]['raw_origin'] for k in set(R)-set(oldby)}
assert sum(target[g,s,a] for g in Gs for s in seeds[g] for a in (1,4,6))==sum(meta['per_arm_total_retained'].values())
assert {a:sum(target[g,s,a] for g in Gs for s in seeds[g]) for a in (1,4,6)}=={int(a):v for a,v in meta['per_arm_total_retained'].items()}
assert {a:sum(fallback[g,s,a] for g in Gs for s in seeds[g]) for a in (1,4,6)}=={int(a):v for a,v in meta['old_fallback_by_arm'].items()}

e=D('1e-12')
def sign(x,t=D(0)): return 'W' if x>t else 'L' if x<-t else 'T'
def add(x): return str(sum(x,D(0)))
def detail(x):
    g,s,v,d,t,b,fb,same=x
    return dict(graph=g,seed=str(s),exact_score_delta=str(v),delta_retained=d,treated_retained=t,control_retained=b,oldfallback=fb,treated_return_root=same)
results={}
for a in (6,1):
    P0=[]
    for g in Gs:
        for s in seeds[g]:
            k,j=(g,s,4),(g,s,a)
            P0.append((g,s,score[k]-score[j],target[k]-target[j],target[k],target[j],fallback[k],root_is_final[k]))
    for threshold in (D(0),e):
        assert all(sign(x[2])==sign(x[2],threshold) for x in P0)
    dtab={x+y:0 for x,y in I.product('WTL',repeat=2)}
    for g,s,v,d,*_ in P0:dtab[sign(v)+sign(d)]+=1
    def cohort(is_ok):
        r=[x for x in P0 if is_ok(x)]
        return dict(n=len(r),positive_gain_sum=add(x[2] for x in r if x[2]>0),
                    win_tie_loss=[sum(sign(x[2])==s for x in r) for s in 'WTL'],
                    net_score_sum=add(x[2] for x in r))
    by_graph={}
    lo_all,hi_all=0,0; lo_mass=D(0);hi_mass=D(0)
    for g in Gs:
        z0=[p for p in P0 if p[0]==g]
        np=sum(x[3]>0 for x in z0)
        wins=sorted(x[2] for x in z0 if x[2]>0)
        lo=max(0,len(wins)-np); hi=min(len(wins),len(z0)-np)
        lo_all+=lo; hi_all+=hi; lo_mass+=sum(wins[:lo]); hi_mass+=sum(wins[len(wins)-hi:])
        by_graph[g]={
            'win_tie_loss':[sum(sign(x[2])==s for x in z0) for s in 'WTL'],
            'retained_up_same_down':[sum(sign(x[3])==s for x in z0) for s in 'WTL'],
            'win_no_higher_retained':sum(x[2]>0 and x[3]<=0 for x in z0),
            'win_zero_retained4':sum(x[2]>0 and x[4]==0 for x in z0),
            'loss_higher_retained':sum(x[2]<0 and x[3]>0 for x in z0)}
        for pfx,label in (('score','win_tie_loss'),('retained','retained_up_same_down')):
            assert by_graph[g][label]==meta['contrasts'][pfx+'4m'+str(a)]['per_graph'][g]['WTL']
    w=[x for x in P0 if x[2]>0 and x[3]<=0]; mass=sum(x[2] for x in w)
    assert lo_all<=len(w)<=hi_all and lo_mass<=mass<=hi_mass
    candidates=[x for x in P0 if x[4]==0 and x[5]>0 and x[2]>e]
    results[str(a)]={'base':cohort(lambda x:True),'table_score_sign_first_retained_sign_second':dtab,
        'by_graph':by_graph,'wins_with_no_higher_retention':cohort(lambda x:x[2]>0 and x[3]<=0),
        'wins_with_fewer_retained':cohort(lambda x:x[2]>0 and x[3]<0),
        'treated_zero_retained':cohort(lambda x:x[4]==0),
        'loss_with_higher_retention':cohort(lambda x:x[2]<0 and x[3]>0),
        'treated_old_fallback':cohort(lambda x:x[6]),'treated_not_old_fallback':cohort(lambda x:not x[6]),
        'bounds_using_graph_sign_margins_only':[lo_all,hi_all],
        'bounds_positive_mass_using_graph_score_values_and_retained_sign_margins':[str(lo_mass),str(hi_mass)],
        'largest_win_zero_vs_control_positive_retained':detail(max(candidates,key=lambda x:x[2])) if candidates else None,
        'wins_zero_vs_control_positive_retained':len(candidates),
        'wins_zero_vs_control_positive_retained_in_recounted_graphs':sum(x[0] in E for x in candidates),
        'largest_recounted_win_zero_vs_control_positive_retained':
            detail(max((x for x in candidates if x[0] in E),key=lambda x:x[2])) if any(x[0] in E for x in candidates) else None,
        'score_wins_treated_return_root':sum(x[2]>0 and x[7] for x in P0),
        'mean_true_score_delta':str(sum(x[2] for x in P0)/len(P0))}
out=dict(rows=len(K),n_graphs=len(Gs),continuation_seed_count=len(seeds[Gs[0]]),
    exact_final_hashes=len(K),case_target_edge_sets_recovered_under_old_rows=sorted(E),
    exact_target_arc_coverage_rows=sum(g in E for g,s,a in K),max_score_recalc_from_recorded_components=str(max(errors)),
    max_matched_csv_vs_raw_score=str(max(csv_errors)),
    overlaps_verified_not_counted=sorted([g,str(s),a] for g,s,a in overlap),
    row_origin_counts=dict(C.Counter(c['raw_origin'] for c in K.values())),
    old_fallbacks_exact_root=sum(fallback[k] and root_is_final[k] for k in K),
    arm4_returns_exact_root=sum(root_is_final[k] for k in K if k[2]==4),
    score_sign_unchanged_at_tol='1e-12',comparisons=results)
print(json.dumps(out,ensure_ascii=False,indent=2))
