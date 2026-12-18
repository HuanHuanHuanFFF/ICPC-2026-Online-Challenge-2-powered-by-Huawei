"""Verify nonaligned pair geometry physically against exhaustive truth and the old aligned menu."""
from pathlib import Path
import hashlib,itertools,json,sys,subprocess,random,math
sys.path.insert(0,'bench_evidence')
from judge import Instance
D=Path('evidence/permuted-bands-proof');D.mkdir(exist_ok=True,parents=True)
R=random.Random(1524433029)
word=lambda x:' '.join(map(str,x))
def fee(a,V):
 z=1;c=0
 for x in a:
    _,o,p,q=V[x-1];c+=p*z+o*q;z+=o
 return c
def put(f,n,B,V,G,Ri,A,W):
 f.write_text('\n'.join(map(word,[(n,1,B),*V,*G,*Ri,(len(A),),*A,*W]))+'\n');return Instance(f)
def toggle(a,l,r,k,m,mode,bit):
 b=a.copy()
 for i in range(m):
    if bit>>i&1:
       j=m-1-i if mode==1 else ((i+2)%m if mode==2 else i)
       x=l+i*k-1;y=r+j*k-1
       b[x:x+k],b[y:y+k]=a[y:y+k],a[x:x+k]
 return b
def run(f,I,a,h=None,which='permutedbands'):
 z=subprocess.run(['bin/'+which+'-replay'],input=f.read_bytes()+(word(a)+'\n'+(word(h)if h else '0')+'\n').encode(),
    capture_output=True,check=True,timeout=5)
 q=I.judge(z.stdout);assert q['valid'],(f,q,z.stderr)
 return q,list(map(int,z.stdout.split())),z.stderr.decode().split()
total=legal=cert=0
for i in range(220):
 k=R.randrange(1,3);m=R.randrange(3,8);mode=1+i%2
 l=R.randrange(1,5);r=l+k*m+R.randrange(5);n=r+k*m+R.randrange(4)
 a=list(range(1,n+1));V=[(R.randrange(101),R.randrange(50001),R.randrange(1,10001),R.randrange(1,10001))for _ in a]
 G=[[R.randrange(101)for _ in a]for _ in a]
 R0=[[f'{R.randrange(1001)/1000:.3f}'for _ in a]for _ in a]
 A=[(x,y)for x in a for y in a[x:]if R.random()<.028]
 W=[(R.randint(1,x),R.randint(x,n))if i%3 else(1,n)for x in a]
 f=D/'last.in';I=put(f,n,fee(a,V)+R.randrange(100000),V,G,R0,A,W)
 rows=[I.judge(word(toggle(a,l,r,k,m,mode,bit)).encode())for bit in range(1<<m)]
 ok=[q for q in rows if q['valid']];assert ok
 q,b,t=run(f,I,a,(l,r,k,m,mode))
 assert abs(q['score']-max(x['score']for x in ok))<2e-10,(i,t)
 total+=len(rows);legal+=len(ok);cert+=int(t[3])>0
wide=[]
for n,l,r,k,m,mode in [(177,17,118,1,14,1),(324,23,237,2,12,2)]:
 a=list(range(1,n+1));target=toggle(a,l,r,k,m,mode,(1<<m)-1)
 pos={x:i for i,x in enumerate(target,1)}
 W=[(min(x,pos[x]),max(x,pos[x]))for x in a]
 E=[[0]*n for _ in a];R0=[[0]*n for _ in a]
 V=[(4,100,1,1000)for x in a]
 for x,y in zip(a,a[1:]):E[x-1][y-1]=70
 for x,y in zip(target,target[1:]):E[x-1][y-1]=70
 for left,tail in ((l-1,l+k*m-1),(r-1,r+k*m-1)):
    E[target[left-1]-1][target[left]-1]=100
    E[target[tail-1]-1][target[tail]-1]=100
 f=D/(f'mode-{mode}.in');I=put(f,n,fee(a,V),V,E,R0,[],W)
 base=I.judge(word(a).encode());w=I.judge(word(target).encode())
 assert w['valid']and base['valid']and w['score']>base['score']
 vals=[I.judge(word(toggle(a,l,r,k,m,mode,mask)).encode())for mask in range(1,(1<<m)-1)]
 hits=sum(x['valid']and x['score']>=base['score']for x in vals)
 y,z,t=run(f,I,a,(l,r,k,m,mode));assert z==target
 q,blind,t1=run(f,I,a)
 old,o,t0=run(f,I,a,which='bandswitch')
 assert o!=target
 wide.append(dict(mode=mode,n=n,proposal=[l,r,k,m,mode],root=base['score'],old=old['score'],exact=y['score'],
       f_blind=q['score'],f_hit=blind==target,f_conditioned=z==target,
       n_subset=len(vals),nonlosing_proper=hits,trace_conditioned=t,trace_blind=t1,trace_old=t0,
       sha256=hashlib.sha256(f.read_bytes()).hexdigest()))
zz=dict(tiny_active=220,physical_states=total,legal_states=legal,complete=cert,wide=wide)
(D/'summary.json').write_text(json.dumps(zz,indent=2)+'\n');print(json.dumps(zz),flush=True)
