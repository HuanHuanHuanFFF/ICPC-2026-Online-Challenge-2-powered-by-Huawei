"""Brute native moving-clock checks and an independent 60-gadget n500 verifier.
The all-earliest/all-latest comparison is fixed ahead of generating this fixture."""
from collections import Counter,defaultdict
from itertools import permutations,product
from random import Random
from math import prod,log2
import json,time
from cactus_check import raw,skyline
from pattern_check import parts,nc_independent
from type_cactus import cmp_score
from moving_cactus import MovingNoncross
def micro():
 rng=Random(13201912);st=Counter()
 for j in range(150):
  n=(5,6,7,8)[j%4] if j<28 else (4,5,6,7,7)[j%5]
  hi=list(range(n));rng.shuffle(hi)
  selected={i for i in range(n) if rng.random()<.39};W=[]
  for i,u in enumerate(hi):
   if i not in selected:continue
   if i and i-1 in selected and rng.random()<.55:W[-1].append(u)
   else:W.append([u])
  E=[u for i,u in enumerate(hi) if i not in selected];c=len(E)
  while True:
   seq=rng.choice(list(parts(c)))
   if nc_independent(seq):break
  typ=dict(zip(E,seq));w=[(0,n-1)]*n
  for i,u in enumerate(hi):
   if rng.random()<.5:w[u]=(rng.randrange(i+1),rng.randrange(i,n))
  e=[(u,v) for i,u in enumerate(hi) for v in hi[i+1:] if rng.random()<.19]
  if j%8==2:e.append(tuple(rng.sample(range(n),2)))
  rb={}
  if j%3==1:
   for i,u in enumerate(E):
    if rng.randrange(4)==0:rb[u]=(rng.randrange(i+1),rng.randrange(i,c))
  O=[rng.randrange(6) for _ in hi];p=[1+rng.randrange(4) for _ in hi];q=[1+rng.randrange(4) for _ in hi]
  S=[[rng.randrange(5)*250 for _ in hi] for _ in hi];R=[[rng.randrange(9)*100 for _ in hi] for _ in hi];L0=2
  F=MovingNoncross(w,e,W,typ,seq,O,p,q,L0,lambda a,b:S[a][b],lambda a,b:R[a][b],rb)
  opts=[];clocks=set();per=defaultdict(list)
  for pi in permutations(range(n)):
   st['raw_native_permutations']+=1
   pos={u:i for i,u in enumerate(pi)}
   if any(not a<=pos[v]<=b for v,(a,b) in enumerate(w)) or any(pos[u]>=pos[v] for u,v in e):continue
   x=tuple(pos[b[0]] for b in W)
   if any(t+len(b)>s for t,s,b in zip(x,x[1:],W)) or any(tuple(pi[t:t+len(b)])!=tuple(b) for t,b in zip(x,W)):continue
   out=[u for u in pi if u in typ]
   if tuple(typ[u] for u in out)!=seq or any(not a<=out.index(v)<=b for v,(a,b) in rb.items()):continue
   t=raw(pi,O,p,q,L0,S,R);clocks.add(x);opts.append(t);per[x].append(t)
  st['models']+=1;assert F.valid==bool(opts),(j,W,seq,typ,e)
  if not opts:continue
  st['feasible_models']+=1;st['actual_complete_event_permutations']+=len(opts);st['physical_clock_vectors']+=len(clocks)
  if len(clocks)>1 and any(len(z)>1 for z in per.values()):st['events_with_both_clock_and_label_freedom']+=1
  mn=min(z[0] for z in opts);assert F.floor==mn and F.original(F.minimum_witness())[0][0]==mn
  for cap in set((mn,mn+rng.randrange(1,7),max(z[0] for z in opts))):
   v=F.solve(cap,1450);filtered=[z for z in opts if z[0]<=cap];ex=skyline(filtered);assert set(v['root_frontier'])==ex,(j,cap,v['root_frontier'],ex)
   assert all(cmp_score(v['triple'],z,1450,cap)>=0 for z in filtered);st['full_nonlinear_budget_frontiers']+=1
 return dict(st)
def fixture():
 rng=Random(543031219);n=500;ng=60;ext=480
 seq=tuple(4*h+t for h in range(ng) for t in (0,1,2,2,1,3,3,0));typ=dict(enumerate(seq))
 special={1+6*j:j for j in range(10)};blocks=[(480+2*j,481+2*j) for j in range(10)];dates=[None]*n;arcs=[];offset=[];labels={}
 prior=0
 for h in range(ng):
  a=h*8;start=a+2*prior;offset.append(start);ww=blocks[special[h]] if h in special else ()
  for u in range(a,a+8):dates[u]=(start,start+7+len(ww));labels[u]=h
  if ww:
   for j,v in enumerate(ww):dates[v]=(start+2+j,start+5+j);labels[v]=h
   # At first three physical starts, the named predecessor must take the early B slot;
   # at the fourth, either B identity order is possible.
   arcs.append((a+1,ww[0]))
   if h%4==1:arcs.append((ww[1],a+7))
   prior+=1
  if h%3==0:arcs.append((a+1,a+2))
  if h%5==0:arcs.append((a+5,a+6))
  if h+1<ng:arcs.extend(((a+1,a+9),(a+6,a+13)))
 O=[rng.randrange(4) for _ in range(n)];p=[rng.randrange(1,5) for _ in range(n)];q=[rng.randrange(1,5) for _ in range(n)];L0=5
 S=[[1000*rng.randrange(4) for _ in range(n)] for _ in range(n)];R=[[125*rng.randrange(9) for _ in range(n)] for _ in range(n)]
 return (n,ng,seq,typ,special,blocks,dates,arcs,offset,labels,O,p,q,L0,S,R)
def gadget_tables(data,clock=None):
 n,ng,seq,typ,special,blocks,dates,arcs,offset,labels,O,p,q,L0,S,R=data
 assert all(labels[u]<=labels[v] for u,v in arcs)
 fixed=L0*sum(p)+sum(aa*bb for aa,bb in zip(O,q));acc=0;opts=[];ways=[];clocks=[]
 for h in range(ng):
  a=8*h;ww=blocks[special[h]] if h in special else ();members=list(range(a,a+8))+list(ww);base=offset[h]
  fixed+=acc*sum(p[v] for v in members);acc+=sum(O[v] for v in members);rawopts=[];positions=set()
  for flips in product((0,1),repeat=4):
   b=list(range(a,a+8))
   for val,(i,j) in zip(flips,((0,7),(1,4),(2,3),(5,6))):
    if val:b[i],b[j]=b[j],b[i]
   for site in ((clock,) if clock is not None and ww else range(2,6) if ww else (0,)):
    seg=b[:site]+list(ww)+b[site:];loc={v:i+base for i,v in enumerate(seg)}
    if any(not dates[v][0]<=loc[v]<=dates[v][1] for v in seg) or any(loc[u]>=loc[v] for u,v in arcs if labels[u]==labels[v]==h):continue
    positions.add(site);c=0;pre=0
    for v in seg:c+=pre*p[v];pre+=O[v]
    g=sum(S[u][v] for u,v in zip(seg,seg[1:]));r=sum(R[u][v] for u,v in zip(seg,seg[1:]))
    rawopts.append((seg[0],seg[-1],c,g,r))
  ways.append(len(rawopts));clocks.append(len(positions));mn=min(z[2] for z in rawopts);fixed+=mn
  opts.append([(u,v,c-mn,g,r) for u,v,c,g,r in rawopts])
 return fixed,opts,prod(ways),prod(clocks)
def separate_dp(sets,S,R,slack):
 if slack<0:return set()
 P={(None,0,0):0}
 for opts in sets:
  N={}
  for (l,d,g),r in P.items():
   for a,b,c,y,z in opts:
    dd=d+c
    if dd>slack:continue
    gg=g+y+(S[l][a] if l is not None else 0);rr=r+z+(R[l][a] if l is not None else 0)
    key=(b,dd,gg)
    if key not in N or rr<N[key]:N[key]=rr
  group=defaultdict(list)
  for (v,d,g),r in N.items():group[v,d].append((g,r))
  P={}
  for (v,d),arr in group.items():
   rmin=None
   for g,r in sorted(arr,reverse=True):
    if rmin is None or r<rmin:P[v,d,g]=r;rmin=r
 return skyline([(d,g,r) for (v,d,g),r in P.items()])
def big():
 data=fixture();n,ng,seq,typ,special,W,dates,arcs,offset,labels,O,p,q,L0,S,R=data
 tic=time.process_time();F=MovingNoncross(dates,arcs,W,typ,seq,O,p,q,L0,lambda a,b:S[a][b],lambda a,b:R[a][b]);build=time.process_time()-tic
 floor,T,ways,clocks=gadget_tables(data);assert F.valid and F.floor==floor and F.minimum_witness()
 assert clocks==4**10;B=floor+5;Q=200000;runs=[]
 for cap in (floor,B,B+5):
  tic=time.process_time();result=F.solve(cap,Q,Bnorm=B);cpu=time.process_time()-tic
  tic=time.process_time();ref={(floor+d,g,r) for d,g,r in separate_dp(T,S,R,cap-floor)};recpu=time.process_time()-tic
  assert ref==set(result['root_frontier'])
  runs.append(dict(cap=cap,objective_B=B,actual=result['triple'],starts=result['starts'],root_frontier_size=len(ref),
                   active_nodes=result['paid_nodes'],active_rules=result['paid_rules'],peak_interface_frontier=result['peak_labels'],
                   cpu_seconds_python=round(cpu,4),cpu_seconds_independent=round(recpu,4),native_word=result['word'] if cap==B else None))
 fixedclocks={}
 for nm,h in [('earliest',2),('latest',5)]:
  fm,opts,_,_=gadget_tables(data,h);rawref=separate_dp(opts,S,R,B-fm);best=None
  for d,g,r in rawref:
   z=(fm+d,g,r)
   if best is None or cmp_score(z,best,Q,B)>0:best=z
  fixedclocks[nm]={'minimum_possible_fee':fm,'true_optimum_at_original_B':best}
 return dict(n=n,ordered_named_blocks=[len(b) for b in W],native_edges=len(arcs),noncrossing_exterior_types=len(set(seq)),native_legal_clock_tuples=clocks,
             all_complete_native_event_permutations=str(ways),log2_domain=round(log2(ways),3),original_min_fee=floor,original_B=B,Qm=Q,compiled_hypernodes=len(F.rules),compiled_hyperrules=F.nrules,
             compile_cpu_seconds_python=round(build,4),runs=runs,predeclared_all_early_all_late_clock_controls=fixedclocks,scope="purpose-built 500-task model; conditional typed domain, not ordinary quality or runtime evidence")
if __name__=='__main__':print(json.dumps({'micro':micro(),'moving_n500':big()},indent=2))
