import itertools as T, json, random, subprocess, sys
from pathlib import Path
sys.path.insert(0,'bench_evidence')
from judge import Instance

out=Path(sys.argv[1]if len(sys.argv)>1 else 'evidence/slottrellis-proof');out.mkdir()
R=random.Random(7649825071811)
def word(v):return ' '.join(map(str,v))
def encode(f,J,O,P,Q,S,R,arcs,windows,B):
 z=[(len(J),3,B)]+list(zip(Q,O,P,[1]*len(J)))+S+R+[(len(arcs),)]+arcs+windows
 f.write_text('\n'.join(map(word,z))+'\n')
def solve(f,A,B,C):
 p=subprocess.run(['bin/slottrellis-replay'],input=f.read_text()+word(A)+'\n'+word(B)+'\n'+word(C)+'\n13 0 200\n',capture_output=True,text=True,check=True,timeout=10)
 I=Instance(f);parents=[I.judge(word(x).encode())for x in (A,B,C)];assert all(r['valid']for r in parents)
 best=max(parents,key=lambda x:x['score']);
 z=I.judge(p.stdout.encode())if p.stdout else best
 assert z['valid'],(z,p.stderr)
 return z,parents,p.stderr.strip()

rows=[];wins=0
for i in range(170):
 n=R.randrange(5,11);J=list(range(1,n+1));A=J[:];R.shuffle(A);B=A[:];C=A[:]
 markers=sorted({0,n,*[R.randrange(1,n)for _ in range(i%3)]})
 for x,y in zip(markers,markers[1:]):
  b=A[x:y];c=b[:];R.shuffle(b);R.shuffle(c);B[x:y]=b;C[x:y]=c
 if A==B==C:continue
 axis=[{x:i for i,x in enumerate(z)}for z in (A,B,C)]
 arcs=[(x,y)for x in J for y in J if all(z[x]<z[y]for z in axis) and R.random()<.15]
 windows=[(R.randint(1,min(z[x]+1 for z in axis)),R.randint(max(z[x]+1 for z in axis),n))for x in J]
 O=[R.randrange(50001)for _ in J];P=[R.randrange(1,10001)for _ in J];Q=[R.randrange(101)for _ in J]
 S=[[R.randrange(101)for _ in J]for _ in J];E=[[R.randrange(1001)/1000 for _ in J]for _ in J]
 def fee(z):return sum(3*P[x-1]+O[x-1]for x in J)+sum(O[x-1]*P[y-1]for j,x in enumerate(z)for y in z[j+1:])
 f=out/'last.in';encode(f,J,O,P,Q,S,E,arcs,windows,max(map(fee,(A,B,C)))+(R.randrange(800000)if i%2 else 0));I=Instance(f)
 opts=[tuple(dict.fromkeys(z))for z in zip(A,B,C)];perms=0;best=-1
 def dfs(t,seen,path):
  global perms,best
  if t==n:
    z=I.judge(word(path).encode());perms+=z['valid'];best=max(best,z['score']);return
  for x in opts[t]:
    if x not in seen:
     seen.add(x);path.append(x);dfs(t+1,seen,path);path.pop();seen.remove(x)
 dfs(0,set(),[])
 sc,parents,trace=solve(f,A,B,C)
 assert abs(sc['score']-best)<1e-8,(i,n,perms,A,B,C,parents,best,sc,trace)
 records=dict(n=n,trial=i,legal_perms=perms,trace=trace,score=sc['score'],base=max(z['score']for z in parents));rows.append(records)
 wins+=records['score']>records['base']+1e-10

n=500;A=list(range(1,n+1));B=A[:];C=A[:];target=A[:]
for j in range(0,n-2,3):
 x,y,z=A[j:j+3];B[j:j+3]=[y,z,x];C[j:j+3]=[z,x,y];target[j:j+3]=[x,z,y]
G=set(zip(target,target[1:]));S=[[100 if(x,y)in G else 42 for y in A]for x in A];E=[[0]*n for x in A]
f=out/'all-three.in';encode(f,A,[1]*n,[1]*n,[1]*n,S,E,[],[(1,n)]*n,3*n+n*(n+1)//2)
z,p,trace=solve(f,A,B,C);ideal=Instance(f).judge(word(target).encode());assert z==ideal
assert all(any(target[i] not in(x[i],y[i])for i in range(n))for x,y in T.combinations((A,B,C),2))
answer={'exhaustive_count':len(rows),'wins':wins,'three_source_only':{'result':z,'parents':p,'trace':trace},'raw':rows}
(out/'results.json').write_text(json.dumps(answer,indent=2)+'\n');del answer['raw'];print(json.dumps(answer,indent=2))
