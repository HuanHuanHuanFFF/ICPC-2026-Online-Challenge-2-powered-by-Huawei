"""Cross-variant screening. Any result above five wall seconds remains in the table as zero."""
from live import *
def benchset(folder,split,seed,modes,seconds=4.52):
    tasks=sorted(p.stem for p in (old/'cases').glob('dev'+split+'-*.in'))
    r=random.Random(seed+81071);r.shuffle(tasks)
    for c in tasks:
        arms=modes.copy();r.shuffle(arms)
        for m in arms:
            name,arm=m.split('-')
            trial(name,folder+'-'+name,seconds,split,seed,[int(arm)],250,{c})
def measure(folder,modes):
    seq={}
    allrows=[]
    for m in modes:
        name,arm=m.split('-')
        data=sorted((out/(folder+'-'+name)).glob('*-'+arm+'.json'))
        rows=[json.loads(p.read_text()) for p in data]
        assert rows and all(r['arm']==int(arm) for r in rows)
        oks=[]
        for r in rows:
            r['mode']=m
            r['points']=r['score'] if r['status']=='ok' and r['wall']<=5. and r['peak']<=268435456 else 0.
            oks.append(r['status']=='ok' and r['points']>0.)
        seq[m]=rows
        allrows+=rows
    with (out/(folder+'-scores.csv')).open('w',newline='') as f:
        w=csv.DictWriter(f,fieldnames=list(allrows[0]),lineterminator='\n');w.writeheader();w.writerows(allrows)
    for m in modes:
        rows=seq[m]
        v=lambda k:np.array([r[k] for r in rows])
        print('mode',m,len(rows),int((v('points')>0).sum()),'means',*(round(float(v(k).mean()),6) for k in ['points','score','wall','cpu','chains','steps','calls','adopted','own','saved']),'max wall',round(v('wall').max(),5))
        for b in modes[:modes.index(m)]:
            assert [(r['case'],r['seed'],r['input']) for r in rows]==[(r['case'],r['seed'],r['input']) for r in seq[b]]
            d=v('points')-np.array([r['points'] for r in seq[b]])
            print(m,b,round(float(d.mean()),6),round(float(np.median(d)),6),int((d>1.e-8).sum()),int((d<-1.e-8).sum()),round(d.min(),6),round(d.max(),6))
if __name__=='__main__':
    p=argparse.ArgumentParser()
    p.add_argument('--measure',action='store_true')
    p.add_argument('--folder',default='c12a')
    p.add_argument('--split',default='1')
    p.add_argument('--seconds',type=float,default=4.52)
    p.add_argument('--seed',type=int,default=781289211)
    p.add_argument('--modes',nargs='+',default=['c6-0','c6-1','c6-2','c6-5','c9-2'])
    args=p.parse_args()
    if not args.measure:benchset(args.folder,args.split,args.seed,args.modes,args.seconds)
    measure(args.folder,args.modes)
