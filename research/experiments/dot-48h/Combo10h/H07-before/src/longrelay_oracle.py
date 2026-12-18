from pathlib import Path
import json,subprocess,sys
sys.path.insert(0,'bench_evidence');from judge import Instance
p=Path('evidence/longrelay-proof');p.mkdir(exist_ok=True)
def context(n,orbits,stem):
 a=list(range(1,n+1));target=a[:];tests=[]
 for i,j in orbits:
    t=a[:];x=t.pop(i-1);t.insert(j-1,x);tests.append(t)
    x=target.pop(i-1);target.insert(j-1,x)
 q={x:i+1 for i,x in enumerate(target)};L=120;B=L*n+n*(n+1)//2
 w=[(min(x,q[x]),max(x,q[x]))for x in a]
 root=set(zip(a,a[1:]));des=set(zip(target,target[1:]))
 S=[[100 if (x,y)in des else 94 if (x,y)in root else 1 for y in a]for x in a]
 f=p/(stem+'.in');f.write_text('\n'.join(' '.join(map(str,z))for z in [(n,L,B)]+[(1,1,1,1)]*n+S+[[0]*n for _ in a]+[(0,)]+w)+'\n')
 I=Instance(f);base=I.judge(' '.join(map(str,a)).encode());goal=I.judge(' '.join(map(str,target)).encode())
 singles=[I.judge(' '.join(map(str,y)).encode())for y in tests]
 assert all(x['valid']for x in [base,goal,*singles])
 trace={}
 for mode in (0,1,2,3,4):
    r=subprocess.run(['bin/longrelay-replay'],input=f.read_bytes()+' '.join(map(str,a)).encode()+f'\n10 0 350 {mode}\n'.encode(),
       capture_output=True,timeout=10,check=True)
    q0=I.judge(r.stdout);assert q0['valid'];trace[mode]={'score':q0,'log':r.stderr.decode().strip()}
 assert trace[3]['score']==goal or trace[4]['score']==goal,(base,singles,goal,trace)
 return dict(root=base,goal=goal,single=singles,arms=trace)
z=context(244,[(6,118),(225,119)],'two-long-relays')
assert all(q['score']<z['root']['score'] for q in z['single'])
z1=context(482,[(14,412)],'long-single-control')
r={'paired':z,'single':z1};(p/'summary.json').write_text(json.dumps(r,indent=2)+'\n');print(json.dumps(r))
