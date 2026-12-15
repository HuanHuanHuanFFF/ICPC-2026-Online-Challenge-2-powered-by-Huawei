"""Positive control and cost sanity check on the actual matching code compiled by assign.py."""
from prepare import a,r
import math,subprocess as sp
n=65
p=r/'main'
rows=[(n,1,n)]+[(1,0,1,1)]*n
s=[[0]*n for _ in range(n)]
for j in range(32):
    for k in [j,(j+1)%32]:
        s[2*k][2*j+1]=s[2*j+1][2*k+2]=50 if j==k else 50.5
rows+=s+[[0]*n]*n+[(0,)]+[(i,i) if i%2 else (1,n) for i in range(1,n+1)]
data=p/'cycle.in'
data.write_text('\n'.join(' '.join(map(str,x)) for x in rows)+'\n')
ref=p/'diag.txt'; ref.write_text(' '.join(map(str,range(1,n+1)))+'\n')
sol=list(range(1,n+1))
for j in range(32):sol[2*((j+1)%32)+1]=2*j+2
alt=p/'shift.txt'; alt.write_text(' '.join(map(str,sol))+'\n')
vals=[]
for x in (ref,alt):
    raw=sp.check_output([r.parent/'score.exe',data,x],text=True)
    assert 'valid: yes' in raw
    vals.append(float(raw.split()[-1]))
with data.open('rb') as f: table=sp.check_output([p/'assign.exe',ref],stdin=f,text=True).splitlines()
assert len(table)==128
for l in table:
    z=l.split(',')
    assert z[3:6]==['32','32','0'] and z[7:9]==['32','1']
    assert abs(float(z[9])-math.log(vals[1]/vals[0]))<1e-9
    assert abs(float(z[6])-32/3265)<1e-11
print('128/128',vals,table[0])

