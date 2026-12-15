"""Append verified, 25-row official reports and export comparisons. No network access."""
from pathlib import Path
import csv, hashlib, sys
from decimal import Decimal, ROUND_HALF_UP

auto=Path(__file__).resolve().parents[2]
build=auto.parent/'build'/'cf2291'
log=auto/'CF2291A_online.csv'
def read(path):
    with path.open(encoding='utf-8-sig') as f:
        return list(csv.DictReader(f))

def append(name, id, total, filename):
    report=read(build/(id+'.csv'))
    assert [int(r['test']) for r in report]==list(range(1,26))
    assert all(r['verdict']=='OK' for r in report)
    pts=[Decimal(r['points']).quantize(Decimal('.001'),rounding=ROUND_HALF_UP) for r in report]
    assert sum(pts)==Decimal(total), (id,sum(pts),total)
    old=read(log) if log.exists() else []
    assert not any(r['submission']==id or r['version']==name for r in old)
    def scores(key):
        return [Decimal(x['points']) for x in old if x['version']==key] if key else pts
    prev=scores(old[-1]['version'] if old else None)
    base=scores('V5')
    sha=hashlib.sha256((auto/filename).read_bytes()).hexdigest()
    with log.open('a',encoding='utf-8',newline='') as f:
        w=csv.writer(f,lineterminator='\n')
        if not old:w.writerow('version submission file local_sha256 total test raw points d_previous d_V5 ms MB'.split())
        for i,r in enumerate(report):
            w.writerow([name,id,filename,sha,total,i+1,r['points'],pts[i],pts[i]-prev[i],
                        pts[i]-base[i] if base else '',r['time_ms'],r['memory_mb']])
    print(name,id,sha)
    for desc,ref in [('V5',base),('prev',prev)]:
        if not ref: continue
        delta=[(a-b,i) for i,(a,b) in enumerate(zip(pts,ref),1)]
        print(desc,sum(a for a,i in delta),sum(a>0 for a,i in delta),sum(a==0 for a,i in delta),
              sum(a<0 for a,i in delta),'best',max(delta),'worst',min(delta))
        print(' '.join(str(a) for a,i in delta))

if __name__=='__main__':
    if sys.argv[1]=='start':
        assert not log.exists()
        append('V5','401907685','900.868','CF2291A-Legacy-Start-Unknown-V5.cpp')
        append('V6','401909678','899.206','CF2291A-Legacy-Start-Unknown-V6.cpp')
        append('V5b','401917634','900.245','CF2291A-Legacy-Start-Unknown-V5.1.cpp')
    else:
        append(*sys.argv[1:])
