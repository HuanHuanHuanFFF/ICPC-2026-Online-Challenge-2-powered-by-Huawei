"""Deterministic tiny-instance tests. All inputs and traces live under build/cf2291/jump13/."""
import itertools
import json
import math
import random
from study import OUT, independent, score, run, verify, arcs

root = OUT / "tests"
root.mkdir(exist_ok=True)


def test(seed):
    rng = random.Random(seed)
    n = 7
    a = list(range(1, n+1))
    rng.shuffle(a)
    t = a.copy()
    while len(arcs(t)-arcs(a)) < 2:
        rng.shuffle(t)
    fix = rng.sample(sorted(arcs(t)-arcs(a)), 2)
    hint = ",".join(str(u) for arc in fix for u in arc)
    tasks = [(rng.randint(0, 100), rng.randint(0, 900), rng.randint(100, 5000), 5) for _ in a]
    dag = [(u, v) for u, v in itertools.combinations(a, 2)
           if t.index(u) < t.index(v) and rng.random() < .25]
    inst = root / f"{seed}.in"
    with inst.open("w", encoding="ascii") as f:
        print(n, 200000, 10**12, file=f)
        for row in tasks:
            print(*row, file=f)
        for i in range(1, n+1):
            print(*(100 if (i,j) in arcs(t) else rng.randint(0,10000) / 1000
                    for j in range(1, n+1)), file=f)
        for i in a:
            print(*(rng.randint(0,1000) / 1000 for j in a), file=f)
        print(len(dag), file=f)
        for u, v in dag:
            print(u, v, file=f)
        for i in range(1, n+1):
            lo, hi = sorted((a.index(i)+1, t.index(i)+1))
            print(rng.randint(1, lo), rng.randint(hi, n), file=f)
    af = root / f"{seed}.a"
    tf = root / f"{seed}.t"
    af.write_text(" ".join(map(str, a))+"\n", encoding="ascii")
    tf.write_text(" ".join(map(str, t))+"\n", encoding="ascii")
    check = independent(inst)
    pa, pt = score(inst, af)[0], score(inst, tf)[0]
    assert abs(check(a, [])-pa)<1e-8 and abs(check(t, fix)-pt)<1e-8 and pt>pa
    target = math.sqrt(pa*pt)
    tau = math.log(target * (sum(v[0] for v in tasks)+100*(n-1)) / 100)
    fixed = {u for arc in fix for u in arc}
    rest = [i for i in a if i not in fixed]
    scores = []
    for r in itertools.permutations(a):
        if [i for i in r if i not in fixed] != rest or not set(fix) <= arcs(r):
            continue
        try:
            scores.append(check(r,fix))
        except AssertionError:
            pass  # illegal window, budget or precedence
    for mode in ("audit", "rawaudit", "exacthardaudit", "tripleaudit"):
        base = root / f"{seed}_{mode}"
        result = json.loads(run(OUT/"jump.exe", inst, af, base, tau, hint, seed, 200, mode, 1800))
        row = dict(A=pa, T=pt, target=target, **result)
        verify(row, inst, base, check, fix)
        if "triple" in mode:
            assert result["spliceValid"] == len(scores)
            assert result["spliceMet"] == sum(p>=target for p in scores)
            assert result["spliceBetter"] == sum(p>pa+1e-9 for p in scores)
            assert abs(result["spliceBest"] - max(scores,default=0.)) < 1e-8
            if result["valid"]:
                # Greedy 3-cut search must reach a real 3-cut local optimum.
                best = list(map(int, (root / f"{seed}_{mode}.out").read_text(encoding="ascii").split()))
                for i,j,k in itertools.combinations(range(n+1),3):
                    try:
                        nxt = check(best[:i]+best[j:k]+best[i:j]+best[k:], fix)
                    except AssertionError:
                        continue
                    assert nxt <= result["best"]+1e-8
    return len(scores)


if __name__ == "__main__":
    counts = [test(229130+i) for i in range(10)]
    print("PASS: 40 solver runs, 10 exhaustive permutation checks, stable counts", counts)
