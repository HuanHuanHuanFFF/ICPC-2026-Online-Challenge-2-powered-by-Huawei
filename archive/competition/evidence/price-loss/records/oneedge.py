"""Finite check of edits that keep every original highest score and never decrease an entry."""
from collections import Counter,defaultdict
from itertools import pairwise
import json

from prices import Menu
from measure import sample,native,writefile
from verify import load,Check
from physical import witness_inputs,native_bytes,Instance


def bitrow(mask):
    while mask:
        bit=mask&-mask
        yield bit.bit_length()-1
        mask^=bit


class Bounds:
    def __init__(self,row):
        self.row=row
        self.menu=m=Menu(row,range(len(row["records"])))
        self.w=w=m.top(m.q,"true")[0]
        self.topset=m.top(m.q,"true")
        self.protect=sum(1<<j for j in self.topset)
        self.dg={i:m.g[i]-m.g[w] for i in m.ids}
        self.dt={i:m.d[i]-m.d[w] for i in m.ids}
        self.lower=(0,1)
        self.upper=None
        self.budget={}
        # Positive Taylor verification is independent of the original ranking pass.
        audit=Check(row)
        for i in m.ids:
            c=audit.exp
            if m.d[i]==m.d[w]:
                bound=m.g[w]-m.g[i]
            else:
                a=(m.q+m.g[w])*c[w][0]//c[i][1]
                b=(m.q+m.g[w])*c[w][1]//c[i][0]
                assert a==b
                bound=a-m.q-m.g[i]
            assert bound>=0
            self.budget[i]=bound
        self.lower,self.upper=self.restrict(((i,0)for i in m.ids))
        assert self.permitted(self.lower,self.upper)

    def restrict(self,edits):
        low=self.lower
        high=self.upper
        for i,z in edits:
            t=self.dt[i]
            v=self.dg[i]+z
            if t>0 and v*low[1]>low[0]*t:
                low=(v,t)
            if t<0 and (high is None or v*high[1]>high[0]*t):
                high=(-v,-t)
            if t==0:
                assert v<=0
        return low,high

    @staticmethod
    def permitted(lo,hi):
        return hi is None or (hi[0]>0 and lo[0]*hi[1]<=hi[0]*lo[1])

    def fixed(self,items):
        return self.permitted(*self.restrict(items))

    def evaluate(self,items):
        z=Menu(self.row,self.menu.ids)
        for i,d in items:
            assert 0<d<=self.budget[i]
            z.g[i]+=d
        return z


def hazardous(b):
    # Restrict without looking at incidence. One moved bound against an
    # unchanged opponent, or two opposite bounds changed by the same amount.
    candidates=b.menu.ids
    cap={i:min(100000,b.budget[i])for i in candidates}
    single={i for i in candidates if cap[i] and not b.fixed([(i,cap[i])])}
    pairs=[]
    for i in [x for x in candidates if b.dt[x]>0]:
        for j in [x for x in candidates if b.dt[x]<0]:
            d=min(cap[i],cap[j])
            if d>0 and (b.dg[i]+d)*b.dt[j] < (b.dg[j]+d)*b.dt[i]:
                pairs.append((i,j))
    return sorted(single|{i for pair in pairs for i in pair})


def condense(graphs,table):
    from sample import encoded,sha
    digest=load("patches.json.gz")
    assert table.keys()==graphs.keys()
    out={}
    for k,row in graphs.items():
        data=table[k]
        assert sha(encoded(data))==digest[k]["edge_sha"]
        b=Bounds(row)
        need=sum(1<<i for i in hazardous(b))
        testable=sum(not (int(h,16)&b.protect) and price<100000 and
                     min(b.budget[j]for j in bitrow(int(h,16)))>0 for h,_,_,price,_,_ in data)
        out[k]=dict(total=len(data),cells=sum(v[1]for v in data),testable=testable,
                    focused=[v for v in data if int(v[0],16)&need])
    return out


def next_score(b,affected,add):
    m=b.menu
    g=m.g.copy()
    for j in affected:
        g[j]+=add
    # Best true score among the fixed-proportion supported rows, with
    # this first row already known to be excluded at this integer.
    alternatives=sorted((i for i in m.ids if i!=b.w),key=lambda i:-(m.q+g[i])*m.eg[i][0])
    for k in alternatives:
        lo=(0,1)
        hi=None
        blocked=False
        for j in m.ids:
            a=m.d[j]-m.d[k]
            y=g[j]-g[k]
            if a>0 and y*lo[1]>a*lo[0]:
                lo=(y,a)
            elif a<0 and (hi is None or y*hi[1]>a*hi[0]):
                hi=(-y,-a)
            elif a==0 and y>0:
                blocked=True
                break
        if not blocked and b.permitted(lo,hi):
            return (m.q+g[k])*m.eg[k][0]
    raise AssertionError("no exposed row")


def one(row,input_data):
    b=Bounds(row)
    sets=input_data["focused"]
    need=hazardous(b)
    for i in need:
        assert sum(cnt for h,cnt,*_ in sets if int(h,16)>>i&1)==row["n"]-1
    stats=Counter(sets=input_data["total"],cells=input_data["cells"],
                  testable_sets=input_data["testable"],hazard_rows=len(need),checked_sets=len(sets))
    exposed=[]
    for mask,count,pos,old,_,_ in sets:
        x=int(mask,16)
        if x&b.protect:
            continue
        ids=list(bitrow(x))
        maxadd=min(100000-old,min(b.budget[j]for j in ids))
        if maxadd<=0:
            continue
        def changes(z):
            return [(i,z)for i in ids]
        if b.fixed(changes(maxadd)):
            continue
        # At the maximal increase the complete independent-price family
        # still supports W on the measured rows. Check this, don't assume it.
        endpoint=b.evaluate(changes(maxadd))
        cert=endpoint.certify(b.w)["full"]
        assert "uv" in cert
        stats["fixed_loses"]+=1
        l,r=0,maxadd
        while r-l>1:
            mid=(l+r)//2
            if b.fixed(changes(mid)):
                l=mid
            else:
                r=mid
        stats["failed_integer_values"]+=maxadd-r+1
        add=min(range(r,maxadd+1),key=lambda v:next_score(b,ids,v))
        m=b.evaluate(changes(add))
        z=native(m)
        assert b.w in z["champions"] and b.w in z["hit"]["full"]
        best=dict(add=add,actual=z,cert=m.cert)
        exposed.append(dict(mask=mask,cell=[pos//row["n"]+1,pos%row["n"]+1],old=old,first=r,
                            maxadd=maxadd,count=count,full_at_max=cert,best=best))
    return dict(counts=stats,losses=exposed)


def two(row,data,words):
    b=Bounds(row)
    g=Instance(data)
    owners=defaultdict(int)
    for j,w in enumerate(words):
        for x,y in pairwise(w):
            owners[(x-1)*g.n+y-1]|=1<<j
    options=defaultdict(list)
    for pos,mask in owners.items():
        if mask&b.protect:
            continue
        options[mask].append((100000-g.G[pos],pos))
    classes=[]
    for mask,v in sorted(options.items()):
        affected=tuple(bitrow(mask))
        cap=min(b.budget[j]for j in affected)
        for spare,pos in sorted(v,reverse=True)[:2]:
            if cap and spare:
                classes.append((mask,min(cap,spare),pos,affected))
    stats=Counter()
    exceptions=[]
    first={mask:slots[0][1] for mask,slots in
           ((k,sorted(v,reverse=True)) for k,v in options.items())}
    for i,x in enumerate(classes):
        for y in classes[i+1:]:
            # Keep one representative pair of these incidence types. One
            # cell per type uses its largest spare, two use the two largest.
            a,ax,px,ix=x
            c,cy,py,iy=y
            if a!=c and (first[a]!=px or first[c]!=py):
                continue
            stats["class_pairs"]+=1
            if len(ix)==1 and len(iy)==1:
                stats["both_private"]+=1
            joint=a&c
            z=min((b.budget[k]for k in bitrow(joint)),default=ax+cy)
            vertices=[(ax,cy)] if ax+cy<=z else [(ax,z-ax),(z-cy,cy)]
            ok=True
            for dx,dy in vertices:
                stats["vertices"]+=1
                edits=Counter()
                if dx:
                    edits.update({u:dx for u in ix})
                if dy:
                    edits.update({u:dy for u in iy})
                if b.fixed(edits.items()):
                    continue
                stats["fixed_miss_vertices"]+=1
                m=b.evaluate(edits.items())
                cert=m.certify(b.w)["full"]
                if "excluded" in cert:
                    ok=False
                    exceptions.append(dict(positions=[px,py],increments=[dx,dy],actual=native(m),proof=m.cert))
            stats["pairs_with_full_miss"]+=int(not ok)
    frequencies=Counter(x[0]for x in classes)
    assert stats["class_pairs"]==len(frequencies)*(len(frequencies)-1)//2+sum(n==2 for n in frequencies.values())
    return dict(stats=stats,classes=len(frequencies),exceptions=exceptions)


def main():
    graphs=sample()
    from sample import encoded,sha
    table=load("focused.json.gz")
    out={}
    for k,g in graphs.items():
        out[k]=one(g,table[k])
    words=load("words.json.gz")
    for case,raw in witness_inputs():
        if case not in ("bench2-sparse","bench2-mix"):
            continue
        out[case]["two"]=two(graphs[case],raw,words[case])
        print(case,out[case]["two"]["stats"])
    writefile("oneedge.json.gz",encoded(out))
    print(sum((v["counts"] for v in out.values()),Counter()))


if __name__=="__main__":
    main()
