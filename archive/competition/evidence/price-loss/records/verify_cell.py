"""Independent direct inequalities on cell incidences and stored piecewise certificates."""
from collections import Counter
from fractions import Fraction as F
from itertools import pairwise

from verify import Check,load
from prices import exp_bracket


class Audit:
    def __init__(self,record):
        self.a=a=Check(record)
        self.N=len(a.all)
        self.name=record["name"]
        self.m=[0]*self.N
        self.lo,self.hi=zip(*(exp_bracket(t,500000*a.B)for t in a.D))
        self.base=[(a.Q+g)*e for e,g in zip(self.lo,a.G)]
        self.up=[(a.Q+g)*e for e,g in zip(self.hi,a.G)]
        self.order=sorted(a.all,key=self.base.__getitem__,reverse=True)
        self.top=self.order[0]
        if len(set(a.D))<self.N:
            assert len(set(a.D))==1 and self.name=="open500-exact-constant"
            # With common T, the largest gain is always seen at fixed ratios.
        else:
            assert all(self.base[i]>self.up[j] for i,j in pairwise(self.order))

    def set(self,mask):
        value=int(mask,16)
        assert 0<value<(1<<self.N)
        self.changed=[i for i,k in enumerate(reversed(bin(value)[2:])) if k=="1"]
        self.m=[0]*self.N
        for i in self.changed:
            self.m[i]=1

    def bands(self,left,right):
        # Independently intersect all affine score comparisons for each
        # potential winner. Endpoints must cover the entire integer interval
        # with strictly verified, common winners.
        static=next((i for i in self.order if not self.m[i]),None)
        ids=self.changed+([] if static is None else [static])
        slopes={i:self.lo[i]*self.m[i]for i in ids}
        c=self.top
        assert c in slopes
        out=[]
        for i in ids:
            slope=slopes[i]
            change=slope-slopes[c]
            if self.base[i]-self.base[c]+change*(left if change<0 else right)<0:
                continue
            l,r=left,right
            for j in ids:
                if i==j:
                    continue
                den=slope-slopes[j]
                num=self.base[j]-self.base[i]
                assert den
                if den>0:
                    l=max(l,-((-num)//den))
                else:
                    r=min(r,num//den)
                if l>r:
                    break
            if l>r:
                continue
            for t in {l,r}:
                target=self.base[i]+t*slope
                assert all(i==j or target>self.up[j]+self.m[j]*t*self.hi[j]for j in ids)
            out.append((l,r,i))
        out.sort()
        assert out[0][0]==left and out[-1][1]==right and all(p[1]+1==q[0]for p,q in pairwise(out))
        return out

    def eligible(self,w,t):
        a=self.a
        g=a.G[w]+t*self.m[w]
        target=a.D[w]
        x,xd=0,1
        y,yd=0,0
        for j in a.all:
            c=a.D[j]-target
            h=a.G[j]+t*self.m[j]-g
            if c<0:
                if not yd or y*c<h*yd:
                    y,yd=-h,-c
            elif c>0:
                if h*xd>x*c:
                    x,xd=h,c
            else:
                assert w==j
        return not yd or (y>0 and x*yd<=y*xd)

    def audit_edges(self,groups,frozen):
        assert len(groups)==frozen["classes"]
        positions=set()
        occurrences=Counter()
        for mask,edges in groups.items():
            self.set(mask)
            for i in self.changed:
                occurrences[i]+=len(edges)
            for pos,price in edges:
                assert pos not in positions and 0<=price<=100000
                x,y=divmod(pos,self.a.n)
                assert x!=y and 0<=x<self.a.n
                positions.add(pos)
            flagged=frozen["candidates"].get(mask)
            if self.name=="open500-exact-constant":
                assert not flagged
                continue
            l,r=-max(z[1]for z in edges),100000-min(z[1]for z in edges)
            difficult=[(x,y,w)for x,y,w in self.bands(l,r)if not self.eligible(w,x if self.m[w] else y)]
            if not flagged:
                assert not difficult,(self.name,mask,difficult)
                continue
            assert edges==flagged["edges"]
            assert difficult==[(v["x"],v["y"],v["w"])for v in flagged["adverse"]]
        assert frozen["candidates"].keys()<=groups.keys()
        assert len(positions)==frozen["total"]
        assert all(occurrences[i]==self.a.n-1 for i in self.a.all)

    def gains(self,d):
        return [v+d*b for v,b in zip(self.a.G,self.m)]

    def record(self,w,conditions,mode,period):
        # Every hidden integer has a universally excluding certificate at
        # its least adverse endpoint and a single positive supporting price
        # immediately past that endpoint (unless the true winner changes).
        a=self.a
        l,r=period["first"],period["last"]
        assert conditions["x"]<=l<=r<=conditions["y"]
        if self.m[w]:
            assert l==conditions["x"]
            easier=r
            step=1
        else:
            assert r==conditions["y"]
            easier=l
            step=-1
        assert "excluded" in period["exclusion"]
        a.proof(self.gains(easier),a.all,w,period["exclusion"],mode)
        t=easier+step
        if conditions["x"]<=t<=conditions["y"]:
            assert "excluded" not in period["adjacent"]
            a.proof(self.gains(t),a.all,w,period["adjacent"],mode)
        else:
            assert period["adjacent"] is None
        # Each visible comparison row lower-bounds the best visible
        # score. Check its supporting prices and the corresponding linear
        # upper bound on loss throughout every reported piece.
        maximum=F(period["gap"][1])
        prev=l-1
        for x,y,i,cert in period["pieces"]:
            assert x==prev+1 and x<=y<=r and i!=w and "excluded" not in cert
            for d in {x,y}:
                g=self.gains(d)
                a.proof(g,a.all,i,cert,mode)
                assert a.difference(a.Q,g,w,i)[1]<=maximum
            prev=y
        assert prev==r
        # The maximum also has an attained lower certificate.
        assert l<=period["delta"]<=r
        g=self.gains(period["delta"])
        proof=period["proof"]
        for j,c in proof.items():
            a.proof(g,a.all,int(j),c,mode)
        visible=period["visible"]
        a.supported(a.Q,g,a.all,visible,mode,{k:{mode:c}for k,c in proof.items()})
        a.loss(a.difference(a.Q,g,w,visible),period["gap"])

    def check_periods(self,spec,detailed,stats):
        a=self.a
        assert detailed.keys()==spec["candidates"].keys()
        for mask,values in detailed.items():
            self.set(mask)
            item=spec["candidates"][mask]
            assert len(values)==len(item["adverse"])
            for detail,p in zip(values,item["adverse"]):
                w,x,y=p["w"],p["x"],p["y"]
                assert (w,x,y)==(detail["w"],detail["x"],detail["y"])
                assert p["d"]==(x if self.m[w] else y)
                for t in {x,y}:
                    g=self.gains(t)
                    assert all(i==w or a.compare(a.Q,g,w,i)>0 for i in a.all)
                for mode in ("fixed","full"):
                    a.proof(self.gains(p["d"]),a.all,w,p[mode],mode)
                    if "excluded" not in p[mode]:
                        assert mode not in detail
                        continue
                    curr=detail[mode]
                    self.record(w,p,mode,curr)
                    for pos,old in item["edges"]:
                        left=max(curr["first"],-old)
                        right=min(curr["last"],100000-old)
                        if left<=right:
                            assert not left<=0<=right
                            stats[mode]+=right-left+1
                    if mode=="full":
                        assert detail["fixed"]["first"]<=curr["first"]<=curr["last"]<=detail["fixed"]["last"]


def complete(cells):
    """Replay all physical masks when the original local source records are available."""
    from sample import sha,encoded
    archive=load("anycell.json.gz")
    assert sha(encoded(cells))==archive["cell_sha"]
    graphs=load("bills.json.gz")["graphs"]
    assert graphs.keys()==archive["graphs"].keys()==cells.keys()
    for k,v in graphs.items():
        Audit(v).audit_edges(cells[k],archive["graphs"][k])
    print("Checked every physical occurrence and winner interval on",len(cells),"graphs")


def portable():
    archive=load("anycell.json.gz")["graphs"]
    graphs=load("bills.json.gz")["graphs"]
    periods=load("periods.json.gz")
    totals=load("anycell-summary.json")
    stats=Counter()
    assert graphs.keys()==archive.keys()==periods.keys()
    for k,v in graphs.items():
        Audit(v).check_periods(archive[k],periods[k],stats)
    for mode in ("fixed","full"):
        assert totals[mode]["total"]["alternatives"]==stats[mode]
    print("Loss conditions verified",dict(stats))


if __name__=="__main__":
    if not __debug__:
        raise RuntimeError("Keep assertions enabled")
    portable()
