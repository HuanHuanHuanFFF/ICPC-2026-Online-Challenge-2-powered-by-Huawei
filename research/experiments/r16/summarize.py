"""Assign each measured executable one origin. Compute family ceilings and exact winner/last receipts."""
import csv,hashlib,collections,datetime
from decimal import Decimal
from coverage16 import HERE,CP,coverage,read,points
def save(name,rows):
    with (HERE/name).open('w',encoding='utf8',newline='') as f:
        w=csv.DictWriter(f,fieldnames=list(rows[0]),lineterminator='\n')
        w.writeheader();w.writerows(rows)
frozen={'V'+x['version']:x for x in read(HERE/'versions.csv')}
online=read(HERE/'online.csv')
ledger={x['version']:x for x in online}
pt=read(HERE/'points.csv')
assert len(ledger)==len(online)==len(set(x['submission'] for x in online))
assert len(pt)==len(ledger)*25
def by_version(v):return [x for x in pt if x['version']==v]
def family(v):
    if v in ('V93','V103'):return 'Previous'
    l=frozen[v]['lane']
    if l in ('Pro','WebPro','Fusion'):return l
    if l.startswith('Recovered'):return l[:-1]
    return l[0]
groups=collections.defaultdict(list)
times=[]
details=[]
for x in online:
    v=x['version'];origin=family(v)
    assert hashlib.sha256((CP/'solvers'/x['source']).read_bytes()).hexdigest()==x['sha256']
    yy=by_version(v)
    assert [int(z['test']) for z in yy]==list(range(1,26))
    assert {z['submission'] for z in yy}=={x['submission']}
    times.append(int(datetime.datetime.fromisoformat(x['date']).timestamp()))
    groups[origin].append(v)
    dif=[Decimal(z['delta_vs_44_3']) for z in yy]
    details.append(dict(version=v,group=origin,submission=x['submission'],points=x['official'],
                        win=sum(z>0 for z in dif),tie=dif.count(0),loss=sum(z<0 for z in dif),
                        ms=x['ms'],memory_mib=round(int(x['memory_bytes'])/2**20,2),
                        worst_case=dif.index(min(dif))+1,worst=round(min(dif),6),
                        best_case=dif.index(max(dif))+1,best=round(max(dif),6)))
assert times==sorted(times) and min(y-x for x,y in zip(times,times[2:]))>=600
save('comparison.csv',details)
def best(vs):return max(vs,key=lambda v:Decimal(ledger[v]['official']))
stats=[];ref=coverage()[0]
for k,vs in sorted(groups.items()):
    v=best(vs);row=ledger[v]
    maxi=[max(points(by_version(u)[t]['points']) for u in vs) for t in range(25)]
    higher=' '.join(str(t+1) for t in range(25) if maxi[t]>ref[t]['historical_record'])
    stats.append(dict(group=k,official_count=len(vs),best=v,peak=row['official'],submission=row['submission'],
                      envelope=sum(maxi),better_than_history=higher,above_910=sum(Decimal(ledger[s]['official'])>910 for s in vs)))
save('by_family.csv',stats)
print(len(ledger),'submissions',len(pt),'measurements','min rolling spacing',min(y-x for x,y in zip(times,times[2:])))
for x in stats:print(x['group'],x['official_count'],x['best'],x['peak'],x['better_than_history'])
print('best',best(ledger),'last positive',next(x['version'] for x in online[::-1] if Decimal(x['official'])>0))
