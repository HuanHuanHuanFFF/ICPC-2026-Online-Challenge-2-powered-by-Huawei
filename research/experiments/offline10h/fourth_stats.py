"""Predeclared four-panel sensitivity. AL262 remains the comparator.
E2 and E3 contain three matched seeds, E4 two; each graph has unit weight.
"""
from lab import *
import independent_panel,replicate,panel_health
import argparse
E=HERE/'evidence'
def summarize(judged):
    independent_panel.verify('e4',judged)
    names=['e2','e3','e4']
    replicate.panel(names,[(['e4'],pair) for pair in [('AL262','V213'),('AL262','V215'),('V213','V215')]]+[(names,('AL262','V213'))],'fourth')
    table=[]
    for k in ['e1']+names:
        table+=read(E/(k+'-inputs.csv'))
    assert len(table)==len(set(x['input_sha'] for x in table))==240
    a=[]
    for k in names:
        v=read(E/(k+'-case-means.csv'));assert len(v)==60
        raw={(x['case'],x['v']):float(x['points']) for x in read(E/(k+'-results.csv')) if x['index']=='0'}
        for x in v:
            c=x['case']
            a.append(dict(batch=k,case=c,family=x['family'],panel=x['panel'],all=float(x['V213'])-float(x['AL262']),
                          raw=raw[c,'V213']-raw[c,'AL262']))
    write(E/'e234-v213.csv',a)
    stats=[]
    for scope in ['standard','shift','structure','non-special','all']:
        for typ in ['all','raw']:
            b=collections.defaultdict(list)
            for x in a:
                if scope=='all' or scope==x['panel'] or scope=='non-special' and x['panel']!='structure':
                    b[x['family']].append(x[typ])
            z=np.array([v for f in sorted(b) for v in b[f]])
            lo,hi=np.quantile(np.random.default_rng(5017851).choice(z,(30000,len(z))).mean(axis=1),[.025,.975])
            sizes=np.array([[sum(b[f]),len(b[f])] for f in sorted(b)])
            v=sizes[np.random.default_rng(847921).integers(0,len(b),(30000,len(b)))].sum(axis=1)
            l,h=np.quantile(v[:,0]/v[:,1],[.025,.975])
            drop=[(z.sum()-sum(b[f]))/(len(z)-len(b[f])) for f in sorted(b)]
            row=dict(scope=scope,seed=typ,n=len(z),m=len(b),wins=int((z>1.e-10).sum()),ties=int((abs(z)<=1.e-10).sum()),loss=int((z< -1.e-10).sum()),
                     avg=z.mean(),median=np.median(z),lo=lo,hi=hi,clo=l,chi=h,worst_drop=min(drop),remove=sorted(b)[np.argmin(drop)],
                     positive_families=int((sizes[:,0]>1.e-9).sum()))
            stats.append(row)
            print('STACK',*[row[t] for t in ('scope','seed','n','wins','ties','avg','clo','chi','worst_drop')])
    write(E/'e234-summary.csv',stats)
    panel_health.report(['e1']+names)
if __name__=='__main__':
    a=argparse.ArgumentParser();a.add_argument('--judged',action='store_true')
    x=a.parse_args();summarize(x.judged)
