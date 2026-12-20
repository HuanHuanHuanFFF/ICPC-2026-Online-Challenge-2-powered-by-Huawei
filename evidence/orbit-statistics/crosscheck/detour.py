"""Check the fixed two-block family, including its finite upper certificates."""

from fractions import Fraction as F
from itertools import combinations
from json import dumps
from math import factorial

from fixture import tasks, params, bill, path
from rect import cap, constants, interval_value


def transform(y):
    total=sum((-1)**i*a for i,a in enumerate(y,1))
    running=0
    out=[]
    for i,a in enumerate(y,1):
        out.append(total-2*running-(-1)**i*a)
        running+=(-1)**i*a
    return out


def right_certificate(m,right,h,lam):
    n,p,D,W=right
    prices=[p+m*(i%2) for i in range(1,2*n+1)]
    amounts=[2*(x*(lam+i)+W+D*i)//m for i,x in enumerate(prices,1)]
    X,Z=transform(prices),transform(amounts)
    assert X==[p+m*(i-n) for i in range(1,2*n+1)] and p-m*n>0
    amp=2*h+1
    parabola=[y-amp*(i%2) for i,y in enumerate(Z,1)]
    C=parabola[0]-1-2*lam
    assert parabola==[i*i+2*lam*i+C for i in range(1,2*n+1)]
    last=X[-2]*parabola[-1]-X[-1]*parabola[-2]
    check=last+amp*X[-1]
    assert check<0 or m==3
    return check,X,Z


def alternating_value(X,Z,mask):
    return sum((-1)**(a+b+1)*(X[i-1]*Z[j-1]-Z[i-1]*X[j-1])
               for a,i in enumerate(mask) for b,j in enumerate(mask) if a<b)


def successor(word):
    return dict(zip([0]+word,word+[0]))


def relative_rank(p,q):
    inv={y:x for x,y in p.items()}
    seen=set()
    rank=len(p)
    for v in p:
        if v in seen:
            continue
        rank-=1
        while v not in seen:
            seen.add(v)
            v=inv[q[v]]
    return rank


def given_paths(m,p,o,l,base,end):
    k=2*m
    old,new=successor(path(m)),successor(path(m,range(k)))
    assert relative_rank(old,new)==k
    start=path(m,(),1)
    assert bill(start,p,o)-base==-sum(o[1:k+1])
    assert relative_rank(old,successor(start))==2
    assert relative_rank(successor(start),new)==k
    order=list(range(1,l))+list(range(l+1,k))
    previous=old
    steps=0
    for size in range(0,k,2):
        word=path(m,order[:size],l)
        assert bill(word,p,o)<end
        current=successor(word)
        assert relative_rank(previous,current)==2
        assert {x for x in current if current[x] not in (old[x],new[x])}=={k,k+l}
        assert (current[k],current[k+l])==(k+l+1,1)
        steps+=1
        previous=current
    assert relative_rank(previous,new)==2 and steps==m
    return steps+1


def check(m):
    k=2*m
    p,o=tasks(m)
    h,g,r,j=params(m)
    l=j-1
    left,right=constants(m)
    base=bill(path(m),p,o)
    end=bill(path(m,range(k)),p,o)
    start=bill(path(m,(),l),p,o)-base
    first=tuple(range(1,l))
    last=tuple(range(l+1,k))
    half=bill(path(m,first,l),p,o)-base
    final=bill(path(m,first+last,l),p,o)-base
    wrong=bill(path(m,last,l),p,o)-base
    assert start+final==half+wrong
    assert 2*start==left[-1]*(h+1)
    assert final<end-base<0 and start<end-base and half<end-base
    a,b=left[0],right[0]
    limits={d:cap(m,left,d) for d in range(1-a,a+1)} if a else {0:0}
    max_left=F(max(limits.values()),2*m)+start
    assert max_left<end-base
    coarse=F(max(cap(m,right,d) for d in range(1-b,b+1)),2*m)+half
    proof,X,Z=right_certificate(m,right,h,r+j+g)
    # Check each physical interval from the raw moved word, including both sides.
    moved=path(m,(),l)
    where={v:i for i,v in enumerate(moved)}
    for part,side,lam in ((first,left,r+1),(last,right,r+j+g)):
        n,P,D,W=side
        for i,u in enumerate(part,1):
            x,y=sorted((where[u],where[u+k]))
            interval=moved[x+1:y+1]
            price=sum(p[v] for v in interval)
            assert price==P+m*(i%2)
            assert 2*m*sum(o[v] for v in interval)==price*(lam+i)+W+D*i
    exhaustive=0
    if m<=11:
        for side,offset,local_base,add in ((left,0,start,()),(right,l,half,first)):
            n=side[0]
            all_s=[]
            for size in range(0,2*n+1,2):
                for mask in combinations(range(1,2*n+1),size):
                    actual=bill(path(m,add+tuple(x+offset for x in mask),l),p,o)-base
                    d,value=interval_value(m,side,mask)
                    assert 2*m*(actual-local_base)==value
                    if not offset:
                        assert value<=limits[d]
                    else:
                        removed=[i for i in range(1,2*n+1) if i not in mask]
                        assert 4*(actual-final)==alternating_value(X,Z,removed)
                        assert actual<=final and (actual==final)==(not removed)
                    all_s.append(actual)
                    exhaustive+=1
            assert max(all_s)<end-base
    return dict(m=m,shift=l,steps=given_paths(m,p,o,l,base,end),
                exact_small_states=exhaustive,start=start,half=half,final=final,goal=end-base,
                upper_L=str(max_left),upper_R_failed_attempt=str(coarse),
                quadratic_certificate=proof,right_first=wrong,
                paths=str(factorial(2*a)*factorial(2*b)//(2**(a+b))))


def report():
    rows=[check(m) for m in range(2,126)]
    return dict(rows=rows, exact_small_states=sum(r['exact_small_states'] for r in rows),
                steps=sum(r['steps'] for r in rows),
                first_bad_coarse=next(r['m'] for r in rows if F(r['upper_R_failed_attempt'])>0),
                first_bad_order=next(r['m'] for r in rows if r['right_first']>0))


if __name__=='__main__':
    print(dumps(report(),separators=(',',':')))
