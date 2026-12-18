"""After discovery, certify the necessary width using a new quality tangent. Offline proof only."""
from slope import *
def driver():
    s=source()
    for a,b in [('MAXK=11','MAXK=9'),('template<int K=3>','template<int K=2>'),('solve<K+2>','solve<K+1>'),
                ('k>=3&&','k>=2&&'),('if(rec!=s)warm(order[s].data()),rec=s;',
                'warm(order[1].data());int D=d;warm(order[s].data());d=D;'),
                ('assert(good.delta>=0);','/* origin changed to a posterior quality */')]:
        s=one(s,a,b)
    return s
def prove():
    rows=read(HERE/'evidence/wait52.csv');p=DATA/'limits.bin'
    z,h=run.readcase(rows[0]['case']);assert rows[0]['input_sha']==h
    orders=[list(map(int,r['order'].split())) for r in rows]
    new=sol(z,orders[1])
    jobs=[(0,[0]*k,0) for k in range(2,10)]
    binfile(z,orders,jobs,p)
    src=driver();exe=compile_cpp('limit52',src,('T30',build.sha(src.encode())),['-O3','-std=gnu++23','-march=native'])
    tm,out,err=invoke([exe],p,timeout=15);assert tm['exit']==0,err
    v=[]
    for line,(_,cut,_) in zip(out.decode().splitlines(),jobs,strict=True):
        a=line.split();x=list(map(int,a[11:]));u=sol(z,x);k=len(cut)
        assert span(orders[0],x)<=k and u[:3]==tuple(map(int,a[7:10]))
        diff=tangent(z,new,u)
        v.append(dict(w=k,labels=a[6],ns=a[5],D=u[0],E=u[1],C=u[2],score=u[-1],same=int(x==orders[1]),upper=diff))
        print(k,diff,int(x==orders[1]))
    assert all(x['upper']<0 for x in v if x['w']<7)
    assert v[5]['w']==7 and v[5]['upper']==0
    write(HERE/'evidence/wait52-bounds.csv',v)
if __name__=='__main__':prove()
