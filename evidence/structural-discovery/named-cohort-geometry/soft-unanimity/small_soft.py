from soft import *
from random import Random
from itertools import permutations
from collections import defaultdict
import json
def kend(a,b):
 pos={u:i for i,u in enumerate(b)};return sum(pos[u]>pos[v]for j,u in enumerate(a)for v in a[j+1:])
def small():
 rng=Random(496413);stat=Counter()
 for tc in range(155):
  n=rng.randrange(3,7);N=list(range(n));A=tuple(rng.sample(N,n));B=tuple(rng.sample(N,n));H=Stair(A,B);a={u:i for i,u in enumerate(A)};b={u:i for i,u in enumerate(B)}
  E=[(v,u)for u in N for v in bits(H.pred[u])if rng.randrange(5)==0];w=[(rng.randrange(min(a[u],b[u])+1),rng.randrange(max(a[u],b[u]),n))for u in N]
  O=[rng.randrange(11)for u in N];p=[rng.randrange(1,14)for u in N];q=[rng.randrange(1,7)for u in N];G=[[rng.randrange(101)*1000 for u in N]for v in N];R=[[rng.randrange(1001)for u in N]for v in N];L=17
  hull=[];Z=[];hist=Counter();C={};high={};cover_masks=Counter()
  for S in range(1<<n):
   cross=[(u,v)for v in bits(S)for u in bits(H.pred[v]&~S)]
   if len(cross)==1:cover_masks[cross[0]]+=1
  c,allmask=single_extra(H);assert dict(cover_masks)==allmask and c==sum(cover_masks.values())
  for v in permutations(N):
   stat['raw_permutations']+=1;flip=violations(v,H)
   if not flip:hull.append(v)
   assert len(deletion_boundaries(H,v))<=len(flip)
   tr=physical(v,w,E,O,p,q,L,G,R)
   if tr is not None and len(flip)<=2:
    hist[len(flip)]+=1;Z.append((v,flip,tr));stat['native_soft_words']+=1
    for k in(1,2):
     if len(flip)<=k:
      high[k]=max(high.get(k,0),tr[0]);m=C.setdefault(k,{})
      for x,y in zip(v,v[1:]):m[x,y]=min(m.get((x,y),tr[0]),tr[0])
  for K in (1,2):
   F=SoftHull(H,w,E,O,p,q,L,G,R,K);d=F.histogram();ar=F.price((1,0,0));assert d=={k:v for k,v in hist.items()if k<=K} and ar['arc']==C[K] and -F.price((-1,0,0),False)['value']==high[K]
   for wt in[(2,-3,7),(-1,51,-22)]:
    z=F.price(wt,False);assert z['value']==min(sum(x*y for x,y in zip(wt,t))for v,f,t in Z if len(f)<=K)
  # Sample without seeking witness: first maximal 3 one-debt raw words under tuple enumeration.
  for v,e,tr in [(x,e,t)for x,e,t in Z if len(e)==1][:3]:
   a,b,l,r=nearest(H,v,e[0],w);dist=b-a
   good={pi for pi in hull if kend(v,pi)==dist};assert min(map(lambda pi:kend(v,pi),hull))==dist
   assert good=={repair(v,a,b,t)for t in range(dist)}
   filt={pi for pi in good if physical(pi,w,E,O,p,q,L,G,R)is not None}
   assert filt=={repair(v,a,b,t)for t in range(l,r+1)};stat['raw_geodesic_word_sets']+=1
  stat['instances']+=1;stat['exact_cover_prefix_ideals']+=c
 return dict(stat)
def pressure():
 n=500;u,v=0,1;I=tuple(range(2,n));A=(u,v)+I;B=I[::-1]+(u,v);root=(v,)+I+(u,);H=Stair(A,B);assert sum(x.bit_count()for x in H.pred)==1 and violations(root,H)==((u,v),)
 O=[10,10]+[11 if z%2==0 else 9 for z in I];p=q=[1]*n;w=[(0,n-1)]*n;G=[[1000]*n for v in range(n)];R=[[100]*n for v in range(n)];params=w,[],O,p,q,1,G,R;anchors=[physical(z,*params)[0]for z in (A,B,root)];budget=anchors[-1];assert max(anchors)<=budget
 a,b,l,r=nearest(H,root,(u,v),w);C=[physical(repair(root,a,b,t),*params)[0]for t in range(l,r+1)];assert C==[budget+2*(t%2)for t in range(n-1)] and l==0 and r==n-2
 # Genuine local calendar obstruction: same graph shape with one physically pinned middle task.
 A=(0,1,2,3,4);B=(4,3,2,0,1);root5=(1,3,2,4,0);P=Stair(A,B);ww=[(0,4)]*5;ww[2]=(2,2);small_zeros=[[0]*5 for i in range(5)];args=ww,[],[1]*5,[1]*5,[1]*5,1,small_zeros,small_zeros;a,b,l,r=nearest(P,root5,(0,1),ww);assert l>r and not violations(A,P) and not violations(B,P) and violations(root5,P)==((0,1),)
 hull=[t for t in permutations(range(5))if not violations(t,P)and physical(t,*args)];dist=min(kend(root5,t)for t in hull)
 assert dist>b-a and all(physical(t,*args)for t in (root5,A,B))
 return dict(native_n=n,Kendall_to_hull=n-1,nearest_unanimity_schedules=len(C),affordable_geodesic_count=sum(x<=budget for x in C),disconnected_geodesic_parameter_components=250,C_parents_and_root=anchors,B=budget,C_profile='C(t)=B+2*(t mod 2) for 0<=t<=498',all_nearest_words_have_native_contact_0to1=True,n5_fixed_middle=dict(parent1=A,parent2=B,native_root=root5,min_unconstrained=b-a,min_in_original_windows=dist,open_geodesic_parameter_interval=[l,r]))
if __name__=='__main__':print(json.dumps(dict(tiny=small(),pres=pressure()),indent=2))
