"""Graph-level paired effects, trajectory slices, arc stability, compact reproducible tables."""
from run import *
import itertools, collections, csv, math, statistics
from verify import replay
def load(label):
    return [dict(json.loads(p.read_text()),path=p) for p in sorted(tname(label).glob('*.json'))]
def records(row):
    return loadtrace(tracefile(row['path']).read_bytes(),len(row['order']))
def table(p,rows,header=None):
    assert rows
    with p.open('w',encoding='utf-8',newline='') as f:
        w=csv.DictWriter(f,fieldnames=header or list(rows[0]),extrasaction='ignore',lineterminator='\n')
        w.writeheader()
        for r in rows:w.writerow({k:(round(float(v),10) if isinstance(v,(float,np.floating)) else v) for k,v in r.items()})
def shape(a,b):
    """Fraction of edges shared, footrule per job, inversions per pair and diameter of crossing front."""
    x=np.array(a)-1;y=np.array(b)-1;n=len(x)
    pos=np.argsort(y)[x];inv=np.triu(pos[:,None]>pos[None,:],1).sum()
    front=((pos[None,:]>=np.arange(n)[:,None]) & (np.arange(n)[None,:]<np.arange(n)[:,None])).sum(axis=1)
    return dict(common=float((np.diff(pos)==1).mean()),foot=float(np.abs(pos-np.arange(n)).mean()),
                kendall=float(2*inv/(n*(n-1))),front=int(front.max()))
def pieces(a,b):
    """Log differences converted to points using the logarithmic mean."""
    assert a['B']==b['B'] and min(a['score'],b['score'])>0
    g=math.log(b['quality']/a['quality']);e=(a['E']-b['E'])*.002;c=(a['cost']-b['cost'])/a['B']
    d=g+e+c
    scale=a['score']*(math.expm1(d)/d if d else 1.)
    assert abs(b['score']-a['score']-d*scale)<1.e-9
    return dict(gain=g*scale,risk=e*scale,fee=c*scale)
def events(r):
    arr=records(r);a=arr['a'];n=a.shape[1];z,_=readcase(r['case'])
    # The detailed audit checks legality elsewhere. Recalculate numerical scores once.
    a=a.astype(np.int32)-1
    o=z.o[a];c=((z.L+o.cumsum(axis=1)-o)*z.p[a]).sum(axis=1)+z.o@z.q
    g=z.Q+z.s[a[:,:-1],a[:,1:]].sum(axis=1)
    e=z.r[a[:,:-1],a[:,1:]].sum(axis=1)
    d=z.Q+100000*(z.n-1)
    pts=100*(g/d if d else 1.)*np.exp(-c/z.B-2.e-6*e)
    assert abs(pts[-1]-r['score'])<1.e-8
    return arr,pts,c,g,e
def slices(r):
    t,x,c,g,e=events(r)
    out={}
    for sec in [.25,1,2,5,10,25,50,75,90,100,200]:
        if sec>=r['seconds']:continue
        i=t['t'].searchsorted(sec,side='right')-1
        if i<0: continue
        a=t['a'][i]
        y=shape(a,r['order'])
        s=bench.score(readcase(r['case'])[0],a.astype(int)-1)
        assert abs(x[i]-s['score'])<1.e-9
        out[sec]=dict(value=float(x[i]),hits=i+1,phase=t['phase'][i],**pieces(s,r),**y)
    return out
def arc_counts(orders):
    n=len(orders[0]);f=np.zeros((n,n),dtype=np.int32)
    for order in orders:
        x=np.asarray(order)-1
        f[x[:-1],x[1:]]+=1
    return f
def frequency(a,others,target):
    f=arc_counts([r['order'] for r in others])
    b=arc_counts([target['order']])
    x=np.array(a['order'])-1;edges=x[:-1],x[1:]
    support=f[edges];lab=b[edges]
    return np.bincount(support,minlength=len(others)+1),np.bincount(support,weights=lab,minlength=len(others)+1)
def effects(rows,verbose=False):
    groups=collections.defaultdict(dict);result=[];hist=[];cut=[]
    for r in rows:
        groups[r['case'],r['version']][r['seed']]=r
    for (case,v),data in sorted(groups.items()):
        if not all(i in data for i in SEED[:8]):continue
        assert all(r['status']=='ok' for r in data.values())
        five=[data[SEED[k]] for k in [0,1,3,4,5]];a=five[0]
        mid=data[SEED[2]];l=data[SEED[7]]
        assert set(x['seconds'] for x in five)=={5} and mid['seconds']==25 and l['seconds']==100
        best=max(five,key=lambda q:q['score'])
        sh=shape(a['order'],l['order'])
        same=shape(a['order'],five[1]['order'])
        sl=slices(l)
        d=dict(case=case,version=v,short=a['score'],shortavg=statistics.mean(x['score'] for x in five),
               best5=best['score'],v25=mid['score'],v25b=data[SEED[6]]['score'],v100=l['score'],
               d25=mid['score']-best['score'],d100=l['score']-a['score'],d100best=l['score']-best['score'],
               at5=sl[5]['value']-a['score'],at25=sl[25]['value']-mid['score'],
               late=l['score']-sl[75]['value'],step_ratio=l['steps']/max(1,a['steps']),
               short_common=same['common'],short_foot=same['foot'],short_kendall=same['kendall'],
               **pieces(a,l),**sh)
        result.append(d)
        for sec,info in sl.items():cut.append(dict(case=case,version=v,sec=sec,**info))
        n=len(a['order'])
        f=arc_counts([x['order'] for x in five]);b=arc_counts([l['order']])
        # Unique arcs, not per-run multiplicities. Support 0 omitted from precision but counted for recall.
        for k in range(6):
            hist.append(dict(case=case,version=v,support=k,offered=int((f==k).sum()) if k else 0,
                             hit=int(((f==k)&(b==1)).sum()),total=n-1))
        if verbose: print(v,case,' '.join(f'{k}={d[k]:.4f}' for k in ('d25','d100','gain','risk','fee','common','at5','late')))
    return result,hist,cut
def summary(e,h):
    for label in ['ALL']+BASE:
        s=[r for r in e if label=='ALL' or r['version']==label]
        if not s:continue
        print(label,len(s),'pairs',' '.join(f'{k}={np.mean([d[k] for d in s]):.5f}' for k in
                      ['d25','d100','d100best','at5','at25','gain','risk','fee','short_common','common','foot','kendall','late','step_ratio']))
        print('wins',' '.join(f'{k}={sum(d[k]>1.e-9 for d in s)}' for k in ['d25','d100','d100best','gain','risk','fee']))
    c=collections.Counter();w=collections.Counter()
    for a in h:c[a['support']]+=a['offered'];w[a['support']]+=a['hit']
    print('arc survival (support,hits,offered,precision,fraction of 100s terminal edges)')
    for k in range(6):print(k,w[k],c[k],round(w[k]/max(1,c[k]),4) if k else '-',round(w[k]/max(1,sum(w.values())),4))
def graph_means(rows,k):
    m=collections.defaultdict(list)
    for r in rows:m[r['case']].append(r[k])
    return np.array([np.mean(m[x]) for x in sorted(m)])
def bootstrap(x):
    rng=np.random.default_rng(29201767)
    lo,hi=np.quantile(rng.choice(x,size=(10000,len(x))).mean(axis=1),[.025,.975])
    return float(lo),float(hi)
def report(output,verbose=False):
    rows=load('ref')
    e,h,c=effects(rows,verbose)
    print('complete',len(rows),collections.Counter(r['status'] for r in rows))
    summary(e,h)
    if e:
        for k in ['d25','d100','d100best','gain','risk','fee']:
            z=graph_means(e,k);print(k,'graphs',len(z),'mean %.6f median %.6f ci %.6f %.6f wins %d'%(np.mean(z),np.median(z),*bootstrap(z),sum(z>1.e-9)))
    if output:
        output.mkdir(parents=True,exist_ok=True)
        assert len(e)==64*3 and len(rows)==1536
        table(output/'effects.csv',e);table(output/'frequency.csv',h);table(output/'slices.csv',c)
        table(output/'runs.csv',rows,['case','version','seconds','seed','score','quality','cost','B','E','status','wall','cpu','peak_ws','internal','loops','steps','work','events','first','last','source_sha','input_sha','trace_sha'])
if __name__=='__main__':
    p=argparse.ArgumentParser()
    p.add_argument('--out',type=Path)
    p.add_argument('--verbose',action='store_true')
    opts=p.parse_args()
    report(opts.out,opts.verbose)
