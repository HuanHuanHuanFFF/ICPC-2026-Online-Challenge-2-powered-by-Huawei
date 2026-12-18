"""T50. Price every forced neighbor, re-solve selected pairs independently."""
from junction import *
import nested_verify
BASE=WORK/'shoulder';BASE.mkdir(exist_ok=True)
def make():
    body='#include <chrono>\n'+nested_verify.flow()+(HERE/'shoulder.hpp').read_text()+'\n'+(HERE/'shoulder_main.hpp').read_text()
    return compile_cpp('shoulder',body,('T50',build.sha(body.encode())),['-O3','-std=gnu++23','-march=native'])
def batch(problem,label,check):
    path=BASE/(label+'.txt')
    with path.open('w') as f:
        print(len(problem),file=f)
        for p,o,arcs0 in problem:
            print(len(p),len(arcs0),check,file=f)
            for i,j in zip(p,o):print(i,j,file=f)
            for i,j in arcs0:print(i+1,j+1,file=f)
    t,b,e=invoke([BIN/'shoulder.exe'],path,timeout=150)
    assert t['exit']==0,(t,e,b[-250:])
    out=[];q=b.decode().splitlines();pos=0
    for p,o,a in problem:
        v=dict(zip('n groups diag root baseline_ns setup_ns price_ns checks_ns work calls direct orientation changed'.split(),map(int,q[pos].split()),strict=True))
        n=v['n'];assert n==len(p) and v['diag']==int(p@o)
        g=np.fromstring(q[pos+1],dtype=np.int64,sep=' ')
        penalty=np.fromstring(' '.join(q[pos+2:pos+n+2]),dtype=np.int64,sep=' ').reshape(n,n);pos+=n+2
        assert np.array_equal(penalty,penalty.T) and penalty.min()==0 and (g[:,None]==g[None,:]).sum()+2*v['changed']==n*n
        directed=penalty+o[:,None]*p[None,:]-p[:,None]*o[None,:]
        out.append((v,g,penalty,directed))
    assert len(q)==pos
    return out,t
def hull(xs):
    a=[]
    for p,o in sorted(set(xs)):
        if a and p==a[-1][0]:continue
        while len(a)>1 and (a[-1][1]-a[-2][1])*(p-a[-1][0])>=(o-a[-1][1])*(a[-1][0]-a[-2][0]):a.pop()
        a.append((p,o))
    return sum((v[0]-u[0])*(v[1]+u[1]) for u,v in zip(a,a[1:]))
def micro():
    rng=np.random.default_rng(816498)
    def instances():
        for n in range(2,10):
            for j in range(18):
                a=rng.integers(1,10001,n);b=rng.integers(0,50001,n)
                if j==0:b[:]=0
                if j==1:b=a*5
                if j==2:b[:]=50000
                if j==3:a[:]=1
                if j==4:a[:]=10000
                edges=np.argwhere(np.triu(rng.random((n,n))<j%7*.077,1))
                yield a,b,edges
    cases=list(instances())
    data,t=batch(cases,'tiny',2)
    rows=[]
    for (p,o,ar),(v,g,delta,d) in zip(cases,data,strict=True):
        n=len(p);x=np.arange(n)
        ideals=[]
        for b in range(1<<n):
            m=(b>>x)&1
            if all(m[i]>=m[j] for i,j in ar):ideals.append((b,(int(p@m),int(o@m))))
        z=hull([t for b,t in ideals]);assert z==v['root']
        for i in range(n):
            for j in range(i):
                w=hull([t for b,t in ideals if not ((b>>i)^(b>>j))&1])
                assert w==z+delta[i,j]
        q=np.array(list(itertools.permutations(range(n))),dtype=np.int32)
        s=q.argsort(axis=1);ok=np.ones(len(q),dtype=bool)
        for i,j in ar:ok&=s[:,i]<s[:,j]
        q=q[ok];prices=(np.cumsum(o[q],axis=1)-o[q])*p[q]
        cost=2*prices.sum(axis=1)+v['diag'];assert cost.min()>=z
        best=np.maximum(0,d[q[:,:-1],q[:,1:]])
        assert np.all(np.max(best,axis=1)+z<=cost)
        taken=np.zeros((n,n),dtype=bool);taken[q[:,:-1],q[:,1:]]=1
        count=int(taken.sum());excess=int(np.sum(best.sum(axis=1)+z>cost))
        b0=z-v['diag'];regret=cost-cost.min()
        rows.append(dict(id=len(rows),orders=len(q),ideals=len(ideals),checks=len(q)*(n-1),pairs=count,overadd=excess,free=int(cost.min()-z),**v))
        if len(rows)%18==0:print(n,len(rows),sum(x['orders'] for x in rows),sum(x['overadd'] for x in rows),flush=True)
    write(HERE/'evidence/t50-micro.csv',rows)
def real(group,label):
    rows=[];front={x['case']:x for x in read(HERE/'evidence/front2-valid.csv')}
    for c in group:
        if memory()<1850:print('drain',memory());break
        z,h=run.readcase(c);assert front[c]['input_sha']==h
        u=np.array(list(map(int,front[c]['order'].split())))-1
        inv=np.argsort(u);edges=inv[z.edges]
        assert np.all(edges[:,0]<edges[:,1])
        a=[(z.p[u],z.o[u],edges)]
        (b,),t=batch(a,label,1);v,g,J,d=b
        C=2*(int(front[c]['cost'])-int(z.L*z.p.sum()+z.o@z.q))+v['diag']
        f=int(front[c]['score'].split('.')[0])
        assert np.all(np.diag(d,1)+v['root']<=C)
        np.savez_compressed(BASE/(c+'.npz'),input_sha=h,root=build.sha(u.astype('i4').tobytes()),g=g[inv],delta=J[np.ix_(inv,inv)],directed=d[np.ix_(inv,inv)],v=v['root'],diag=v['diag'])
        r=dict(case=c,sha=h,source=exe_info('shoulder')['source_sha'],gap=(C-v['root'])*.5/z.B,adj=float(np.mean(np.maximum(0,np.diag(d,1))))*.5/z.B,base=float(np.maximum(0,d).mean())*.5/z.B,**v,**t)
        print(c,v['groups'],v['direct'],round(r['gap'],6),*(round(v[k]/1e6,2) for k in ['baseline_ns','setup_ns','price_ns','checks_ns']),flush=True)
        rows.append(r)
    if rows:write(HERE/'evidence'/(label+'-data.csv'),rows)
if __name__=='__main__':
    q=argparse.ArgumentParser();q.add_argument('--make',action='store_true');q.add_argument('--test',action='store_true');q.add_argument('--dev');q.add_argument('--label',default='t50')
    p=q.parse_args()
    if p.make:make()
    if p.test:micro()
    if p.dev:real(dev(*map(int,p.dev.split(','))),p.label)
