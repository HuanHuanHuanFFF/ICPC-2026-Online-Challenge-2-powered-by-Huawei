from pathlib import Path
import json,subprocess,sys,re
sys.path.insert(0,'bench_evidence')
from judge import Instance
p=Path('evidence/graphtrellis-proof');p.mkdir(exist_ok=True)
def word(a):return ' '.join(map(str,a))
def exercise(n,cutlist,tag):
 root=list(range(1,n+1));goal=root[:];changed=set()
 for c in cutlist:
    for i,j in enumerate(c):goal[j-1]=root[c[(i+1)%len(c)]-1];changed.add(j)
 desired=set(zip(goal,goal[1:]));original=set(zip(root,root[1:]))
 L=127;B=L*n+n*(n+1)//2
 M=(n,L,B);w=[(1,n)if x in changed else(x,x)for x in root]
 S=[[100 if (i,j)in desired else 31 if (i,j)in original else 1 for j in root]for i in root]
 f=p/(tag+'.in');f.write_text('\n'.join(map(word,[M]+[(1,1,1,1)]*n+S+[[0]*n for _ in root]+[(0,)]+w))+'\n')
 q=Instance(f);old=q.judge(word(root).encode());new=q.judge(word(goal).encode())
 runs={}
 for mode in (0,1,2,3,4):
    v=subprocess.run(['bin/graph-replay'],input=f.read_bytes()+word(root).encode()+f'\n11 0 400 {mode}\n'.encode(),capture_output=True,check=True,timeout=6)
    z=q.judge(v.stdout);assert z['valid'];runs[mode]={'stats':v.stderr.decode().strip(),'out':z}
 return dict(old=old,goal=new,arms=runs)
a=exercise(205,[(22,93,164)],'distant-triangle')
b=exercise(214,[(18,61,117,147),(36,77,156)],'long-overlap')
assert all(abs(a['arms'][i]['out']['score']-a['old']['score'])<1.e-9 for i in (0,1,2))
assert abs(a['arms'][3]['out']['score']-a['goal']['score'])<1.e-9,(a,)
z={'distant':a,'overlap':b};(p/'result.json').write_text(json.dumps(z,indent=2)+'\n');print(json.dumps(z))
