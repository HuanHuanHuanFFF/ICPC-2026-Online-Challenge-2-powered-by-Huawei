from pathlib import Path
import argparse,tempfile,io,itertools,gzip,json,subprocess,collections,random,statistics,bisect,hashlib
from block_check import exact_sign
from small_check import make,judge,original_word,sha,H
from fixed_panel import words,repo,Instance,v
def material(w,id):
 i,j,x,g,h=id;i-=1;j-=1;assert x==w[i]or x==w[j];y=w[j]if x==w[i]else w[i];q=w[:i]+w[i+1:j]+w[j+1:];return q[:g]+(x,)+q[g:h]+(y,)+q[h:]
def parse(x):
 a={};t={};c={};r=best=None
 for l in x.splitlines():
  code,*q=l.split();b=tuple(map(int,q))
  if code==b'A':assert b[:5]not in a;a[b[:5]]=b[5:]
  elif code==b'T':assert b[:5]not in t;t[b[:5]]=b[5:]
  elif code==b'COUNTS':c[b[0]]=b[1:]
  elif code==b'ROOT':r=b
  elif code==b'BEST':best=b
  else:raise AssertionError(code)
 return a,t,c,r,best
def small(binary,td,count):
 counts=collections.Counter();logs=[]
 for k in range(count):
  sd=3717381+661*k;n=5+k%10;raw,base,d=make(n,sd);w=tuple(x+1 for x in base);(td/'root').write_bytes(original_word(base));answers=[]
  for z in ([],['all']):
   q=subprocess.run([str(binary),str(td/'root'),*z],input=raw,capture_output=True);assert q.returncode==0,(q.returncode,k);answers.append(parse(q.stdout))
  _,t0,c0,r0,b0=answers[0];got,t,c,r,b=answers[1];assert t0==t and r0==r and b0==b and all(c0[j][:4]==c[j][:4]for j in(0,1));orig=judge(base,d);assert r[:3]==orig[:3];B=d[2];want={};fee={};winners={};dom=[set(),set()]
  for i,j in itertools.combinations(range(1,n+1),2):
   for x in(w[i-1],w[j-1]):
    for g in range(n-1):
     for h in range(g,n-1):
      id=(i,j,x,g,h);y=material(w,id);v=judge(tuple(q-1 for q in y),d)
      if v is None:continue
      dc,dg,dr=[v[u]-r[u]for u in range(3)];ok=v[0]<=B;want[id]=(dc,dg,dr,int(ok));dom[g==h].add((i,j,x));tan=dg*B*500000-orig[1]*(dc*500000+dr*B)
      if ok and tan>0:fee[id]=(dc,dg,dr);sg=exact_sign(r[1],dg,dc,dr,B)
      else:sg=-1
      if sg>0:winners[id]=v[3]
  assert got==want and t==fee,(k,len(want),len(got),list(want.keys()-got.keys())[:4],list(got.keys()-want.keys())[:4],[(x,want[x],got[x])for x in want.keys()&got.keys() if want[x]!=got[x]][:5]);assert((b[:5]in winners and max(winners.values())-winners[b[:5]]<1e-12)if winners else b[0]==-1)
  for v0 in(0,1):
   assert c[v0][0]==len(dom[v0]);counts[('distinctGap','sameGap')[v0]+'_geometry']+=c[v0][1];counts[('distinctGap','sameGap')[v0]+'_affordable']+=c[v0][2]
  counts['graphs']+=1;counts['exact_B']+=orig[0]==B;logs.append(dict(n=n,seed=sd,input_sha256=sha(raw),root=list(w),c=c,best=b,exact_strict=len(winners)))
 with gzip.open(H/'two-delete-oracle.jsonl.gz','wt',compresslevel=8)as out:
  for z in logs:out.write(json.dumps(z,separators=(',',':'))+'\n')
 (H/'two-delete-oracle.summary.json').write_text(json.dumps(dict(counts),indent=2)+'\n');print(dict(counts),flush=True)
def panel(binary,td,d,stages,out):
 mid=words();cases=list(sorted(mid));random.Random(61297).shuffle(cases);dt=sha(binary.read_bytes());sums={}
 with gzip.open(out,'wt',compresslevel=8)as f:
  for st in stages:
   logs=[]
   for case in cases:
    inp=d/(case+'.in');data=inp.read_bytes();raw=mid[case]if st=='mid'else(v/'runs/native-gale-dev'/case/('b0-'+st+'.out')).read_bytes();(td/'root').write_bytes(raw);iw=tuple(map(int,raw.split()));ix={x:k for k,x in enumerate(iw)};q=subprocess.run([str(binary),str(td/'root')],input=data,capture_output=True,timeout=400);assert not q.returncode,(case,q.returncode,q.stderr[-700:]);_,t,c,root,best=parse(q.stdout);ins=Instance.read(inp);rv=ins.judge(raw,True);G=root[1];assert rv['legal']and root==(rv['C'],rv['Q_milli']+rv['G_milli'],rv['R_milli'],rv['B']);unique={};strict=[0,0];trace=[]
    for id,(dc,dg,dr)in t.items():
     sg=exact_sign(G,dg,dc,dr,ins.B);trace.append([*id,dc,dg,dr,sg]);strict[id[3]==id[4]]+=sg>0
     if sg<=0:continue
     w=material(iw,id)
     if w in unique:continue
     rec=ins.judge((' '.join(map(str,w))+'\n').encode(),True);assert rec['legal'] and (rec['C'],rec['G_milli']+rec['Q_milli'],rec['R_milli'])==(root[0]+dc,root[1]+dg,root[2]+dr);tails=[]
     for a in map(ix.get,w):
      yy=bisect.bisect_left(tails,a)
      if yy==len(tails):tails.append(a)
      else:tails[yy]=a
     dist=len(w)-len(tails);assert dist in(1,2);unique[w]=dict(check=rec,dist=dist,delta=[dc,dg,dr],one_id=id)
    if unique:
     w=material(iw,best[:5]);win=unique[w];assert all(exact_sign(G+best[6],r['delta'][1]-best[6],r['delta'][0]-best[5],r['delta'][2]-best[7],ins.B)<=0 for r in unique.values());gain=float(win['check']['score'])-float(rv['score']);bestword=' '.join(map(str,w))
    else:assert best[0]==-1;gain=0.;bestword=None
    z=dict(stage=st,case=case,input_sha256=sha(data),binary_sha256=dt,root=rv,root_word=raw.decode().strip(),separate_gaps=c[0],same_gap=c[1],positive_tangent_certificates=trace,strict_by_gap=strict,unique1=sum(r['dist']==1 for r in unique.values()),unique2=sum(r['dist']==2 for r in unique.values()),best=best,best_word=bestword,best_gain=gain);f.write(json.dumps(z,separators=(',',':'))+'\n');f.flush();logs.append(z);print(st,case,c[0][1],c[1][1],len(t),z['unique1'],z['unique2'],round(gain,8),flush=True)
   sums[st]=dict(cases=len(logs),separate_totals=[sum(z['separate_gaps'][k]for z in logs)for k in range(5)],same_totals=[sum(z['same_gap'][k]for z in logs)for k in range(5)],strict_by_gap=[sum(z['strict_by_gap'][k]for z in logs)for k in range(2)],distinct_d1=sum(z['unique1']for z in logs),distinct_d2=sum(z['unique2']for z in logs),gain_cases=sum(z['best_gain']>1e-12 for z in logs),mean_gain=statistics.mean(z['best_gain']for z in logs),max_gain=max(z['best_gain']for z in logs));out.with_suffix('').with_suffix('.summary.json').write_text(json.dumps(sums,indent=2)+'\n')
def main():
 a=argparse.ArgumentParser();a.add_argument('mode',choices=['small','panel']);a.add_argument('bin',type=Path);a.add_argument('--dev',type=Path,default=Path('/tmp/cf2291a-validation-1219/dev'));a.add_argument('--cases',type=int,default=120);a.add_argument('--stages',default='seedA,mid,seedB,native,repeat');a.add_argument('--out',type=Path,default=H/'two-delete-panel.jsonl.gz');b=a.parse_args()
 with tempfile.TemporaryDirectory()as dd:
  if b.mode=='small':small(b.bin.resolve(),Path(dd),b.cases)
  else:panel(b.bin.resolve(),Path(dd),b.dev,b.stages.split(','),b.out)
if __name__=='__main__':main()
