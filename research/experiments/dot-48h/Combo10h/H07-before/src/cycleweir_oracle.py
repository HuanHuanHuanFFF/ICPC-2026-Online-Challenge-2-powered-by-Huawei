from pathlib import Path
from itertools import permutations
import json,random,subprocess,re,sys
sys.path.insert(0,'bench_evidence')
from judge import Instance
p=Path('evidence/cycleweir-proof');p.mkdir(exist_ok=True)
r=random.Random(3184768971)
def word(x):return ' '.join(map(str,x))
def render(f,n,B,V,S,D,W,arcs):
 f.write_text('\n'.join(map(word,[(n,127,B)]+V+S+D+[(len(arcs),)]+arcs+W))+'\n')
 return Instance(f)
def call(f,a,slots,mode):
 z=subprocess.run(['bin/cycleweir-replay'],input=f.read_text()+word(a)+f'\n{mode} 550 {len(slots)} '+word(slots)+'\n',capture_output=True,text=True,check=True,timeout=7)
 return z.stdout.encode(),z.stderr.strip()
total=legal=changed=0;s=[]
for k in range(160):
 n=r.randrange(7,19);U=list(range(1,n+1));a=U[:];r.shuffle(a);at={x:i+1 for i,x in enumerate(a)}
 V=[(r.randrange(101),r.randrange(50001),r.randrange(1,10001),r.randrange(1,10001))for _ in U]
 S=[[r.randrange(101)for _ in U]for _ in U];D=[[r.randrange(1001)/1000 for _ in U]for _ in U]
 W=[(1,n)if k%5==0 else (r.randint(1,at[x]),r.randint(at[x],n))for x in U]
 E=[(x,y)for x in U for y in U if at[x]<at[y]and r.random()<.073]
 f=p/'last.in';I=render(f,n,10**15,V,S,D,W,E);base=I.judge(word(a).encode())
 B=base['cost'] if (k&1) else 10**15;I=render(f,n,B,V,S,D,W,E);base=I.judge(word(a).encode());expect=base['score']
 pos=sorted(r.sample(U,r.randint(3,min(6,n))))
 for perm in permutations([a[j-1]for j in pos]):
   h=a[:]
   for j,u in zip(pos,perm):h[j-1]=u
   z=I.judge(word(h).encode());total+=1
   if z['valid']:legal+=1;expect=max(expect,z['score'])
 payload,trace=call(f,a,pos,0);out=I.judge(payload)
 assert out['valid']and abs(out['score']-expect)<1.e-9 and int(re.search(r'completed (\d+)',trace)[1])==1,(k,out,expect,trace)
 s.append(dict(k=k,n=n,picked=pos,base=base,out=out,trace=trace));changed+=expect>base['score']+1.e-9
n=184;U=list(range(1,n+1));A=U[:];D=A[:];pos=[12,24,43,63,91,114,134,155,173]
# 9-cycle while the production beam limits candidate cycles to 7. Use a controlled 6+3 composed test
# with an independent three-cycle sharing a boundary message only via true scoring.
for ii,pos0 in enumerate((pos[:6],pos[6:])):
 for i,j in enumerate(pos0):D[j-1]=A[pos0[(i+1)%len(pos0)]-1]
strong=set(zip(D,D[1:]));root=set(zip(A,A[1:]));W=[(1,n)if j in pos else(j,j)for j in A]
f=p/'nine-islands.in';I=render(f,n,127*n+n*(n+1)//2,[(1,1,1,1)]*n,
 [[100 if(u,v)in strong else 50 if(u,v)in root else 1 for v in U]for u in U],[[0]*n for u in U],W,[])
base=I.judge(word(A).encode());goal=I.judge(word(D).encode());y,trace=call(f,A,pos,0);forced=I.judge(y)
assert forced['valid'] and abs(forced['score']-goal['score'])<1.e-9
case={'root':base,'target':goal,'forced':forced,'forced_trace':trace,'automatic':{}}
for style in range(3):
 y,t=call(f,A,[],style);out=I.judge(y);assert out['valid'];case['automatic'][style]={'out':out,'trace':t}
z={'tiny':{'scopes':len(s),'orders':total,'legal':legal,'wins':changed},'sparse':case}
(p/'summary.json').write_text(json.dumps(z,indent=2)+'\n');(p/'tiny.jsonl').write_text('\n'.join(map(json.dumps,s))+'\n');print(json.dumps(z))
