"""Emit native contest-format inputs once; default replay uses ONLY the self-contained
compressed bytes, certified physical words from JSON, and standard Python library.
"""
from pathlib import Path
from hashlib import sha256
from math import exp
import json,gzip,sys
here=Path(__file__).resolve().parent
def emit():
 from native_phase_chain import data
 d=data();D=d['D'];n=d['n'];records=json.loads((here/'native-phase-500.json').read_text())['cases'];S={};R={}
 for i,(a,x,b) in enumerate(d['trip']):
  for e,gm in [((a,x),d['se'][i]),((x,b),d['sl'][i])]:
   assert gm%1000==0;S[e]=gm//1000;R[e]=gm//250
 for j,t in enumerate(records):
  B=t['B'];w=[(0,n-1)]*n
  if j:
   for u,r in zip(d['z'],t['original_separator_windows']):w[u]=r
  lines=[f'{n} {D.L0} {B}']+[f'1 {D.O[u]} {D.p[u]} {D.q[u]}' for u in range(n)]
  lines+=[' '.join(str(S.get((u,v),0)) for v in range(n)) for u in range(n)]
  lines+=[' '.join(f"{R.get((u,v),0)//1000}.{R.get((u,v),0)%1000:03d}" for v in range(n)) for u in range(n)]
  lines+=[str(len(d['ed']))]+[f'{u+1} {v+1}' for u,v in d['ed']]+[f'{l+1} {r+1}' for l,r in w]
  raw=('\n'.join(lines)+'\n').encode();(here/('phase-free.in.gz' if j==0 else 'phase-quota.in.gz')).write_bytes(gzip.compress(raw,mtime=0))
def verify():
 records=json.loads((here/'native-phase-500.json').read_text())['cases'];out=[]
 for f,j in [('phase-free.in.gz',0),('phase-quota.in.gz',1)]:
  b=(here/f).read_bytes();raw=gzip.decompress(b);it=iter(raw.splitlines());n,L0,B=map(int,next(it).split());rows=[tuple(map(int,next(it).split())) for u in range(n)];S=[tuple(map(int,next(it).split())) for u in range(n)]
  def milli(v):
   a,z=v.split(b'.');return int(a)*1000+int(z.ljust(3,b'0'))
  R=[tuple(map(milli,next(it).split())) for u in range(n)];E=[tuple(int(v)-1 for v in next(it).split()) for _ in range(int(next(it)))];w=[tuple(int(v)-1 for v in next(it).split()) for u in range(n)];assert next(it,None) is None
  assert len(E)<=5000 and n==500 and 1<=L0<=200000 and 0<B<=10**15
  assert all(0<=q0<=100 and 0<=o<=50000 and 1<=p<=10000 and 1<=q<=10000 for q0,o,p,q in rows)
  assert all(len(r)==n and all(0<=x<=100 for x in r) for r in S) and all(len(r)==n and all(0<=x<=1000 for x in r) for r in R)
  pi=records[j]['native_word'];po={u:k for k,u in enumerate(pi)};assert set(pi)==set(range(n)) and len(pi)==n and all(l<=po[u]<=r for u,(l,r) in enumerate(w)) and all(po[u]<po[v] for u,v in E)
  Braw=B;C=0;L=L0
  for u in pi:
   Q,o,p,q=rows[u];C+=L*p+o*q;L+=o
  G=1000*sum(S[u][v] for u,v in zip(pi,pi[1:]));Rm=sum(R[u][v] for u,v in zip(pi,pi[1:]));Qm=1000*sum(z[0] for z in rows);score=100*(Qm+G)/(Qm+100000*(n-1))*exp(-C/B-Rm/500000)
  assert (C,G,Rm)==tuple(records[j]['actual_C_Gm_Rm']) and C==B and abs(score-records[j]['true_global_score'])<1e-12
  out.append(dict(name=f,raw_bytes=len(raw),raw_sha256=sha256(raw).hexdigest(),gzip_bytes=len(b),gzip_sha256=sha256(b).hexdigest(),native_edges_checked=len(E),native_windows_checked=n,nondefault_native_dates=sum(x!=(0,n-1) for x in w),all_500_per_500_integer_rewards_and_millirisk_bounds_verified=True,witness_C_Gm_Rm=[C,G,Rm],B=Braw,score=score))
 return out
if __name__=='__main__':
 if '--emit' in sys.argv:emit()
 print(json.dumps(verify(),indent=2))
