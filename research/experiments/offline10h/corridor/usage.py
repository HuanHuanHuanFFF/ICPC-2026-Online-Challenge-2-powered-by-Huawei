"""Aggregate the existing process ledger without including local absolute paths."""
import csv,json,datetime,collections
from drive import here,out,ledger
def summarize():
    rows=[json.loads(line) for line in ledger.read_text().splitlines()]
    bins=collections.defaultdict(list)
    for v in rows:
        from pathlib import Path
        name=Path(v['args'][0]).name
        bins[name].append(v)
    stats=[]
    for name,group in bins.items():
        def end(v):
            return (datetime.datetime.fromisoformat(v['start'])+datetime.timedelta(seconds=v['wall'])).isoformat()
        data=dict(program=name,count=len(group),nonzero=sum(v['rc']!=0 for v in group),begin=group[0]['start'],end=end(group[-1]),
            wall=sum(v['wall'] for v in group),cpu=sum(v['cpu'] for v in group),charged=sum(v['charged'] for v in group),peak=max(v['peak'] or 0 for v in group))
        stats.append(data)
    with (out/'usage.csv').open('w',newline='') as f:
        writer=csv.DictWriter(f,fieldnames=list(stats[0]),lineterminator='\n');writer.writeheader();writer.writerows(stats)
    print('total',*(sum(v[k] for v in stats) for k in ['count','nonzero','wall','cpu','charged']))
    print('peak',max(stats,key=lambda r:r['peak']))
    first=datetime.datetime.fromisoformat(rows[0]['start'])
    print('span',first,end(rows[-1]),(datetime.datetime.fromisoformat(end(rows[-1]))-first).total_seconds())
    for k in ('triple.exe','islands.exe','tracepop.exe','paid.exe'):
        print(k,next(r for r in stats if r['program']==k))
if __name__=='__main__':summarize()
