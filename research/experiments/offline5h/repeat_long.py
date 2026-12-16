"""Compare two independently scheduled 100s runs to the 10 within-graph short pairs."""
from analyze import *
def overlap(z,r):
    a=np.asarray(z['order'])-1;b=np.asarray(r['order'])-1
    pos=np.argsort(b)[a];n=len(a)
    before=np.triu(pos[:,None]>pos[None,:],1)
    return [(np.diff(pos)==1).mean(),before.sum()*2./(n*(n-1)),np.abs(pos-np.arange(n)).mean(),
            abs(z['score']-r['score']),abs(z['cost']-r['cost'])/r['B']]
def run(save=None):
    z={(r['case'],r['version'],r['seed']):r for r in load('ref')}
    data=load('repeat100');out=[]
    for r in data:
        case=r['case'];v=r['version']
        s=[z[case,v,SEED[i]] for i in [0,1,3,4,5]]
        q=z[case,v,SEED[7]]
        assert q['input_sha']==r['input_sha'] and q['source_sha']==r['source_sha'] and q['exe_sha']==r['exe_sha']
        assert q['status']==r['status']=='ok' and q['seed']!=r['seed'] and r['seconds']==100
        a=overlap(q,r)
        b=np.mean([overlap(x,y) for x,y in itertools.combinations(s,2)],axis=0)
        c=np.mean([overlap(x,y) for x in [q,r] for y in s],axis=0)
        freq=arc_counts([x['order'] for x in s])
        p=arc_counts([q['order']]);t=arc_counts([r['order']])
        stats=dict(case=case,version=v,seed=r['seed'],score=r['score'],prior=q['score'],avg5=np.mean([x['score'] for x in s]),
            both=float((q['score']+r['score'])*.5)-np.mean([x['score'] for x in s]),
            rare=int(((freq==0)&(p>0)).sum()),other=int(((freq==0)&(t>0)).sum()),
            new_common=int(((freq==0)&(p>0)&(t>0)).sum()),all5=int((freq==5).sum()),
            kept=int(((freq==5)&(p>0)&(t>0)).sum()))
        for k,i in enumerate(['edge','kendall','foot','absd','cost']):
            for pre,u in zip(['long','short','mixed'],[a,b,c]):stats[pre+'_'+i]=u[k]
            stats['delta_'+i]=a[k]-b[k]
        out.append(stats)
    complete=[q for q in out if sum(r['case']==q['case'] for r in out)==len(BASE)]
    print(len(out),'total records,',len(complete),'on complete graphs')
    if not complete:return
    for k in ['edge','kendall','foot','absd','cost']:
        diff=graph_means(complete,'delta_'+k)
        print(k,' '.join('%s %.6f'%(p,np.mean([x[p+'_'+k] for x in complete])) for p in ['long','short','mixed']),
              'delta %.6f [%.6f %.6f]'%(diff.mean(),*bootstrap(diff)))
    for k in ['rare','other','new_common','all5','kept']:print(k,sum(q[k] for q in complete))
    if save:
        assert len(complete)==96 and {q['case'] for q in complete}=={x[0] for x in list(spec('dev'))[:32]}
        table(save,complete)
        with save.with_name('long-orders.jsonl').open('w',encoding='ascii',newline='\n') as f:
            for r in data:
                print(json.dumps({k:r[k] for k in ['case','version','seconds','seed','score','cost','quality','E','order','input_sha','source_sha','wall','cpu','steps','loops','events']},separators=(',',':')),file=f)
if __name__=='__main__':
    p=argparse.ArgumentParser();p.add_argument('--save',type=Path)
    run(p.parse_args().save)
