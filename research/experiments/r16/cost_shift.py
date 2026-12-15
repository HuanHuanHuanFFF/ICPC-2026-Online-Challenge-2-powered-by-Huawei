"""Exact allocation of ordering fee changes by the distance BEFORE the move."""
import sys,csv,bisect,statistics,math
from prepare import r,a
sys.path.insert(0,str(a.parent/'reference15'))
from analyze import Instance,delta,edges,write_rows
def read(f):return list(csv.DictReader(f.open(encoding='utf8')))
def seq(z):return tuple(map(int,z['order'].split()))
def calculate(problem,starter,dest):
    final={x:i for i,x in enumerate(dest)}
    n=len(starter)
    inc=[]
    counts=[0]*4
    fees=[0]*4
    back=[0]*4
    for i,x in enumerate(starter):
        p=final[x]
        j=bisect.bisect_left(inc,p)
        if j==len(inc):inc.append(p)
        else:inc[j]=p
        u,v,_=problem.jobs[x]
        for k in range(i+1,n):
            y=starter[k]
            if final[y]>=p:continue
            s,t,_=problem.jobs[y]
            saving=u*t-s*v
            b=bisect.bisect_left((8,32,96),k-i)
            counts[b]+=1
            fees[b]+=saving
            back[b]+=max(0,-saving)
    assert sum(fees)==problem.evaluate(starter)[0]-problem.evaluate(dest)[0]
    z=delta(problem,starter,dest)
    assert sum(counts)==z['inversions']
    z['outside_lis']=n-len(inc)
    for i,h in enumerate(('1_8','9_32','33_96','97_up')):
        z['pairs_'+h]=counts[i]
        z['saved_B_'+h]=fees[i]/problem.B
        z['paid_B_'+h]=back[i]/problem.B
    return z
records=[]
for c in (0,1,143):
    tag='chains'+(str(c) if c else '')
    inst=Instance(r.parent/f'bench{c}-chains.in')
    old={(int(x['id'].split('-')[-1]),int(x['id'].split('-')[-2])):seq(x) for x in read(a/('ref2' if c else 'ref')/'orders.csv') if x['id'].startswith(tag+'-0-')}
    new={(int(x['t']),int(x['i'])):seq(x) for x in read(a/'jump_runs.csv') if int(x['case'])==c and not int(x['cycle'])}
    assert new.keys()==old.keys() and len(old)==76
    for version,orders in [('V44.3',old),('V131',new)]:
        shorts=[orders[5,i] for i in range(60)]
        best=max(range(60),key=lambda i:inst.evaluate(shorts[i])[3])
        # Do not cherry-pick the 300s target. Report all four independent full-schedule long trials.
        for t,i in ((300,0),(100,0),(100,1),(100,2)):
            target=orders[t,i]
            for j,start in enumerate(shorts):
                z=calculate(inst,start,target)
                records.append(dict(case=c,version=version,t=t,seed_index=i,start=j,best=int(j==best),**z))
write_rows(a/'distance.csv',records)
summary=[]
for c in (0,1,143):
    for model in ('V44.3','V131'):
        for budget in (300,100):
            for best in (0,1):
                group=[z for z in records if z['case']==c and z['version']==model and z['t']==budget and (not best or z['best'])]
                z=dict(case=c,version=model,t=budget,starts='best' if best else 'all',comparisons=len(group))
                z.update({k:statistics.mean(x[k] for x in group) for k in list(group[0])[6:]})
                summary.append(z)
                if budget==300 and model=='V131':
                    print(c,z['starts'],*[round(z[k],4) for k in ('delta','cost','quality','risk','outside_lis','saved_B_1_8','saved_B_9_32','saved_B_33_96','saved_B_97_up')])
write_rows(a/'distance_summary.csv',summary)
