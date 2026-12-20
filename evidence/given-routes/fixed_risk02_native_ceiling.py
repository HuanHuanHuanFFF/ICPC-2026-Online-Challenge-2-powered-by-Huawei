#!/usr/bin/env python3
"""One explicit ceiling for the entire fixed, already archived risk02 instance.

This is NOT a certificate that the best saved word is globally optimal. The domain
is just ONE original 441-name self-owned instance, SHA a451be1b...; no new input,
word, solver run, price fitting, or inference about Codeforces is involved.
From the existing verified word #18:
     20.248762045 < OPT_original < 21.932218615.
Gap left ~1.683456569 native display points, ~8.314% of this word; far too wide
to distinguish real opportunity from relaxation. It does not give a better word.

Run alongside fixed-native-invariant-lanes.tar.gz's common.py:
 python -B fixed_risk02_native_ceiling.py fixed-native-replay.tar.gz known-risk-words.json.gz
The best-known lower word is checked from its literal old output, not from a score.
The given order is only used as a valid topological order in certifying hard
precedences. No data-dependent consensus orders ever become constraints.

Certificate. For each originally forced pair retain its actual directional
integer fee; for an undecided pair take the lower of its two fees, giving a lower
bound Cmin. Static() only uses original hard DAG edges/path, individually tightened
windows, and transitivity, not restrictions belonging to a historical answer.
At the old word's native H0=60,240,786 use log(H/H0) <= (H-H0)/H0. In milli-units,
each legitimate adjacency then contributes at most its actual integer
    w_uv=500000 S_uv - H0 R_uv
in the common scale d=500000 H0. For a possible successor (or predecessor) exclude
only original hard impossibilities: reversed precedence, a forced intermediate
name, or disjoint intervals even after shifting one slot. Every legal path uses
one outgoing row except its last name and one incoming column except its first.
Take maxima of these existing entries separately and the smaller of row and
column sums, accounting for possible endpoints. They need not occur together;
neither that simultaneous compatibility nor joint attainment with Cmin is claimed.
The exact rational exponent then has an elementary rigorous exponential bound.
Earlier finite menus, 26 stronger old words, and the 94,113 vote comparisons are
not used as an upper-bound argument. Do not promote bounds on this fixed input
to a general solver, a guarantee on unknown inputs, or a contest gain.
"""
from common import (sys,tarfile,Path,sha,json,gzip,CASES,ARCH_SHA,MENU_SHA,load_graph,score,static)
from fractions import Fraction as F
def expo(t,k=48):
 """Rational bracket for exp(-t), t>0: geometric tail after the k-th series term."""
 assert 0<t<k+2
 a=s=F(1)
 for j in range(1,k+1):a*=t/j;s+=a
 more=a*t/(k+1)/(1-t/(k+2))
 return 1/(s+more),1/s
def bound(path,menu):
 assert sha(Path(path).read_bytes())==ARCH_SHA
 with tarfile.open(path)as f:g=load_graph(f,CASES[1])
 raw=Path(menu).read_bytes();assert sha(raw)==MENU_SHA
 names=json.loads(gzip.decompress(raw))[CASES[1]][18]
 assert sha((' '.join(map(str,names))+'\n').encode())=='1efc5e9b7ae7f52df2d05c2db3c5a48e3f5f2056c51dcab5cdb01e7a1b4720af'
 W=[x-1 for x in names];C,G,r,H,Z,V=score(g,W)
 n,L,B,attr,DAG,win,Q,S,R,gh=g;_,E=static(g,W);suc=[0]*n
 assert (n,B,Q,H,Z,C,r)==(441,10296070603427,24084783,60240786,68084783,10006096412600,251418)
 assert sum(m.bit_count()for m in E)==72973
 for v in range(n):
  for u in range(n):
   if E[v]>>u&1:suc[u]|=1<<v
 ll=[max(win[u][0],1+E[u].bit_count())for u in range(n)]
 rr=[min(win[u][1],n-suc[u].bit_count())for u in range(n)]
 for t,u in enumerate(W,1):assert ll[u]<=t<=rr[u]
 Hden=500000*H;Mrow=[None]*n;Mcol=[None]*n;npair=0
 for u in range(n):
  for v in range(n):
   if u==v or E[u]>>v&1 or E[v]&suc[u] or max(ll[u]+1,ll[v])>min(rr[u]+1,rr[v]):continue
   num=500000*S[u][v]-H*R[u][v]
   Mrow[u]=num if Mrow[u]is None else max(Mrow[u],num)
   Mcol[v]=num if Mcol[v]is None else max(Mcol[v],num);npair+=1
 en=[u for u in range(n)if not suc[u]and rr[u]==n]
 st=[u for u in range(n)if not E[u]and ll[u]==1]
 def ab(A,last):
  dead=[u for u in range(n)if A[u]is None];assert len(dead)<=1 and set(dead)<=set(last)
  return sum(v or 0 for v in A)if dead else sum(A)-min(A[u]for u in last)
 out,inc=ab(Mrow,en),ab(Mcol,st)
 assert (npair,len(st),len(en),out,inc)==(48990,8,4,3993813213228,3993581370820)
 base=L*sum(p for O,p,q in attr)+sum(O*q for O,p,q in attr);clo=base
 for u,(o,p,q)in enumerate(attr):
  for v in range(u):
   a=o*attr[v][1];b=attr[v][0]*p
   clo+=b if E[u]>>v&1 else a if E[v]>>u&1 else min(a,b)
 assert clo==9546570467280 and base==250130701136
 p=F(Q-H,H)+F(min(inc,out),Hden)-F(clo,B);amp=F(100*H,Z);oldp=F(C,B)+F(r,500000)
 lo=amp*expo(oldp)[0];hi=amp*expo(-p)[1]
 assert lo>F('20.2487620458') and hi<F('21.932218615') and hi-lo<F('1.683456569')
 gaplog=oldp+p
 print('old display:',V,'old lower, full-domain upper:',float(lo),float(hi),'gap<=',float(hi-lo))
 print('exponent upper:',p,'arc numerator bounds:',out,inc,'den:',Hden,'C lower:',clo)
 print('log slack certificate:',float(gaplog),'fee:',float(F(C-clo,B)),'other:',float(gaplog-F(C-clo,B)))
if __name__=='__main__':bound(sys.argv[1],sys.argv[2])
