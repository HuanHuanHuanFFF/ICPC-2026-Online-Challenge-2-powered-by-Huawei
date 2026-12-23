#!/usr/bin/env python3
from pathlib import Path
import math,itertools,random,statistics,tempfile,json,gzip,subprocess,argparse,collections,io
from small_check import make,judge,original_word,sha,H
from block_check import exact_sign
from fixed_panel import words,v,Instance
def resolve(w,m):
 w0=list(w);s=tuple(t-1 for t in m)
 for i,j in zip(s,s[1:]+s[:1]):w0[j]=w[i]
 return tuple(w0)
def parse(x):
 A={};T={};R=B=C=None
 for l in x.splitlines():
  typ,*ws=l.split();z=tuple(map(int,ws))
  if typ==b'A':assert z[:4]not in A;A[z[:4]]=z[4:]
  elif typ==b'T':assert z[:4]not in T;T[z[:4]]=z[4:]
  elif typ==b'COUNTS':C=z
  elif typ==b'BEST':B=z
  elif typ==b'ROOT':R=z
  else:raise AssertionError(typ)
 return A,T,C,R,B
def main():
 a=argparse.ArgumentParser();a.add_argument('mode',choices=['small','panel','witness']);a.add_argument('bin',type=Path);a.add_argument('--dev',type=Path,default=Path('/tmp/cf2291a-validation-1219/dev'));a.add_argument('--stages',default='seedA,native,mid,seedB,repeat');a.add_argument('--cases',type=int,default=180);args=a.parse_args();binary=args.bin.resolve();bh=sha(binary.read_bytes());logs=[];count=collections.Counter()
 with tempfile.TemporaryDirectory()as dd:
  td=Path(dd)
  def run(raw,word,all=False):
   (td/'root').write_bytes(word);r=subprocess.run([str(binary),str(td/'root'),*(['all']if all else[])],input=raw,capture_output=True,timeout=600);assert r.returncode==0,(r.returncode,r.stderr[:500]);return parse(r.stdout)
  if args.mode=='small':
   for g in range(args.cases):
    n=5+g%12;sd=394711+g*997;raw,base,model=make(n,sd);ww=original_word(base);A,T,stats,R,win=run(raw,ww,True);_,Tp,sp,_,bp=run(raw,ww);assert T==Tp and win==bp and sp[2]+sp[9]==sp[1]and sp[6]==stats[6];v0=judge(base,model);W={};tt={};forbest={}
    for comb in itertools.combinations(range(1,n+1),4):
     for tail in itertools.permutations(comb[1:]):
      m=(comb[0],)+tail;w=resolve(base,m);v1=judge(w,model)
      if not v1:continue
      dc,dg,dr=[v1[j]-v0[j]for j in range(3)];ok=v1[0]<=model[2];W[m]=(dc,dg,dr,int(ok));T0=dg*model[2]*500000-v0[1]*(dc*500000+dr*model[2]);sg=exact_sign(v0[1],dg,dc,dr,model[2])if T0>0 else -1
      if T0>0:tt[m]=(dc,dg,dr,int(ok))
      if ok and sg>0:forbest[m]=v1[3]
    assert A==W and T==tt,(sd,len(A),len(W),list(A.keys()-W.keys())[:3],list(W.keys()-A.keys())[:3],[(k,A[k],W[k])for k in A.keys()&W.keys()if A[k]!=W[k]][:3]);assert ((win[:4]in forbest and max(forbest.values())-forbest[win[:4]]<1e-12)if forbest else win[0]==-1)
    logs.append(dict(n=n,seed=sd,input_sha256=sha(raw),root=list(x+1 for x in base),all=stats,pruned=sp,best=win));count['cases']+=1;count['true_geom']+=len(W);count['true_affordable']+=sum(z[-1]for z in W.values());count['certified_strict_feasible']+=len(forbest);count['safe_skips']+=sp[9]
   with gzip.open(H/'four-seat-oracle.jsonl.gz','wt',compresslevel=8)as f:
    for z in logs:f.write(json.dumps(z,separators=(',',':'))+'\n')
   (H/'four-seat-oracle.summary.json').write_text(json.dumps(dict(count),indent=2)+'\n');print(dict(count));return
  if args.mode=='witness':
   n=500;sz=4;gds=41;w=tuple(range(1,n+1));S=[[0]*n for _ in range(n)];D=[];wins=[(j,j)for j in w];R=[[0]*n for _ in range(n)];swapped=list(w)
   for i in range(n-1):S[i][i+1]=70
   for block in range(gds):
    start=block*12;ids=[start+1+3*j for j in range(4)]
    for j,seat0 in enumerate(ids):
     ft=ids[(j-1)%4];S[seat0-1][ft]=100;S[ft][seat0+1]=100;wins[seat0]=(ids[0]+1,ids[-1]+1);swapped[seat0]=ft+1
   B=n*(n-1)//2+2*n;rows=[(n,1,B),*[(0,1,1,1)]*n,*S,*R,(0,),*wins];raw=('\n'.join(' '.join(map(str,row))for row in rows)+'\n').encode();bb=(' '.join(map(str,w))+'\n').encode();_,tt,cs,rt,win=run(raw,bb);ins=Instance.read(io.BytesIO(raw));init=ins.judge(bb,True);multi=ins.judge((' '.join(map(str,swapped))+'\n').encode(),True);one=ins.judge((' '.join(map(str,resolve(w,win[:4])))+'\n').encode(),True);assert init['legal']and one['legal']and multi['legal'] and init['C']==one['C']==multi['C']==B and cs[-1]==41 and Gcd((float(multi['score'])-float(init['score']))/(float(one['score'])-float(init['score'])),41)<1e-8
   with gzip.open(H/'four-seat-synthetic500.in.gz','wb',compresslevel=8)as f:f.write(raw)
   (H/'four-seat-synthetic500.json').write_text(json.dumps(dict(n=n,groups=gds,description='Each of 41 disjoint rooms has four free singleton seats separated by two pinned guards, native=70 and desired cyclic affinities=100, all other mobile seats=0. Remaining tasks pinned; fees identical.',input_sha256=sha(raw),root=init,one_cycle=one,all_cycles=multi,all_cycles_word=' '.join(map(str,swapped)),certificate=cs),indent=2)+'\n');print(init['score'],one['score'],multi['score'],cs,flush=True);return
  mid=words();cases=sorted(mid);random.Random(91873).shuffle(cases);summaries={}
  with gzip.open(H/'four-seat-panel.jsonl.gz','wt',compresslevel=8)as f:
   for st in args.stages.split(','):
    block=[]
    for c in cases:
     ip=args.dev/(c+'.in');raw=ip.read_bytes();w=mid[c]if st=='mid'else(v/'runs/native-gale-dev'/c/('b0-'+st+'.out')).read_bytes();wv=tuple(map(int,w.split()));_,T,cs,root,b=run(raw,w);inst=Instance.read(ip);init=inst.judge(w,True);assert init['legal']and (init['C'],init['G_milli']+init['Q_milli'],init['R_milli'],init['B'])==root and cs[2]+cs[9]==cs[1];positives={};cert=[]
     for m,(dc,dg,dr,ok)in T.items():
      sign=exact_sign(root[1],dg,dc,dr,root[3]);cert.append([*m,dc,dg,dr,ok,sign]);new=resolve(wv,m)
      if sign>0 and ok:
       val=inst.judge((' '.join(map(str,new))+'\n').encode(),True);assert val['legal']and (val['C'],val['G_milli']+val['Q_milli'],val['R_milli'])==(root[0]+dc,root[1]+dg,root[2]+dr);positives[m]=(val,dc,dg,dr)
     assert bool(positives)==(b[0]>=0)and len(positives)==cs[-1];mx=0.;bw=None
     if positives:
      rec=positives[b[:4]];assert all(exact_sign(root[1]+rec[2],rr[2]-rec[2],rr[1]-rec[1],rr[3]-rec[3],root[3])<=0 for rr in positives.values());mx=float(rec[0]['score'])-float(init['score']);bw=' '.join(map(str,resolve(wv,b[:4])))
     z=dict(stage=st,case=c,input_sha256=sha(raw),binary_sha256=bh,root=init,root_word=w.decode().strip(),structural_counters=cs,all_nominal=6*math.comb(len(wv),4),positive_tangents=cert,best=b,gain=mx,best_word=bw);f.write(json.dumps(z,separators=(',',':'))+'\n');f.flush();block.append(z);print(st,c,cs[1],cs[2],cs[9],cs[5:7],mx,flush=True)
    summaries[st]=dict(cases=len(block),nominal=sum(z['all_nominal']for z in block),counters=[sum(z['structural_counters'][j]for z in block)for j in range(12)],gain_cases=sum(z['gain']>1e-12 for z in block),mean_gain=statistics.mean(z['gain']for z in block),max_gain=max(z['gain']for z in block));(H/'four-seat-panel.summary.json').write_text(json.dumps(summaries,indent=2)+'\n')
def Gcd(x,y):return abs(x-y)
if __name__=='__main__':main()
