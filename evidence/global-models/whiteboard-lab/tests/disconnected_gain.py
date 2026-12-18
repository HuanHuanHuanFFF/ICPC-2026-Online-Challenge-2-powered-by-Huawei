#!/usr/bin/env python3
"""A single native gate-free binary calendar; true unique improving coalition by direct signatures and Decimal."""
from paid import LAB,BUILD,LOCK,STOP,fcntl,sc,sha
from decimal import Decimal as T,getcontext
from pathlib import Path
import gzip,random,json,time,os
getcontext().prec=80
def f(z):
 assert z>=0
 return str(z//1000)if z%1000==0 else f'{z//1000}.{z%1000:03d}'
def run():
 os.sched_setaffinity(0,{2});rng=random.Random(16128642);ls=list(range(500));rng.shuffle(ls);n=len(ls);q=[0]*n;q[ls[0]]=100000;q[ls[1]]=400
 o=[0]*n;p=[1]*n;o[ls[-2]]=498;p[ls[-1]]=1000;w=[None]*n
 for j,u in enumerate(ls):w[u]=(1+2*(j//2),2+2*(j//2))
 g={};r={}
 for j in range(249):
  a,b=ls[2*j:2*j+2];g[b,a]=400;r[b,a]=1000
 a,b=ls[-2:];g[a,b]=99600;r[a,b]=1
 def mat(z):
  for i in range(n):yield ' '.join(f(z.get((i,j),0)) for j in range(n))
 raw=('\n'.join([f'{n} 1 1000000',*(f'{f(q[i])} {o[i]} {p[i]} 1' for i in range(n)),*mat(g),*mat(r),'0',*(f'{lo} {hi}'for lo,hi in w)])+'\n').encode();ff=BUILD/'disconnected-log-synergy.in';ff.write_bytes(raw)
 dst=LAB/'raw/disconnected-log-synergy-500.in.gz';dst.write_bytes(gzip.compress(raw,compresslevel=9,mtime=0));d=sc.Case(ff)
 # Native scoring is crossed against state counts with randomized representatives, not synthetic score-only rows.
 def test(ids,s):
  x=ls.copy()
  for j in list(ids)+([249]if s else []):i=2*j;x[i],x[i+1]=x[i+1],x[i]
  b=(' '.join(str(u+1)for u in x)+'\n').encode();h=d.score(b);k=len(ids);G=200000+400*(k-249*s);C=499997-498000*s;Rm=1000*k+1-s
  assert h['valid'] and (h['cost'],h['quality_milli'],h['risk_milli'])==(C,G,Rm), (h,G,C,Rm)
  rawpoint=100*T(G)/T(100400+499*100000)*(-T(C)/1000000-T(Rm)/500000).exp();assert abs(float(rawpoint)-h['score'])<2e-12
  return rawpoint,sha(b)
 old,_=test([],0);full,wh=test(list(range(249)),1);done=[];stats=[]
 for s in (0,1):
  for k in range(250):
   ids=rng.sample(range(249),k);rr,hh=test(ids,s);z=T(k-249*s)/500;logratio=(1+z).ln()-z+T(s)/500000
   assert abs((rr/old).ln()-logratio)<T('1e-74')
   char=('source' if k==s==0 else 'only improvement' if k==249 and s else 'strictly worse')
   assert (rr==old)if char=='source'else (rr>old)if char=='only improvement'else (rr<old)
   done.append((s,k,rr,logratio,hh));stats.append((s,k,str(rr),str(logratio),hh))
 bestproper=max((z for z in done if not (z[0]==z[1]==0) and not (z[0]==1 and z[1]==249)),key=lambda a:a[2])
 f0=LAB/'raw/disconnected-log-synergy-rows.json.gz';f0.write_bytes(gzip.compress(json.dumps(stats,separators=(',',':')).encode(),compresslevel=7,mtime=0));J=dict(n=500,physical_words_decimal=str(1<<250),strictly_worse_nonempty_proper_subsets=str((1<<250)-2),all_have_cost_at_most=499997,B=1000000,certified_orbits=500,all_date_and_DAG_feasible=True,independent_original_C_G_R_no_mixed_seam=True,raw_input_sha256=sha(raw),source_and_full_points=[str(old),str(full)],exact_full_over_root_log_ratio='0.000002',actual_full_gain_points=str(full-old),strongest_nonempty_proper_subset=dict(key=bestproper[0],ordinary=bestproper[1],root_minus_its_points=str(old-bestproper[2])),full_word_sha256=wh,compressed_rows_sha256=sha(f0.read_bytes()),runner_sha256=sha(Path(__file__).read_bytes()));(LAB/'raw/disconnected-log-synergy.json').write_text(json.dumps(J,separators=(',',':'))+'\n');print('orbits 500, full advantage',float(full-old),'best proper deficit',float(old-bestproper[2]),flush=True)
if __name__=='__main__':
 with LOCK.open('a+')as l:
  fcntl.flock(l,fcntl.LOCK_EX)
  if time.time()>STOP-60:raise SystemExit('hard stop')
  run()
