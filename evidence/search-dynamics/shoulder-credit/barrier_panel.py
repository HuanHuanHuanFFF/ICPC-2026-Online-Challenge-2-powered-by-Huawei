#!/usr/bin/env python3
"""Real original-output two-hop counterfactual. The first step may use explicit temporary fee credit; the second never may."""
from pathlib import Path
from block_check import seq,exact_sign
from fixed_panel import sha,words,repo,v,here,Instance
import argparse,collections,json,itertools,subprocess,statistics,gzip,tempfile,random,math
def parse(x):
 rows=[]
 for l in x.splitlines():
  c,*b=l.split();b=list(map(int,b))
  if c==b'ROOT':root=b
  elif c==b'P':rows.append(b)
  else:raise AssertionError((c,b))
 return root,rows
def tally(ins,word):
 arr=[x-1 for x in word];position={x:i+1 for i,x in enumerate(arr)};assert len(set(arr))==ins.n and all(ins.W[x][0]<=position[x]<=ins.W[x][1]for x in arr)and all(position[x]<position[y]for x,y in ins.D);C=0;O=ins.L;G=ins.Q;R=0
 for x in arr:
  _,o,p,q=ins.jobs[x];C+=p*O+o*q;O+=o
 for x,y in zip(arr,arr[1:]):G+=ins.S[x*ins.n+y];R+=ins.R[x*ins.n+y]
 return C,G,R
def main():
 ap=argparse.ArgumentParser();ap.add_argument('bin',type=Path);ap.add_argument('out',type=Path);ap.add_argument('--K',type=int,default=6);ap.add_argument('--modulus',type=int,default=333);ap.add_argument('--stages',default='seedA,mid');ap.add_argument('--dev',type=Path,default=Path('/tmp/cf2291a-validation-1219/dev'));ap.add_argument('--cases',type=int,default=12);a=ap.parse_args();mid=words();cases=list(sorted(mid));random.Random(992718).shuffle(cases);cases=cases[:a.cases];binary=a.bin.resolve();hh=sha(binary.read_bytes());allrows=[];outsummary={}
 with tempfile.TemporaryDirectory()as dd,gzip.open(a.out,'wt',compresslevel=8)as out:
  td=Path(dd)
  for stage in a.stages.split(','):
   for case in cases:
    ip=a.dev/(case+'.in');data=ip.read_bytes();ins=Instance.read(ip);raw=mid[case]if stage=='mid'else(v/'runs/native-gale-dev'/case/('b0-'+stage+'.out')).read_bytes();ini=ins.judge(raw,True);assert ini['legal'];word=tuple(map(int,raw.split()));(td/'root').write_bytes(raw);q=subprocess.run([str(binary),str(td/'root'),str(a.K),str(a.modulus)],input=data,capture_output=True,timeout=400);assert q.returncode==0,(case,q.returncode,q.stderr);root,rows=parse(q.stdout);C,G,R,B=root[:4];assert(C,G,R)==tally(ins,word)and B==ins.B;score=float(ini['score']);single=0.;first_result=None
    if root[8]>=0:
     z=root[8:12];w=seq(word,z);rr=tally(ins,w);assert rr==(C+root[12],G+root[13],R+root[14])and rr[0]<=B and exact_sign(G,root[13],root[12],root[14],B)>0;single=float(ins.judge((' '.join(map(str,w))+'\n').encode(),True)['score'])-score;first_result=dict(cuts=z,delta=root[12:15],gain=single)
    final=0.;cand=[];arms={};winning=None
    for p in rows:
     mask=p[0];m1=p[1:5];d1=p[5:8];geom,aff,pot,strict=p[8:12];m2=p[12:16];d2=p[16:19];w1=seq(word,m1);t1=tally(ins,w1);assert t1==tuple(x+y for x,y in zip((C,G,R),d1));assert t1[0]<=B+max(1,B//a.modulus);isdebt=t1[0]>B
     if m2[0]>=0:
      assert strict and pot>=strict;w2=seq(w1,m2);t2=tally(ins,w2);assert t2==tuple(x+y for x,y in zip((C,G,R),d2))and t2[0]<=B and exact_sign(G,d2[1],d2[0],d2[2],B)>0;res=ins.judge((' '.join(map(str,w2))+'\n').encode(),True);assert res['legal'];gain=float(res['score'])-score
     else:assert not strict;gain=0.
     for label,hit in [('all',True),('nearScore',mask&1),('repaySeam',mask&2),('random',mask&4),('feeCredit',isdebt),('feasibleFirst',not isdebt),('nonadjFirst',m1[1]!=m1[2]),('rotateFirst',m1[1]==m1[2])]:
      if not hit:continue
      v0=arms.setdefault(label,dict(seeds=0,any=0,overOne=0,geometry=0,affordable=0,gain=0.));v0['seeds']+=1;v0['any']+=gain>1e-12;v0['overOne']+=gain>single+1e-12;v0['geometry']+=geom;v0['affordable']+=aff;v0['gain']=max(v0['gain'],gain)
     item=dict(m1=m1,delta1=d1,first_fee_credit=isdebt,where=mask,geom=geom,affordable=aff,positive_tangent=pot,positive_longdouble=strict,m2=m2,delta_total=d2,certified_gain=gain);cand.append(item)
     if gain>final:final=gain;winning=dict(first=m1,second=m2,credit=isdebt,true_score=res['score'],word=' '.join(map(str,w2)),check=res,first_delta=d1,delta_total=d2)
    z=dict(case=case,stage=stage,K=a.K,modulus=a.modulus,input_sha256=sha(data),binary_sha256=hh,root=ini,root_word=raw.decode().strip(),one_raw=root,one=first_result,single_gain=single,two_gain=final,extra_gain=max(0.,final-single),groups=arms,actual_firsts=cand,winner=winning);out.write(json.dumps(z,separators=(',',':'))+'\n');out.flush();allrows.append(z);print(stage,case,len(rows),round(single,6),round(final,6),round(z['extra_gain'],6),flush=True)
   rs=[r for r in allrows if r['stage']==stage];agg={};labels=sorted(set(k for r in rs for k in r['groups']))
   for label in labels:
    fam=[r['groups'].get(label,{})for r in rs];gains=[x.get('gain',0.)for x in fam];agg[label]={k:sum(x.get(k,0)for x in fam)for k in ('seeds','any','overOne','geometry','affordable')};agg[label].update(positive_cases=sum(v>1e-12 for v in gains),mean_gain=statistics.mean(gains),over_best_one_cases=sum(v>r['single_gain']+1e-12 for v,r in zip(gains,rs)))
   outsummary[stage]=dict(cases=len(rs),gain_cases=sum(r['two_gain']>1e-12 for r in rs),beats_one=sum(r['extra_gain']>1e-12 for r in rs),mean_extra=statistics.mean(r['extra_gain']for r in rs),max_extra=max(r['extra_gain']for r in rs),by_policy=agg);a.out.with_suffix('').with_suffix('.summary.json').write_text(json.dumps(outsummary,indent=2)+'\n')
if __name__=='__main__':main()
