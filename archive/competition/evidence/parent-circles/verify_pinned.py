"""Three explicit two-chain calendars with fixed separators. No order optimization."""
from pathlib import Path
from tempfile import TemporaryDirectory
from hashlib import sha256
from itertools import combinations
from math import comb
from collections import Counter
import gzip
import json
import sys

from judge_isolated import Instance, ROOT
from check_detour import comparison, change_rank


def calendar(m, mode):
    n = 4*m
    slots = list(range(1,n,2)) if mode != "missing" else [1]+list(range(2,n+1,2))
    a,b = slots[:m],slots[m:]
    anchors = set(range(1,n+1))-set(slots)
    if mode == "original":
        assert n == 500
        source = gzip.decompress((ROOT/"isolated-500.in.gz").read_bytes()).decode("ascii").splitlines()
        o = [0]+[int(x.split()[1]) for x in source[1:n+1]]
        p = [0]+[int(x.split()[2]) for x in source[1:n+1]]
    else:
        o, p = [0]*(n+1), [0]+[1]*n
        for i,x in enumerate(a,1):
            o[x] = 2*(m-i)+2
        for j,x in enumerate(b,1):
            o[x] = len(a)+len(b)+2-2*j-(j == len(b))
    def materialize(variable):
        word = list(range(1,n+1))
        for x,label in zip(slots, variable, strict=True):
            word[x-1] = label
        return word
    def fee(word):
        cost, future = 0,0
        for x in reversed(word):
            cost += (future+1)*o[x] + p[x]
            future += p[x]
        return cost
    old = materialize(a+b)
    new = materialize(b+a)
    assert all(0 <= y <= 50000 for y in o[1:]) and all(1 <= x <= 10000 for x in p[1:])
    budget = fee(old)
    dag = list(zip(a,a[1:]))+list(zip(b,b[1:]))
    assert len(dag) <= 5000 and len(set(dag)) == len(dag)
    rows = [f"{n} 1 {budget}"]+[f"1 {o[x]} {p[x]} 1" for x in old]
    rows += ["0 "*(n-1)+"0"]*(2*n)
    rows += [str(len(dag))]+[f"{x} {y}" for x,y in dag]
    rows += [f"{x} {x}" if x in anchors else f"1 {n}" for x in old]
    data = ("\n".join(rows)+"\n").encode("ascii")
    return slots,a,b,materialize,fee,data


def model(a,b,variable):
    n,m = len(a),len(b)
    rows,cols = [], []
    is_b = set(b)
    i = j = 0
    for v in variable:
        if v in is_b:
            assert b[j] == v
            cols.append(n-i)
            j += 1
        else:
            assert a[i] == v
            rows.append(j)
            i += 1
    assert sum(rows) == sum(cols)
    phi = sum(x*(m-x) for x in rows) + sum(x*(n-x) for x in cols)
    return 2*(phi-cols[-1]) - (m-n)*int(variable[0] == b[0])


def admissible_projection(m, mode):
    slots,a,b,materialize,fee,_ = calendar(m,mode)
    n = len(slots)
    old = fee(materialize(a+b))
    interior_gaps = Counter()
    for take in combinations(range(n),len(b)):
        chosen = set(take)
        i = j = 0
        v = []
        for x in range(n):
            if x in chosen:
                v.append(b[j])
                j += 1
            else:
                v.append(a[i])
                i += 1
        gap = fee(materialize(v))-old
        assert gap == model(a,b,v)
        if v != a+b and v != b+a:
            assert gap >= n-2
            interior_gaps[gap] += 1
    assert min(interior_gaps) == n-2
    assert sum(interior_gaps.values())+2 == comb(n,m)
    return {"mode":mode,"m":m,"orders":comb(n,m),"minimum_true_gap":min(interior_gaps)}


def large(mode, path, write):
    slots,a,b,materialize,fee,data = calendar(125,mode)
    target = ROOT/f"pinned-{mode}.in.gz"
    if write:
        with target.open("xb") as f:
            f.write(gzip.compress(data,mtime=0))
    assert gzip.decompress(target.read_bytes()) == data
    path.write_bytes(data)
    instance = Instance(path)
    old,new = materialize(a+b),materialize(b+a)
    def inspect(variable):
        word = materialize(variable)
        mark = instance.judge(" ".join(map(str,word)).encode("ascii"))
        assert mark.get("cost") == fee(word)
        return {"rank_from_old":change_rank(comparison(word),comparison(old)),
                "rank_to_new":change_rank(comparison(word),comparison(new)),
                "cost_delta":mark["cost"]-instance.B, "judge":mark}
    records = {"old":inspect(a+b),"new":inspect(b+a)}
    assert records["old"]["judge"]["valid"] and records["new"]["judge"]["valid"]
    assert records["new"]["judge"]["score"] > records["old"]["judge"]["score"]
    # Recover the relative cycles from two raw successor words.
    inv = dict(zip(old+[0],[0]+old))
    sigma = {x:inv[y] for x,y in zip([0]+new,new+[0])}
    seen, sizes = set(), Counter()
    for x in sigma:
        if x in seen:
            continue
        size = 0
        while x not in seen:
            seen.add(x)
            size += 1
            x = sigma[x]
        sizes[size] += 1
    if mode == "missing":
        assert sizes == {501:1}
    else:
        assert sizes == {2:250,1:1}
    assert 501 - sum(sizes.values()) == records["new"]["rank_from_old"]
    physical = old[:]
    total = instance.B
    local_checks = 0
    # One fixed sequence crossing each A_i,B_j pair once, checked by direct fees.
    for j in range(1,len(b)+1):
        for i in range(len(a),0,-1):
            start = i+j-2
            u,v = slots[start]-1,slots[start+1]-1
            assert (physical[u],physical[v]) == (a[i-1], b[j-1])
            physical[u], physical[v] = physical[v],physical[u]
            value = fee(physical)
            r,c = len(a)-i,j-1
            if mode == "original":
                if r <= 33 and c <= 33:
                    predicted = (1364972+127*r if r==c else
                                 -22778+2*r if r>c else -44528+2*r+125*c)
                    assert value-total == predicted
                    local_checks += 1
            else:
                weight = len(a)+len(b)-2-2*r-2*c-(j == len(b))
                assert value-total == weight*(v-u)
                local_checks += 1
            total = value
    assert physical == new and total == fee(new)
    if mode == "original":
        for t in range(1,35):
            result = inspect(a[:-1]+b[:t]+[a[-1]]+b[t:])
            expected = 1364972-44528*(t-1)+125*t*(t-1)//2
            assert result["cost_delta"] == expected
            assert result["rank_from_old"] == 2*t and result["judge"]["valid"] == (t==34)
            if t in (1,33,34):
                records["last_A_after_"+str(t)] = result
        assert records["last_A_after_33"]["cost_delta"] == 6076
        assert records["last_A_after_34"]["cost_delta"] == -34327
    else:
        near = b[:-1]+[a[0],b[-1]]+a[1:]
        records["near_new"] = inspect(near)
        assert records["near_new"]["cost_delta"] == len(slots)-2
        assert records["new"]["cost_delta"] == -len(slots)
    return {"mode":mode,"raw_sha":sha256(data).hexdigest(),
            "dag_edges":len(instance.edges),"geometric_count":comb(len(slots),len(a)),
            "relative_lengths":dict(sizes),"local_differences":local_checks,"records":records}


def run(write):
    small = [admissible_projection(m,mode) for m in range(3,9) for mode in ("equal","missing")]
    with TemporaryDirectory(dir=ROOT, prefix="pinned-") as folder:
        tests = [large(mode,Path(folder)/"native.in",write) for mode in ("original","equal","missing")]
    return {"small":small,"all_small_orders":sum(x["orders"] for x in small),"large":tests}


if __name__ == "__main__":
    print(json.dumps(run(sys.argv[1:] == ["--write-new-fixture"]),indent=2))
