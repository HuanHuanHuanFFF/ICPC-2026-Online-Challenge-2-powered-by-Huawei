# SLUICE: exactly 125 excluded ranks suffice at n=500

**All numerical bounds are the original contest bounds. Pure hand construction, not an execution.** This closes the finite interval left open in WEIR.md. No precedence edges. All jobs have full windows except one whose only restriction is **rank at least 126**. Exactly two permutations are legal:

    C(P) = 212704589506 = B,
    C(Q) = 212704589505.

No directed adjacency is common. Thus every legal path from P to any cheaper permutation (or to any higher-scoring one with §6's rewards) must delete **all 499 old links simultaneously**. Even one more allowed initial rank, in the sense of having fewer than 125 excluded positions in the only nontrivial window, makes such a compulsory jump impossible for any instance with these assumptions.

Unlike BULWARK.md, which proved a 499-link jump with different coordinates and a centered guard, this construction uses two **runs** of consecutive changing jobs and a single job which reverses their preference. No search or programming claim is made.

## 1. Input in closed form

Write vectors (p,o) in sheared coordinates: the actual integer output is O=5p+o. Use [V,W]=p_V o_W−o_V p_W. Shear preserves all determinants and adds an order-independent amount to the pair fee. Let L₀=1 and q_i=1 throughout. Set B as above.

    G = (714,−1840)     with window [126,500]; actual O=1730.
    A = (9980,−897)     with full window; actual O=49003.
    W_i = (250−i, 2),            i=1,...,249.
    D₀ = (9983,80)               with actual O=49995.
    D_i = a_i (249.5−i, 2),      i=1,...,248,
          a_i=40 for i≤20 and a_i=2 otherwise.

Each W and D has full window [1,500]. All p and O are integral; the largest p is 9983. Among D_i with i≥1 the largest p is 9940, giving true O=49780. The other bounds are immediate. There are 500 labeled jobs. They may be numbered in the order

    G, A, D₀, W₁,D₁,W₂,D₂,...,W₂₄₈,D₂₄₈,W₂₄₉.                    (1)

This is the strictly increasing O/p order. In particular o(D₀)/p(D₀)=80/9983 is below 2/249, with [D₀,W₁]=46. For i≥1 the ratio of D_i lies strictly between W_i,W_{i+1}, each incident determinant equaling a_i. Every determinant in sorted order is a positive integer **of at least 2**, except possibly pairs involving A (the other o coordinates are even). Pairs involving A have ample clearance: [G,A]=17722742 and [A,V]≥19960 for any later V.

Describe P,Q by their 125 left jobs, in increasing ratio order:

    P: A, W₁,...,W₁₂₄               | G | remaining jobs sorted.
    Q:    W₁₂₅,...,W₂₄₉             | G | remaining jobs sorted.

We first work at rank 126 for G. Any order with G later can slide it left to this rank, lowering the fee by at least 2 per step. For given left membership the cheapest word sorts each side as in (1), and any nontrivial disorder also adds at least 2. These facts follow by adjacent exchanges. Once the rank-126 sorted minimum is shown to be B−1, they exclude all other guard positions and all nonsorted words from the budget.

## 2. Marginal comparisons force every D to the right

Let C₀ be the fee in order (1), a comparison baseline not required to obey the release. For any set S of 125 free labels placed left of G, sorting both sides gives excess fee

    F(S) = Σ_{V∈S} [G,V] + Σ_{U<V, U∉S, V∈S} [U,V],               (2)

where < denotes the free order in (1). These are exactly the inversions. Extend this formula algebraically to sets of all sizes. The increment for adding a label V to T not containing it is

    m(V|T) = [G,V] + Σ_{U<V, U∉T} [U,V] − Σ_{Y>V, Y∈T} [V,Y].

To replace a selected D, take T=S without that label. No claim of feasibility at size 124 is needed: the sorted 125-label comparison is the **difference** of the two increments from T.

Call D₀,...,D₂₀ the large anchors and all other D ordinary.

### If any large anchor is selected

Take the last selected one in (1), denoted D. Every selected later label has o≤4. Also p_D≥9180. Thus

    m(D|T) ≥ 714·80+(1840−4·124)p_D > 12000000.

Any absent W has increment below 1500000. Indeed its positive terms are at most

    (1428+1840·249) + (19960+897·249)
      + 2(249·249 + 21·10000 + 228·457) < 1500000.

The first two brackets allow G and A. The last uses p upper bounds on all W and D, whose o are positive. The subtracted terms need no allowance. This swap reduces (2) by much more than 1.

### If no large but some ordinary anchor is selected

Take any such D. The 21 large anchors all precede it and are unselected. Together with G their vector is

    (714+201183, −1840+1680)=(201897,−160).

Again selected later outputs o are at most 4. With I=1 if A is unselected, 0 otherwise,

    m(D|T) ≥ 807588 − 336 p_D + I(39920+897 p_D).

For I=0 this is at least 654036 since p_D≤457. For I=1 it is at least 847508.

Choose any absent W_j with j≥21; one exists since there are 229 such labels. It too follows the large anchors. Its increment is at most

    403794+160 p_j + I(19960+897 p_j) + j(j−1) + 2(j−21)²,       (3)

where p_j=250−j. Indeed all preceding W together charge Σ_{i<j}2(j−i), and ordinary predecessors together at most Σ_{i=21}^{j−1}4(j−i−1/2). Bound p_j≤229 and j≤249 in (3); this gives at most 606154 for I=0 and 831527 for I=1. Thus a swap again saves more than 1.

All these swaps preserve whether A is selected. Repeating reduces the selected anchor count, so no selection containing any D can come within 1 of the ultimate minimum.

## 3. Conditional on A, each endpoint is uniquely selected

Write m=124 (now the run length, not the marginal of §2). Let S mark the selected W labels, and let

    k = m if A is selected,   k = m+1 otherwise,
    Y_t = |S∩{1,...,t}|,      0≤t≤249,
    H_t = Σ_{j<t, j≥1} a_j + a_t/2
        = 2t−1+38 min(t−1/2,20),       1≤t≤248.

By §2 all D are on the right. With I as before, put

    R = 714+9983+9980 I,      Z = 1760+897 I,       z=Z/2.

Thus (R,−Z) is G+D₀ plus A when A is on the right. From (2) the exact excess is

    F = (1−I)[G,A] + 2R k + Z Σ_{i∈S} p_i
        + 2 Σ_{t=1}^{248} (t+H_t−Y_t)(k−Y_t).                      (4)

For W-W inversions, each gap t contributes 2(t−Y_t)(k−Y_t). An earlier D_j against a selected W_i, j<i and j≥1, costs 2a_j(i−j−1/2); charge half weight at j and full weight at j+1,...,i−1. This accounts for H_t without treating selected and unselected W as interchangeable. Finally Σ_{i∈S} p_i=k+Σ_t Y_t, since p_i=250−i. Thus for fixed I, the variable part of F/2 is the sum over t of

    φ_t(Y_t)= z Y_t + (t+H_t−Y_t)(k−Y_t).

Each φ_t is a convex quadratic with leading coefficient 1. The prefix constraints, not just these individual quadratics, will force the two extremal paths.

### A is on the left

Here z=880. At the largest possible prefix U_t=min(t,m), lowering by one costs

    φ_t(U_t−1)−φ_t(U_t) = b_t−880,     b_t=|t−m|+H_t+1.

Further units cost at least that much. The sequence b_t is increasing, since H_t advances by at least 2. Any deviation U_t−Y_t is nondecreasing up to t=m and nonincreasing thereafter, vanishing at the two endpoints of the full count path. Thus each nonempty integer layer of this deviation is an interval [i,j] with i≤m≤j. The average b on any such interval is at least its average on [1,m], namely

    (3m+1)/2 + 760(1−20/(2m)) = 880 + 646/124.

Consequently the all-early choice P uniquely minimizes this case; even a single nonempty deviation layer costs more than 10 true fee units. In particular this is not the false assertion that every b_t exceeds 880.

### A is on the right

Here z=1328.5. At the smallest possible prefix L_t=max(0,t−m), increasing by one costs

    φ_t(L_t+1)−φ_t(L_t) = 1328.5−c_t,     c_t=t+H_t+m−2L_t.

Again c_t is increasing. Each nonempty integer layer of Y_t−L_t is an interval containing m. The largest possible average c on such an interval is on [m,2m]. There c_t=t+3m−1+760, with average 1317. Thus Q uniquely minimizes this case, and any deviation costs at least 23 true fee units.

## 4. Exact fee arithmetic

For checking (4), the entries below use the actual integer units, not the half-fee quadratic.

    contribution                              P             Q
    (1−I)[G,A]                            17722742             0
    2Rk                                    2652856       5169250
    Z Σ p_i                               40920000      20923875
    2 Σ (t−Y_t)(k−Y_t)                           0       3859500
    2 Σ H_t (k−Y_t)                       11071528      42414500
    F                                     72367126      72367125

For example Σ p_i is 23250 or 7875. In P the last half-charge is

    Σ_{t=1}^{124} H_t (124−t)
       = 627874 + 38(20·7626−23365) = 5535764.

In Q the increase before doubling is Σ H_t w_t, with w_t=t+1 for t≤124 and w_t=249−t afterward. It equals

    3859376 + 38(20·15624−1635) = 15671486.

For the absolute baseline C₀ of (1), the total p is 295442, total o is 353, and total true O is 1477563. The sum of p² checks by group as

    199770485 (G,A,D₀) + 5177125 (W)
       + 1828936000 (D₁,...,D₂₀) + 16011908 (other D)
       = 2049895518.

Thus the order-independent pair term of the shear is

    5(295442²−2049895518)/2 = 213090199615.

The remaining pair term Σ p_i times earlier o-sum in (1) can be checked from the following ranges.

    G,A,D₀                 −45686671
    W₁,D₁,...,W₂₀,D₂₀     −369922550
    W₂₁,D₂₁,...,W₂₄₈,D₂₄₈  −44141370
    W₂₄₉                          351
    total                 −459750240

For the second range the summand at j=0,...,19 is

    (249−j)(−2657+82j) + (9940−40j)(−2655+82j).

For the third, j=0,...,227, it is

    (229−j)(−1017+6j) + (457−2j)(−1015+6j).

Adding the fixed L₀ and q_i terms gives

    C₀ = 213090199615 − 459750240 + 1773005 = 212632222380.

Consequently C(P)=C₀+72367126=B and C(Q)=B−1. By §§1–3 no other permutation is legal.

## 5. All links are forced, and the number of exclusions is sharp

In the global free order, every gap between successive members of A,W₁,...,W₂₄₉ contains exactly one D. All these 250 non-D labels switch sides, all D stay right. A link using one moving and one stationary label (G included) cannot survive with the same direction: a D is on the other side of the guard in one of the words relative to that moving label, and G changes sides relative to it. For two moving labels to be consecutive in both words, they must switch sides together. In whichever word puts them on the right, a D lies between them. Between any two successive D appears a moving label which is right in one of the words. Finally the possible stationary link G→D₀ is absent in Q because A is first on its right. This covers every link, including the two interfaces of G. Hence P and Q have no directed link in common.

For a self-contained lower bound, suppose that only G has a nonfull window [l,r], and (l−1)+(500−r)≤124. Sort via permitted adjacent inversions, using a fixed total ratio order with a deterministic tiebreak. Every step is nonincreasing in fee, deletes at most three links, and preserves the window. At termination the sides of G are sorted. If not globally sorted, the only remaining inversion is immediately before G at l or immediately after G at r. In the first case G's natural rank is below l, in the second above r. Thus all terminal words put G at the same clamped natural rank.

If these terminals are not unique their common boundary rank has a shorter side of length s≤124. Compare any two of them. At most s labels leave each side. On the longer side there are at least 499−2s common labels, in the same order. Include G at that side's end of this projection. Among the resulting ≥499−2s links, at most 2s can be spoiled by insertions in the two words combined. Thus ≥499−4s≥3 links survive. Jump directly between the terminals and reverse the second descent. This legal path never replaces all 499 links at once.

The input above achieves the first possible exclusion count, l−1=125. For the general polynomial-magnitude formula and both window endpoints see WEIR.md. Its earlier open interval of 125 to 249 under the finite limits is superseded by this note.

## 6. Score and scope

Give every label base quality 1, all risks zero, and gain 100 exactly to the directed adjacencies of Q, zero elsewhere. The true scores are

    P: 100·500/50400 · exp(−1),
    Q: 100 · exp(−1+1/B).

The large gap in score does not enforce legality; the single lower bound and the integer fee already did that. Conversely, a large barrier to **legal step connectivity** does not imply hardness for an algorithm allowed to construct the two conditional minimizers directly, or to pass through infeasible states.
