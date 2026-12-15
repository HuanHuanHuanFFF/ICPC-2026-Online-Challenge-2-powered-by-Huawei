"""Reconstruct and test all component subsets of stored single-step improvements."""
from pathlib import Path
import subprocess as sp,re,csv,sys
base=Path(__file__).resolve().parents[3]/'build/cf2291'
b=base/'assemble13'
folder=b/'witness'
folder.mkdir(exist_ok=True)
def path(group,name):
    return [0]+list(map(int,(b/group/(name+'.out')).read_text().split()))
def test(name):
    original=path('v7',name)
    new=path('plusTriple',name)
    pos={x:t for t,x in enumerate(original)}
    n=len(original)
    link={pos[x]:(pos[y]-1)%n for x,y in zip(new,new[1:]+[0])}
    pending={k for k,v in link.items() if k!=v}
    cycles=[]
    while pending:
        x=min(pending);c=[]
        while x in pending:
            c.append(x);pending.remove(x);x=link[x]
        cycles.append(c)
    assert 2<=len(cycles)<=3,(name,cycles)
    rows=[]
    for mask in range(1<<len(cycles)):
        perm=list(range(n))
        for j,c in enumerate(cycles):
            if mask>>j&1:
                for x in c:perm[x]=link[x]
        result=[];x=0
        while True:
            result.append(original[x])
            x=(perm[x]+1)%n
            if not x:break
            assert len(result)<n
        if len(result)!=n:
            out='subtour';score=''
        else:
            if mask==(1<<len(cycles))-1:assert result==new
            fname=folder/f'{name}-{mask}.out'
            fname.write_text(' '.join(map(str,result[1:]))+'\n')
            r=sp.run([base/'score.exe',base/(name+'.in'),fname],capture_output=True,text=True)
            (folder/f'{name}-{mask}.score').write_text(r.stdout)
            fields={k:v for k,v in re.findall(r'^(\w+): (.*)$',r.stdout,re.M)}
            out=fields.get('reason','valid')
            score=fields['points']
        rows.append([name,cycles,mask,out,score])
    return rows
with (folder/'components.csv').open('w',newline='') as f:
    w=csv.writer(f)
    w.writerow(['case','cut cycles','selected bitmask','validity','points'])
    for name in ['bench0-cluster','bench0-cost','bench0-sparse']:
        for row in test(name):
            w.writerow(row)
            print(*row)
