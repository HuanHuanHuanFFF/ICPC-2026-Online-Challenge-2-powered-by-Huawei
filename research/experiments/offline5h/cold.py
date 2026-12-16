"""One new, separately seeded ordinary panel for both late safety additions."""
from trial import *
from cases import HOLD,SHIFT,generate
VERSIONS=['AL262','A299','V203','V203.1','V204','V205','V206']
def specs():
    for group,seeds,kinds in [('audit',[561127013,714957563],HOLD),('novel',[352339731],SHIFT)]:
        for j,seed in enumerate(seeds):
            for value in kinds.split():
                k,n=value.split(':')
                yield f'{group}{j}-{k}{n}',k,int(n),seed
def test(label,slots,cutoff):
    from release import report
    cases=[q for q in specs() if q[0].startswith(label)]
    assert len(cases)==(32 if label=='audit' else 12)
    jobs=[];rr=random.Random(7317294)
    for case,*rest in cases:
        a=[(v+'-raw',case,4.52,0)for v in VERSIONS]
        rr.shuffle(a);jobs.extend(a)
    execute(label+'42',jobs,slots,cutoff,False,timeout=5.)
    report(label+'42')
def summary(save):
    out=[];pairs=[('V206','V203'),('V205','V203'),('V204','V203'),('V206','AL262'),('V203.1','A299'),('V203','AL262')]
    for label in ['audit','novel']:
        result=load(label+'42');by=collections.defaultdict(dict)
        for r in result:by[r['case']][r['version'][:-4]]=r
        assert len(result)==(32 if label=='audit'else 12)*len(VERSIONS) and all(len(g)==7 for g in by.values())
        for v,b in pairs:
            z=np.array([q[v]['score']-q[b]['score']for q in by.values()]);lo,hi=bootstrap(z)
            row=dict(group=label,v=v,parent=b,n=len(z),mean=z.mean(),median=np.median(z),lower=lo,upper=hi,
              wins=sum(z>1e-9),ties=sum(abs(z)<=1e-9),losses=sum(z< -1e-9),
              valid=sum(q[v]['status']=='ok'for q in by.values()),max_wall=max(q[v]['wall']for q in by.values()),
              peak_MiB=max(q[v]['peak_ws']for q in by.values())/2**20)
            print(label,v,b,round(z.mean(),6),row['wins'],row['ties'],row['losses'],np.round([lo,hi],6),flush=True)
            out.append(row)
    if save:table(HERE/'findings/release/cold.csv',out)
if __name__=='__main__':
    p=argparse.ArgumentParser();p.add_argument('--generate',action='store_true');p.add_argument('--run',action='store_true')
    p.add_argument('--slots',type=int,default=4);p.add_argument('--until');p.add_argument('--save',action='store_true')
    a=p.parse_args()
    if a.generate:
        for q in specs():generate(*q)
    if a.run:
        for label in ['audit','novel']:test(label,a.slots,dt.datetime.fromisoformat(a.until).timestamp() if a.until else None)
    if a.save or not a.generate:summary(a.save)
