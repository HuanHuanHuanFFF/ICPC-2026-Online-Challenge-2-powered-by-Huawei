#!/usr/bin/env python3
from score_population_panels import prep,Instance,R,B,L,LOCK,sha,limits,STOP
from pathlib import Path
from collections import defaultdict
import argparse,gzip,json,time,math,fcntl,subprocess
X=B/'parity-shadow-panel';X.mkdir(exist_ok=True)
def quant(v):
 z=sorted(v);return [len(z),min(z,default=None),z[(len(z)-1)//2]if z else None,z[int(.95*(len(z)-1))]if z else None,max(z,default=None)]
def agg(r):
 x=[q for v in r for q in v['charts']if q['positive_source']];out={}
 for lab,a in [('all',x),('entire_cube_affordable',[s for s in x if s['all_hard']]),('cube_hits_hard_B',[s for s in x if not s['all_hard']])]:
  d=[s for s in a if s['selected_is_hard']];lo=[s['joint_guaranteed_gain']for s in a];up=[s['joint_possible_gain_upper']for s in a];out[lab]=dict(charts=len(a),nonempty_charts=sum(q['legal_switches']>0 for q in a),switch_count=quant([q['legal_switches']for q in a]),root_is_certified_optimal=sum(s['root_certified']for s in a),root_uniquely_certified=sum(s['root_certified']and s['root_tangent_maximizers_capped_at_two']==1 for s in a),returned_tangent_word_is_not_hard=len(a)-len(d),selected_is_certified_optimal=sum(s['selected_certified']for s in a),unresolved_charts=sum(not(s['root_certified']or s['selected_certified'])for s in a),physical_gain_exceeding_1e9neg=sum(v>1e-9 for v in lo),legal_lower_gain=quant(lo),original_gain_upper=quant(up),largest_unresolved_interval=max((b-a for a,b in zip(lo,up)),default=None),positive_candidate_mutated_slots=quant([len(s['selected_positions'])for s in a if s['joint_guaranteed_gain']>1e-9]),roots_with_one_verified_valid_improving_parity=len({(s['gid'],s['tid'])for s in a if s['joint_guaranteed_gain']>1e-9}))
 return out
def run(c):
 rows,inputs,before,seal=prep(c);G=defaultdict(list);res=[];ex=B/'parity-shadow';eh=sha(ex.read_bytes());proto=sha((L/'tests/PARITY-SHADOW.md').read_bytes());rsha=sha(Path(__file__).read_bytes())
 for z in rows:G[z['graph']].append(z)
 for gid,gg in G.items():
  dst=X/f'{c}-{gid}.json.gz';gr=inputs[gid];g=gr.read_bytes();d=Instance(gr);h=sha(g)
  if not dst.exists():
   tmp=[]
   with LOCK.open('a+')as lk:
    fcntl.flock(lk,fcntl.LOCK_EX)
    for z in gg:
     if time.time()>STOP-60:raise RuntimeError('hard stop')
     t=z['t'];rw=before(gid,t);rh=sha(rw);assert rh==z['earlier_sha256']and h==z['input_sha256'];rr=X/f'{c}-{gid}.word';rr.write_bytes(rw);o=subprocess.run([ex,rr],input=g,capture_output=True,preexec_fn=limits,timeout=60);assert o.returncode==0,(gid,t,o.returncode,o.stderr[:400]);v=json.loads(o.stdout);W=list(map(int,rw.split()));root=d.judge(rw);assert root['valid']
     for s in v:
      s['gid']=gid;s['tid']=t;assert list(s['source'])==[root[k]for k in ('cost','quality_milli','risk_milli')];s['root_hash']=rh
      if not s['positive_source']:continue
      w=W[:]
      for k in s['selected_positions']:w[k],w[k+1]=w[k+1],w[k]
      wb=(' '.join(map(str,w))+'\n').encode();s['selected_sha256']=sha(wb);pp=d.judge(wb);assert pp['valid']==bool(s['selected_is_hard'])and abs(pp['score']-s['selected_points_or_zero'])<1e-9
      if pp['valid']:assert[s0 for s0 in s['selected_signature']]==[pp[k]for k in ('cost','quality_milli','risk_milli')]
      gain=max(0,pp['score']-root['score']);upper=s['root_point_gain_upper'];assert upper>=gain-1e-10
      if s['selected_residual_point_upper_if_hard']is not None:upper=min(upper,s['selected_residual_point_upper_if_hard']+pp['score']-root['score'])
      assert upper>=gain-2e-10
      if s['selected_certified']or s['root_certified']:assert abs(upper-gain)<2e-10
      s.update(joint_guaranteed_gain=gain,joint_possible_gain_upper=max(upper,gain))
     tmp.append(dict(cohort=c,graph=gid,t=t,source_hash=seal,input_sha256=h,root_sha256=rh,native_sha256=eh,protocol_sha256=proto,runner_sha256=rsha,charts=v))
   dst.write_bytes(gzip.compress(json.dumps(tmp,separators=(',',':')).encode(),compresslevel=6,mtime=0))
  zz=json.loads(gzip.decompress(dst.read_bytes()));assert all((z['native_sha256'],z['runner_sha256'],z['protocol_sha256'],z['source_hash'])==(eh,rsha,proto,seal)for z in zz);res.extend(zz);print(c,gid,len(zz),agg(zz)['all']['root_is_certified_optimal'],agg(zz)['all']['legal_lower_gain'],flush=True)
 f=R/f'parity-shadow-{c}-records.json.gz';f.write_bytes(gzip.compress(json.dumps(res,separators=(',',':')).encode(),compresslevel=7,mtime=0));u=dict(cohort=c,graphs=len(G),roots=len(res),records_sha256=sha(f.read_bytes()),protocol_sha256=proto,source_seal=seal,overall=agg(res),per_graph={str(i):agg([s for s in res if s['graph']==i])for i in G},quantiles='N,min,median,q95,max');(R/f'parity-shadow-{c}-summary.json').write_text(json.dumps(u,separators=(',',':'))+'\n');print(c,u['overall']['all'],flush=True)
if __name__=='__main__':
 p=argparse.ArgumentParser();p.add_argument('c',choices=['fresh','h10','stress-cold','stress-warm']);run(p.parse_args().c)
