"""Finite certificates for equal-fee independent binary changes.

All comparisons are intervals over integers. No input graphs are read.
The outer loops certify scalar inequalities in the accompanying proof.
"""
from functools import lru_cache
from fractions import Fraction as F
from pathlib import Path
import json

ROOT=Path(__file__).resolve().parent
D=10**30
N=500000
TOP=4459773 # in 1e-10 units before the minimum-fee factor
THRESH={4:1986000,5:3969000,6:4458000}


def texpo(t):
    assert 0<=t<=F(2,100)
    term=hi=F(1)
    for j in range(1,17):
        term*=-t/j
        hi+=term
    return hi-term*t/17,hi


@lru_cache(None)
def ex(h):
    """Floor bound E, exp(-h/N) in [E,E+1]/D."""
    lo,hi=texpo(F(h,N))
    v=int(lo*D)
    assert int(hi*D)==v
    return v


def continuous():
    records=[]
    for h,tangent,aim in [(2999,".49875489",THRESH[6]),(3000,".49875447719",TOP)]:
        p=F(tangent)
        t=F(h,N)
        l,u=texpo(t)
        a,b=texpo(p*t)
        upper=(u+p*(1-l))*b-l
        dl=((1-u)-t*(u+p*(1-l)))*a
        du=((1-l)-t*(l+p*(1-u)))*b
        assert 0<dl<=du and 2*(1-u)>t
        cap=max(100*(upper-dl*p),100*(upper+du*(1-p))/(2-u))
        assert cap<F(aim,10**10)
        records.append(dict(risk=h,tangent=tangent,upper_in_ticks=aim))
    return records


def formula(n):
    """Closed description of representatives after removing n's fixed fee."""
    if n==4:
        return 2000,1003,1,1667,836,415917,417584
    if n==5:
        return 2999,1001,0,5249,1752,872503,879504
    if n==6:
        return 3000,1507,1,3643,1830,605347,608990
    if n==7:
        return 3000,1501,0,7501,3753,1246420,1257674
    if n<=143:
        j=((2*n-1)*100000-1401175)//1005989
        return (3000,1493,0,8357+6000*j,4159+2986*j,
                1388659+997003*j,1401175+1005989*j)
    if n<=497:
        j=min(21,((2*n-1)*100000-28545054)//1005999)
        return (3000,1498,0,170249+6000*j,85011+2996*j,
                28289794+997003*j,28545054+1005999*j)
    return 3000,1497,0,298499,148951,49600733,50048183


def fixed(t,m,side,L,W,X):
    """Lower and upper numerators. Common denominator D^2 times U."""
    v=ex(m)
    w=ex(t)
    a=ex(t-m) if side else D
    lb=(X+W)*v-max(X*D,(X+L)*(w+1))
    ub=(X+W)*(v+1)-max(X*D,(X+L)*w)
    return (100*lb*a,100*ub*(a+side)) if ub>0 else (0,0)


def continuous_for_ratio(t,m,side):
    v,w=ex(m),ex(t)
    # Padded everywhere in the unfavorable direction.
    value=(t*w+m*(D-w))*(v+1)-t*w*D
    if value<=0:
        return F(0)
    if side:
        return F(100*value*(ex(t-m)+1),t*D**3)
    return F(100*value,D*(t*D+m*(D-w-1)))


class Certificate:
    def __init__(self):
        self.best={}
        self.count=[0]*4

    def compare(self,n,token,U,lo,hi):
        self.count[3]+=1
        assert U>=100000*(n-1) and U<=100000*(2*n-1)
        if hi*10**10<=THRESH[min(6,n)]*D*D*U:
            return
        if n>=6 and hi*10**10*(2*n-1)<=(TOP*(2*n-1)-42900)*D*D*U:
            return
        if n not in self.best:
            self.best[n]=(lo,hi,U,token)
            return
        a,b,V,prior=self.best[n]
        if token==prior:
            return
        if token[:3]==prior[:3] and all(x*V==y*U for x,y in zip(token[3:],prior[3:])):
            return
        if hi*V<a*U:
            return
        if lo*V>b*U:
            self.best[n]=(lo,hi,U,token)
            return
        raise AssertionError(("undecided",n,prior,token))

    def parameter(self,start,t,m,side,L):
        W=(m*L-1)//t
        assert 0<=W<L
        offset=L if side else L+W
        a=ex(t)
        floor=L*a//(D-a)
        assert floor==L*(a+1)//(D-a-1)
        for X in (floor,floor+1):
            self.count[2]+=1
            U=X+offset
            lo,hi=fixed(t,m,side,L,W,X)
            if hi*10**10<=THRESH[start]*D*D*U:
                continue
            if start<6:
                n=start
                Umax=100000*(2*n-1)
                if offset>Umax:
                    continue
                x=min(X,Umax-offset)
                u=max(x+offset,100000*(n-1))
                lo,hi=fixed(t,m,side,L,W,x)
                self.compare(n,(t,m,side,L,W,x),u,lo,hi)
                continue
            # In the middle interval U can equal X+offset. For smaller n,
            # the X cap binds. Above the interval only the denominator grows.
            left=max(6,(U+100000+199999)//200000)
            right=min(500,U//100000+1)
            token=(t,m,side,L,W,X)
            if left<=right:
                # Intersection with the n-dependent exclusion threshold.
                q=TOP*D*D*U-hi*10**10
                if q>0:
                    upper=min(right,(42900*D*D*U//q+1)//2)
                else:
                    upper=right
                for n in range(left,upper+1):
                    self.compare(n,token,U,lo,hi)
            for n in range(left-1,5,-1):
                cap=100000*(2*n-1)
                x=cap-offset
                assert x>=0
                a,b=fixed(t,m,side,L,W,x)
                if b*10**10<=THRESH[6]*D*D*cap:
                    break
                self.compare(n,(t,m,side,L,W,x),cap,a,b)
            for n in range(max(6,right+1),501):
                u=100000*(n-1)
                if hi*10**10<=THRESH[6]*D*D*u:
                    break
                self.compare(n,token,u,lo,hi)

    def run(self):
        for start in (4,5,6):
            aim=THRESH[start]
            for t in ({4: range(1,2001),5: range(1,3001),6: (3000,)}[start]):
                # 50 m(t-m) / N^2 is an upper bound even before using the
                # budget or the hidden coordinate.
                if 50*(t*t//4)*10**10<=aim*N*N:
                    continue
                if start<6 and 2*t>1000*(start-1):
                    w=min(t//2,1000*(start-1)-t)
                    if 50*w*(t-w)*10**10<=aim*N*N:
                        continue
                for m in range(1,t):
                    if 50*m*(t-m)*10**10<=aim*N*N:
                        continue
                    for side in (0,1):
                        if start<6 and t+(t-m if side else m)>1000*(start-1):
                            continue
                        self.count[0]+=1
                        top=continuous_for_ratio(t,m,side)
                        if top<=F(aim,10**10):
                            continue
                        assert 10*m<9*t
                        self.count[1]+=1
                        if start<6:
                            umax=(2*start-1)*100000
                            end=min((start-2)*100000,umax*(D-ex(t))//ex(t))
                            dmax=int((top-F(aim,10**10))*t*umax/99)
                        else:
                            end=300000
                            dmax=12
                        assert 0<=dmax<t
                        for j in range(1,t):
                            if 1<=m*j%t<=dmax:
                                for L in range(j,end+1,t):
                                    self.parameter(start,t,m,side,L)
        assert sorted(self.best)==list(range(4,501))
        return self

    def tables(self):
        result=[]
        for n,(lo,hi,U,row) in sorted(self.best.items()):
            t,m,side,L,W,X=row
            assert formula(n)==(*row,U)
            assert lo*10**10>THRESH[min(n,6)]*D*D*U
            if n>=6:
                assert lo*10**10*(2*n-1)>(TOP*(2*n-1)-42900)*D*D*U
            key=dict(main_risk=t,target_offset=m,main_on=side,main_gain=L,
                     target_offset_gain=W,X=X,U=U)
            if result and result[-1]["tuple"]==key:
                result[-1]["last"]=n
            else:
                result.append(dict(first=n,last=n,tuple=key,
                                   lower_no_fee=str(F(lo,D*D*U)),
                                   upper_no_fee=str(F(hi,D*D*U))))
        return result


def main():
    assert __debug__
    curve=continuous()
    cert=Certificate().run()
    table=cert.tables()
    result=dict(continuous=curve,counts=cert.count,classes=table)
    (ROOT/"constant.json").write_bytes((json.dumps(result,indent=2)+"\n").encode("ascii"))
    print("Counts:",cert.count,"value bands:",len(table))
    for item in table:
        print(item["first"],item["last"],list(item["tuple"].values()),float(F(item["lower_no_fee"])))


if __name__=="__main__":
    main()
