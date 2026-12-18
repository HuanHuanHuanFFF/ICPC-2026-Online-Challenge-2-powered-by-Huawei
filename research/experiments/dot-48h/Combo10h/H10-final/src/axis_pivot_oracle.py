"""Physical evidence for the exact small minority-axis exception model; no online data."""
from pathlib import Path
import hashlib,itertools,json,math,random,subprocess,sys
sys.path.insert(0,'bench_evidence')
from judge import Instance
D=Path('evidence/axis-pivot-proof');D.mkdir(exist_ok=True,parents=True)
W=lambda x:' '.join(map(str,x))
def phys(a,V):
 h=1;c=0
 for x in a:
   _,o,p,q=V[x-1];c+=p*h+o*q;h+=o
 return c
def save(f,a,V,S,R,A,T,B):
 f.write_text('\n'.join(map(W,[(len(a),1,B),*V,*S,*R,(len(A),),*A,*T]))+'\n')
 return Instance(f)
def make(a,l,r,k,m,mask):
 b=a.copy()
 for i in range(m):
   if not(mask>>i&1):continue
   x=l+i*k-1;y=r+i*k-1;b[x:x+k],b[y:y+k]=a[y:y+k],a[x:x+k]
 return b
def moments(V,g):
 l,r,k,m=g
 def v(t):
   s=V[t-1:t-1+k];return tuple(sum(x[i]for x in s)for i in (1,2))
 return [(u[0]-q[0],u[1]-q[1]) for i in range(m) for u,q in [(v(r+i*k),v(l+i*k))]]
def test(f,I,a,g=None,model='axispivot'):
 z=subprocess.run(['bin/'+model+'-replay'],input=f.read_bytes()+(W(a)+'\n'+(W(g)if g else'0')+'\n').encode(),
   capture_output=True,check=True,timeout=4)
 q=I.judge(z.stdout); assert q['valid'],(q,z.stderr)
 return q,list(map(int,z.stdout.split())),z.stderr.decode().split()
def det(u,v):return u[0]*v[1]-v[0]*u[1]
R=random.Random(768034927194)
total=legal=exact=pivots=saved=nonadd=refused=0
for t in range(220):
 k=R.randrange(1,4);m=R.randrange(6,9);p=R.randrange(3,9800)
 l=R.randrange(1,4);r=l+m*k+R.randrange(6);n=r+m*k+R.randrange(4)
 a=list(range(1,n+1));g=(l,r,k,m)
 V=[(R.randrange(101),R.randrange(1,50001),p,R.randrange(1,10001))for x in a]
 where=R.sample(range(m),1+t%2)
 for z in where:
   i=r-1+z*k;Q,O,P,Dq=V[i];V[i]=Q,O,p+R.randrange(1,111),Dq
 phases=moments(V,g)
 G=[[R.randrange(101)for x in a]for y in a]
 E=[[f'{R.randrange(1001)/1000:.3f}'for x in a]for y in a]
 by={x:(x-l)//k if l<=x<l+m*k else (x-r)//k if r<=x<r+m*k else -8 for x in a}
 pairs=[(x,y)for x,y in itertools.combinations(a,2)if
  min(by[x],by[y])>=0 and (l<=x<l+m*k)==(l<=y<l+m*k)
  and (abs(by[x]-by[y])<=1 or {by[x],by[y]}=={0,m-1} or by[x]in where or by[y]in where)
  and R.random()<.045]
 if t%3==0:
    # Some independent spans have no movable task; those fee directions mustn't
    # enter the axis detection in prepare().
    fixed={x for x in a if by[x]==m-1 and by[x]not in where}
 else:fixed=set()
 T=[(x,x)if x in fixed else(1,n)for x in a]
 f=D/'last.in';B=phys(a,V)+R.randrange(200000000)
 I=save(f,a,V,G,E,pairs,T,B)
 forms=[make(a,*g,i)for i in range(1<<m)]
 vals=[phys(b,V)for b in forms];base=vals[0]
 one=[vals[1<<i]-base for i in range(m)]
 fee_delta=[[det(phases[i],phases[j])for j in range(m)]for i in range(m)]
 for mask,truth in enumerate(vals):
   b=[i for i in range(m)if mask>>i&1]
   pred=base+sum(one[i]for i in b)+sum(fee_delta[i][j]for i,j in itertools.combinations(b,2))
   assert pred==truth,(t,mask,truth,pred)
 candidates=[I.judge(W(b).encode())for b in forms]
 good=[v for v in candidates if v['valid']]
 z,y,log=test(f,I,a,g);assert abs(z['score']-max(v['score']for v in good))<2.e-10,(t,z,log)
 if int(log[3])==0:refused+=1
 total+=len(forms);legal+=len(good);exact+=int(log[3])
 pivots+=int(log[9])>0;saved+=int(log[12]);nonadd+=any(d for row in fee_delta for d in row)
m=250;n=500;g=(1,251,1,m);a=list(range(1,n+1));mask=(1<<m)-1
top=make(a,*g,mask)
V=[(24,30000,7010,10000)for _ in a];piv=(60,189)
for i in range(m):
   Q,o,p,q=V[m+i]
   V[m+i]=Q,o+(1 if i%3 else -1),p+((1 if i==piv[0] else -2)if i in piv else 0),q
G=[[0]*n for _ in a];E=[[0]*n for _ in a]
for w in (a,top):
 for x,y in zip(w,w[1:]):G[x-1][y-1]=70
G[n-1][0]=100
# Long edge touches only pivot on one side of the constraint.
A=[(61,119),(159,190)]
base=phys(a,V);finish=phys(top,V);B=max(base,finish);f=D/'wide500.in'
I=save(f,a,V,G,E,A,[(1,n)]*n,B)
v=moments(V,g)
du=[phys(make(a,*g,1<<i),V)-base for i in range(m)]
nbr=[det(v[i],v[j])for i,j in itertools.combinations(range(m),2)]
assert any(nbr)and finish==base+sum(du)+sum(nbr)
floor=base+sum(min(0,u)for u in du)+sum(min(0,u)for u in nbr)
fixed=24*n;oldg=fixed+70*(n-1)
# For any nonempty proper mask there is a changed adjacent bit, losing 2*70;
# the joining seam can add at most 30. This bound omits all DAG penalties.
max_proper_log=math.log((oldg-110)/oldg)+(base-floor)/B
assert max_proper_log<0,max_proper_log
for _ in range(200):
   x=R.getrandbits(m);b=[i for i in range(m)if x>>i&1]
   l=base+sum(du[i]for i in b)+sum(det(v[i],v[j])for i,j in itertools.combinations(b,2))
   assert l==phys(make(a,*g,x),V)
q,b,t=test(f,I,a,g);assert b==top and int(t[3])==1 and int(t[6])==2 and int(t[7])==4 and int(t[12])>0,(b,t)
y,c,blind=test(f,I,a)
old,aa,oldtrace=test(f,I,a,model='collinearswitch')
assert c==top and aa!=top and int(blind[9])>0,(blind,oldtrace)
root=I.judge(W(a).encode());assert q['score']>root['score']
stats=dict(tiny=dict(tested=220,complete_scopes=exact,refused=refused,physical_states=total,legal=legal,nonparallel_domains=nonadd,
                     certified_pivot_scopes=pivots,nonlocal_pivot_propagations=saved),
           wide=dict(C0=base,C1=finish,B=B,positive=True,m=250,proper_log_upper=max_proper_log,
                     two_direction_exceptions=len(piv),n_nonzero_pair_terms=sum(d!=0 for d in nbr),
                     fee_polynomial_passed=200,conditioned=t,blind=blind,old_blind=oldtrace,
                     target=q['score'],old_root=root['score'],old_aligned=old['score'],
                     hash=hashlib.sha256(f.read_bytes()).hexdigest()))
(D/'summary.json').write_text(json.dumps(stats,indent=2)+'\n');print(json.dumps(stats),flush=True)
