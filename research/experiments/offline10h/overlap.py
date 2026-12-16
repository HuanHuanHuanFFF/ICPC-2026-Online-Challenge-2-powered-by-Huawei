"""Overlap of three independently implemented, no-future, immediate tails."""
from lab import *
def main():
    roots=read(HERE/'corridor/data/c43.csv');a=read(WORK/'t30b-records.csv');b=read(WORK/'t33b-full.csv')
    order=sorted(run.SEED[k] for k in [0,1,3,4,5])
    g={(v['case'],v['source'],v['k']):v for v in a}
    t={(v['case'],v['seed'],int(v['w'])):v for v in b}
    rows=[]
    for v in roots:
        c=v['case'];i=str(order[int(v['run'])]);q=float(v['root'])
        t0=float(v['delta'])
        u=g[c,'AL2625_'+i,'7']
        assert abs(q-float(u['root']))<1.e-9
        k7=float(u['gain']);k11=float(g[c,'AL2625_'+i,'11']['gain'])
        z=[t[c,i,w] for w in [1,2,4,8,16,32]]
        assert all(abs(q-float(d['root']))<1.e-8 for d in z)
        async6=max(float(d['gain']) for d in z);async3=max(float(d['gain']) for d in z[:3])
        rows.append(dict(case=c,seed=i,root=q,C43=t0,k7=k7,k11=k11,async3=async3,async6=async6,top=max(k11,t0,async6),over7=max(0.,k7-t0),over11=max(0.,k11-t0),over3=max(0.,async3-t0),over6=max(0.,async6-t0)))
    assert len(rows)==320
    write(HERE/'evidence/tail-overlap.csv',rows)
    for k in list(rows[0])[3:]:
        x=[q[k] for q in rows];print(k,sum(v>1.e-9 for v in x),round(statistics.mean(x),7))
    ours={(x['case'],x['index']):x for x in read(WORK/'t30-records.csv') if int(x['width'])==7 and float(x['interval'])>=10}
    theirs=read(HERE/'throughput/near.csv')
    assert len(ours)==len(theirs)==98
    q=max(abs(float(x['delta'])-float(ours[x['case'],x['index']]['actual'])) for x in theirs)
    assert q<1.e-9;print('independent',len(ours),q)
if __name__=='__main__':main()
