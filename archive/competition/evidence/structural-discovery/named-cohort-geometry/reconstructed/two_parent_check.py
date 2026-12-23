"""Full native two-parent oracle and a structurally different 60-piece n500 verification."""
from itertools import permutations,product
from collections import Counter,defaultdict
from random import Random
from math import prod,exp,log2
from time import process_time
import json
from two_parent import donor_cycles,best_noncross_backbone,solve_two,original
from type_cactus import cmp_score
from pattern_check import parts,nc_independent
from cactus_check import skyline
def compose(m,words,E):
 ans=[];j=0
 for i in range(len(E)+1):
  while j<len(words) and m[j]==i:ans.extend(words[j]);j+=1
  if i<len(E):ans.append(E[i])
 return tuple(ans)
def cover():
 st=Counter()
 for n in range(1,8):
  for s in parts(n):
   ts=sorted(set(s));w={t:1+(t*3+s.count(t)*11+n)%7 for t in ts}
   k,P,c=best_noncross_backbone(s,w);m=None
   for b in product((False,True),repeat=len(ts)):
    U={t for t in ts if b[t]}
    if not nc_independent(tuple(t for t in s if t in U)):continue
    v=prod(w[t] for t in ts if t not in U);m=v if m is None else min(m,v);st['checked_noncrossing_kept_subsets']+=1
   assert c==m;st['all_small_partitions']=st.get('all_small_partitions',0)+1
 return dict(st)
def score_face(vals,B):
    # Independent orientation of the exact Pareto sweep: scan gain, prefix-min over cost.
    data=list(vals)
    if not data:return set()
    rank={c:i+1 for i,c in enumerate(sorted(set(c for c,g,r in data)))};tree=[None]*(len(rank)+1);ans=set()
    for c,g,r in sorted(data,key=lambda x:(-x[1],x[0],x[2])):
        a=rank[c];v=500000*c+B*r;i=a;dom=False
        while i:
            if tree[i] is not None and tree[i]<=v:dom=True;break
            i-=i&-i
        if dom:continue
        ans.add((c,g,r));i=a
        while i<len(tree):
            if tree[i] is None or tree[i]>v:tree[i]=v
            i+=i&-i
    return ans

def micro():
 rng=Random(912471);st=Counter()
 for k in range(132):
  n=(5,6,7,8)[k%4] if k<28 else (5,6,7,7)[k%4];labs=list(range(n));rng.shuffle(labs)
  g=rng.randrange(0,min(3,n-1)+1);nn=g
  if g and n-g>=2 and rng.randrange(4)==0:nn+=1
  W=[[u] for u in labs[:g]]
  if nn>g:W[-1].append(labs[g])
  E=labs[nn:];F=E[:];rng.shuffle(F);c=len(E)
  A=compose(sorted(rng.randrange(c+1) for _ in W),W,E);B=compose(sorted(rng.randrange(c+1) for _ in W),W,F)
  pa={u:i for i,u in enumerate(A)};pb={u:i for i,u in enumerate(B)}
  w=[(min(pa[u],pb[u]) if rng.random()<.6 else 0,max(pa[u],pb[u]) if rng.random()<.6 else n-1) for u in range(n)]
  ed=[(u,v) for u in labs for v in labs if pa[u]<pa[v] and pb[u]<pb[v] and rng.random()<.3]
  O=[rng.randrange(4) for _ in labs];p=[rng.randrange(1,6) for _ in labs];q=[rng.randrange(1,5) for _ in labs];L0=3
  S=[[rng.randrange(6)*150 for _ in labs] for _ in labs];R=[[rng.randrange(7)*70 for _ in labs] for _ in labs]
  s=lambda u,v:S[u][v];r=lambda u,v:R[u][v];C=max(original(x,w,ed,O,p,q,L0,s,r)[0] for x in (A,B));Q=1800
  z=solve_two(A,B,W,w,ed,O,p,q,L0,s,r,C,Q)
  seq,t,loc=donor_cycles(A,B,W);allowed=[{u,v} for u,v in zip(E,F)]
  assert sum(all(x in a for x,a in zip(pi,allowed)) for pi in permutations(E))==z['full_rank_union_choices'];st['raw_exterior_two_parent_memberships']+=1
  if any(len(x[0])>=3 for x in loc.values()):st['models_with_nontrivial_long_donor_cycles']+=1
  arr=[];mark={x for b in W for x in b}
  for pi in permutations(labs):
   st['complete_raw_permutations']+=1
   ex=[v for v in pi if v not in mark]
   if any(u not in a for u,a in zip(ex,allowed)):continue
   pp={u:i for i,u in enumerate(pi)};x=[pp[b[0]] for b in W]
   if any(t+len(b)>y for t,b,y in zip(x,W,x[1:])) or any(tuple(pi[t:t+len(b)])!=tuple(b) for t,b in zip(x,W)):continue
   if any(not a<=pp[u]<=b for u,(a,b) in enumerate(w)) or any(pp[u]>=pp[v] for u,v in ed):continue
   arr.append(original(pi,w,ed,O,p,q,L0,s,r))
  assert min(v[0] for v in arr)==z['minimum_fee'];fr=skyline(v for v in arr if v[0]<=C);assert fr==set(z['frontier'])
  assert all(cmp_score(z['optimum']['triple'],v,Q,C)>=0 for v in fr)
  reduced=solve_two(A,B,W,w,ed,O,p,q,L0,s,r,C,Q,merge_limit=16,frontier_style='score_pareto')
  assert set(reduced['frontier'])==score_face(fr,C) and cmp_score(reduced['optimum']['triple'],z['optimum']['triple'],Q,C)==0
  st['macrotype_safe_cross_fee_Pareto_frontiers']+=1
  st['models']+=1;st['genuine_complete_rank_union_schedules']+=len(arr);st['exact_original_frontiers']+=1;st['models_with_crossing_orbits']+=z['portal_assignment_count']>1
  st['strict_original_score_better_than_both_parents']+=all(cmp_score(z['optimum']['triple'],v,Q,C)>0 for v in z['parent_triples'])
 return dict(st)
def fixture():
 rng=Random(762091219);n=500;c=482;gg=60;W=[(482+2*j,483+2*j) for j in range(9)];special={1+6*j:j for j in range(9)}
 seq=[-1];blocktypes=[]
 for h in range(gg):
  pat=(0,1,2,3,0,3,2,1) if h==18 else (0,1,0,1,2,3,2,3) if h==42 else (0,1,2,2,1,3,3,0)
  blocktypes.append(pat);seq.extend(4*h+t for t in pat)
 seq.append(-1);types=dict(enumerate(seq));by=defaultdict(list)
 for ix,t in enumerate(seq):by[t].append(ix)
 ext0=list(range(c));ext1=ext0[:]
 for u,v in by.values():ext1[u],ext1[v]=ext1[v],ext1[u]
 xx=[1+h*8+2 for h in special];yy=[1+h*8+5 for h in special]
 A=compose(xx,W,ext0);B=compose(yy,W,ext1)
 dates=[(0,n-1)]*n;ed=[];offset=[];grp={};before=0
 for h in range(gg):
  a=1+8*h;b=1+8*h+2*before;offset.append(b);ww=W[special[h]] if h in special else ()
  for u in range(a,a+8):dates[u]=(b,b+7+len(ww));grp[u]=h
  if ww:
   for j,u in enumerate(ww):dates[u]=(b+2+j,b+5+j);grp[u]=h
   ed.append((a+1,ww[0]));before+=1
  if h+1<gg:ed.extend(((a,a+8),(a+7,a+11)))
  ptn=blocktypes[h]
  for j in range(4):
   I=[i for i,t in enumerate(ptn) if t==j]
   for k in range(j+1,4):
    J=[i for i,t in enumerate(ptn) if t==k]
    X,Y=(I,J) if I[0]<J[0] else (J,I)
    if X[0]<Y[0]<X[1]<Y[1]:ed.append((a+X[0],a+Y[0]))
  if h not in (18,42):ed.append((a+1,a+6))
 O=[0]*n;p=[0]*n
 for u in range(n):
  if grp.get(u) in (2,31,42):O[u]=rng.randrange(3);p[u]=rng.randrange(1,4)
  elif u in (0,c-1):O[u]=p[u]=1
  else:O[u]=p[u]=rng.randrange(1,4)
 q=[rng.randrange(1,5) for _ in range(n)];L0=4;S=[[1000*rng.randrange(4) for _ in range(n)] for _ in range(n)];R=[[125*rng.randrange(9) for _ in range(n)] for _ in range(n)]
 return n,c,W,special,seq,types,blocktypes,grp,offset,A,B,dates,ed,O,p,q,L0,S,R
def independently(data,cap,efficient=False):
 n,c,W,special,seq,types,bt,grp,offset,A,B,w,ed,O,p,q,L0,S,R=data
 assert all(grp[u]<=grp[v] for u,v in ed);rawopts=[];localmin=[];base=L0*sum(p)+sum(a*b for a,b in zip(O,q));cum=0;totalP=0
 for h in range(60):
  a=1+h*8;ww=W[special[h]] if h in special else ();us=list(range(a,a+8))+list(ww);po=sum(p[u] for u in us);oo=sum(O[u] for u in us);base+=cum*po;cum+=oo;totalP+=po;z=[]
  occ=[[j for j,t in enumerate(bt[h]) if t==i] for i in range(4)]
  for flags in product((0,1),repeat=4):
   ex=list(range(a,a+8))
   for flag,(i,j) in zip(flags,occ):
    if flag:ex[i],ex[j]=ex[j],ex[i]
   for site in (range(2,6) if ww else (0,)):
    seg=ex[:site]+list(ww)+ex[site:];pp={v:offset[h]+i for i,v in enumerate(seg)}
    if any(not w[v][0]<=pp[v]<=w[v][1] for v in seg) or any(pp[u]>=pp[v] for u,v in ed if grp[u]==grp[v]==h):continue
    cf=0;pref=0
    for u in seg:cf+=pref*p[u];pref+=O[u]
    z.append((seg[0],seg[-1],cf,sum(S[u][v] for u,v in zip(seg,seg[1:])),sum(R[u][v] for u,v in zip(seg,seg[1:]))))
  rawopts.append(z);localmin.append(min(t[2] for t in z))
 ways=2*prod(len(z) for z in rawopts);base+=sum(localmin);allf=[];fl=[]
 for begin,end in ((0,c-1),(c-1,0)):
  floor=base+O[begin]*(totalP+p[end])+cum*p[end];fl.append(floor);D=cap-floor
  if D<0:continue
  dp={(begin,0,0):0}
  for opts,lm in zip(rawopts,localmin):
   temp={}
   for (last,d,g),r in dp.items():
    for f,l,cf,gg,rr in opts:
     nd=d+cf-lm
     if nd>D:continue
     key=(l,nd,g+gg+S[last][f]);v=r+rr+R[last][f]
     if key not in temp or v<temp[key]:temp[key]=v
   if efficient:
    bylast=defaultdict(list)
    for (v,d,g),r in temp.items():bylast[v].append((d,g,r))
    dp={(v,d,g):r for v,z in bylast.items() for d,g,r in score_face(z,cap)}
   else:
    gs=defaultdict(list)
    for (last,d,g),r in temp.items():gs[last,d].append((g,r))
    dp={}
    for (last,d),row in gs.items():
     prev=None
     for g,r in sorted(row,reverse=True):
      if prev is None or r<prev:dp[last,d,g]=r;prev=r
  allf.extend((floor+d,g+S[last][end],r+R[last][end]) for (last,d,g),r in dp.items())
 return min(fl),ways,(score_face(allf,cap) if efficient else skyline(allf))
def big():
 data=fixture();n,c,W,special,seq,types,bt,grp,off,A,B,w,ed,O,p,q,L0,S,R=data;s=lambda u,v:S[u][v];r=lambda u,v:R[u][v];Q=200000
 parents=[original(v,w,ed,O,p,q,L0,s,r) for v in (A,B)];cap=max(t[0] for t in parents);assert A[0]==B[-1]
 t=process_time();res=solve_two(A,B,W,w,ed,O,p,q,L0,s,r,cap,Q,merge_limit=16,frontier_style="score_pareto");seconds=process_time()-t
 t=process_time();floor,ways,fr=independently(data,cap,efficient=True);indep=process_time()-t
 assert res['minimum_fee']==floor and set(res['frontier'])==fr and res['before_merge_minimum_whole_cycle_portal_assignments']==8 and res['portal_assignment_count']==1
 assert all(cmp_score(res['optimum']['triple'],v,Q,cap)>0 for v in parents)
 def score(t):
  c,g,r=t;return 100*(Q+g)/(Q+100000*(n-1))*exp(-c/cap-r/500000)
 return dict(n=n,original_DAG_edges=len(ed),ordered_words=[len(b) for b in W],original_B=cap,Qm=Q,same_parent_nontrivial_exact_prefixes=0,
             two_parent_distinct_rank_orbits=res['nontrivial_cycles'],unfiltered_two_parent_exteriors=str(res['full_rank_union_choices']),before_merge_minimum_portal_cycles=res['before_merge_portals'],minimum_whole_cycle_portal_assignments=res['before_merge_minimum_whole_cycle_portal_assignments'],after_merging_global_branches=res['portal_assignment_count'],merged_crossing_components=res['merged_crossing_components'],largest_explicit_component_choices=res['largest_materialized_component_language'],
             private_synthetic_parent_triples=parents,parent_native_scores=list(map(score,parents)),best_true_triple=res['optimum']['triple'],best_native_score=score(res['optimum']['triple']),actual_best_start_vector=res['optimum']['starts'],
             amount_by_which_best_exceeds_better_parent=score(res['optimum']['triple'])-max(map(score,parents)),original_min_cost=floor,geometric_domain_count=str(ways),log2_geometric_count=round(log2(ways),3),
             hard_budget_native_score_Pareto_frontier_count=len(fr),independent_gadget_score_frontier_identical=True,raw_word=res['optimum']['word'],all_geometric_branches=res['geometric_portal_assignments'],affordable_branches=res['affordable_portal_assignments'],
             num_hyperrules_all_portals=res['hyperrules'],own_parser_CPU_seconds=round(seconds,3),independent_DP_CPU_seconds=round(indep,3),
             scope="Designed two complete valid synthetic parents, not warmed solver roots and not ordinary or online score evidence.")
if __name__=='__main__':print(json.dumps({'optimal_whole_type_cover':cover(),'small_native':micro(),'two_parent_n500':big()},indent=2))
