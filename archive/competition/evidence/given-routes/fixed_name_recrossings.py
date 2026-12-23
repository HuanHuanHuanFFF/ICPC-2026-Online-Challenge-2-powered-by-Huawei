#!/usr/bin/env python3
"""Exact order recrossings of named tasks along FOUR previously archived native paths.
Place alongside common.py from fixed-native-invariant-lanes.tar.gz and run:
  python -B fixed_name_recrossings.py fixed-native-replay.tar.gz
Both artifacts verify their own inputs; no new terminal word, input or solver run.

Question: can all changes in direction of any pair's relative order be charged to
a few named tasks? Follow the original chronological updates of the PRIMARY holder
(channels 0 and 2), with native displayed score strictly increasing. An edge xy
means its comparison amongst the given snapshots changes in both directions.
Delete a fixed set of names for the whole trace, without rescheduling anything.
Then every surviving pair crosses at most once iff the set hits each graph edge.
Thus minimum exceptions = n minus maximum size of an independent set of the
observed graph. A partition of all names into k complete classes proves >=n-k
exceptions (at most one from each survives). A concrete no-edge set J proves
<=n-|J|. Numbers equal in the late-window rows are exact; elsewhere they are
rigorous bounds, not unverified optimum claims. No general optimization, task-word
generation or inference on unseen inputs. Claim is about the order seen in
published primary-incumbent snapshots, not live proposals or time spent.
 
Relations that matter:
 * For all records, chain first/repeat require [370,388], [368,387] of 463;
   risk first/repeat [382,393], [381,393] of 441. Even pairs reversing in BOTH
   repeat experiments certify at least 350 (chain) and 378 (risk) exceptions
   for either trace. The upper certificate of their *intersection graph* would
   NOT suffice to linearize either trace on its own; those rows are labeled
   as graph facts, not the minimum shared deletion set. Use union for the latter.
 * For the LAST 100 recorded updates, at least [300,283] and [288,290] by
   trace respectively. Their first clock was only .45-.48s: do not call this
   a final-seconds study. The 3.500000+ sensitivity uses the actual published
   clock from first eligible record (not an interpolated state). It had only
   4/3/4/5 recorded words, but exact minima 33/6/6/9.
 * Single crossing is a necessary condition for sorting fixed task-specific
   affine priorities at a shared monotone scalar stage (with fixed tie breaking).
   This excludes such a *direct representation* outside a few exceptional
   names, not constraint decoders, individually monotone nonlinear priorities,
   an objective function or indirect causal role. Two intersecting lines do not
   imply either task's absolute position, score or importance backtracks.
 * Older common-poset heights keep pair orders fixed (no crossings), while the
   old adjacent-progress target contradiction fixes a single reference to
   explain selected gains. Here one crossing per pair is freely allowed with
   no specified target, and every primary event is eligible.
"""
from common import (tarfile, Path, sys, D, CASES, ARCH_SHA, sha, load_graph, load_runs)
from itertools import pairwise

def osedges(words):
 n=len(words[0]);prev=None;up=[0]*n;down=[0]*n;anychange=[0]*n
 for w in words:
  val=[0]*n;pre=0
  for i in w:val[i]=pre;pre|=1<<i
  if prev:
   for i,(u,v)in enumerate(zip(prev,val)):
    up[i]|=v&~u;down[i]|=u&~v
  prev=val
 return [u&v for u,v in zip(up,down)], [u|v for u,v in zip(up,down)]
def pack(edges):
 n=len(edges);m=(1<<n)-1;cn=0;gs=[];free=m
 # Greedy clique partition of fixed observation graph, not optimizing a task word; witnesses only.
 while free:
  ids=[v for v in range(n)if free>>v&1]
  # smallest active degree; seed then use densest common neighborhoods.
  u=min(ids,key=lambda v:((edges[v]&free).bit_count(),v));cl=1<<u;free^=1<<u;avail=edges[u]&free
  while avail:
   ids=[v for v in range(n)if avail>>v&1];u=max(ids,key=lambda v:((edges[v]&avail).bit_count(),-(edges[v]&free).bit_count(),-v));cl|=1<<u;free^=1<<u;avail&=edges[u]&free
  gs.append(cl)
 # Give explicit passable set with no pair recrossing.
 active=m;ii=0
 while active:
  ids=[i for i in range(n)if active>>i&1]
  x=min(ids,key=lambda v:((edges[v]&active).bit_count(),v));ii|=1<<x;active&=~(edges[x]|(1<<x))
 assert sum(g.bit_count()for g in gs)==n and sum(gs)==m
 for g in gs:
  for u in range(n):
   if (g>>u)&1:assert g&~(edges[u]|1<<u)==0
 for u in range(n):
  if (ii>>u)&1:assert ii&edges[u]==0
 return n-len(gs),n-ii.bit_count(),gs,ii

def second(e):
 n=len(e);S=set(range(n));aa=[]
 # Compare elementary, pre-existing greedy colorings of the graph/complement, using
 # several deterministic event orders. These simply produce explicit partitions,
 # not a claim about algorithm optimality; no new permutation is ever produced.
 deg=[i.bit_count()for i in e];adj=lambda a,b: bool(e[a]>>b&1)
 for mode in ('name','reverse-name','degree','rev-degree'):
  if mode=='name': v=list(range(n))
  elif mode=='reverse-name':v=list(range(n))[::-1]
  elif mode=='degree':v=sorted(range(n),key=lambda a:(deg[a],a))
  else:v=sorted(range(n),key=lambda a:(-deg[a],a))
  # Naive greedy partition (cliques) and independent set; opportunistic alternative.
  cc=[];ind=0;clx=[]
  for x in v:
   cand=[j for j,c in enumerate(cc)if not c&~e[x]]
   if not cand:cc.append(1<<x)
   else:cc[max(cand,key=lambda j:(cc[j].bit_count(),-j))]|=1<<x
   if not ind&e[x]:ind|=1<<x
  aa.append((cc,ind))
 lo,hi,C,I=pack(e)
 aa.append((C,I))
 return min((c for c,_ in aa),key=len), max((i for _,i in aa),key=int.bit_count)

def independent_recross(words):
 """Distinct test: inversion sets relative to the FIRST observed word. Once
    inverted then later no longer inverted is exactly a double crossing."""
 n=len(words[0]);ref=None;seen=[0]*n;bad=[0]*n
 for w in words:
  pre=0;sets=[0]*n
  for x in w:sets[x]=pre;pre|=1<<x
  if ref is None:ref=sets
  for x in range(n):
   now=sets[x]^ref[x];bad[x]|=seen[x]&~now;seen[x]|=now
 return bad
def check(E,C,J):
 n=len(E);universe=(1<<n)-1;left=universe
 for a in C:
  assert a and a&left==a;left^=a
  for x in range(n):
   if a>>x&1:assert (a^(1<<x))&E[x]==(a^(1<<x))
 assert not left
 for x in range(n):
  assert not E[x]&(1<<x)
  if J>>x&1:assert not J&E[x]
  for y in range(x):assert (E[x]>>y)&1==(E[y]>>x)&1
def count(E,union,desc,detail):
 C,J=second(E);check(E,C,J);n=len(E)
 if detail:
  names=lambda mask:[i+1 for i in range(n)if mask>>i&1]
  print('FIXED CERT named cliques',desc,[names(g)for g in C], 'fixed independent names',names(J))
 return dict(at_least=n-len(C),at_most=n-J.bit_count(),edge_count=sum(e.bit_count()for e in E)//2,
   touched=sum(bool(e)for e in E),changed_pairs=None if union is None else sum(e.bit_count()for e in union)//2)
def main():
 path=sys.argv[1];detail='--cert' in sys.argv[2:]
 assert sha(Path(path).read_bytes())==ARCH_SHA
 with tarfile.open(path) as t:
  for fam in CASES:
   g=load_graph(t,fam);rs,X=load_runs(t,g,fam)
   for window in ('all','last100','clock3.5'):
    rows=[]
    for run,labels in rs.items():
     labs=[k for k in labels if X[k][1]['channel']!=1]
     assert all(X[b][1]['v']>X[a][1]['v'] for a,b in pairwise(labs))
     if window=='last100':labs=labs[-100:]
     if window=='clock3.5':labs=[k for k in labs if D(X[k][1]['t'])>=D('3.5')]
     W=[X[k][0]for k in labs];E,U=osedges(W);assert E==independent_recross(W)
     rows.append(E);desc=(fam,window,run);a=X[labs[0]][1];b=X[labs[-1]][1]
     d=count(E,U,desc,detail)
     print(*desc,'events',len(labs),'published clock',(a['t'],b['t']),'native rise',str(b['v']-a['v']),d)
     if window=='clock3.5':
      assert d['at_least']==d['at_most']==dict(zip(
       [(CASES[0],'first'),(CASES[0],'repeat'),(CASES[1],'first'),(CASES[1],'repeat')],[33,6,6,9]))[fam,run]
    H=[a&b for a,b in zip(*rows)];both=(fam,window,'intersection of both edge relations')
    print(*both,count(H,None,both,detail))
if __name__=='__main__':main()
