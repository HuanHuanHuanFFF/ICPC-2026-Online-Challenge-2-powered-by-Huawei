"""End-to-end validation of original, independently compiled single-file solvers."""
from publish import *
VERSIONS=['AL262','A299','V203','V203.1','V204']
def run(slots,until):
    for v in VERSIONS:
        m=json.loads((BIN/(v+'-raw.json')).read_text())
        assert m['source_sha']==sha(source(v+'-raw')) and m['exe_sha']==sha(BIN/(v+'-raw.exe'))
    for split,size in [('hold',64),('shift',24)]:
        testcases=list(spec(split))
        assert len(testcases)==size and all(casefile(n).is_file() for n,*_ in testcases)
        validate('final'+split,VERSIONS,size,slots,until,split,0)
def results(save=None):
    metrics=[];details=[]
    for split in ['hold','shift']:
        rows=load('final'+split)
        groups=collections.defaultdict(dict)
        names={case:k for case,k,*_ in spec(split)}
        for r in rows:
            assert r['case'] in names
            assert r['source_sha']==sha(source(r['version']))
            groups[r['case']][r['version'][:-4]]=r
        for v,b in [('V204','V203'),('V204','AL262'),('V204','V203.1'),('V203','AL262'),('V203.1','A299'),('V203.1','V203'),('A299','AL262')]:
            cases=[];fams=collections.defaultdict(list);cpu=[];gross=[];zeros=0
            for name,g in sorted(groups.items()):
                if v not in g or b not in g:continue
                z=g[v];p=g[b];x=z.get('score',0)-p.get('score',0)
                assert p['input_sha']==z['input_sha']
                cases.append(x);fams[names[name]].append(x);cpu.append((z['cpu']-p['cpu'])/4.52)
                if min(z.get('score',0),p.get('score',0))>0:gross.append(pieces(p,z))
                else:zeros+=1
            if not cases:continue
            a=np.array(cases);f=np.array([np.mean(x) for x in fams.values()]);lo,hi=bootstrap(a);l,h=bootstrap(f)
            g={k:np.mean([q[k] for q in gross]) for k in ['gain','fee','risk']}
            stats=dict(split=split,v=v,parent=b,n=len(a),total=a.sum(),mean=a.mean(),median=np.median(a),
                wins=sum(a>1.e-9),ties=sum(abs(a)<=1.e-9),losses=sum(a< -1.e-9),lower=lo,upper=hi,
                families=len(f),pos_families=sum(f>1.e-9),family_lo=l,family_hi=h,cpu_delta=np.mean(cpu),
                excluded_zeros=zeros,**g)
            if all(len(y)==len(next(iter(fams.values()))) for y in fams.values()) and len(f)>1:
                trim=(f.sum()-f)/(len(f)-1);stats.update(min_excl=trim.min(),max_excl=trim.max())
            metrics.append(stats)
            print(split,v,b,len(a),round(a.mean(),6),stats['wins'],stats['ties'],stats['losses'],np.round([lo,hi,l,h],6),
                  'families',stats['pos_families'],len(f),'cpu_delta',round(stats['cpu_delta'],4))
            for name,d in sorted(fams.items()):
                details.append(dict(split=split,v=v,parent=b,family=name,n=len(d),mean=np.mean(d),wins=sum(t>1e-9 for t in d)))
    if save:
        assert len(metrics)==14 and all(r['n']==(64 if r['split']=='hold' else 24) for r in metrics)
        table(FOLD/'held-by-family.csv',details);table(FOLD/'held-comparison.csv',metrics)
if __name__=='__main__':
    p=argparse.ArgumentParser();p.add_argument('--run',action='store_true');p.add_argument('--save',action='store_true')
    p.add_argument('--slots',type=int,default=3);p.add_argument('--until')
    o=p.parse_args()
    if o.run:run(o.slots,dt.datetime.fromisoformat(o.until).timestamp() if o.until else None)
    results(o.save)
