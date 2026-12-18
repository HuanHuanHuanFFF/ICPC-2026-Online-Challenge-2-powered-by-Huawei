"""Serialize actual ordered resource and timing observations. Report CPU-seconds per child."""
from lab import *
def report(labels):
    E=HERE/'evidence'
    rows=[]
    for label in labels:
        pts=read(E/(label+'-results.csv'))
        table=read(E/(label+'-inputs.csv'))
        assert len(table)==len(set(x['input_sha'] for x in pts))
        assert all(x['stop']<=y['start'] for x,y in zip(pts,pts[1:]))
        path=WORK/'runs'/label/'load.tsv'
        m=[t.split('\t') for t in path.read_text().splitlines()]
        def vec(j):return np.array([float(x[j]) for x in m])
        r=dict(label=label,inputs=len(table),runs=len(pts),passed=sum(x['admitted']=='1' for x in pts),start=pts[0]['start'],end=pts[-1]['stop'],
               elapsed=(dt.datetime.fromisoformat(pts[-1]['stop'])-dt.datetime.fromisoformat(pts[0]['start'])).total_seconds(),
               wall=sum(float(x['wall']) for x in pts),cpu=sum(float(x['cpu']) for x in pts),
               max_lifetime=max(float(x['os_lifetime']) for x in pts),peak_bytes=max(int(x['peak_ws']) for x in pts),
               samples=len(m),max_concurrency=int(max(vec(5))),min_mib=int(min(vec(2))),min_disk=int(min(vec(3))),
               utilization_median=float(np.median(vec(1))),utilization_99=float(np.quantile(vec(1),.99)),
               max_utilization=max(vec(1)))
        assert r['max_concurrency']<=1
        rows.append(r);print(r)
    write(E/'panel-health.csv',rows)
if __name__=='__main__':report(sys.argv[1:] or ['e1','e2','e3'])
