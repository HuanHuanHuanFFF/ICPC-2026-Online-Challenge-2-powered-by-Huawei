"""Stand-alone original-byte replay + independent two-chain/room dynamic check.
The integer native gains and all off-diagonal raw risks are read from the archived contest text.
Uses a second state construction and FORWARD, not reverse, minimum-fee potential.
"""
from pathlib import Path
from collections import defaultdict
from hashlib import sha256
from fractions import Fraction
import json,gzip,sys
from math import exp
D=Path(__file__).resolve().parent
def emit():
 from designed_500 import make
 w,E,O,p,q,L0,S,R=make()[0];n=len(w);B=json.loads((D/'native-hybrid-500.json').read_text())['capacities'][-1]['B']
 lines=[f'{n} {L0} {B}']+[f'8 {o} {a} {b}' for o,a,b in zip(O,p,q)]
 lines+=[' '.join(str(x//1000) for x in row) for row in S]+[' '.join(f'{x//1000}.{x%1000:03}' for x in row) for row in R]
 lines+=[str(len(E))]+[f'{u+1} {v+1}' for u,v in E]+[f'{a+1} {b+1}' for a,b in w]
 raw=('\n'.join(lines)+'\n').encode();(D/'hybrid-500.in.gz').write_bytes(gzip.compress(raw,mtime=0))
def read():
 z=(D/'hybrid-500.in.gz').read_bytes();raw=gzip.decompress(z);it=iter(raw.splitlines());n,L,B=map(int,next(it).split())
 T=[tuple(map(int,next(it).split())) for _ in range(n)];O=[o for _,o,_,_ in T];p=[p for _,_,p,_ in T];q=[q for _,_,_,q in T];Q=sum(1000*x[0] for x in T)
 G=[tuple(1000*int(x) for x in next(it).split()) for _ in range(n)]
 def mil(x):
  a,b=x.split(b'.');return 1000*int(a)+int(b.ljust(3,b'0'))
 R=[tuple(mil(x) for x in next(it).split()) for _ in range(n)]
 E=[tuple(int(t)-1 for t in next(it).split()) for _ in range(int(next(it)))];w=[tuple(int(t)-1 for t in next(it).split()) for _ in range(n)];assert next(it,None) is None
 assert all(0<=x<=100 and 0<=o<=50000 and 1<=a<=10000 and 1<=b<=10000 for x,o,a,b in T)
 assert all(len(row)==n and all(0<=x<=100000 for x in row) for row in G) and all(len(row)==n and all(0<=x<=1000 for x in row) for row in R)
 return (w,E,O,p,q,L,G,R),Q,B,dict(raw_sha=sha256(raw).hexdigest(),gzip_sha=sha256(z).hexdigest(),raw_bytes=len(raw),gzip_bytes=len(z))
def tr(pi,args):
 w,E,O,p,q,L,G,R=args;n=len(w);assert sorted(pi)==list(range(n));co={u:i for i,u in enumerate(pi)}
 assert all(l<=co[u]<=r for u,(l,r) in enumerate(w)) and all(co[u]<co[v] for u,v in E)
 c=g=r=0
 for i,v in enumerate(pi):
  c+=L*p[v]+O[v]*q[v];L+=O[v]
  if i:g+=G[pi[i-1]][v];r+=R[pi[i-1]][v]
 return c,g,r
def intrinsic(args,step,slack):
 w,E,O,p,q,L,G,R=args;n=len(w);a,b,m=486,4,5;cut=a+b;allm=(1<<m)-1
 assert n==cut+2*m and w==[(0,cut-1)]*cut+[(cut,cut+m-1)]*m+[(cut+m,n-1)]*m
 assert set(E)=={(u,u+1) for u in range(a-1)}|{(u,u+1) for u in range(a,cut-1)}|{(u,v) for u in (a-1,cut-1) for v in range(cut,cut+m)}|{(u,v) for u in range(cut,cut+m) for v in range(cut+m,n)}
 layers=[[(0,0)]]
 for t in range(1,cut+1):layers.append([(t-j,j) for j in range(max(0,t-a),min(t,b)+1)])
 for h in (0,1):
  for t in range(1,m+1):layers.append([(cut+1+h,mask) for mask in range(1,1<<m) if mask.bit_count()==t])
 ps=[0]
 for x in O:ps.append(ps[-1]+x)
 def nexts(t,node):
  i,j=node
  if t<cut:
   if i<a:yield i,(i+1,j)
   if j<b:yield a+j,(i,j+1)
  elif t<n:
   room=(t-cut)//m;lo=cut+room*m;mask=0 if t in (cut,cut+m) else j
   for v in range(m):
    if not mask>>v&1:yield lo+v,(cut+1+room,mask|1<<v)
 def pref(t,node):
  i,j=node
  if t<=cut:return ps[i]+ps[a+j]-ps[a]
  room=(t-cut-1)//m;lo=cut+room*m;return ps[lo]+sum(O[lo+z] for z in range(m) if j>>z&1)
 # Head costs do NOT need last because native full fee ignores actual adjacent arcs.
 F={(0,0):0}
 for t,lev in enumerate(layers[:-1]):
  for x in lev:
   assert x in F
   stateL=L+pref(t,x)
   for v,y in nexts(t,x):
    c=stateL*p[v]+O[v]*q[v];F[y]=min(F.get(y,10**60),F[x]+c)
 finish=layers[-1][0];floor=F[finish]
 # Native DP with genuine last carried even across the whole-room boundary.
 cur={((0,0),-1):{(0,0):0}};seen=0;ops=0
 for t in range(n):
  nex={}
  for (x,old),menu in cur.items():
   mini={};gmax={}
   for (d,r),g in sorted(menu.items()):
    if g>gmax.get(d,-1):mini[d,r]=g;gmax[d]=g
   seen+=len(mini);stateL=L+pref(t,x)
   for v,y in nexts(t,x):
    de=F[x]+stateL*p[v]+O[v]*q[v]-F[y];assert de>=0 and de%step==0;de//=step
    rr=0 if old<0 else R[old][v];gg=0 if old<0 else G[old][v];out=nex.setdefault((y,v),{})
    for (d,r),g in mini.items():
     if d+de<=slack:
      z=d+de,r+rr;out[z]=max(out.get(z,-1),g+gg);ops+=1
  cur=nex
 end={}
 for (s,last),m0 in cur.items():
  assert s==finish
  for k,z in m0.items():end[k]=max(end.get(k,-1),z)
 out=[];best={}
 for (d,r),g in sorted(end.items()):
  if g>best.get(d,-1):out.append((floor+step*d,g,r));best[d]=g
 return floor,sorted(out),dict(intrinsic_prefix_labels_after_prune=seen,intrinsic_feasible_relaxations=ops)
def main():
 if '--emit' in sys.argv:emit()
 args,Q,B,stats=read();o=json.loads((D/'native-hybrid-500.json').read_text());f,oracle,xx=intrinsic(args,370,12);assert f==o['least_C'] and len(oracle)==o['spectrum']['final_labels'];v=o['winners'];wins=o['capacities'];assert B==wins[-1]['B'];recs=[]
 # Verify finite winner comparison with rational enclosure library from the original checkpoint.
 sys.path.insert(0,str(D.parents[1]));from type_cactus import cmp_score
 for q in wins:
  pi=v[q['winner_id']];c,g,r=tr(pi,args);B=q['B'];assert [c,g,r]==q['best_native_C_Gm_Rm'] and c<=B
  assert all(cmp_score((c,g,r),z,Q,B)>=0 for z in oracle if z[0]<=B)
  sc=100*(Q+g)/(Q+100000*(len(pi)-1))*exp(-c/B-r/500000);assert abs(sc-q['global_true_score'])<1e-13
  recs.append([q['budget_ticks'],c,g,r])
 native=frozenset(oracle);assert len(native)==len(oracle) and sha256(json.dumps(oracle).encode()).hexdigest()==o['terminal_triples_sha']
 # Optional a posteriori test of arbitrary nonnegative fee/risk prices. Two genuine schedules suffice.
 certs=[]
 for q in wins:
  cc,gg,rr=q['best_native_C_Gm_Rm'];ans=[]
  for (c1,g1,r1) in native:
   if not c1<cc:continue
   for (c2,g2,r2) in native:
    if not cc<c2:continue
    a=c2-cc;b=cc-c1;nn=a+b
    if a*r1+b*r2<=nn*rr and a*g1+b*g2>nn*gg:
     ans.append((Fraction(a*g1+b*g2-nn*gg,nn),[c1,g1,r1],[c2,g2,r2],a,b,nn))
  if ans:
   gap,A,BB,a,b,nn=max(ans);certs.append(dict(budget_ticks=q['budget_ticks'],outside_arbitrary_fee_risk_linear_prices=True,native_earlier=A,native_later=BB,mix_integer_weights=[a,b,nn],strict_gain_advantage_milli=[gap.numerator,gap.denominator]))
 return dict(**stats,**xx,global_floor_second_method=f,terminal_triples_sha=sha256(json.dumps(oracle).encode()).hexdigest(),independent_terminal_staircase=oracle,witness_C_Gm_Rm_13_checked=recs,two_native_schedule_convex_witnesses=certs)
if __name__=='__main__':print(json.dumps(main(),indent=2))
