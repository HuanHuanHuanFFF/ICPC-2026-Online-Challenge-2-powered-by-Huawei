"""Independent Decimal checks for signed fixed-point log bounds, including ambiguous near ties."""
from pathlib import Path
from decimal import Decimal,getcontext
import json,random,subprocess
getcontext().prec=95
D=Path('evidence/true-score-comparison');D.mkdir(exist_ok=True,parents=True)
R=random.Random(771022081179)
records=[];freq={0:0,1:0,-1:0,2:0}
for k in range(6400):
    B=R.randrange(1,10**15+1)
    a=R.randrange(1,99900001)
    b=R.randrange(1,99900001)if k%4 else a
    if k%5==0:
       t=R.randrange(1,26)
       a=(1<<t)+R.randrange(-2,3);b=(1<<t)+R.randrange(-3,4)
       a=max(1,a);b=max(1,b)
    c=R.randrange(B);d=R.randrange(B)
    r=R.randrange(499001);s=R.randrange(499001)
    if k%3==0:
       # Make denominator-aligned near-ties as close as a budget unit, some intentionally ambiguous.
       lead=(Decimal(a)/b).ln()-Decimal(r-s)/500000
       x=int(lead*B)
       if abs(x)<B-2:
          c=max(0,x)+R.randrange(3);d=max(0,-x)
    if k%73==0:a=b;r=s;c=d
    v=(Decimal(a)/b).ln()-Decimal(c-d)/B-Decimal(r-s)/500000
    known=int(v>0)-int(v<0)
    records.append(((B,c,a,r,d,b,s),known,a,b))
data=''.join(' '.join(map(str,x[0]))+'\n'for x in records)
p=subprocess.run(['bin/truescorefrontier-log-audit'],input=data.encode(),capture_output=True,check=True,timeout=10)
out=p.stdout.decode().splitlines();assert len(out)==len(records)
S=2**56;span=0
for i,(line,(_,expect,a,b))in enumerate(zip(out,records)):
    k,l,h,u,v=map(int,line.split())
    assert (Decimal(l)<=Decimal(a).ln()*S<=Decimal(h)and Decimal(u)<=Decimal(b).ln()*S<=Decimal(v)),(i,line,records[i])
    assert k in (expect,2),(i,line,expect,records[i])
    freq[k]+=1;span=max(span,h-l,v-u)
j=dict(n=len(records),known_comparisons=len(records)-freq[2],unresolved=freq[2],max_scaled_interval_width=span,scale=S,no_wrong_strict=True)
(D/'summary.json').write_text(json.dumps(j,indent=2)+'\n');print(json.dumps(j),flush=True)
