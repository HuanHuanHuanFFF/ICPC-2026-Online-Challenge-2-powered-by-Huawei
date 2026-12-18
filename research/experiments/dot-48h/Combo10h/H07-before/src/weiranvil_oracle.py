from pathlib import Path
import json,sys,subprocess
sys.path.insert(0,'bench_evidence');from judge import Instance
p=Path('evidence/weiranvil-proof');p.mkdir(exist_ok=True)
n=42;A=list(range(1,n+1));D=A[:];u=[6,11,17];v=[18,23,29]
for z in (u,v):
 for i,k in enumerate(z):D[k-1]=A[z[(i+1)%len(z)]-1]
i={x:j+1 for j,x in enumerate(D)};w=[(min(x,i[x]),max(x,i[x]))for x in A]
old=set(zip(A,A[1:]));new=set(zip(D,D[1:]));S=[[100 if(a,b)in new else 94 if(a,b)in old else 1 for b in A]for a in A]
L=120;B=n*L+n*(n+1)//2
f=p/'lower-both-bridge.in';f.write_text('\n'.join(' '.join(map(str,w))for w in [(n,L,B)]+[(1,1,1,1)]*n+S+[[0]*n for a in A]+[(0,)]+w)+'\n')
a=' '.join(map(str,A)).encode();I=Instance(f);base=I.judge(a);goal=I.judge(' '.join(map(str,D)).encode())
z=subprocess.run(['bin/weiranvil-replay'],input=f.read_bytes()+a+b'\n1 3 3 6 11 17 18 23 29\n',check=True,capture_output=True,timeout=7)
q=z.stdout.splitlines();x=I.judge(q[1]);y=I.judge(q[2]);d=I.judge(q[3]);assert x['valid'] and y['valid'] and d['valid']
assert max(x['score'],y['score'])<base['score']-1e-10 and goal==d
r=subprocess.run(['bin/weiranvil-replay'],input=f.read_bytes()+a+b'\n0\n',check=True,capture_output=True,timeout=7);aut=I.judge(r.stdout);assert aut['valid']
s=dict(old=base,novel_left=x,novel_right=y,fused=d,auto=aut,trace=r.stderr.decode().strip())
(p/'summary.json').write_text(json.dumps(s,indent=2)+'\n');print(json.dumps(s))
