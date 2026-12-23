"""Byte-only verification with no shared arithmetic helpers or fixture generator imports."""
from pathlib import Path
import json,gzip
from hashlib import sha256
from math import exp
D=Path(__file__).resolve().parent
def verify():
 j=json.loads((D/'native-transient-500.json').read_text());compressed=(D/'transient-500.in.gz').read_bytes();raw=gzip.decompress(compressed);sha=sha256(raw).hexdigest();assert sha==j['raw_input_sha256'];it=iter(raw.splitlines());n,L,B=map(int,next(it).split());Q=[];O=[];p=[];q=[]
 for _ in range(n):
  a,b,c,d=map(int,next(it).split());Q.append(a);O.append(b);p.append(c);q.append(d)
 S=[tuple(map(int,next(it).split())) for _ in range(n)]
 def mil(s):
  a,b=s.split(b'.');return int(a)*1000+int(b.ljust(3,b'0'))
 R=[tuple(mil(z) for z in next(it).split())for _ in range(n)];E=[tuple(int(i)-1 for i in next(it).split())for _ in range(int(next(it)))];w=[tuple(int(i)-1 for i in next(it).split())for _ in range(n)];assert next(it,None) is None
 a=j['actual_native_start'];t=j['actual_native_target'];edges=set(zip(t,t[1:]));assert n==500 and all(0<=x<=100 for r in S for x in r) and all(R[u][v]==(0 if u==v else 200) and S[u][v]==(0 if u==v else 100 if (u,v)in edges else 1)for u in range(n)for v in range(n))
 def direct(pi):
  assert sorted(pi)==list(range(n));at={u:k for k,u in enumerate(pi)};assert all(l<=at[u]<=r for u,(l,r)in enumerate(w)) and all(at[u]<at[v] for u,v in E)
  z=L;c=0
  for u in pi:c+=z*p[u]+O[u]*q[u];z+=O[u]
  g=sum(S[u][v] for u,v in zip(pi,pi[1:]));r=sum(R[u][v] for u,v in zip(pi,pi[1:]));ss=100*(sum(Q)+g)/(sum(Q)+100*(n-1))*exp(-c/B-r/500000);return c,g,r,ss
 assert direct(a)[0]==B==direct(t)[0] and abs(direct(a)[3]-j['score_initial'])<1e-12 and abs(direct(t)[3]-j['score_unique_global_target'])<1e-12
 prev=a[:];live=prev[:];count=0;peak=0;savings=0;gate=False
 for i,v in j['compact_shortest_witness_steps']:
  off=3*i;z=((0,1,2),(0,2,1),(2,0,1))[v];live[off:off+3]=[off+u for u in z];assert sum(u!=v for u,v in zip(prev,live))==2
  C,g,r,score=direct(live);assert C<=B;count+=1;peak=max(peak,C);savings=max(savings,B-C)
  if i==165 and v==1:
   gate=True;assert all(live[3*h:3*h+3]==[3*h+2,3*h,3*h+1] for h in range(165));assert C==B
  prev=live[:]
 assert live==t and gate and count==662
 return dict(raw_sha256=sha,gzip_sha256=sha256(compressed).hexdigest(),raw_bytes=len(raw),gzip_bytes=len(compressed),B=B,all_662_full_native_words_and_arrows_windows_C_checked=True,DAG_arrows=len(E),both_endpoints_and_all_250000_raw_reward_risk_entries_checked=True,minimum_on_path=B-savings,peak_B=peak,gate_required_all_165_rooms_cheaper=True)
if __name__=='__main__':print(json.dumps(verify(),indent=2))
