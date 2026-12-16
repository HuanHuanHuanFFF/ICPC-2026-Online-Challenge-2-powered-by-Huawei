from scan import *
stats=collections.defaultdict(collections.Counter)
with (out/sys.argv[1]).open() as ch:
    for x in csv.DictReader(ch):
        for key in ('all','accept' if x['accepted']=='1' else 'reject'):
            q=stats[key,int(x['arm']),int(x['k']),int(x['block'])]
            q['n']+=1
            for f in ['alt','record','ns','pieces','covered']:q[f]+=float(x[f])
            q['g']+=float(x['alt'])>1.e-8;q['s']+=float(x['record'])>1.e-8
ans=[]
for (label,arm,k,block),v in sorted(stats.items()):
    n=v['n']
    data=dict(label=label,arm=arm,k=k,block=block,n=n,hits=v['g'],best=v['s'],gain=v['alt'],score=v['record'],us=v['ns']/n/1.e3,persec=v['record']*1.e9/v['ns'],local=v['alt']*1.e9/v['ns'])
    ans.append(data)
    if label=='all':print(*(round(z,5) if isinstance(z,float) else z for z in data.values()))
save(out/('summary-'+sys.argv[1]),ans)
