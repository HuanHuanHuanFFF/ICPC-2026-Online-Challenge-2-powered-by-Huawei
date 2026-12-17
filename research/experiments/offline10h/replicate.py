"""E1 and E2. Resample entire generator families as a deliberately wider sensitivity check."""
from lab import *
EVIDENCE=HERE/'evidence'
def panel(names,pairs,tag):
    effects=[];cluster=[]
    for labels,arms in pairs:
        a,b=arms;rows=[]
        for label in labels:
            rec=read(EVIDENCE/(label+'-results.csv'))
            raw={(x['case'],x['v']):float(x['points']) for x in rec if x['index']=='0'}
            obs=read(EVIDENCE/(label+'-case-means.csv'))
            assert len(obs)==60
            for t in obs:
                if t['panel']!='standard':continue
                c=t['case'];z=float(t[b])-float(t[a]);d=raw[c,b]-raw[c,a]
                rows.append((t['family'],label,c,z,d))
        assert len(set(c for f,l,c,z,d in rows))==len(rows)
        fam=sorted({f for f,l,c,z,d in rows})
        assert len(fam)==16
        for raw_flag in [0,1]:
            group={q:[v[3+raw_flag] for v in rows if v[0]==q] for q in fam}
            assert len({len(x) for x in group.values()})==1
            d=np.array([statistics.mean(group[q]) for q in fam])
            for k,q in enumerate(fam):
                cluster.append(dict(panel='+'.join(labels),a=a,b=b,raw=raw_flag,family=q,n=len(group[q]),delta=d[k],min=min(group[q]),max=max(group[q])))
            lo,hi=np.quantile(np.random.default_rng(2237141).choice(d,(30000,len(d))).mean(axis=1),[.025,.975])
            # Exact sign-flip tail under the additional randomization assumption only.
            # The synthetic family labels need not actually be exchangeable.
            seq=np.zeros(1)
            for v in d:seq=np.r_[seq-v,seq+v]
            tail=np.mean(np.abs(seq)>=abs(d.sum())-1.e-11)
            y=dict(panel='+'.join(labels),base=a,arm=b,raw=raw_flag,n=len(rows),m=len(d),avg=d.mean(),lo=lo,hi=hi,
                   positive=int((d>1.e-10).sum()),negative=int((d< -1.e-10).sum()),flip=tail,drop_hi=np.sort(d)[:-1].mean(),
                   best=fam[int(np.argmax(d))],worst=fam[int(np.argmin(d))])
            effects.append(y);print(y['panel'],a,b,raw_flag,*(round(y[k],6) for k in ['avg','lo','hi','positive','negative','flip','drop_hi']))
    write(EVIDENCE/(tag+'-families.csv'),cluster);write(EVIDENCE/(tag+'-family-effects.csv'),effects)
def first_two():
    common=[('AL262','V209'),('V208','V209'),('AL262','V208')]
    jobs=[([e],v) for e in ['e1','e2'] for v in common]+[(['e1','e2'],v) for v in common]
    jobs.extend([(['e2'],(v,'V213')) for v in ['AL262','V208','V209']])
    panel(['e1','e2'],jobs,'replicate')
if __name__=='__main__':first_two()
