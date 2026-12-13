"""Eight tasks: the two Q8 lower guards can both hold at a false target."""
from math import sqrt
from study import OUT, score, arcs, independent

n, initial, B = 8, 1000, 100_000_000
O, P = [0] + [100] * n, [0, 1] + [10_000] * (n - 1)
A = [1, 2, 3, 4, 5, 6, 7, 8]
T = [3, 2, 4, 5, 6, 7, 8, 1]
H = [1, 3, 2, 4, 5, 6, 7, 8]
fix = [(3, 2), (2, 4)]
assert set(fix) <= arcs(T) - arcs(A) and set(fix) <= arcs(H)
inst = OUT / "witness.in"
with inst.open("w", encoding="ascii") as f:
    print(n, initial, B, file=f)
    for i in A:
        print(50, O[i], P[i], 1, file=f)
    for _ in range(2 * n):
        print(*([0] * n), file=f)
    print(0, file=f)
    for _ in A:
        print(1, n, file=f)

check = independent(inst)


def true(name, route):
    out = OUT / f"witness.{name}.out"
    out.write_text(" ".join(map(str, route)) + "\n", encoding="ascii")
    points, cost = score(inst, out)
    assert abs(check(route, [] if name == "A" else fix) - points) < 1e-8
    return points, cost


(pa, ca), (pt, ct), (ph, ch) = true("A", A), true("T", T), true("H", H)
target = sqrt(pa * pt)
assert ch == ca and ph == pa < target < pt
t = [0] * (n + 1)
t[1] = 1
for k, i in enumerate(H[1:], 1):
    t[i] = k
z = [0] + [O[i] * (t[i] - 1) for i in A]  # exact ell(t)
c0 = initial * sum(P) + sum(O)
raw = c0 + sum(P[i] * z[i] for i in A)
bound = c0 + sum(min(O[i] * P[j], O[j] * P[i]) for i in A for j in A if i < j)
assert max(raw, bound) == bound == ct
print(f"A,H={pa:.10f} T={pt:.10f} tau(points)={target:.10f}")
print(f"C(A)=C(H)={ca} C(T)={ct} C0={c0} raw={raw} pairLB={bound}")
for cut in (False, True):
    s = dict(zip([0] + H, H + [0]))
    if cut:
        s[1] = 0
    assert all(s[i] == j for i, j in fix)
    dv = sum(abs(list(s.values()).count(i) - 1) for i in s)
    tv = sum(max(t[i] + 1 - t[j], 0) for i, j in s.items() if j)
    zv = sum(max(z[i] + O[i] - z[j], 0) for i, j in s.items() if j)
    assert (dv, tv, zv) == ((2, 0, 0) if cut else (0, 1, 100))
    print("cut" if cut else "H", f"degree={dv} position={tv} load={zv} relaxed={pt:.10f}")
print("PASS: both states meet the relaxed target, neither is a true hit.")
