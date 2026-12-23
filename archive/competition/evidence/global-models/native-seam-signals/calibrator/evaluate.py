#!/usr/bin/env python3
"""Precommitted evaluation. Use only a released training split or an intact frozen auxiliary model.
Reports original-output score and graph-balanced teacher edge prediction separately."""
from features import *
import argparse,gzip,hashlib,json,resource,subprocess
ARMS=['raw','sinkhorn','static_trained','relational_no_clock','relational']; CUTS=(1,4,8,24,55)
sha=lambda b:hashlib.sha256(b).hexdigest()
def cp():
    r=resource.getrusage(resource.RUSAGE_CHILDREN);return r.ru_utime+r.ru_stime
def measure(rs):
    if not rs:return {'n':0}
    x=np.asarray(rs);return {'n':len(x),'mrr':float(np.mean(1/x)),**{'hit'+str(k):float(np.mean(x<=k)) for k in CUTS}}
def rates(rows,field):
    return {arm:{k:float(np.mean([r['prediction'][arm][field][k] for r in rows if r['prediction'][arm][field]['n']]))for k in ['mrr']+['hit'+str(z) for z in CUTS]}for arm in ARMS}
def wins(xs):
    a=np.asarray(xs);return {'win':int(np.sum(a>1e-10)),'tie':int(np.sum(np.abs(a)<=1e-10)),'loss':int(np.sum(a< -1e-10)),'mean':float(a.mean()),'median':float(np.median(a)),'min':float(a.min()),'max':float(a.max())}
def summarize(rows):
    return dict(graphs=len(rows),teacher_mutual_arc_fraction=float(np.mean([x['teacher_common'] for x in rows])),prediction_all=rates(rows,'all'),prediction_non_clock=rates(rows,'non_clock'),teacher_hit_rel_minus_raw=wins([r['prediction']['relational']['all']['hit8']-r['prediction']['raw']['all']['hit8'] for r in rows]),teacher_hit_rel_minus_static=wins([r['prediction']['relational']['all']['hit8']-r['prediction']['static_trained']['all']['hit8'] for r in rows]),original_score={x:float(np.mean([float(r['native'][x]['judged']['score'])for r in rows]))for x in ARMS},original_score_rel_minus={x:wins([float(r['native']['relational']['judged']['score'])-float(r['native'][x]['judged']['score'])for r in rows])for x in ARMS[:-1]},original_score_trained_no_clock_minus_raw=wins([float(r['native']['relational_no_clock']['judged']['score'])-float(r['native']['raw']['judged']['score'])for r in rows]),initial_native=float(np.mean([r['native']['raw']['log']['initial']for r in rows])),teacher_mean=float(np.mean([r['teacher_score_mean']for r in rows])),native_legal={x:sum(r['native'][x]['judged']['legal']for r in rows)for x in ARMS},final_arcs_rel_only_in_trained_not_raw_top8=float(np.mean([r['native']['relational']['final_rel_not_raw_top8']for r in rows])))
def main():
    p=argparse.ArgumentParser();p.add_argument('split',choices=['train','aux']);p.add_argument('--tmp',type=Path,required=True);p.add_argument('--limit',type=int);a=p.parse_args();bin=a.tmp/'calibrator';sig=sha(bin.read_bytes())
    if a.split=='aux':
        gate=json.loads((H/'model-freeze.json').read_text());assert sig==gate['solver_binary_sha256'] and all(sha((H/n).read_bytes())==s for n,s in gate['files'].items())
        assert a.limit is None,'auxiliary data may only be evaluated once as a full panel'
    f=H/(a.split+'-teacher.json.gz');ds=json.load(gzip.open(f,'rt'))['rows'];rows=[]
    if a.limit is not None:ds=ds[:a.limit]
    mod=json.loads((H/'weights.json').read_text());coef={i:np.array([mod['models'][i][name]for name in NAMES])for i in ARMS[2:]}
    for d in ds:
        ip=a.tmp/a.split/(d['id']+'.in');inn=ip.read_bytes();assert sha(inn)==d['input_sha256'];I=Instance.read(ip);X,valid,h,sink,clocks=compute(I);n=I.n;zall=int(valid.sum())
        clockedges=set()
        for c in clocks:
            w=np.argsort(c).tolist();clockedges.update(zip(w,w[1:]))
        teacherws=[[int(z)-1 for z in s['order']]for s in d['arms']];edg=[list(zip(w,w[1:]))for w in teacherws];target=sum(edg,[]);targetnc=[(u,v) for u,v in target if (u,v) not in clockedges]
        ranks={};pred={};native={};sets={}
        # Evaluate every actual C++ rank. Python only provides completely independent filter/feature cross-checks.
        for j,arm in enumerate(ARMS):
            q=subprocess.run([bin,'--arm',str(j),'--ranks','--k','500'],input=inn,stdout=subprocess.PIPE,stderr=subprocess.PIPE,check=True,timeout=30)
            ls=q.stdout.decode().splitlines();assert len(ls)==n
            dicts=[[int(x)-1 for x in s.split()]for s in ls];score=(h if j==0 else sink if j==1 else X@coef[arm]);rank=np.full((n,n),n+1,dtype=np.int32)
            shas=sha(q.stdout);top8dis=full_dis=0;max_rank_score_inversion=0.;eligible_matched=0
            for u,ds0 in enumerate(dicts):
                inds=np.flatnonzero(valid[u]);assert len(ds0)==len(set(ds0)) and set(ds0)==set(inds),(arm,d['id'],u,'eligibility',set(ds0)^set(inds));eligible_matched+=len(ds0)
                cross=inds[np.argsort(-score[u,inds],kind='stable')]
                top8dis+=len(set(cross[:8])^set(ds0[:8]));full_dis+=np.count_nonzero(cross!=ds0);rank[u,ds0]=np.arange(1,len(ds0)+1);sc=score[u,ds0]
                if len(sc)>1:max_rank_score_inversion=max(max_rank_score_inversion,float(np.max(np.diff(sc))))
            assert eligible_matched==zall and max_rank_score_inversion<1e-5,(d['id'],arm,max_rank_score_inversion)
            rs=[int(rank[u,v]) for u,v in target];assert max(rs)<=n,('genuine teacher arc filtered',d['id'],j)
            ranks[arm]=rank;sets[arm]={(u,v)for u in range(n)for v in dicts[u][:8]}
            pred[arm]={'all':measure(rs),'non_clock':measure([int(rank[u,v])for u,v in targetnc]),'dictionary_sha256':shas,'independent_top8_symmetric_diff':top8dis,'independent_rank_disagreements':int(full_dis),'max_score_inversion':max_rank_score_inversion}
        fixed=None;start0=None
        for j,arm in enumerate(ARMS):
            t=cp();q=subprocess.run([bin,'--arm',str(j),'--k','8','--sweeps','24'],input=inn,stdout=subprocess.PIPE,stderr=subprocess.PIPE,check=True,timeout=45);paid=cp()-t;lg=json.loads(q.stderr);res=I.judge(q.stdout,pairwise=True);assert res.get('reason')in ('ok','budget'),(d['id'],j,res)
            assert res['C']==lg['final_C'] and abs(float(res['score'])-lg['final'])<2e-10
            if fixed is None:fixed=lg['proposals'];start0=(lg['initial'],lg['initial_C'])
            assert lg['proposals']==fixed and (lg['initial'],lg['initial_C'])==start0
            word=[int(x)-1 for x in q.stdout.split()];ea=set(zip(word,word[1:])); qset=sets['relational']-sets['raw'];native[arm]={'log':lg,'judged':res,'paid_actual_cpu_s':paid,'order':[x+1 for x in word],'final_dictionary_arcs':len(ea&sets[arm]),'final_arc_intersection_teacher_union':len(ea&(set(edg[0])|set(edg[1]))),'final_rel_not_raw_top8':len(ea&qset)}
        row={'id':d['id'],'family':d['family'],'input_sha256':d['input_sha256'],'n':n,'eligible_arcs':zall,'teacher_common':len(set(edg[0])&set(edg[1]))/(n-1),'teacher_score_mean':float(np.mean([float(a0['judged']['score'])for a0 in d['arms']])),'prediction':pred,'native':native,'top8':{'raw':len(sets['raw']),'relation':len(sets['relational']),'rel_not_raw':len(sets['relational']-sets['raw']),'teacher_found_rel_not_raw':sum((u,v)in sets['relational']-sets['raw']for u,v in target),'teacher_found_raw_not_rel':sum((u,v)in sets['raw']-sets['relational']for u,v in target)}};rows.append(row)
        print(d['id'],'rec8',*[round(pred[x]['all']['hit8'],3)for x in ARMS],'raw score',*[round(float(native[x]['judged']['score']),3)for x in ARMS],flush=True)
    families=sorted({r['family']for r in rows});groups={'all':rows,**{f:[r for r in rows if r['family']==f]for f in families}}
    for name,fms in [('familiar',set(families)-{'directed-affinity','risk-coupled'}),('OOD',{'directed-affinity','risk-coupled'})]:
        subset=[r for r in rows if r['family']in fms]
        if subset:groups[name]=subset
    out=dict(solver_binary_sha256=sig,teacher_sha256=sha(f.read_bytes()),split=a.split,groups={k:summarize(v)for k,v in groups.items()},rows=rows)
    filename=a.split+'-evaluation'+('-partial'if a.limit is not None else '');(H/(filename+'.json.gz')).write_bytes(gzip.compress(json.dumps(out,sort_keys=True).encode(),mtime=0));print('saved',filename,flush=True)
if __name__=='__main__':main()
