"""Offline path summation, small exhaustive normalization tests and unpriced advice."""
from bench10 import *
import calibration,moments,grouping
DEST=WORK/'bridge'
DEST.mkdir(exist_ok=True)
def input_run(name,p,m,mu,order,test=False):
    f=DEST/(name+'.bin');o=f.with_suffix('.res');n=len(p)
    with f.open('wb') as y:
        np.array([n],'<i4').tofile(y)
        for a in [p,m,mu]:np.array(a,'<f8').tofile(y)
        np.array(order,'<i4').tofile(y)
    st,out,err=invoke([BIN/'bridge.exe',f,o]+(['test'] if test else []),f,timeout=35)
    if st['exit']:raise ValueError((name,st,err[:500]))
    z=np.fromfile(o,'<f8').reshape(-1,n*n+2*n)
    a=z[:,:n].copy();b=z[:,n:2*n].copy();c=z[:,2*n:].reshape(-1,n,n).copy()
    assert np.allclose(a.sum(1),n) and np.allclose(c.sum((1,2)),n-1)
    assert np.all(c.sum(1)<=a+1e-6) and np.all(c.sum(2)<=a+1e-6)
    return a,b,c,err
def tests():
    rng=np.random.default_rng(571978);num=0
    for n in [2,3,4,5,6]:
        paths=np.array([u for u in itertools.product(range(n),repeat=n) if all(i!=j for i,j in zip(u,u[1:]))])
        idx=np.arange(n);num+=len(paths)*4
        for k in range(4):
            p=rng.uniform(.1,.9,(n,n));p/=p.sum(1)[:,None];a=p@np.arange(n)
            w=rng.uniform(-1.,1.,(n,n))
            vis,mid,arc,z=input_run('toy',p,w,a,idx,True)
            raw=(p[paths,idx]/np.max(p,axis=1)[paths]).prod(axis=1)*np.exp(w[paths[:,:-1],paths[:,1:]].sum(1)/.2)
            assert abs(float(z)-math.log(raw.sum()))<1.e-9
            prob=raw/raw.sum()
            count=np.zeros(n);weighted=np.zeros(n);links=np.zeros((n,n))
            for i in range(n):
                h=np.bincount(paths[:,i],weights=prob,minlength=n)
                count+=h;weighted+=h*(i+1)
                if i:np.add.at(links,(paths[:,i-1],paths[:,i]),prob)
            for u,v in [(count,vis[0]),(weighted,mid[0]),(links,arc[0])]:assert np.max(np.abs(u-v))<1e-9
            v=rng.normal(size=n);direction=np.sum(v[paths],axis=1)
            d=(np.log(prob@np.exp(1e-6*direction))-np.log(prob@np.exp(-1e-6*direction)))*.5e6
            assert abs(d-count@v)<1e-7
    print('exhaustive paths',num,flush=True)
def gen(c):
    z,scale,p,W,mask,order=calibration.readprob(c)
    n=z.n
    rich=moments.predict_m(c,json.loads((CACHE/'moments'/'weights.json').read_text()))['rich']
    pos=p@np.arange(1,n+1)
    long=grouping.archived(c,100,7)
    y=np.argsort(long)+1
    # The maintained path is supplied only to prevent loss of all forward mass.
    # When present use an input-only structural witness chosen before probing scores.
    initial=np.array(order,dtype=int)-1
    assert sorted(initial)==list(range(n))
    A,B,M,times=input_run(c,p,np.where(mask,W,-1e6),rich,initial)
    markers=[np.zeros(n),rich,pos]
    def center(a,b):
        return np.where(a>.05,b/np.maximum(1e-12,a),pos)
    rows=[];true=long[:-1],long[1:]
    for j,(a,b,T,info) in enumerate(zip(A,B,M,times.splitlines())):
        q=center(a,b)
        k,t,edges,norm=info.split();assert j==int(k)
        markers.append(q)
        rows.append(dict(case=c,mode=j,time=float(t),edges=int(edges),norm=float(norm),deviation=np.mean(abs(a-1)),miss=np.sum(a<.05),mae=np.mean(abs(y-q)),oracle=np.mean(T[true]),hit=np.mean(T.argmax(1)[true[0]]==true[1])))
    path=DEST/(c+'.txt')
    ranks=np.rint(markers).astype(int)
    path.write_text('\n'.join(' '.join(map(str,r)) for r in ranks)+'\n')
    return rows
def prep(group):
    rows=[]
    for c in group:rows+=gen(c)
    write(HERE/'evidence'/'bridge.csv',rows)
    for j in range(9):
        a=[r for r in rows if r['mode']==j];print(j,*(round(statistics.mean(float(r[k]) for r in a),4) for k in ['time','deviation','miss','mae','oracle','hit']),flush=True)
if __name__=='__main__':
    p=argparse.ArgumentParser()
    for op in ['make','test','prep','run']:p.add_argument('--'+op,action='store_true')
    p.add_argument('--slots',type=int,default=3);a=p.parse_args()
    if a.make:compile_cpp('bridge',(HERE/'bridge.cpp').read_text(),('T12',sha(HERE/'bridge.cpp')),flags=['-O3','-std=gnu++23'])
    if a.test:tests()
    if a.prep:prep(dev(2,3))
    if a.run:
        modes('T12',grouping.source(),range(12))
        execute('t12',panel(['T12_'+str(k) for k in range(12)],dev(3),2.2,[78192437,44525081]),a.slots,extra=dict(GROUPS='build/cf2291/offline10h/bridge/%CASE%.txt'))
        report('t12','T12_0',True)
