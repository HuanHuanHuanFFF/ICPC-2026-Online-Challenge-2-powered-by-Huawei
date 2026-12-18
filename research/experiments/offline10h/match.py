"""T11. Build graph-based teachers using the input only except for designated controls."""
from bench10 import *
import grouping,calibration,moments
DEST=WORK/'phase'
DEST.mkdir(exist_ok=True)
def build_all():
    s=one((HERE/'phase_match.cpp').read_text(),'#include "../assignment.hpp"',(HERE.parent/'assignment.hpp').read_text().replace('#pragma once',''))
    compile_cpp('phasematch',s,('T11',hashlib.sha256(s.encode()).hexdigest()),flags=['-O3','-std=gnu++23'])
    modes('T11',grouping.source(),range(18))
def prep(case):
    t=time.perf_counter()
    f=DEST/(case+'.bin')
    z,scale,P,W,mask,order=calibration.readprob(case)
    rich=moments.predict_m(case,json.loads((CACHE/'moments'/'weights.json').read_text()))['rich']
    n=z.n;xs=np.arange(1,n+1)
    teacher=grouping.archived(case,100,7)
    goal=np.argsort(teacher)+1
    sd=np.sqrt(np.maximum(0.,P@(xs*xs)-(P@xs)**2))
    m=np.full((n+1,n+1),-1e6)
    m[1:,1:]=np.where(mask,W,-1e6)
    m[0,1:]=np.where(z.windows[:,0]==0,0.,-1e6)
    m[1:,0]=np.where(z.windows[:,1]==n-1,0.,-1e6)
    with f.open('wb') as file:
        np.array([n,len(z.edges)],'<i4').tofile(file)
        for a in [rich,goal,sd,np.argsort(order)+1]:np.asarray(a,'<f8').tofile(file)
        for a in [z.windows.T+1,z.edges+1]:np.asarray(a,'<i4').tofile(file)
        m.astype('<f8').tofile(file)
    st,out,err=invoke([BIN/'phasematch.exe',f],f,timeout=18)
    if st['exit']:raise ValueError((case,err))
    raw=np.fromstring(out,sep=' ').reshape(18,n+3)
    assert np.isfinite(raw).all() and np.array_equal(raw[:,0],np.arange(18))
    v=np.rint(raw[:,3:]).astype(int)
    dest=DEST/(case+'.txt');text='\n'.join(' '.join(map(str,x)) for x in v)+'\n'
    if dest.exists():assert dest.read_text()==text
    else:dest.write_text(text)
    secs=time.perf_counter()-t
    for i,x in enumerate(v):
        d=x-goal
        yield dict(case=case,mode=i,elapsed=raw[i,1],dead=int(raw[i,2]),mae=np.abs(d).mean(),rmse=np.sqrt(np.mean(d*d)),edge=np.abs(np.diff(x[teacher])).mean(),simwall=secs,sha=sha(dest))
def designs(group,label):
    rows=[r for c in group for r in prep(c)]
    write(HERE/'evidence'/(label+'-hints.csv'),rows)
    for i in range(1,18):
        sub=[r for r in rows if r['mode']==i]
        print(i,*(round(statistics.mean(r[k] for r in sub),5) for k in ['elapsed','dead','mae','rmse','edge']),flush=True)
if __name__=='__main__':
    arg=argparse.ArgumentParser()
    arg.add_argument('--make',action='store_true');arg.add_argument('--run',action='store_true');arg.add_argument('--prep',action='store_true')
    arg.add_argument('--slots',type=int,default=3);arg.add_argument('--label',default='t11')
    arg.add_argument('--dev',default='2');arg.add_argument('--variants',default=','.join(map(str,range(18))))
    arg.add_argument('--seconds',type=float,default=2.2)
    opt=arg.parse_args()
    if opt.make:build_all()
    group=dev(*map(int,opt.dev.split(',')))
    if opt.prep:designs(group,opt.label)
    if opt.run:
        jobs=panel(['T11_'+v for v in opt.variants.split(',')],group,opt.seconds,[398382939,851737471])
        execute(opt.label,jobs,opt.slots,extra=dict(GROUPS='build/cf2291/offline10h/phase/%CASE%.txt'))
        report(opt.label,'T11_0',True)
