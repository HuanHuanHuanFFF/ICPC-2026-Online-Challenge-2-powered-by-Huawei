"""Exact sequence of 256-scan blocks. Names are Y followed by additional policies."""
from labfast import *
import collections
def data(label):
    rows=collections.defaultdict(list)
    for q in sorted((WORK/label).glob('*.json')):
        x=json.loads(q.read_text());p=q.with_suffix('.txt')
        assert sha(p)==x['trace']
        with p.open() as f:
            m,phase=map(int,next(f).split())
            table=[tuple(map(int,line.split())) for line in f]
        names='B'+x['name'][1:]
        assert m==len(names) and phase==x['rep']
        rows[x['name'],x['case']].append(table)
    for (setname,case),blocks in sorted(rows.items()):
        names='B'+setname[1:]
        if len(blocks)<len(names):continue
        assert len(blocks)==len(names)
        assert len(set(len(b) for b in blocks))==1
        val={n:[] for n in names}
        for samples in zip(*blocks):
            assert len(set(z for _,_,z,_ in samples))==len(names)
            assert len(set((y,w) for _,y,_,w in samples))==1
            for t,_,i,_ in samples:val[names[i]].append(t)
        for n in names[1:]:
            base=val['B'];aft=val[n]
            ratios=[u/v for u,v in zip(base,aft) if u>0 and v>0]
            r=sorted(ratios)
            assert len(r)==len(base)
            yield dict(name=setname,case=case,arm=n,blocks=len(r),wins=sum(x>1 for x in r),median=statistics.median(r),
                total=sum(base)/sum(aft),geom=statistics.geometric_mean(r),p10=r[len(r)//10],p90=r[len(r)*9//10])
def review(labels,save=None,detail=False):
    d=[x for label in labels for x in data(label)]
    if not d:return
    if save:report(d,save)
    for n in sorted({r['name'] for r in d}):
        for a in n[1:]:
            z=[r for r in d if r['name']==n and r['arm']==a]
            print(n,a,len(z),sum(x['blocks'] for x in z),*(round(statistics.geometric_mean(x[k] for x in z),4) for k in ['median','total','geom']),sum(x['median']>1 for x in z))
            if detail:print(' '.join(x['case'][5:]+':'+str(round(x['median'],4)) for x in z))
if __name__=='__main__':
    a=argparse.ArgumentParser();a.add_argument('labels',nargs='+');a.add_argument('--save');a.add_argument('--detail',action='store_true')
    opt=a.parse_args();review(opt.labels,HERE/opt.save if opt.save else None,opt.detail)
