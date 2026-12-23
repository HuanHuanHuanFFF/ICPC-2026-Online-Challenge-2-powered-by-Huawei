"""Independent replay. Reads data only, imports no other files from the project."""
from collections import Counter
from decimal import Decimal as D, getcontext
from itertools import combinations, product
from pathlib import Path
import gzip
import hashlib
import json
import re

HERE = Path(__file__).resolve().parent
getcontext().prec = 75
counts = Counter()


def load(file):
    return json.loads((HERE / file).read_bytes())


def digest(data):
    return hashlib.sha256(data).hexdigest()


def effect(u, v):
    if u == v:
        return 0
    assert abs(u-v) > D("1e-50")
    return 1 if u > v else -1


def points(x, denominator, c, budget, r):
    return D(100)*x/denominator * (-D(c)/budget-D(r)/500000).exp()


class Direct:
    def __init__(self, file, meta, history=False):
        raw = gzip.decompress(file.read_bytes())
        assert digest(raw) == meta["input_sha256"]
        parts = re.split(rb"([ \r\t\n]+)", raw)
        assert parts[0] and not parts[-1]
        pos = 0

        def next_number(lo, hi, real=False, zero=False):
            nonlocal pos
            value = parts[pos]
            pos += 2
            if real:
                assert re.fullmatch(rb"[0-9]{1,3}(?:\.[0-9]{1,3})?", value)
                x = D(value.decode())
            else:
                assert value.isdigit()
                x = int(value)
            assert lo <= x <= hi
            if zero and x:
                assert history
                parts[pos-2] = b"0"
            return int(1000*x) if real else x

        self.n = n = next_number(2, 500)
        self.l = next_number(1,200000)
        self.b = next_number(1,10**15)
        self.qi,self.o,self.p,self.q = map(list,zip(*[
            (next_number(0,100,True), next_number(0,50000), next_number(1,10000),
             next_number(1,10000)) for _ in range(n)]))
        mat = []
        for cap in (100,1):
            value = [[next_number(0,cap,True,i==j) for j in range(n)] for i in range(n)]
            cnt = sum(v[i] != 0 for i,v in enumerate(value))
            if history:
                assert cnt == meta["corrected_diagonals"][len(mat)]
                counts["changed_diagonals"] += cnt
            for i,v in enumerate(value):
                v[i] = 0
            mat.append(value)
        self.s, self.r = mat
        self.edges = [(next_number(1,n)-1,next_number(1,n)-1)
                      for _ in range(next_number(0,5000))]
        assert len(self.edges) == len(set(self.edges)) and all(i != j for i,j in self.edges)
        self.window = [(next_number(1,n),next_number(1,n)) for _ in range(n)]
        assert all(l <= r for l,r in self.window)
        assert pos == len(parts)-1
        if history:
            assert digest(b"".join(parts)) == meta["normalized_sha256"]
        self.u = sum(self.qi) + 100000*(n-1)

    def cost(self, word, o, p):
        c, l = 0, self.l
        for i in word:
            c += p[i]*l + o[i]*self.q[i]
            l += o[i]
        return c

    def read(self, w):
        assert sorted(w) == list(range(self.n))
        rank = {x:j for j,x in enumerate(w,1)}
        valid = all(rank[i] < rank[j] for i,j in self.edges)
        valid &= all(l <= rank[i] <= r for i,(l,r) in enumerate(self.window))
        c = self.cost(w,self.o,self.p)
        valid &= c <= self.b
        x, risk = sum(self.qi), 0
        for i,j in zip(w,w[1:]):
            x += self.s[i][j]
            risk += self.r[i][j]
        s = points(x,self.u,c,self.b,risk) if valid else D(0)
        return dict(C=c, X=x, R=risk, valid=valid, score10=f"{s:.10f}")


def bounds(g, k, vary):
    boxes = []
    for base, lo, hi, ids in zip([g.o,g.p],[0,1],[50000,10000],vary):
        active = set(range(g.n)) if ids=="all" else {i-1 for i in ids}
        boxes.append([(max(lo,v-k),min(hi,v+k)) if i in active else (v,v)
                      for i,v in enumerate(base)])
    return boxes


class Check:
    def __init__(self, g, a, b):
        self.g, self.a, self.b = g,a,b
        self.A, self.B = g.read(a),g.read(b)
        assert self.A["valid"] and self.B["valid"]
        self.nom = [self.A["C"], self.B["C"]]
        assert self.compare(*self.nom) == 1
        ra, rb = ({x:i for i,x in enumerate(w)} for w in (a,b))
        self.pos, self.neg = [], []
        for i in range(g.n):
            self.pos.append([j for j in range(g.n) if ra[j]>ra[i] and rb[j]<rb[i]])
            self.neg.append([j for j in range(g.n) if ra[j]<ra[i] and rb[j]>rb[i]])
        self.dir = [[sum(v[j] for j in hi)-sum(v[j] for j in lo)
                     for hi,lo in zip(plus,minus)]
                    for v,plus,minus in [(g.p,self.pos,self.neg),(g.o,self.neg,self.pos)]]
        self.da, self.db = (set(zip(w,w[1:])) for w in (a,b))
        self.signature = (self.dir, self.da-self.db, self.db-self.da, self.A, self.B)

    def compare(self, ca, cb):
        u = points(self.A["X"], self.g.u, ca,self.g.b,self.A["R"])
        v = points(self.B["X"], self.g.u, cb,self.g.b,self.B["R"])
        return effect(u,v)

    def quality(self, mode, k, costs=None):
        g = self.g
        ddq = k if mode in ("same","split") else 0
        dds = 0 if mode=="R" else k
        ddr = 0 if mode=="S" else k
        scores = []
        # Deliberately allow Q and shared S to take opposite corners.
        for qdir,sdir in product((-1,1),repeat=2):
            values = []
            for mult,edges,c in zip((-1,1),(self.da,self.db),self.nom if costs is None else costs):
                h = mult if mode=="split" else qdir
                x = sum(min(max(0,q+h*ddq),100000) for q in g.qi)
                u = x + (g.n-1)*100000
                r = 0
                for i,j in edges:
                    common = (i,j) in self.da and (i,j) in self.db and mode!="split"
                    x += min(max(g.s[i][j]+(sdir if common else mult)*dds,0),100000)
                    r += g.r[i][j] if common else min(max(g.r[i][j]-mult*ddr,0),1000)
                values.append(points(x,u,c,g.b,r))
            scores.append(effect(*values))
        return min(scores)

    def check_quality(self, item):
        assert len(self.da-self.db) == item["exclusive_per_word"]
        assert len(self.da & self.db) == item["shared"]
        for mode,res in item["quality"].items():
            r = res["strict"]
            grid = [r-1,r] if r else [1000 if mode=="R" else 100000]
            assert [v["k"] for v in res["checks"]] == grid
            for i,k in enumerate(grid):
                s = self.quality(mode,k)
                assert s == res["checks"][i]["sign"]
                assert (s < 0) == (k == r)
            counts["quality_radii"] += 1
        r = item["budget_unsafe"]
        for k in ([r-1,r] if r else [50000]):
            u = [[v[1] for v in box] for box in bounds(self.g,k,("all","all"))]
            assert (max(self.costs(*u)) > self.g.b) == (k == r)

    def costs(self,o,p):
        return [self.g.cost(w,o,p) for w in (self.a,self.b)]

    def max_small(self, boxes):
        # Fix O, then T_A(i)-T_B(i) determines the preferred p endpoint.
        best = -10**20
        for o in product(*(tuple(set(t)) for t in boxes[0])):
            t = [0]*len(o)
            for w,sign in ((self.a,1),(self.b,-1)):
                l = 0
                for i in w:
                    t[i] += sign*l
                    l += o[i]
            best = max(best, sum(c*v[int(c>0)] for c,v in zip(t,boxes[1])))
        return best

    def max_large(self, boxes, vals, k, predicted):
        # A proposed corner is a proof only if each coordinate is justified.
        g = self.g
        left = [[i for i,(u,v) in enumerate(box) if u<v] for box in boxes]
        if all(self.dir[d][i]==0 for d in (0,1) for i in left[d]):
            cols = set(left[1])
            cnt = sum(len(cols.intersection(self.pos[i]+self.neg[i])) for i in left[0])
            assert predicted == self.nom[0]-self.nom[1] + k*k*cnt
            return
        while left[0] or left[1]:
            changed = 0
            for d in (1,0):
                extra = boxes[1-d]
                pos,neg = (self.pos,self.neg) if d==0 else (self.neg,self.pos)
                for i in left[d][:]:
                    low = sum(extra[j][0] for j in pos[i])-sum(extra[j][1] for j in neg[i])
                    high = sum(extra[j][1] for j in pos[i])-sum(extra[j][0] for j in neg[i])
                    v = vals[d][i]
                    if (low < 0 and v != boxes[d][i][0]) or (high > 0 and v != boxes[d][i][1]):
                        continue
                    left[d].remove(i)
                    boxes[d][i] = (v,v)
                    changed += 1
            assert changed > 0, (g.n,k,list(map(len,left)))

    def certify(self, row, vary=("all","all")):
        assert row["exact"]
        g,k = self.g,row["k"]
        boxes = bounds(g,k,vary)
        vals = []
        tangent = self.nom[0]-self.nom[1]
        for signs,box,old,grad in zip(row["directions"],boxes,[g.o,g.p],self.dir):
            assert len(signs) == g.n
            vals.append([{"-":l,"+":h,"0":v}[s] for s,(l,h),v in zip(signs,box,old)])
            tangent += sum(max((l-v)*c,(h-v)*c) for (l,h),v,c in zip(box,old,grad))
        assert tangent == row["tangent"] and self.compare(tangent,0) == row["tangent_sign"]
        ca,cb = self.costs(*vals)
        assert [ca,cb] == row["C"] and (max(ca,cb)<=g.b) == row["witness_safe"]
        assert ca-cb == row["maximum"] == tangent+row["mixed_error"]
        assert self.compare(ca,cb) == row["algebraic_sign"]
        high = self.costs(*[[v[1] for v in box] for box in boxes])
        assert high == row["ceiling"] and (max(high)<=g.b) == row["box_safe"]
        if g.n <= 14:
            assert ca-cb == self.max_small(boxes)
        else:
            self.max_large(boxes,vals,k,ca-cb)
        counts["box_extrema"] += 1

    def price_bound(self, cert):
        # For fixed p, recover the affine slopes from one-sided evaluations.
        ob,pb = bounds(self.g,cert["k"],("all","all"))
        o = [a for a,b in ob]
        high,ok = -10**30,0
        for p in product(*(range(a,b+1) for a,b in pb)):
            a,b = self.costs(o,p)
            if max(a,b)>self.g.b:
                continue
            ok += 1
            upper = a-b
            for i,(l,h) in enumerate(ob):
                o[i] = h
                ca,cb = self.costs(o,p)
                o[i] = l
                upper += max(0,(ca-cb)-(a-b))
            high = max(high,min(self.g.b-b,upper))
        assert high == cert["upper"] and ok == cert["possible_prices"]

    def check_radius(self, row):
        r = row["strict"]
        linear = row["linear_radius"]
        for k in ([linear-1,linear] if linear else [50000]):
            boxes = bounds(self.g,k,("all","all"))
            t = self.nom[0]-self.nom[1]
            for d,base in enumerate([self.g.o,self.g.p]):
                for (l,h),v,c in zip(boxes[d],base,self.dir[d]):
                    t += max((l-v)*c,(h-v)*c)
            assert (self.compare(t,0)<0) == (k==linear)
        counts["linear_disagreement_algebraic"] += int(linear!=row["algebraic"])
        counts["linear_disagreement_legal"] += int(linear!=r)
        inv = sum(map(len,self.pos))
        assert inv == row["inversions"]
        if r is None:
            assert self.compare(500000000*inv,0) >= 0
            counts["fee_unflippable"] += 1
            return
        self.certify(row["before"])
        self.certify(row["hit"])
        assert row["before"]["k"]+1 == row["hit"]["k"] == row["algebraic"] <= r
        assert row["before"]["algebraic_sign"]>=0>row["hit"]["algebraic_sign"]
        if row["hit"]["witness_safe"]:
            assert r==row["algebraic"]
        else:
            pt = row["witness"]
            for v, box in zip([pt["O"],pt["p"]],bounds(self.g,r,("all","all"))):
                assert len(v)==self.g.n and all(l<=x<=h for x,(l,h) in zip(v,box))
            a,b = self.costs(pt["O"],pt["p"])
            assert [a,b]==pt["C"] and max(a,b)<=self.g.b and self.compare(a,b)<0
        if row["algebraic"] < r:
            cert = row["budget_certificate"]
            assert cert["k"]==r-1 and self.compare(cert["upper"],0)>=0
            if "support" in cert:
                ob,pb = bounds(self.g,r-1,("all","all"))
                best = -10**30
                for p in product(*pb):
                    for o in product(*ob):
                        a,b = self.costs(o,p)
                        best = max(best,6*a-11*b)
                assert best==cert["support"] and (5*self.g.b+best)//11==cert["upper"]
            else:
                self.price_bound(cert)
            counts["budget_delays"] += 1
        counts["fee_strict"] += 1

    def check_joint(self, row, quality):
        cert = row["joint"]
        r = cert["strict"]
        if cert["reuse_fee"]:
            assert row["strict"]==r
            upper = (row["budget_certificate"]["upper"] if "budget_certificate" in row
                     else row["before"]["maximum"])
            hit = row.get("witness",row["hit"])["C"]
        else:
            self.certify(cert["before"])
            self.certify(cert["hit"])
            assert cert["before"]["k"]==r-1 and cert["hit"]["k"]==r
            upper = cert["before"]["maximum"]
            hit = cert["hit"]["C"]
        assert self.quality("same",r-1,[upper,0])>=0
        assert max(hit)<=self.g.b and self.quality("same",r,hit)<0
        signs = [int(len(p)>len(n))-int(len(n)>len(p)) for p,n in zip(self.pos,self.neg)]
        same = sum(signs[i]==signs[j] for i,neighbors in enumerate(self.pos) for j in neighbors)
        assert same==row["same_direction_inversions"]
        counts["without_same_direction_inversions"] += int(same==0)
        counts["joint_strict"] += 1
        counts["joint_below_both"] += int(r<min(quality,row["strict"] or quality))


def history():
    radii = load("radii.json")
    history_data = load("history.json")
    inputs = HERE.parent/"controlled-reconnection/landing-mechanisms/helm/evidence"
    assert set(radii) == set(history_data)
    assert {p.relative_to(HERE.parent).as_posix() for p in inputs.rglob("case.in.gz")} == {
        z["source"][0] for z in history_data.values()}
    for h,z in history_data.items():
        path = HERE.parent/z["source"][0]
        g = Direct(path,dict(input_sha256=h,**z),True)
        assert (z["budget"], z["n"]) == (g.b,g.n)
        words = {}
        assert sorted(z["files"]) == sorted(f.name for f in path.parent.glob("*.out"))
        for file,v in z["files"].items():
            raw = (path.parent/file).read_bytes()
            assert digest(raw)==v["sha256"]
            assert all(re.fullmatch(rb"[0-9]{1,10}",w) for w in raw.split())
            word = tuple(int(x)-1 for x in raw.split())
            assert words.setdefault(v["label"],word) == word
            assert g.read(word) == z["distinct"][v["label"]]
            counts["history_files"] += 1
        assert len(words)==len(set(words.values()))
        valid = [key for key,w in words.items() if g.read(w)["valid"]]
        assert len(valid)>=1  # A legal order also certifies acyclicity and existence.
        counts["history_graphs"] += 1
        counts["history_distinct"] += len(words)
        counts["history_legal"] += len(valid)
        observed = [frozenset((row["A"],row["B"])) for row in z["pairs"]]
        assert set(observed) == set(map(frozenset,combinations(valid,2)))
        assert len(observed) == len(set(observed)) == len(radii[h])
        for pair,rs in zip(z["pairs"],radii[h]):
            assert (pair["A"],pair["B"]) == (rs["A"],rs["B"])
            obj = Check(g,words[pair["A"]],words[pair["B"]])
            obj.check_quality(pair)
            q = pair["quality"]
            counts["same_more_stable"] += int(q["same"]["strict"] > q["split"]["strict"])
            for control in ("same","split"):
                counts[control+"_within_10"] += int(q[control]["strict"]<=10)
            for k in (1,10):
                counts[f"legal_fee_within_{k}"] += int(rs["strict"] is not None and rs["strict"]<=k)
            for test in pair["fee"]:
                obj.certify(test)
                counts["spot_linear_sign_disagreements"] += int(test["tangent_sign"]!=test["algebraic_sign"])
            obj.check_radius(rs)
            obj.check_joint(rs,pair["quality"]["same"]["strict"])
            counts["history_pairs"] += 1


def fixtures():
    fixed = load("fixed.json")
    for name,meta in load("fixtures.json").items():
        g = Direct(HERE/"fixtures"/(name+".in.gz"),meta)
        checks = []
        for label,ww in meta["pairs"].items():
            obj = Check(g,*[[i-1 for i in w] for w in ww])
            checks.append(obj)
            data = fixed[name][label]
            assert obj.A == data["A"] and obj.B == data["B"]
            for k,test in enumerate(data["trials"],1):
                assert test["box_safe"] and test["k"] == k
                obj.certify(test,meta["vary_O_p"])
                assert (test["algebraic_sign"] < 0) == (k==len(data["trials"]))
            counts["synthetic_pairs"] += 1
        if name.startswith("matched"):
            assert checks[0].signature == checks[1].signature
            assert checks[0].A["X"] == checks[0].B["X"]
        if name.startswith("minus"):
            plus = fixed[name.replace("minus","plus")]["full"]
            for route in ("A","B"):
                u,v = plus[route],fixed[name]["full"][route]
                assert u["X"]==v["X"] and (u["C"]-v["C"])*500000 == g.b*(v["R"]-u["R"])
            assert plus["trials"][0]["mixed_error"] == g.n*g.n//2
            assert fixed[name]["full"]["trials"][0]["mixed_error"] == -(g.n*g.n//2)


if __name__ == "__main__":
    assert __debug__, "run without -O"
    fixtures()
    history()
    print(json.dumps(counts,sort_keys=True))
    (HERE/"audit.json").write_bytes((json.dumps(counts,sort_keys=True,indent=2)+"\n").encode())
