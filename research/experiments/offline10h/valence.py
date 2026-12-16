from bench10 import *
import port_model as pm
DEST=WORK/'valence';DEST.mkdir(exist_ok=True)
def table(c,tag):
    path=pm.DATA/(tag+'_'+c+'.npz')
    stat=path.with_suffix('.stat.npz')
    meta=json.loads(path.with_suffix('.json').read_text())
    assert sha(path)==meta['out']['sha'] and sha(stat)==meta['out']['modelsha']
    z,h=run.readcase(c);n=z.n;idx=np.r_[n,0:n]
    with np.load(path) as q,np.load(stat) as f:
        u=q['u']/pm.Z;v=q['v']/pm.Z
        L=q['L']/z.B;R=q['R']/z.B
        y=f['x'].astype(float)
        p=-.1*np.log(1-np.minimum(.99,y))
        p=p-(p*y).sum()/(n+1)
        p=np.where(y>0,p,0.)
    dest=DEST/(c+'.bin')
    with dest.open('wb') as file:
        np.array([u[idx],v[idx]],dtype='<f4').tofile(file)
        np.stack([a[idx][:,idx] for a in [L,R,p]],axis=1).astype('<f4').tofile(file)
    return dict(case=c,input_sha=h,cert=sha(path),stat=sha(stat),binary=sha(dest),gap=meta['out']['gap'])
def src():
    s=one(al(),'void chained(double end){','\n'+(HERE/'valence.hpp').read_text()+'\nvoid chained(double end){')
    s=one(s,'initW();Learn::init();','initW();Learn::init();Valence::open();')
    s=one(s,'Flux::capture(progress);','Valence::tick(progress);Flux::capture(progress);')
    return harness(s,'Valence',stats=r'''fprintf(stderr,"Valence %d %.6f %.5f\n",Valence::rounds,Valence::sec,Valence::total);''')
if __name__=='__main__':
    p=argparse.ArgumentParser();p.add_argument('--make',action='store_true');p.add_argument('--run',action='store_true')
    p.add_argument('--slots',type=int,default=3);p.add_argument('--dev',default='0');p.add_argument('--label',default='t17');p.add_argument('--tag',default='priced64')
    p.add_argument('--seconds',type=float,default=2.2);p.add_argument('--variants',default=','.join(map(str,range(11))))
    a=p.parse_args()
    if a.make:modes('T17',src(),range(11))
    if a.run:
        group=dev(*map(int,a.dev.split(',')))
        write(HERE/'evidence'/(a.label+'-input.csv'),[table(c,a.tag) for c in group])
        j=panel(['T17_'+k for k in a.variants.split(',')],group,a.seconds,[12701983,52321093] if a.label=='t17' else [33214359,350519441])
        execute(a.label,j,a.slots,extra=dict(PORTS='build/cf2291/offline10h/valence/%CASE%.bin'))
        report(a.label,'T17_0',True)
