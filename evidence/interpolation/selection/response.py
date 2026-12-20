"""Sharp attainable mean bounds over common monotone responses to a fixed scalar gap."""
from collections import defaultdict
from fractions import Fraction as F
from decimal import Decimal as D


def staircase(groups, key="gap", reverse=False):
    points=defaultdict(lambda:[0]*len(groups))
    for i,group in enumerate(groups):
        for row in group:
            points[row[key]][i]+=1
    v=[0]*len(groups)
    yield None,tuple(v)
    for t in sorted(points,reverse=reverse):
        v=[x+y for x,y in zip(v,points[t])]
        yield t,tuple(v)


def hull(points):
    out=[]
    for x,y in points:
        if out and out[-1][0]==x:
            continue
        while len(out)>=2:
            u,v=out[-2]
            a,b=out[-1]
            if (b-v)*(x-a)<(y-b)*(a-u):
                break
            out.pop()
        out.append((x,y))
    return out


def minimum(a,b,feature,group,reverse=False,cap=F(1)):
    # A mixture of threshold-prefix counts is exactly a nonincreasing response.
    strata=sorted({group(x)for x in a+b})
    segments,points=[],{}
    for g in strata:
        samples=[[x for x in data if group(x)==g] for data in (a,b)]
        pts=[v for _,v in staircase(samples,feature,reverse)]
        points[g]=pts
        lower=hull(pts)
        for (u,v),(x,y) in zip(lower,lower[1:]):
            segments.append((F(y-v,x-u),x-u))
    observed=sum(1-x["dip"] if reverse else x["dip"] for x in a)
    left=F(observed)/cap
    cost=slope=F(0)
    for slope_i,width in sorted(segments):
        if not left:
            break
        amount=min(left,width)
        slope=slope_i
        cost+=amount*slope
        left-=amount
    assert left==0
    # Independent supporting-line check on every actual prefix, including ties.
    intercepts={str(k):max(slope*x-y for x,y in pts) for k,pts in points.items()}
    exact=cost*cap
    assert exact==slope*observed-cap*sum(intercepts.values())
    return exact,dict(slope=str(slope),intercepts={k:str(x)for k,x in intercepts.items()})


def interval(a,b,feature="gap",group=lambda x:"all"):
    lo,d1=minimum(a,b,feature,group)
    complement,d2=minimum(a,b,feature,group,reverse=True)
    hi=len(b)-complement
    obs=sum(x["dip"] for x in b)
    assert lo<=hi
    return dict(lower=str(lo),upper=str(hi),observed=obs,feasible=lo<=obs<=hi,
                dual_lower=d1,dual_complement=d2)


def det(v,w,x):
    a,b,c=v
    d,e,f=w
    g,h,i=x
    return a*(e*i-f*h)-b*(d*i-f*g)+c*(d*h-e*g)


def witness(groups):
    # The cutpoints were found after reading the samples. Only exact feasibility is claimed.
    totals=tuple(map(len,groups))
    observed=tuple(sum(x["dip"] for x in group)for group in groups)
    cuts=[D(".016"),D(".05")]
    cumulative=[tuple(sum(x["gap"]<=t for x in group)for group in groups)for t in cuts]
    for j,n in enumerate(totals):
        assert 7*n+11*cumulative[0][j]+50*cumulative[1][j]==70*observed[j]
    # If two arbitrary levels about a single cut could work, its count vector
    # and the total would span the target. No nontrivial cut even passes this test.
    prefix=[v for t,v in staircase(groups) if t is not None and v!=totals]
    determinants=[abs(det(totals,observed,v)) for v in prefix]
    assert min(determinants)>0
    diagnostics=[]
    for group in groups:
        blocks=[]
        for j,weight in enumerate((68,57,7)):
            data=[x for x in group if sum(x["gap"]>t for t in cuts)==j]
            blocks.append(dict(rows=len(data),observed=sum(x["dip"] for x in data),
                               expected=str(F(weight*len(data),70))))
        diagnostics.append(blocks)
    return dict(sizes=totals,observed=observed,cumulative=cumulative,
                cuts=list(map(str,cuts)),nontrivial=len(prefix),min_abs_determinant=min(determinants),
                by_cut=diagnostics)


def narrow(old,other):
    # First two predeclared absolute-gap bins. The initial-bin mean bounds
    # every subsequent probability even if the within-bin curve is arbitrary.
    early=[x for x in old if x["bin"]==0]
    a,b=[[x for x in g if x["bin"]==1] for g in (old,other)]
    cap=F(sum(x["dip"] for x in early),len(early))
    lo,dual=minimum(a,b,"gap",lambda x:"all",cap=cap)
    bound=max(x-y for _,(x,y) in staircase([a,b]))
    actual=sum(x["dip"]for x in a)-sum(x["dip"]for x in b)
    return dict(cap=str(cap),delta_observed=actual,prefix_max=bound,
                delta_limit=str(cap*bound),sharp_minimum=str(lo),dual=dual)


def source_split(new):
    groups=[[x for x in new if x["series"]==code] for code in ("S5","S3")]
    votes=[sum(x["dip"] for x in g) for g in groups]
    bound=max(2*x-y for _,(x,y) in staircase(groups))
    assert 2*votes[0]-votes[1]>bound
    return dict(sizes=list(map(len,groups)),observed=votes,threshold_limit=bound,
                steps=[(str(t),x,y,2*x-y) for t,(x,y) in staircase(groups)])
