#!/usr/bin/env python3
from itertools import permutations
from pathlib import Path
from collections import Counter
import gzip,json,hashlib,fcntl,time,subprocess,math
W=Path(__file__).resolve().parent;R=W.parents[3];P=W/'signed_census.tmp';sha=lambda x:hashlib.sha256(x).hexdigest()
def records(n):
 s=subprocess.check_output([str(P),str(n)],timeout=3500);rs={(int(a),int(b)):int(z)for a,b,z in (v.split(b',')for v in s.splitlines()[1:])};assert len(rs)==n*(n-1)//2;return rs,s
def tiny():
 checks={};nperms=0
 for n in range(2,10):
  v,s=records(n);ct=Counter()
  for w in permutations(range(n)):
   nperms+=1;S={j-i for i,j in enumerate(w)}-{0}
   if len(S)!=2:continue
   u=max(S);b=-min(S);assert u>0 and b>0;ct[u,b]+=1
  assert all(ct[u,b]+1==ct[b,u]+1==N for(u,b),N in v.items());F=sum(math.comb(n-k,k)for k in range(n//2+1));assert max(v.values())==F and [k for k,h in v.items()if h==F]==[(1,1)];checks[n]=1+sum(ct.values())
 return dict(physical_permutations=nperms,exact_whole_two_signed_family=checks)
if __name__=='__main__':
 t=tiny();gate=R/'build/whiteboard-lab/single-lab-contender.lock';lk=R/'build/structural-benchmark.lock'
 with gate.open('rb')as G,lk.open('rb')as L:
  fcntl.flock(G,fcntl.LOCK_EX);fcntl.flock(L,fcntl.LOCK_EX);assert time.time()<1797656400;st=time.monotonic();tab,s=records(500);elapsed=time.monotonic()-st
 f=W/'signed-census-n500.csv.gz';f.write_bytes(gzip.compress(s,compresslevel=8,mtime=0));rank=sorted(((v,(a,b))for (a,b),v in tab.items()),reverse=True);N=1+sum((v-1)*(1 if a==b else 2)for (a,b),v in tab.items());F=sum(math.comb(500-k,k)for k in range(251));assert rank[0]==(F,(1,1))and rank[1][0]<F
 dims=Counter();geom=Counter()
 for (u,v),q in tab.items():
  g=math.gcd(u,v);scope=(u+v)//g;m=1+(u!=v);dims[scope]+=m*(q-1);geom['nonidentity_charts']+=m*(q>1);geom['all_ordered_pairs']+=m
 out=dict(tiny=t,n=500,native_full_family=str(N),largest_one_chart=str(F),total_div_largest=N/F,ten_largest=[[k,str(v)]for v,k in rank[:10]],number_ordered=geom,top_length_contributions=[[l,str(x)]for l,x in dims.most_common(12)],source_sha=sha((W/'signed_census.cpp').read_bytes()),binary_sha=sha(P.read_bytes()),matrix_sha=sha((W/'signed_volume.hpp').read_bytes()),script_sha=sha(Path(__file__).read_bytes()),raw_sha=sha(f.read_bytes()),wall_sec=elapsed);(W/'signed-census-summary.json').write_text(json.dumps(out,indent=1)+'\n');print(out)
