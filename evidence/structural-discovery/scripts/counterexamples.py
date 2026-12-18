from pathlib import Path
import itertools,json,random
r=Path(__file__).resolve().parents[1]
def order(s):
 w=[];x=s[0]
 while x:w.append(x);x=s[x]
 return w if len(w)+1==len(s)else None
def score(z):return 0
R=random.Random(334420216);example=None
for n in range(3,9):
 N=n+1;p=list(range(1,N))+[0]
 for rep in range(150):
  a=list(range(N));R.shuffle(a);red=list(zip(a[::2],a[1::2]));R.shuffle(a);blue=list(zip(a[::2],a[1::2]));E=[[R.randrange(21) if x*y else 0 for y in range(N)]for x in range(N)]
  def invol(s,k):
   u=list(range(N))
   for j,(x,y) in enumerate(s):
    if k>>j&1:u[x],u[y]=u[y],u[x]
   return u
  V={}
  for x in range(1<<len(red)):
   h=invol(red,x)
   for y in range(1<<len(blue)):
    f=invol(blue,y);z=[p[h[f[i]]]for i in range(N)];v=order(z)
    if v is not None:V[x,y]=sum(E[x][z[x]] for x in range(N))
  mx=max(V.values());joint=max(V,key=V.get)
  if V[0,0]<mx and all(v<V[0,0]for (a,b),v in V.items() if(a==0)^(b==0)):
   example=dict(n=n,red=red,blue=blue,adjacency=E,base=V[0,0],joint=joint,optimal=mx,states={f'{a},{b}':v for (a,b),v in V.items()});break
 if example:break
assert example
# Hard budget contradiction in a physical-MST dictionary.
n=4;base=[1,2,3,4];alt=[3,2,1,4];pp=[8,4,1,1];C=lambda w:sum((i+1)*pp[x-1]+1 for i,x in enumerate(w))
budget={'n':4,'L0':1,'O':[1]*4,'p':pp,'q':[1]*4,'Cbaseword':C(base),'Cbetteradj':C(alt),'B':C(base),'base':base,'better_adjacency_word':alt,'switch_tail_pairs':[[0,2],[1,3]],'S100':[[3,2],[2,1],[1,4]],'rest_S':0,'Q_i':[1,1,1,1],'dag':[],'windows':'[1,4] all','risk':'0 all'}
out={'coordinate_stuck':example,'physical_not_hard_budget':budget};(r/'raw/minimal-counterexamples.json').write_text(json.dumps(out,indent=2)+'\n');print(n,example['n'],example['base'],example['optimal'],budget)
