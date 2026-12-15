"""Check actual saved outputs from the isolated production runs with Python integer arithmetic."""
from prepare import a,r,d
from ledger import lines,write
def run(row):
    case=row['case']
    raw=(r/'main'/case).read_text().splitlines()
    n,l,b=map(int,raw[0].split())
    w=[None]+[tuple(map(int,x.split()[1:])) for x in raw[1:n+1]]
    m=int(raw[3*n+1])
    edges=[tuple(map(int,x.split())) for x in raw[3*n+2:3*n+2+m]]
    windows=[None]+[tuple(map(int,x.split())) for x in raw[-n:]]
    f=d/'R17Safety'/(row['name']+str(row['rep'])+case[:-3]+'.out')
    order=list(map(int,f.read_text().split()))
    assert sorted(order)==list(range(1,n+1))
    pos=[0]*(n+1);c=0
    for k,x in enumerate(order,1):
        pos[x]=k
        assert windows[x][0]<=k<=windows[x][1]
        o,p,q=w[x]
        c+=l*p+o*q;l+=o
    assert all(pos[x]<pos[y] for x,y in edges)
    assert (c<=b)==(row['status']=='valid')
    return dict(case=case,program=row['name'],rep=row['rep'],cost=c,budget=b,over=c-b,points=row['points'])
out=[run(row) for row in lines(a/'safety.jsonl')]
assert len(out)==22
write('witness_cost.csv',out)
for case in ['q5barrier500.in','q5lost500.in']:
    for k in ['base','keep','safe']:print(case,k,[x['over'] for x in out if x['case']==case and x['program']==k])
