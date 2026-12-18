"""Paired conditional intervention summary, grouped by full graph."""
from lab import *
import surgery
def pairs():
    names=[]
    for p in sorted(surgery.DIR.glob('*.json')):
        meta=json.loads(p.read_text());c=meta['case'];names.append(c)
        file=p.with_suffix('.csv')
        assert sha(file)==meta['result']
        data=read(file)
        groups=collections.defaultdict(dict)
        for row in data:
            t={k:float(v) if k!='kind' else v for k,v in row.items()}
            groups[t['id']][int(t['rep']),int(t['accept'])]=t
        assert len(groups)==meta['queries']
        for i,h in groups.items():
            a=h[0,1];b=h[0,0];end=a['target'];peak=a['peak'];prev=int(a['base'])
            assert abs(h[0,prev]['best']-end)<1e-8
            if a['kind'] in ['wait','burst']:assert prev==1 and end>=peak
            row=dict(case=c,id=int(i),kind=a['kind'],lag=int(a['lag']),phase=int(a['progress']*4),start=a['start'],immediate=a['alternative']-a['start'],dist=a['dist1']-a['dist0'],foot=a['foot'],cut=a['cut'],span=a['span'],steps=a['stop']-a['at'],duration=a['duration'],gap=a['recordGap'],deltaT=a['deltaT'],target=end-peak)
            for tag,it in [('orig',[0]),('fresh',range(1,meta['reps']+1))]:
                avg=lambda k,act:statistics.mean(h[r,act][k] for r in it)
                chance=lambda act:statistics.mean(h[r,act]['hit']>=0 for r in it)
                row.update({tag+'gain':avg('best',1)-avg('best',0),tag+'cur':avg('cur',1)-avg('cur',0),tag+'aca':chance(1),tag+'acr':chance(0),tag+'reach':statistics.mean(h[r,0]['best']>=end-1e-9 for r in it),tag+'novel':statistics.mean(h[r,1]['best']>=end-1e-9 for r in it)})
            yield row
def summarize():
    data=list(pairs())
    print('queries',len(data),'graphs',len({r['case'] for r in data}))
    out=[]
    for split in ['dev0','dev1','both']:
        a=data if split=='both' else [r for r in data if r['case'].startswith(split)]
        for kind,lag in sorted({(x['kind'],x['lag']) for x in a}):
            t=[r for r in a if r['kind']==kind and r['lag']==lag]
            if not t:continue
            m={k:statistics.mean(r[k] for r in t) for k in list(t[0])[5:]}
            row=dict(split=split,kind=kind,lag=lag,count=len(t),**m)
            out.append(row)
            if split=='both':print(kind,lag,len(t),' '.join(str(round(row[k],6)) for k in ['steps','immediate','target','origreach','origgain','freshgain','freshcur','freshaca','freshacr','freshnovel','freshreach']))
    write(HERE/'evidence'/'surgery.csv',out)
    rec=[]
    for (case,kind,lag) in sorted(set((r['case'],r['kind'],r['lag']) for r in data)):
        g=[r for r in data if (r['case'],r['kind'],r['lag'])==(case,kind,lag)]
        rec.append(dict(case=case,kind=kind,lag=lag,n=len(g),**{k:statistics.mean(r[k] for r in g) for k in ['target','origreach','origgain','freshgain','freshcur','freshaca','freshacr','freshnovel','freshreach']}))
    write(HERE/'evidence'/'surgery-graphs.csv',rec)
    for typ in ['wait','burst','controlA','controlR']:
        r=[z for z in data if z['kind']==typ]
        if not r:continue
        ca=sorted(set(z['case'] for z in r))
        b=np.array([np.mean([z['freshgain'] for z in r if z['case']==c]) for c in ca])
        s=np.random.default_rng(413251).choice(b,(6000,len(b))).mean(axis=1)
        print(typ,len(ca),'by graph',b.mean(),np.quantile(s,[.025,.975]),sum(b>0))
if __name__=='__main__':summarize()
