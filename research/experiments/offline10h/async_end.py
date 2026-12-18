"""T33b: use previous records at fixed lags, with no oracle."""
from async_order import *
OFFSETS=(1,2,4,8,16,32)
def run_all(label,budget):
    rows=[];times=[];solutions=[]
    for c in dev():
        z,h=run.readcase(c)
        orders=[];pairs=[];tags=[]
        for k in [0,1,3,4,5]:
            data=loadraw(c,5,k,z.n)['a'].astype(int)
            i=len(orders);orders.append(data[-1].tolist())
            for w in OFFSETS:
                j=len(orders);orders.append(data[max(0,len(data)-1-w)].tolist())
                pairs.append((i,j,1,budget,0));tags.append((k,w))
        t,st=query(z,orders,pairs,label);times.append(dict(case=c,**st))
        for rec,(k,w) in zip(t,tags):
            root=sol(z,orders[rec['a']])[-1];delta=rec['score']-root if rec.get('valid') else 0.
            row=dict(case=c,seed=run.SEED[k],w=w,root=root,score=max(root,root+delta),gain=max(delta,0.),ok=rec['ok'],valid=rec.get('valid',0),labels=rec['labels'],pre=rec['plan_ns'],ns=rec['solve_ns'],width=rec['peak'],bound=rec['bound'])
            rows.append(row)
            if delta>1.e-10:solutions.append(dict(**row,input_sha=h,order=' '.join(map(str,rec['order']))))
        print(c,round(st['wall'],4),len(solutions),flush=True)
    write(WORK/(label+'-full.csv'),rows);write(HERE/'evidence'/(label+'-process.csv'),times)
    if solutions:write(HERE/'evidence'/(label+'-wins.csv'),solutions)
    results=[]
    for w in OFFSETS:
        for cumulative in [0,1]:
            q=[r for r in rows if r['w']==w or cumulative and r['w']<=w]
            sums=collections.defaultdict(list)
            for r in q:sums[(r['case'],r['seed'])].append(r)
            gain=np.array([max(r['gain'] for r in a) for a in sums.values()])
            us=np.array([sum(r['ns']+r['pre'] for r in a)/1000 for a in sums.values()])
            m=dict(w=w,cumulative=cumulative,roots=len(gain),n=len(q),ok=sum(x['ok'] for x in q),valid=sum(x['valid'] for x in q),wins=int((gain>1.e-10).sum()),mean=float(gain.mean()),high=float(gain.max()),us_mean=float(us.mean()),us_med=float(np.median(us)),us_max=float(us.max()))
            results.append(m);print(m)
    write(HERE/'evidence'/(label+'-summary.csv'),results)
if __name__=='__main__':
    p=argparse.ArgumentParser();p.add_argument('--label',default='t33b');p.add_argument('--budget',type=int,default=240000)
    a=p.parse_args();run_all(a.label,a.budget)
