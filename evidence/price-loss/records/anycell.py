"""Exact finite sensitivity to changing one arbitrary off-diagonal gain cell."""
from collections import Counter
from fractions import Fraction as F
from itertools import pairwise
import json
from sample import sha,encoded
from measure import writefile
from verify import Check,load,S
from prices import full_price


def mask_rows(mask):
    while mask:
        bit=mask&-mask
        yield bit.bit_length()-1
        mask-=bit


class Reading:
    def __init__(self,row):
        self.check=a=Check(row)
        self.name=row["name"]
        self.S=a.exp
        self.H=[a.Q+x for x in a.G]
        self.A=a.all
        self.G=a.G
        self.D=a.D
        self.C=a.C
        self.R=a.R
        self.moved=[0]*len(self.A)
        self.L=[x[0] for x in self.S]
        self.U=[x[1] for x in self.S]
        self.base=[x*t for x,t in zip(self.H,self.L)]
        self.rank=sorted(self.A,key=self.base.__getitem__,reverse=True)
        self.winner=self.rank[0]
        self.same=len(set(a.D))!=len(a.D)
        if self.same:
            assert self.name=="open500-exact-constant" and len(set(a.D))==1
        else:
            assert all(a.compare(a.Q,a.G,i,j)==1 for i,j in pairwise(self.rank))
        self.original=self.fixed(self.winner,0)
        assert "s" in self.original

    def set(self,letters):
        self.ids=list(mask_rows(int(letters,16)))
        self.moved=[0]*len(self.A)
        for j in self.ids:
            self.moved[j]=1
        self.out=next((j for j in self.rank if not self.moved[j]),None)

    def top(self,d):
        # Fixed rows have a single known best. Check every changed row with
        # rational intervals, allowing no accidental tie by finite precision.
        j=self.out
        best=self.base[j] if j is not None else -1
        under=-1
        H,L,U=self.H,self.L,self.U
        for i in self.ids:
            v=H[i]+d
            assert v>0
            x=v*L[i]
            if x>best:
                if j is not None:
                    under=max(under,(H[j]+d*self.moved[j])*U[j])
                best,j=x,i
            else:
                under=max(under,v*U[i])
        assert best>under
        return j

    def ranges(self,lo,hi):
        def walk(x,a,y,b):
            if a==b:
                yield x,y,a
                return
            s=a
            den=self.moved[b]*self.L[b]-self.moved[a]*self.L[a]
            assert den>0
            mid=(self.base[a]-self.base[b])//den
            assert x<=mid<y
            left=self.top(mid) if mid!=x else a
            right=self.top(mid+1) if mid+1!=y else b
            yield from walk(x,a,mid,left)
            yield from walk(mid+1,right,y,b)
        sections=[]
        for x,y,i in walk(lo,self.top(lo),hi,self.top(hi)):
            if sections and sections[-1][2]==i:
                assert sections[-1][1]==x-1
                sections[-1][1]=y
            else:
                sections.append([x,y,i])
        return sections

    def fixed(self,w,d):
        # Positive rational scalar s multiplying D. At least two distinct D
        # when this computation is needed.
        M=self.moved
        h=self.G[w]+d*M[w]
        t=self.D[w]
        a,b,i=0,1,None
        c,e,j=0,0,None
        if w==self.winner and hasattr(self,"initial"):
            a,b,i,c,e,j=self.initial
            if M[w]:
                if d>=0:
                    return self.original
                which=self.A
            else:
                if d<=0:
                    return self.original
                which=self.ids
        else:
            which=self.A
        for v in which:
            det=self.D[v]-t
            g=self.G[v]+d*M[v]-h
            if det>0:
                if g*b>a*det:
                    a,b,i=g,det,v
            elif det<0:
                if j is None or -g*e<-c*det:
                    c,e,j=-g,-det,v
            elif g>0:
                return dict(excluded=[[v,1]])
        if w==self.winner and d==0:
            self.initial=a,b,i,c,e,j
        if j is None:
            return dict(s=[a+b,b])
        if c<=0:
            return dict(excluded=[[j,1]])
        if a*e>c*b:
            assert i is not None
            return dict(excluded=[[i,e],[j,b]])
        return dict(s=[a*e+c*b,2*b*e])

    def price(self,w,d,mode,first=None):
        f=self.fixed(w,d) if first is None else first
        if mode=="fixed":
            return f
        if "s" in f:
            a,b=f["s"]
            return dict(uv=[500000*a,self.check.B*a,b])
        # Restrict the combinations to rows actually needed for the proof.
        # All positive answers are tested against every current row.
        v={j for j,_ in f["excluded"]}
        h=self.G[w]+d*self.moved[w]
        def line(i):
            return (i,self.C[i]-self.C[w],self.R[i]-self.R[w],self.G[i]+d*self.moved[i]-h)
        while True:
            cert=full_price([line(j)for j in sorted(v)])
            if "excluded" in cert:
                return cert
            u,r,q=cert["uv"]
            threshold=h*q-self.C[w]*u-self.R[w]*r
            gap,j=max(((self.G[i]+d*self.moved[i])*q-self.C[i]*u-self.R[i]*r,i) for i in self.A)
            if gap<=threshold:
                return cert
            assert j not in v
            v.add(j)

    def validate(self,w,d,cert,mode):
        g=[h+d*a for h,a in zip(self.G,self.moved)]
        self.check.proof(g,self.A,w,cert,mode)

    def probes(self,table):
        if self.same:
            return {}
        out={}
        for s,edges in table.items():
            self.set(s)
            lo=-max(x[1]for x in edges)
            hi=100000-min(x[1]for x in edges)
            report=[]
            for x,y,w in self.ranges(lo,hi):
                d=x if self.moved[w] else y
                cert=self.fixed(w,d)
                if "s" in cert:
                    continue
                self.validate(w,d,cert,"fixed")
                z=self.price(w,d,"full",cert)
                self.validate(w,d,z,"full")
                report.append(dict(x=x,y=y,w=w,d=d,fixed=cert,full=z))
            if report:
                out[s]=dict(edges=edges,adverse=report)
        return out


def scan(cells):
    menus=load("bills.json.gz")["graphs"]
    raw=encoded(cells)
    assert cells.keys()==menus.keys()
    patches=load("patches.json.gz")
    info={}
    for name,row in menus.items():
        groups=cells[name]
        key=[]
        for s,edges in sorted(groups.items(),key=lambda p:int(p[0],16)):
            p,w=min(edges,key=lambda x:(x[1],x[0]))
            q,v=min(edges,key=lambda x:(-x[1],x[0]))
            key.append([s,len(edges),p,w,q,v])
        assert sha(encoded(key))==patches[name]["edge_sha"]
        critical=Reading(row).probes(groups)
        active=sum("excluded" in z["full"] for d in critical.values()for z in d["adverse"])
        info[name]=dict(total=sum(map(len,groups.values())),classes=len(groups),candidates=critical)
        if critical:
            print(name,len(critical),active,flush=True)
    payload=dict(graphs=info,cell_sha=sha(raw))
    writefile("anycell.json.gz",encoded(payload))


def hidden(a,entry,mode):
    x,y,w=entry["x"],entry["y"],entry["w"]
    start=entry["d"]
    assert start==(x if a.moved[w] else y) and "excluded" in entry[mode]
    # Move towards easier inequalities until they become jointly feasible.
    stop=y+1 if a.moved[w] else x-1
    last=start
    while abs(stop-last)>1:
        t=(stop+last)//2
        if "excluded" in a.price(w,t,mode):
            last=t
        else:
            stop=t
    cert=a.price(w,last,mode)
    assert "excluded" in cert
    a.validate(w,last,cert,mode)
    adjacent=None
    if x<=stop<=y:
        adjacent=a.price(w,stop,mode)
        assert "excluded" not in adjacent
        a.validate(w,stop,adjacent,mode)
    return dict(first=min(start,last),last=max(start,last),exclusion=cert,adjacent=adjacent)


def gap_record(a,w,mode,lo,hi):
    # Partition only the hidden integer interval. A demonstrably visible
    # competitor throughout a piece gives a linear upper bound on the loss.
    q=a.check.Q
    scale=F(100,S*(q+100000*(a.check.n-1)))
    known={}
    def result(d):
        if d in known:
            return known[d]
        h=[x+d*m for x,m in zip(a.H,a.moved)]
        top=sorted(a.A,key=lambda i:-h[i]*a.L[i])
        assert top[0]==w and h[w]*a.L[w]>max(h[j]*a.U[j]for j in top[1:])
        proof={}
        for i in top:
            proof[i]=a.price(i,d,mode)
            if "excluded" in proof[i]:
                continue
            assert i!=w
            assert all(j==i or j in proof or h[i]*a.L[i]>h[j]*a.U[j]for j in a.A)
            lower=h[w]*a.L[w]-h[i]*a.U[i]
            upper=h[w]*a.U[w]-h[i]*a.L[i]
            assert lower>0
            known[d]=dict(visible=i,low=lower,up=upper,proof=proof)
            return known[d]
        raise AssertionError("no visible row")
    bound=[]
    def visit(l,r):
        a0=result(l)
        a1=result(r)
        j=a0["visible"]
        if j==a1["visible"]:
            witness=(a0 if a.moved[j] else a1)["proof"][j]
            bound.append([l,r,j,witness])
            return
        mid=(l+r)//2
        visit(l,mid)
        visit(mid+1,r)
    visit(lo,hi)
    at=max(known,key=lambda k:known[k]["low"])
    best=known[at]
    tied=lambda v:(known[v]["visible"]==best["visible"] and not a.moved[w] and not a.moved[best["visible"]])
    assert all(v==at or tied(v) or known[v]["up"]<=best["low"]for v in known), (a.name,w,mode,lo,hi)
    from measure import interval
    return dict(delta=at,visible=best["visible"],proof=best["proof"],pieces=bound,
                gap=interval([best["low"]*scale,best["up"]*scale]))


def inspect(a,table):
    result={}
    for s,hit in table.items():
        a.set(s)
        out=[]
        for v in hit["adverse"]:
            x,y,w=v["x"],v["y"],v["w"]
            assert a.top(x)==w==a.top(y)
            status=dict(w=w,x=x,y=y)
            for mode in ("fixed","full"):
                if "excluded" not in v[mode]:
                    a.validate(w,v["d"],v[mode],mode)
                    continue
                item=hidden(a,v,mode)
                item.update(gap_record(a,w,mode,item["first"],item["last"]))
                status[mode]=item
            out.append(status)
        result[s]=out
    return result


def report(graphs,archive,answers):
    overview={}
    for mode in ("fixed","full"):
        stats=Counter()
        by_graph={}
        total_cells=0
        listings=[]
        for n,entry in archive["graphs"].items():
            a=graphs[n]
            total_cells+=a["n"]*(a["n"]-1)
            stats["used_cells"]+=entry["total"]
            stats["classes"]+=entry["classes"]
            if not answers[n]:
                continue
            native=not any(a["diagonal"])
            scan=Reading(a)
            local=Counter()
            levels=set()
            changed=set()
            finding=[]
            for key,periods in answers[n].items():
                edges=entry["candidates"][key]["edges"]
                scan.set(key)
                for p in periods:
                    if mode not in p:
                        continue
                    d=p[mode]
                    first,last=d["first"],d["last"]
                    assert not first<=0<=last
                    side="up" if first>0 else "down"
                    w=p["w"]
                    group="new" if w!=scan.winner else "old_shifted" if scan.moved[w] else "old_untouched"
                    local["intervals"]+=1
                    local["pieces"]+=len(d["pieces"])
                    for position,old in edges:
                        u,v=max(first,-old),min(last,100000-old)
                        if u>v:
                            continue
                        count=v-u+1
                        local[side]+=count
                        local[group]+=count
                        local["alternatives"]+=count
                        levels.add(key)
                        changed.add(position)
                    slot,old=next((r,v)for r,v in edges if 0<=v+d["delta"]<=100000)
                    before,after=divmod(slot,a["n"])
                    finding.append(dict(graph=n,winner=w,unchanged_winner=scan.winner,
                                        x=before+1,y=after+1,old=old,new=old+d["delta"],visible=d["visible"],
                                        users=len(scan.ids),side=side,group=group,native=native,gap=d["gap"]))
            if not finding:
                continue
            local["cells"]=len(changed)
            local["affected_classes"]=len(levels)
            stats.update(local)
            stats["positive_graphs"]+=1
            if native:
                stats["native_graphs"]+=1
                stats["native_alternatives"]+=local["alternatives"]
            listings.extend(finding)
            by_graph[n]=dict(counts=local,best=max(finding,key=lambda z:F(z["gap"][0])))
        stats["all_slots"]=total_cells
        tops={s:max((z for z in listings if s in ("all",z["side"],z["group"]) or (s=="native" and z["native"])),
                    key=lambda z:F(z["gap"][0]),default=None)
              for s in ("all","up","down","new","old_shifted","old_untouched","native")}
        overview[mode]=dict(total=stats,by_graph=by_graph,best=tops)
    return overview


def run():
    graphs=load("bills.json.gz")["graphs"]
    archive=load("anycell.json.gz")
    answers={n:inspect(Reading(graphs[n]),v["candidates"])for n,v in archive["graphs"].items()}
    info=report(graphs,archive,answers)
    writefile("periods.json.gz",encoded(answers))
    writefile("anycell-summary.json",(json.dumps(info,indent=2,sort_keys=True)+"\n").encode())
    for mode,row in info.items():
        print(mode,dict(row["total"]),row["best"]["all"])


if __name__=="__main__":
    run()
