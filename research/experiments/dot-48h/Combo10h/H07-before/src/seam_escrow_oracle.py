import json,random,re,subprocess,sys
from pathlib import Path
sys.path.insert(0,'bench_evidence')
from judge import Instance

q=Path('evidence/seam-escrow-proof');q.mkdir()
def word(v):return ' '.join(map(str,v))
R=random.Random(9510350581)
tests=0
for n in range(6,24):
 for j in range(29):
  x=list(range(n));R.shuffle(x);k=R.randint(2,n-4);O=[R.randrange(50001)for _ in x];P=[R.randrange(1,10001)for _ in x]
  G=[[R.randrange(100001)for u in x]for v in x];T=[[R.randrange(1001)for u in x]for v in x]
  def triple(a):return (sum(O[u]*P[v]for i,u in enumerate(a)for v in a[i+1:]),sum(G[u][v]for u,v in zip(a,a[1:])),sum(T[u][v]for u,v in zip(a,a[1:])))
  a=x[:k];b=x[k+2:];R.shuffle(a);R.shuffle(b)
  A=triple(x);B=triple(a+x[k:]);D=triple(x[:k+2]+b);E=triple(a+x[k:k+2]+b)
  assert all(A[i]+E[i]==B[i]+D[i]for i in range(3));tests+=1

n=6;A=list(range(1,n+1));x=[2,1,3,4,5,6];y=[1,2,3,4,6,5];t=[2,1,3,4,6,5]
O=[0,6,1,1,1,1,6];P=[0,2,2,2,2,2,2];L=1000
def fee(a):return L*sum(P)+sum(O)+sum(O[u]*P[v]for i,u in enumerate(a)for v in a[i+1:])
B=fee(A);assert fee(x)<B<fee(y) and fee(t)==B
W={(1,2):90,(2,3):90,(2,1):80,(1,3):80,(3,4):80,(4,5):50,(5,6):50,(4,6):100,(6,5):100}
raw=[(n,L,B)]+[(1,O[i],P[i],1)for i in A]+[[W.get((i,j),5)for j in A]for i in A]+[[0]*n for _ in A]+[(0,)]+[(1,2)]*2+[(3,3),(4,4)]+[(5,6)]*2
f=q/'both-regions.in';f.write_text('\n'.join(map(word,raw))+'\n');I=Instance(f)
stats={k:I.judge(word(v).encode())for k,v in [('baseline',A),('left_alone',x),('right_alone',y),('target',t)]}
assert stats['left_alone']['score']<stats['baseline']['score']<stats['target']['score']and not stats['right_alone']['valid']
for mode in (0,1):
 v=subprocess.run(['bin/seamescrow-replay'],input=f.read_text()+word(A)+f'\n2 {mode} 60\n',capture_output=True,text=True,check=True,timeout=3)
 z=I.judge(v.stdout.encode());assert z['valid']
 if not mode:assert z['score']==stats['baseline']['score']
 else:assert z==stats['target']and int(re.search('borrowed (\d+)',v.stderr)[1])>0
 stats['mode_'+str(mode)]={'trace':v.stderr.strip(),'result':z}
(q/'results.json').write_text(json.dumps({'algebra_checked':tests,'positive':stats},indent=2)+'\n');print(json.dumps(stats,indent=2))
