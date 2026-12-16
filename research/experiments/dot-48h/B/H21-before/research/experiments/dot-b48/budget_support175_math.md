# Exact budget support from lifted position dual and nonnegative orientation residuals

Paper only, developed after root relayed Windows R's wheel review (T34) at approximately 11:54 UTC. This does not assume the wheel generator, other users' code, or any official input distribution. No compilation or test during continued eval pause.

## Identity valid for arbitrary nonnegative O,p

Write u_i=(O_i,p_i) and D(v,w)=v_O w_p−w_O v_p. Choose any integer anchor a (need not be an input task), let v_i=u_i−a and d_i=D(a,u_i). Then
`D(u_i,u_j) = d_j−d_i + D(v_i,v_j)`.
Define r_{ij}=max(0,D(v_i,v_j)) for i before j, and F(π)=sum_i d_i pos_i(π). Reversing an adjacent i,j changes C by D(u_i,u_j), F by d_j−d_i, and sum r by r_ij−r_ji=D(v_i,v_j); all other pair orientations stay unchanged. Hence
`C(π)=K+F(π)+sum_{i before j} r_ij` exactly,
with K calibrated from any complete permutation (not required to be budget-feasible or DAG-valid). Use that reference's original integer fee, not a floating score component.

If affine-collinear and the anchor lies on the line, all shifted 2D rows are parallel, so r=0. Constant p or constant O is a special case (allow zero difference vector and duplicate tasks). More generally, r can be small after choosing a suitable anchor; whether any anchor gives effective tightening is empirical. The safe implication does not depend on how good the anchor is.

## Reduced cost transforms a budget into a global support certificate

Solve or lower-bound integer linear assignment F on the actual position domains, ignoring the DAG. Any feasible dual U_i+V_t≤d_i*t on every legal cell gives
`C(π)=K+sum(U)+sum(V)+sum_i gap(i,pos_i)+sum_oriented r_ij`,
with gap(i,t)=d_i*t−U_i−V_t≥0. If checked true precedence or domain disjointness forces one order for an unordered pair, debit its fixed r to the baseline and remove that summand. Let slack S=B−baseline. Then:

1. No true budget-feasible permutation can take a cell whose gap exceeds S.
2. No true budget-feasible permutation can use an unresolved orientation whose r exceeds S.
3. If a proposed route uses multiple distinct cells and/or orientations, their exact nonnegative penalties can be added without double charging. This follows from one common identity; do not add bounds from two different anchors.
4. If S=0, every permitted combination of zero-gap assignment and zero-residual orientations automatically meets the fee exactly. Full original DAG and windows still apply.

Thus a specially prepared certifiable check can recognize the **true budget-feasible support**, not just a mixture of two observed parents. In the equal-p wheel class the assignment floor matches the root exactly (the supplied endpoint-only proof is one way to establish it); dual-tight arcs expose the two support slots per task without recognizing generator equations. A merely feasible assignment dual is sufficient for safe weaker pruning. Do not treat a nonoptimal dual with S>0 as an equality certificate. Assignment over arbitrary nonconvex domains works; however, a window-SCC laminar proof on those domains still needs contiguous envelopes.

## Exact solver path when the tight support is two-state

After obtaining S=0, discard assignment cells that cannot participate in any matching using one reference matching and the SCC support trick. If each remaining bipartite support component admits exactly two perfect matchings, one bit describes each. Degree-two simple even cycles are a sufficient easy-to-recognize subclass; a component with more possibilities should bypass this path. Each original DAG edge or nonzero forbidden residual orientation depends on the chosen slots of its two tasks, so adds forbidden unary/binary combinations. Exact 2-SAT finds a valid feasible solution or proves the recognition assumptions inconsistent with existence. There is no independent after-the-fact projection. Each physical adjacency seam similarly depends on the chosen occupant in each adjacent slot, hence contributes unary/binary exact S,R terms. Exact score optimization still requires handling their coupling: use width-limited elimination for score tangent proposals, exact log evaluation at each accepted feasible route, and/or sparse flip search preserving 2-SAT implications; don't claim 2-SAT itself optimizes true score. Existing B fee-bit gauge and fee bucket modules are separable and can serve when slack>0 or controls are compared, but are not validated on R's data.

## Cost, failure and independent verification plan

Integer coefficient bounds for anchor selected within the original O,p ranges: D(a,u) magnitude ≤5e8; adjacent residual det ≤1e9, linear sum magnitude ≤6.2625e13, sum residual ≤1.2475e14. All fit i64; general user-defined out-of-range anchors should be rejected or use wider intermediates. Dense exact assignment O(n³), O(n²) storage, with lower envelope known to support early refusal. For equal p, optionally compare a sparse assignment strategy but no throughput implication from paper alone. Width caps/elapsed guard for binary score must only affect best improvement, not proven legal baseline.

Falsifier on independent tiny inputs, before any production test: exactly compare the identity over all permutations for multiple anchors; independently enumerate legal windows and exact C and verify no above-slack choice survives. Construct unrelated collinear and mixed anchor families with known C=B and validate dual gap/forced residual support against brute force; include slack>0 and a tight support with >2 matchings on which the branch should refuse. The solver need not have studied R's witness to recognize its mathematics. Actual benefit or even frequency on synthetic holds cannot be claimed until measurement is authorized.

## After the authorized small check: anchor choice is a 2-D concave problem

Evidence in budget_support175_smallqa.md: two different anchors can produce the same floor but certify complementary cells and orientations. Intersect each anchor's *separately* safe exclusions; never add penalties across ledgers. This can strengthen pure filtering even if only one anchor gives tightness.

If the same reference `pi0` respects structural DAG/windows, fixed-order debits cancel their reference residual terms. With exact assignment minima and the same unforced pair set, the floor as a function of anchor a is
`LB(a) = C(pi0) + min_{sigma in window matching} (F_a(sigma)-F_a(pi0)) - sum_{i before j in pi0, unresolved} max(0,D(u_i,u_j)+D(a,u_i-u_j))`.
The min of linear functions is concave and the negatives of the max terms are concave, so LB is concave piecewise linear in two variables. The active assignment gives a valid supergradient of the min term; positive residual terms contribute negative affine slopes, and at tied zero any active choice is valid. The assertion is about fixed domains and fixed debited pairs, not about externally iterating domain tightening. A parameter search can rank anchors by current certificate without assuming density groups. Rational anchors can be represented by one positive integer scale and all budgets/coefficients compared at that scale; check ranges and use wide arithmetic. This is paper only. Evaluating many full Hungarian solves can erase practical gains, so optimize only if one paid baseline certificate activates on broad held-out structural tests.

## Bonus exact structure: noncrossing two-state classes imply cactus seam graph

This is independent of whether the eligible-cell certificate came from a position dual. Suppose the slot labels of genuine exchange components have no subsequence A B A B with A≠B; a testable property, not something that follows from arbitrary sparse tight-edge support. The independently checked eight-ring fixture is **interleaving** and is not positive evidence for this extra class. If A contains B's span, all B slots lie in one gap between consecutive A slots, as in the window SCC argument. Therefore any order relation between a task in A and a task in B depends only on which side of that gap the A task chose; the B task's exact in-gap position is irrelevant. If their spans are disjoint their order is constant. So cross-component precedence/forbidden residual order checks contribute at most unary restrictions on the enclosing component, not extra interactions between bits. Actual cross fees likewise become constant/unary after summing fixed aggregates when needed.

The undirected graph of original physical seam interactions among component labels is a cactus (with parallel edges folded). Proof by treating a contiguous parent gap: its immediate child spans are disjoint and linearly ordered. Seams connect parent to the first child, consecutive child spans, and last child back to parent, a cycle with possible degenerate bridge. Distinct gaps reuse only their parent label; recursively deeper contributions share only their child root with this cycle. Top-level labels form a path. Thus every block is a cycle or bridge, treewidth≤2, and binary domains can optimize an additive seam surrogate exactly with O(n) constant-size factor messages once graph/constraints are materialized. The same construction applies with few labels per component, with a domain-polynomial constant. Original orientations are ordered along each physical seam; fold them as ordered contribution tables, not symmetric scores.

When exact-budget support is proven, all these legal orientations have the same fee B. With fixed risk or pure S ranking, the cactus DP then actually optimizes original score. General arbitrary risk needs a nonlinear optimum certificate, a compressed Pareto frontier or comparison of tangent proposals by the true objective. Even low treewidth does not by itself make a global variable fee budget tractable. This extension has only a paper proof; no influence on the already completed two-fixture short test. In a real branch, assert the noncrossing word and bypass to the bounded general solver when it fails.
