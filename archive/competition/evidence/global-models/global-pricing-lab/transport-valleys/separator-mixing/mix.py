"""Mix three actual fixed-container regions of two supplied original transport charts only."""
from pathlib import Path
import sys,collections,hashlib,itertools,math,json,gzip,statistics,struct,random
here=Path(__file__).resolve().parent;V=here.parent;sp=V/'named-bridges/separator-atlas';sys.path[:0]=[str(sp),str(sp/'true-quotes/central'),str(sp/'true-quotes')];from sepportal import Native,Track,screen,inds,word,sha,MP,terms,belong,truefee,topo;from priced import orig
def aspart(s,t,i,j):
 if t<i:return 0
 if i<s<=t<j:return 1
 if j<s:return 2
 raise AssertionError((s,t,i,j))
def loca(d,w,L,R):
 O=0;c=s=r=0
 for x in w:
  _,o,p,_=d.items[x-1];c+=O*p;O+=o
 z=(([L]if L else[])+list(w)+([R]if R else[]));n=d.n
 for x,y in zip(z,z[1:]):u=(x-1)*n+y-1;s+=d.S[u];r+=d.R[u]
 return c,s,r
def bounds(o,x,y):a,b=(x,y)if o==0 else(y,x);return[(None,a),(a,b),(b,None)]
def cj(d,c,s,r):return 100*s/(d.Q+100000*(d.n-1))*math.exp(-c/d.B-r/500000)
def Wspan(w,i,j):return tuple([w[:i],w[i+1:j],w[j+1:]])
def splice(p,x,y,o):
 a,b=(x,y)if o==0 else(y,x);l,m,r=p;return(*l,a,*m,b,*r)
class InputSide:
 def __init__(self,d,native):
  self.d=d;self.na=native;self.ep=ep=native.ep;self.rev=native.t.rev;self.full=(1<<ep.N)-1;self.rtime=tp=[0]*ep.N;R=topo(ep.parents,[-a[0]for a in ep.e])
  for j,e in enumerate(R):tp[e]=j
  _,self.rt,self.gamma,self.beta=orig(d,native.t);self.lt=lt=[-1]*ep.N
  for a,b in enumerate(self.rt):
   if b>=0:lt[b]=a
  desc=self.desc=[1<<t for t in range(ep.N)]
  for j in range(ep.N-1,-1,-1):
   for e in ep.parents[j]:desc[e]|=desc[j]
 def cone(self,rs,fs):
  a=b=0
  for r in rs:a|=self.ep.anc[r]
  for f in fs:b|=self.desc[f]
  assert a&b==0;return a,b
class Region:
 def __init__(self,d,side,x,y,i,j,stage):
  self.d=d;self.source=side;self.x=x;self.y=y;self.i=i;self.j=j;self.on,self.off=side.cone(*stage);free=side.full^(self.on|self.off);self.words={};self.baseword=w=side.ep.lift(self.on);self.nt=int(side.rev);M=w[i],w[j];assert M==((x,y)if not self.nt else(y,x));self.pieces0=p=Wspan(w,i,j);self.seg=sg=[[]for _ in range(3)];self.E=E=side.ep.e;self.shift=adj=collections.defaultdict(lambda:(0,0));self.sflag=bytearray(side.ep.N)
  for e in inds(self.on):self.sflag[e]=1
  for e in inds(self.off):self.sflag[e]=2
  for e in inds(free):sg[aspart(*E[e][:2],i,j)].append(e)
  self.pval=vb=[[loca(d,p[h],*bounds(o,x,y)[h])for o in (0,1)]for h in range(3)]
  # Insides share C; only the outside marker changes. Accumulate orientation-1 minus orientation-0 boundary receipt.
  n=d.n
  for u,v in ((i-1,i),(i,i+1),(j-1,j),(j,j+1)):
   if u<0 or v>=n or u in(i,j)and v in(i,j):continue
   if u in(i,j):s=v;a,b=(x,y)if u==i else(y,x);ff=lambda p:(d.S[(b-1)*n+p-1]-d.S[(a-1)*n+p-1],d.R[(b-1)*n+p-1]-d.R[(a-1)*n+p-1])
   else:s=u;a,b=(x,y)if v==i else(y,x);ff=lambda p:(d.S[(p-1)*n+b-1]-d.S[(p-1)*n+a-1],d.R[(p-1)*n+b-1]-d.R[(p-1)*n+a-1])
   last=None
   for p,e in side.ep.writes[s]:
    k=ff(p)
    if e>=0 and self.sflag[e]==0:
     m=adj[e];adj[e]=(m[0]+k[0]-last[0],m[1]+k[1]-last[1])
    last=k
  self.traces=[(q,sorted(q,key=side.rtime.__getitem__))for q in sg]
  # A C upper bound over all geometry ideals in this area: exact separable increments, ignore order for this bound.
  self.cupper=[vb[j][0][0]+sum(max(0,E[e][4])for e in q)for j,q in enumerate(sg)]
  self.clower=[vb[j][0][0]+sum(min(0,E[e][4])for e in q)for j,q in enumerate(sg)]
  self.quoted={};self.modelcache={}
 def vals(self,h,j,k):
  # Defer decoding the physically longest order until a representative is actually selected.
  key=h,j,k
  if key in self.words:return self.words[key]
  w=list(self.pieces0[h]);base=(0,self.i+1,self.j+1)[h]
  for e in self.traces[h][j][:k]:
   u,v,a,b,_=self.E[e];u-=base;v-=base;assert (w[u],w[v])==(a,b);w[u],w[v]=b,a
  v=tuple(w);self.words[key]=v;return v
 def recpt(self,h,seq,j):
  d=self.d;side=self.source;gamma=side.gamma;beta=side.beta;lt,rt=side.lt,side.rt;st=self.sflag;tm=side.rtime;Z=[];nt=self.nt
  for e in seq:
   ds,dr=gamma[e]
   for ex,old in ((lt[e],lt[e]),(rt[e],e)):
    if ex>=0 and(st[ex]==1 or(st[ex]==0 and(ex<e if j==0 else tm[ex]<tm[e]))):a,b=beta[old];ds+=a;dr+=b
   a,b=self.shift.get(e,(0,0))
   if nt:Z.append((self.E[e][4],ds-a,dr-b,ds,dr))
   else:Z.append((self.E[e][4],ds,dr,ds+a,dr+b))
  return Z
 def options(self,h,gref,small=False):
  if (h,gref)in self.quoted:return self.quoted[h,gref]
  c,s,r=self.pval[h][0];_,s1,r1=self.pval[h][1];base=(c,s,r,s1,r1);d=self.d;A=d.B*500000;D=gref*d.B;H=500000*gref;pick={};val={};states=[]
  def update(tag,key,hi,st):
   if tag not in val or hi>val[tag]:val[tag]=hi;pick[tag]=(key,st)
  for j,seq in enumerate(self.traces[h]):
   z0=list(base);read=self.recpt(h,seq,j)
   for k in range(len(seq)+1):
    if k:
     z0=[a+b for a,b in zip(z0,read[k-1])]
    c,s,r,s1,r1=z0;st=(c,s,r,s1,r1);key=(j,k)
    if not k:pick['initial']=(key,st)
    if k==len(seq):pick['terminal']=(key,st)
    if small:states.append((key,st))
    update('mincost',key,-c,st)
    for o,(g,u)in enumerate(((s,r),(s1,r1))):
     lin=A*g-D*u;fee=H*c
     update((o,0),key,lin,st);update((o,1),key,lin-fee,st);update((o,4),key,lin-4*fee,st)
  if small:selected=states
  else:selected=list(pick.values())
  groups={}
  for (j,k),st in selected:
   # Different words with exactly equal C and both endpoint (S,R) are interchangeable for *this* domain.
   uid=(j,k)if small else st
   if uid in groups:continue
   groups[uid]=dict(side=self.nt,trace=j,prefix=k,st=st)
  out=list(groups.values());self.quoted[h,gref]=out;return out
def cmp(d,U,T,A,B,x,y,k,gref,small=False,keep_top=True):
 i,j,mid,a,b=k;g0=Region(d,A,x,y,i,j,a);g1=Region(d,B,x,y,i,j,b);side=[g0,g1];n=d.n
 assert [set(z)for z in g0.pieces0]==[set(z)for z in g1.pieces0]
 outside=[]
 for o,s in enumerate(side):
  z=d.judge(word(s.baseword));st=[v[o]for v in s.pval];assert z['valid']and sum(v[1]for v in st)+d.Q==z['quality_milli']and sum(v[2]for v in st)==z['risk_milli'];outside.append(z['cost']-sum(v[0]for v in st))
 assert outside[1]-outside[0]==truefee(d,x,y,mid);opts=[[a for s in side for a in s.options(h,gref,small)]for h in range(3)];best={};ss=collections.Counter();mindebt={};sourcewinner={};bestdemand={}
 masks={};segmentcache={}
 def om(src,obs):
  t=side[src].source.ep;yes=no=0
  for s,u in obs:
   a,b=t.maps.get((s,u),(-2,-2))
   if a==-2:return None
   if a>=0:yes|=t.anc[a]
   if b>=0:no|=1<<b
  return None if yes&no else(yes,no)
 marker={(src,o):om(src,((i,x if o==0 else y),(j,y if o==0 else x)))for src in(0,1)for o in(0,1)}
 def supportpart(src,h,p0):
  k=src,h,p0['side'],p0['trace'],p0['prefix']
  if k not in masks:
   w=side[p0['side']].vals(h,p0['trace'],p0['prefix']);s=(0,i+1,j+1)[h];masks[k]=om(src,enumerate(w,s))
  return masks[k]
 def occurs(src,o,parts):
  m=marker[src,o]
  if m is None:return False
  a,b=m
  for h,p in enumerate(parts):
   v=supportpart(src,h,p)
   if v is None:return False
   a|=v[0];b|=v[1]
   if a&b:return False
  return True
 def upd(key,score,h):
  if key not in best or best[key][0]<score:best[key]=(score,h)
 for o in(0,1):
  B0=d.B-outside[o];jj=1+2*o;feemax=outside[o]+sum(max(g0.cupper[h],g1.cupper[h])for h in range(3));ss['budget_domains_fully_certified']+=int(feemax<=d.B);ix=0
  detailed=small or keep_top
  # For this score every quote is additive once the two explicit real anchors delimit the groups.
  for l,mm,r in itertools.product(*opts):
   st=[l['st'],mm['st'],r['st']];cx=st[0][0]+st[1][0]+st[2][0];ss['quotes']+=1
   if cx>B0:continue
   ct=cx+outside[o];gt=d.Q+st[0][jj]+st[1][jj]+st[2][jj];rt=st[0][jj+1]+st[1][jj+1]+st[2][jj+1];val=cj(d,ct,gt,rt);sids=(l['side'],mm['side'],r['side']);sel=(o,(l,mm,r),(ct,gt,rt));ss['legal_quotes']+=1
   if sids==(o,o,o):upd('native_no_mix',val,sel)
   if len(set(sids))==1:upd('one_source_may_flip',val,sel)
   if len(set(sids))>1:upd('actual_mixed_label',val,sel)
   upd('all',val,sel)
   if detailed:upd(('selector',o,*sids),val,sel)
   if not small and ('outside_both'not in best or val>best['outside_both'][0] or (len(set(sids))==1 and('outside_both_one'not in best or val>best['outside_both_one'][0]))):
    if not occurs(0,o,(l,mm,r))and not occurs(1,o,(l,mm,r)):
     upd('outside_both',val,sel)
     if len(set(sids))==1:upd('outside_both_one',val,sel)
   H=d.B*(500000*gt-gref*rt)-500000*gref*ct
   if o not in bestdemand or H>bestdemand[o][0]:bestdemand[o]=(H,sel)
  for q in range(3):
   # An optimistic coordinatewise upper bound is not itself a physical optimum, just check against observations.
   assert min(z['st'][0]for z in opts[q])>=min(g0.clower[q],g1.clower[q])
 out={};sup={}
 def internal(src,h,W):
  key=src,h,W
  if key in sup:return sup[key]
  s0=side[src];ep=s0.source.ep;yes=s0.on;no=s0.off;start=(0,i+1,j+1)[h]
  for u,a in enumerate(W,start):
   e,f=ep.maps.get((u,a),(-2,-2))
   if e==-2 or e>=0 and ep.anc[e]&no or f>=0 and yes>>f&1:sup[key]=False;return False
   if e>=0:yes|=ep.anc[e]
   if f>=0:no|=1<<f
  sup[key]=not(yes&no);return sup[key]
 for v,(sc,rs)in best.items():
  if v not in('all','native_no_mix','one_source_may_flip','actual_mixed_label','outside_both','outside_both_one')and not small:continue
  o,z,st=rs;wds=[];controls=[]
  for h,s in enumerate(z):
   s0=side[s['side']];W=s0.vals(h,s['trace'],s['prefix']);VS=s['st'];check=loca(d,W,*bounds(o,x,y)[h]);assert check==(VS[0],VS[1+2*o],VS[2+2*o]);wds.append(W);controls.append([s['side'],s['trace'],s['prefix']])
  w=splice(wds,x,y,o);js=d.judge(word(w));assert js['valid']and st==terms(js)and abs(js['score']-sc)<=1e-9
  origins=[[s0 for s0 in(0,1)if internal(s0,h,z)]for h,z in enumerate(wds)];assert all(controls[h][0]in qq for h,qq in enumerate(origins));out[v]=dict(score=sc,orientation=o,control=controls,CGR=st,region_sources_possible=origins,needs_mixed_regions=not(any(all(s0 in v for v in origins)for s0 in(0,1))),sha=sha(word(w)),word=w,member_A=belong(A.ep,w)is not None,member_B=belong(B.ep,w)is not None)
 for v in('native_no_mix','one_source_may_flip','all'):assert v in out
 for v in('outside_both','outside_both_one'):
  if v in out:assert not out[v]['member_A']and not out[v]['member_B']
 assert out['all']['score']+1e-10>=out['one_source_may_flip']['score']>=out['native_no_mix']['score']-1e-10
 premiums=[]
 for o in (0,1):
  jj=1+2*o;Bf=d.B;den=500000*gref*Bf
  def QP(t):
   c=t['st'];return Bf*(500000*c[jj]-gref*c[jj+1])-500000*gref*c[0]
  pts=[[max((t for t in op if t['side']==s),key=QP)for s in (0,1)]for op in opts];diff=[QP(v[0])-QP(v[1])for v in pts];prem=min(sum(max(0,v)for v in diff),sum(max(0,-v)for v in diff));winners=[max(q0,key=QP)for q0 in pts];native=[sum(QP(p0[k])for p0 in pts)for k in (0,1)];ub=sum(QP(q0)for q0 in winners);assert ub-max(native)==prem
  cost=outside[o]+sum(t['st'][0]for t in winners);fullH=ub+500000*d.B*d.Q-500000*gref*outside[o];att=bestdemand[o][0];assert att<=fullH and (cost>d.B or att==fullH)
  full_raw_ub=100*gref/(d.Q+100000*(d.n-1))*math.exp(fullH/den-1);chosenG=d.Q+sum(t['st'][jj]for t in winners);assert full_raw_ub>=max(v[0]for k,v in best.items()if isinstance(k,tuple)and k[1]==o)-1e-8 if keep_top or small else True
  premiums.append(dict(raw_score_upper_all_extreme_words_at_source_tangent=full_raw_ub,unconstrained_winner_quality=chosenG,exact_at_root_straight_tangent=(chosenG==gref and cost<=d.B),native_pair_diff_integer=list(map(str,diff)),mix_unconstrained_log_tangent_premium=prem/den,mix_premium_integer=str(prem),chosen_cost=cost,tangent_cap_loss=(fullH-att)/den,chosen_provenance=[q0['side']for q0 in winners]))
 return dict(premiums=premiums,coords=[x,y,i,j],free_counts=[[len(sg)for sg in so.seg]for so in side],options=[len(x)for x in opts],stats=ss,best=out,outside_cost=outside,abs_fee_upper_by_orientation=[outside[o]+sum(max(g0.cupper[h],g1.cupper[h])for h in range(3))for o in (0,1)]),side
