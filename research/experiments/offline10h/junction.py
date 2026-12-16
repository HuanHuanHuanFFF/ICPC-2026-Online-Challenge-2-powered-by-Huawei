"""T29. Arbitrary cut set: solve an integer upper tangent, check actual order."""
from lab import *
import argparse
from types import SimpleNamespace
from memory_edges import arcs,loadraw
DATA=WORK/'junction';DATA.mkdir(exist_ok=True)
def program():
    s=(HERE/'junction.cpp').read_text()
    return one(s,'#include "junction.hpp"',(HERE/'junction.hpp').read_text())
def compile_all():
    s=program();return compile_cpp('junction',s,('T29a',build.sha(s.encode())),['-O3','-std=gnu++23','-march=native'])
def binfile(z,orders,jobs,p):
    with p.open('wb') as f:
        np.array([z.n,len(z.edges),len(orders),z.Q],'<i4').tofile(f)
        np.array([z.L*z.p.sum()+z.o@z.q,z.B],'<i8').tofile(f)
        for a in [z.p,z.o,z.windows[:,0]+1,z.windows[:,1]+1,z.s,z.r,z.edges+1,orders,[len(jobs)]]:
            np.asarray(a,dtype='<i4').tofile(f)
        for i,cut,forced in jobs:
            np.array([i,len(cut),int(forced),*cut],'<i4').tofile(f)
def sol(z,q):
    p=np.array(q,dtype=int)-1
    assert np.array_equal(np.sort(p),np.arange(z.n))
    idx=np.argsort(p)
    if np.any(idx<z.windows[:,0]) or np.any(idx>z.windows[:,1]) or len(z.edges) and np.any(idx[z.edges[:,0]]>=idx[z.edges[:,1]]):return None
    g=int(z.Q+z.s[p[:-1],p[1:]].sum());r=int(z.r[p[:-1],p[1:]].sum())
    cost=int((z.L+z.o[p].cumsum()-z.o[p])@z.p[p]+z.o@z.q)
    v=100*g/(z.Q+100000.*(z.n-1))*math.exp(-cost/z.B-2.e-6*r)
    return (g,r,cost,v)
def tangent(z,root,v):
    d,h,c,score=root;g,e,cost,value=v
    return int(z.B)*(500000*(g-d)-d*(e-h))-500000*d*(cost-c)
def batch(z,orders,jobs,path):
    binfile(z,orders,jobs,path)
    st,out,err=invoke([BIN/'junction.exe'],path,timeout=90)
    assert st['exit']==0,(err,st)
    data=[]
    for row,(i,cut,force) in zip(out.decode().splitlines(),jobs,strict=True):
        k=row.split();assert tuple(map(int,k[:3]))==(i,len(cut),int(force))
        v=dict(ok=int(k[3]),setup_ns=int(k[4]),ns=int(k[5]),labels=int(k[6]))
        if v['ok']:
            q=list(map(int,k[11:]));stats=sol(z,q)
            assert stats[:3]==tuple(map(int,k[7:10])) and abs(stats[-1]-float(k[10]))<1.e-9
            a,b=arcs(np.stack([orders[i],q]));cuts=np.nonzero((a!=b)[np.r_[0,orders[i]]])[0].tolist()
            assert set(cuts)<=set(cut) and (not force or cuts==cut)
            v.update(order=q,valid=int(stats[2]<=z.B),score=stats[-1],delta=tangent(z,sol(z,orders[i]),stats))
        data.append(v)
    return data,st
def tiny():
    r=random.Random(320429);rng=np.random.default_rng(5202475);rows=[]
    for n in range(3,10):
        for i in range(9):
            z=SimpleNamespace(n=n,Q=15001*n,p=rng.integers(1,10001,n),o=rng.integers(0,50001,n),q=rng.integers(1,10001,n),L=1257,B=10**15,
                    s=rng.integers(0,100001,(n,n)),r=rng.integers(0,1001,(n,n)),
                    windows=np.array([(r.randint(0,j),r.randint(j,n-1)) for j in range(n)]),
                    edges=np.argwhere(np.triu(rng.random((n,n))<i*.044,1)))
            if i%3==0:z.windows[:]=[0,n-1]
            if i==1:z.o[:]=0
            if i==2:z.o[:]=50000;z.p[:]=10000
            root=list(range(1,n+1));v=sol(z,root)
            if i>0:z.B=v[2]
            jobs=[]
            for j in range(4):
                cut=sorted(r.sample(range(n+1),r.randint(3,min(n+1,8))))
                for f in [0,1]:jobs.append((0,cut,f))
            ans,_=batch(z,[root],jobs,DATA/'phases.bin')
            total=legal=over=0
            for (_,cut,forced),a in zip(jobs,ans):
                vals=[]
                for u in itertools.permutations(range(len(cut)-1)):
                    if forced and (u[0]==0 or u[-1]==len(u)-1 or any(x+1==y for x,y in zip(u,u[1:]))):continue
                    q=root[:cut[0]]+sum([root[cut[x]:cut[x+1]] for x in u],[])+root[cut[-1]:]
                    y=sol(z,q);total+=1
                    if y:vals.append(tangent(z,v,y));legal+=1
                assert a['ok']==bool(vals) and (not vals or a['delta']==max(vals))
                if vals:over+=1-a['valid']
            rows.append(dict(n=n,i=i,jobs=len(jobs),total=total,legal=legal,over=over))
    write(HERE/'evidence/junction-small.csv',rows)
    print('tiny',len(rows),[sum(x[k] for x in rows) for k in ['jobs','total','legal','over']])
def sections(c,limit):
    relevant=[x for x in read(HERE/'evidence/novelty.csv') if x['case']==c and int(x['miss1'])<=limit]
    if not relevant:return
    z,h=run.readcase(c)
    data=loadraw(c,100,7,z.n);perms=data['a'].astype(int)
    neigh=arcs(perms)
    sample=[]
    for v in relevant:
        i=int(v['index']);old=perms[i-1].tolist();new=perms[i].tolist()
        ids=np.r_[0,old];cut=np.nonzero((neigh[i]!=neigh[i-1])[ids])[0].tolist()
        assert len(cut)==int(v['miss1']) and abs(v['before'] and float(v['before'])-sol(z,old)[-1])<1.e-8
        sample.append((v,old,new,cut))
    return z,h,perms,neigh,sample
def replay():
    rows=[];out=[];stats=[]
    for c in dev():
        pack=sections(c,17)
        if not pack:continue
        z,h,perms,neigh,sample=pack
        orders=[old for _,old,_,_ in sample];jobs=[]
        for i,(_,old,new,cut) in enumerate(sample):
            jobs.extend((i,cut,f) for f in (0,1))
        values,st=batch(z,orders,jobs,DATA/'replay.bin')
        stats.append(dict(case=c,**st))
        for (i,cut,f),v in zip(jobs,values,strict=True):
            a,old,new,_=sample[i]
            ref=sol(z,old);target=sol(z,new)
            td=tangent(z,ref,target)
            assert v['ok'] and v['delta']>=td>0,(a,c,v)
            gain=v['score']-ref[-1] if v['valid'] else 0.
            note=dict(case=c,index=a['index'],interval=a['interval'],kind=a['kind'],forced=f,cuts=len(cut),mask=' '.join(map(str,cut)),gain=float(a['gain']),achieved=gain,valid=v['valid'],exact=int(v['order']==new),reach=int(gain>=float(a['gain'])-1.e-9),ns=v['ns'],setup=v['setup_ns'],labels=v['labels'],target_tangent=td,delta=v['delta'])
            rows.append(note)
            if float(a['interval'])>=10:out.append(dict(**note,input_sha=h,order=' '.join(map(str,v['order']))))
    write(HERE/'evidence/junction-replay.csv',rows);write(HERE/'evidence/junction-late.csv',out);write(HERE/'evidence/junction-process.csv',stats)
    for f in [0,1]:
        for lag in [0,1,10,30]:
            x=[q for q in rows if q['forced']==f and float(q['interval'])>=lag]
            print(f,lag,len(x),*[sum(q[k] for q in x) for k in ['valid','exact','reach','gain','achieved']],np.percentile([q['ns']/1000 for q in x],[25,50,95,100]))
if __name__=='__main__':
    p=argparse.ArgumentParser();p.add_argument('--make',action='store_true');p.add_argument('--test',action='store_true')
    p.add_argument('--replay',action='store_true')
    o=p.parse_args()
    if o.make:compile_all()
    if o.test:tiny()
    if o.replay:replay()
