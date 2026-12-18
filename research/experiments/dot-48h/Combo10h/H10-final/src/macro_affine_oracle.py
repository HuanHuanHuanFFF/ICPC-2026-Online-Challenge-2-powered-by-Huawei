"""Audit macro fee/seam accounting against physical reordered words and a blind cycle witness."""
from pathlib import Path
import itertools,random,math,json,subprocess,sys
sys.path.insert(0,'bench_evidence')
from judge import Instance
d=Path('evidence/macro-affine-proof');d.mkdir(exist_ok=True,parents=True)
R=random.Random(9310753579)
word=lambda x:' '.join(map(str,x))
def data(f,n,B,V,S,Ri,A,W):
   f.write_text('\n'.join(map(word,[(n,1,B),*V,*S,*Ri,(len(A),),*A,*W]))+'\n')
   return Instance(f)
def cost(w,V):
   L=1;c=0
   for x in w:
      _,o,p,q=V[x-1];c+=L*p+o*q;L+=o
   return c
def apply(a,slots,l,perm):
   b=list(a)
   for origin,destination in enumerate(perm):
      i=slots[origin]-1;j=slots[destination]-1;b[j:j+l]=a[i:i+l]
   return b
def run(f,I,a,slots,l,mode):
   req=f'{word(a)}\n{len(slots)} {l} {mode}\n{word(slots)}\n'.encode()
   r=subprocess.run(['bin/macroaffine-replay'],input=f.read_bytes()+req,capture_output=True,check=True,timeout=5)
   q=I.judge(r.stdout);yes,L,U,p,c,shift=map(int,r.stderr.decode().split()[1:])
   assert yes and q['valid'],(yes,L,U,q,r.stderr)
   return list(map(int,r.stdout.split())),q,[L,U,p,c,shift]
def residual(orig,a,slots,l,V):
   idx={x:i for i,x in enumerate(orig,1)}
   target={x:i for i,x in enumerate(a,1)}
   blocks=[tuple(orig[s-1:s+l-1])for s in slots]
   split={key:j for j,Z in enumerate(blocks)for key in Z}
   start=[target[Z[0]]for Z in blocks]
   P=[(sum(V[x-1][1]for x in Z),sum(V[x-1][2]for x in Z))for Z in blocks]
   det=lambda u,v:u[0]*v[1]-v[0]*u[1]
   u=[det(z,P[0])for z in P]
   outer=lambda j,x,p:sum((o*P[j][1])if idx[z]<p else (P[j][0]*r)
                   for z,(q,o,r,t)in enumerate(V,1)if z not in split)
   cost_fixed=sum(outer(j,Z,start[j])-outer(j,Z,slots[j])-(slots.index(start[j])-j)*u[j]for j,Z in enumerate(blocks))
   changed=sum(-det(P[i],P[j])+u[i]-u[j]for i in range(len(blocks))for j in range(i+1,len(blocks))if start[i]>start[j])
   assert cost(a,V)-cost(orig,V)==cost_fixed+changed
   return changed
n_exact=0;valid=0;all_cases=0
for trail in range(192):
   k=R.randrange(2,7);l=R.randrange(2,5);n=k*(l+2)+1;a=list(range(1,n+1));X=[2+j*(l+2)for j in range(k)]
   identity={x for s in X for x in range(s,s+l)}
   V=[];W=[(x,x)for x in a];A=[]
   for x in a:
      p=R.randrange(1,9001)
      o=R.randrange(50001)if trail%3==0 or x not in identity else (4*p+11)
      V.append((R.randrange(101),o,p,R.randrange(1,10001)))
   for s in X:
      for j in range(l):
         x=s+j
         W[x-1]=(R.randrange(X[0]+j,x+1),R.randrange(x,X[-1]+j+1))
         if j and R.random()<.72:A.append((x-1,x))
   E=[[R.randrange(101)for x in a]for y in a];Ri=[[f'{R.randrange(1001)/1000:.3f}'for x in a]for y in a]
   B=10**13;f=d/'last.in';I=data(f,n,B,V,E,Ri,A,W)
   root=I.judge(word(a).encode());m=trail%5
   solved=run(f,I,a,X,l,m)
   opts=[]
   for p in itertools.permutations(range(k)):
      w=apply(a,X,l,p);q=I.judge(word(w).encode());all_cases+=1
      if q['valid']:
         e=residual(a,w,X,l,V);valid+=1
         assert solved[2][0]<=e<=solved[2][1]
         opts.append(q)
   assert opts
   if trail%3!=0:
      assert solved[2][0]==solved[2][1]==0
      g=root['quality_milli']
      exact=lambda q:-q['cost']if m==0 else q['quality_milli']-g*(.000002*q['risk_milli']+[0,.31,1.,3.1,11.][m]*q['cost']/B)
      assert abs(exact(solved[1])-max(map(exact,opts)))<6e-6
      n_exact+=1
k=9;l=3;n=k*(l+2)+1;a=list(range(1,n+1));X=[2+j*(l+2)for j in range(k)]
ids={x:i for i,s in enumerate(X)for x in range(s,s+l)}
V=[]
for x in a:
    p=10000 if x not in ids else 100+8-ids[x]
    V.append((1,3*p+7,p,1))
target=max((apply(a,X,l,tuple(list(range(1,k))+[0])),apply(a,X,l,tuple([k-1]+list(range(k-1))))),key=lambda q:cost(q,V))
B=cost(target,V);assert B>=cost(a,V)
base=set(zip(a,a[1:]));best=set(zip(target,target[1:]))
G=[[100 if (x,y)in best else 94 if(x,y)in base else 0 for y in a]for x in a]
A=[];W=[(x,x)for x in a]
for s in X:
   for i in range(l):
      W[s+i-1]=(X[0]+i,X[-1]+i)
      if i:A.append((s+i-1,s+i))
f=d/'nine-macros.in';I=data(f,n,B,V,G,[[0]*n for _ in a],A,W)
Q=I.judge(word(target).encode());A0=I.judge(word(a).encode())
fixed=run(f,I,a,X,l,9)
blind=run(f,I,a,[],l,9)
assert fixed[0]==target and blind[0]==target and Q['cost']==B
cheapest=run(f,I,a,X,l,0)[1]['cost']
assert math.log(Q['quality_milli']/(Q['quality_milli']-6000))>(B-cheapest)/B
v=dict(domains=192,affine_exact=n_exact,nonaffine=192-n_exact,profiles=all_cases,legal_profiles=valid,
   wide=dict(n=n,blocks=k,length=l,moved=3*k,Cmin=cheapest,original=A0,goal=Q,delta=Q['score']-A0['score'],
      blind=blind[2],certified_nonlinear_in_given_blocks=True),
   scope='equal-length, disjoint nonadjacent macro sites retaining their internal task order, no dependency across selected macro task sets')
(d/'summary.json').write_text(json.dumps(v,indent=2)+'\n')
print(json.dumps(v),flush=True)
