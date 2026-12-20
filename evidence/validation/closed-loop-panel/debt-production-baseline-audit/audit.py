#!/usr/bin/env python3
"""DebtHarbor old production contrasts; reconstruct from checked integer receipts."""
import collections as C,hashlib,itertools as I,json,sys
from decimal import Decimal as D,getcontext
from fractions import Fraction as F
from pathlib import Path
getcontext().prec=60
KNOWN=['af77f3ea3dacefebda36fe29882d32fd486e05bf','1f78b0cfa0b281ddacf33a1197aa7680ffc82c8c',
       'f6067e7c4f56d19463195b30f0d3b457a4ae2830','bbdd5c532d3cd03860a6f454033e55b9c968ec84',
       'fd1cf84711e58ab0912c5685309dfb374efe17a7']
inline=sys.argv[1]=='--inline'
if inline:
    raw=[x.encode() for x in sys.argv[2:7]]
    stdout_attested={p:(gis,v,int(n)) for p,gis,v,n in json.loads(sys.argv[7])}
else:
    raw=[Path(a).read_bytes() for a in sys.argv[1:]]
    stdout_attested={}
git=lambda b:hashlib.sha1((f'blob {len(b)}\0').encode()+b).hexdigest()
assert list(map(git,raw))==KNOWN
p0,p1=map(json.loads,raw[:2]); primary=[[json.loads(s,parse_float=D) for s in a.splitlines()] for a in raw[2:4]]
reported=json.loads(raw[4],parse_float=D)
assert p0['cases']==p1['cases'] and p0['arms']==p1['arms'] and p0['host']==p1['host']
assert p0['locked_host_core']==p1['locked_host_core'] and p0['observer']==p1['observer']==False
plan_cases={r['id']:r for r in p0['cases']}
Gs=sorted(plan_cases);assert len(Gs)==6==len({r['family'] for r in p0['cases']})
A=['active','single','discard','native1','native2']
sources={a:(p0['arms'][a]['source_sha256'],p0['arms'][a]['exe_sha256']) for a in A}
assert sources['native1']==sources['native2'] and len(set(sources.values()))==4
assert p0['arms']['native1']['exe']==p0['arms']['native2']['exe']
R={}; errors=[]; orderids=set(); sources_on_raw={}; verified_paths=set()
PATH0='evidence/validation/closed-loop-panel/'
sha=lambda b:hashlib.sha256(b).hexdigest()
for p,rs in zip((p0,p1),primary):
    assert len(rs)==30 and p['schedule']==[[r[k] for k in ('case','block','slot','arm')] for r in rs]
    for r in rs:
        g,b,a=[r[k] for k in ('case','block','arm')]; case=plan_cases[g]; c=r['checked']
        assert a in A and r['input_sha256']==case['sha256'] and r['source_sha256']==sources[a][0]
        assert r['limits'] and c['legal'] and r['exit']==0 and r['cpu_ms']<5000 and r['rss_kib']<256*1024
        assert r['scored']==c['score'] and r['output_sha256']==c['order_sha256'] and 0<=c['C']<=c['B']==case['budget']
        assert c['budget_slack']==c['B']-c['C']
        file=f"{g}.b{b}.{a}.out"
        path=f"{PATH0}debt-main-r{b}/{file}"
        if inline:
            assert stdout_attested[path][1:]==(r['output_sha256'],case['n'])
        else:
            w=Path(sys.argv[3+b]).with_name(file).read_bytes()
            assert sha(w)==r['output_sha256']
            jobs=list(map(int,w.split()))
            assert len(jobs)==case['n'] and set(jobs)==set(range(1,case['n']+1))
            assert sha((' '.join(map(str,jobs))+'\n').encode())==r['output_sha256']
            stdout_attested[path]=(git(w),sha(w),case['n'])
        verified_paths.add(path)
        H=c['G_milli']+c['Q_milli']; U=c['Q_milli']+100000*(case['n']-1)
        w=(D(100)*H/U)*(-D(c['C'])/c['B']-D(c['R_milli'])/500000).exp()
        v=D(c['score']);errors.append(abs(w-v))
        R[g,b,a]=v
        orderids.add((g,b,r['output_sha256']))
        sources_on_raw.setdefault(a,set()).add(r['source_sha256'])
assert max(errors)<D('1e-23') and len(R)==len(primary[0])+len(primary[1])==reported['n_records']==60
K={(g,b) for g in Gs for b in range(2)}
assert set(R)=={(g,b,a) for g,b in K for a in A}
M={k:(R[k+('native1',)]+R[k+('native2',)])/2 for k in K}
def fmt(f):return str(D(f.numerator)/D(f.denominator))
def mean(X): return sum(map(F,X),F(0))/len(X)
def sign(x,t=D('1e-12')):return 1 if x>t else -1 if x<-t else 0
def facts(rows):
    return {'n':len(rows),'mean':fmt(mean(rows)),'sum':str(sum(rows)),
            'WTL':[sum(sign(x)==s for x in rows) for s in (1,0,-1)]}
D0={}
GS={};T={}
for item,s in reported['contrasts'].items():
    a,b=item.split('-')
    spec={}
    for g,k in sorted(K):
        aa=a.removeprefix('abs'); x=R[g,k,aa[0].lower()+aa[1:]]
        y=M[g,k] if b=='nativeMean' else R[g,k,b]
        d=x-y
        spec[g,k]=abs(d) if a.startswith('abs') else d
    D0[item]=spec
    by={g:mean([spec[g,j] for j in (0,1)]) for g in Gs}
    assert all(abs(spec[g,k]-s['blocks'][g][k])<D('1e-12') for g,k in K)
    assert all(abs(D(fmt(by[g]))-s['per_graph'][g])<D('1e-12') for g in Gs)
    assert abs(D(fmt(mean(list(by.values()))))-s['graph']['mean'])<D('1e-12')
    assert facts(list(by.values()))['WTL']==s['graph']['WTL']
    GS[item]=facts(list(by.values()));T[item]=facts(list(spec.values()))
for k in K:
    assert D0['active-discard'][k]==D0['active-nativeMean'][k]-D0['discard-nativeMean'][k]==D0['active-single'][k]+D0['single-discard'][k]
native_gaps={k:R[k+('native1',)]-R[k+('native2',)] for k in K}
left={k:R[k+('active',)]-R[k+('native1',)] for k in K}
right={k:R[k+('active',)]-R[k+('native2',)] for k in K}
assert all((left[k]+right[k])/2==D0['active-nativeMean'][k] for k in K)
def choice(sets):
    zz=[F(0)]*3; vals=[]; n=len(K)
    for ii in I.product((0,1),repeat=len(sets)):
        vv=sum((sum((F(right[k] if i else left[k]) for k in s),F(0)) for i,s in zip(ii,sets)),F(0))/n
        vals.append(vv)
    t=F(1,10**12)
    assert mean(vals)==mean(list(D0['active-nativeMean'].values()))
    return dict(choices=len(vals),min=fmt(min(vals)),max=fmt(max(vals)),
                positive=sum(x>t for x in vals),negative=sum(x<-t for x in vals),ties=sum(-t<=x<=t for x in vals))
Ss={k:{(g,b) for g,b in K if g==k} for k in Gs}
straddle=[(g,b) for g,b in sorted(K) if sign(left[g,b])*sign(right[g,b])<0]
roll_graphs={g:{r:fmt(mean([L[g,b] for b in (0,1)])) for r,L in
            [('A-N1',left),('A-N2',right),('A-MEAN',D0['active-nativeMean']),('A-D',D0['active-discard']),('A-S',D0['active-single'])]}
            for g in Gs}
R0=R
assert set(stdout_attested)==verified_paths and len(verified_paths)==60
out=dict(rows=len(R0),stdout_sha_and_permutation_rows=len(verified_paths),
    raw_stdout_git_sha256_manifest=stdout_attested,all_raw_production_order_sha_unique_within_graph_block=len(orderids)==60,
    planned_same_native_source_sha=sources['native1'][0],planned_same_native_ELF_sha=sources['native1'][1],
    locked_host_core=p0['locked_host_core'],max_independent_score_from_receipt_components_error=str(max(errors)),
    published_complete_reconciliation=True,reported_block_and_graph_effects={'equal_graph':GS,'all_paired_blocks':T},
    proportion_of_active_minus_paid_equal_to_native_minus_paid=fmt(-mean(list(D0['discard-nativeMean'].values()))/mean(list(D0['active-discard'].values()))),
    proportion_of_active_minus_paid_equal_to_single_minus_paid=fmt(mean(list(D0['single-discard'].values()))/mean(list(D0['active-discard'].values()))),
    active_vs_RNG_reference_role1=facts(list(left.values())),active_vs_RNG_reference_role2=facts(list(right.values())),
    native1_minus_native2=facts(list(native_gaps.values())),
    active_between_two_native_outcomes={'n':len(straddle),'keys':straddle},
    active_baseline_enumeration={'one_role_global':choice([set(K)]),
        'one_role_each_graph_across_its_two_blocks':choice([Ss[g] for g in Gs]),
        'one_role_each_already_observed_block':choice([{k} for k in sorted(K)])},
    per_graph=roll_graphs,
    per_round={str(b):{s:facts([V[g,b] for g in Gs]) for s,V in D0.items()} for b in (0,1)})
print(json.dumps(out,indent=2,default=str))
