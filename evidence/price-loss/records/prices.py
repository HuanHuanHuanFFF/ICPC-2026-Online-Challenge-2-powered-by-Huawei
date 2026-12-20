"""Exact certificates for the two price conventions on fixed historical rows."""
from fractions import Fraction as F
from math import gcd

M = 500000
PREC = 10**42


def exp_bracket(d,b):
    # 0 <= d/b < 2. Taylor degree 60 is an upper bound; degree 59 is a lower bound.
    assert 0 <= d < 2*b
    p=q=1
    for i in range(60,0,-1):
        p,q=q*b*i-p*d,q*b*i
    return ((p-d**60)*PREC//q, -((-p*PREC)//q))


def mix(c1,l,c2,r):
    result={}
    for support,factor in ((c1,l),(c2,r)):
        for i,w in support:
            result[i]=result.get(i,0)+w*factor
    return tuple(sorted(result.items()))


def eliminated(bag):
    # Nonnegative weighted combination of the original competitors only.
    # The two omitted formal rows stand for positive cost and risk prices.
    rows=[(i,c)for i,c in bag if i>=0]
    common=gcd(*(c for i,c in rows))
    assert common>0
    return {"excluded":[[i,c//common]for i,c in rows]}


def interval(constraints):
    # a*t >= b. Negative row IDs denote the strict positivity requirements.
    lo=(0,1,True,((-1,1),))
    hi=None
    for a,b,proof in constraints:
        strict=any(i<0 for i,_ in proof)
        if not a:
            if b>0 or (b==0 and strict):
                return None,eliminated(proof)
        elif a>0:
            z=b*lo[1]-a*lo[0]
            if z>0 or (z==0 and strict):
                lo=(b,a,strict,proof)
        else:
            if hi is None or (-b)*hi[1]<(-a)*hi[0] or (b*hi[1]==a*hi[0] and strict):
                hi=(-b,-a,strict,proof)
        if hi is not None:
            u=lo[0]*hi[1]-hi[0]*lo[1]
            if u>0 or (u==0 and (lo[2] or hi[2])):
                return None,eliminated(mix(lo[3],hi[1],hi[3],lo[1]))
    s=F(lo[0],lo[1])
    return (s+1 if hi is None else (s+F(hi[0],hi[1]))/2),None


def bound_at_u(u,readings):
    # A given u leaves only the interval of positive risk coefficients to check.
    lower=F(0)
    upper=None
    for i,dc,dr,dg in readings:
        k=dg*u.denominator-dc*u.numerator
        if dr==0:
            if k>0:
                return None
        elif dr>0:
            if k*lower.denominator>lower.numerator*u.denominator*dr:
                lower=F(k,u.denominator*dr)
        elif upper is None or k*upper.denominator>upper.numerator*u.denominator*dr:
            upper=F(k,u.denominator*dr)
        if upper is not None and (upper<lower or upper<=0):
            return None
    return lower+1 if upper is None else (lower+upper)/2


def full_price(diffs):
    # Eliminate v from u*dc_i + v*dr_i >= dg_i, with u,v strictly positive.
    # Every lower bound on v must be below each upper bound.
    lo=[(-2,0,1,0)]+[v for v in diffs if v[2]>0]
    up=[v for v in diffs if v[2]<0]
    def constraints():
        for i,c,r,g in diffs:
            if r==0:
                yield c,g,((i,1),)
        for i,c,r,g in lo:
            for j,a,b,h in up:
                yield r*a-b*c,r*h-b*g,((i,-b),(j,r))
    u,no=interval(constraints())
    if not u:
        return no
    v=bound_at_u(u,diffs)
    assert v is not None
    return {"uv":[u.numerator*v.denominator,v.numerator*u.denominator,u.denominator*v.denominator]}


class Menu:
    """Indices refer to ascending canonical word hashes on the graph, before subsetting."""
    def __init__(self,graph,eligible,quality="g"):
        self.n=graph["n"]
        self.b=M*graph["B"]
        self.q=graph["Q"]
        self.ids=tuple(eligible)
        self.g={}
        self.d={}
        self.money={}
        self.risk={}
        self.eg={}
        self.cert={}
        self.unsupported={"fixed":set(),"full":set()}
        for i in self.ids:
            row=graph["records"][i]
            self.g[i]=row[quality]
            self.money[i]=row["C"]
            self.risk[i]=row["r"]
            self.d[i]=row["D"]
            self.eg[i]=row["factor"]

    def certify(self,j):
        if j in self.cert:
            return self.cert[j]
        dg=self.g[j]
        dj=self.d[j]
        u,no=interval((self.d[i]-dj,self.g[i]-dg,((i,1),))for i in self.ids if i!=j)
        if u is not None:
            result={"fixed":{"s":[u.numerator,u.denominator]},
                    "full":{"uv":[M*u.numerator,(self.b//M)*u.numerator,u.denominator]}}
        else:
            diff=[(i,self.money[i]-self.money[j],self.risk[i]-self.risk[j],self.g[i]-dg)
                  for i in self.ids if i!=j]
            result={"fixed":no,"full":full_price(diff)}
        for key in ("fixed","full"):
            if "excluded" in result[key]:
                self.unsupported[key].add(j)
        self.cert[j]=result
        return result

    def top(self,q,view):
        # Only previously certified exclusions may be skipped. Affine scores
        # in the common quality total q have exact integer enclosures.
        while True:
            banned=self.unsupported.get(view,())
            val,index=max(((q+self.g[i])*self.eg[i][0],-i) for i in self.ids if i not in banned)
            j=-index
            same=[]
            for i in self.ids:
                if i in banned:
                    continue
                if (self.g[i]==self.g[j] and self.d[i]==self.d[j]) or (q+self.g[i]==q+self.g[j]==0):
                    same.append(i)
                else:
                    assert (q+self.g[i])*self.eg[i][1]<val, ("enclosure conflict",i,j,q)
            if view=="true":
                return same
            for i in same:
                self.certify(i)
                if i not in banned:
                    return i

    def answer(self,q):
        first=self.top(q,"true")
        row=first[0]
        # Degenerate interventions can set all quality and benefits to zero.
        # In that one case every order ties, including the cheapest T.
        if q+self.g[row]==0:
            a=min(self.ids,key=lambda i:self.d[i])
            self.certify(a)
            return [a,a,a]
        out=[row]
        for which in ("fixed","full"):
            out.append(self.top(q,which))
        return out

    def actual(self):
        q=self.q
        true=self.top(q,"true")
        for j in true:
            self.certify(j)
        picks=self.answer(q)
        hit={}
        for name in ("fixed","full"):
            hit[name]=[j for j in true if j not in self.unsupported[name]]
        h=q+self.g[true[0]]
        if h>0:
            values=[self.g[i]*self.b-h*self.d[i]for i in self.ids]
            tangent=any(self.g[j]*self.b-h*self.d[j]==max(values) for j in true)
        else:
            tangent=None
        return dict(champions=true,top=picks,hit=hit,tangent=tangent)

    def runs(self):
        # This is a finite audit of the 100001 common-quality settings, not
        # the discovery of any new orders. The common denominator cancels.
        known={}
        def ends(j):
            if j not in known:
                known[j]=self.answer(j*self.n)
            return known[j]
        out=[]
        def visit(a,b):
            x=ends(a)
            if x==ends(b):
                if out and out[-1][2]==x:
                    out[-1][1]=b
                else:
                    out.append([a,b,x])
            else:
                mid=(a+b)//2
                visit(a,mid)
                visit(mid+1,b)
        visit(0,100000)
        return out


def attach(graph):
    graph["digests"]=sorted(graph["readings"])
    graph["records"]=[graph["readings"][h]for h in graph["digests"]]
    for row in graph["records"]:
        row["D"]=M*row["C"]+graph["B"]*row["r"]
        row["factor"]=exp_bracket(row["D"],M*graph["B"])
    return graph
