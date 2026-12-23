"""Verify prescribed budget-feasible words by direct comparison bits and the existing judge."""
from collections import Counter
from pathlib import Path
from random import Random
from tempfile import TemporaryDirectory
import gzip
import json

from judge_isolated import Instance, ROOT

SEED = 202612200900


def comparison(word):
    values = [0]*(len(word)+1)
    later = 0
    for v in reversed(word):
        values[v] = later
        later |= 1 << v
    return values


def change_rank(a,b):
    pivots = {}
    for x,y in zip(a,b,strict=True):
        v = x^y
        while v:
            h = v.bit_length()
            if h not in pivots:
                pivots[h] = v
                break
            v ^= pivots[h]
    return len(pivots)


def word(selected):
    # Move 251..373 to the front, retaining the rest. All selected transpositions
    # exchange successors at the unaltered labels v and v+250.
    order = [0]+list(range(251,374))+list(range(1,251))+list(range(374,501))
    nxt = dict(zip(order,order[1:]+[0]))
    for v in selected:
        assert 1 <= v <= 249 and v != 123
        nxt[v], nxt[v+250] = nxt[v+250], nxt[v]
    x, w = 0,[]
    for _ in range(500):
        x = nxt[x]
        w.append(x)
    assert nxt[x] == 0 and len(set(w)) == 500
    return w


def check(instance):
    old = list(range(1,501))
    end = [(251*v)%500 for v in range(1,500)]+[500]
    def judge(w):
        report = instance.judge(" ".join(map(str,w)).encode("ascii"))
        assert report["valid"]
        # A second independent count from the remaining downstream prices.
        cost, future = instance.L*sum(row[2] for row in instance.items), 0
        for v in reversed(w):
            _,o,p,q = instance.items[v-1]
            cost += o*(q+future)
            future += p
        assert report["cost"] == cost
        return cost-instance.B
    start, goal = comparison(old),comparison(end)
    assert change_rank(start,goal) == 250 and judge(old) == 0
    z = [251]+old[:250]+old[251:]
    rz = comparison(z)
    shortcut = [change_rank(start,rz),change_rank(rz,goal),judge(z)]
    assert shortcut == [2,250,-1427392]
    rng = Random(SEED)
    history = []
    for j in range(35):
        a,b = list(range(1,123)),list(range(124,250))
        if j == 1:
            a.reverse()
            b.reverse()
        elif j == 2:
            def zig(x):
                return [v for pair in zip(x[:len(x)//2],x[::-1]) for v in pair]
            a,b = zig(a),zig(b)
        elif j > 2:
            rng.shuffle(a)
            rng.shuffle(b)
        sequence = a+b
        assert sorted(sequence) == list(range(1,123))+list(range(124,250))
        costs, ranks = [], Counter()
        prev = start
        for i in range(0,249,2):
            w = word(sequence[:i])
            costs.append(judge(w))
            nxt = comparison(w)
            ranks[change_rank(prev,nxt)] += 1
            prev = nxt
        ranks[change_rank(prev,goal)] += 1
        assert ranks == {2:126}
        # -5766376 is the all-subset bound for the left stage, not its terminal cost.
        assert costs[0] == -83337216 and costs[61] == -202699454 and costs[-1] == -2084312
        assert max(costs[:62]) <= -5766376
        assert max(costs[61:]) == costs[-1]
        history.append({"setting":j, "max_left":max(costs[:62]), "max_right":max(costs[61:]),
                        "rank_frequency":dict(ranks),"ascending_deltas":costs if j==0 else None})
    return {"seed":SEED,"end_cost_delta":judge(end),"short":shortcut,
            "n_paths":len(history), "rechecked_transitions":126*len(history),
            "interior_witnesses":125*len(history), "paths":history}


def run():
    with TemporaryDirectory(dir=ROOT,prefix="rank-") as folder:
        source = Path(folder)/"fixed.in"
        source.write_bytes(gzip.decompress((ROOT/"isolated-500.in.gz").read_bytes()))
        return check(Instance(source))


if __name__ == "__main__":
    print(json.dumps(run(),indent=2))
