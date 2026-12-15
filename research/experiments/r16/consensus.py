"""What do 60 independent short terminal permutations preclude under strict common precedence?"""
import csv,sys,itertools,statistics
from functools import reduce
from operator import and_
from prepare import a,d
sys.path.insert(0,str(a.parent/'reference15'))
from analyze import Instance,edges,write_rows
def pairs(z):
    bits=0
    p=[0]*len(z)
    for x in z:
        x-=1
        p[x]=bits
        bits|=1<<x
    return p
orders={row['id']:list(map(int,row['order'].split())) for row in csv.DictReader((a/'ref/orders.csv').open())}
records={r['id']:r for r in csv.DictReader((a/'ref/runs.csv').open())}
output=[]
for name in ('wide','chains','tight'):
    short=[s for s in orders if s.startswith(name+'-0-') and s.endswith('-5')]
    inst=Instance(d/'R16Ref1/inputs'/('bench0-'+name+'.in'))
    pre=list(map(lambda t:pairs(orders[t]),short))
    common=[reduce(and_,col) for col in zip(*pre)]
    for t in [x for x in orders if x.startswith(name+'-') and x not in short]:
        q=pairs(orders[t])
        outside=[tuple(x&~y for x,y in zip(p,q)) for p in pre]
        minpair=min(sum((x&y).bit_count() for x,y in zip(p1,p2)) for p1,p2 in itertools.combinations(outside,2))
        changes=[(i+1,j+1) for i,bits in enumerate(common) for j in range(inst.n) if (bits&~q[i])>>j&1]
        net=sum(inst.jobs[j][0]*inst.jobs[i][1]-inst.jobs[i][0]*inst.jobs[j][1] for i,j in changes)
        output.append(dict(case=name,target=t,points=records[t]['score'],unanimous=sum(x.bit_count() for x in common),inversions=len(changes),unanimous_flip_saving_B=net/inst.B,min_common_inversions=minpair))
    group=[x for x in output if x['case']==name]
    print(name,'min pair breaks',min(x['min_common_inversions'] for x in group),'unanimity breaks',min(x['inversions'] for x in group),max(x['inversions'] for x in group),'best',max(group,key=lambda x:float(x['points'])))
write_rows(a/'ref/consensus.csv',output)
