#!/usr/bin/env python3
"""Whole original permutation enumeration independently checks all geometric cuts, fee, G, R and signs."""
from pathlib import Path
from fractions import Fraction as F
import io,argparse,random,collections,itertools,tempfile,gzip,subprocess,json
from small_check import make,judge,Instance,original_word,sha,H
def seq(root,q):
 a,b,c,d=q;return root[:a]+root[c:d]+root[b:c]+root[a:b]+root[d:]
def exact_sign(G,dg,dc,dr,B):
 # Integer tangent upper bound; for the remaining cases, certified rational enclosure of the log ratio.
 if not G:return int(dg>0)
 if G+dg<=0:return -1
 h=F(dc,B)+F(dr,500000)
 if not dg:return (h<0)-(h>0)
 u=F(dg,2*G+dg);y=u;L=F();k=1
 while True:
  L+=2*y/k;y*=u*u;k+=2;E=2*abs(y)/(k*(1-u*u))
  if L-E>h:return 1
  if L+E<h:return -1
  if k>500:raise ArithmeticError('rational enclosure not resolved')
def read_rows(x):
 rr={};ts={};cs={};root=best=None
 for row in x.splitlines():
  code,*w=row.split();r=tuple(map(int,w))
  if code==b'A': assert r[:4]not in rr;rr[r[:4]]=r[4:]
  elif code==b'T':assert r[:4]not in ts;ts[r[:4]]=r[4:]
  elif code==b'COUNTS':cs[r[0]]=r[1:]
  elif code==b'ROOT':root=r
  elif code==b'BEST':best=r
  else:raise AssertionError((code,r))
 return rr,ts,cs,root,best
def main():
 ap=argparse.ArgumentParser();ap.add_argument('bin',type=Path);ap.add_argument('--cases',type=int,default=192);a=ap.parse_args();cnt=collections.Counter();out=[]
 with tempfile.TemporaryDirectory()as dd:
  td=Path(dd)
  for g in range(a.cases):
   n=5+g%17;sd=8823901+g*1913;raw,base,model=make(n,sd);B=model[2];rootv=judge(base,model);(td/'root').write_bytes(original_word(base));x=subprocess.run([str(a.bin.resolve()),str(td/'root'),'10000000','all'],input=raw,capture_output=True);assert x.returncode==0,(g,x.stderr);got,tans,cs,root,best=read_rows(x.stdout);assert root[:4]==(*rootv[:3],B);want={};pt={};gain={};ordinary=Instance.read(io.BytesIO(raw));rr=ordinary.judge(original_word(base),True);assert rr['legal'];geom=[0,0];legal=[0,0];positive=[0,0];strict=[0,0];mx=[0,0];arg=[None,None]
   for aa in range(n-1):
    for b in range(aa+1,n):
     for c in range(b,n):
      for d in range(c+1,n+1):
       word=seq(base,(aa,b,c,d));v=judge(word,model)
       if not v:continue
       z=(aa,b,c,d);h=int(b!=c);geom[h]+=1;dc,dg,dr=[v[i]-rootv[i]for i in range(3)];ok=v[0]<=B;want[z]=(dc,dg,dr,int(ok));t=dg*B*500000-rootv[1]*(dc*500000+dr*B)
       if not ok:continue
       legal[h]+=1
       if t<=0:continue
       pt[z]=(dc,dg,dr);positive[h]+=1;sg=exact_sign(rootv[1],dg,dc,dr,B);strict[h]+=sg>0
       if sg>0:gain[z]=v[3]-rootv[3]
       if sg>0 and v[3]-rootv[3]>mx[h]:mx[h]=v[3]-rootv[3];arg[h]=z
   assert got==want and tans==pt,(sd,len(got),len(want),list(got.keys()-want.keys())[:20],list(want.keys()-got.keys())[:20],[(k,got[k],want[k])for k in got.keys()&want.keys()if got[k]!=want[k]][:10]);assert all(cs[h]==(geom[h],geom[h],legal[h],positive[h])for h in range(2));assert (best in gain and max(gain.values())-gain[best]<1e-12)if gain else best==(-1,)*4
   if best in gain:assert ordinary.judge(original_word(seq(base,best)),True)['legal']
   out.append(dict(seed=sd,n=n,input_sha256=sha(raw),root=list(t+1 for t in base),root_tuple=root,geometry=geom,legal=legal,tangent_positive=positive,strict=strict,best=best));cnt['cases']+=1;cnt['zero_slack']+=not rr['budget_slack']
   for h,tag in enumerate(('rotation','interchange')):
    for key,z in (('geom',geom),('legal',legal),('tangent',positive),('strict',strict)):cnt[tag+'_'+key]+=z[h]
 with gzip.open(H/'whole-block-oracle.jsonl.gz','wt',compresslevel=8)as f:
  for r in out:f.write(json.dumps(r,separators=(',',':'))+'\n')
 (H/'whole-block-oracle.summary.json').write_text(json.dumps(dict(cnt),indent=2)+'\n');print(dict(cnt))
if __name__=='__main__':main()
