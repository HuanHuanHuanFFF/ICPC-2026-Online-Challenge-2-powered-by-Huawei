"""Finite necessary inequalities for the two pinned 500-task calendars."""
from words import (D,A,W,WU,V,K,C0,CENTER,END,HOT,expected,planes,Rat,
                   PIN,confirm,text,json)

ERR=440000000
DEN=(499000,5*D,D)
NAMES=('J_R','J_gamma','J_3')
Y16={0:(0,0),16:(90000,0),17:(98000,400),30:(200000,2000),233:(200000,0)}
SPECIAL=range(196,202)


def hot(p,h):
    limit=2 if not p else 4 if p<=2 else 6
    return min(13-p,limit,0 if not h else max(2,2*h-1))


def before_pulses(n,early,late,base,s,B=250):
    # n displacements occupy the first n labels 17..16+n. A plus-one or
    # plus-two hit requires j<=B-13. If Y16 takes slot 30, the Y29
    # plus-one mark is unavailable. If Y30 stays, d_j<=0 for j<=30.
    missing=int(s==30 and n<13<=B-29)
    e=max(0,min(14,B-29)-n-missing)*early*int(not base)
    b=max(0,min(78,B-29)-max(14,n))*early
    q=max(0,min(165,B-29)-max(78,n))*late
    return e,b,q


def essential_arithmetic(old):
    assert 89*486*10000+4*700000+2*9999<ERR
    assert 499900087>2*9999
    # Gain minus the two relevant risk prices, under each independent
    # integer marker cap, always covers that marker's extra displacement.
    for g,r,l in [(*expected(17,None,old),2),(*expected(31,None,old),3),
                  (87500,675,8),(47200,2000,0)]:
        assert g*D>l*WU*K
        assert (5*g-118*r)*D>=l*V*K
        if r==2000:
            assert 5*g-118*r==0 and 499000*g<W*r
        else:
            assert 499000*g>W*r
    assert 47200>max(expected(j,None,old)[0] for j in (17,31))
    # All-early maximum cases assign the maximum x1 bonus even when
    # it overcounts an extra 8 positions. High arcs always hurt all slacks.
    for g,r in [(50000,350),(100000,1000),(130000,900),
                expected(184,9,old)]:
        assert 499000*g>W*r and 5*g>118*r
    assert all(a+b<=16 for a,b in zip(END,END[1:]))
    low_triples=[END[i:i+3] for i in range(13)
                 if sum(max(0,14-k) for k in END[i:i+3])<14]
    assert low_triples==[(13,2,14),(14,1,15)]
    assert all((a<=7)!=(b<=7) for a,b in zip(HOT,HOT[1:]))
    assert [j for j in HOT if j>=8]==list(range(8,15))
    assert [j for j in HOT if j<8]==[7,6,5,2,3,4,1]


def certificate(old):
    essential_arithmetic(old)
    gain1,risk1=expected(17,None,old)
    gain2,risk2=expected(31,None,old)
    center,cr=expected(184,10,old)
    result={}
    loose=[]

    def collect(branch,params,a,f,g,r,n,critical=False):
        # J_R and J_gamma need only n=0 as long as the cost and the
        # complement counts are adjusted. For J3 use the upper n.
        total=g+100000*a
        risk=r+1000*a
        delta=K*f-ERR
        j,k,l=planes(C0+delta,total,risk)
        l-=D*47200*n
        assert j>=1498912000 and k>0,(branch,params,j,k)
        if l<=0:
            assert old and critical,(branch,params,j,k,l)
            loose.append(dict(params=params,value=l,raw=text(Rat(l,D),False,12)))
        row=result.setdefault(branch,dict(count=0))
        row['count']+=1
        for field,value,den in zip(NAMES,(j,k,l),DEN):
            if field not in row or row[field]['value']>value:
                row[field]=dict(value=value,raw=text(Rat(value,den),False,12),params=params)
        return l

    # Last hot task at free position B<=250. For x=1, X2 fixed at 96,
    # t=12 we check every word separately. Exclude the all-high word H.
    for B in range(14,251):
        y=265-B
        available=sum(j<=B for j in CENTER)
        for x in range(15):
            if x==14 and B not in (14,15):continue
            if x<14 and B<29-x:continue
            f=6804 if B==14 else x*(471+x)+2*(14-x)*y-119+x*(x+3)//2
            front=2 if 1<=x<=8 else int(x==9)
            f+=max(0,9-x)*int(front>0)
            ach=2*y-16+(x-1+int(x>=7) if x else 0)
            if x==14:ach=498 if B==14 else 497
            for s,(g16,r16) in Y16.items():
                if s==16 and (x or B<30):continue
                if s==17 and (x>1 or B<30):continue
                if s==30 and B<=30:continue
                if s==233 and B==233:continue
                # s=0 also includes Y16 at 30 if the two high arcs were
                # already part of the ordinary suffix (B<30).
                cap=0 if x else min(217,max(0,B-29),s-16 if s else 216)
                a=ach
                if s==233 and B<233:
                    a+=int(B==14)-2*(233-max(29,B))
                assert a>=0
                stationary=x<=1 and B>=43 and s!=30 and not (x and s in (16,17))
                for base in range(1+int(stationary)):
                    gp=g16+110000*base+87500*front+50000*(x==1)
                    rp=r16+675*front+350*(x==1)
                    for v in range(1+int(B>=96 and x<14)):
                        nv=min(cap,13 if base else 217,80 if v else 217)
                        for early in range(1+int(x<=2)):
                            for late in range(1+int(x<=3)):
                                r1=max(x,early)
                                r2=max(r1+v,2*late)
                                max_t=min(available,14-r2)
                                if x==1 and v:max_t=min(max_t,11)
                                if r2==2 and B!=196:max_t=min(max_t,11)
                                for t in range(max_t+1):
                                    g=gp+v*130000+center*t+min(t,5)
                                    r=rp+900*v+cr*t
                                    half=f+10*int(t==12 and r2==2)
                                    if v:half+=2*max(0,B-14+r1+1-96)
                                    nmax=min(nv,181-t if t else 217)
                                    critical=(B in SPECIAL and x==s==base==v==early==0 and t==12)
                                    ns={0,nmax}
                                    if old and critical:ns.add(min(nmax,161))
                                    for n in sorted(ns):
                                        e,b,q=before_pulses(n,early,late,base,s,B)
                                        fmin=half
                                        if not x and early:
                                            fmin+=2*max(0,B-13-(min(95,B-12)-e-b))
                                        if x<=1 and late and not (v and r1==1):
                                            mul=3 if not (x or early or v) else 2
                                            fmin+=mul*max(0,B-12-(min(183,B-11)-q))
                                        pars=[B,x,s,base,v,early,late,t,n]
                                        collect('interior',pars,a,fmin,
                                                g+gain1*e+gain2*(b+q),
                                                r+risk1*e+risk2*(b+q),n,
                                                critical and n>161)

    # Last hot task in the final 16 positions. Exclude all fee-minimal words,
    # checked directly. Here p is the number of hot tasks preceding that tail.
    for p in range(14):
        z=p+2
        for x in range(p+1):
            for v in range(min(1,p-x)+1):
                for t in range(min(12,p-x-v)+1):
                    for s,(g16,r16) in Y16.items():
                        if s==16 and x:continue
                        if s==17 and x>1:continue
                        cap=0 if x else min(217,80 if v else 217,
                                 181-t if t else 217,s-16 if s else 216)
                        stationary=x<=1 and s!=30 and not (x and s in (16,17))
                        for base in range(1+int(stationary)):
                            for early in range(1+int(x<=2)):
                                for late in range(1+int(x<=3)):
                                    if not (x or early or late or v or t):continue
                                    r1=max(x,early)
                                    r2=max(r1+v,2*late)
                                    if r2+t>p:continue
                                    a=x+min(14,hot(p,7)+p+1)
                                    front=2 if 1<=x<=8 else int(x==9)
                                    g=(A-200000+g16+110000*base+87500*front+50000*(x==1)+
                                       130000*v+center*t+min(5,t)-200000-76839*p)
                                    r=r16+675*front+350*(x==1)+900*v+cr*t
                                    for n in sorted({0,min(13 if base else 217,cap)}):
                                        e,b,q=before_pulses(n,early,late,base,s)
                                        f=472*x+310*v+110*t
                                        if not x and early:f+=312+2*(e+b)
                                        if late and r1+v<2:
                                            f+=137+2*q
                                            if not r1+v:f+=136+q
                                        pars=[p,x,v,t,s,base,early,late,n]
                                        collect('mixed_tail',pars,a,f,
                                                g+gain1*e+gain2*(b+q),
                                                r+risk1*e+risk2*(b+q),n)
        # No front, x2, center, plus-one or plus-two marks. In the exceptional
        # Y16=233 and Y30=30 case a hot task must already occur before 30.
        for h in range(max(0,z-9),min(z,7)+1):
            offset=9*h+h*(h-1)//2+(z-h)*(z-h-1)//2
            u=hot(p,h)
            for v in range(p+2):
                min2E=max(28*int(p==3 and v==2),24*((v+1)//2),p*(p+1))
                f=offset-1+min2E
                loss=200000+76839*p+(100000 if v==p+1 and h else 0)
                pars=[p,h,u,v]
                collect('bare_tail',pars,u+v,f,A-loss,0,217)
                collect('delayed_tail',pars,u+v,max(f,444),A+110000-loss,0,13)
    assert len(loose)==(7 if old else 0)
    return dict(bounds=result,unsettled=loose)


if __name__=='__main__':
    assert __debug__
    data={name:certificate(int(name=='initial')) for name in PIN}
    for k,v in data.items():
        print(k,[(a,b['count'],*[b[m]['raw'] for m in NAMES]) for a,b in v['bounds'].items()])
        print(k,len(v['unsettled']),'unsettled initial plane tests')
    confirm({'groups.json':(json.dumps(data,indent=2)+'\n').encode()})
