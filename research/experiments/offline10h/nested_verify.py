"""T49. Random integral non-monotone problems, direct optimum on all prefixes."""
from lab import *
import argparse
def flow():
    s=al();return s[:s.index('void split(const vector<int>& s){')]+'}\n'
def make():
    s=flow()+(HERE/'nested.hpp').read_text()+r'''
int main(){
    using namespace Nested;
    int K;scanf("%d",&K);
    while(K--){
        int h;scanf("%d%d%d",&n,&m,&h);
        for(int i=1;i<=n;i++){
            conn[i].clear();V[i].pre.clear();scanf("%d%lld",mass+i,fee+i);
        }
        int i,j;ll a;
        while(m--){scanf("%d%d",&i,&j);V[j].pre.push_back(i);}
        while(h--){scanf("%d%d%lld",&i,&j,&a);Nested::add(i,j,a);}
        compute();
        printf("%d",height);
        for(int j=0;j<height;j++)printf(" %lld %lld",size0[j],unit[j]);
        for(int i=1;i<=n;i++)printf(" %d",group[i]);puts("");
    }
}
'''
    return compile_cpp('nest_check',s,('T49',build.sha(s.encode())))
def instances():
    r=random.Random(775603331);out=[]
    for n in range(2,11):
        for i in range(30):
            nodes=r.sample(range(n),n);w=[r.choice([1,2,3,7]) for j in nodes]
            a=[r.randint(-9,15) for j in nodes];p=[(x,y) for j,x in enumerate(nodes) for y in nodes[j+1:] if r.random()<.1*(i%6)]
            edges=[(x,y,r.randint(1,7)) for x in nodes for y in nodes if x!=y and r.random()<[0,.07,.125,.18][i%4]]
            if i==0:a=[k*3 for k in w]
            out.append((w,a,p,edges))
    return out
def literal(c,text,r):
    w,a,p,h=c;n=len(w);tot=1<<n;all0=tot-1
    v=list(map(int,text.split()));d=v[0];assert len(v)==1+2*d+n
    size=v[1:1+2*d:2];cost=v[2:1+2*d:2];group=v[-n:]
    assert sorted(set(group))==list(range(d)) and all(cost[i]*size[i+1]<cost[i+1]*size[i] for i in range(d-1))
    valid=[];f=[];m=[];P=0
    for s in range(tot):
        b=[s>>j&1 for j in range(n)]
        if all(b[i]>=b[j] for i,j in p):valid.append(s)
        m.append(sum(x*y for x,y in zip(w,b)))
        f.append(sum(x*y for x,y in zip(a,b))+sum(k for i,j,k in h if b[i]!=b[j]))
    hull=0;project=0
    for j in range(d):
        A=sum(1<<k for k in range(n) if group[k]<=j)
        assert A in valid and size[j]==m[A]-m[P] and cost[j]==f[A]-f[P]
        # Both neighboring breakpoints and unique extremal cuts.
        L=[(size[j]*f[x]-cost[j]*m[x],x) for x in valid]
        b=min(L)[0];g=[t for v,t in L if v==b]
        assert A in g and P in g and all((z&A)==z and (z&P)==P for z in g)
        hull+=size[j]*(f[A]+f[P]);P=A
        for t in valid:
            # Each stable partition preserves the order and lowers the
            # corresponding residual at both endpoints of every step.
            assert f[t]*size[j]-cost[j]*m[t]>=max(f[t&A]*size[j]-cost[j]*m[t&A],f[t|A]*size[j]-cost[j]*m[t|A])
            project+=1
    ok=set(valid);dp={0:0};ways={0:1}
    for t in valid[1:]:
        b=[(dp[t^(1<<i)]+w[i]*(f[t]+f[t^(1<<i)]),t^(1<<i)) for i in range(n) if t>>i&1 and t^(1<<i) in ok]
        dp[t]=min(b)[0];ways[t]=sum(ways[u] for _,u in b)
    assert dp[all0]>=hull
    # Recompute the restricted optimum respecting the blocks.
    opt={0:0};sample=[0]
    for t in valid:
        if t not in opt or t==all0:continue
        q=min(group[i] for i in range(n) if not t>>i&1)
        for i in range(n):
            u=t|1<<i
            if group[i]==q and u!=t and u in ok:
                opt[u]=min(opt.get(u,10**15),opt[t]+w[i]*(f[t]+f[u]))
    assert opt[all0]==dp[all0]
    return dict(n=n,id=r,orders=ways[all0],ideals=len(valid),checks=project,groups=d,hull=hull,cost=dp[all0],gap=dp[all0]-hull)
def test():
    path=WORK/'nested-check.txt'
    ex=make();a=instances()
    with path.open('w') as f:
        print(len(a),file=f)
        for w,b,dag,h in a:
            print(len(w),len(dag),len(h),file=f)
            for i,j in zip(w,b):print(i,j,file=f)
            for i,j in dag:print(i+1,j+1,file=f)
            for i,j,z in h:print(i+1,j+1,z,file=f)
    t,o,e=invoke([ex],path);assert t['exit']==0,(t,o[-50:],e)
    rows=[literal(c,s,i) for i,(c,s) in enumerate(zip(a,o.decode().splitlines(),strict=True))]
    print(t,*(sum(x[k] for x in rows) for k in ['orders','ideals','checks']),sum(x['gap']>0 for x in rows))
    write(HERE/'evidence/t49-micro.csv',rows)
if __name__=='__main__':test()
