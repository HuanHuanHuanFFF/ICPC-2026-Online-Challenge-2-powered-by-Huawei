"""E3 independent verification and E2/E3 repeat, with family sensitivity."""
from lab import *
import argparse
E=HERE/'evidence'
def run(judged,quick):
    import independent_panel,replicate
    independent_panel.verify('e3',judged)
    p=[(['e3'],y) for y in itertools.combinations(['AL262','V213','V213plus','V214'],2)]
    p.append((['e2','e3'],('AL262','V213')))
    replicate.panel(['e2','e3'],p,'third')
    raw=[];scopes=[]
    for edition in ['e1','e2','e3']:
        table=read(E/(edition+'-inputs.csv'))
        for m in table:raw.append(m['input_sha'])
        g=read(E/(edition+'-results.csv'))
        assert len(g)==len(read(E/(edition+'-plan.csv')))
        assert [x['start'] for x in g]==sorted(x['start'] for x in g)
        scopes.append(dict(edition=edition,n=len(table),calls=len(g),valid=sum(x['admitted']=='1' for x in g),
            wall=sum(float(x['wall']) for x in g),cpu=sum(float(x['cpu']) for x in g),
            peak=max(int(x['peak_ws']) for x in g),slow=max(float(x['os_lifetime']) for x in g),
            start=g[0]['start'],end=g[-1]['stop'],plan=sha(E/(edition+'-plan.csv'))))
    assert len(raw)==len(set(raw))==180
    write(E/'sealed-timing.csv',scopes)
    if not quick:
        import acceptance,third_panel
        v='V214'
        acceptance.IDENT[v]=third_panel.formal.RAW[v]
        row=acceptance.check(v);row.update(acceptance.guards(v))
        write(E/'guard214-frozen.csv',[row])
        print(row)
    arr=[]
    groups=['standard','shift','structure','non-special','all']
    by={}
    for e in ['e2','e3']:
        for label in read(E/(e+'-results.csv')):
            if label['v'] not in ['V213','AL262']:continue
            key=(e,label['case'],int(label['index']))
            by.setdefault(key,{})[label['v']]=label
    assert len(by)==360
    for scope in groups:
        for idx in ['all','raw']:
            g=collections.defaultdict(list);family={};a=[]
            for (batch,name,k),row in by.items():
                if idx=='raw' and k:continue
                z0,z1=row['AL262'],row['V213']
                assert z0['seed']==z1['seed'] and z0['input_sha']==z1['input_sha']
                cat=z1['panel'];f=z1['family']
                if scope not in (cat,'all') and not(scope=='non-special' and cat!='structure'):continue
                gap=float(z1['points'])-float(z0['points'])
                g[name].append(gap);family[name]=f
            v={c:statistics.mean(d) for c,d in g.items()}
            assert len(set(map(len,g.values())))==1
            vals=np.array([v[k] for k in sorted(v)])
            n=len(vals);lo,hi=np.quantile(np.random.default_rng(856923).choice(vals,(30000,n)).mean(axis=1),[.025,.975])
            fam=sorted(set(family.values()))
            rows=[[x for j,x in v.items() if family[j]==f] for f in fam]
            ratios=np.array([[sum(r),len(r)] for r in rows])
            u=ratios[np.random.default_rng(2929031).integers(0,len(fam),(30000,len(fam)))].sum(axis=1)
            l,h=np.quantile(u[:,0]/u[:,1],[.025,.975])
            drop=np.array([(sum(vals)-sum(q))/(n-len(q)) for q in rows])
            obs=dict(panel=scope,initialization=idx,n=n,k=len(fam),pairs=sum(map(len,g.values())),avg=vals.mean(),median=np.median(vals),
                wins=int((vals>0).sum()),loss=int((vals<0).sum()),ties=int((vals==0).sum()),lo=lo,hi=hi,famlo=l,famhi=h,min_leave=drop.min(),
                critical=fam[np.argmin(drop)],without_best=np.sort(vals)[:-1].mean())
            arr.append(obs);print(scope,idx,n,round(vals.mean(),6),round(l,6),round(h,6),obs['wins'],obs['critical'],round(drop.min(),6))
    write(E/'e23-common.csv',arr)
if __name__=='__main__':
    p=argparse.ArgumentParser();p.add_argument('--judged',action='store_true');p.add_argument('--quick',action='store_true')
    x=p.parse_args();run(x.judged,x.quick)
