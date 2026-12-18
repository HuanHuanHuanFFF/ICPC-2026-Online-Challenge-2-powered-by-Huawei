"""Independent complete physical truths for the quotient and a three-SCC wider witness."""
from pathlib import Path
import hashlib,itertools,json,random,subprocess,sys,math
sys.path.insert(0,'bench_evidence')
from judge import Instance
D=Path('evidence/quotient-closure-proof');D.mkdir(exist_ok=True,parents=True)
R=random.Random(908284895479)
def W(a):return ' '.join(map(str,a))
def fee(a,V):
 h=1;c=0
 for x in a:
  _,o,p,q=V[x-1];c+=p*h+o*q;h+=o
 return c
def save(f,n,V,S,E,A,T,B):
 f.write_text('\n'.join(map(W,[(n,1,B),*V,*S,*E,(len(A),),*A,*T]))+'\n')
 return Instance(f)
def w(a,g,mask):
 l,r,k,m=g;b=a.copy()
 for t in range(m):
  if mask>>t&1:
   i=l+t*k-1;j=r+t*k-1
   b[i:i+k],b[j:j+k]=a[j:j+k],a[i:i+k]
 return b
def run(f,I,a,geom=None,kind='quotientclosure'):
 s=W(a)+'\n'+(W(geom)+' 0' if geom else'0 0 0 0 0')+'\n'
 z=subprocess.run(['bin/'+kind+'-replay'],input=f.read_bytes()+s.encode(),check=True,capture_output=True,timeout=5)
 q=I.judge(z.stdout);assert q['valid']
 return q,list(map(int,z.stdout.split())),z.stderr.decode().splitlines()
words=feas=solved=found=0;cnt=0
for i in range(180):
 k=R.randrange(1,4);m=R.randrange(4,9);l=R.randrange(1,4);r=l+m*k+R.randrange(4);n=r+m*k+R.randrange(3)
 a=list(range(1,n+1));g=(l,r,k,m)
 V=[(R.randrange(101),R.randrange(50001),R.randrange(1,10001),R.randrange(1,10001))for _ in a]
 S=[[R.randrange(101)for _ in a]for _ in a];E=[[f'{R.randrange(1001)/1000:.3f}'for _ in a]for _ in a]
 A=[(x,y)for x,y in itertools.combinations(a,2)if R.random()<.049]
 T=[(R.randrange(1,x+1),R.randrange(x,n+1)) if i%3==0 else (1,n)for x in a]
 f=D/'last.in';I=save(f,n,V,S,E,A,T,fee(a,V)+R.randrange(1,423444033))
 phys=[I.judge(W(w(a,g,b)).encode())for b in range(1<<m)]
 valid=[q for q in phys if q['valid']]
 q,b,t=run(f,I,a,g)
 assert abs(q['score']-max(q['score']for q in valid))<3e-10,(i,q,t)
 s=list(map(int,t[0].split()[1:]))
 assert s[1]==1,(i,s,t)
 cnt+=1;words+=len(phys);feas+=len(valid);solved+=s[1];found+=s[2]
wide=[]
for n,split in [(240,[40,40,40]),(500,[81,82,87])]:
 m=n//2;a=list(range(1,n+1));g=(1,m+1,1,m)
 top=w(a,g,(1<<m)-1)
 V=[(24,30000+R.randrange(-100,101),7000+R.randrange(-15,16),10000)for _ in a]
 S=[[0]*n for _ in a];E=[[0]*n]*n
 for b in (a,top):
  for x,y in zip(b,b[1:]):S[x-1][y-1]=70
 S[n-1][0]=100
 A=[];mask=[];u=1
 for k in split:
  A.extend((i,i+1)for i in range(u,u+k-1))
  A.append((u+m,u+k-1+m))
  mask.append(((1<<k)-1)<<(u-1));u+=k
 assert u==m+1
 f=D/f'multi-{n}.in'
 B=max(fee(w(a,g,fun),V)for fun in [sum(mask[i]for i in range(3)if u>>i&1)for u in range(8)])
 I=save(f,n,V,S,E,A,[(1,n)for _ in a],B)
 rs=[I.judge(W(w(a,g,sum(mask[i]for i in range(3)if j>>i&1))).encode())for j in range(8)]
 assert all(u['valid']for u in rs) and rs[-1]['score']>rs[0]['score'] and all(r['score']<rs[0]['score']for r in rs[1:-1])
 old,p,oldtrace=run(f,I,a,g,kind='implicationclosure')
 q,b,t=run(f,I,a,g)
 blind,v,bb=run(f,I,a)
 assert b==top and v==top and p==a and int(t[0].split()[4])==3 and int(t[0].split()[5])==7,(n,t,bb,oldtrace)
 wide.append(dict(n=n,physics_variables=m,quotient_sizes=split,truth_count=8,
      scores=[x['score']for x in rs],full=q['score'],blind=blind['score'],old=old['score'],
      trace=t,blind_trace=bb,old_trace=oldtrace,hash=hashlib.sha256(f.read_bytes()).hexdigest()))
s=dict(tiny=cnt,physical_words=words,legal=feas,complete=solved,accepted=found,wide=wide)
(D/'summary.json').write_text(json.dumps(s,indent=2)+'\n');print(json.dumps(s),flush=True)
