"""Adjacent personal records, including delayed improvements. No search or future context in controls."""
from drive import root,here,out
from pathlib import Path
import argparse,collections,bisect,math,zlib,hashlib,sys,csv
import numpy as np
sys.path.insert(0,str(here.parents[1]/'dot-r01/persistent'))
import bench
field=here.parents[1]/'offline5h/findings/reference'
old=root/'build/cf2291/offline5h'
def sha(a):return hashlib.sha256(a).hexdigest()
def read(p):
    with open(p,'r',encoding='utf8',newline='') as f:return list(csv.DictReader(f))
def save(p,rows):
    assert rows
    with open(p,'w',encoding='utf8',newline='') as f:
        w=csv.DictWriter(f,fieldnames=rows[0],lineterminator='\n');w.writeheader()
        w.writerows({k:(round(v,11) if isinstance(v,(float,np.floating)) else v) for k,v in r.items()} for r in rows)
def series(version='AL262',mode='after',only=None):
    c={x['case']:x for x in read(field/'crossings.csv') if x['source']=='ref' and x['version']==version}
    rs=[x for x in read(field/'runs.csv') if x['version']==version and int(x['seconds'])==(100 if mode=='after' else 5)]
    if mode!='after':
        rs=[x for x in rs if x['seed']=='7189214737']
    assert len(rs)==len(c)==64
    for r in rs:
        case=r['case']
        if only and not only(case):continue
        t=c[case]
        if mode=='after' and t['reached']!='True':continue
        path=old/'cases'/(case+'.in')
        assert sha(path.read_bytes())==r['input_sha']
        z=bench.parse(path)
        tape=old/'runs/ref'/('__'.join(r[k] for k in ['case','version','seconds','seed'])+'.trz')
        body=tape.read_bytes()
        assert sha(body)==r['trace_sha']
        arr=np.frombuffer(zlib.decompress(body),dtype=np.dtype([('t','<f8'),('loops','<i8'),('work','<i8'),('phase','<u2'),('a','<u2',z.n)]))
        if mode=='after':
            k=len(arr)-int(t['events_after'])-1
            assert abs(arr['t'][k]-float(t['t_cross']))<1.e-6
            arr=arr[k:]
        elif mode=='early':
            k=max(0,np.searchsorted(arr['t'],.44,side='right')-1)
            arr=arr[k:]
        elif mode=='roots':
            arr=arr[np.maximum(0,np.searchsorted(arr['t'],[.44,.75,1.,1.5,2.,2.5,3.,3.5,4.,5.],side='right')-1)]
        elif mode!='full': raise ValueError(mode)
        a=arr['a'].astype(int)-1
        x=z.o[a]
        cost=z.o@z.q+((z.L+x.cumsum(axis=1)-x)*z.p[a]).sum(axis=1)
        gt=z.Q+z.s[a[:,:-1],a[:,1:]].sum(axis=1)
        e=z.r[a[:,:-1],a[:,1:]].sum(axis=1)
        pts=100*gt/(z.Q+100000*(z.n-1))*np.exp(-cost/z.B-2.e-6*e)
        assert (cost<=z.B).all() and np.all(np.diff(pts)>-1.e-8)
        assert abs(pts[-1]-float(r['score']))<1.e-8
        if mode=='after':
            assert abs(pts[-1]-pts[0]-float(t['remaining']))<1.e-7
            assert pts[0]+1.e-8>=float(t['best'])
        yield case,z,a,arr,pts,cost,gt,e

def width(x):
    i=np.arange(len(x));f=x>i
    return (f.astype(int)-np.bincount(x[f],minlength=len(x))).cumsum()
def measures(a,b):
    n=len(a)
    pos=np.argsort(b)[a]
    cuts=np.flatnonzero(np.diff(pos)!=1)+1
    starts=np.r_[0,cuts]
    segs=np.diff(np.r_[starts,n])
    order=np.argsort(pos[starts])
    blockpos=np.argsort(order)
    w=width(pos)
    wb=width(order)
    dif=np.abs(pos-np.arange(n))
    # Decomposition into disjoint successor permutation cycles (including sentinels)
    j=np.argsort(a)[b]
    mapping=np.zeros(n+1,dtype=int)
    mapping[np.r_[0,j+1]]=np.r_[j,n]
    counts=[]
    for i in np.flatnonzero(mapping!=np.arange(n+1)):
        if mapping[i]<0: continue
        c=0
        while mapping[i]>=0:
            c+=1
            j2=mapping[i];mapping[i]=-1;i=j2
        counts.append(c)
    if len(counts)==0: counts=[0]
    assert sum(counts)==len(cuts)+int(a[0]!=b[0])+int(a[-1]!=b[-1])
    # Maximum simultaneous occupancy if each segment is allowed any rank between the two parents
    return dict(d=len(cuts),width=w.max(),water=w.sum(),reach=dif.max(),dispersed=(dif>0).sum(),bw=wb.max(),barea=wb.sum(),blind=np.abs(order-np.arange(len(order))).max(),numcyc=len(counts),maxcyc=max(counts),single=(segs==1).sum(),changed=(np.diff(pos)!=1).sum()+int(a[0]!=b[0])+int(a[-1]!=b[-1]))
def scan(version,mode):
    output=[]
    nf=0
    for case,z,a,arr,pts,cost,g,e in series(version,mode):
        nf+=1
        dt=np.diff(arr['t'])
        age=-1;index=0
        for j,dv in enumerate(np.diff(pts)):
            if dt[j]>=1:
                age=0;index+=1
            elif age>=0:age+=1
            v=measures(a[j],a[j+1])
            output.append(dict(case=case,j=j,group=index,age=age,phase=arr['phase'][j+1],t=arr['t'][j+1],delay=dt[j],calls=arr['loops'][j+1]-arr['loops'][j],root=pts[j],delta=dv,deltaG=g[j+1]-g[j],deltaE=e[j+1]-e[j],deltaC=cost[j+1]-cost[j],**v))
    print(version,mode,'inputs',nf,'pairs',len(output))
    save(out/(version+'-'+mode+'.csv'),output)
    summ(output)
    return output
def summ(rows):
    names=['delay','delta','age','width','d','bw','maxcyc','numcyc','blind','reach','calls','changed']
    v={k:np.array([float(r[k]) for r in rows]) for k in names}
    dt=v['delay'];ds=v['delta'];age=v['age']
    for label,mask in [('all',dt>=-1e-6),('delayed',dt>=1),('chasm',dt>=5),('adjacent',age==1),('first5',(age>0)&(age<=5)),('warm',age<0),('burst',dt<.01),('single',v['calls']==0)]:
        if not mask.any():continue
        p=ds[mask]
        def wt(a):return round(np.sum(p*a[mask])/max(1.e-12,p.sum()),4)
        def med(a):
            idx=np.argsort(a[mask]);w=np.cumsum(p[idx])
            return round(float(a[mask][idx[np.searchsorted(w,w[-1]/2)]]),4)
        print(label,mask.sum(),round(dt[mask].sum(),3),round(p.sum(),6),{k:med(v[k]) for k in names[3:]},'w5,bw5,d10,d16,cyc1',*(wt(v[k]<=t) for k,t in [('width',5),('bw',5),('d',10),('d',16),('numcyc',1)]))
if __name__=='__main__':
    q=argparse.ArgumentParser()
    q.add_argument('--mode',default='after')
    q.add_argument('--version',default='AL262')
    q.add_argument('--reuse',action='store_true')
    args=q.parse_args()
    if args.reuse:summ(read(out/(args.version+'-'+args.mode+'.csv')))
    else:scan(args.version,args.mode)
