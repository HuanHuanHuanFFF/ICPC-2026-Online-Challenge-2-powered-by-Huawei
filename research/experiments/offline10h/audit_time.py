"""Report observed Windows process CPU and elapsed times separately. No model token-time estimates."""
from bench10 import *
def seconds(x):return dt.datetime.fromisoformat(x).timestamp()
def make(label,groups):
    rows=[]
    for p in sorted(GROUP.glob('*')):
        if not p.is_dir() or p.name not in groups:continue
        jobs=load(p.name)
        if not jobs:continue
        plan=json.loads((p/'plan.txt').read_text());assert len(jobs)==len(plan['keys']),p.name
        a=sorted((seconds(x['start']),seconds(x['stop'])) for x in jobs)
        end=-1;busy=0
        for u,v in a:
            assert v>=u
            busy+=max(0.,v-max(end,u));end=max(end,v)
        span=end-a[0][0]
        sensors=(p/'load.tsv').read_text().splitlines()
        w=[r.split('\t') for r in sensors if r.strip()]
        rec=dict(group=p.name,n=len(jobs),valid=sum(x['status']=='ok' for x in jobs),
          start=min(x['start'] for x in jobs),end=max(x['stop'] for x in jobs),span=round(span,3),wall_sum=round(sum(x['wall'] for x in jobs),6),cpu=round(sum(x['cpu'] for x in jobs),6),
          union=round(busy,3),uncovered=round(span-busy,3),max_life=max(x.get('os_lifetime',x['wall']) for x in jobs),max_ws=max(x['peak_ws'] for x in jobs),
          min_avail_mib=min(int(k[2]) for k in w),max_load=max(float(k[1]) for k in w),slots=max(int(k[4]) for k in w))
        rows.append(rec)
    assert set(groups)=={x['group'] for x in rows}
    write(HERE/'evidence'/(label+'-process-usage.csv'),rows)
    print(label,len(rows),sum(x['n'] for x in rows),sum(x['valid'] for x in rows),sum(x['cpu'] for x in rows),sum(x['wall_sum'] for x in rows),min(x['min_avail_mib'] for x in rows))
H3='t02 t03b t04 t06 t08 t11 t12 t12b t13b t13c t16 t16b t17 t19 t20 t20b t23 t25 t25b t27b t31 t31b t32'.split()+[k+str(v) for k in ['edge','pressure','smoke'] for v in range(207,211)]
if __name__=='__main__':
    a=argparse.ArgumentParser();a.add_argument('--label',default='h3');a.add_argument('--groups',nargs='*')
    o=a.parse_args();make(o.label,o.groups or H3)
