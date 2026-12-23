"""Check the final integer words, with no use of fractional trajectories or generators."""
from collections import Counter
from decimal import Decimal as D, getcontext
from fractions import Fraction as F
from hashlib import sha256
from pathlib import Path
import json
import gzip

HERE = Path(__file__).resolve().parent
getcontext().prec = 75


def verify(row,ref):
    raw = gzip.decompress((HERE/"native"/(row["name"]+".in.gz")).read_bytes())
    assert sha256(raw).hexdigest()==ref["input_sha256"]
    it = iter(raw.split())
    n,l,b = [int(next(it)) for _ in range(3)]
    k = n//2
    milli = lambda x:int(D(x.decode())*1000)
    tasks = [(milli(next(it)),int(next(it)),int(next(it)),int(next(it))) for _ in range(n)]
    s,r = [[milli(next(it)) for _ in range(n*n)] for _ in range(2)]
    assert int(next(it))==0
    windows = [(int(next(it))-1,int(next(it))-1) for _ in range(n)]
    assert next(it,None) is None
    a = [-1]*n
    for i,(u,v) in enumerate(windows):
        a[v if i%2 else u] = i
    assert sorted(a)==list(range(n))
    base = sum(x[0] for x in tasks)
    denominator = base+100000*(n-1)
    lo = hi = 0
    for i,j in zip(a,a[1:]):
        costs = [r[(i^u)*n+(j^v)] for u in (0,1) for v in (0,1) if (i//2!=j//2 or u==v)]
        lo += min(costs)
        hi += max(costs)
    assert row["risk_interval"]==[lo,hi]
    def evaluate(perm):
        assert sorted(perm)==list(range(n))
        x,R,C,load = base,0,0,l
        last = None
        for pos,i in enumerate(perm):
            assert windows[i][0]<=pos<=windows[i][1]
            _,o,p,q = tasks[i]
            C += load*p+o*q
            load += o
            if last is not None:
                x += s[n*last+i]
                R += r[n*last+i]
            last = i
        assert C<=b and lo<=R<=hi
        P = 100*D(x)/denominator*(-D(C)/b-D(R)/500000).exp()
        return x,R,C,P
    A,B = evaluate(a),evaluate([i^1 for i in a])
    lower = min(A[3],B[3])
    L = row["L"]
    assert L<=70
    observed = {}
    for label in ("price","zero"):
        h = row[label]
        lam = F(h["lambda_exact"])
        p,q = lam.numerator,lam.denominator
        assert p>=0
        def utility(item):
            return q*item[0]-100*p*item[1]
        penalty = (p+q)*L*100000
        four_lines = min(D(utility(e)+100*p*t-penalty)*100/(q*denominator)*
                         (-D(e[2])/b-D(t)/500000).exp()
                         for e in (A,B) for t in (lo,hi))
        predicted = max(D(0),four_lines)/lower
        assert f"{predicted:.12f}"==h["lower"]
        word = a[:]
        assert sorted(h["order"])==list(range(k))
        least = F(0)
        measured = D(1)
        for j in h["order"]:
            u,v = windows[2*j]
            word[u],word[v] = word[v],word[u]
            read = evaluate(word)
            measured = min(measured,read[3]/lower)
            greatest = F(1)
            # Solve both affine inequalities exactly for a nondecreasing s.
            for intercept,rate in ((A[2]-read[2],B[2]-A[2]),
                                   (utility(read)-utility(A)+penalty,utility(A)-utility(B))):
                if rate>0:
                    least = max(least,F(-intercept,rate))
                elif rate<0:
                    greatest = min(greatest,F(-intercept,rate))
                else:
                    assert intercept>=0
            assert least<=greatest
        assert word==[i^1 for i in a]
        assert f"{measured:.12f}"==h["ratio"] and measured+D("1e-45")>=predicted
        observed[label] = (predicted,measured)
    assert observed["price"][0]+D("1e-35")>=observed["zero"][0]
    return observed,k,A[2]==B[2]


if __name__=="__main__":
    assert __debug__
    pressure = gzip.decompress((HERE/"pressure.json.gz").read_bytes())
    reference = json.loads(pressure)
    inputs = {v["name"]:v for v in reference["front"]+reference["back"]}
    raw = gzip.decompress((HERE/"price.json.gz").read_bytes())
    z = json.loads(raw)
    assert z["input_sha256"]==sha256(pressure).hexdigest()
    counts = Counter()
    for v in z["panel"]:
        pair,k,equal = verify(v,inputs[v["name"]])
        assert not equal
        counts["words_each"] += k+1
        a,b = pair["price"],pair["zero"]
        counts["bound_positive"] += int(a[0]>0)
        counts["bound_greater"] += int(a[0]>b[0])
        counts["actual_greater"] += int(a[1]>b[1])
        counts["actual_worse"] += int(a[1]<b[1])
        counts["actual_tie"] += int(a[1]==b[1])
    v = z["equal_endpoints"]
    _,k,equal = verify(v,inputs[v["name"]])
    assert k==250 and equal
    def universal(x):
        u = D(x)/(D(x).exp()-1)
        return u*(1-u-D("0.14")).exp()
    assert universal(2)>D("0.54") and universal(1)>D("0.768")
    out = dict(data_sha256=sha256(raw).hexdigest(),panel=counts,
               equal_case_words_each=k+1,uniform=[f"{universal(i):.15f}" for i in (2,1)])
    print(out)
    (HERE/"price-audit.json").write_bytes((json.dumps(out,indent=2)+"\n").encode())
