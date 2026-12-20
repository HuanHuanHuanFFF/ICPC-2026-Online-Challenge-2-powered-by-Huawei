#!/usr/bin/env python3
"""Check preexisting own joint-proposal/continuation receipts; no solver."""
import base64,collections as C,csv,gzip,hashlib,io,itertools as I,json,re,sys,tarfile
from decimal import Decimal as D,getcontext
from fractions import Fraction as F
from pathlib import Path
getcontext().prec=70
PRE='evidence/search-dynamics/consensus-forecast/'
ARCH_SHA='47ba04dbefe2388f9150dc53c16dd162936d246e20a5630665d6f3aa678b57cb'
ARCH_GIT='c0bf33acf796febeea8077baf900d2e0e69c1224'
SUMMARY_GIT='c1c2bc79422bfab36602fd6f96a4604cb9eeac4d'
REPLAY='d74140cb226ba92721339ba4f759ceda0657f779519f1fc58cad6f8ef7da635d'
NOM='fdc3b42d293c35b2662411cffa0940d012a60f8d7cd07c665cc328585b0e02bf'
sha=lambda b:hashlib.sha256(b).hexdigest()
git=lambda b:hashlib.sha1((f'blob {len(b)}\0').encode()+b).hexdigest()
if sys.argv[1]=='--stream':
    raw=base64.b64decode(sys.stdin.buffer.read(1454296),validate=True)
    index=json.loads(sys.argv[2]); raw_meta=json.loads(sys.argv[3]); summary=sys.argv[4].encode()
else:
    a,i,m,s=map(Path,sys.argv[1:])
    raw=a.read_bytes(); summary=s.read_bytes()
    index=next(x['files'] for x in json.loads(re.search(r'\x60\x60\x60json\s*(.*?)\x60\x60\x60',i.read_text(),re.S)[1])
               if x['archive'].endswith('1700-01.tar.gz'))
    raw_meta={PRE+str(x.relative_to(m)).replace('\\','/'):[git(x.read_bytes()),x.read_text()] for x in (m/'raw-bundle').glob('*/*.json')}
assert sha(raw)==ARCH_SHA and git(raw)==ARCH_GIT and git(summary)==SUMMARY_GIT
pub=json.loads(summary)
index=[r for r in index if re.search(r'/raw-bundle(?:-replay)?/',r['path'])]
assert len(index)==108 and len({r['path'] for r in index})==108
assert len(raw_meta)==40
meta_git_inventory_sha=sha((''.join(f"{p}\t{raw_meta[p][0]}\n" for p in sorted(raw_meta))).encode())
assert meta_git_inventory_sha=='ee93b88071c51e3eaf79be429695558bc309fd3612053cb18cb0db6109c1d916'
F0={}
with tarfile.open(fileobj=io.BytesIO(raw),mode='r:gz') as a:
    assert len(set(a.getnames()))==len(a.getnames())
    for r in index:
        b=a.extractfile(r['path']).read()
        assert len(b)==r['size'] and sha(b)==r['sha256']
        F0[r['path']]=gzip.decompress(b)
def canon(word):
    t=tuple(map(int,word.split()))
    assert set(t)==set(range(1,len(t)+1)) and len(t)>1
    return t
def wordhash(w):return sha((' '.join(map(str,w))+'\n').encode())
eps=D('1e-12')
def sign(x,t=eps):return 1 if x>t else -1 if x<-t else 0
def fmt(x):return str(D(x.numerator)/D(x.denominator))
def mean(v):return sum(map(F,v),F(0))/len(v)
def st(v):
    return {'n':len(v),'mean':fmt(mean(v)),'sum':str(sum(v,D(0))),
            'WTL':[sum(sign(x)==s for x in v) for s in (1,0,-1)]} if v else {'n':0}
stage_rows={};all_routes=C.defaultdict(set);all_tangent_added=C.defaultdict(set)
meta_size_by_root={}
for name,(identity,rb) in sorted(raw_meta.items()):
    assert git(rb.encode())==identity and name.startswith(PRE+'raw-bundle/')
    m=json.loads(rb)
    layer,fn=name[len(PRE+'raw-bundle/'):].split('/')
    g=fn[:-5]
    assert g==m['graph'] and m['bin_sha256']==NOM
    ts=list(csv.DictReader(F0[name[:-5]+'.tsv.gz'].decode().splitlines(),delimiter='\t'))
    K={(x['arm'],x['rank'],x['order']):x for x in ts}
    assert len(K)==len(ts)==m['rows']==384
    assert len({x['root'] for x in ts})==1
    rt=D(ts[0]['root'])
    ok={k:x for k,x in K.items() if sign(D(x['score'])-rt)>0}
    assert all(x['geom']==x['aff']=='1' for x in ok.values())
    archive={}
    for ln in F0[name[:-5]+'.words.gz'].decode().splitlines():
        *ks,word=ln.split(maxsplit=3)
        k=tuple(ks); assert k not in archive and k in K
        w=canon(word); d=K[k]; pos={str(x):j for j,x in enumerate(w)}
        assert pos[d['u']]+1==pos[d['v']] and pos[d['x']]+1==pos[d['y']] and pos[d['v']]<pos[d['x']]
        h=wordhash(w)
        assert len(m['input'])==len(h)==64
        archive[k]=h
        meta_size_by_root[layer,g]=len(w)
    assert set(ok)<=set(archive)
    assert len(ok)==m['scored_true_winners']
    assert sum(int(x['geom']) for x in ts)==m['geometric'] and sum(int(x['aff']) for x in ts)==m['affordable']
    assert sum(x['joint_tangent']!='NA' and int(x['joint_tangent'])>0 for x in ts)==m['unc_positive']
    assert bool(ok)==bool(m['best'])
    both={k for k,x in ok.items() if int(x['solo_u_tangent'])<=0 and int(x['solo_x_tangent'])<=0}
    gains={k:D(x['score'])-rt for k,x in ok.items()}
    if ok:
        bk=tuple(m['best'][1:4])
        assert bk in ok and archive[bk]==m['best'][4] and abs(max(gains.values())-gains[bk])<eps
        gain=gains[bk]
        assert abs(D(str(m['best'][0]))-gain)<eps
    else: gain=D(0)
    all_routes[layer].update((m['input'],archive[k]) for k in ok)
    all_tangent_added[layer].update((m['input'],archive[k]) for k in both)
    stage_rows[layer,g]={'meta':m,'score_gross':gain,'root_score':rt,
       'query_positive':len(ok),'query_joint_only':len(both),
       'positive_distinct':len({archive[k] for k in ok}),
       'joint_only_distinct':len({archive[k] for k in both}),
       'positive_distinct_set':{(m['input'],archive[k]) for k in ok},
       'joint_distinct_set':{(m['input'],archive[k]) for k in both},
       'nominated_other_word_set':{(m['input'],archive[k]) for k in set(ok)-both},
       'selected_joint_tangent_pair':bool(m['best']) and tuple(m['best'][1:4]) in both,
       'selected_word_joint_tangent_some_row':bool(m['best']) and m['best'][4] in {archive[k] for k in both}}
assert len(stage_rows)==40
SR={}
for layer,s0 in pub['source_only'].items():
    R=[v for (a,g),v in stage_rows.items() if a==layer]
    assert len(R)==s0['parents'] and len(R)*384==s0['queries']
    for field,key in [('geometric','DAG_and_windows'),('affordable','hard_and_geo')]:
        assert sum(r['meta'][field] for r in R)==s0[key]
    assert sum(r['query_positive'] for r in R)==s0['true_positive']
    assert sum(r['query_joint_only'] for r in R)==s0['positive_even_both_individual_tangents_nonpositive']
    assert sum(r['score_gross']>0 for r in R)==s0['positive_parents']
    assert abs(D(s0['best_of_graph_mean'])-D(fmt(mean([r['score_gross'] for r in R]))))<eps
    if s0['best']:
        assert abs(D(s0['best'][0])-max(r['score_gross'] for r in R))<eps
    else: assert all(r['score_gross']==0 for r in R)
    SR[layer]={**{k:s0[k] for k in ('parents','queries','DAG_and_windows','hard_and_geo','true_positive','positive_parents')},
       'positive_score_word_identities':len(all_routes[layer]),
       'positive_uncapped_tangent_rows':sum(r['meta']['unc_positive'] for r in R),
       'positive_joint_nonpositive_solo_queries':sum(r['query_joint_only'] for r in R),
       'positive_joint_nonpositive_solo_word_identities':len(all_tangent_added[layer]),
       'selected_gross_fixed_mean_all_roots':fmt(mean([r['score_gross'] for r in R]))}
Rc=[]; validations=[]; roots={}; all_seen=set()
for name,b in sorted(F0.items()):
    if '/raw-bundle-replay/' not in name:continue
    z=json.loads(b); g,layer=z['source'],z['stage']; k=layer,g
    assert k not in roots and z['replay_sha']==REPLAY
    r=stage_rows[k]; m=r['meta']; roots[k]=(z['input'],z['parent'])
    assert z['input']==m['input'] and z['parent']==m['parent']
    assert z['adopted']==bool(m['best']) and abs(D(str(z['one_parent_cpu_generator']))-D(str(m['cpu'])))<eps
    assert abs(D(str(z['gain']))-r['score_gross'])<eps
    ends={}
    seeds={int.from_bytes(hashlib.sha256(f'consensus-joins/replay-v1/{g}/{layer}/{j}'.encode()).digest()[:7],'big') for j in (0,1)}
    for y in z['runs']:
        q,seed,arm=y['quota'],y['seed'],y['arm'];kc=q,seed,arm; t=y['checked']; v=D(t['score'])
        assert kc not in ends and kc in set(I.product((3000000,15000000),seeds,('adopt','discard')))
        assert t['legal'] and 0<=t['C']<=t['B'] and t['budget_slack']==t['B']-t['C']
        w=canon(y['word']); n=len(w)
        assert n==meta_size_by_root.get(k,n) and wordhash(w)==t['order_sha256']
        rec=(D(100)*D(t['Q_milli']+t['G_milli'])/(D(t['Q_milli'])+100000*(n-1)))*(-D(t['C'])/t['B']-D(t['R_milli'])/500000).exp()
        validations.append(abs(rec-v))
        c=y['counters']
        assert int(c['arm'])==0 and int(c['requested'])==int(c['actual'])==q
        assert bool(y['alias'])==(arm=='adopt' and not z['adopted'])
        ends[kc]=y
        all_seen.add((g,layer,q,seed,arm))
    assert len(ends)==8
    age=layer.split('.')[1]
    for q,seed in I.product((3000000,15000000),seeds):
        u,v=ends[q,seed,'adopt'],ends[q,seed,'discard']
        if not z['adopted']:
            assert u['checked']==v['checked'] and u['counters']==v['counters'] and u['word']==v['word']
        assert u['checked']['Q_milli']==v['checked']['Q_milli'] and u['checked']['B']==v['checked']['B']
        vv,dd=D(u['checked']['score']),D(v['checked']['score'])
        Rc.append(dict(graph=g,layer=layer,age=age,quota=q,seed=str(seed),adopted=z['adopted'],joint_only=r['selected_joint_tangent_pair'],apos=vv,dpos=dd,
                        delta=vv-dd,gain=r['score_gross'],root_score=r['root_score'],adopt_sha=u['checked']['order_sha256'],discard_sha=v['checked']['order_sha256']))
assert len(all_seen)==224 and len(roots)==28 and len(Rc)==112 and max(validations)<D('1e-23')
assert len({g for g,layer,q,s,a in all_seen})==7
R={}; Q={}
for age in ('0','1'):
    for quota in (3000000,15000000):
        rows=[r for r in Rc if r['age']==age and r['quota']==quota]
        act=[r for r in rows if r['adopted']]
        v=[r['delta'] for r in rows]; graph={}
        for g in sorted({r['graph'] for r in rows}):
            graph[g]=[r['delta'] for r in rows if r['graph']==g]
        base=pub['actual_continuation'][f'{age}-{quota}']
        assert len(rows)==base['paired'] and len(rows)==28 and len(graph)==7 and all(len(w)==4 for w in graph.values())
        assert abs(D(fmt(mean(v)))-D(str(base['mean'])))<eps and abs(D(fmt(mean(list(map(mean,graph.values())))))-D(str(base['mean'])))<eps
        assert [sum(sign(x)==s for x in v) for s in (1,-1)]==[base['positive'],base['negative']]
        assert all(abs(D(fmt(mean(xs)))-D(str(base['per_graph'][g])))<eps for g,xs in graph.items())
        assert [sum(sign(D(fmt(mean(xs))))==s for xs in graph.values()) for s in (1,0,-1)]==base['win_tie_loss_graphmeans']
        R[f'{age}-{quota}']={
          'all':st(v),'distinct_changed_starts_pair_subset':st([r['delta'] for r in act]),
          'initial_gain_mean_all_roots':fmt(mean([r['gain'] for r in rows])),
          'selected_joint_only_candidates_paired_terminal':st([r['delta'] for r in rows if r['joint_only']]),
          'other_changed_starts_paired_terminal':st([r['delta'] for r in act if not r['joint_only']]),
          'followon_gain_adopt_minus_discard_net_of_initial':st([r['delta']-r['gain'] for r in rows]),
          'changed_starts_delta_minus_own_initial_gain':st([r['delta']-r['gain'] for r in act]),
          'adopt_end_below_its_own_start_beyond_rounding':sum(r['apos']+eps<r['root_score']+r['gain'] for r in rows),
          'discard_end_below_its_own_start_beyond_rounding':sum(r['dpos']+eps<r['root_score'] for r in rows),
          'largest_actual_paired_loss':min(rows,key=lambda r:r['delta'])}
    early={(r['graph'],r['layer'],r['seed']):r for r in Rc if r['age']==age and r['quota']==3000000}
    late={(r['graph'],r['layer'],r['seed']):r for r in Rc if r['age']==age and r['quota']==15000000}
    assert set(early)==set(late)
    ct=C.Counter((sign(early[k]['delta']),sign(late[k]['delta'])) for k in early)
    Q[age]={
      'distinct_seeds_and_roots':len(early),
      'signed_adopt_minus_discard_crosstab_3M_first':{f'{a},{b}':ct[a,b] for a,b in I.product((1,0,-1),repeat=2)},
      'adopt_15M_below_same_start_3M':sum(sign(late[k]['apos']-early[k]['apos'])<0 for k in early),
      'discard_15M_below_same_start_3M':sum(sign(late[k]['dpos']-early[k]['dpos'])<0 for k in early)}
E=[v for k,v in stage_rows.items() if k[0]!='native']
Mx=max((r['score_gross'],k) for k,r in stage_rows.items())
peak=[r for r in Rc if (r['layer'],r['graph'])==Mx[1]]
declines=[]
for k in {(r['graph'],r['layer'],r['seed']) for r in Rc}:
    short=next(r for r in Rc if (r['graph'],r['layer'],r['seed'])==k and r['quota']==3000000)
    long=next(r for r in Rc if (r['graph'],r['layer'],r['seed'])==k and r['quota']==15000000)
    for arm in ('apos','dpos'):
        d=long[arm]-short[arm]
        if sign(d)<0:
            declines.append(dict(graph=k[0],layer=k[1],seed=k[2],arm=arm,changed_start=short['adopted'],
                                  score_at_3M=str(short[arm]),score_at_15M=str(long[arm]),delta=str(d)))
declines.sort(key=lambda x:D(x['delta']))
out=dict(meta_git_inventory_sha256=meta_git_inventory_sha,source_aggregate_versus_signed_members=SR,
    early_totals={
       'positive_query_rows':sum(v['query_positive'] for v in E),
       'root_specific_positive_word_identities':sum(v['positive_distinct'] for v in E),
       'physical_graph_word_identities_ignoring_parent':len(set().union(*(v['positive_distinct_set'] for v in E))),
       'positive_joint_only_query_rows':sum(v['query_joint_only'] for v in E),
       'root_specific_joint_only_word_identities':sum(v['joint_only_distinct'] for v in E),
       'graph_joint_only_word_identities_ignoring_parent':len(set().union(*(v['joint_distinct_set'] for v in E))),
       'root_specific_joint_only_words_also_other_nominations':sum(len(v['joint_distinct_set']&v['nominated_other_word_set']) for v in E),
       'top_selected_children_matching_joint_only_nomination':sum(v['selected_joint_tangent_pair'] for v in E),
       'top_child_word_matching_some_joint_only_nomination':sum(v['selected_word_joint_tangent_some_row'] for v in E),
       'joint_only_top_selected_root_contexts':[
           {'stage':a,'graph':g,'gain':str(v['score_gross'])}
           for (a,g),v in sorted(stage_rows.items()) if v['selected_joint_tangent_pair']],
       'nominal_root_snapshots':len(E),'physical_input_root_sha_pairs':len(set(roots.values())),
       'physically_changed_root_snapshots':sum(v['score_gross']>0 for v in E)},
    tape={'logical_rows':len(all_seen),'same_start_aliases_cached':sum(not r['adopted'] for r in Rc),
          'actual_subprocess_invocations_by_wrapper':len(all_seen)-sum(not r['adopted'] for r in Rc),
          'physical_graphs':7,'replay_ELF':REPLAY,'max_score_recalc_ledger_error':str(max(validations))},
    matched_terminal=R,cross_quotas_same_seed_not_same_path=Q,actual_decline_of_same_arm_at_longer_quota=declines,
    strongest_initial_root={'initial_gain':str(Mx[0]),'layer':Mx[1][0],'graph':Mx[1][1],'matched_endpoints':peak})
print(json.dumps(out,indent=2,default=str))
