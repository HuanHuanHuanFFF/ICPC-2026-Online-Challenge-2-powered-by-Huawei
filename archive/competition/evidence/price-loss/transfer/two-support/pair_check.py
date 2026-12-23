"""Independent occupancy and price proof. Only the fixed 14-hot title example."""
from pathlib import Path
from fractions import Fraction as Q
from hashlib import sha256
import gzip
import json
import sys

HERE=Path(__file__).resolve().parent
sys.path.insert(0,str(HERE.parents[2]/"given-routes"))
from given_routes import Graph,route_sha
from native_input import native_bytes
sys.path.insert(0,str(HERE.parents[1]))
from bounds import show,nexp,diff,scale

N,W,A=55994284,48401088,16631545
LO,HI,MID=10118739,3408065080189,1171083369279
D=HI-LO
BASE=49900000-W
P=499000
PRICE=500000000*W
HOT=(8,7,9,6,10,5,11,4,12,3,13,2,14,1)
REAR=(7,8,6,9,5,10,4,11,3,12,2,13,1,14)
MARKS=(442,444,446,448,450,452,454,458,460,462)
LATE=(3,4,5,6,9,10,11,12,13,14)


def arcs_and_data():
    raw=gzip.decompress((HERE/"pair.in.gz").read_bytes())
    low=tuple(range(1,501))
    assert native_bytes(raw,low)==(raw,(0,0))
    g=Graph.parse(raw)
    assert (g.n,g.B,g.Q,g.L)==(500,HI,N-49900000,1)
    assert set(g.q[1:])=={1}
    assert all(g.p[i]==(10000 if i<=487 else 1)-(i in (459,463,465)) for i in low)
    assert g.O[1:]==(0,)*486+(49912,49997)+(50000,)*12
    anchored=list(range(15,486,2))
    assert all(g.windows[i]==(i,i) for i in anchored)
    free=[i for i in low if i not in anchored]
    assert len(free)==264
    tail=[free[235+i] for i in REAR]
    cold=free[:236]+tail
    high=list(low)
    for p,v in zip(free,[486+x for x in HOT]+cold,strict=True):
        high[p-1]=v
    mid=list(low)
    hot=dict(zip((2,5,22,24,*MARKS),(8,2,7,1,*LATE),strict=True))
    rest=iter(cold)
    for p in free:
        mid[p-1]=486+hot[p] if p in hot else next(rest)
    coords={i:h for h,i in enumerate(high,1)}
    assert all(g.windows[i]==((5,488) if i==488 else (min(i,coords[i]),max(i,coords[i]))) for i in low)
    arcs=set(zip(free[:235],free[1:236]))
    arcs.update((free[235],j) for j in tail)
    for group in (tail,list(low[486:])):
        arcs.update((i,j) for i in group for j in group if i<j and coords[i]<coords[j])
    assert arcs==set(g.edges)
    samples=[]
    for w,c,s,r in zip((low,high,mid),(LO,HI,MID),(BASE,49900000,BASE+A),(0,P,171466),strict=True):
        x=g.judge(w)
        assert x.legal and (x.C,x.G,x.R)==(c,s,r)
        start=1
        direct=0
        for i in w:
            direct+=start*g.p[i]+g.O[i]
            start+=g.O[i]
        assert direct==c
        samples.append([route_sha(w),x.C,x.G,x.R,str(x.score)])
    assert W*171466-P*A==8 and W*(MID-LO)-D*A==3647270
    lowarcs=set(zip(low,low[1:]))
    higharcs=set(zip(high,high[1:]))
    midarcs=set(zip(mid,mid[1:]))
    marks={ar:(100000,1000) for ar in higharcs}
    assert not lowarcs&higharcs
    assert len(midarcs&higharcs)==37
    expected={(485,486):100000,(486,487):100000}
    for v in free[236:249]:
        expected[v-1,v]=99916+(v<=free[239])
    for ar,t in expected.items():
        assert ar in lowarcs-midarcs
        marks[ar]=t,0
    assert sum(expected.values())==BASE
    premium=0
    def pulse(pos,gain,risk):
        nonlocal premium
        u,v,w=mid[pos-2:pos+1]
        for edge in ((u,v),(v,w)):
            assert edge not in marks and edge not in lowarcs
            marks[edge]=(g.G[edge[0]][edge[1]],g.R[edge[0]][edge[1]])
        assert tuple(sum(G) for G in zip(marks[u,v],marks[v,w]))==(gain,risk)
        premium+=P*gain-W*risk-2000*BASE
        assert P*gain-W*risk>=2000*BASE
    for pos in (2,5,22,24):
        pulse(pos,200000,2000)
    for y in range(13,16):
        assert mid[free[y+1]-1]==free[y-1]
        pulse(free[y+1],28000,225)
    for y in range(16,224):
        assert mid[free[y+3]-1]==free[y-1]
        pulse(free[y+3],56400,519)
    assert mid[free[234]-1]==free[223]
    pulse(free[234],154000,1525)
    for i,p in enumerate(MARKS):
        pulse(p,166125+(i<7),1631+(i<4))
    assert premium==10000*BASE-8
    for i in low:
        for j in low:
            correct=marks.get((i,j),(0,0) if i==j or (i,j) in lowarcs|midarcs else (0,1000))
            assert (g.G[i][j],g.R[i][j])==correct
    assert all((g.G[f][t],g.R[f][t])==(0,1000) and (g.G[t][f+2],g.R[t][f+2])==(0,1000)
        for v in range(225,237) for t in [free[v-1]] for j in range(v+1,v+14) for f in [free[j-1]-1])
    badraw=gzip.decompress((HERE/"window-failed.in.gz").read_bytes())
    assert raw.replace(b"\n5 488\n",b"\n12 488\n")==badraw
    assert Graph.parse(badraw).judge(mid).reason=="window"
    # The exceptional x=2 prefix still earns four arcs if one late mark fails.
    corner=mid.copy()
    corner[461],corner[463]=corner[463],corner[461]
    z=g.judge(corner)
    assert z.legal and all((g.G[corner[i]][corner[i+1]],g.R[corner[i]][corner[i+1]])==(100000,1000)
                           for i in (0,1,3,4))
    return {"sha":sha256(raw).hexdigest(),"failed_sha":sha256(badraw).hexdigest(),
            "corrected_front_example":[route_sha(corner),z.C,z.G,z.R],
            "hot_positions":list(hot),"raw_words":samples,"premium":premium}


def fee_gap(f,k,extra):
    # Lower bound in milli-gain multiplied by 1000*D.
    return (1000*(f+k)-910)*PRICE-1000*D*extra


def bound_front(prefix):
    return min(prefix*2,prefix+2)


def first():
    # Late Y count at least 14. All relevant y are covered.
    tposes=tuple((v+14)//2 for v in MARKS)
    normal=[]
    for x in range(14):
        for y in range(14,237+x):
            slots=sum(p<=264-y for p in tposes)
            for c in range(min(2,max(0,247-y),14-x)+1):
                t=min(slots,14-x-c)
                early=min(bound_front(x),x+1 if y==249 else x+2)
                count=(early+2*y-15+2*c)*100000+t*166126
                if x==2 and c==2 and t==10:
                    count-=166126
                for n in range(1+min(3,max(0,238-y))*(x<=2)):
                    limit=max(0,235-max(y,27))*(x<=4)
                    for d in range(1+int(x<=11 and y<=26)):
                        for p in sorted({0,int(limit>0),limit}):
                            f=x*(472+x)
                            for i in range(x+1,15):
                                u=max(y,235+n if n and i<=2 else 0,
                                      max(27,y)+p if p and i<=4 else 0,
                                      27 if d and i<=11 else 0)
                                f+=2*u-i
                            inc=count+n*28000+p*56400+d*154000-BASE
                            k=x+1 if c==2 else 0
                            normal.append((fee_gap(f,k,inc),[x,y,c,t,n,p,d,f,k,inc]))
    normal.append((fee_gap(6804,13,49800000-BASE),[14,250]))
    return normal


def head_tail():
    # At least one non-late pulse or a front heat.
    data=[]
    for h in range(14):
        for x in range(h+1):
            for c in range(min(2,h-x)+1):
                for n in range(4):
                    for p in (0,1,205,206,208):
                        for d in (0,1):
                            if not x+c+n+p+d:
                                continue
                            m=max(x+c,2*(n>0),4*(p>0))
                            if m>h or (d and h<11):
                                continue
                            for t in range(min(10,h-m)+1):
                                f=h*(h+1)//2
                                for i in range(1,h+1):
                                    if i<=x:
                                        f+=472+x-i
                                        continue
                                    u=max(1+h,231+x+c if i<=x+c else 0,
                                          235+n if n and i<=2 else 0,27+p if p and i<=4 else 0,
                                          27 if d and i<=11 else 0,12+m+t if t and i<=m+t else 0)
                                    f+=2*u-2*i
                                inc=100000*(11+2*x+2*c)-99916*h+t*166126+p*56400+n*28000+d*154000
                                data.append((fee_gap(f,0,inc),[h,x,c,n,p,d,t,f,inc]))
    return data


def last():
    data=[]
    for h in range(14):
        mark=[486-v for v,i in zip(MARKS,LATE,strict=True) if i<=7+h]
        for t in range(min(h,len(mark))+1):
            # Separate contributions of earlier heat and tail cold positions.
            required=sum(sorted(mark)[:t])+(h-t)*(h-t+1)
            if t==1 and h in (2,3):
                required=max(required,38+h*(h-1))
            for a in range(min(h+1,7)+1):
                u=min(13-h,6,max(2,2*a-1)) if a else 0
                offset=8*a+a*(a-1)//2+(h-a)*(h-a+1)//2
                for v in range(h+1):
                    f=offset+max(13*v,required)
                    inc=(u+v-2)*100000-h*99916+t*166126
                    data.append((fee_gap(f,0,inc),[h,t,a,u,v,f,inc]))
    return data


def full():
    info=arcs_and_data()
    # Uniform correction to a full-price heat/cold transaction count.
    assert 88*4860000+3*4870014+3*700000+13*50000<455000000
    for name,terms in (("front",first()),("tail_early",head_tail()),("tail_late",last())):
        value,where=min(terms)
        assert value>1000*D*1000,(name,value,where)
        margin=Q(value,1000*D)
        info[name]={"count":len(terms),"min_fee_gain":show(margin,margin,10),"index":where}
    assert all(i+j<=15 for i,j in zip(REAR,REAR[1:]))
    assert all(min(i,j)<=7<max(i,j) for i,j in zip(HOT,HOT[1:]))
    assert [i for i in HOT if i>7]==list(range(8,15))
    assert [i for i in HOT if i<=7]==list(range(7,0,-1))
    assert 24*1000*W>P*BASE
    assert 13000*BASE+10*(P*166126-W*1631)<200000*P
    high=nexp(Q(999,500))
    ch=scale(Q(100*24224741,N),nexp(Q(MID,HI)+Q(171466,500000)))
    lo=scale(Q(100*(N-W),N),nexp(Q(LO,HI)))
    hi=scale(100,high)
    assert hi[0]>lo[1]
    # Continuous chord maximum with at least 1000 milli-gain of fee slack.
    t=Q(D,HI)+Q(499,500)
    where=1/t-Q(N-W,W)
    ideal=100*Q(W,N)/t*nexp(Q(LO,HI)+t*where+Q(1000*D,W*HI))[1]
    assert 0<where<1 and ideal<ch[0]
    info["other_score_bound"]=show(ideal,ideal)[1]
    info["support_high"]=show(*hi)
    info["champion"]=show(*ch)
    info["gap"]=show(*diff(ch,hi),n=35)
    return info


if __name__=="__main__":
    print(json.dumps(full(),indent=2))
