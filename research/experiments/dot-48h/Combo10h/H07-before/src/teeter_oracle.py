from pathlib import Path
import json,random,subprocess,sys
sys.path.insert(0,'bench_evidence');from judge import Instance
p=Path('evidence/teeter-proof');p.mkdir(exist_ok=True)
R=random.Random(762345481)
def word(a):return ' '.join(map(str,a))
def make(f,n,L,B,V,S,R,W,D):
 f.write_text('\n'.join(map(word,[(n,L,B)]+V+S+R+[(len(D),)]+D+W))+'\n');return Instance(f)
def test(f,mode):
 a=subprocess.run(['bin/teeterroot-replay'],input=f.read_bytes()+f'\n1 {mode} 150\n'.encode(),capture_output=True,check=True,timeout=6)
 return a.stdout,a.stderr.decode().strip()
rows=[];wide=[0]*4;tight=[0]*4;both=[0]*4
for j in range(225):
 n=R.randrange(8,30);L=R.randrange(1,30000);U=list(range(1,n+1));a=U[:];R.shuffle(a);idx={x:i+1 for i,x in enumerate(a)}
 W=[(1,n)if j%5==0 else (R.randint(1,idx[x]),R.randint(idx[x],n))for x in U]
 D=[(u,v)for u in U for v in U if idx[u]<idx[v]and R.random()<.12]
 V=[(R.randrange(101),R.randrange(50001),R.randrange(1,10001),R.randrange(1,10001))for x in U]
 S=[[R.randrange(101)for _ in U]for _ in U];risk=[[R.randrange(1001)/1000 for _ in U]for _ in U]
 f=p/'last-small.in';q=make(f,n,L,10**15,V,S,risk,W,D);q0=q.judge(word(a).encode());assert q0['valid']
 for kind,B in enumerate((10**15,q0['cost'])):
    q=make(f,n,L,B,V,S,risk,W,D)
    for mode in range(4):
       out,trace=test(f,mode)
       if out:
          s=q.judge(out);assert s['valid'],(j,mode,kind,s,trace)
          if kind:tight[mode]+=1
          else:wide[mode]+=1
       elif kind:s={}
       else:raise AssertionError((j,mode,trace,W,D,a))
       rows.append((j,kind,mode,s,trace))
n=91;U=list(range(1,n+1));L=121
V=[(1,k,99-k,1)for k in U];S=[[100 if y==x+1 else 7 for y in U]for x in U]
R0=[[0]*n for x in U];W=[(1,n)for x in U]
f=p/'smith-tight.in';q=make(f,n,L,10**15,V,S,R0,W,[]);g=q.judge(word(U).encode());B=g['cost'];q=make(f,n,L,B,V,S,R0,W,[])
assert g['valid']
out={}
for mode in range(4):
 z,t=test(f,mode);q0=q.judge(z);assert q0['valid']and q0['cost']==B and len(z.split())==n
 out[mode]={'get':q0,'trace':t,'sameAscending':z.split()==word(U).encode().split()}
s=dict(random_count=225,wide=wide,tight=tight,smith_example=out)
(p/'summary.json').write_text(json.dumps(s,indent=2)+'\n');(p/'random.jsonl').write_text('\n'.join(map(json.dumps,rows))+'\n');print(json.dumps(s))
