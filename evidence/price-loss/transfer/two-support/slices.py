"""One quotient per allowed serial total. Fixed near-staircase certificate only."""
from fractions import Fraction as F
W,A=48401088,16631545
w=F(A,W)
L0,H0=10120013,3408509470013
D0=H0-L0
rho=F(L0,H0)
stair=10118721,3408059550285,1171081469089


def planes():
    counts=[0]*5
    out=[]
    for m in range(486*83,486*113+993):
        counts[0]+=1
        quantity=1171500000000*W-A*(D0-10000*m)
        Y=(quantity+5000*W)//(10000*W)
        R=quantity-10000*W*Y
        if not -2400*W<R<1250*W:
            continue
        counts[1]+=1
        for p in range(max(83,(m-992+485)//486),min(m//486,113)+1):
            q=m-486*p
            for h in range(max(0,(q-12+69)//70),min(q//65,14)+1):
                for s in range(q%5,13,5):
                    E=(q-65*h-s)//5
                    if not 0<=E<=h:
                        continue
                    e=h-E
                    d=p-s
                    J=42955*d+145924*s+92900*e+107700*E
                    if J>=4886000:
                        continue
                    counts[2]+=1
                    r=R-A*((13+E)*d+h*s)
                    jmax=min(12*s,(4886000-J)//100000)
                    vmax=(12+h)*s
                    Tcap=F(32066,1000)-F(65638*J,10**10)
                    tlo=max(0,-((r+W*vmax)//(d*W)))
                    thi=min(E+4,(Tcap*W-r+12*s*A+jmax*(W-A))//(d*W))
                    for t in range(tlo,thi+1):
                        counts[3]+=1
                        v0=max(0,-((r+t*d*W)//W))
                        lower=max(0,v0-h*s)
                        Fmax=min(487*s,639*s-38*lower)
                        ymax=max(d*min(486,(2343-k)//(k+1))+5*(14*(t-k)+(E-t+k)*k+k*(1+e))
                                 for k in range(max(0,t-E),min(4,t)+1))
                        if Y>Fmax+ymax:
                            continue
                        counts[4]+=1
                        out.append((m,p,s,e,E,t,Y,F(r+t*d*W,W),F(J,100000),jmax,Tcap))
    return counts,out


if __name__=="__main__":
    c,q=planes()
    print(c)
    for row in q:
        print(*[round(float(x),5) if isinstance(x,F) else x for x in row])
