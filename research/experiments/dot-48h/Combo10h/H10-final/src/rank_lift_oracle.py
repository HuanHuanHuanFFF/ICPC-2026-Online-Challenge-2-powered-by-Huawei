"""Check original-budget legality is preserved by necessary rank narrowing, including all-open width."""
from pathlib import Path
import hashlib,itertools,json,math,random,subprocess,sys
sys.path.insert(0,'bench_evidence')
from judge import Instance
D=Path('evidence/rank-lift-proof');D.mkdir(exist_ok=True,parents=True)
G=random.Random(755139023)
word=lambda x:' '.join(map(str,x))
def fee(a,V):
 z=1;c=0
 for i in a:
    _,o,p,q=V[i-1];c+=z*p+o*q;z+=o
 return c
def put(f,n,B,V,E,R,A,W):
 f.write_text('\n'.join(map(word,[(n,1,B),*V,*E,*R,(len(A),),*A,*W]))+'\n')
 return Instance(f)
full=valid=ready=changed=0
for test in range(270):
 n=G.randrange(3,9);ids=list(range(1,n+1));h=ids.copy();G.shuffle(h)
 V=[(G.randrange(100),G.randrange(30),G.randrange(1,9),G.randrange(1,8))for _ in ids]
 A=[(x,y)for i,x in enumerate(h)for y in h[i+1:]if G.random()<.21];W=[(1,n)]*n
 for i,x in enumerate(h,1):
    if test%4:W[x-1]=(G.randint(1,i),G.randint(i,n))
 E=[[G.randrange(101)for _ in ids]for _ in ids];R=[[0]*n for _ in ids]
 def legal(z):
    p={x:i for i,x in enumerate(z,1)}
    return all(p[x]<p[y]for x,y in A)and all(l<=p[x]<=r for x,(l,r) in enumerate(W,1))
 words=[(w,fee(w,V))for w in itertools.permutations(ids)if legal(w)]
 B=min(c for _,c in words)+G.randrange(14)
 f=D/'last.in';I=put(f,n,B,V,E,R,A,W)
 z=subprocess.run(['bin/rankliftexact-audit'],input=f.read_bytes(),capture_output=True,check=True,timeout=2)
 lines=z.stdout.decode().strip().splitlines()
 full+=math.factorial(n)
 if lines[0]=='0':continue
 ready+=1;after=[tuple(map(int,s.split()))for s in lines[1:]]
 changed+=sum(l>u or r<v for (l,r),(u,v)in zip(after,W))
 assert len(after)==n
 for w,c in words:
    if c>B:continue
    valid+=1
    assert all(after[x-1][0]<=i<=after[x-1][1]for i,x in enumerate(w,1)),(test,w,after,c,B)
wide=[]
for kind,n in [('one-adjacent-cross',499),('equal-ratio-bands',480),('singleton-regions',497)]:
 a=list(range(1,n+1));b=a.copy()
 if kind=='equal-ratio-bands':
    V=[(3,90*(x//4),1,1)for x in range(n)]
    b=sum((list(range(i+3,i-1,-1))for i in range(1,n+1,4)),[])
 else:
    V=[(5,x,1,1)for x in a]
    if kind=='one-adjacent-cross':b[210],b[211]=b[211],b[210]
 C=fee(a,V);B=C+(7 if kind=='equal-ratio-bands'else (1 if kind=='one-adjacent-cross'else 0))
 assert fee(b,V)<=B
 E=[[0]*n for _ in a];R=[[0]*n for _ in a]
 for x,y in zip(b,b[1:]):E[x-1][y-1]=100
 f=D/(kind+'.in');I=put(f,n,B,V,E,R,[],[(1,n)]*n)
 if kind=='one-adjacent-cross':
    for i in range(n-1):
       w=a.copy();w[i],w[i+1]=w[i+1],w[i]
       assert I.judge(word(w).encode())['valid']
 old=subprocess.run(['bin/truescorefrontier-replay'],input=f.read_bytes(),capture_output=True,timeout=3,check=True)
 assert not old.stdout
 q=subprocess.run(['bin/rankliftexact-replay'],input=f.read_bytes(),capture_output=True,timeout=3,check=True)
 z=I.judge(q.stdout);m=q.stderr.decode().split()
 assert z['valid']and list(map(int,q.stdout.split()))==b and m[2]=='1',(kind,z,m)
 wide.append(dict(kind=kind,input_sha256=hashlib.sha256(f.read_bytes()).hexdigest(),n=n,
       original_width=n,final_width=int(m[5]),budget=B,actual=z['cost'],certified=True,
       all_cuts_mutable=kind=='one-adjacent-cross',trace=m))
report=dict(small_requested=270,narrowing_possible=ready,physical_permutations=full,budget_words_preserved=valid,interval_improvements=changed,wide=wide)
(D/'summary.json').write_text(json.dumps(report,indent=2)+'\n');print(json.dumps(report),flush=True)
