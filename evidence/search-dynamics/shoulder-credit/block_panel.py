#!/usr/bin/env python3
"""Certified exhaustive native cut certificates on self-generated inputs; absolute root scoring uses an independent checker."""
from pathlib import Path
from fixed_panel import sha,words,repo,v,here,Instance
from block_check import seq,exact_sign,read_rows
import argparse,collections,itertools,tempfile,subprocess,json,gzip,random,math,statistics
def main():
 ap=argparse.ArgumentParser();ap.add_argument('bin',type=Path);ap.add_argument('out',type=Path);ap.add_argument('--cap',type=int,default=300000000);ap.add_argument('--stages',default='mid,seedA,seedB,native,repeat,warm1');ap.add_argument('--dev',type=Path,default=Path('/tmp/cf2291a-validation-1219/dev'));ap.add_argument('--fresh',type=Path,default=Path('/tmp/cf-shoulder-1219'));a=ap.parse_args();mid=words();cases=sorted(mid);random.Random(24733).shuffle(cases);binary=a.bin.resolve();h=sha(binary.read_bytes());summary={};logs=[];stages=a.stages.split(',')
 with gzip.open(a.out,'wt',compresslevel=8)as f,tempfile.TemporaryDirectory()as dd:
  td=Path(dd)
  for stage in stages:
   if stage=='warm1':jobs=[(p.stem,p,a.fresh/'roots'/(p.stem+'.nativewarm')) for p in sorted((a.fresh/'gen').glob('shoulder-*-01-0.in'))]
   else:jobs=[(c,a.dev/(c+'.in'),mid[c]if stage=='mid'else v/'runs/native-gale-dev'/c/('b0-'+stage+'.out'))for c in cases]
   for case,ip,rf in jobs:
    root=rf if isinstance(rf,bytes)else rf.read_bytes();src='early-captured'if isinstance(rf,bytes)else str(rf.relative_to(repo))if rf.is_relative_to(repo)else rf.name;ins=Instance.read(ip);r=ins.judge(root,True);assert r['legal'];word=tuple(map(int,root.split()));n=len(word);data=ip.read_bytes();(td/'root').write_bytes(root);q=subprocess.run([str(binary),str(td/'root'),str(a.cap)],input=data,capture_output=True,timeout=300);assert q.returncode==0,(case,q.stderr);_,ts,cs,r0,best=read_rows(q.stdout);C,G,R,B=r0[:4];assert (C,G,R,B)==(r['C'],r['G_milli']+r['Q_milli'],r['R_milli'],r['B']);counts={};positive=[[],[]];cert=[];score=float(r['score'])
    for z,(dc,dg,dr)in ts.items():
     sg=exact_sign(G,dg,dc,dr,B);tag=int(z[1]!=z[2]);positive[tag].append((sg,z,dc,dg,dr));cert.append([*z,dc,dg,dr,sg])
    wins=[(z,dc,dg,dr)for arm in positive for sg,z,dc,dg,dr in arm if sg>0];assert bool(wins)==(best!=(-1,)*4)
    if wins:
     winner=next(p for p in wins if p[0]==best);_,lc,lg,lr=winner;assert all(exact_sign(G+lg,dg-lg,dc-lc,dr-lr,B)<=0 for _,dc,dg,dr in wins if (dc-lc,dg-lg,dr-lr)!=(0,0,0));outword=seq(word,best);pick=ins.judge((' '.join(map(str,outword))+'\n').encode(),True);assert pick['legal']and(pick['C'],pick['G_milli']+pick['Q_milli'],pick['R_milli'])==(C+lc,G+lg,R+lr);gain=float(pick['score'])-score
    else:outword=None;pick=None;gain=0.
    for k,tag in enumerate(('rotation','nonadj')):
     geom,exam,aff,pot=cs[k];assert exam<=geom and pot==len(positive[k]);counts[tag]=dict(allcuts=math.comb(n+1,3+k),geometry=geom,examined=exam,affordable=aff,positive_tangent=pot,strict=sum(T[0]>0 for T in positive[k]))
    out=dict(case=case,stage=stage,input_sha256=sha(data),binary_sha256=h,root_source=src,root_word=' '.join(map(str,word)),root=r,counts=counts,best=best,original_gain=gain,best_output=' '.join(map(str,outword))if outword else None,best_check=pick,positive_tangent_certificates=cert);f.write(json.dumps(out,separators=(',',':'))+'\n');f.flush();logs.append(out);print(stage,case,counts['rotation']['geometry'],counts['nonadj']['geometry'],len(ts),len(wins),round(gain,7),flush=True)
   rs=[r for r in logs if r['stage']==stage];sm={tag:{k:sum(r['counts'][tag][k]for r in rs)for k in rs[0]['counts'][tag]}for tag in ('rotation','nonadj')};summary[stage]=dict(cases=len(rs),with_gain=sum(r['original_gain']>1e-12 for r in rs),mean_gain=statistics.mean(r['original_gain']for r in rs),max_gain=max(r['original_gain']for r in rs),families=sm);a.out.with_suffix('').with_suffix('.summary.json').write_text(json.dumps(summary,indent=2)+'\n')
if __name__=='__main__':main()
