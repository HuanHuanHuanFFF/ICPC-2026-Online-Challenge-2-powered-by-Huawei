import json,random,subprocess,sys
from pathlib import Path
sys.path.insert(0,'bench_evidence')
from judge import Instance

p=Path('evidence/switchyard-proof');p.mkdir();R=random.Random(418399721)
def word(v):return ' '.join(map(str,v))
def archive(f,J,Q,O,P,S,K,V,E,B,L=132):
 w=[(len(J),L,B)]+list(zip(Q,O,P,[1]*len(J)))+S+K+[(len(E),)]+E+V
 f.write_text('\n'.join(map(word,w))+'\n')
c=valid=gaps=epochs=0
for i in range(180):
 n=R.randint(8,21);J=list(range(1,n+1));a=J[:];R.shuffle(a);pos={x:i+1 for i,x in enumerate(a)}
 O=[R.randrange(50001)for x in J];P=[R.randrange(1,10001)for x in J];Q=[R.randrange(101)for x in J];S=[[R.randrange(101)for x in J]for y in J];E=[[R.randrange(1001)/1000 for x in J]for y in J]
 if i%3==0:V=[(1,n)for x in J]
 else:V=[(R.randint(1,pos[x]),R.randint(pos[x],n))for x in J]
 Dag=[(u,v)for u in J for v in J if pos[u]<pos[v]and R.random()<.08];B=10**15
 f=p/'last.in';archive(f,J,Q,O,P,S,E,V,Dag,B);z=Instance(f);assert z.judge(word(a).encode())['valid']
 h=subprocess.run(['bin/switchyard-scope'],input=f.read_text()+word(a)+f'\n{i&1}\n',capture_output=True,text=True,check=True,timeout=6)
 it=iter(h.stdout.splitlines());u=next(it)
 if u=='NO':continue
 pos=list(map(int,u.split()));b=[a[k-1:k+1]for k in pos];epochs+=1;gaps+=sum(a+2!=b for a,b in zip(pos,pos[1:]))
 for q in it:
  l,i,j,k,ok,*stats=map(int,q.split());c+=1
  w=b[:l]+b[j:k]+b[i:j]+b[l:i]+b[k:];t=a[:]
  for i,x in zip(pos,w):t[i-1:i+1]=x
  s=z.judge(word(t).encode());assert bool(ok)==s['valid'],(q,pos,Dag,V,a,t,s)
  if ok:valid+=1;assert stats==[s['cost'],s['quality_milli'],s['risk_milli']],(q,pos,a,t,s)

n=91;A=list(range(1,n+1));B=A[:]
positions=[i for i in range(0,n,3)if i+1<n];before={a:A[a:a+2]for a in positions};D=A[:]
for i,j in zip(positions,reversed(positions)):D[i:i+2]=before[j]
S=set(zip(D,D[1:]));own=set(zip(A,A[1:]));V=[(1,n)if i%3!=2 else (i+1,i+1)for i in range(n)]
f=p/'pinned-island-swap.in';archive(f,A,[1]*n,[1]*n,[1]*n,[[100 if (x,y)in S else 39 if (x,y)in own else 2 for y in A]for x in A],[[0]*n]*n,V,[],132*n+n*(n+1)//2)
z=Instance(f);goal=z.judge(word(D).encode());base=z.judge(word(A).encode());out={}
for kind in (0,1):
 q=subprocess.run(['bin/switchyard-replay'],input=f.read_text()+word(A)+f'\n{kind} 175\n',text=True,capture_output=True,check=True,timeout=5);w=z.judge(q.stdout.encode());assert w['valid']
 out[kind]={'result':w,'trace':q.stderr.strip()}
s={'source_domains':epochs,'noncontiguous_gaps_count':gaps,'exact_moves':c,'legal':valid,'large':{'base':base,'goal':goal,'actual':out}}
(p/'result.json').write_text(json.dumps(s,indent=2)+'\n');print(json.dumps(s))
