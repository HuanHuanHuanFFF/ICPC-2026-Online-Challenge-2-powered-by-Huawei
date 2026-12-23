"""Read-only, independent feasibility checks on integer bills.

No imports of the pricing or intervention code. Scores use positive Taylor
bounds on exp(t) followed by reciprocation, not the alternating series.
"""
from collections import Counter
from datetime import datetime
from fractions import Fraction as F
from pathlib import Path
import gzip
import hashlib
import json

HERE=Path(__file__).resolve().parent
S=10**49
CASES={
    "all":None,
    "pinned":set("REC past-A past-B past-final fixed HPU clock-end obs-end archived".split()),
    "no_internal":set("REC past-final clock-end archived root label ridgeDev poolDev".split()),
    "REC":{"REC"}, "past":{"past-A","past-B","past-final"},
    "fixed":{"fixed"}, "HPU":{"HPU"}, "clock-end":{"clock-end"}, "obs-end":{"obs-end"},
    "archived":{"archived"}, "root":{"root","archived"}, "label":{"label"},
    "ridgeDev":{"ridgeDev"}, "poolDev":{"poolDev"},
    "clipped":None, "binary":None,
}
TALLY=Counter()


def bounds(a,b):
    assert 0<=a<2*b
    lo=hi=S
    left=right=0
    for k in range(1,65):
        left+=lo
        right+=hi
        lo=(lo*a)//(b*k)
        hi=(hi*a+b*k-1)//(b*k)
    # Terms from degree 64 on have ratio <= 2/65.
    return S*S//(right+2*hi), (S*S+left-1)//left


def load(name):
    raw=(HERE/name).read_bytes()
    if name.endswith(".gz"):
        raw=gzip.decompress(raw)
    return json.loads(raw)


class Check:
    def __init__(self,row):
        self.doc=row
        self.B=row["B"]
        self.Q=row["Q"]
        self.n=row["n"]
        self.digests=sorted(row["readings"])
        self.items=[row["readings"][h] for h in self.digests]
        self.all=list(range(len(self.items)))
        self.C=[x["C"]for x in self.items]
        self.R=[x["r"]for x in self.items]
        self.G=[x["g"]for x in self.items]
        self.D=[500000*c+self.B*r for c,r in zip(self.C,self.R)]
        self.exp=[bounds(d,500000*self.B)for d in self.D]
        self.identifiers={h:i for i,h in enumerate(self.digests)}
        for i,v in enumerate(self.items):
            assert self.C[i]<=self.B and 0<=self.R[i]<500000
            assert len(self.digests[i])==64 and 0<=self.G[i]<=100000*(self.n-1)
            assert 0<=v["spare"][0]<=v["spare"][1]<=100000*(self.n-1)-self.G[i]
            assert 0<=v["clipped"]<=self.G[i] and 0<=v["binary"]<=100000*(self.n-1)
            lo,hi=self.value(self.Q,self.G,i)
            assert max(abs(F(v["score"])-lo),abs(F(v["score"])-hi))<=F(51,10**26)
        assert Counter(x[2]for x in row["order"])==Counter(
            {k:sum(v["roles"].values())for k,v in row["readings"].items()})
        TALLY["integer_readings"]+=len(self.items)

    def value(self,q,g,j):
        return tuple(F(100*(q+g[j])*x,S*(q+100000*(self.n-1)))for x in self.exp[j])

    def difference(self,q,g,i,j):
        a,b=self.value(q,g,i)
        u,v=self.value(q,g,j)
        if self.compare(q,g,i,j)==0:
            return F(0),F(0)
        assert a>v
        return a-v,b-u

    def compare(self,q,g,i,j):
        if (self.D[i]==self.D[j] and g[i]==g[j]) or q+g[i]==q+g[j]==0:
            return 0
        if (q+g[i])*self.exp[i][0] > (q+g[j])*self.exp[j][1]:
            return 1
        assert (q+g[j])*self.exp[j][0]>(q+g[i])*self.exp[i][1]
        return -1

    @staticmethod
    def loss(test,reported):
        a,b=map(F,reported)
        assert a<=test[0]<=test[1]<=b and b-a<=F(2,10**21)

    def price(self,i,j,g,cert,mode):
        # Test row i as a baseline against row j.
        if mode=="fixed":
            u,v=cert["s"]
            assert min(u,v)>0
            return (g[i]-g[j])*v>=u*(self.D[i]-self.D[j])
        a,b,c=cert["uv"]
        assert min(a,b,c)>0
        return (g[i]-g[j])*c>=a*(self.C[i]-self.C[j])+b*(self.R[i]-self.R[j])

    def proof(self,g,ids,i,c,mode):
        assert i in ids
        if "excluded" in c:
            terms=c["excluded"]
            assert all(k in ids and k!=i and t>0 for k,t in terms)
            def slack(v):
                return sum(t*(v[k]-v[i])for k,t in terms)
            check=[slack(g)]
            if mode=="fixed":
                check.append(-slack(self.D))
            else:
                check.extend((-slack(self.C),-slack(self.R)))
            assert min(check)>=0 and max(check)>0
            TALLY["exclusions"]+=1
        else:
            assert all(self.price(i,j,g,c,mode)for j in ids)
            TALLY["positive_prices"]+=1

    def certificates(self,g,ids,cs):
        for tag,row in cs.items():
            for mode,c in row.items():
                self.proof(g,ids,int(tag),c,mode)

    def supported(self,q,g,ids,selected,mode,cert):
        assert "excluded" not in cert[str(selected)][mode]
        for i in ids:
            if self.compare(q,g,i,selected)>0:
                assert "excluded" in cert[str(i)][mode]
        TALLY["maximum_supported"]+=1

    def check_top(self,q,g,ids,choices,cs):
        i,s,t=choices
        assert i in ids and all(self.compare(q,g,i,j)>=0 for j in ids)
        self.supported(q,g,ids,s,"fixed",cs)
        self.supported(q,g,ids,t,"full",cs)
        assert self.compare(q,g,t,s)>=0

    def actual(self,g,ids,out,cert):
        q=self.Q
        w=out["top"][0]
        assert out["champions"]==[j for j in ids if self.compare(q,g,j,w)==0]
        self.check_top(q,g,ids,out["top"],cert)
        for k,mode in enumerate(("fixed","full"),1):
            hits=[i for i in out["champions"] if "excluded" not in cert[str(i)][mode]]
            assert out["hit"][mode]==hits
            self.loss(self.difference(q,g,w,out["top"][k]),out[mode+"_loss"])
        if out["tangent"] is not None:
            def tangent(i):
                return g[i]*(500000*self.B)-(g[w]+q)*self.D[i]
            high=max(map(tangent,ids))
            assert out["tangent"]==any(tangent(i)==high for i in out["champions"])
            if not out["tangent"]:
                t=out["tangent_choice"]
                assert t in ids and tangent(t)==high
                assert all(self.compare(q,g,t,i)>=0 for i in ids if tangent(i)==high)
                self.loss(self.difference(q,g,w,t),out["tangent_loss"])
        TALLY["actual"]+=1

    def sweep(self,g,ids,out,cert):
        runs=out["runs"]
        assert runs[0][0]==0 and runs[-1][1]==100000
        for m,(a,b,pick) in enumerate(runs):
            assert a<=b and (m==0 or a==runs[m-1][1]+1)
            for j in {a,b}:
                self.check_top(j*self.n,g,ids,pick,cert)
        for k,mode in enumerate(("fixed","full"),1):
            losses={}
            hits=0
            for a,b,pick in runs:
                i,j=pick[0],pick[k]
                for v in {a,b}:
                    losses[v]=self.difference(v*self.n,g,i,j)
                if losses[a][0]>0 and losses[b][0]>0:
                    hits+=b-a+1
                elif losses[a][0]>0 or losses[b][0]>0:
                    # An affine difference can vanish at only one end.
                    hits+=b-a
            assert hits==out[mode]["missed_settings"]
            peak=tuple(max(v[z]for v in losses.values())for z in range(2))
            self.loss(peak,out[mode]["peak"])
            if hits:
                at=out[mode]["at"]
                assert losses[at][0]>=max(v[1]for j,v in losses.items()if j!=at)
            else:
                assert out[mode]["at"] is None
        TALLY["uniform_sweeps"]+=1

    def measured(self,out):
        for name,sub in CASES.items():
            ids=[i for i,v in enumerate(self.items)if sub is None or sub.intersection(v["roles"])]
            if not ids:
                assert name not in out["groups"]
                continue
            o=out["groups"][name]
            g=[x[name]for x in self.items]if name in ("clipped","binary") else self.G
            assert len(ids)==o["n"]
            self.certificates(g,ids,o["cert"])
            self.actual(g,ids,o["actual"],o["cert"])
            if "sweep" in o:
                self.sweep(g,ids,o["sweep"],o["cert"])
        for role,tests in out["prefixes"].items():
            original=[x for x in self.doc["order"] if x[0]==role]
            original.sort(key=lambda x:x[3]if role=="REC"else datetime.fromisoformat(x[3]))
            visited=set()
            seq=iter(tests)
            for m,(_,_,h,_) in enumerate(original,1):
                i=self.identifiers[h]
                if i in visited:
                    continue
                visited.add(i)
                if len(visited)<3:
                    continue
                record=next(seq)
                assert record["step"]==m and record["choices"]==len(visited)
                self.certificates(self.G,visited,record["cert"])
                self.actual(self.G,sorted(visited),record["result"],record["cert"])
            assert next(seq,None) is None

    def optimistic(self,target,maxgain,cap):
        # Bound every possible row strictly below the stated target score.
        # A row reaching the threshold exactly is not allowed in the low group.
        q=self.Q
        hi=(q+maxgain)*self.exp[target][1]
        out={}
        for i in self.all:
            if self.D[i]==self.D[target]:
                limit=maxgain-1
            else:
                limit=(hi-1)//self.exp[i][0]-q
            if self.G[i]<=limit:
                out[i]=min(limit,self.G[i]+self.items[i]["spare"][cap])
        return out

    def impossible(self,upper,cap,mode,t,g):
        opts=self.optimistic(t,g,cap)
        high=upper["high"]
        assert high not in opts
        opts[high]=self.G[high]
        self.proof(opts,list(opts),high,upper["price"],mode)
        TALLY["sharp_upper"]+=1

    def modified(self,changes,w,cap):
        g=self.G.copy()
        for k,delta in changes.items():
            j=int(k)
            assert j!=w and 0<delta<=self.items[j]["spare"][cap]
            g[j]+=delta
        assert all(self.compare(self.Q,g,w,i)>=0 for i in self.all)
        return g

    def check_limits(self,out):
        w=out["winner"]
        assert all(self.compare(self.Q,self.G,w,j)>=0 for j in self.all)
        for key in ("one-full","one-fixed","many-full","many-fixed"):
            cap=int(key.startswith("many"))
            mode=key.split("-")[1]
            z=out[key]
            if "zero" in z:
                self.impossible(z["zero"],cap,mode,w,self.G[w])
                continue
            g=self.modified(z["changes"],w,cap)
            for k,c in z["proofs"].items():
                self.proof(g,self.all,int(k),c,mode)
            pick=z["visible"]
            self.supported(self.Q,g,self.all,pick,mode,{k:{mode:c}for k,c in z["proofs"].items()})
            self.loss(self.difference(self.Q,g,w,pick),z["loss"])
            self.impossible(z["strict_block"],cap,mode,pick,g[pick])
            TALLY["sharp_positive"]+=1

    def check_raises(self,o):
        if "skipped" in o:
            assert len(self.G)==1 or len(set(x["score"]for x in self.items))<len(self.G)
            return
        w=o["winner"]
        q=self.Q
        ordered=sorted(self.all,key=lambda i:-F(self.items[i]["score"]))
        assert [w,o["rival"]]==ordered[:2]
        assert len(o["stays"])+len(o["hits"])==36
        for key,z in {**o["stays"],**o["hits"]}.items():
            mode,e,limit=key.split("-")
            ids=ordered if limit=="all" else ordered[:int(limit)+1]
            cap=int(mode=="many")
            a,b=self.value(q,self.G,w)
            floor=(a-F(1,10**int(e)))*(q+100000*(self.n-1))*S/100
            ceil=(b-F(1,10**int(e)))*(q+100000*(self.n-1))*S/100
            allowed={}
            for i in ids:
                low=floor//self.exp[i][1]-q
                high=ceil//self.exp[i][0]-q
                assert low==high
                allowed[i]=self.G[i]+min(self.items[i]["spare"][cap],max(0,low-self.G[i]))
            if key in o["stays"]:
                self.proof(allowed,ids,w,z,"full")
            else:
                g=self.modified(z["changes"],w,cap)
                assert len(z["changes"])<=3
                assert all(g[int(j)]==allowed[int(j)]for j in z["changes"])
                self.proof(g,ids,w,z["proof"],"full")
                self.certificates(g,self.all,z["certificates"])
                self.actual(g,self.all,z["actual"],z["certificates"])
                assert z["actual"]["champions"]==[w] and not z["actual"]["hit"]["full"]
            TALLY["grid_tests"]+=1


if __name__=="__main__":
    if not __debug__:
        raise RuntimeError("Keep verification assertions enabled")
    graphs=load("bills.json.gz")["graphs"]
    measured=load("measurements.json.gz")
    limits=load("limits.json.gz")
    raises=load("raises.json.gz")
    assert graphs.keys()==measured.keys()==limits.keys()==raises.keys()
    for name,row in graphs.items():
        g=Check(row)
        g.measured(measured[name])
        g.check_limits(limits[name])
        g.check_raises(raises[name])
    print(len(graphs),"input menus",dict(TALLY))
