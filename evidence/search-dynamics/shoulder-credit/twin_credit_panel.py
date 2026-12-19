#!/usr/bin/env python3
"""All n−2 backbone proposals searched before temporary budget rejection. Carry selected gross winners to exact native repayment."""
from pathlib import Path
from twin_test import material
from block_check import seq,exact_sign
from barrier_panel import tally
from fixed_panel import sha,words,repo,v,Instance,here
import sys,itertools,tempfile,json,subprocess,gzip,random,statistics,argparse
def main():
 ap=argparse.ArgumentParser();ap.add_argument('scanner',type=Path);ap.add_argument('repay',type=Path);ap.add_argument('out',type=Path);ap.add_argument('--stages',default='seedA,mid,seedB');ap.add_argument('--dev',type=Path,default=Path('/tmp/cf2291a-validation-1219/dev'));aa=ap.parse_args();scan=aa.scanner.resolve();repay=aa.repay.resolve();hashes=[sha(x.read_bytes())for x in(scan,repay)];mid=words();cases=list(sorted(mid));random.Random(684201).shuffle(cases);ds={};all0=[]
 with tempfile.TemporaryDirectory()as dd,gzip.open(aa.out,'wt',compresslevel=8)as f:
  td=Path(dd)
  for st in aa.stages.split(','):
   for case in cases:
    ip=aa.dev/(case+'.in');data=ip.read_bytes();ini=mid[case]if st=='mid'else(v/'runs/native-gale-dev'/case/('b0-'+st+'.out')).read_bytes();(td/'root').write_bytes(ini);word=tuple(map(int,ini.split()));ins=Instance.read(ip);rv=ins.judge(ini,True);assert rv['legal'];C,G,R=tally(ins,word);B=ins.B;origscore=float(rv['score']);su=subprocess.run([str(scan),str(td/'root')],input=data,capture_output=True,timeout=600);assert not su.returncode,(case,su.returncode,su.stderr);ncredit={};choices=[];shared=[];ids={};one=None;origs={}
    for l in su.stdout.splitlines():
     typ,*v0=l.split();r=tuple(map(int,v0))
     if typ==b'CREDIT':ncredit[r[0]]=r[1:]
     elif typ==b'E':
      layer,mask,*_=r;id=r[2:7];d1=r[7:10];w1=material(word,id);C1,G1,R1=tally(ins,w1);dc,dg,dr=d1;assert C1>B and (C1,G1,R1)==(C+dc,G+dg,R+dr) and exact_sign(G,dg,dc,dr,B)>0
      if w1 in ids: ix=ids[w1]
      else:ix=len(shared);ids[w1]=ix;shared.append(w1)
      choices.append(dict(index=ix,which=mask,collision=layer,m1=id,d1=d1))
     elif typ==b'BEST':one=r
     elif typ==b'COUNTS':origs[r[0]]=r[1:]
    assert one and ncredit and len(choices)>=len(shared);(td/'seeds').write_text(''.join(str(k)+' '+' '.join(map(str,z))+'\n'for k,z in enumerate(shared)));rp=subprocess.run([str(repay),str(td/'root'),str(td/'seeds')],input=data,capture_output=True,timeout=600);assert not rp.returncode,(case,rp.returncode,rp.stderr);tab={};stage_g=[0.,0.,0.];alt=[None]*3
    for l in rp.stdout.splitlines():
     typ,*vz=l.split();r=list(map(int,vz))
     if typ==b'P':assert r==[len(shared)];continue
     assert typ==b'R';ix,geom,aff,pos=r[:4];assert len(r)==25;best=[]
     for k in range(3):
      z=4+7*k;mv=r[z:z+4];delta=r[z+4:z+7];gain=0.;receipt=None
      if mv[0]>=0:
       dc,dg,dr=delta;out=seq(shared[ix],mv);receipt=ins.judge((' '.join(map(str,out))+'\n').encode(),True);assert receipt['legal']and(C+dc,G+dg,R+dr)==tally(ins,out)and exact_sign(G,dg,dc,dr,B)>0;gain=float(receipt['score'])-origscore
       if gain>stage_g[k]:stage_g[k]=gain;alt[k]=dict(index=ix,cuts=mv,delta=delta,word=' '.join(map(str,out)),check=receipt)
      best.append(dict(m2=mv,delta=delta,gain=gain))
     tab[ix]=dict(geometry=geom,affordable=aff,positive_tangent=pos,by_last=best)
    assert len(tab)==len(shared);first=0.
    if one[0]>=0:
     w=material(word,one[:5]);ck=ins.judge((' '.join(map(str,w))+'\n').encode(),True);assert ck['legal'];first=float(ck['score'])-origscore
    out=dict(stage=st,case=case,input_sha256=sha(data),binary_sha256=hashes,root=rv,root_word=ini.decode().strip(),gross_counters=ncredit,ordinary_counters=origs,first_feasible=first,extra_over_two=max(0.,stage_g[-1]-first),firsts=choices,admitted=len(shared),gains=stage_g,winners=alt,repays=tab);all0.append(out);f.write(json.dumps(out,separators=(',',':'))+'\n');f.flush();print(st,case,ncredit, len(shared),stage_g,flush=True)
   rs=[z for z in all0 if z['stage']==st];ds[st]=dict(cases=len(rs),gross_separate=[sum(z['gross_counters'][0][i] for z in rs)for i in range(3)],gross_merged=[sum(z['gross_counters'][1][i] for z in rs)for i in range(3)],distinct_firsts=sum(z['admitted']for z in rs),geometry=sum(e['geometry']for r in rs for e in r['repays'].values()),affordable=sum(e['affordable']for r in rs for e in r['repays'].values()),adopt_cases=[sum(z['gains'][k]>1e-12 for z in rs)for k in range(3)],means=[statistics.mean(z['gains'][k]for z in rs)for k in range(3)],over_two=sum(z['extra_over_two']>1e-12 for z in rs),mean_extra=statistics.mean(z['extra_over_two']for z in rs),max_extra=max(z['extra_over_two']for z in rs));aa.out.with_suffix('').with_suffix('.summary.json').write_text(json.dumps(ds,indent=2)+'\n')
if __name__=='__main__':main()
