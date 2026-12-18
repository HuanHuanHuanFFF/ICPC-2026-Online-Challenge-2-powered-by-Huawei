import itertools as T, json, random, subprocess, sys
from pathlib import Path
sys.path.insert(0,'bench_evidence')
from judge import Instance

q=Path(sys.argv[1]if len(sys.argv)>1 else 'evidence/cyclefront-proof');q.mkdir()
def word(z):return ' '.join(map(str,z))
def gen(f,ids,O,P,Q,S,E,B,win,arcs,L=3):
 rows=[(len(ids),L,B)]+list(zip(Q,O,P,[1]*len(ids)))+S+E+[(len(arcs),)]+arcs+win
 f.write_text('\n'.join(map(word,rows))+'\n')
R=random.Random(318750147510)
kept=[];counts={}
def both(f,A,B,pool):
 z=Instance(f);n=z.n
 r0=z.judge(word(A).encode());r1=z.judge(word(B).encode());assert r0['valid'] and r1['valid']
 u=max(r0['score'],r1['score'])
 out={}
 for name in ('seampath','cyclefront'):
  exe=f'bin/{name}-replay';goal=max(z.judge(word(x).encode())['score']for x in pool[name]);assert goal+1e-13>=u
  p=subprocess.run([exe],input=f.read_text()+word(A)+'\n'+word(B)+'\n200 0\n',capture_output=True,text=True,check=True,timeout=10)
  score=z.judge(p.stdout.encode())if p.stdout else (r0 if r0['score']>=r1['score']else r1)
  assert score['valid'] and abs(score['score']-goal)<1e-8,(n,A,B,name,u,goal,score,p.stderr)
  out[name]=dict(goal=goal,gain=goal-u,trace=p.stderr.strip(),q=score)
  counts[name]=counts.get(name,0)+(goal>u+1e-10)
 return out

for trial in range(235):
 n=R.randrange(5,13);J=list(range(1,n+1));A=J[:];R.shuffle(A)
 starts=sorted(set([0,n]+[R.randrange(1,n)for _ in range(1+trial%4)]))
 B=A[:]
 for l,r in zip(starts,starts[1:]):
   z=A[l:r];R.shuffle(z);B[l:r]=z
 if A==B:continue
 p={z:i for i,z in enumerate(A)};b={z:i for i,z in enumerate(B)}
 pos=[sorted((p[x]+1,b[x]+1))for x in J];win=[(R.randint(1,h),R.randint(k,n))for h,k in pos]
 arcs=[(x,y)for x in J for y in J if p[x]<p[y]and b[x]<b[y]and R.random()<.11];O=[R.randrange(50001)for x in J];P=[R.randrange(1,10001)for x in J]
 Q=[R.randint(0,100)for x in J];S=[[R.randint(0,100)for y in J]for x in J];E=[[R.randrange(1001)/1000 for y in J]for x in J]
 C0=sum(3*P[x-1]+O[x-1]for x in J)
 def fee(z):return C0+sum(O[x-1]*P[y-1]for i,x in enumerate(z)for y in z[i+1:])
 f=q/'tiny.in';gen(f,J,O,P,Q,S,E,max(fee(A),fee(B))+R.randrange(7000000),win,arcs)
 starts=[k for k in range(n+1) if sorted(A[:k])==sorted(B[:k])]
 splice=[];cycle=[];visited=set()
 for i in range(n):
  if i in visited or A[i]==B[i]:continue
  pack=[]
  while i not in visited:pack.append(i);visited.add(i);i=p[B[i]]
  cycle.append(pack)
 def materialize(intervals):
  for bit in T.product((0,1),repeat=len(intervals)):
    z=A[:]
    for h,k in enumerate(bit):
     if k:
      for i in intervals[h]:z[i]=B[i]
    yield z
 arms=both(f,A,B,dict(seampath=list(materialize([range(l,r)for l,r in zip(starts,starts[1:])])),cyclefront=list(materialize(cycle))))
 kept.append({'n':n,'cycles':len(cycle),'common_blocks':len(starts)-1,'arms':arms})

n=500;A=list(range(1,n+1));B=A[:];target=A[:];E=[[0]*n for _ in A]
for i in range(0,n-2,3):
 B[i],B[i+1]=B[i+1],B[i]
 if i%6==3:target[i],target[i+1]=target[i+1],target[i]
G=set(zip(target,target[1:]));S=[[100 if (x,y)in G else 41 for y in A]for x in A]
C=3*n+n*(n+1)//2
f=q/'166-independent-cycles.in';gen(f,A,[1]*n,[1]*n,[1]*n,S,E,C,[(1,n)]*n,[])
arms=both(f,A,B,dict(seampath=[A,B,target],cyclefront=[A,B,target]))
B=A[:];target=A[:];E=[[0]*n for _ in A]
for i in range(0,n-3,2):
 B[i],B[i+3]=B[i+3],B[i]
 if i%4==2:target[i],target[i+3]=target[i+3],target[i]
G=set(zip(target,target[1:]));S=[[100 if (x,y)in G else 47 for y in A]for x in A]
f=q/'249-overlapping-cycles.in';gen(f,A,[1]*n,[1]*n,[1]*n,S,E,C,[(1,n)]*n,[])
overlap=both(f,A,B,dict(seampath=[A,B],cyclefront=[A,B,target]))
assert overlap['cyclefront']['gain']>1 and overlap['seampath']['gain']==0
summary={'tiny_count':len(kept),'positive_counts':counts,'large':arms,'large_overlapping':overlap,'scopes':kept}
(q/'results.json').write_text(json.dumps(summary,indent=2)+'\n');del summary['scopes'];print(json.dumps(summary,indent=2))
