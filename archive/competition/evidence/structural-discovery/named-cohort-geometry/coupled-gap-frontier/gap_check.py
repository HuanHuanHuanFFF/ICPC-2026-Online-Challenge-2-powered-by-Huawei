from gap_language import *
from itertools import product,combinations
from math import factorial
from random import Random
import json
def accepts(pi,tiles):
 pos={u:i for i,u in enumerate(pi)};z=[pos[w[0]] for m,w in tiles]
 for (M,W),t in zip(tiles,z):
  if tuple(pi[t:t+len(W)])!=tuple(W):return False
 if not all(a+len(w)<=b for a,b,(m,w) in zip(z,z[1:],tiles)):return False
 for h,(M,W) in enumerate(tiles):
  for p in M:
   a=pos[p[0]]
   if tuple(pi[a:a+len(p)])!=p:return False
   phase=sum(t<a for t in z)
   if phase not in (h,h+1):return False
 return True
def tiny():
 rng=Random(201912194);st=Counter()
 for t in range(68):
  n=(4,5,6,7,8)[t%5] if t<10 else (4,5,6,7)[t%4];pi=list(range(n));rng.shuffle(pi);po={u:i for i,u in enumerate(pi)};wid=3+t%3;tiles=make_tiles(pi,wid)
  if t%6==0 and n>=5:tiles=((((pi[0],pi[1]),(pi[-1],)),tuple(pi[2:-1])),)
  w=[(rng.randrange(po[u]+1),rng.randrange(po[u],n)) if rng.randrange(2) else (0,n-1) for u in range(n)]
  E=[(a,b) for a in pi for b in pi if po[a]<po[b] and rng.random()<.12];O=[rng.randrange(9) for _ in pi];p=[rng.randrange(1,8) for _ in pi];q=[rng.randrange(1,4) for _ in pi];S=[[1000*rng.randrange(5) for x in pi] for y in pi];R=[[100*rng.randrange(6) for x in pi] for y in pi]
  L=Language(w,E,O,p,q,3,S,R,tiles);a={};raw={}
  for word in permutations(range(n)):
   if not accepts(word,tiles):continue
   tr=L.original(word)
   if tr is None:continue
   assert L.decompose(word) is not None;raw[word]=tr
   for e in zip(word,word[1:]):a[e]=min(a.get(e,tr[0]),tr[0])
  pth=dict((word,tuple(map(sum,zip(*(z.tr for z in tr))))) for word,tr in L.all_paths());assert pth==raw
  c,m=L.counts();assert c==len(raw) and m==len(set(L.decompose(x)[0] for x in raw))
  z=L.price(1,0,0,arc=True);assert z['arc']==a and z['tr'][0]==min(t[0] for t in raw.values())
  for j in range(3):
   A=rng.randrange(1,20);B=-rng.randrange(1,20);C=rng.randrange(20);g=L.price(A,B,C,arc=True);s={}
   for word,tr in raw.items():
    val=A*tr[0]+B*tr[1]+C*tr[2]
    for e in zip(word,word[1:]):s[e]=min(val,s.get(e,val))
   assert g['arc']==s and g['value']==min(A*t[0]+B*t[1]+C*t[2] for t in raw.values());st['all_arc_weighted_minima']+=len(s)
  st['raw_physical_permutations']+=factorial(n);st['models']+=1;st['actual_accepted_words']+=c;st['hard_fee_arc_minima']+=len(a)
 return dict(st)
def trap():
 n=3;R=[[0]*n for _ in range(n)];L=Language([(0,2),(0,2),(2,2)],[],[0,2,0],[1]*3,[1]*3,1,R,R,[(((0,),(1,)),(2,))])
 a=L.price(1,0,0,arc=True);b=L.price(1,0,0,arc=True,raw_arc=False)
 assert a['tr'][0]==7 and a['arc'][1,0]==9 and (1,0) not in b['arc'] and L.original((1,0,2))[0]==9
 return dict(n=3,only_restricted_window='job 2 last',two_feasible_words=[[0,1,2],[1,0,2]],native_fees=[7,9],hard_B=9,query='1->0',correct_original_min=9,incorrect_unconditioned_pareto_query='absent')
if __name__=='__main__':print(json.dumps(dict(raw_models=tiny(),conditional_dominance_trap=trap()),indent=2))
