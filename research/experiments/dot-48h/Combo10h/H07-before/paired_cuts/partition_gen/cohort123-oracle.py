from pathlib import Path
import math
f='cohort123-witness.positive.in';v=iter(Path(f).read_text().split());I=lambda:int(next(v));n=I();L0=I();B=I();Q=0;O=[];P=[];Z=[]
for _ in range(n):
 Q+=I();O.append(I());P.append(I());Z.append(I())
S=[[I()for j in range(n)]for i in range(n)];R=[[I()for j in range(n)]for i in range(n)]
pred=[0]*n
for _ in range(I()):
 x,y=I()-1,I()-1;pred[y]|=1<<x
w=[(I(),I())for x in range(n)]
best=(-1,None,None);legal=within=0;members={}
def visit(t,used,path,mass,c,g,e):
 global best,legal,within
 if t>n:
  legal+=1
  if c>B:return
  within+=1;v=100*g/(Q+100*(n-1))*math.exp(-c/B-.002*e)
  if v>best[0]:best=v,path[:],c
  shape=tuple(sorted(x+1 for x in path[:7]));members[shape]=max(members.get(shape,0),v)
  return
 for x,(l,r) in enumerate(w):
  if used>>x&1 or pred[x]&~used or not l<=t<=r:continue
  a,b=(S[path[-1]][x],R[path[-1]][x])if path else(0,0)
  visit(t+1,used|1<<x,path+[x],mass+O[x],c+P[x]*mass+O[x]*Z[x],g+a,e+b)
visit(1,0,[],L0,0,Q,0)
ref=list(map(int,Path(f+'.out5').read_text().split()))
assert [x+1 for x in best[1]]==ref and best[2]==B,(best,ref,B)
print('all hard-window DAG orders',legal,'under B',within,'best',best[0],'C',B,'order',ref)

root=set(range(1,8))
print('all legal exactly-three-exchange memberships and their optimal true scores')
for S,v in sorted(members.items()):
 if len(root-set(S))==3:print(S,v)
