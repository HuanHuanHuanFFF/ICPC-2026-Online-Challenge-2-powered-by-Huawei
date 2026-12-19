from liquidity import *
from random import Random
from collections import Counter,defaultdict
import json
def actual_parts(rooms,B):
 V={x for x in product(*(range(g.V)for g in rooms)) if invoice(rooms,x)<=B};groups=[]
 while V:
  q=[min(V)];V.remove(q[0])
  for x in q:
   for i,g in enumerate(rooms):
    for j in g.adj[x[i]]:
     y=x[:i]+(j,)+x[i+1:]
     if y in V:q.append(y);V.remove(y)
  groups.append(frozenset(q))
 return set(groups)
def run():
 rng=Random(798321);ct=Counter()
 for z in range(135):
  r=2+z%2;G=[];Otot=22
  for i in range(r):
   n=rng.randrange(2,5);seq=list(range(n));rng.shuffle(seq);t={v:j for j,v in enumerate(seq)};w=[(rng.randrange(t[u]+1),rng.randrange(t[u],n)) for u in range(n)];E=[(u,v)for u in range(n)for v in range(n)if t[u]<t[v]and rng.random()<.11]
   O=[rng.randrange(20)for _ in w];p=[rng.randrange(1,5) for _ in w];q=[rng.randrange(1,5) for _ in w];g=native_room(w,E,O,p,q,Otot);G.append(g);Otot+=sum(O)
  states=list(product(*(range(g.V) for g in G)));cs=sorted(set(invoice(G,x)for x in states));ct['native_room_products']+=1;ct['raw_complete_words']+=len(states)
  for B in sorted(set([cs[0],cs[-1],rng.choice(cs),rng.choice(cs)])):
   truth=actual_parts(G,B);buckets=defaultdict(set)
   for x in states:
    a=close(G,x,B,True)
    if invoice(G,x)>B:assert a is None;continue
    v=list(x)
    for i,j in a['trace']:
     assert j in G[i].adj[v[i]];v[i]=j;assert invoice(G,v)<=B
    assert tuple(v)==a['anchor'];buckets[a['cluster_ids']].add(x);ct['exact_anchor_routes']+=1
   assert set(map(frozenset,buckets.values()))==truth
   for c in truth:
    x=min(c);a=close(G,x,B);z=a['anchor']
    for i,g in enumerate(G):
     proj={v[i] for v in c};ev={j for j in range(g.V) if g.component(j,B-invoice(G,z)+g.c[z[i]])==a['cluster_ids'][i]}
     assert ev==proj and g.c[z[i]]==min(g.c[j] for j in proj);ct['exact_component_projections']+=1
   ct['budgeted_product_components']+=len(truth)
  for _ in range(4):
   x,y=rng.choice(states),rng.choice(states);B=barrier(G,x,y);bb=next(a for a in cs if any(x in s and y in s for s in actual_parts(G,a)));assert B==bb;ok,path=connect(G,x,y,B,True);assert ok;ct['true_minmax_barrier_pairs']+=1
 return dict(ct)
def trap():
 p=q=[1]*3;w=[(0,2)]*3
 O=[6,3,5];g=native_room(w,[(0,1)],O,p,q,1);h=native_room(w,[(0,1)],O,p,q,1+sum(O));G=[g,h];x=(0,0);y=(2,2);B=invoice(G,x)+2;a=close(G,x,B);b=close(G,y,B);ok,_=connect(G,x,y,B)
 assert not ok and invoice(G,y)==B and barrier(G,x,y)==B+1
 for i,rm in enumerate(G):assert rm.component(y[i],B-sum(a['local_min'])+a['local_min'][i])==a['cluster_ids'][i]
 return dict(n=6,room_words=g.word,first_native_local_fee=g.c,second_native_local_fee=h.c,B=B,minima_word=x,trap_word=y,C_trap=invoice(G,y),two_coordinate_local_projections_of_core_contain_trap=True,same_hard_component=False,extra_to_connect=barrier(G,x,y)-B)
if __name__=='__main__':print(json.dumps(dict(exhaustive=run(),overlapping_marginal_boxes=trap()),indent=2))
