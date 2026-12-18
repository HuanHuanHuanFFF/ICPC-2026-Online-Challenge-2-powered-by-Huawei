"""Public-in-repo reproducible snapshot, no need for private workstation trajectories."""
from lab import *
import junction,slope,check,argparse
PATH=HERE/'evidence/wait52.csv'
def generate():
    c='dev0-local450';idx=942
    z,h=run.readcase(c)
    t=junction.loadraw(c,100,7,z.n)
    assert 52.57<t['t'][idx]-t['t'][idx-1]<52.58
    r=[]
    for k in [idx-1,idx]:
        order=t['a'][k].astype(int).tolist();u=bench.score(z,np.array(order)-1)
        assert u['status']=='ok'
        r.append(dict(case=c,input_sha=h,version='AL262',seconds=100,seed=run.SEED[7],index=k,time=t['t'][k],score=u['score'],cost=u['cost'],order=' '.join(map(str,order))))
    if PATH.exists():assert all(str(y[k])==x[k] for x,y in zip(read(PATH),r,strict=True) for k in y)
    else:write(PATH,r)
def run_case(ship=False,make=False):
    # Teacher-free process receives a single previous record and the input. Width is 7.
    row=read(PATH)[0];name=row['case']
    if not (CACHE/'cases'/(name+'.in')).exists():
        x=next(x for x in cases.spec('dev') if x[0]==name)
        cases.generate(*x)
    z,h=run.readcase(name);assert h==row['input_sha']
    root=list(map(int,row['order'].split()))
    if make:slope.compile_new();junction.compile_all()
    data,st=slope.query(z,[root],[7]*31,'demo')
    target=read(PATH)[1];x=list(map(int,target['order'].split()))
    assert all(y['order']==x for y in data)
    cuts=[204,205,211,232,234,237,238]
    supplied,t=junction.batch(z,[root],[(0,cuts,1)]*31,junction.DATA/'demo-cut.bin')
    assert all(y['order']==x for y in supplied)
    out=[]
    for k,r,w in [('w7',data,st),('cut',supplied,t)]:
        q=r[0]['order'];v=bench.score(z,np.asarray(q)-1)
        assert abs(v['score']-float(target['score']))<1.e-9 and v['status']=='ok'
        exe=check.scorer()
        x0=check.check_record(dict(case=name,version=k,input_sha=h,order=q,**v),exe)
        out.append(dict(kind=k,ms_from_history=1000*(float(target['time'])-float(row['time'])),repetitions=len(r),setup_us=r[0].get('setup',r[0].get('setup_ns'))/1000,first_us=r[0]['ns']/1000,median_us=np.median([y['ns'] for y in r])/1000,change=v['score']-float(row['score']),**w,**x0))
        print(out[-1])
    if ship:write(HERE/'evidence/wait52-repeat.csv',out)
if __name__=='__main__':
    p=argparse.ArgumentParser();p.add_argument('--ship',action='store_true');p.add_argument('--make',action='store_true')
    a=p.parse_args()
    if a.ship:generate()
    run_case(a.ship,a.make)
