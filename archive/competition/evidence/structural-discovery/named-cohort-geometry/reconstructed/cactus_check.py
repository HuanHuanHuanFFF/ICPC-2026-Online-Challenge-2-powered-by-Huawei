"""Independent native permutation and 62-gadget checks for type cactus; no online or competitor data."""
from itertools import permutations,product
from random import Random
from collections import Counter,defaultdict
from math import prod
import json, time
from type_cactus import TypeCactus,native_template,no_alternation,interval_peel,cmp_score
from pattern_check import parts,nc_independent

def raw(pi,O,p,q,L0,S,R):
 c=0;cur=L0
 for u in pi:c+=cur*p[u]+O[u]*q[u];cur+=O[u]
 return c,sum(S[u][v] for u,v in zip(pi,pi[1:])),sum(R[u][v] for u,v in zip(pi,pi[1:])
 )
def skyline(a):
 # fully independent of the algorithm's boundary elimination
 d={}
 for c,g,r in a:d[c,g]=min(r,d.get((c,g),r))
 out=set();costs=defaultdict(list)
 for (c,g),r in d.items():costs[c].append((g,r))
 for c,A in costs.items():
  low=None
  for g,r in sorted(A,reverse=True):
   if low is None or r<low:out.add((c,g,r));low=r
 return out
def stats_cactus():
 cnt=Counter()
 for n in range(1,9):
  for w in parts(n):
   if not nc_independent(w):continue
   cnt['noncrossing_set_partitions']+=1;assert no_alternation(w)
   e=[(u,v) for u,v in zip(w,w[1:]) if u!=v]
   for ii,(a,b) in enumerate(e):
    g=defaultdict(list)
    for j,(u,v) in enumerate(e):
     if j!=ii:g[u].append(v);g[v].append(u)
    def paths(x,seen):
     if x==b:return 1
     return sum(paths(y,seen|{y}) for y in g[x] if y not in seen)
    assert paths(a,{a})<=1;cnt['occurrence_edges_checked_for_two_distinct_cycles']+=1
   assert all(len(v)<=2 for t,v in interval_peel(w))
 return dict(cnt)
def micro():
 rng=Random(27192026);stat=Counter()
 for j in range(168):
  n=(4,5,6,7,7,8)[j%6] if j<30 else (4,5,6,7)[j%4]
  while True:
   w=rng.choice(list(parts(n)))
   if 1<=max(w)<=n-2 and nc_independent(w):break
  hid=list(range(n));rng.shuffle(hid);typ={v:w[i] for i,v in enumerate(hid)}
  windows=[(0,n-1)]*n
  for t,u in enumerate(hid):
   if rng.random()<.35:windows[u]=(rng.randrange(t+1),rng.randrange(t,n))
   if j%9==2 and rng.randrange(6)==0:windows[u]=(t,t)
  ed=[(u,v) for i,u in enumerate(hid) for v in hid[i+1:] if rng.random()<.18]
  if j%7==5:
   u,v=rng.sample(range(n),2);ed.append((u,v))
  O=[rng.randrange(5) for _ in hid];p=[rng.randrange(1,6) for _ in hid];q=[rng.randrange(1,5) for _ in hid];L0=3
  S=[[rng.randrange(5)*100 for _ in hid] for _ in hid];R=[[rng.randrange(6)*20 for _ in hid] for _ in hid]
  F=TypeCactus(windows,ed,w,typ,O,p,q,L0,lambda u,v:S[u][v],lambda u,v:R[u][v]);arr=[]
  for pi in permutations(range(n)):
   stat['raw_full_permutations']+=1
   if tuple(typ[v] for v in pi)!=w:continue
   pos=[0]*n
   for k,u in enumerate(pi):pos[u]=k
   if any(not a<=pos[v]<=b for v,(a,b) in enumerate(windows)) or any(pos[u]>=pos[v] for u,v in ed):continue
   arr.append(raw(pi,O,p,q,L0,S,R))
  stat['models']+=1;assert bool(arr)==F.valid
  if not arr:continue
  stat['native_labelled_legal_words']+=len(arr);stat['feasible_models']+=1
  assert prod(map(len,F.states))==len(arr)
  floor=min(a[0] for a in arr);assert F.floor==floor and F.raw(F.separated_fee_witness())[0]==floor
  for choices in product(*(range(len(x)) for x in F.states)):
   fval=F.const+sum(F.local[t][x][0] for t,x in enumerate(choices));pi=F.reconstruct(choices)
   assert F.raw(pi)[0]==fval;stat['arbitrary_heterogeneous_fee_factorizations']+=1
  Q=1234
  for cap in set((floor,max(t[0] for t in arr),floor+rng.randrange(9))):
   filtered=[t for t in arr if t[0]<=cap];ref=skyline(filtered);best=filtered[0]
   for z in filtered[1:]:
    if cmp_score(z,best,Q,cap)>0:best=z
   result=F.solve(cap,Q);assert result and set(result['root_frontier'])==ref and cmp_score(result['triple'],best,Q,cap)==0
   stat['whole_native_nonlinear_frontiers_and_hard_cap_optima']+=1
 return dict(stat)
def cross_fee():
 O=[0,0,1,0];p=[1,1,1,2];q=[1]*4;Z=[[0]*4 for _ in range(4)]
 words=((0,1,2,3),(0,3,2,1),(2,1,0,3),(2,3,0,1))
 costs=[raw(pi,O,p,q,1,Z,Z)[0] for pi in words]
 mixed=costs[0]+costs[3]-costs[1]-costs[2];assert mixed
 return {'type_word':'XYXY','native_full_pair_fees':costs,'mixed_difference':mixed}
def fixture():
 rng=Random(97531219);n=500;c=496
 seq=[];types={}
 for b in range(62):seq.extend([4*b+t for t in (0,1,2,2,1,3,3,0)])
 types=dict(enumerate(seq));words=((496,497),(498,499));starts=(137,385)
 templ,V=native_template(n,words,starts,types,seq)
 Eiter=iter(range(c));pi0=tuple(t[1] if t[0]=='M' else next(Eiter) for t in templ)
 pp={v:i for i,v in enumerate(pi0)};occ=defaultdict(list)
 for i,t in enumerate(templ):occ[t].append(i)
 # Dates are true native physical windows; most binary choices remain free in the restricted template.
 w=[(min(occ[V[u]]),max(occ[V[u]])) if u<c else (0,n-1) for u in range(n)]
 ed=[]
 for b in range(62):
  a=8*b
  if b%3==0:ed.append((a+1,a+2))
  if b%5==0:ed.append((a+5,a+6))
  if b+1<62:ed.extend(((a+1,a+9),(a+6,a+13)))
 O=[rng.randrange(4) for _ in range(n)];p=[rng.randrange(1,5) for _ in range(n)];q=[rng.randrange(1,5) for _ in range(n)];L0=7
 S=[[1000*rng.randrange(4) for _ in range(n)] for _ in range(n)];R=[[125*rng.randrange(9) for _ in range(n)] for _ in range(n)]
 return n,c,seq,types,words,starts,templ,V,pi0,w,ed,O,p,q,L0,S,R

def gadget_ref(data,cap):
 n,c,seq,types,words,starts,templ,V,pi0,w,ed,O,p,q,L0,S,R=data
 groups=[[] for _ in range(62)];k=0
 for u in pi0:
  i=min(61,k//8);groups[i].append(u)
  if u<c:k+=1
 assert list(sum(groups,[]))==list(pi0)
 blocks=[];C0=L0*sum(p)+sum(o*z for o,z in zip(O,q));prev=0;start=0;ids={}
 for h,es in enumerate(groups):
  for v in es:ids[v]=h
 for h,es in enumerate(groups):
  blockO=sum(O[u] for u in es);blockP=sum(p[u] for u in es);C0+=prev*blockP;prev+=blockO
  opts=[]
  for flips in product((0,1),repeat=4):
   a=8*h;seg=es[:]
   for sw,(u,v) in zip(flips,((a,a+7),(a+1,a+4),(a+2,a+3),(a+5,a+6))):
    if sw:t=seg.index(u);z=seg.index(v);seg[t],seg[z]=seg[z],seg[t]
   where={u:start+i for i,u in enumerate(seg)}
   if any(not w[u][0]<=where[u]<=w[u][1] for u in es) or any(where[u]>=where[v] for u,v in ed if ids[u]==ids[v]==h):continue
   c1=0;po=0
   for u in seg:c1+=po*p[u];po+=O[u]
   gg=sum(S[a][b] for a,b in zip(seg,seg[1:]));rr=sum(R[a][b] for a,b in zip(seg,seg[1:]))
   opts.append((seg[0],seg[-1],c1,gg,rr))
  sm=min(x[2] for x in opts);C0+=sm;blocks.append([(a,b,y-sm,g,r) for a,b,y,g,r in opts]);start+=len(es)
 assert all(ids[u]<=ids[v] for u,v in ed);D=cap-C0
 P={(None,0,0):0}
 for opts in blocks:
  N={}
  for (last,d,g),r in P.items():
   for a,b,c,y,z in opts:
    dd=d+c
    if dd>D:continue
    gg=g+y+(S[last][a] if last is not None else 0);rr=r+z+(R[last][a] if last is not None else 0)
    key=(b,dd,gg)
    if key not in N or rr<N[key]:N[key]=rr
  per=defaultdict(list)
  for (b,d,g),r in N.items():per[b,d].append((g,r))
  P={}
  for (b,d),ls in per.items():
   mr=None
   for g,r in sorted(ls,reverse=True):
    if mr is None or r<mr:P[b,d,g]=r;mr=r
 return C0,skyline([(C0+d,g,r) for (b,d,g),r in P.items()])

def full():
 data=fixture();n,c,seq,types,words,starts,templ,V,pi0,w,ed,O,p,q,L0,S,R=data
 F=TypeCactus(w,ed,templ,V,O,p,q,L0,lambda u,v:S[u][v],lambda u,v:R[u][v]);assert F.valid and F.separated_fee_witness();B=F.floor+5;Q=200000
 res=[]
 for cap in (F.floor,B,B+5):
  t=time.process_time();par=F.solve(cap,Q,Bnorm=B);elapsed=time.process_time()-t
  t=time.process_time();fl,fr=gadget_ref(data,cap);refsec=time.process_time()-t
  assert fl==F.floor and fr==set(par['root_frontier'])
  res.append({'hard_feasibility_cap':cap,'same_scoring_denominator_B':B,'actual_winner_C_Gm_Rm':par['triple'],'maximum_quality_C_Gm_Rm':par['max_quality_triple'],'exact_nondominated_per_fee_frontier_size':len(fr),
  'whole_separate_gadget_DP_frontier':True,'peak_labels_in_one_boundary':par['peak_labels'],'reference_python_cactus_CPU_seconds':round(elapsed,4),'independent_gadget_CPU_seconds':round(refsec,4),'raw_word':par['word'] if cap==B else None})
 return {'n':n,'fixed_two_word_starts':starts,'heterogeneous_distinct_O_p':len(set(zip(O,p))),'external_classes':248,'actual_native_DAG_edges':len(ed),
  'class_configurations_in_native_event':str(prod(map(len,F.states))),'unary_original_fee_minimum':F.floor,'original_hard_cap_B':B,'Qm':Q,'cross_type_seam_factors':len(F.pair),'true_width':max(len(nb) for _,nb in F.order),'runs':res}
if __name__=='__main__':print(json.dumps({'micro':micro(),'structural':stats_cactus(),'four_task_obstruction':cross_fee(),'bounded_n500':full()},indent=2))
