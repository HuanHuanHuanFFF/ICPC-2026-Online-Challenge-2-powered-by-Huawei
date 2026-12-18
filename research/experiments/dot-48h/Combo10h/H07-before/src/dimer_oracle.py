import json,random,subprocess,sys
from pathlib import Path
sys.path.insert(0,'bench_evidence')
from judge import Instance

p=Path('evidence/dimer-proof');p.mkdir();R=random.Random(70422508876)
def word(v):return ' '.join(map(str,v))
count=valid=0
for it in range(179):
 n=R.randint(7,18);J=list(range(1,n+1));a=J[:];R.shuffle(a);rank={x:i+1 for i,x in enumerate(a)}
 off=it%2;w=1+it%3;m=(n-off)//w
 O=[0]+[R.randrange(50001)for _ in J];P=[0]+[R.randrange(1,10001)for _ in J];B=10**15
 E=[(u,v)for u in J for v in J if rank[u]<rank[v]and R.random()<.15]
 win=[(R.randint(1,rank[x]),R.randint(rank[x],n))for x in J]
 S=[[R.randint(0,100)for _ in J]for _ in J];Q=[[R.randrange(1001)/1000 for _ in J]for _ in J]
 V=[(n,122,B)]+[(2,O[x],P[x],1)for x in J]+S+Q+[(len(E),)]+E+win
 f=p/'last.in';f.write_text('\n'.join(map(word,V))+'\n');I=Instance(f)
 z=subprocess.run(['bin/dimer-scope'],input=f.read_text()+word(a)+f'\n{off} {w}\n',text=True,capture_output=True,check=True,timeout=8)
 blocks=[a[off+i*w:off+(i+1)*w]for i in range(m)]
 for line in z.stdout.splitlines():
   l,i,j,r,ok,*v=map(int,line.split());q=blocks[:l]+blocks[j:r]+blocks[i:j]+blocks[l:i]+blocks[r:]
   t=a[:off]+[x for b in q for x in b]+a[off+w*m:];answer=I.judge(word(t).encode());count+=1
   assert answer['valid']==bool(ok),(it,l,i,j,r,E,win,a,t,answer,line)
   if ok:valid+=1;assert v==[answer['cost'],answer['quality_milli'],answer['risk_milli']],(it,line,answer)

n=92;A=list(range(1,n+1));D=A[:]
pieces=[A[i:i+2]for i in range(0,n,2)];s=pieces[:];s[7:35]=s[7:35][::-1];D=[x for p0 in s for x in p0]
g=set(zip(D,D[1:]));tset=set(zip(A,A[1:]));B=100*n+n*(n+1)//2
V=[(n,100,B)]+[(1,1,1,1)]*n+[[100 if (x,y)in g else 49 if (x,y)in tset else 3 for y in A]for x in A]+[[0]*n]*n+[(0,)]+[(1,n)]*n
f=p/'global-dimer-reorder.in';f.write_text('\n'.join(map(word,V))+'\n');I=Instance(f)
out={}
for width in (1,2):
 z=subprocess.run(['bin/dimer-replay'],input=f.read_text()+word(A)+f'\n0 {width} 3 175\n',text=True,capture_output=True,check=True,timeout=5)
 out[width]={'score':I.judge(z.stdout.encode()),'trace':z.stderr.strip()};assert out[width]['score']['valid']
summary={'checked_moves':count,'physical_valid':valid,'large':{'parent':I.judge(word(A).encode()),'goal':I.judge(word(D).encode()),'arms':out}}
(p/'results.json').write_text(json.dumps(summary,indent=2)+'\n');print(json.dumps(summary))
