# HEADWATER: the sharp single-window threshold for every 5≤n≤500, within the original integer caps

Hand proof and deterministic formula. Generalizes the single-release witness of SLUICE.md; the larger polynomial coordinates of WEIR.md are **not** used. This note concerns one job with a rank window, every other job unrestricted, and no precedence edges. Links are directed adjacencies between real labels.

**Theorem.** For every 5≤n≤500, the fewest positions the window must exclude in order for a legal path between two legal permutations to require a step changing all n−1 links is

    q = ceil((n−1)/4).

Here “require” means *every* such path has this step. The lower examples use only the release [q+1,n], with precisely two affordable words P,Q at **unequal true fees B,B−1**. Rewards may be taken as 100 exactly on Q's links, all other gains zero, base qualities 1 and risks zero. For n=500 this is a second family, not a change to SLUICE.md's numerical table.

## 1. Necessity and outline

The upper connectivity proof in WEIR.md §2 uses no bounds on the coordinates. Briefly, repeatedly remove any adjacent inversion allowed by the window, using a fixed increasing O/p order, ties broken deterministically. Fees never rise, and each swap deletes at most three links. Terminal words have their free sides sorted and the special job at its natural rank clamped to the window: the only possible inversion left is against a boundary preventing that job from moving toward the natural rank.

If there are different terminals, they have the same boundary rank. Let s be its shorter side length. At most s labels leave each side; the longer side contains at least n−1−2s common labels in the same order. In their projection, including the special job, at most 2s of the links can be spoiled by insertions in the two words together. Thus at least n−1−4s links survive. If the sole window excludes fewer than q positions, then s<q, giving at least one shared link. Join the two terminals directly and reverse the second descent. This proves necessity.

The rest constructs sufficiency. The algebra is first made integral at an exact tie. A single final adjustment then splits the tie by one while protecting against permutations within a side. The variables g,u below are a quotient and remainder, not fitted through a search.

## 2. The two base sizes

First take m=1,...,124 with q=m+1 and n=4q−η, η=0 or 1. For the design stage write jobs as vectors (p,o). Use the usual determinant [U,V]=p_U o_V−o_U p_V. The actual outputs, defined in §6, will be 5p+2o with one exception. Work with the unscaled determinant first.

Set

    b=min(m−1,20),     C=38b,            k=m+1,
    α=floor(3m/2−19b²/m)−1,             z=C+α,
    x=650 for 21≤m≤96,                  x=450 otherwise,
    R_b=b(2b²+9b+1)/12,
    d=z+19−m,
    L=x·k(k+1)/2 − z(m²−1) + 3m³+(9m²+m)/2
         + C m(m+2) − 38 R_b − η k²,
    g=floor((10000d−L−9000)/(x+1)),
    u=10000d−L−(x+1)g.                                           (1)

The jobs, free except for G, are

    G=(g,−z−20) with rank at least q+1,    A=(10000,−x),
    W_i=(p_i,1),       p_i=2m+2−i,             1≤i≤2m+1,
    D₀=(u,20),
    D_i=a_i(p_i−1/2,1),  a_i=40 if i≤b, else 2,    1≤i≤2m.

Omit D_m if η=1. All data are integral, since 38R_b is integral by the sum in §5 below. The free labels have strict increasing ratio order

    A, D₀, W₁,D₁,...,W_{2m},D_{2m},W_{2m+1},                        (2)

skipping any omitted label. The special ratio is smaller still, as verified below.

Take the two words with G at rank q+1 and both sides sorted:

    P left = A, W₁,...,W_m,              Q left = W_{m+1},...,W_{2m+1}.

The right side always contains all the D anchors. The two selected sets are disjoint, and successive members of either set have at least one D between them in (2). The optional missing D_m is between the sets, not within either. Between consecutive D labels there is a non-D label which is on the right in one of the words; the same holds before D₀. Thus no D-D link nor G→D₀ survives. A link with just one changing label cannot survive, and a pair changing sides together has a D between it on the right. All links change.

## 3. Verification of the parameter ranges

We give details to make the finite range proof independent of any enumeration. With 0≤λ<1 write

    z=C+3m/2−19b²/m−1−λ.
    L=x k(k+1)/2 + (3/2)m³ + (5.5+λ)m²
       + (19b²+76b+0.5)m + z − 38R_b − η k².                    (3)

For m≤20, z=20.5m−19/m−1−λ and d=19.5m+18−19/m−λ. For m≥21, z=759+1.5m−7600/m−λ and d=778+0.5m−7600/m−λ. Hence 0≤z≤883 and d>0. Moreover L>x k(k+1)/2: use 38R_b≤19b²(b+3)≤19b²(m+2) and the other positive terms of (3). The first inequality follows also from R_b=Σ_{t=1}^b (b−t+1/2)(t+1). In fact L>x k(k+1)/2+(3/2)m³ by the same bound, since 5.5m²+0.5m>(m+1)².

We have 9000≤u≤9000+x≤9650. For the upper bound g≤10000 it suffices in (1) that d−L/10000≤x+1. Through m=20 use d≤408. On 21..45 use d≤632, on 46..60 use d≤682 and L>325·46², and on 61..96 use d≤747 and L>325·61². For m≥97 use d≤779 and L>225·97²+(3/2)97³.

Here are deliberately loose lower checks using (3). Each d bound uses the low endpoint, each L bound the high endpoint with λ replaced by 1, omission ignored and z≤883 (for 2..5 one may already use z≤103). When m≥21 use b=20 and 38R_b=62130. Then g=(10000d−L−u)/(x+1).

    m range       d at least      L below        g at least
     2..5            47             15000             900
     6..20          131            286000            2200
    21..60          426           2100000            3200
    61..96          683           5300000            2300
    97..118         747           6800000            1400
   119..123         773           7450000             590
   124              778           7580000             420

For m=1, z=0, d=18, L=1358−4η, and g=376. Thus g≥370 everywhere. For clarity on the second row, even the looser estimate x·231+12000+2600+(19·19²+76·19+0.5)20+410 is below 286000.

In particular g x<10000(z+20), from L>0, u>0 and d=z+20−k. This is exactly the comparison making G earlier than A by ratio. Also 20/u<1/(2m+1), giving the placement of D₀ in (2); all the other D ratios in (2) follow from their explicit midpoints.

## 4. No D label can improve the two conditional optima

Fix G at rank q+1 for now. As in SLUICE.md, the sorted excess over G followed by (2) is

    F(S)=Σ_{V∈S}[G,V]+Σ_{U<V, U∉S, V∈S}[U,V]                       (4)

for left set S; here < means (2). These are the inversions. In particular the marginal to add V to a set T not containing it is

    M(V)=[G,V]+Σ_{U<V,U∉T}[U,V]−Σ_{Y>V,Y∈T}[V,Y].

For a proposed exchange of a selected D with an absent W, use T=S without that D. Its size is m. This is just a difference of marginals; no word with that smaller left set has to be feasible.

Call D₀,...,D_b large, the other D ordinary. Define

    p* = u+40b(2m+1−b/2),       β=z−40b,
    U = 2m²+m+(2m−b)²,          I=1 if A is absent from S, else 0.

The large anchors sum to (p*,20+40b). Whenever any D is selected at least one W_j with j≥m+1 is absent. Take such a W. It follows all large anchors in (2). In computing its marginal allow every preceding positive term and drop all subtractions. Even if some large anchors were selected, adding their positive terms is safe. Thus

    M(W_j) ≤ g+p*+max(β,0)k + I(10000+xk)+U.                     (5)

Indeed the large anchors with G contribute g+p*+βp_j and p_j≤k. The sum from all preceding W is ≤(2m+1)·2m/2. The ordinary D terms are bounded by Σ_{i=b+1}^{j−1}2(j−i−1/2)≤(2m−b)². Omission of D_m only helps.

Useful inequalities, directly from (1), are

    0 < 2m−β ≤ 415 < x,       β≤0 for m≤20,      β≤84 always.

In detail, 2m−β=m/2+2b+19b²/m+1+λ. Its upper bounds for the two ranges are 21.5m−38+19/m and m/2+42+7600/m; the latter is convex, so the endpoint checks suffice.

### Large selected anchors

Choose the last selected large anchor D. Later selected labels have o≤2. Thus

    M(D) ≥ g o_D + (z+20−2m)p_D.

For m≤20 the coefficient of p_D is at least 18; for m≥21 it is at least 405 (use 779−m/2−7600/m−λ and the endpoints). The following comparisons make the separation explicit:

* For m≤20, p*=u+60(m²−1), U=3m²+3m+1. The right side of (5) is below 65000, and below 35000 for m≤5. If D=D₀, the p term alone is ≥162000. Any other large D has o_D=40, so g o_D≥36000 for 2..5 and ≥88000 for 6..20. For m=1 the only large anchor is D₀.
* For m≥21, p*=u+1600m−7200. Formula (5) is below 406000 by using k≤125, U≤6m²+m, x≤650 and the displayed bounds. For m=21,22 it is below 100000 by their own sizes. Each large p_D is at least min(9000,40(2m+1.5−20)), hence at least 940 on 21..22 and at least 1100 thereafter. Its p term suffices.

Thus this exchange strictly improves the membership.

### Ordinary selected anchors after large ones are excluded

Take any selected ordinary D. All large anchors are before it, on the right. Here p_D≤4m+1−2b, and

    M(D) ≥ 2(g+p*) + (β−2m)p_D + I(20000+x p_D).                 (6)

If I=1, the net coefficient of p_D is positive. Comparing (6) with (5) needs just

    g+p*+10000 > U + (max(β,0)+x)k.

For m≤20 use p*≥9000, U≤1261, xk≤9450. For m≥21 use p*≥1600m+1800 and U=6m²−79m+400. The right side is at most 6m²+655m+1134, below the left by checking the two endpoints of this range.

If I=0, it suffices that

    g+p* > (2m−β)(4m+1−2b) + U + max(β,0)k.

For m≤20, the right side is at most 21.5m(2m+3)+3m²+3m+1, whereas p*≥8940+60m². For m≥21 the right side is at most

    (m/2+42+7600/m)(4m−39) + (6m²−79m+400) + 84(m+1)
      = 8m²+153.5m+29246−296400/m.

Since 296400/m≥2390, p* exceeds this by at least −8m²+1446.5m−25056, positive at both endpoints and concave in m. This proves the strict comparison.

Removing selected anchors in this manner preserves the choice on A. It follows that any optimum conditional on A has every D on the right.

## 5. Two conditional optima and the exact tie

Let Y_t count selected W through W_t. The total selected W count h is m when A is selected, k=m+1 when A is not. Put

    H_t=2t−1+38 min(t−1/2,b)−η v_t,    1≤t≤2m,
    v_t=0 for t<m,    v_m=1,    v_t=2 for t>m.

With no D selected, (4) is exactly

    F = (1−I)[G,A] + (g+u+10000 I)h + (z+xI) Σ_{i selected W} p_i
        + Σ_{t=1}^{2m}(t+H_t−Y_t)(h−Y_t).                          (7)

Indeed G plus D₀ and possibly A has vector (g+u+10000I,−z−xI). A free W inversion spans j−i unit gaps. An inversion D_i,W_j costs a_i(j−i−1/2), giving half weight at i and full weight through j−1. The omitted anchor, when present in the formula, has ordinary scale 2. Finally Σ p_i on selected W equals h+Σ_t Y_t.

At I=0 the desired prefix is U_t=min(t,m). Decreasing it by one costs

    b_t−z,    b_t=|t−m|+H_t+1.

Further units cost at least as much by convexity. The b_t are nondecreasing, since H_t advances by at least 1 even at an omission. Each nonempty integer layer of U_t−Y_t is an interval containing m: it rises weakly before m and falls weakly afterward. Its average b_t is at least that on [1,m], which equals

    (3m+1)/2 + C − 19b²/m − η/m > z.

The strict margin is at least 1.5−η/m. Thus P is uniquely cheapest in this branch.

At I=1 the desired prefix is L_t=max(0,t−m). Increasing by one costs

    z+x−c_t,     c_t=t+H_t+m−2L_t.

Again c_t is nondecreasing and every nonempty layer of Y_t−L_t spans m. The greatest possible average c_t is on [m,2m], namely

    4.5m−1+C − η(2m+1)/(m+1) < z+x.

For the strict inequality use 3m+19b²/m+1<450≤x: on m≤20 the left side is 22m−37+19/m, and on 21..124 use convexity and both endpoints. Hence Q is uniquely cheapest here.

To check their difference, in (7) the selected p-sums differ by 1−m², with k(k+1)/2 in Q. The W-W inversion cost in Q is mk(2m+1)/2. In the H_t contribution, the change of multiplier is w_t=t+1 for t≤m, and 2m+1−t afterward. In particular

    Σ w_t=m(m+2),       Σ t w_t=m(m+1)²,       Σ v_t w_t=k²,
    Σ (2t−1)w_t=2m³+3m²,
    Σ min(t−1/2,b) w_t=b m(m+2)−R_b,
    R_b=Σ_{t=1}^b (b−t+1/2)(t+1).

Expanding (7) therefore yields

    F(Q)−F(P) = u + (x+1)g −10000d + L = 0

by the quotient and remainder in (1). This is an exact equality of integral unscaled excesses, not a tie within roundoff.

## 6. Actual integer outputs and the unique affordable two words

Take actual data

    O_V=5p_V+2o_V for all V except D_{2m},
    O_{D_{2m}}=5p_{D_{2m}}+2o_{D_{2m}}+1=20.

The last D is always present and ordinary. Before adding the 1 this doubles every pair determinant. The last portion W_{2m},D_{2m},W_{2m+1} has p values 2,3,1 and actual O values 12,20,7. Its adjacent determinants are now 4 and 1: their ratio order is unchanged. With every earlier V the determinant [V,D_{2m}] grew by p_V above the doubled value. Consequently all ordered determinants except [D_{2m},W_{2m+1}] are ≥2.

All coordinates obey the original caps. Indeed the largest p of D_i (i≥1) is at most 40(249−1/2)=9940, so its output is at most 49780; the tilted one is tiny. D₀ has output ≤48290, W_i ≤1247, A has output 50000−2x, while G has output at least 5·370−2(883+20)=44 and strictly below 50000. Take q_i=L₀=1 and set

    B=C(P)=Σ_{V in P} [p_V(1+Σ_{U before V in P} O_U)+O_V],

also for the variants below. This is positive and less than 10¹⁵ by n≤500 and the coordinate caps.

The sorted excess over the actual G-first baseline is 2F(S)+δ(S). Write D*=D_{2m} and W*=W_{2m+1}. By (4),

    δ(S)=−1_{W*∈S}                  if D*∉S,
    δ(S)=g+Σ_{U<D*,U∉S}p_U          if D*∈S.

In fact when D* is selected, only [G,D*] and the earlier unselected terms change. If it is unselected, only the term with W* can change. In particular δ(P)=0 and δ(Q)=−1. By §§4–5 the unscaled excess of any other selected set is at least F(P)+1; its actual sorted fee is at least B+1.

Within sides, sorting any distinct word of the same membership would remove at least one inversion. For P there is no slack. For Q, the sole determinant equal to one is for a pair on opposite sides of G, so the slack of one cannot be used. Finally a word with G later than q+1 could move it left by adjacent swaps to q+1, saving at least two per swap, impossible since B−1 is the minimum there. This proves the two-size claim.

## 7. The two remaining residues and the seed

**n=4q+1, q≥2.** Start with n=4q, append a new unrestricted Z of actual (p,O)=(1,50000), keeping the same release and recomputing B on the appended P. Both appended words preserve their difference, since the extra term at the end is independent of the core order. Moreover their last core jobs are W* and D*, respectively, so the link into Z is different. Any affordable word must end in Z. If the last job X is neither G nor Z, swapping Z and X preserves G's rank and saves

    50000 p_X − O_X + Σ_{Z<Y<X in the word} ((50000−O_X)p_Y+(p_X−1)O_Y)

which is at least two (the only other p=1 is W* with O=7). Every word ending Z has fee at least B−1 by deleting Z. If G itself is last, moving it left by one is allowed and saves at least two: against Z the saving is even larger. It now has some other job last, a case already covered, again impossible. This gives exactly the two extensions.

**Seed n=5.** Use the following actual vectors and release 2 for G:

    G=(8,0),  X=(3,3),  D=(5,6),  Y=(1,2),  Z=(1,5).

The listed order is the increasing ratio order. With G second, choosing X or Y before it has sorted excess 24 or 16+3+4=23 over that baseline. Choosing D or Z costs at least 48 or 40, respectively. With Y before G the right side X,D,Z has successive determinants 3 and 19, and [X,Z]=12. Any later G can move left saving ≥16. Thus the only affordable words, at B and B−1, are X,G,D,Y,Z and Y,G,X,D,Z, sharing no links.

**n=4q−2, q≥2.** Use the n−1=4(q−1)+1 example, including the seed when q=2. Prepend an unrestricted H=(10000,0) to both words, and increase G's release by one. The extra fee is constant. Their old first jobs differ, so the new initial link differs too. H can move left to rank one by adjacent swaps: crossing G only moves G later. Each crossing saves 10000 times the other's output, which is positive except at the seed G. If H does not start first, it must cross at least one positive-output job since G cannot start first. The saving is then more than one, impossible since deleting a leading H recovers the previous instance with its minimum fee. This proves the last residue.

These cases cover every integer in the theorem. The n−1 requirement is about a step between *affordable* words, not a claim that adjacency changes alone furnish a large energy barrier once excess budget is temporarily allowed; see RIPPLE.md for why this distinction matters.
