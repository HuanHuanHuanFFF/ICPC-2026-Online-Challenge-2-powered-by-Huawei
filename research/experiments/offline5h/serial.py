"""Repeat every program on a timing-affected case. The original result is never changed."""
from cold import *
def affected():
    return sorted({r['case'] for lab in ['audit42','novel42'] for r in load(lab) if r['status']!='ok' or r['wall']>=5})
def run(group,end):
    tasks=[(v+'-raw',c,4.52,0)for c in group for v in VERSIONS]
    if tasks:execute('serial42',tasks,1,end,False,timeout=5.)
def compare(save):
    out=[];ret={r['case']:{} for r in load('serial42')}
    for r in load('serial42'):ret[r['case']][r['version'][:-4]]=r
    if save:assert set(ret)==set(affected()) and all(len(g)==7 for g in ret.values())
    for label in ['audit','novel']:
        groups=collections.defaultdict(dict)
        for r in load(label+'42'):groups[r['case']][r['version'][:-4]]=r
        for what in ['initial','clean','serial']:
            g=[ret.get(c,v) if what=='serial' else v for c,v in groups.items() if what!='clean' or c not in ret]
            if not g:continue
            for v,b in [('V206','V203'),('V205','V203'),('V206','AL262'),('V204','V203'),('V204','AL262'),('V203.1','A299')]:
                delta=[row[v]['score']-row[b]['score']for row in g]
                z=np.array(delta);lo,hi=bootstrap(z)
                stats=dict(split=label,version=v,parent=b,group=what,n=len(g),mean=z.mean(),median=np.median(z),wins=sum(z>1e-9),ties=sum(abs(z)<=1e-9),losses=sum(z< -1e-9),low=lo,high=hi)
                out.append(stats)
                if b=='V203'and what in ['initial','clean']:print(label,v,what,len(g),stats['wins'],round(z.mean(),5),round(lo,5),round(hi,5))
    if save:table(HERE/'findings/release/cold-repetition.csv',out)
if __name__=='__main__':
    a=argparse.ArgumentParser();a.add_argument('--run',action='store_true');a.add_argument('--save',action='store_true');a.add_argument('--until')
    q=a.parse_args()
    if q.run:run(affected(),dt.datetime.fromisoformat(q.until).timestamp() if q.until else None)
    if q.save:compare(True)
