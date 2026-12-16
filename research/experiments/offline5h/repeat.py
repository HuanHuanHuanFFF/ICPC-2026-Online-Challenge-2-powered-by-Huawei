"""Repeated wall clocks at the unchanged submitted default RNG seeds."""
from trial import *
def measure(label,k,slots,cutoff):
    names=['AL262-raw','A299-raw']
    jobs=[(v,f,4.52,0) for f,*_ in list(spec('dev'))[48:64] for v in names]
    random.Random(51037+k).shuffle(jobs)
    execute(label,jobs,slots,cutoff,False,timeout=5.)
def stats(dest=None):
    base=[r for r in load('v202ordinary') if r['version'] in ['AL262-raw','A299-raw']]
    data=base+load('rep1')+load('rep2')
    group=collections.defaultdict(list)
    assert len(data)==96
    for r in data:group[r['case'],r['version']].append(r)
    out=[]
    for (case,name),rr in sorted(group.items()):
        assert len(rr)==3 and len({(r['source_sha'],r['exe_sha'],r['input_sha'],r['seed']) for r in rr})==1
        z=np.array([r['score'] for r in rr])
        out.append(dict(case=case,name=name,score0=z[0],score1=z[1],score2=z[2],sd=z.std(ddof=1),span=z.max()-z.min(),
                      distinct=len({tuple(r['order']) for r in rr}),valid=sum(r['status']=='ok' for r in rr)))
    for name in ['AL262-raw','A299-raw']:
        rows=[r for r in out if r['name']==name]
        print(name,len(rows),sum(r['valid'] for r in rows),sum(r['distinct']==3 for r in rows),
              np.median([r['sd'] for r in rows]),np.median([r['span'] for r in rows]),max(r['span'] for r in rows))
    if dest:table(dest,out)
if __name__=='__main__':
    p=argparse.ArgumentParser();p.add_argument('--run',action='store_true');p.add_argument('--slots',type=int,default=2)
    p.add_argument('--until');p.add_argument('--save',type=Path);o=p.parse_args()
    if o.run:
        for i in range(1,3):measure('rep'+str(i),i,o.slots,dt.datetime.fromisoformat(o.until).timestamp() if o.until else None)
    stats(o.save)
