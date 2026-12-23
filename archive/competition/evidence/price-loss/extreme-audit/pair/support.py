"""Uniform necessary inequalities for the physical two-support graph."""
from itertools import combinations
from projection import W,D,L,H,Q,G,N,CROSS as K,P,R,scaled,verify,en,text
from native import SPOTS,ORDER,END,HEAT
SUM=446000000


def verify_constants():
    assert 91*486*10000+3*700000+49912*13+30000<SUM
    assert 6*W*K<56400*D
    assert tuple(i for i in HEAT if i<8)==tuple(range(7,0,-1))
    assert tuple(i for i in HEAT if i>=8)==tuple(range(8,15))
    assert all((i<8)!=(j<8) for i,j in zip(HEAT,HEAT[1:]))
    assert (SPOTS[2:4],ORDER[2:4])==((18,19),(7,1))
    # A two-unit shortfall in the number of front arcs is more
    # expensive than a missing late marker at maximum reward.
    assert 2*100000>166126


def suffix():
    # h early hot tasks leave h+1 moving cold tasks in the last 15.
    # Bound cold and hot displacement separately using sets of fixed labels.
    result={}
    for h in range(14):
        cold=[10**6]*(h+1)
        for omitted in combinations(range(1,14),h):
            ys=set(omitted)|{14}
            q=sum(i in ys and j in ys for i,j in zip(END,END[1:]))
            for n in range(q+1):
                cold[n]=min(cold[n],2*sum(14-i for i in ys))
        assert all(v<10**6 for v in cold)
        hot={}
        for mask in range(1024):
            pick={ORDER[i+4]:2*(250-SPOTS[i+4]) for i in range(10) if mask>>i&1}
            t=len(pick)
            if t>h:continue
            forced=set(range(8,1+max(pick.keys(),default=0)))-set(pick)
            r=h-t-len(forced)
            if r<0:continue
            amount=sum(pick.values())+r*(r+1)
            amount+=sum(max(dist+2*(j-i) for j,dist in pick.items() if j>i) for i in forced)
            hot[t]=min(hot.get(t,10**6),amount)
        if h in (2,3):assert hot[1]==38+h*(h-1)
        result[h]=dict(cold=cold,hot=hot)
    return result


def proof():
    checks={}
    verify_constants()
    tails=suffix()

    def put(kind,key,f,k,delta):
        value=W*(K*(f+k)-SUM)-D*delta
        assert value>20000*D,(kind,key,f,k,delta,value)
        row=checks.setdefault(kind,dict(count=0))
        row['count']+=1
        if row.get('value',value+1)>value:
            row.update(key=key,value=value,lower=text(R(value,D),False,12),
                       crossings=f,k=k,gain_delta=delta)

    for x in range(15):
        front=min(2*x,x+2,14)
        k=max(0,x-1)
        if x==14:
            put('middle',[14],6804,k,49800000-G)
            continue
        for y in range(14,237+x):
            late=sum(pos<=264-y for pos in SPOTS[4:])
            for c in range(min(2,max(0,247-y),14-x)+1):
                mark=min(late,14-x-c)
                # x=2,c=2 admits four front arcs if a late marker fails.
                # With all late markers the non-M words have at most two.
                if x==2 and c==2:mark=min(9,mark)
                cost_rank=x+1 if c==2 else k
                for n in range(1+min(3,max(0,238-y))*(x<=2)):
                    for d in range(1+int(y<=26 and x<=11)):
                        f=x*(472+x)
                        occ=[]
                        for rank in range(x+1,15):
                            u=max(y,235+n if n and rank<=2 else 0,
                                  231+x+c if rank<=x+c else 0,27*d if rank<=11 else 0)
                            f+=2*u-rank
                            if rank<=4:occ.append(u)
                        base=(front+2*y-15+2*c)*100000+166126*mark+28000*n+154000*d-G
                        pmax=max(0,235-max(27,y)) if x<=4 else 0
                        for p in (range(pmax+1) if x==0 else sorted({0,pmax})):
                            extra=2*sum(max(0,max(y,27)+p-u) for u in occ) if p else 0
                            put('x2' if x==2 else 'middle',[x,y,c,mark,n,p,d],f+extra,
                                cost_rank,base+56400*p)
    for h in range(14):
        for x in range(h+1):
            for c in range(min(2,h-x)+1):
                for n in range(1+3*int(h>=2 and x<=2)):
                    for d in range(1+int(h>=11 and x<=11)):
                        for pos in (0,1):
                            if pos and (h<4 or x>4):continue
                            if not (x or c or n or d or pos):continue
                            front=min(2*x,x+2)
                            pre=max(x+c,2*int(n>0),4*pos)
                            for t in range(min(10,h-pre)+1):
                                f=x*(472+x)
                                occ=[]
                                for rank in range(x+1,h+1):
                                    u=max(h+1,235+n if n and rank<=2 else 0,
                                          231+x+c if rank<=x+c else 0,27*d if rank<=11 else 0,
                                          12+pre+t if t and rank<=pre+t else 0)
                                    f+=2*u-rank
                                    if rank<=4:occ.append(u)
                                base=(front+11+2*c)*100000+166126*t+28000*n+154000*d-99916*h
                                for p in (range(1,209) if pos and x==0 else (208,) if pos else (0,)):
                                    extra=2*sum(max(0,27+p-u) for u in occ) if pos else 0
                                    put('mixed',[h,x,c,n,d,p,t],f+extra,
                                        x+1 if c==2 else max(0,x-1),base+56400*p)

        for a in range(max(0,h-7),min(7,h+1)+1):
            u=min(2+2*(h//2),13-h,6,0 if a==0 else max(2,2*a-1))
            offset=8*a+a*(a-1)//2+(h+1-a)*(h-a)//2
            for t,need in tails[h]['hot'].items():
                for v,cold in enumerate(tails[h]['cold']):
                    f=offset+max(need,cold)
                    extra=(u+v-2)*100000-99916*h+166126*t
                    put('tail_'+str(h),[h,t,a,u,v],f,0,extra)
    t=R(D,H)+R(P,500000)
    exponent=R(L,H)+1-t*(N-W)/W+R(20000*D,W*H)
    bound=scaled(R(100*W,N)/t,exponent)
    assert bound[1]<R('21.766')
    return dict(branches=checks,tail_charges=tails,others=en(bound))


if __name__=='__main__':
    assert __debug__
    marks=proof()
    for k,row in marks['branches'].items():
        print(k,row['count'],row['lower'])
    print('other physical raw scores below',marks['others'][1])
    verify({'support.json':marks})
