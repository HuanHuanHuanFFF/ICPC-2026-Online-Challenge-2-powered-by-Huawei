# CHECKS 03 | source-preserving private CF2291A research record


## verify_T555_T556_fixed_coarse_rings.py

<!-- EXACT_SOURCE {"name":"verify_T555_T556_fixed_coarse_rings.py","bytes":6606,"sha256":"236dad49db69b70bf5c0d905f19f1f54fe8317a0a720d0e10db5461bfefe39d5"} -->
~~~~python
"""Only two pre-registered historical R/T105 coarse cells: audit all direct coordinate neighbors
of their four already-known words, without running a solver or handling general contest inputs."""
import sys,json,math,collections,itertools,csv
from fractions import Fraction as F
from functools import cmp_to_key
from verify_T541_true_scores import other,sign_bounds
from verify_T537_sibling_components import evaluate
def one(k,n,tag,raw,hints,wins):
 t=next(r for r in raw if r['case']==f'dev3-{k}{n}'and r['tag']==tag);b=next(r for r in hints if r['case']==t['case']and r['key']==tag);wr=next(r for r in wins if r['case']==t['case']and r['key']==tag);z=other(k,n);B=z[2];root=t['root'];assert root==b['root'] and z[-1]==t['input']==b['sha']==wr['input_sha']
 P=t['target'];H=list(map(int,wr['order'].split()));ring=[0]+root+[0]
 def extract(w):
  s=dict(zip([0]+w,w+[0]));return tuple(i for i in range(n+1)if s[ring[i]]!=ring[i+1])
 def spell(v):
  p=[root[i:j]for i,j in zip([0]+list(v),list(v)+[n])];return [a for j in b['order']for a in p[j]]
 pc,hc=extract(P),extract(H);assert spell(pc)==P and spell(hc)==H and sum(a!=b for a,b in zip(pc,hc))==2
 y={pc:evaluate(z,P),hc:evaluate(z,H)}
 def comp(a,b):
  ca,ta,ea=y[a][:3];cb,tb,eb=y[b][:3];lo,hi=sign_bounds(ta,ea,ca,tb,eb,cb,B,3)
  if hi<0:return -1
  if lo>0:return 1
  assert ta==tb and 500000*ca+B*ea==500000*cb+B*eb
  return 0
 full=math.prod(math.comb(min(4,n+1-4*g),m)for g,m in collections.Counter(b['bins']).items())
 print(k,'full hint words before windows/DAG/fee',full,'log2',math.log2(full))
 def hood(center,label):
  v=center; f=y[v];S=set();rej=collections.Counter()
  for box in sorted(set(b['bins'])):
   ranks=[i for i,s in enumerate(v) if s//4==box]
   for us in itertools.combinations(range(4*box,min(4*box+4,n+1)),len(ranks)):
    if tuple(v[j]for j in ranks)==us:continue
    first,last=ranks[0],ranks[-1];p=v[:first]+us+v[last+1:];w=spell(p);assert len(w)==len(set(w))==n and extract(w)==p and b['bins']==[x//4 for x in p]
    a=evaluate(z,w);assert p not in S;S.add(p);y[p]=a;rej[tuple(int(q>0)for q in a[3:6])]+=1
  legal={u for u in S if y[u][3:6]==(0,0,0)};lv=sorted(legal,key=cmp_to_key(comp),reverse=True);rr=lv[0]
  def chg(p,q):return [(j,x,y)for j,(x,y)in enumerate(zip(p,q))if x!=y]
  print(label,'neighbors',len(S),'rejection tuple(D,W,C)',dict(rej),'better',sum(comp(a,v)>0 for a in legal),'tied',sum(comp(a,v)==0 for a in legal),'best 5',[(chg(v,s),round(y[s][-1],10),round(f[-1]-y[s][-1],10))for s in lv[:5]])
  if label in ('P','H'):
   single={u for u in S if sum(x!=v0 for x,v0 in zip(u,v))==1};sol=single&legal
   print('single-fine entries',label,len(single),len(sol))
   assert (len(S),len(legal),len(single),len(sol))==({'P':(224,138,156,106),'H':(224,138,157,106)}[label] if k=='cluster'else {'P':(210,93,131,68),'H':(210,93,129,66)}[label])
   assert all(comp(u,v)<0 for u in legal)
  return S,legal,lv
 pr,pl,pp=hood(pc,'P');hr,hl,hh=hood(hc,'H');joint=pl&hl;both=sorted(joint,key=cmp_to_key(comp),reverse=True);print('common',len(joint),[(round(y[v][-1],10),round(y[pc][-1]-y[v][-1],10))for v in both])
 vL=min([pp[0],hh[0]],key=cmp_to_key(comp));vU=both[0];floor=y[pc][-1]-y[vL][-1];upper=y[pc][-1]-y[vU][-1];print('global all-hint barriers',floor,upper,'scores',y[pc][-1],y[hc][-1],y[vL][-1],y[vU][-1])

 for center,first,label in [(pc,pp[0],'P'),(hc,hh[0],'H')]:
  x,y1,y2=hood(first,label+' nearest');known={center,first};oldleg=(pl if label=='P'else hl);guard=max((y1|oldleg)-known,key=cmp_to_key(comp));chg=lambda a,b:[(j,x,z)for j,(x,z)in enumerate(zip(a,b))if x!=z];assert len([j for j,(a,b)in enumerate(zip(center,first))if a!=b])==1
  di=[(j,a,b)for j,(a,b) in enumerate(zip(center,guard))if a!=b];assert di==([(89,364,366)]if k=='cluster'else[(3,34,35)])
  print('two-vertex boundary',label,chg(center,guard),y[guard][-1],y[pc][-1]-y[guard][-1],'from first?',guard in y1,'initial second?',guard in oldleg)

 opt={}
 for gi in sorted(set(b['bins'])):
  ids=[i for i,u in enumerate(pc)if u//4==gi];start=ids[0];end=ids[-1]+1
  vals=[u for u in itertools.combinations(range(gi*4,min(n+1,gi*4+4)),len(ids))if tuple(pc[start:end])!=u];opt[gi]=(start,end,vals)
 adjacent=[];stats=collections.Counter()
 for gi,(sa,ea,va)in opt.items():
  if gi+1 not in opt:continue
  sb,eb,vb=opt[gi+1];assert ea==sb
  for u,vv in itertools.product(va,vb):
   co=pc[:sa]+u+vv+pc[eb:];W=spell(co);assert extract(W)==co and b['bins']==[v//4 for v in co];yy=evaluate(z,W);y[co]=yy;stats[tuple(int(u>0)for u in yy[3:6])]+=1
   if yy[3:6]==(0,0,0):adjacent.append(co)
 all2=sorted(set(adjacent)|pl,key=cmp_to_key(comp),reverse=True);print('contiguous expanded:',k,stats,'two actual adjacent boxes',len(adjacent),'total distinct all',len(all2),'better',sum(comp(u,pc)>0 for u in all2),'tied',sum(comp(u,pc)==0 for u in all2),'top',[(round(y[u][-1],12),[(j,a,b) for j,(a,b)in enumerate(zip(pc,u)) if a!=b])for u in all2[:4]])

 tri=[];stats3=collections.Counter();c3=collections.Counter();diffspan={}
 for gi,(sa,ea,va) in opt.items():
  if gi+2 not in opt:continue
  sc,ec,vc=opt[gi+2];mid=[pc[ea:sc]]+(opt[gi+1][2] if gi+1 in opt else [])
  for u,vm,vv in itertools.product(va,mid,vc):
   co=pc[:sa]+u+vm+vv+pc[ec:];W=spell(co);assert extract(W)==co;d=set(co)^set(pc);diffspan[co]=max(d)-min(d)+1
   yy=evaluate(z,W);y[co]=yy;bad=tuple(int(u>0)for u in yy[3:6]);stats3[bad]+=1;c3[1+(vm!=pc[ea:sc])]+=1
   if yy[3:6]==(0,0,0):tri.append(co)
 all3=sorted(set(all2)|set(tri),key=cmp_to_key(comp),reverse=True);good=[u for u in all3 if comp(u,pc)>0];ties=[u for u in all3 if comp(u,pc)==0]
 print('all three bins',k,'raw categories separated two / all three',dict(c3),'structure',dict(stats3),'legal total',len(all3),'strict wins',len(good),'ties',len(ties),'best H?',all3[0]==hc,'second',round(y[all3[1]][-1],10),'win details',[(y[u][-1],[(j,x,a)for j,(x,a) in enumerate(zip(pc,u))if x!=a],diffspan.get(u))for u in good]);assert (len(pl),sum(stats.values()),len(adjacent),sum(stats3.values()),len(tri),len(all3),len(good),len(ties))==((138,604,249,1984,802,1189,1,0)if k=='cluster'else(93,450,118,1640,295,506,1,0))
 assert good==[hc] and diffspan[hc]==(10 if k=='cluster'else 11)
 print('narrowest diffs',k,[(a,sum(1 for c in good if diffspan[c]<=a))for a in range(6,13)])
if __name__=='__main__':
 with open(sys.argv[1],encoding='utf-8-sig')as f:A=[json.loads(r)for r in f if r.strip()]
 with open(sys.argv[2],encoding='utf-8-sig')as f:B=[json.loads(r)for r in f if r.strip()]
 with open(sys.argv[3],encoding='utf-8-sig')as f:C=list(csv.DictReader(f))
 one('cluster',470,'T43_2',A,B,C);one('blocky',480,'T43_8',A,B,C)

~~~~
<!-- END_EXACT_SOURCE -->

## verify_T557_actual_reciprocal_pairs.py

<!-- EXACT_SOURCE {"name":"verify_T557_actual_reciprocal_pairs.py","bytes":4222,"sha256":"458e2e0ec699e5b630cb6ea72be06273eed84594887ed7f9ca58a72d325288b6"} -->
~~~~python
"""Two already observed positive historical R/T105 coarse cells: audit their pre-existing reciprocal contacts
of their four already-known words, without running a solver or handling general contest inputs."""
import sys,json,math,collections,itertools,csv
from fractions import Fraction as F
from functools import cmp_to_key
from verify_T541_true_scores import other,sign_bounds
from verify_T537_sibling_components import evaluate
def one(k,n,tag,raw,hints,wins):
 t=next(r for r in raw if r['case']==f'dev3-{k}{n}'and r['tag']==tag);b=next(r for r in hints if r['case']==t['case']and r['key']==tag);wr=next(r for r in wins if r['case']==t['case']and r['key']==tag);z=other(k,n);B=z[2];root=t['root'];assert root==b['root'] and z[-1]==t['input']==b['sha']==wr['input_sha']
 P=t['target'];H=list(map(int,wr['order'].split()));ring=[0]+root+[0]
 def extract(w):
  s=dict(zip([0]+w,w+[0]));return tuple(i for i in range(n+1)if s[ring[i]]!=ring[i+1])
 def spell(v):
  p=[root[i:j]for i,j in zip([0]+list(v),list(v)+[n])];return [a for j in b['order']for a in p[j]]
 pc,hc=extract(P),extract(H);assert spell(pc)==P and spell(hc)==H and sum(a!=b for a,b in zip(pc,hc))==2
 y={pc:evaluate(z,P),hc:evaluate(z,H)}
 def comp(a,b):
  ca,ta,ea=y[a][:3];cb,tb,eb=y[b][:3];lo,hi=sign_bounds(ta,ea,ca,tb,eb,cb,B,3)
  if hi<0:return -1
  if lo>0:return 1
  assert ta==tb and 500000*ca+B*ea==500000*cb+B*eb
  return 0
 full=math.prod(math.comb(min(4,n+1-4*g),m)for g,m in collections.Counter(b['bins']).items())
 print(k,'full hint words before windows/DAG/fee',full,'log2',math.log2(full))
 rp=dict(zip(ring,ring[1:]));hP=dict(zip([0]+P,P+[0]));iv={v:u for u,v in rp.items()};rank={ring[v]:i for i,v in enumerate(pc)};f=[rank[iv[hP[ring[v]]]]for v in pc];cycles=[(i,j)for i,j in enumerate(f)if i<j and f[j]==i];Dset=tuple(i for i,(a,v)in enumerate(zip(pc,hc))if a!=v);assert Dset in cycles
 def choices(i,j):
  a0=pc[i];return [v for v in range((a0//4)*4,min(n+1,(a0//4)*4+4))if all(((k<i and q<v)or(k>i and q>v))for k,q in enumerate(pc)if k not in(i,j))]
 rec=[];seenwo=set();pos=[];truth=y[pc];allrect=0;nonsep=0
 for i,j in cycles:
  A=choices(i,j);D=choices(j,i);zsub={}
  for u,v in itertools.product(A,D):
   if u>=v:continue
   cu=list(pc);cu[i],cu[j]=u,v;cu=tuple(cu);W=spell(cu);assert extract(W)==cu
   q=evaluate(z,W);y[cu]=q;zsub[u,v]=(cu,q)
   if cu!=pc:
    assert cu not in seenwo;seenwo.add(cu)
  cnt=0;sh=0
  for u1,u2 in itertools.combinations(A,2):
   for v1,v2 in itertools.combinations(D,2):
    if any((u,v)not in zsub for u,v in itertools.product((u1,u2),(v1,v2))):continue
    q00,q01,q10,q11=[zsub[u,v][1]for u,v in [(u1,v1),(u1,v2),(u2,v1),(u2,v2)]]
    assert q11[0]-q10[0]-q01[0]+q00[0]==0;cnt+=1
    if any(q11[c]-q10[c]-q01[c]+q00[c]for c in (1,2)):sh+=1
  allrect+=cnt;nonsep+=sh;leg=[co for co,q in zsub.values()if q[3:6]==(0,0,0)and co!=pc]
  g=[co for co in leg if comp(co,pc)>0];eq=[co for co in leg if comp(co,pc)==0];pos+=g
  print('reciprocal',k,i,j,len(A),len(D),len(zsub)-1,len(leg),len(g),len(eq),cnt,sh)
  rec.extend(leg)
 assert (len(cycles),len(seenwo),len(rec),allrect,nonsep)==((5,21,21,12,12) if k=='cluster'else(7,31,19,54,54)) and pos==[hc] and len(set(rec))==len(rec) and not any(comp(u,pc)==0 for u in rec)
 print('aggregate',k,len(cycles),len(seenwo),len(rec),len(pos),pos==[hc],'all rect',allrect,nonsep)
 def pure(a,b):
  ca,ta,ea=y[a][:3];cb,tb,eb=y[b][:3];lo,hi=sign_bounds(ta,ea,0,tb,eb,0,1,3);return (lo>0)-(hi<0)
 optim=sorted([pc]+rec,key=cmp_to_key(pure),reverse=True);cheap=sorted([pc]+rec,key=lambda u:y[u][0]);assert (optim.index(pc)+1,optim.index(hc)+1,cheap.index(pc)+1,cheap.index(hc)+1)==((1,2,11,1)if k=='cluster'else(2,1,4,18));print('old,new ranks pure/cheap',k,(optim.index(pc)+1,optim.index(hc)+1),(cheap.index(pc)+1,cheap.index(hc)+1),'actual best at other metric',round(y[optim[0]][-1],10),round(y[cheap[0]][-1],10))
if __name__=='__main__':
 with open(sys.argv[1],encoding='utf-8-sig')as f:A=[json.loads(r)for r in f if r.strip()]
 with open(sys.argv[2],encoding='utf-8-sig')as f:B=[json.loads(r)for r in f if r.strip()]
 with open(sys.argv[3],encoding='utf-8-sig')as f:C=list(csv.DictReader(f))
 one('cluster',470,'T43_2',A,B,C);one('blocky',480,'T43_8',A,B,C)

~~~~
<!-- END_EXACT_SOURCE -->

## verify_T558_twelve_reciprocal_controls.py

<!-- EXACT_SOURCE {"name":"verify_T558_twelve_reciprocal_controls.py","bytes":1966,"sha256":"59bc473e515f73ae810bc2c4876ab9784716df48b411af0bf3ae70ee4c077137"} -->
~~~~python
"""Finite representation audit of the 12 old R/T59 strong records. No numerical solver."""
import csv,json,sys,itertools,collections
def run(records,hints,rows):
 h={(r['case'],r['key']):r for r in hints};ev={(r['case'],r['key']):r for r in rows if r['group']=='strong'};assert len(h)==len(ev)==len(records)==12
 summary=[]
 for z in records:
  name,key=z['case'],z['tag'];q=h[name,key];e=ev[name,key];P=z['target'];r=z['root'];assert r==q['root'] and z['input']==q['sha']
  full=[0]+r;new=[0]+P;orig=dict(zip(full,full[1:]+[0]));succ=dict(zip(new,new[1:]+[0]));iv={b:a for a,b in orig.items()};n=len(r)
  cu=[i for i,u in enumerate(full)if succ[u]!=orig[u]];rank={full[u]:i for i,u in enumerate(cu)};f=[rank[iv[succ[full[u]]]]for u in cu];assert [i//4 for i in cu]==q['bins']and sorted(f)==list(range(len(f)))
  c=[(i,j)for i,j in enumerate(f)if i<j and f[j]==i];live=total=tw=0
  for i,j in c:
   def opted(k):return [s for s in range((cu[k]//4)*4,min(n+1,(cu[k]//4)*4+4))if all(k1 in(i,j)or (x<s if k1<k else x>s)for k1,x in enumerate(cu))]
   a=[(u,v)for u,v in itertools.product(opted(i),opted(j))if u<v];changed=sum(u!=cu[i]and v!=cu[j]for u,v in a);total+=len(a)-1;tw+=changed;live+=int(changed>0)
  assert e['proved']=='1';strict=float(e['score'])>float(e['target'])+1e-9;assert strict==(e['same']=='0')
  summary.append((name,key,len(c),live,total,tw,strict));print(*summary[-1])
 assert sum(y[3]>0 for y in summary)==5 and sum(y[2]==0 for y in summary)==6 and sum(y[4]for y in summary)==85 and sum(y[5]for y in summary)==32 and sum(y[6]for y in summary)==2
 assert {(a,b)for a,b,c,d,e,f,g in summary if g}=={('dev3-cluster470','T43_2'),('dev3-blocky480','T43_8')}
if __name__=='__main__':
 with open(sys.argv[1],encoding='utf-8-sig')as f:A=[json.loads(x)for x in f if x.strip()]
 with open(sys.argv[2],encoding='utf-8-sig')as f:B=[json.loads(x)for x in f if x.strip()]
 with open(sys.argv[3],encoding='utf-8-sig')as f:C=list(csv.DictReader(f))
 run(A,B,C)

~~~~
<!-- END_EXACT_SOURCE -->

## verify_T559_same_graph_backgrounds.py

<!-- EXACT_SOURCE {"name":"verify_T559_same_graph_backgrounds.py","bytes":5679,"sha256":"ac54a56d07c20978c6afa1d2b4da7d84f4320c3eebd8e67068dd035ff2f0ae63"} -->
~~~~python
"""Only two fixed historical R/T105 coarse shapes: exhaust their small, named reciprocal-coordinate products
of their four already-known words, without running a solver or handling general contest inputs."""
import sys,json,math,collections,itertools,csv
from fractions import Fraction as F
from functools import cmp_to_key
from verify_T541_true_scores import other,sign_bounds
from verify_T537_sibling_components import evaluate
def one(k,n,tag,raw,hints,wins):
 t=next(r for r in raw if r['case']==f'dev3-{k}{n}'and r['tag']==tag);b=next(r for r in hints if r['case']==t['case']and r['key']==tag);wr=next(r for r in wins if r['case']==t['case']and r['key']==tag);z=other(k,n);B=z[2];root=t['root'];assert root==b['root'] and z[-1]==t['input']==b['sha']==wr['input_sha']
 P=t['target'];H=list(map(int,wr['order'].split()));ring=[0]+root+[0]
 def extract(w):
  s=dict(zip([0]+w,w+[0]));return tuple(i for i in range(n+1)if s[ring[i]]!=ring[i+1])
 def spell(v):
  p=[root[i:j]for i,j in zip([0]+list(v),list(v)+[n])];return [a for j in b['order']for a in p[j]]
 pc,hc=extract(P),extract(H);assert spell(pc)==P and spell(hc)==H and sum(a!=b for a,b in zip(pc,hc))==2
 y={pc:evaluate(z,P),hc:evaluate(z,H)}
 def comp(a,b):
  ca,ta,ea=y[a][:3];cb,tb,eb=y[b][:3];lo,hi=sign_bounds(ta,ea,ca,tb,eb,cb,B,3)
  if hi<0:return -1
  if lo>0:return 1
  assert ta==tb and 500000*ca+B*ea==500000*cb+B*eb
  return 0
 full=math.prod(math.comb(min(4,n+1-4*g),m)for g,m in collections.Counter(b['bins']).items())
 print(k,'full hint words before windows/DAG/fee',full,'log2',math.log2(full))
 rp=dict(zip(ring,ring[1:]));hP=dict(zip([0]+P,P+[0]));iv={v:u for u,v in rp.items()};rank={ring[v]:i for i,v in enumerate(pc)};f=[rank[iv[hP[ring[v]]]]for v in pc];cy=[(i,j)for i,j in enumerate(f)if i<j and f[j]==i];mutable=set(itertools.chain.from_iterable(cy));ij=tuple(i for i,(a,k0)in enumerate(zip(pc,hc))if a!=k0);assert ij in cy;seti=set(ij)
 geom={};nc=len(pc);bases=[]
 for gi in sorted(set(b['bins'])):
  js=[j for j,v in enumerate(pc)if v//4==gi];a0=js[0];choices=[v for v in itertools.combinations(range(4*gi,min(4*gi+4,n+1)),len(js))if all(j in mutable or x==pc[j] for j,x in zip(js,v))]
  if len(choices)>1:
   if set(js)&seti:assert (set(js)&mutable)<=seti
   geom[a0]=(len(js),choices, bool(set(js)&seti))
 def tuples(axes):
  ax=[(a,geom[a][0],geom[a][1])for a in geom if geom[a][2]==axes]
  for inp in itertools.product(*(o for a,m,o in ax)):
   v=list(pc)
   for (a,m,o),q in zip(ax,inp):v[a:a+m]=q
   yield v
 cou=list(tuples(True));cont=list(tuples(False));l,h=(132,139)if k=='cluster'else(221,231);assert len(cou)*len(cont)==(4608 if k=='cluster'else 3072)
 delta={};pat={};cb,tb,eb=y[pc][:3];winpair=tuple(hc[j]for j in ij);oldpair=tuple(pc[j]for j in ij)
 for cc in cou:
  key=tuple(cc[j]for j in ij);w=spell(cc);assert w[:l]==P[:l] and w[h:]==P[h:];pat[key]=w[l:h];v=evaluate(z,w);delta[key]=tuple(v[d]-y[pc][d]for d in range(3))
 stats=collections.Counter();allwords=[];winmarg=[];struct=collections.Counter();Ct=[];marg3=[];qbase=int(z[6].sum());Sden=qbase+100000*(n-1);localpeak=y[hc][-1];badcap=0
 for bg in cont:
  w0=spell(bg);v0=evaluate(z,w0);c0,t0,e0=v0[:3];assert w0[l:h]==P[l:h] and w0[l-1]==P[l-1] and w0[h]==P[h]
  assert set(w0[:l])==set(P[:l]) and set(w0[h:])==set(P[h:]);qstat=tuple(int(u!=0)for u in v0[3:6]);struct[qstat]+=1;rec=[]
  for cc in cou:
   cu=list(bg)
   for j in ij:cu[j]=cc[j]
   cu=tuple(cu);key=tuple(cu[j]for j in ij);w=spell(cu);assert w==w0[:l]+pat[key]+w0[h:] and extract(w)==cu
   v=evaluate(z,w);y[cu]=v;d=tuple(v[a]-v0[a]for a in range(3));assert delta[key]==d and v[3:6]==v0[3:6];rec.append(cu);stats[tuple(int(u!=0)for u in v[3:6])]+=1
  # Verify every pairwise ranking needed for the first and second, not just double-precision differences.
  if v0[3:6]==(0,0,0):
   rr=sorted(rec,key=cmp_to_key(comp),reverse=True);wH,wP=rr[:2];assert comp(wH,wP)>0 and comp(wP,rr[2])>0
   assert tuple(wH[j]for j in ij)==winpair and tuple(wP[j]for j in ij)==oldpair
   va,vb=y[wH],y[wP];lo,hi0=sign_bounds(va[1],va[2],va[0],vb[1],vb[2],vb[0],B,3);assert lo>0
   winmarg.append((float(lo),float(hi0),va[-1]-vb[-1],t0));allwords.extend(rr);marg3.append(vb[-1]-y[rr[2]][-1]);Ct.append(y[wP][0])
 gl=sorted(allwords,key=cmp_to_key(comp),reverse=True)
 assert (len(cou),len(cont),len(gl),struct[(0,0,0)],struct[(0,1,0)])==((8,576,3168,396,180)if k=='cluster'else(12,256,768,64,192))
 assert set(struct)=={(0,0,0),(0,1,0)} and gl[0]==hc and gl[1]==pc and comp(gl[1],gl[2])>0
 C,T,E=delta[winpair];tm=(2*n-1)*100000;lb,ub=sign_bounds(tm+T,E,C,tm,0,0,B,3);assert T>0 and lb>0
 print('physical quality ceiling implies any lawful background with same deltas gains log at least',float(lb))
 print(k,'pairs',len(cou),'background',len(cont),'all',len(cou)*len(cont),'background feasibility',dict(struct),'word feasibility',dict(stats),'global first',gl[0]==hc,'second old?',gl[1]==pc,'any other full better than old',sum(comp(cu,pc)>0 for cu in gl),'ties wP',sum(comp(cu,pc)==0 for cu in gl))
 print(k,'delta',delta[winpair],'true log span',min(a[0]for a in winmarg),max(a[1]for a in winmarg),'raw gain span',min(a[2]for a in winmarg),max(a[2]for a in winmarg),'base quality min/max',min(a[3]for a in winmarg),max(a[3]for a in winmarg),'smallest P-to-family3',min(marg3),'all top5',[round(y[a][-1],9)for a in gl[:5]])
if __name__=='__main__':
 with open(sys.argv[1],encoding='utf-8-sig')as f:A=[json.loads(r)for r in f if r.strip()]
 with open(sys.argv[2],encoding='utf-8-sig')as f:B=[json.loads(r)for r in f if r.strip()]
 with open(sys.argv[3],encoding='utf-8-sig')as f:C=list(csv.DictReader(f))
 one('cluster',470,'T43_2',A,B,C);one('blocky',480,'T43_8',A,B,C)

~~~~
<!-- END_EXACT_SOURCE -->

## verify_T560_reference_switch.py

<!-- EXACT_SOURCE {"name":"verify_T560_reference_switch.py","bytes":2454,"sha256":"1f292aa635afb578c609ea81bb16826fcd72d17e93574089aecfc22385759b8b"} -->
~~~~python
"""Reference change on the same two stored R positives; only the named older sibling is changed."""
from verify_T541_true_scores import other,sign_bounds
from verify_T537_sibling_components import evaluate,successor,components
import json,sys,csv
def check(k,n,lo,ptag,r,w):
 key='dev3-'+k+str(n);p=next(z for z in r if z['case']==key and z['tag']==ptag);b=next(z for z in r if z['case']==key and z['tag']==lo);P=p['target'];H=list(map(int,next(z['order']for z in w if z['case']==key and z['key']==ptag).split()));z=other(k,n)
 assert b['root']==p['root'] and z[-1]==p['input']==b['input']
 def obs(ref,word):
  root=[0]+ref;pn=successor(ref);s=successor(word);inv={u:k for k,u in enumerate(pn)};cu=tuple(i for i,a in enumerate(root)if s[a]!=pn[a]);rank={root[t]:i for i,t in enumerate(cu)}
  return cu,tuple(rank[inv[s[root[t]]]]for t in cu)
 def spell(ref,cu,f):
  root=[0]+ref;old=successor(ref);new=old[:]
  for i,j in enumerate(f):new[root[cu[i]]]=old[root[cu[j]]]
  c=components(new);assert len(c)==1;return c[0][1:]
 for label,ref in [('orig',p['root']),('sib',b['target'])]:
  pc,pf=obs(ref,P);hc,hf=obs(ref,H);assert len(pc)==len(hc)and spell(ref,pc,pf)==P and spell(ref,hc,hf)==H
  d=[(i,a,j)for i,(a,j)in enumerate(zip(pc,hc))if a!=j];fd=[(i,a,j)for i,(a,j)in enumerate(zip(pf,hf))if a!=j]
  print(k,label,'cuts',len(pc),d,'samebin',[x//4 for x in pc]==[x//4 for x in hc],'changed f rows',fd)
  if label=='orig' or k=='cluster':
   assert not fd and len(d)==2 and pf[d[0][0]]==d[1][0] and pf[d[1][0]]==d[0][0] and [x//4 for x in pc]==[x//4 for x in hc]
  if k=='blocky'and label=='sib':
   assert d==[(46,222,224)] and fd==[(46,54,23),(50,23,46),(59,46,54)]
   ff=[]
   for mask in range(4):
    W=spell(ref,hc if mask&1 else pc,hf if mask&2 else pf);s=evaluate(z,W);print('hybrid',mask,s,'of P positions differ',sum(x!=y for x,y in zip(W,P)))
    assert obs(ref,W)==((hc if mask&1 else pc),(hf if mask&2 else pf)) and s[3:6]==(0,0,0)
    ff.append(s)
   assert [ff[3][i]-ff[2][i]-ff[1][i]+ff[0][i] for i in range(3)]==[0,308063,-1486]
   for i in range(1,4):
    c,t,e=ff[i][:3];c0,t0,e0=ff[0][:3];lo,hi=sign_bounds(t,e,c,t0,e0,c0,z[2],3);assert (hi<0 if i<3 else lo>0)
if __name__=='__main__':
 with open(sys.argv[1],encoding='utf-8-sig')as f:R=[json.loads(x)for x in f if x.strip()]
 with open(sys.argv[2],encoding='utf-8-sig')as f:W=list(csv.DictReader(f))
 check('cluster',470,'T43_8','T43_2',R,W);check('blocky',480,'T43_2','T43_8',R,W)

~~~~
<!-- END_EXACT_SOURCE -->

## verify_T561_endpoint_metric.py

<!-- EXACT_SOURCE {"name":"verify_T561_endpoint_metric.py","bytes":2042,"sha256":"49aa5738ac4771fd403144d1bd96f284f52d3b47548f30a59654740d2d471429"} -->
~~~~python
"""Read two user-owned R evidence files; distances of fixed word pairs only (Christie 1996).
Usage: python3 -B verify_T561_endpoint_metric.py t59-proof.jsonl t100-wins.csv
"""
import csv,json,statistics,sys
def types(a,b):
 n=len(a);assert n==len(b) and set(a)==set(b)==set(range(1,n+1))
 ai={v:u for u,v in zip([0]+a,a+[0])};bn=dict(zip([0]+b,b+[0]));seen=set();cs=[]
 for x in bn:
  if x in seen:continue
  u=x;k=0
  while u not in seen:
   seen.add(u);k+=1;u=ai[bn[u]]
  assert u==x
  cs.append(k)
 assert len(seen)==n+1 and (n+1-len(cs))%2==0
 return (n+1-len(cs))//2,tuple(sorted(cs,reverse=True))
E={'blocky480':[83,53,79],'chains8480':[None,18,None],'cluster470':[55,61,70],'dense480':[48,None,None],'free400':[85,59,87],'gain500':[None,121,None],'mix500':[23,27,23],'window465':[45,None,None]}
def run(rows,wins):
 assert types([1,2,3,4,5],[5,2,4,1,3])[0]==2
 assert types([1],[1])==(0,(1,1))
 assert len(rows)==12;D={}
 for r in rows:
  k=r['case'].removeprefix('dev3-');j=['T43_2','T43_8'].index(r['tag'])
  v=types(r['root'],r['target'])[0];assert v==E[k][j];D[k,j]=r
 out=[]
 for k,(l,r,s)in E.items():
  a,b=D.get((k,0)),D.get((k,1))
  if a and b:
   assert a['root']==b['root'] and types(a['target'],b['target'])[0]==s
  out+= [z for z in [l,r] if z is not None];print(k,l,r,s)
 assert [min(out),statistics.median(out),max(out)]==[18,54,121]
 for k,j in [('cluster470',0),('blocky480',1)]:
  a,b=D[k,j],D[k,1-j];P=a['target'];hs={tuple(map(int,w['order'].split())) for w in wins if w['case']==a['case'] and w['key']==a['tag'] and w['width']=='4'}
  assert len(hs)==1;H=list(hs.pop());d,t=types(P,H);assert d==1 and tuple(x for x in t if x>1)==(2,2)
  for name,X in [('original',a['root']),('sibling',b['target'])]:
   z=types(X,P);assert z==types(X,H);print(k,name,'both',z[0],'nontrivial type',tuple(x for x in z[1] if x>1))
if __name__=='__main__':
 with open(sys.argv[1],encoding='utf-8-sig') as f:r=[json.loads(x)for x in f if x.strip()]
 with open(sys.argv[2],encoding='utf-8-sig') as f:w=list(csv.DictReader(f))
 run(r,w)

~~~~
<!-- END_EXACT_SOURCE -->

## verify_T562_six_fixed_tolls.py

<!-- EXACT_SOURCE {"name":"verify_T562_six_fixed_tolls.py","bytes":2738,"sha256":"53eebca03ada01ad4e4ab6f4cd921fcf2bed328e62b61cf3d3c19fdc2647f394"} -->
~~~~python
"""Fixed dev3-free400 R evidence, two predeclared six-word panels. No solver.
Usage: python3 -B verify_T562_six_fixed_tolls.py t59-proof.jsonl
"""
from collections import Counter
from fractions import Fraction
from itertools import permutations
import json,sys
import numpy as np
from verify_T532_free400 import generated
from verify_T537_sibling_components import evaluate
def run(rows):
 ix,L,B,o,p,q,Q,S,R,sha=generated();n=len(o);z=(ix,L,B,o,p,q,Q,S,R,np.tile([0,n-1],(n,1)),set(),sha)
 r=next(x for x in rows if x['case']=='dev3-free400'and x['tag']=='T43_2');assert r['input']==sha=='58e0176f0c7b0f20831e7f02104cdfadde94a5e0cfbf977ea34c7938f9791948';P=r['target'];assert B==10477810072210
 def fee(t):
  j=ix[t-1];return int(o[j]),int(p[j])
 def cert(name,pre,g,sep1,sep2,suf,K0,scores):
  t=[tuple(map(sum,zip(*(fee(i)for i in a))))for a in g];K=sum(t[i][0]*t[(i+1)%3][1]-t[(i+1)%3][0]*t[i][1]for i in range(3));assert K==K0 and len(set(map(len,g)))==1 and sep1 and sep2
  h=min(len(sep1),len(sep2))+1
  weights=[Counter(),Counter()];data=[];es=[];ee=set(zip(P,P[1:]))
  for i,j,k in permutations(range(3)):
   on=(i,j,k)in((0,1,2),(1,2,0),(2,0,1));w=pre+g[i]+sep1+g[j]+sep2+g[k]+suf
   assert len(w)==n and len(set(w))==n and set(w)==set(P);c,t0,e,w1,w2,ov,f,_=evaluate(z,w);assert not(w1 or w2 or ov)
   assert abs(f-scores[len(data)])<1e-8;sg=2*int(on)-1;data.append((sg,c));es.append(f)
   for s in range(n-h+1):weights[on][s,tuple(w[s:s+h])]+=1
   print(name,''.join('ABC'[x]for x in (i,j,k)),c,'score',round(f,9),'same genuine arcs',len(ee&set(zip(w,w[1:]))))
  assert weights[0]==weights[1] and sum(sg*c for sg,c in data)==K
  err=Fraction(abs(K),6*B);lb=min(es)*float(err)/(1+float(err));print(name,'h',h,'K',K,'log minimax',float(err),'raw lower',lb)
  assert abs(float(err)-(.0021242412600001215 if name=='teacher'else .00820588339558742))<1e-15
  assert lb>(.0847 if name=='teacher'else .162)
 cert('teacher',P[:16],[P[16:48],P[184:216],P[352:384]],P[48:184],P[216:352],P[384:],-133544378819,[53.806371176,48.826721159,48.888225307,42.363232865,42.429515737,40.003214396])
 groups=[[v for v in range(1,n+1) if test(*fee(v))] for test in [lambda x,y:x<25000 and y>=5000,lambda x,y:x>=25000 and y>=5000,lambda x,y:x>=25000 and y<5000]];assert list(map(len,groups))==[88,99,112]
 def key(t):u,v=fee(t);return Fraction(u,v),t
 g=[sorted(a[:64],key=key)for a in groups];bg=sorted(set(P)-set(sum(g,[])),key=key);h=len(bg)//2;assert bg[h-1:h+1]==[130,318]
 cert('separated',bg[:h-1],g,bg[h-1:h],bg[h:h+1],bg[h+1:],-515878126162,[25.510516140,23.729177823,23.663279035,21.442462918,21.549155123,19.984016577])
if __name__=='__main__':
 with open(sys.argv[1],encoding='utf-8-sig')as f:run([json.loads(s)for s in f if s.strip()])

~~~~
<!-- END_EXACT_SOURCE -->

## verify_T563_halfword_sharp.py

<!-- EXACT_SOURCE {"name":"verify_T563_halfword_sharp.py","bytes":1998,"sha256":"818d9b1db0c623c77daf8e3c6f9207fc0857af96902d401eb4112c4192848f37"} -->
~~~~python
"""Static equality / strict locality witness on one R/dev3-free400 stored teacher.
Usage: python3 -B verify_T563_halfword_sharp.py t59-proof.jsonl
"""
from collections import Counter
from itertools import permutations
import sys,json
import numpy as np
from verify_T532_free400 import generated
from verify_T537_sibling_components import evaluate
def run(r):
 ix,L,B,o,p,q,Q,S,R,sha=generated();z=(ix,L,B,o,p,q,Q,S,R,np.tile([0,399],(400,1)),set(),sha)
 P=r['target'];assert r['input']==sha=='58e0176f0c7b0f20831e7f02104cdfadde94a5e0cfbf977ea34c7938f9791948';pos=[0,199,399];t=[P[i]for i in pos];assert t==[140,382,81]
 v=[(int(o[ix[j-1]]),int(p[ix[j-1]]))for j in t];K=sum(v[i][0]*v[(i+1)%3][1]-v[(i+1)%3][0]*v[i][1]for i in range(3));assert K==336239416
 totals=[Counter(),Counter()];dist=set();tw=[];sim=[];scores=[]
 def inner(a):return sum(int(p[ix[v-1]])*sum(int(o[ix[u-1]])for u in a[:i]) for i,v in enumerate(a))
 for perm in permutations(range(3)):
  w=P[:]
  for i,j in enumerate(perm):w[pos[i]]=t[j]
  lft,rgt=w[:200],w[200:];cross=sum(int(o[ix[u-1]])for u in lft)*(int(np.sum(p))-sum(int(p[ix[u-1]]) for u in lft))
  c,T,E,a,b,d,f,_=evaluate(z,w);assert not(a or b or d)and c==L*int(np.sum(p))+int(o@q)+inner(lft)+inner(rgt)+cross
  on=perm in ((0,1,2),(1,2,0),(2,0,1));tw.append((1 if on else -1)*c);scores.append(f);sim.append(len(set(zip(w,w[1:]))&set(zip(P,P[1:]))))
  for i in range(202):totals[on][i,tuple(w[i:i+199])]+=1
  dist.add(tuple(w[:200]));print(''.join('ABC'[x]for x in perm),c,f,sim[-1])
 assert len(dist)==6 and len(totals[0])==len(totals[1]) and totals[0]==totals[1] and sum(tw)==K
 assert min(sim)==395 and max(sim)==399 and min(scores)>52.82 and max(scores)>53.80637
 print('kappa',K,'norm minimax at L199',K/(6*B),'in each domain six words distinguished by first200')
if __name__=='__main__':
 with open(sys.argv[1],encoding='utf-8-sig')as f:rows=[json.loads(s)for s in f if s.strip()]
 run(next(x for x in rows if x['case']=='dev3-free400'and x['tag']=='T43_2'))

~~~~
<!-- END_EXACT_SOURCE -->

## verify_T564_four_corners.py

<!-- EXACT_SOURCE {"name":"verify_T564_four_corners.py","bytes":2534,"sha256":"78b2540f89a3d90eaa67be316ff11ba7eda27e435c4dc1909b037264946159a8"} -->
~~~~python
"""Only 24 corner orders from a named stored legal R teacher; certify both score contrasts without float cancellation.
Usage: python3 -B verify_T564_four_corners.py t59-proof.jsonl
"""
from fractions import Fraction as F
from collections import Counter
from itertools import permutations
from math import prod
import json,sys
import numpy as np
from verify_T532_free400 import generated
from verify_T537_sibling_components import evaluate
def expnegbd(x,m=30):
 assert 0<x<1 and m%2==0
 t=s=F(1)
 for j in range(1,m+1):t*=-x/j;s+=t
 return s-t*x/(m+1),s
def run(r):
 ix,L,B,o,p,q,Q,S,R,sha=generated();z=(ix,L,B,o,p,q,Q,S,R,np.tile([0,399],(400,1)),set(),sha);P=r['target'];a=[P[i]for i in(0,1,398,399)]
 assert r['input']==sha=='58e0176f0c7b0f20831e7f02104cdfadde94a5e0cfbf977ea34c7938f9791948' and a==[140,153,80,81]
 tab=[];H=[Counter(),Counter()];K0=int(sum(Q))+100000*399
 for pt in permutations(range(4)):
  on=sum(pt[i]>pt[j]for i in range(4)for j in range(i+1,4))%2==0
  w=P[:]
  for k,i in enumerate((0,1,398,399)):w[i]=a[pt[k]]
  C,T,E,v1,v2,v3,sc,_=evaluate(z,w);assert not(v1 or v2 or v3)
  for s in range(3):H[on][s,tuple(w[s:s+398])]+=1
  tab.append((2*int(on)-1,C,T,E,sc,len(set(zip(P,P[1:]))&set(zip(w,w[1:])))))
 assert H[0]==H[1] and len({500000*c+B*e for s,c,t,e,f,k in tab})==24
 assert sum(s*c for s,c,t,e,f,k in tab)==sum(s*e for s,c,t,e,f,k in tab)==0
 r=F(prod(t for s,c,t,e,f,k in tab if s>0),prod(t for s,c,t,e,f,k in tab if s<0))
 assert r==F(19209850957927375617550092169351627156365661908022435842590321056328854779,19210082635234079948609234405108263682319092549653215466389131446253586880)
 x=(r-1)/(r+1);ln=2*(x+x**3/3);rem=2*abs(x)**5/(5*(1-x*x));assert x<0 and F(-120603,10**10)<ln-rem<=ln<F(-120602,10**10)
 lo=hi=F(0)
 for sg,c,t,e,f,k in tab:
  a,b=expnegbd(F(c,B)+F(e,500000));k0=F(100*t,K0);lo+=k0*(a if sg>0 else -b);hi+=k0*(b if sg>0 else -a)
 assert F(26793468819906,10**17)<lo<=hi<F(26793468819908,10**17)
 assert min(s[5]for s in tab)==395 and min(s[4]for s in tab)>51.831 and max(s[4]for s in tab)>53.806
 print('24 true legal, retained true arcs',min(s[5]for s in tab),max(s[5]for s in tab),'original score range',min(s[4]for s in tab),max(s[4]for s in tab))
 print('ln contrast',float(ln-rem),float(ln),'raw contrast',float(lo),float(hi),'raw error',float(lo/24),'max bracket',float(hi-lo))
if __name__=='__main__':
 with open(sys.argv[1],encoding='utf-8-sig')as f:rows=[json.loads(s)for s in f if s.strip()]
 run(next(x for x in rows if x['case']=='dev3-free400'and x['tag']=='T43_2'))

~~~~
<!-- END_EXACT_SOURCE -->

## verify_T565_long_endpoints.py

<!-- EXACT_SOURCE {"name":"verify_T565_long_endpoints.py","bytes":4512,"sha256":"4f8f01401a47dec69a44e10124275d7366a709ea26bfe296ce4aa5e16044d2b5"} -->
~~~~python
"""Static real archive join: four input files t59-proof.jsonl, t105-events.csv, t43-final.csv, t100-wins.csv."""
import csv,json,sys,math,hashlib
import numpy as np
from verify_T532_free400 import generated
from verify_T537_sibling_components import evaluate,mix_fixture
from verify_T541_true_scores import other,sign_bounds
from verify_T561_endpoint_metric import types
def graph(kind,n):
 if kind in ('blocky','cluster'):return other(kind,n)
 if kind=='free':
  ix,L,B,o,p,q,Q,S,R,sha=generated();return ix,L,B,o,p,q,Q,S,R,np.tile([0,n-1],(n,1)),set(),sha
 if kind=='mix':return mix_fixture()
 assert(kind,n)in [('dense',480),('window',465),('gain',500),('chains8',480)]
 rd=np.random.default_rng(1140611+int(hashlib.sha256(kind.encode()).hexdigest()[:7],16)+n*238);i=np.arange(n);L=int(rd.integers(1,200001));o=rd.integers(0,50001,n);p=rd.integers(1,10001,n);q=rd.integers(1,10001,n);Q=rd.integers(0,100001,n);S=rd.integers(0,100001,(n,n));R=rd.integers(0,1001,(n,n));ids=rd.permutation(n);edges=set();W=np.tile([0,n-1],(n,1));margin=.035
 def dag(m):
  for _ in range(m):
   a=int(rd.integers(n-1));b=int(rd.integers(a+1,n));edges.add((a,b))
 def windows(rad,part=1):
  sel=rd.random(n)<part;W[sel,0]=np.maximum(0,i-rd.integers(0,rad+1,n))[sel];W[sel,1]=np.minimum(n-1,i+rd.integers(0,rad+1,n))[sel]
 if kind=='window':windows(max(10,n//5));dag(n//3)
 if kind=='dense':dag(min(5000,10*n));windows(max(20,n//4),.35)
 if kind=='gain':R[:]=R//10;Q[:]=Q//10;dag(n);windows(n//3,.5)
 if kind=='chains8':
  last=[None]*8
  for a in range(n):
   j=int(rd.integers(8))
   if last[j]is not None:edges.add((last[j],a))
   last[j]=a
  dag(n//8);windows(n//4,.4);margin=.005
 np.fill_diagonal(S,0);np.fill_diagonal(R,0);B=math.ceil(int(np.dot(L+np.cumsum(o)-o,p)+np.dot(o,q))*(1+margin));ix=np.argsort(ids)
 def fp(x):return ('%d.%03d'%(x//1000,x%1000)).rstrip('0').rstrip('.')
 def lines():
  yield f'{n} {L} {B}'
  for a in ix:yield f'{fp(Q[a])} {o[a]} {p[a]} {q[a]}'
  for m in S,R:
   for a in ix:yield ' '.join(map(fp,m[a,ix].tolist()))
  yield str(len(edges))
  for a,b in sorted(edges):yield f'{ids[a]+1} {ids[b]+1}'
  for a in ix:yield f'{W[a,0]+1} {W[a,1]+1}'
 sha=hashlib.sha256(('\n'.join(lines())+'\n').encode()).hexdigest()
 return ix,L,B,o,p,q,Q,S,R,W,edges,sha
def vcut(root,word):
 s=dict(zip([0]+word,word+[0]));return set(i for i,(u,v)in enumerate(zip([0]+root,root+[0]))if s[u]!=v)
def run(T,E,F,W):
 E={(x['case'],x['key']):x for x in E if x['group']=='strong'};a0={(x['case'],x['version']):x for x in F if int(x['events'])>0};assert len(F)==32 and len(a0)==len(E)==len(T)==12 and set(a0)==set(E)
 rec={};geo=[];models={};ret=[]
 for t in T:
  key=(t['case'],t['tag']);evt,ar=E[key],a0[key];root=t['root'];P=t['target'];n=len(P);kind=key[0].removeprefix('dev3-').removesuffix(str(n))
  if kind not in models:models[kind]=graph(kind,n)
  g=models[kind];assert g[-1]==t['input']==ar['input_sha']and float(ar['seconds'])==120 and evt['proved']=='1'
  HH={tuple(map(int,w['order'].split()))for w in W if (w['case'],w['key'])==key and w['width']=='4'}
  assert len(HH)==int(evt['same']=='0');H=list(HH.pop())if HH else P;F1=list(map(int,ar['order'].split()))
  ss=[evaluate(g,w)for w in (root,P,H,F1)]
  assert all(z[3:6]==(0,0,0)for z in ss)and all(abs(z[-1]-float(v))<1e-9 for z,v in zip(ss,[ar['root'],evt['target'],evt['score'],ar['score']]))
  cp,ch,cf=[vcut(root,w)for w in (P,H,F1)];assert len(cp)==len(ch)==int(evt['ncuts'])
  h,f=ss[2:];L,U=sign_bounds(f[1],f[2],f[0],h[1],h[2],h[0],g[2],3);same=H==F1;assert (same and f==h)or L>0
  if not same:
   assert len(ch)!=len(cf);geo.append((len(cp),len(cf),len(cp&cf),types(H,F1)[0]));ret.append(len(set(zip(H,H[1:]))&set(zip(F1,F1[1:])))/(n-1))
  rec[key]=[z[-1]for z in ss];print(*key,'cuts P,F,shared',len(cp),len(cf),len(cp&cf),'distance H,F',types(H,F1)[0],'F-H',f[-1]-h[-1])
 sums=[sum(x[i]-x[0]for x in rec.values())for i in(1,2,3)]
 assert min(ret)==337/469 and max(ret)==470/479
 assert len(geo)==9 and sum(a<b for a,b,k,d in geo)==7 and sum(k<min(a,b)for a,b,k,d in geo)==8 and [min(x[-1]for x in geo),max(x[-1]for x in geo)]==[3,60]
 assert max(abs(x-y)for x,y in zip(sums,[.0380676820158854,.04498118336111645,.12863690313035647]))<1e-10
 print('first/T105-H/final sums',sums,'H fraction',sums[1]/sums[2])
if __name__=='__main__':
 with open(sys.argv[1],encoding='utf-8-sig')as f:R=[json.loads(x)for x in f if x.strip()]
 A=[]
 for arg in sys.argv[2:]:
  with open(arg,encoding='utf-8-sig')as f:A.append(list(csv.DictReader(f)))
 run(R,*A)

~~~~
<!-- END_EXACT_SOURCE -->

## verify_T566_soft_positive.py

<!-- EXACT_SOURCE {"name":"verify_T566_soft_positive.py","bytes":3648,"sha256":"d4c892528d4263484f8452697b49ac081a9da5ce86db028b946cbf802e5ac8c7"} -->
~~~~python
"""Read five R files t59-proof.jsonl t61-out.csv t61-hints.csv front4-valid.csv t43-final.csv.
Static one-root full word and hint-byte check; aggregate hit counts use all 24 old results per arm.
"""
from collections import Counter
import csv,sys,json,random,hashlib
from verify_T541_true_scores import other,sign_bounds
def run(T,ALL,HINTS,FRONT,FIN):
 from verify_T537_sibling_components import evaluate
 k='dev3-cluster470';tag='T43_8';rs={r['tag']:r for r in T if r['case']==k};r=rs[tag];p=r['root'];q=r['target'];sha=r['input'];g=other('cluster',470)
 assert g[-1]==sha;old=lambda w:set(zip([0]+w,w+[0]));phys=lambda w:set(zip(w,w[1:]));seq=lambda s:list(map(int,s.split()))
 A,B=old(p),old(q);rnd=random.Random(17736583+int(sha[:5],16)+800);rnd.sample(sorted(A-B),len(A-B));new=rnd.sample(sorted(B-A),len(B-A));opt=new[:64];H=set(opt)
 b=(' '.join(map(str,p+[0]*len(p)+[1,64]+[u for edge in opt for u in edge]))+'\n').encode();hex=hashlib.sha256(b).hexdigest();hrow=next(x for x in HINTS if (x['case'],x['source'],x['mode'])==(k,tag,'9'))
 assert all(0 not in e for e in H)and len(B-A)==137 and hex==hrow['sha']=='4bd7264dedda42e780cc0087a7def30adeff40cda356a1d6f0f031e2794e7c61'
 F={x['version']:seq(x['order'])for x in FIN if x['case']==k}
 for m,hits in [('7',2),('8',5),('9',12),('6',22)]:
  arm=[x for x in ALL if x['mode']==m];assert len(arm)==24 and sum(x['hit']=='1'for x in arm)==hits
 v=[x for x in ALL if x['case']==k and x['source']==tag and x['mode']=='9'];assert len(v)==2
 tr=next(x for x in FRONT if x['case']==k and x['source']=='t61-out');assert tr['status']=='ok'and tr['input_sha']==sha
 scores={'0':[33.337205897,33.337205897],'7':[33.337205897,33.337205897],'8':[33.337158116,33.337158116],'9':[33.355060000,33.367487086],'6':[33.355243201,33.355243201]}
 for m,sv in scores.items():
  xy=sorted((int(x['seed']),float(x['score'])) for x in ALL if x['case']==k and x['source']==tag and x['mode']==m);assert len(xy)==2 and all(abs(y-t)<1e-8 for (_,y),t in zip(xy,sv))
 sr={};asked=phys(q)-phys(p)
 for x in v:
  w=seq(x['order']);s=evaluate(g,w);assert s[3:6]==(0,0,0)and abs(s[-1]-float(x['score']))<1e-10;win=x['seed']=='76319577803';kept=len(phys(w)&H);ns=phys(w)-phys(p);inherit=len(ns&asked);assert kept==(42 if win else 43)and inherit==90
  if win:
   assert w==seq(tr['order'])and abs(s[-1]-float(tr['score']))<1e-10 and len(asked)==136 and len(ns)==122 and len(ns-asked)==32 and len(ns-asked-phys(F['T43_2'])-phys(F['T43_8']))==12
   assert(len(old(w)-old(p)),len(old(w)-old(p)-(old(q)-old(p))))==(123,33)
   for v0,expected in [(q,(-30753649036,-18030,410)),(F['T43_2'],(-12672481164,61515,884))]:
    a=evaluate(g,v0);assert tuple(s[i]-a[i]for i in range(3))==expected and sign_bounds(s[1],s[2],s[0],a[1],a[2],a[0],g[2],3)[0]>0
  sr[x['seed']]=s[-1];print(x['seed'],'retain hinted',kept,'all first-teacher new shared',inherit,'new physical',len(ns),'score',s[-1])
 assert [len(phys(F[t])&H)for t in ('T43_2','T43_8')]==[19,40]
 best_by={};last={}
 for y in FIN:best_by[y['case']]=max(best_by.get(y['case'],0),float(y['score']));last[y['case'],y['version']]=float(y['score'])
 cohort=[x for x in ALL if x['mode']=='9'];strict=[x for x in cohort if float(x['score'])>best_by[x['case']]+1e-9];assert len(strict)==1 and strict[0]['seed']=='76319577803'and strict[0]['case']==k
 print('hintSHA',hex,'exactly one of 24 mode9 past best two archive finals',sr['76319577803']-best_by[k])
if __name__=='__main__':
 with open(sys.argv[1],encoding='utf-8-sig')as f:T=[json.loads(l)for l in f if l.strip()]
 A=[]
 for arg in sys.argv[2:]:
  with open(arg,encoding='utf-8-sig')as f:A.append(list(csv.DictReader(f)))
 run(T,*A)

~~~~
<!-- END_EXACT_SOURCE -->

## verify_T567_soft_catalogue.py

<!-- EXACT_SOURCE {"name":"verify_T567_soft_catalogue.py","bytes":3921,"sha256":"5e97e9331ba9bbd6e51d4b4cb2b12df08e0ca09bca7c844f6b3f79473a6db17e"} -->
~~~~python
"""Read t59-proof.jsonl, t105-events.csv, t43-final.csv, t61-out.csv. No rerun of T61/T43/T105.
Optional --case dev3-XXX for the same checks one source fixture at a time; no dependence between groups.
"""
import sys,json,csv
from verify_T565_long_endpoints import graph
from verify_T537_sibling_components import evaluate
from verify_T541_true_scores import sign_bounds
def shape(ref,word):
 a=[0]+ref;s=dict(zip([0]+word,word+[0]));inv={v:i for i,v in enumerate(ref+[0])};c=[i for i,x in enumerate(a)if inv[s[x]]!=i];idx={v:i for i,v in enumerate(c)}
 return c,[idx[inv[s[a[i]]]]for i in c],[i//4 for i in c]
def run(T,E,F,A,what=''):
 T={(x['case'],x['tag']):x for x in T if not what or x['case']==what};E={(x['case'],x['key']):x for x in E if x['group']=='strong'and(x['case'],x['key'])in T};bf={};ff={}
 for x in F:
  k=x['case'];bf[k]=max(bf.get(k,0),float(x['score']));ff[k,x['version']]=x
 A=[x for x in A if (x['case'],x['source'])in T];assert set(T)==set(E)and len(A)==34*len(T)
 keys={(x['case'],x['source'],x['mode'],x['seed'])for x in A};assert len(keys)==len(A) and {x['mode']for x in A}==set(map(str,range(17)))and {x['seed']for x in A}=={'1917389231','76319577803'}
 defs={k:shape(r['root'],r['target'])for k,r in T.items()};gu={};gg=[];zmap={};caseout={};allhi={};same_k=[];zeros=[];verified={};compcounts=[0,0,0]
 for x in A:
  k=x['case'],x['source'];sc=float(x['score']);ex=E[k];assert ex['proved']=='1' and abs(float(x['target'])-float(ex['target']))<1e-10
  kk=(k,x['order']);r=T[k];assert kk[1]
  if kk not in verified:
   w=list(map(int,x['order'].split()));n=len(w);kind=k[0].removeprefix('dev3-').removesuffix(str(n))
   if kind not in zmap:zmap[kind]=graph(kind,n)
   z=zmap[kind];assert z[-1]==r['input']==x['input_sha'];actual=evaluate(z,w);assert actual[3:6]==(0,0,0)and abs(actual[-1]-sc)<1e-9
   C,T0,E0=actual[:3];ct,tt,et=(int(ex[q])for q in ('cost','quality','risk'));lo,hi=sign_bounds(T0,E0,C,tt,et,ct,z[2],3);cmp=1 if lo>0 else -1 if hi<0 else 0
   if not cmp:assert (C,T0,E0)==(ct,tt,et)
   verified[kk]=cmp
  cg=verified[kk];compcounts[cg+1]+=1
  assert cg==int(sc>float(ex['score'])+1e-9)-int(sc<float(ex['score'])-1e-9)
  if cg!=1:continue
  if kk not in gu:
   w=list(map(int,x['order'].split()))
   c,f,b=defs[k];d,ff2,b2=shape(r['root'],w);assert f!=ff2 and b!=b2
   val=(len(d)>len(c))-(len(d)<len(c)),sc>float(ff[k]['score'])+1e-9,sc>bf[k[0]]+1e-9
   if len(c)==len(d):same_k.append((k[0],k[1],len(c),len(set(c)&set(d)),sum(i!=j for i,j in zip(b,b2)),sum(i!=j for i,j in zip(f,ff2))))
   gu[kk]=val
  gg.append(gu[kk]);allhi[k]=1
  if x['mode']=='0':zeros.append((k,x['seed'],x['order']==ff[k]['order']))
 def summary(s):return [len(s),sum(v[0]<0 for v in s),sum(v[0]==0 for v in s),sum(v[0]>0 for v in s),sum(v[1]for v in s),sum(v[2]for v in s)]
 observed=[summary(gg),summary(gu.values())]
 tight={('dev3-cluster470','T43_8',137,107,126,126),('dev3-free400','T43_8',120,116,9,14),('dev3-mix500','T43_2',50,46,11,31)}
 assert set(same_k)=={x for x in tight if not what or what==x[0]}
 assert zeros==([(('dev3-chains8480','T43_8'),'1917389231',True)]if not what or what=='dev3-chains8480'else[])
 tracks={k for k in T if float(ff[k]['score'])>float(E[k]['score'])+1e-9};assert set(allhi)==tracks
 if not what:assert observed==[[76,32,8,36,11,1],[27,9,3,15,6,1]] and len(tracks)==9 and compcounts==[287,45,76] and [list(verified.values()).count(k)for k in(-1,0,1)]==[14,6,27]
 print('case',what or 'all','archived rows',len(A),'stats',json.dumps(observed),'tracks',len(tracks),'seen vs H',compcounts,'unique',len(verified),'same-k',sorted(same_k))
if __name__=='__main__':
 args=sys.argv[1:];what=''
 if '--case'in args:j=args.index('--case');what=args[j+1];args=args[:j]
 with open(args[0],encoding='utf-8-sig')as f:T=[json.loads(l)for l in f if l.strip()]
 DB=[]
 for a in args[1:]:
  with open(a,encoding='utf-8-sig')as f:DB.append(list(csv.DictReader(f)))
 run(T,*DB,what)

~~~~
<!-- END_EXACT_SOURCE -->

## verify_T568_fixed_chains_positive.py

<!-- EXACT_SOURCE {"name":"verify_T568_fixed_chains_positive.py","bytes":3472,"sha256":"55d85a16b509151f475b5d36d7fd12292a6acab88b729d8c3c5a6659bcdc8b72"} -->
~~~~python
"""One finite archive certificate for R/dev3-chains8480 T43_8 parent edge union.
Args: t59-proof.jsonl t43-final.csv t61-out.csv. Add t105-events.csv to verify the complete other-panel boundary.
"""
import sys,csv,json
from collections import Counter
from verify_T537_sibling_components import evaluate,successor,components
from verify_T541_true_scores import sign_bounds
from verify_T565_long_endpoints import graph
def run(T,F,W,E=None):
 k='dev3-chains8480';t='T43_8';ar=next(x for x in T if x['case']==k and x['tag']==t);R,P=ar['root'],ar['target'];z=graph('chains8',480);assert z[-1]==ar['input'];seq=lambda v:list(map(int,v.split()));f=next(x for x in F if x['case']==k and x['version']==t);S=seq(f['order']);assert f['input_sha']==ar['input'];a=successor(R);b=successor(P);inv={v:i for i,v in enumerate(a)};cy=sorted((s for s in components([inv[v]for v in b])if len(s)>1),key=min)
 assert [(min(s),len(s))for s in cy]==[(4,5),(44,14),(63,4),(64,2),(79,13),(235,2),(379,3)]
 hist=Counter();tab={};ww={}
 for mask in range(128):
  nxt=a[:]
  for j,s in enumerate(cy):
   if mask>>j&1:
    for u in s:nxt[u]=b[u]
  c=components(nxt);hist[len(c)]+=1
  if len(c)!=1:continue
  assert c[0][0]==0;w=c[0][1:];u=evaluate(z,w);assert u[4:6]==(0,0)
  if u[3]:assert u[3]==2;continue
  tab[mask]=u;ww[mask]=w
 assert hist=={1:12,2:32,3:40,4:32,5:12}and set(tab)=={0,27,36,63,64,91,100,127};assert ww[0]==R and ww[127]==P and ww[27]==S
 masks=[27,63,91,127,0,36,64,100];assert all(sign_bounds(tab[u][1],tab[u][2],tab[u][0],tab[v][1],tab[v][2],tab[v][0],z[2],3)[0]>0 for u,v in zip(masks,masks[1:]))
 parts=[(27,156,211,48),(36,5,23,18),(64,281,306,25)]
 for j,l,h,ds in parts:
  s=[i for i,(p,q)in enumerate(zip(R,ww[j]))if p!=q];assert (min(s),max(s),len(s))==(l,h-1,ds) and set(ww[j][l:h])==set(R[l:h])
 for mask,w in ww.items():
  q=R[:]
  for j,l,h,_ in parts:
   if mask&j:q[l:h]=P[l:h]
  assert q==w and all(tab[mask][d]==tab[0][d]+sum(tab[j][d]-tab[0][d]for j,l,h,_ in parts if mask&j)for d in range(3))
 assert all((tab[m|j][-1]>tab[m][-1])==(j==27)for m in masks for j,l,h,_ in parts if not(m&j))
 q=next(x for x in W if x['case']==k and x['source']==t and x['mode']=='0'and x['seed']=='1917389231');assert seq(q['order'])==S
 print('physical-cycle histogram',dict(hist),'all eight legal strict score order',[(m,round(tab[m][-1],9))for m in masks])
 if E is not None:
  anchor={(x['case'],x['tag']):(set(zip(x['root'],x['root'][1:]))|set(zip(x['target'],x['target'][1:])))for x in T};ss={(x['case'],x['key']):float(x['score'])for x in E if x['group']=='strong'};cnt=[[],[]];seen=set()
  for d,arr in enumerate([F,W]):
   for x in arr:
    key=x['case'],x['version'if not d else'source'];v=x['order']
    if key not in ss or float(x['score'])<=ss[key]+1e-9:continue
    if (d,key,v)in seen:continue
    seen.add((d,key,v));w=seq(v);ex=len(set(zip(w,w[1:]))-anchor[key]);cnt[d].append((key,ex))
  assert len(cnt[0])==9 and len(cnt[1])==27
  assert [sum(i>0 for k,i in z)for z in cnt]==[8,25]
  assert [(min(i for k,i in z if i),max(i for k,i in z))for z in cnt]==[(9,111),(3,63)]
  assert all(key==(k,t)for z1 in cnt for key,i in z1 if not i);print('novel genuine necessary in other stored high words',[sum(i>0 for k,i in z1)for z1 in cnt])
if __name__=='__main__':
 with open(sys.argv[1],encoding='utf-8-sig')as f:T=[json.loads(l)for l in f if l.strip()]
 A=[]
 for a in sys.argv[2:]:
  with open(a,encoding='utf-8-sig')as f:A.append(list(csv.DictReader(f)))
 run(T,*A)

~~~~
<!-- END_EXACT_SOURCE -->

## verify_T569_first_seams.py

<!-- EXACT_SOURCE {"name":"verify_T569_first_seams.py","bytes":2375,"sha256":"e5869ecfa213ed8de1ebe73345bdcdea2d09fb29789439ebd1dfd2b957eba169"} -->
~~~~python
"""12 stored R first jumps; no optimization job. Usage: python3 -B verify_T569_first_seams.py t59-proof.jsonl"""
import json,sys,math
from collections import Counter
from verify_T565_long_endpoints import graph
from verify_T537_sibling_components import evaluate
from verify_T541_true_scores import sign_bounds
def comps(R,P):
 inv={v:i for i,v in enumerate(R)};b=0;m=-1;out=[]
 for j,v in enumerate(P):
  m=max(m,inv[v])
  if m==j:
   if j+1>b+1:out.append((b,j+1))
   b=j+1
 return out
def run(A):
 assert len(A)==12;cache={};sizes=Counter();count=0
 for a in A:
  R,P=a['root'],a['target'];n=len(P);k=a['case'].removeprefix('dev3-').removesuffix(str(n));cs=comps(R,P);sizes[len(cs)]+=1;count+=1<<len(cs)
  if k not in cache:cache[k]=graph(k,n)
  z=cache[k];assert z[-1]==a['input'];ix,L,B,o,p,q,Q,S,X=z[:9];val=[];ee=[];orders=[]
  for mask in range(1<<len(cs)):
   w=R[:]
   for j,(l,h)in enumerate(cs):
    if mask>>j&1:w[l:h]=P[l:h]
   y=evaluate(z,w);assert y[3:6]==(0,0,0);val.append(y);orders.append(w)
   if len(cs)==2:
    j=cs[0][1];assert j==cs[1][0];u,v=w[j-1:j+1];ee.append((u,v,int(S[ix[u-1],ix[v-1]]),int(X[ix[u-1],ix[v-1]])))
  if len(cs)==4:assert k=='chains8'and abs(max(t[-1]for t in val)-28.489334094559233)<1e-10
  if len(cs)!=2:continue
  assert k in ('blocky','cluster','dense')and len({e[:2]for e in ee})==4
  def sig(i,j):
   c,t,e=val[i][:3];d,u,f=val[j][:3];lo,hi=sign_bounds(t,e,c,u,f,d,B,3);return 1 if lo>0 else -1 if hi<0 else 0
  assert [sig(i,0)for i in(1,2,3)]==[-1,-1,1]
  w=[1,-1,-1,1];diff=[sum(s*i[j]for s,i in zip(w,val))for j in range(3)];cross=[sum(s*i[j]for s,i in zip(w,ee))for j in(2,3)]
  assert diff==[0]+cross=={'blocky':[0,145478,-753],'cluster':[0,30573,-238],'dense':[0,48022,-356]}[k]
  assert all(ee[3][:2]not in set(zip(w,w[1:]))for w in orders[:3]);new=[]
  for i in (0,1,2):
   c,t,e=val[3][:3];c0,t0,e0=val[0][:3];t+=ee[i][2]-ee[3][2];e+=ee[i][3]-ee[3][3];lo,hi=sign_bounds(t,e,c,t0,e0,c0,B,3);assert (lo>0 if i==0 else hi<0);new.append(100*t/(int(sum(Q))+100000*(n-1))*math.exp(-c/B-e/500000)-val[0][-1])
  print(k,[h-l for l,h in cs],ee,'scores',[round(v[-1],9)for v in val],'copies 00/10/01',new)
 assert sizes=={1:8,2:3,4:1}and count==44;print('all shapes',dict(sizes),'total full words',count)
if __name__=='__main__':
 with open(sys.argv[1],encoding='utf-8-sig')as f:run([json.loads(l)for l in f if l.strip()])

~~~~
<!-- END_EXACT_SOURCE -->
