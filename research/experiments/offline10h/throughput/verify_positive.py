"""Check every non-eliminated proposal independently, using exact integer objectives and rational log bounds."""
from whole import prepare
from labfast import *
from duel import thousand
from fractions import Fraction as F
import collections
def cmp(a,b,limit):
    x,y,z=a;u,v,w=b
    if (x,y,z)==(u,v,w):return 0,0
    assert x>0 and u>0
    q=F(x-u,x+u)
    d=F(y-v,500000)+F(z-w,limit)
    if not q:return (d<0)-(d>0),0
    power=q;lower=F(0)
    for i in range(1,80,2):
        lower+=2*power/i
        power*=q*q
        bound=2*abs(power)/((i+2)*(1-q*q))
        if lower-bound>d:return 1,i
        if lower+bound<d:return -1,i
    raise ValueError('insufficient precision')
def info(p):
    t=p.read_bytes().split()
    n,L,B=map(int,t[:3])
    base,cap=0,0;op=[None]
    for i in range(n):
        a=3+4*i;cap+=thousand(t[a]);o,h,d=map(int,t[a+1:a+4]);base+=L*h+o*d;op.append((o,h))
    g=3+4*n;r=g+n*n;off=r+n*n;count=int(t[off]);off+=1
    edges=[(int(t[off+2*i]),int(t[off+2*i+1])) for i in range(count)];off+=2*count
    win=[None]+[tuple(map(int,t[off+2*i:off+2*i+2])) for i in range(n)]
    def exact(s):
        assert sorted(s)==list(range(1,n+1))
        k=base;tot=cap;e=0;o=0;pos=[0]*(n+1)
        for i,x in enumerate(s,1):
            assert win[x][0]<=i<=win[x][1]
            pos[x]=i
            if i>1:
                q=(s[i-2]-1)*n+x-1
                tot+=thousand(t[g+q]);e+=thousand(t[r+q])
            k+=op[x][1]*o;o+=op[x][0]
        assert k<=B and all(pos[x]<pos[y] for x,y in edges)
        return tot,e,k
    return B,exact
def check():
    start=time.process_time()
    p,_=prepare()
    orders={}
    with p.open() as src:
        for row in src:
            case,n=row.split()
            for i in range(3):
                stage,*values=next(src).split();orders[case,stage]=list(map(int,values));assert len(values)==int(n)
    positive=collections.defaultdict(list)
    for r in read(HERE/'positive.csv'):positive[r['case'],r['stage']].append(r)
    steps=0;audited=0;full=0;zeros=0;previous=None
    for row in read(HERE/'whole.csv'):
        case,stage=row['case'],row['stage']
        if previous!=case:
            cap,exact=info(OLD/'cases'/(case+'.in'));previous=case
        p=orders[case,stage];base=exact(p)
        assert base==tuple(int(row[k]) for k in ['quality','risk','fee'])
        full+=1
        moves=positive[case,stage];assert len(moves)==int(row['positive_tangent'])
        if not moves:
            assert float(row['delta'])==0;zeros+=1;continue
        choices={}
        for m in moves:
            x,b,d=(int(m[k]) for k in ['x','b','d']);assert 0<=x<b<d<=len(p)
            t=exact(p[:x]+p[b:d]+p[x:b]+p[d:])
            dg,de,dc=(int(m[k]) for k in ['dg','de','dc'])
            assert t==tuple(k+l for k,l in zip(base,[dg,de,dc]))
            assert cap*(500000*dg-base[0]*de)>500000*base[0]*dc
            improved,num=cmp(t,base,cap);assert improved==1
            steps=max(steps,num)
            choices[x,b,d]=t;audited+=1
        best=choices[tuple(int(row[k]) for k in ['x','b','d'])]
        assert len(choices)==len(moves)
        for option in choices.values():
            order,num=cmp(best,option,cap);assert order>=0
            steps=max(steps,num)
    print('all',full,'nonpositive roots',zeros,'positive witnesses',audited,'highest odd power',steps,'controller CPU',time.process_time()-start)
if __name__=='__main__':check()
