#!/usr/bin/env python3
"""Deterministic fixed-work integration panel. All score/legal outputs independently recomputed and archived.
Modes original, paid_discard, rank, price, rank+price. True 4.52-second benchmark is separate."""
from pathlib import Path
import argparse,gzip,hashlib,json,os,resource,subprocess,sys,statistics,random
H=Path(__file__).resolve().parent;C=H.parent;V=C.parents[2]/'validation/paired-continuations';sys.path.insert(0,str(V));from checker import Instance
sha=lambda b:hashlib.sha256(b).hexdigest()
def cpu():
    r=resource.getrusage(resource.RUSAGE_CHILDREN);return r.ru_utime+r.ru_stime
def stats(d):
    return dict(n=len(d),mean=statistics.mean(d),median=statistics.median(d),wins=sum(x>1e-10 for x in d),ties=sum(abs(x)<=1e-10 for x in d),losses=sum(x< -1e-10 for x in d),min=min(d),max=max(d))
arms=['native','paid','rank','price','both']
def summarize(rows):
    rec={}
    for mode in arms:
        ds=[];rc=[];d1=[];legal=adopted=term=off=0
        for r in rows:
            deltas=[]
            for trial in r['trials']:
                val=float(trial['modes'][mode]['judged']['score']);baseline=float(trial['modes']['native']['judged']['score']);deltas.append(val-baseline);rc.append(val);d1.append(val-baseline);legal+=int(trial['modes'][mode]['judged']['legal'])
                if mode!='native':
                    v=trial['modes'][mode];adopted+=v['counter']['novel_accepted'];term+=v['counter']['final_novel_taken'];off+=v['counter']['novel_offered']
            ds.append(statistics.mean(deltas))
        rec[mode]=dict(score_mean=statistics.mean(rc),delta_graph=stats(ds),delta_trials_descriptive=stats(d1),legal=legal,novel_lookup_offered=off,accepted_new_lookup_edge=adopted,accepted_new_lookup_edge_survived=term)
    return rec
def main():
    p=argparse.ArgumentParser();p.add_argument('split',choices=['train','third']);p.add_argument('--tmp',type=Path,required=True);a=p.parse_args();e1=a.tmp/'fixed-teacher';e2=a.tmp/'strong/strong-fixed';m1=json.loads((C/'teacher-build.json').read_text());assert sha(e1.read_bytes())==m1['binary_sha256']
    if a.split=='train':cases=[r for r in json.loads((C/'train-manifest.json').read_text()) if r['draw']==0]
    else:
        gate=json.loads((H/'strong-freeze.json').read_text());assert sha(e2.read_bytes())==gate['diagnostic_binary_sha256'];assert all(sha((H/n).read_bytes())==s for n,s in gate['files'].items());priv=a.tmp/'strong-private.json';assert sha(priv.read_bytes())==json.loads((H/'third-commitment.json').read_text())['manifest_sha256'];cases=json.loads(priv.read_text())['cases']
    rows=[];rpt=H/(a.split+'-panel.json.gz');out={'binary_sha256':sha(e2.read_bytes()),'base_sha256':sha(e1.read_bytes()),'diagnostic_source_sha256':sha((a.tmp/'strong/strong-fixed.cpp').read_bytes()),'split':a.split,'selection':'all four trained families, first graph'if a.split=='train' else'all 12 previously opaque strong-transfer graphs, two precommitted seeds each','rows':rows}
    for c in cases:
        ip=a.tmp/a.split/(c['id']+'.in');raw=ip.read_bytes();assert sha(raw)==c['input_sha256'];I=Instance.read(ip);tr=[]
        for si,seed in enumerate(c['teacher_seeds']):
            result={};ordered=arms.copy();random.Random(int(seed)).shuffle(ordered)
            for name in ordered:
                j=arms.index(name);env=dict(os.environ,OMP_NUM_THREADS='1',OPENBLAS_NUM_THREADS='1',CF_CAL_TEACHER_SEED=seed,CF_CAL_MODE=str(j-1));t=cpu();q=subprocess.run([e1 if j==0 else e2],input=raw,env=env,stdout=subprocess.PIPE,stderr=subprocess.PIPE,check=True,timeout=60);elapsed=cpu()-t
                rec=I.judge(q.stdout,True);assert rec.get('reason')in ('budget','ok'),(c['id'],j,rec)
                lines=q.stderr.decode().splitlines();final=lines[-1].split();assert final[0]=='CAL_TEACHER';item=dict(judged=rec,paid_actual_CPU_s=elapsed,order=list(map(int,q.stdout.split())),rng_ticks=int(final[1]),clock_queries=int(final[2]),work_ticks=int(final[1])+24*int(final[2]))
                if j:
                    x=lines[-2].split();assert x[0]=='CAL_STRONG' and int(x[1])==j-1,(c['id'],x);item['counter']=dict(zip(['offered','novel_offered','accepted','novel_accepted','dictionary_novel','unique_novel_offered','unique_novel_accepted','final_novel_dict','final_novel_seen','final_novel_taken'],map(int,x[2:]),strict=True));delta=item['counter'];assert delta['final_novel_taken']<=delta['final_novel_seen']<=delta['final_novel_dict'] and delta['final_novel_taken']<=delta['unique_novel_accepted']<=delta['novel_accepted']
                result[name]=item
            a0,b0=result['native'],result['paid'];assert a0['order']==b0['order'] and a0['rng_ticks']==b0['rng_ticks'] and a0['clock_queries']==b0['clock_queries'],(c['id'],si,'sham affected original fixed-work execution')
            tr.append(dict(seed=seed,randomized_mode_order=ordered,modes=result));print(c['id'],si,'deltas',*[round(float(result[x]['judged']['score'])-float(a0['judged']['score']),4)for x in arms[1:]],'newLookup taken/final',*[result['both']['counter'][x] for x in ('unique_novel_accepted','final_novel_taken')],flush=True)
        rows.append(dict(id=c['id'],family=c['family'],input_sha256=c['input_sha256'],trials=tr));rpt.write_bytes(gzip.compress(json.dumps(out,sort_keys=True).encode(),mtime=0))
    groups={'all':rows,**{f:[r for r in rows if r['family']==f]for f in sorted({r['family']for r in rows})}}
    out['groups']={g:summarize(v)for g,v in groups.items()};rpt.write_bytes(gzip.compress(json.dumps(out,sort_keys=True).encode(),mtime=0))
if __name__=='__main__':main()
