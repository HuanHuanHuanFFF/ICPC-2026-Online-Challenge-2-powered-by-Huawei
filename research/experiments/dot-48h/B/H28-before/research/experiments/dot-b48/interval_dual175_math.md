# Interval slot dual without dense assignment, when a good matching already exists

Paper after H21. Re-read the exact user-owned R report from the authorized clean refreshed snapshot 16cce4b, path research/experiments/offline5h/findings/wheel.md. Its specialized n500 T34 solver and measured 0.227s are R's evidence, not B's; B has only its earlier two toy verifications. No cloud run or compiler used here.

Context: B's arbitrary anchor cost identity gives a linear positional part F=Σd_i s_i plus nonnegative orientation debts. Need a valid dual for min F with interval slots; a certifier should return a useful answer quickly or refuse without changing incumbent.

## Analytical convex potential covers a wider cheap exact recognition class

Write dual constraints U_i+V_t≤d_i t for t∈[l_i,r_i]. If V is convex on slots, d_i t−V_t is concave and attains a minimum at an endpoint. Set U_i=min(d_i l_i−V_l, d_i r_i−V_r), which is always dual-feasible. Both endpoints tie when V_r−V_l=d_i(r−l). Strict convexity inside any matching interval guarantees no strictly interior zero-gap cell (fixed slots trivial). Even without strictness, verify support rather than assume it.

R specializes constant p and O_i=α−β(l_i+r_i). Choosing d_i=−pO_i and V_t=−pαt+pβt² gives U_i=pβl_i r_i; the certified gap is pβ(t−l_i)(r_i−t). Thus R's algebra is a directly supplied assignment dual, cheaper than Hungarian. A cubic convex V_t=A t+B t²+C t³ gives the sufficient generalization d_i=A+B(l_i+r_i)+C(l_i²+l_i r_i+r_i²) when both endpoints tie. One could solve three independent exact secant equations and verify all rows plus discrete convexity with integer/rational scaling. It is an analytical extension, not prediction of a useful empirical formula. Never force a cubic fit by changing domains or using test IDs.

An unrestricted endpoint-dual existence check can instead use equalities V_r−V_l=d_i(r−l) and inequalities V_s−V_l≤d_i(s−l), difference constraints. This may refuse when insisting all endpoint edges tight is stronger than necessary. The following method requires only one reference matching to be optimal.

## Exact inverse-matching certificate with interval line relaxations

Take any legal-for-windows reference slot assignment; task x at slot t wants dual equality, so set U_x=d_x t−V_t. Every other allowed slot s becomes the difference constraint V_s≤V_t+d_x(s−t). There is a simple directed slot graph t→s with this edge weight. A negative directed simple cycle lets the current tasks each move one step along it, yielding a valid lower-F interval matching. Conversely the permutation of slots from reference to any cheaper matching decomposes into disjoint cycles and at least one has negative cost. Hence exactly:
- no negative cycle ⇒ reference is assignment-optimal (not necessarily original DAG/legal under budget) and feasible V gives integer dual;
- negative cycle ⇒ ref is not optimum, no dual certification from that ref;
- timeout ⇒ unknown, leave incumbent untouched.

Use synchronous Bellman-Ford from a virtual source reaching every slot with zero, initial V^0=0. A pass computes
`V^(k+1)_s = min(V^k_s, min_{x: s in window_x} d_x*s + (V^k_{t_x} - d_x*t_x))`.
Each current task inserts one affine line over its allowed interval. Range Li Chao segment insertion plus all point queries, with integer evaluation, is O(n log² n) per synchronous pass. A no-change pass proves constraints. Any change on pass n (there are n real slot vertices) proves a reachable negative cycle. Thus a deterministic O(n²log² n) worst-case verifier, with common fixed-point early-stop possible but unmeasured. Simpler dense Bellman-Ford is a good first correctness oracle. The certificate need not recover the improved assignment on a negative cycle; any new optimizing branch should first be separately validated. Check all emitted dual inequalities, then recompute actual costs and feasible baseline after assigning support. Use frozen old window-DAG survivors only as candidate reference, not forced ordering.

If the input already has a tight min-cost matching under the positional relaxation, this may certify it without dense Hungarian. If incumbent is not relaxed-optimal and analytic recognizer fails, early exit is a legitimate design choice. Many non-collinear fee cases still have no tight support; the relation alone does not justify overhead. Falsify by exhaustive small windows over both optimal and intentionally suboptimal starting matchings; compare dual validity and improvement sign to independent enumeration. Reuse only after separate authorization and store actual time/RSS, not these algorithmic upper bounds as measurements.
