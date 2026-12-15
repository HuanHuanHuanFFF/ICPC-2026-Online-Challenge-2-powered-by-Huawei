"""python -B research/experiments/soft13/compare.py base ws wh wb"""
import csv,sys,re,collections,statistics
from pathlib import Path
build=Path('build/cf2291/soft13')
def read(tag):
    with open(build/(tag+'.tsv')) as f:
        data={}
        for row in csv.DictReader(f,delimiter='\t'):
            id=row['input']
            txt=(build/f'{tag}_{id}.err').read_text()
            aux=dict((k,float(v)) for k,v in re.findall(r'(\w+)=([-0-9.e+]+)',txt))
            data[id]={'pts':float(row['points']),'sec':float(row['seconds']),'valid':int(row['valid']=='yes'),
                      'peak':int(row['peak_kib']) if row.get('peak_kib','-').isdigit() else 0,**aux}
        return data
tags=sys.argv[1:]; d=[read(t) for t in tags]
keys=sorted(set.intersection(*[set(t) for t in d]))
print('input'.ljust(16),tags[0].rjust(10),*(k.rjust(10) for k in tags[1:]))
for name in keys:
    base=d[0][name]['pts']
    print(name.ljust(16),f'{base:10.6f}',*(f"{x[name]['pts']-base:+10.6f}" for x in d[1:]))
for tag,rows in zip(tags,d):
    c=collections.Counter()
    for k in keys:c.update(rows[k])
    vals=[r['pts']-d[0][k]['pts'] for k,r in rows.items() if k in keys]
    gains=[rows[k]['pts']-rows[k]['pivot'] for k in keys if 'pivot' in rows[k]]
    print('%s: n=%d total=%.8f sumΔ=%+.8f W/T/L=%d/%d/%d std=%.6f max=%.3fs'%(tag,len(vals),c['pts'],sum(vals),sum(v>0 for v in vals),sum(v==0 for v in vals),sum(v<0 for v in vals),statistics.pstdev(vals),max(rows[k]['sec'] for k in keys)))
    print('  valid=%d peakKiB=%d bench0/1 Δ %.8f %.8f'%(c['valid'],max(rows[k]['peak'] for k in keys),
          *(sum(rows[k]['pts']-d[0][k]['pts'] for k in keys if k.startswith('bench'+s)) for s in '01')))
    if gains:print('  tail %.6f'%sum(gains))
    if c['zones']:print('  zones=%d won=%d hits=%d accepted=%d dirty=%d opened=%d closed=%d W/P=%d/%d winW/winP=%d/%d profit=%.7f after=%.7f'%(c['zones'],c['wins'],c['hits'],c['accepts'],c['dirty'],c['enter'],c['close'],c['window'],c['inv'],c['winW'],c['winP'],c['plus'],c['after']))
