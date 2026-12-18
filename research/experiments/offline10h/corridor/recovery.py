from live import *
import collections
def build_value():
    s=raw()
    s=first(s,'namespace Learn {',(here/'recovery.hpp').read_text()+'\nnamespace Learn {')
    s=first(s,'if(estimate>seen*edgeScale){','Value::record(x,y,count-i-1,estimate,gap);if(estimate>seen*edgeScale){')
    hook=first((here/'drift.hpp').read_text(),'int pay=u[x]+v[y]+int(g*d[x][y]);','int pay=0;')
    s=first(s,'void chained(double end){',hook+'\nvoid chained(double end){')
    s=first(s,'double progress=(now-start)/(end-start);Flux::capture','double progress=(now-start)/(end-start);Drift::refresh(progress);Flux::capture')
    s=first(s,'int main(){read();','int main(int argc,char**argv){Drift::open(argc,argv);read();')
    s=first(s,'auto& res=feasible?best:cheap;', 'Value::save(argv[4]);Drift::report();auto& res=feasible?best:cheap;')
    compiler(s,'value')
def sample(split,seconds,seed,folder,only=None):
    loc=out/folder;loc.mkdir(exist_ok=True)
    for p in sorted((old/'cases').glob('dev'+split+'-*.in')):
        if only and p.stem not in only:continue
        final=loc/(p.stem+'.csv')
        temp=final.with_suffix('.part')
        with p.open('rb') as f:
            assert not run([str(out/'value.exe'),str(seconds),str(seed),'2',str(temp)],int(seconds+6),f,temp.with_suffix('.log'))
        temp.replace(final)
        z,C=load(p.stem)
        assert judge(temp.with_suffix('.log'),z,C)['status']=='ok'
def summary(folder):
    lines=[]
    for p in sorted((out/folder).glob('dev*.csv')):
        with open(p,newline='') as f:
            rows=[{k:float(v) for k,v in r.items()} for r in csv.DictReader(f)]
        for label,sel in [('all',lambda x:True),('seen',lambda x:x['bin']>=2),('next',lambda x:x['bin']>=2 and x['left']>=1),('deep',lambda x:x['bin']>=2 and x['left']==3),('low',lambda x:x['bin']<=1 and x['left']>=1),('high',lambda x:x['bin']>=4 and x['left']>=1)]:
            cells=[r for r in rows if 1<=r['ep']<=5 and sel(r)]
            if not cells:continue
            totals={k:sum(r[k] for r in cells) for k in rows[0]}
            n=totals['n']
            h={k:v/n for k,v in totals.items()}
            link=h['xx']+h['zz']+2*h['xz'];corr=h['xy']+h['zy']
            # Unconstrained one-feature coefficient and residualized coefficient against bias and prior.
            t=np.array([[1.,h['e'],h['x']+h['z'],h['d']],[h['e'],h['ee'],h['ex']+h['ez'],h['ed']],[h['x']+h['z'],h['ex']+h['ez'],link,h['xd']+h['zd']],[h['d'],h['ed'],h['xd']+h['zd'],h['dd']]])
            rhs=np.array([h['y'],h['ey'],corr,h['dy']])
            beta=np.linalg.lstsq(t,rhs,rcond=1.e-9)[0]
            lines.append(dict(case=p.stem,group=label,n=int(n),err=h['y2'],plus=h['y2']+link-2*corr,minus=h['y2']+link+2*corr,
                fit=corr/max(1.e-12,link),cross=corr,sd=link**.5,bias=beta[0],calib=beta[1],coef=beta[2],direct=beta[3]))
    with open(out/(folder+'-summary.csv'),'w',newline='') as f:
        w=csv.DictWriter(f,fieldnames=list(lines[0]),lineterminator='\n');w.writeheader();w.writerows(lines)
    for label in ['all','seen','next','deep','low','high']:
        r=[x for x in lines if x['group']==label]
        print(label,len(r),sum(x['n'] for x in r),{k:round(float(np.mean([x[k] for x in r])),6) for k in list(r[0])[3:]},'fit+',sum(x['fit']>0 for x in r),'coef+',sum(x['coef']>0 for x in r))
if __name__=='__main__':
    p=argparse.ArgumentParser()
    p.add_argument('--build',action='store_true')
    p.add_argument('--folder',default='c11')
    p.add_argument('--split',default='0')
    p.add_argument('--seconds',type=float,default=1.1)
    p.add_argument('--seed',type=int,default=55791383)
    p.add_argument('--only',nargs='+')
    p.add_argument('--summary',action='store_true')
    a=p.parse_args()
    if a.build:build_value()
    if not a.summary:sample(a.split,a.seconds,a.seed,a.folder,a.only)
    summary(a.folder)
