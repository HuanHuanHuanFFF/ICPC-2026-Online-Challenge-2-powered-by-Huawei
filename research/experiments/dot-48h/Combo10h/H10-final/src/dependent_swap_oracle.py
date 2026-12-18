"""Exhaust legal paired permutations with at least one precedence-infeasible single."""
from pathlib import Path
import hashlib,itertools,json,random,subprocess,sys
sys.path.insert(0,'bench_evidence')
from judge import Instance
D=Path('evidence/dependent-swap-proof');D.mkdir(exist_ok=True,parents=True)
R=random.Random(31903627481)
def W(x):return ' '.join(map(str,x))
def swap(a,p):
 b=a.copy()
 for i,j in p:b[i-1],b[j-1]=b[j-1],b[i-1]
 return b
def put(f,n,V,G,E,A,T,B):
 f.write_text('\n'.join(map(W,[(n,1,B),*V,*G,*E,(len(A),),*A,*T]))+'\n')
 return Instance(f)
def seq(f,b,I,exe='dependentswap'):
 z=subprocess.run(['bin/'+exe+'-replay'],input=f.read_bytes()+(W(b)+'\n0\n').encode(),check=True,capture_output=True,timeout=5)
 q=I.judge(z.stdout);assert q['valid'],(q,z.stderr)
 return q,list(map(int,z.stdout.split())),z.stderr.decode().split()
def fee(a,V):
 h=1;c=0
 for x in a:
  _,o,p,q=V[x-1];c+=p*h+o*q;h+=o
 return c
tot=0;hit=one=both=adj=nonzero=0
for trial in range(200):
 n=R.randrange(7,14);a=list(range(1,n+1))
 V=[(R.randrange(101),R.randrange(50001),R.randrange(1,10001),R.randrange(1,10001))for x in a]
 G=[[R.randrange(101)for x in a]for y in a]
 E=[[f'{R.randrange(1001)/1000:.3f}'for x in a]for y in a]
 A=[(x,y)for x,y in itertools.combinations(a,2)if R.random()<.14]
 T=[(R.randrange(1,x+1),R.randrange(x,n+1)) if trial%4==0 else (1,n)for x in a]
 B=fee(a,V)+R.randrange(100000000)
 path=D/'last.in';I=put(path,n,V,G,E,A,T,B)
 def deficit(p):
  w=swap(a,[p]);pos={x:t for t,x in enumerate(w)}
  return any(pos[x]>pos[y]for x,y in A)
 ok={(l,r):deficit((l,r))for l,r in itertools.combinations(a,2)
       if T[l-1][0]<=r<=T[l-1][1]and T[r-1][0]<=l<=T[r-1][1]}
 base=I.judge(W(a).encode());high=base['score']
 for (x,xb),(y,yb)in itertools.combinations(ok.items(),2):
   if set(x)&set(y)or not(xb or yb):continue
   tot+=1
   z=I.judge(W(swap(a,[x,y])).encode())
   if z['valid']:
    (l,r),(s,t)=x,y
    assert l<s<r<t or s<l<t<r,(x,y,z)
    high=max(high,z['score']);adj+=min(abs(j-k)for j in x for k in y)==1
    both+=xb and yb;one+=xb!=yb
    fx=fee(swap(a,[x]),V);fy=fee(swap(a,[y]),V)
    nonzero+=z['cost']+base['cost']!=fx+fy
 q,b,log=seq(path,a,I);assert int(log[5])==1 and abs(q['score']-high)<2e-9,(trial,q,log,high)
 hit+=int(log[1])
wide=[]
for trial,(n,l,r,shift)in enumerate([(82,11,60,1),(176,19,107,2),(271,41,218,5),(500,40,344,1)]):
 a=list(range(1,n+1));x=(l,r);y=(l+shift,r+shift)
 V=[(35,22000,3000,9000)for _ in a]
 V[r-1]=(35,22000+trial,3000,9000)
 V[r+shift-1]=(35,22000,3000+trial,9000)
 G=[[0]*n for _ in a];Z=[[0]*n]*n
 A=[(l,l+shift),(r,r+shift)]
 for j,k in zip(a,a[1:]):G[j-1][k-1]=43
 top=swap(a,[x,y])
 for j,k in zip(top,top[1:]):G[j-1][k-1]=max(G[j-1][k-1],96 if k!=j+1 else 43)
 T=[(j,j)for j in a]
 for p,q in (x,y):T[p-1]=T[q-1]=(p,q)
 B=max(fee(a,V),fee(top,V));path=D/f'case-{trial}.in'
 I=put(path,n,V,G,Z,A,T,B)
 t=I.judge(W(top).encode());o=I.judge(W(a).encode())
 single=[I.judge(W(swap(a,[q])).encode())for q in (x,y)]
 assert t['valid']and o['valid']and all(not q['valid']for q in single)and t['score']>o['score']
 q,b,log=seq(path,a,I);old,c,z=seq(path,a,I,exe='laminarpack')
 assert b==top and c!=top and int(log[7])>=1,(trial,b,log,z)
 wide.append(dict(n=n,base=o['score'],joint=t['score'],fees=[o['cost'],t['cost'],B],delta=t['score']-o['score'],
       trace=log,old_trace=z,sha256=hashlib.sha256(path.read_bytes()).hexdigest(),both_singles_DAG_illegal=True))
all=dict(tiny=200,proof_forced_interlacing=True,physical_pairs=tot,valid_one_block=one,valid_both_block=both,valid_adjacent=adj,nonadditive=nonzero,winners=hit,witnesses=wide)
(D/'summary.json').write_text(json.dumps(all,indent=2)+'\n');print(json.dumps(all),flush=True)
