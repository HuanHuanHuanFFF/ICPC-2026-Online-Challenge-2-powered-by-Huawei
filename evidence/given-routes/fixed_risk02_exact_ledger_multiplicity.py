#!/usr/bin/env python3
"""Full-domain non-uniqueness on the fixed original, nonconstant 441-task risk02.

An exact score can identify the ledger and still fail dramatically to identify
the word. On the same self-owned original input (not an artificial homogeneous
family), at least 243802134759270702675893559471922464963 distinct legal orders
share EXACTLY the same integer H, C and R_m. This is a guaranteed class, not a
claim that the archived best, or an unknown optimum, lies in it. No new word
is generated, tested, selected or reported. This program inspects only one
existing word's fixed adjacent slots and adds/counts integers. No search.

The original archived lower word (risk02 menu/18) partitions into the predetermined
pairs of slots (1,2),(3,4),..., plus a final single name. Let k count pairs whose
two names fit either of those two slots and have no required edge between them.
The original word is checked legal. A direct original DAG edge crossing blocks
can never reverse; within a qualifying pair neither direction is forced by a
direct hard edge. The original feasible word also excludes an intervening path
inside two adjacent slots. Windows are independent across blocks. For pair x,y
in original order, its opposite direction changes the total fee by exactly
O_y p_x - O_x p_y. All cross-block fee terms are unchanged. Thus every one of
the 2^k formal choices is budget-safe if the old fee plus the sum of positive
deltas is within the actual B. These choices are injective as named words, so
this gives a lower count for the full known input, without constructing any.

On this fixed family total integer fee lies in [Clo,Chi]. The INTEGER milliunits
of summed adjacency quality and risk lie in [0,100000(n-1)] and [0,1000(n-1)].
Thus |range(H,C,R)| <= (Chi-Clo+1)(100000(n-1)+1)(1000(n-1)+1) = m.
A class has size at least ceil(2^k/m). In fact, at most m*t choices can lie
in classes of size <=t; applying t=floor(2^k/(10^6 m)) says all but at most
one in a million choices have >=2.438e32 exact-same-ledger words in their
class. That is a counting fraction in this finite family, NOT the distribution
of solver outputs, or a statement about most of the full original feasible set.

A radius-d subset here has sum_{j<=d} binom(k,j) words (mathematical counting
only). At d=16 this already exceeds m, so there is an exact ledger collision
inside distance 16 from the old anchor, not necessarily with the old anchor
itself. Conversely a radius-33 ball about any member of the large class is
smaller than the class, so some other member differs in >=34 disjoint paired
positions, altering the original slots of >=68 named tasks. Equal endpoint
scores do not imply a flat connecting path, a better candidate, or a readout
of unknown tests. Previous archive's distinct finite observed ledgers are not
evidence against such a full-domain result.
"""
from common import (tarfile,Path,sys,json,gzip,sha,CASES,ARCH_SHA,MENU_SHA,load_graph,score)
import math
def certify(path,menu):
 assert sha(Path(path).read_bytes())==ARCH_SHA
 with tarfile.open(path)as t:g=load_graph(t,CASES[1])
 raw=Path(menu).read_bytes();assert sha(raw)==MENU_SHA
 names=json.loads(gzip.decompress(raw))[CASES[1]][18]
 assert sha((' '.join(map(str,names))+'\n').encode())=='1efc5e9b7ae7f52df2d05c2db3c5a48e3f5f2056c51dcab5cdb01e7a1b4720af'
 w=tuple(v-1 for v in names);C,G,r,H,Z,v=score(g,w)
 n,L,B,attr,DAG,window,Q,S,R,gh=g
 assert (n,B,C,H,r)==(441,10296070603427,10006096412600,60240786,251418)
 assert all(0<=j<=100000 for row in S for j in row)and all(0<=j<=1000 for row in R for j in row)
 hard=set(DAG);cnt=[0]*4;dlo=dhi=0
 for j in range(0,n-1,2):
  a,b=w[j:j+2]; t=j+1;assert (b,a)not in hard
  edgeok=(a,b)not in hard
  winok=window[a][0]<=t+1<=window[a][1] and window[b][0]<=t<=window[b][1]
  cnt[2*int(edgeok)+int(winok)]+=1
  if edgeok and winok:
   delta=attr[b][0]*attr[a][1]-attr[a][0]*attr[b][1]
   dlo+=min(0,delta);dhi+=max(0,delta)
 k=cnt[3];lo=C+dlo;hi=C+dhi
 assert cnt==[0,13,2,205]and (lo,hi)==(10001482716351,10012377165025)and hi<B
 M=(hi-lo+1)*(100000*(n-1)+1)*(1000*(n-1)+1);N=2**k;big=(N+M-1)//M
 assert M==210917010497310011448675 and big==243802134759270702675893559471922464963
 volume=lambda d:sum(math.comb(k,i)for i in range(d+1))
 assert volume(15)<=M<volume(16) and volume(33)<big<=volume(34)
 typical=N//(1000000*M)+1
 print('qualifying fixed-slot count',k,'C interval',lo,hi,'slack>=',B-hi)
 print('native words >=',N,'possible integer ledgers <=',M,'one class >=',big)
 print('all but at most one in one million of the fixed block-family have class size >=',typical)
 print('guaranteed a collision within radius 16 (not necessarily with anchor); large-class other member >=34 paired-slot differences')
if __name__=='__main__':certify(sys.argv[1],sys.argv[2])
