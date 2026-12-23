"""Whether bare cheapest-side agreement/fee rent is attained at literal original dates."""
from word_flow import *
from ordered_blocks import OrderedBlocks
def at_first_rent(F,W,w):
 n=F.n;W=tuple(W);idx={u:i for i,u in enumerate(W)};M=sum(1<<u for u in W);ext=[u for u in range(n)if u not in idx];a=F.base;L={u:0 for u in ext};R=L.copy();E=set(F.raw);units=[]
 for (u,v),z in F.S.items():
  if u in idx:
   if v in idx:a+=z*int(idx[u]>idx[v])
   else:L[v]+=z
  elif v in idx:R[u]+=z
  else:E.add((u,v));units.append(z)
 for u in W:
  if any(idx[v]<=idx[u] for v in bits(F.R[u]&M)):return dict(raw_word_dag_impossible=True)
 for u in ext:
  left=bool(F.R[u]&M);right=any(F.R[v]>>u&1 for v in W)
  if left and right:return dict(raw_word_dag_impossible=True)
  opts=[]
  if not right:opts.append((L[u],0))
  if not left:opts.append((R[u],1))
  best=min(v for v,s in opts);a+=best;ys=[s for v,s in opts if v==best];units +=[v-best for v,s in opts if v>best]
  if ys==[0]:E.add((u,W[0]))
  elif ys==[1]:E.add((W[-1],u))
 S=OrderedBlocks(w,E,[W]);res=dict(bare_minimum_unary_fee_or_loss=a,raw_equality_exists=S.valid,additional_relaxation_arrows=len(E)-len(set(F.raw)))
 if S.valid:
  st=S.extrema()[0];word=S.witness(st);assert word is not None and F.value(word)==a
  res.update(witness=word,physical_word_pos=st[0],certified_exact_raw_minimum=a)
 else:
  d=min(units,default=None);res.update(min_step_above_nonattainable_bound=d,improved_admissible_raw_lower=None if d is None else a+d,no_possible_any_price=not units)
 return res
