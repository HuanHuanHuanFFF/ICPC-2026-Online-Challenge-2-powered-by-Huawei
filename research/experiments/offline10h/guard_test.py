"""Interleaved checks of ready-to-run bytes on the extended exceptional-job panel."""
from check import *
def many(label,versions,groups,slots):
    all0=[]
    if 'core' in groups:all0+=suite('pressure')
    if 'edge' in groups:all0+=suite('boundary')
    if 'new' in groups:
        table=read(HERE/'evidence/factored-locks.csv')
        for r in table:
            assert sha(loc(r['case']))==r['sha256'] and r['complete']=='1'
            all0.append(r['case'])
    if 'extra' in groups:
        for r in read(HERE/'evidence/fact-160-locks.csv'):
            assert sha(loc(r['case']))==r['sha256'] and r['complete']=='1'
            all0.append(r['case'])
    if 'smoke' in groups:all0+=suite('smoke')
    all0=list(dict.fromkeys(all0))
    for v in versions:
        f=AL if v=='AL262' else release.filename(v) if v in release.RELEASES else file(v)
        j=exe_info(v+'-raw')
        assert sha(f)==j['source_sha']
    jobs=panel([v+'-raw' for v in versions],all0,4.52,[0],shuffle=219433726)
    execute(label,jobs,slots,hard=True)
    if len(load(label))==len(jobs):
        report(label,versions[0]+'-raw',True,True);certify(label)
if __name__=='__main__':
    p=argparse.ArgumentParser();p.add_argument('--label',default='t42guard')
    p.add_argument('--versions',default='V209,V211');p.add_argument('--groups',default='edge,new')
    p.add_argument('--slots',type=int,default=1)
    a=p.parse_args();many(a.label,a.versions.split(','),a.groups.split(','),a.slots)
