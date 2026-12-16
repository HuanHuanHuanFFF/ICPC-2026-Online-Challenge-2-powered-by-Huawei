"""Diagnostic transfer of calendar-based ranks. Mode 8 alone reads reference ranks."""
from calibration import *
import guide_mean,oracle_guidance
PATH0=WORK/'model16'
def make(start,count):
    PATH0.mkdir(exist_ok=True)
    targets={(r['case'],r['version']):r for r in load('ref') if r['seconds']==100}
    for c,*_ in list(spec('dev'))[start:start+count]:
        f=PATH0/(c+'.rank')
        pred=predict(c)
        z,scale,P,W,mask,a=readprob(c)
        u=pred['calendar']
        sd=np.sqrt(np.maximum(0.,(P@(np.arange(1,z.n+1)**2))-u**2))
        shrunk=(z.n+1)/2+(u-(z.n+1)/2)*np.clip(1.1-.003*sd,.70,1.)
        oracle=np.mean([1+np.argsort(targets[c,v]['order']) for v in BASE],axis=0)
        ranks=[u,pred['capacity'],pred['weak'],pred['core'],u,u,1+np.argsort(np.argsort(u)),oracle,shrunk]
        raw=('\n'.join(' '.join(map(str,np.rint(np.clip(x,1,z.n)).astype(int))) for x in ranks)+'\n').encode()
        if f.exists():assert f.read_bytes()==raw
        else:f.write_bytes(raw)
def src():
    s=guide_mean.source_b()
    s=one(s,'k<=7;k++','k<=9;k++')
    s=one(s,'if(mode==k||(mode==10&&k==1))','if(mode==k)')
    s=one(s,'if(mode==8){','if(false){')
    s=one(s,'double v=mode==9?-loss:mode==10?t+loss:mode==11?loss:t;','double v=mode==6?t+loss:t;')
    s=one(s,'if(mode)scale=edgeScale*.0006','if(mode)scale=edgeScale*(mode==5?.00014:.0006)')
    return s
if __name__=='__main__':
    p=argparse.ArgumentParser()
    p.add_argument('--make',action='store_true');p.add_argument('--run',action='store_true')
    p.add_argument('--start',type=int,default=0);p.add_argument('--count',type=int,default=16)
    p.add_argument('--time',type=float,default=2.2);p.add_argument('--slots',type=int,default=3)
    p.add_argument('--label',default='r16');p.add_argument('--until');p.add_argument('--save',type=Path)
    opts=p.parse_args()
    if opts.make:aliases('R16',src(),range(10))
    if opts.run:
        make(opts.start,opts.count)
        jobs=design([f'R16_{i}' for i in range(10)],'dev',opts.start,opts.count,opts.time,[2,3])
        execute(opts.label,jobs,opts.slots,dt.datetime.fromisoformat(opts.until).timestamp() if opts.until else None,
            False,dict(OFF_GUIDE='build/cf2291/offline5h/model16/%CASE%.rank'))
    oracle_guidance.analyze(opts.label,opts.save)
