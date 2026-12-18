"""Cross-check all 256 inputs and the additional direct E5 comparison separately."""
from lab import *
import independent_panel as audit
import panel_health
E=HERE/'evidence'
def evaluate(judged):
    audit.verify('e5',judged)
    seq=[x for j in range(1,6)for x in read(E/f'e{j}-inputs.csv')]
    assert len(seq)==len({x['input_sha']for x in seq})==256
    a=read(E/'e5-results.csv')
    assert len(a)==96 and {x['v'] for x in a}=={'V213','V213plus','V215'}
    for x in a:
        p=next(v for v in read(E/'delivery-bytes.csv') if v['name']==('V213.1' if x['v']=='V213plus' else x['v']))
        assert (x['index']=='0')==(x['source_sha']==p['sha'])
        if x['index']=='0':assert x['exe_sha']==p['exe']
    b=[];rec=[]
    for panel in ('e4','e5'):
        x=read(E/(panel+'-case-means.csv'))
        raw={(q['case'],q['v']):float(q['points'])for q in read(E/(panel+'-results.csv'))if q['index']=='0'}
        for y in x:
            if y['panel']!='standard':continue
            rec.append(dict(panel=panel,case=y['case'],family=y['family'],delta=float(y['V215'])-float(y['V213']),raw=raw[y['case'],'V215']-raw[y['case'],'V213']))
    write(E/'check45-graphs.csv',rec)
    for typ in ('delta','raw'):
        for tag in ('e4','e5','join'):
            data=[x for x in rec if tag=='join' or x['panel']==tag]
            a0=np.array([v[typ] for v in data]);family=sorted(set(x['family'] for x in data))
            assert len(family)==16
            fam=np.array([statistics.mean(v[typ] for v in data if v['family']==g) for g in family])
            assert abs(fam.mean()-a0.mean())<1.e-9
            lo,hi=np.quantile(np.random.default_rng(334062).choice(a0,(30000,len(a0))).mean(axis=1),[.025,.975])
            l,h=np.quantile(np.random.default_rng(784015).choice(fam,(30000,len(fam))).mean(axis=1),[.025,.975])
            b.append(dict(estimator=typ,panel=tag,n=len(a0),families=len(fam),wins=int((a0>1.e-10).sum()),losses=int((a0< -1.e-10).sum()),
                mean=a0.mean(),median=np.median(a0),low=lo,high=hi,family_low=l,family_high=h,drop_family=np.sort(fam)[:-1].mean()))
            print(b[-1],flush=True)
    write(E/'check45-effects.csv',b)
    panel_health.report([f'e{i}'for i in range(1,6)])
    if judged:
        s=[x for k in [0,1] for x in read(E/f'e5-judge-{k}.csv')]
        print('E5 valid',sum(x['verdict']=='valid'for x in s),max(float(x['error'])for x in s),sum(float(x['judge_cpu'])for x in s))
if __name__=='__main__':evaluate('--judged'in sys.argv)
