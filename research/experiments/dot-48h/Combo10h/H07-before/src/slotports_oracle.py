import json,random,subprocess,sys
from pathlib import Path
sys.path.insert(0,'bench_evidence')
from judge import Instance

R=random.Random(50409773492);p=Path('evidence/slotports-proof');p.mkdir()
def word(x):return ' '.join(map(str,x))
N=0
for n in range(5,31):
 for trial in range(45):
  A=list(range(n));R.shuffle(A);O=[R.randrange(50001)for x in A];P=[R.randrange(1,10001)for x in A];i,j=sorted(R.sample(range(n),2));x,y=A[i],A[j]
  def C(a):return sum(O[x]*P[y]for i,x in enumerate(a)for y in a[i+1:])
  d=O[y]*P[x]-O[x]*P[y]+(O[y]-O[x])*sum(P[z]for z in A[i+1:j])+(P[x]-P[y])*sum(O[z]for z in A[i+1:j]);q=A[:];q[i],q[j]=q[j],q[i]
  assert C(q)-C(A)==d;N+=1

n=39;A=list(range(1,n+1));B=A[:];B[1],B[3]=B[3],B[1];B[4],B[6]=B[6],B[4]
M={(x,y):78 for x,y in zip(A,A[1:])}
for x,y in zip(B,B[1:]):M.setdefault((x,y),78)
M[2,5]=4;M[4,7]=4;M[2,7]=100
c=100*n+n*(n+1)//2
raw=[(n,100,c)]+[(1,1,1,1)]*n+[[M.get((x,y),0)for y in A]for x in A]+[[0]*n]*n+[(0,)]+[(1,n)]*n
f=p/'new-ports.in';f.write_text('\n'.join(map(word,raw))+'\n');K=Instance(f)
def S(z):return K.judge(word(z).encode())
meta={'cost_checks':N,'parent':S(A),'target':S(B),'arms':{}}
for mode in range(3):
 v=subprocess.run(['bin/slotports-replay'],input=f.read_text()+(word(A)+'\n')*3+f'10 0 190 {mode}\n',capture_output=True,text=True,check=True,timeout=8)
 z=K.judge(v.stdout.encode())if v.stdout else None
 if z:assert z['valid']
 meta['arms'][mode]={'result':z,'trace':v.stderr.strip()}
(p/'result.json').write_text(json.dumps(meta,indent=2)+'\n');print(json.dumps(meta,indent=2))
