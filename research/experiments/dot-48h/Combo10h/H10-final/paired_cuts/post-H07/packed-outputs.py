import subprocess
from pathlib import Path
for f in sorted(Path('../../evidence/triangle-budget-proof').glob('*.in')):
 ts=iter(f.read_text().split()); n,L,B=[int(next(ts)) for _ in range(3)]
 def nextjob():next(ts);return tuple(int(next(ts)) for _ in range(3))
 a=[nextjob() for _ in range(n)]
 for _ in range(2*n*n):next(ts)
 ed=[(int(next(ts)),int(next(ts))) for _ in range(int(next(ts)))]
 w=[(int(next(ts)),int(next(ts))) for _ in range(n)]
 with f.open() as h:p=subprocess.run(['../../bin/packedbands-replay'],stdin=h,text=True,capture_output=True,timeout=3,check=True)
 q=list(map(int,p.stdout.split()));print(f.name, n, p.stderr.strip().replace('\n',' | '),end=' ')
 if not q:print('abstained');continue
 assert sorted(q)==list(range(1,n+1))
 pos={x:i for i,x in enumerate(q,1)}
 for x,y in ed:assert pos[x]<pos[y]
 for x,(l,r) in enumerate(w,1):assert l<=pos[x]<=r
 c=0
 for x in q:
  o,z,y=a[x-1];c+=z*L+o*y;L+=o
 assert c<=B
 print('C',c,'B',B)
