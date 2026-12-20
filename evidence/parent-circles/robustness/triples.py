"""Six prescribed tails, all eight rematchings. No new search over routes."""
from collections import Counter, defaultdict
from itertools import combinations, accumulate
from pathlib import Path
import gzip, json, hashlib

ROOT = Path(__file__).resolve().parents[1]
RAW = gzip.decompress((ROOT/"isolated-500.in.gz").read_bytes())
assert hashlib.sha256(RAW).hexdigest()=="83b411b194f1ad008d0c55e43dbf57277da62ffa2176a2960b4092ee7c8e0240"
ROWS = RAW.decode().splitlines()
K = 250
B = int(ROWS[0].split()[2])
O = [0]+[int(row.split()[1]) for row in ROWS[1:501]]
P = [0]+[int(row.split()[2]) for row in ROWS[1:501]]
U,W = list(accumulate(O)),list(accumulate(P))
BASE = [(v,K+v) for v in range(K)]


def alternatives(labels):
    if not labels:
        yield ()
        return
    v,*tail = labels
    for i,w in enumerate(tail):
        if w-v != 3:
            for rem in alternatives(tail[:i]+tail[i+1:]):
                yield ((v,w),)+rem


def outcome(edges):
    jump = list(range(1,501))+[0]
    for a,b in edges:
        jump[a],jump[b] = jump[b],jump[a]
    seen = [False]*501
    loops = 0
    cost, tokens = 0,1
    for x in range(501):
        if seen[x]:
            continue
        loops += 1
        while not seen[x]:
            seen[x] = True
            cost += P[x]*tokens + O[x]
            tokens += O[x]
            x = jump[x]
    return loops, cost-B if loops==1 else None


def pair_delta(u,v):
    (a,b),(c,d) = sorted((u,v))
    if a<c<b<d:
        return (W[b]-W[a])*(U[d]-U[c])-(U[b]-U[a])*(W[d]-W[c])


def run():
    assert outcome(()) == (1,0) and outcome(BASE) == (1,-107750)
    assert all(pair_delta(x,y)>0 for x,y in combinations(BASE,2))
    rows, totals = [],Counter()
    for shape in alternatives(list(range(6))):
        patterns = Counter()
        cases = defaultdict(list)
        for start in range(K-2):
            tails = [start+j+offset for offset in (0,K) for j in range(3)]
            new = [(tails[a], tails[b]) for a,b in shape]
            fixed = BASE[:start]+BASE[start+3:]
            r, full = outcome(new+fixed)
            if r>1:
                key = f"{r} rings"
            elif full>0:
                key = "over budget"
            else:
                key = "no admissible pair"
                for pair in list(combinations(new,2))+[(x,y) for x in new for y in fixed]:
                    change = pair_delta(*pair)
                    if change is not None and change <= 0:
                        assert outcome(pair) == (1,change)
                        key = "admissible pair"
                        break
            patterns[key]+=1
            cases[key].append(start+1)
        totals.update(patterns)
        rows.append({"pairing":shape, "counts":patterns, "first_indices":cases})
    assert len(rows)==8
    return {"summary":totals,"shapes":rows}


if __name__=="__main__":
    print(json.dumps(run(),separators=(",",":")))
