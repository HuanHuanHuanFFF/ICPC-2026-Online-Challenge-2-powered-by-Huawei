"""Blind full-width binary band family plus independent exhaustive physical small control."""
from pathlib import Path
import hashlib,itertools,json,sys,subprocess,random
sys.path.insert(0,'bench_evidence')
from judge import Instance
D=Path('evidence/collinear-switch-proof');D.mkdir(exist_ok=True,parents=True)
R=random.Random(9874313567);word=lambda x:' '.join(map(str,x))
def fee(a,V):
 h=1;c=0
 for x in a:
   _,o,p,q=V[x-1];c+=p*h+o*q;h+=o
 return c
def write(f,n,B,V,G,Risk,A,W):
 f.write_text('\n'.join(map(word,[(n,1,B),*V,*G,*Risk,(len(A),),*A,*W]))+'\n')
 return Instance(f)
def perm(a,l,r,k,m,mask):
 b=a.copy()
 for j in range(m):
   if mask>>j&1:
     x=l+j*k-1;y=r+j*k-1
     b[x:x+k],b[y:y+k]=a[y:y+k],a[x:x+k]
 return b
def run(f,I,a,p=None):
 r=subprocess.run(['bin/collinearswitch-replay'],
      input=f.read_bytes()+(word(a)+'\n'+(word(p)if p else '0')+'\n').encode(),
      capture_output=True,check=True,timeout=4)
 z=I.judge(r.stdout);t=r.stderr.decode().split();v=list(map(int,r.stdout.split()))
 assert z['valid']and t[0]=='COLLINEARCASE',(z,t)
 return z,v,t
def j(I,w):return I.judge(word(w).encode())
stats=dict(small=0,physical_states=0,legal_states=0,chosen=0,strict_budget_domains=0,nonzero_cost_domains=0)
for trial in range(220):
 k=R.randrange(1,4);m=R.randrange(3,9);l=R.randrange(1,5);r=l+k*m+R.randrange(6);n=r+k*m+R.randrange(5)
 a=list(range(1,n+1));P=R.randrange(1,10001)
 # Alternating series include nonzero additive switch fees and zero fee differences.
 if trial%7:
   V=[(R.randrange(101),R.randrange(50001),P,R.randrange(1,10001))for x in a]
 else:
   V=[(R.randrange(101),2*R.randrange(5001),1,R.randrange(1,10001))for x in a]
   V=[(g,o,o//2+1,q)for g,o,p,q in V]
 G=[[R.randrange(101)for y in a]for x in a]
 Risk=[[f'{R.randrange(1001)/1000:.3f}'for y in a]for x in a]
 W=[(R.randrange(1,x+1),R.randrange(x,n+1))if trial%4==0 else (1,n)for x in a]
 pos={x:(x-l)//k if l<=x<l+m*k else (x-r)//k if r<=x<r+m*k else -8 for x in a}
 A=[(x,y)for x,y in itertools.combinations(a,2)if
    (min(pos[x],pos[y])<0 or abs(pos[x]-pos[y])<=1 or {pos[x],pos[y]}=={0,m-1})and R.random()<.024]
 B=fee(a,V)+R.randrange(2000000)
 f=D/'last.in';I=write(f,n,B,V,G,Risk,A,W)
 words=[perm(a,l,r,k,m,mask)for mask in range(1<<m)]
 rows=[j(I,b)for b in words];good=[v for v in rows if v['valid']]
 fs=[fee(b,V)for b in words]
 vals=[fs[1<<h]-fs[0]for h in range(m)]
 assert all(x==fs[0]+sum(vals[h]for h in range(m)if mask>>h&1)for mask,x in enumerate(fs))
 q,b,t=run(f,I,a,(l,r,k,m));z=max(v['score']for v in good)
 assert abs(q['score']-z)<2e-10,(trial,q,good,t)
 stats['small']+=1;stats['physical_states']+=len(words);stats['legal_states']+=len(good)
 stats['chosen']+=int(t[1]);stats['nonzero_cost_domains']+=any(vals)
 stats['strict_budget_domains']+=any(x>B for x in fs)
 assert int(t[3])==1,(trial,t)
# 250 simultaneous binary pairs. A mixed bit vector has some change along the
# open path graph. That change destroys 70 quality in both bands. The sole
# middle seam can gain at most 30, and both fees and risk are constant.
m=250;n=2*m;g=(1,m+1,1,m);a=list(range(1,n+1));all_mask=(1<<m)-1
target=perm(a,*g,all_mask);V=[(24,100,100,5)for x in a];risk=[[0]*n for x in a];S=[[0]*n for x in a]
for b in (a,target):
 for x,y in zip(b,b[1:]):S[x-1][y-1]=70
S[n-1][0]=100
wide=D/'whole250.in';I=write(wide,n,fee(a,V),V,S,risk,[],[(1,n)]*n)
# Verify the local bounds independently at each internal pair and the seam.
check=[]
for k in range(m-1):
 ss=[]
 for f,t in itertools.product(range(2),repeat=2):
   w=perm(a,*g,(f<<k)|(t<<(k+1)))
   s=S[w[k]-1][w[k+1]-1]+S[w[m+k]-1][w[m+k+1]-1];ss.append(s)
   assert s==(140 if f==t else 0),(k,f,t,s)
 check.append(ss)
seam=[S[(m if not f else n)-1][(m+1 if not t else 1)-1]for f,t in itertools.product(range(2),repeat=2)]
assert seam==[70,0,0,100],seam
r=j(I,a);y=j(I,target);assert y['score']>r['score']
q,b,t=run(wide,I,a,g);assert b==target and int(t[3])==1
v,h,blind=run(wide,I,a);assert h==target and int(blind[3])>0
stats['whole250']=dict(n=n,representation=g,conditioned=t,blind=blind,both_target=True,
  exactly_root_and_all_nonlosing=True,proper_subsets=str((1<<m)-2),C=r['cost'],B=r['budget'],
  score_base=r['score'],score_joint=y['score'],proof_internal_pair_scores=check[0],proof_seam=seam,
  max_proper_quality_delta=-110,sha256=hashlib.sha256(wide.read_bytes()).hexdigest())
# A genuinely nonlocal order relation (first and third of 5) is a scope refusal.
n=10;a=list(range(1,n+1));V=[(1,1,1,1)]*n;G=[[1]*n for _ in a];f=D/'nonlocal.in'
I=write(f,n,fee(a,V),V,G,[[0]*n for _ in a],[(1,3)],[(1,n)]*n)
q,b,t=run(f,I,a,(1,6,1,5))
assert b==a and int(t[7])==1
stats['nonlocal_refused']=t
(D/'summary.json').write_text(json.dumps(stats,indent=2)+'\n');print(json.dumps(stats),flush=True)
