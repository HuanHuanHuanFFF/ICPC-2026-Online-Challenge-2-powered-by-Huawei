# SEALED: the maximum-width barrier can be exactly a five-link barrier

Hand proof at the original coordinate limits. For **every even n from 6 to 500**, use no precedence edges and only one release: a designated G cannot start before rank n/2. There are exactly two affordable **labeled** words, P and Q, of costs B and B−1. Their minimum possible maximum width on a legal path is n/2−1, the sharp maximum from KEYSTONE.md and PADLOCK.md. Simultaneously their minimum possible maximum number of broken directed adjacencies is **five**, the greatest compatible with this width by PADLOCK.md §4.

In particular, at n=500 all 249 members on the small side must change together. Five out of 499 real links must change, but no more. A single long binary decision separated by a common right job controls every odd-even choice in a sequence of 496 distinct jobs.

## 1. Integer data

Use m=n/2−2, so 1≤m≤248. Coordinates below are (p,o) with actual output O=2p+o. The shear does not alter determinants [U,V]=p_U o_V−o_U p_V. Take L₀=1 and every q_i=1.

    t=m(m+24.5)+6.5,        k=ceil((9000+t)/711).
    ε=−1,  P₀=711k−2.5         if m is even;
    ε=+1,  P₀=711k+3           if m is odd.
    g=P₀−t.

    G=(g, −70m−67),       release m+2, the only nontrivial window.
    W_i=(25+2m−i,70)      for 1≤i≤2m.
    R=(59k,280k+ε).
    H=(12,69),    L=(1,65).

All jobs are distinct. Write ODD and EVEN for the lists of W with those index parities, each in increasing index order. Set

    P = ODD H |G| EVEN R L,
    Q = EVEN L |G| ODD R H,
    B = C(P) = Σ_{V in P} (p_V(1+Σ_{U before V in P} O_U)+O_V).

The integer g satisfies 8997≤g≤9714 by the parity of t and the ceiling; 13≤k≤108. All coordinates meet the original caps. In particular O_G≥17994−17427>0, O_R≤398·108+1=42985 and p_R≤6372. The free ratio order, strict in all cases, is

    W₁,...,W_{2m}, R, H, L.

Indeed subtracting 2 from every ratio leaves successive landmark ratios 70/25, (280k+ε)/(59k), 69/12, 65. Adjacent determinants exceed one: consecutive W give 70, the last W against R gives 2870k+25ε, R against H gives 711k−12ε, H against L gives 711. All nonconsecutive free pairs also have determinant above one, directly from the same formulas with a larger p for earlier W, or against L. G precedes every free job strictly, with determinant far exceeding one.

For n=500 the numbers specialize to

    m=248, t=67586.5, k=108, P₀=76785.5, g=9199,
    O_G=971,   (p_R,O_R)=(6372,42983),   W_i=(521−i,70) in sheared coordinates.

## 2. Forcing R on the right

First fix G at its release and sort both sides by increasing ratio. For left set S of size m+1 the excess over G followed by all free jobs in ratio order is

    F(S)=Σ_{V∈S}[G,V]+Σ_{U<V, U∉S,V∈S}[U,V],                              (1)

the inversion costs; the baseline need not be feasible. The marginal for adding V to any set T not containing it is

    [G,V]+Σ_{U<V,U∉T}[U,V]−Σ_{Y>V,Y∈T}[V,Y].

Suppose R is selected. Compare its marginal to that of an absent W using T=S without R. Such a W exists because |T|=m<2m. The marginal of R is at least

    8997·3639−2·6372·70 > 31000000,

using only [G,R] and the possible H,L subtractions. An absent W has marginal at most

    9714·70+17427·520+70·496²/2 < 19000000.

Thus any such selection can be improved by more than one. Hence all memberships at or within one of the minimum have R on the right. The marginal comparison made no feasibility assumption at the smaller set T.

## 3. A single scalar sequence for the entire membership cost

Let x_i, x_H, x_L be membership indicators. Put

    v_i=x_i−1/2,      T_j=Σ_{i≤j}v_i,
    c=x_H+x_L−1,      z=x_H−x_L,     |c|+|z|=1,    T_{2m}=−c.

Thus c records whether the final pair is split. Up to a constant independent of all choices, the sorted fee at R on the right is exactly

    F = μ c + z/2 + 864.5 c²
         + Σ_{j=1}^{2m−1} { 70 T_j² − (2z−3c)T_j },                           (2)

where μ=14 for even m and −15.5 for odd m. The count c here can be positive or negative; no split assumption is used in deriving (2).

To verify it, write

    C=(H+L)/2=(6.5,67),      Δ=H−L=(11,4),     V=c C+z Δ/2.
    K=G+(1/2)Σ_i W_i+C=(P₀,0).

Expanding (1) at membership 1/2 for every W and for H,L, zero for R, yields linear prices [K,W_i] and [K+R,H],[K+R,L]. This follows because every other half member contributes its half determinant to the linear price, and R is an unselected earlier job only for H,L. The quadratic terms between two free half-members are minus their ordered determinant times the product of deviations. For the H,L pair the product equals (2c²−1)/4. Its contribution up to a constant is −355.5 c². Thus

    F = −70 P₀ c + [K+R,V] − 355.5 c²
          −70 Σ_{i<j}(j−i) v_i v_j − [Σ_i v_i W_i, V].                       (3)

By the choice of P₀ and ε,

    [K+R,Δ]=4(P₀+59k)−11(280k+ε)=1,
    [K+R,C]−70P₀ = 70·59k −(280k+ε)−5(P₀+59k)+1/2 = μ.

For the rest of (3), summing over gaps gives

    Σ_{i<j}(j−i) v_i v_j = Σ_{j<2m} T_j(−c−T_j),
    Σ_i v_i W_i = −c W_{2m} + (Σ_{j<2m} T_j,0).

Use cz=0 and [W_{2m},C]=1220. The resulting c² coefficient is 1220−355.5=864.5 and the terms linear in T_j combine into 70c−67c−2z=3c−2z. This proves (2).

## 4. Independent gap bounds and all legal orders

Every even T_j is integral and every odd T_j is half-integral. For |d|=2 or 3 the term 70T²−dT is uniquely minimized at zero on the integers and at sign(d)/2 on the half-integers. Any other choice costs at least two more (for half-integers the nearest wrong sign costs |d|).

If c=0, choose z=1 or −1. All the independent minima in (2) are achieved simultaneously: even T=0 and odd T=z/2 force precisely ODD selected when z=1 and EVEN selected when z=−1. The selected member of H,L is then H or L respectively. These are P and Q; their sorted fees differ by one from the z/2 term. No other split membership can have fee ≤B.

If |c|=1 then z=0. Replacing |d|=2 by |d|=3 can lower the independent gap minimum at most 1/2 on each of the m odd gaps; no improvement is possible at even gaps. The gain is at most 124, whereas the additional constant relative to P is at least 864.5−15.5−0.5>848. Thus every nonsplit choice costs more than B. This lower bound did not require the individual gap minima to be compatible with T_{2m}=−c.

Section 2 excludes R on the left. Any inversion within a side costs more than one, so no unsorted word can be afforded at this rank. A G later than its release can slide earlier to its release by adjacent swaps saving more than one. This contradicts the boundary minimum B−1. We have proved exactly the two words in §1.

## 5. Bottlenecks and score

At the guard cut the two sets of m+1 labels are disjoint; both words have R on the right. The direct width is m+1 by retaining the order of the common jobs. The only common directed links are the m−1 internal links of ODD and m−1 internal links of EVEN. All five other links change: in P these are

    last(ODD)→H, H→G, G→first(EVEN), last(EVEN)→R, R→L.

The analogous list for Q has the parities and H,L exchanged. Every legal path must take this same step. With N=n−1=2m+3 the inequality of PADLOCK.md §4 reads D≤3(N−2(m+1))+2=5. Hence it is sharp throughout this maximum-width residue at the exact finite limits.

With base qualities 1 and all risks zero, assign gain 100 just to Q's five new links and zero elsewhere. Then the true scores are 100 n/(n+100N) times exp(−1) for P and 100(n+500)/(n+100N) times exp(−1+1/B) for Q. This is not a runtime claim. Legal paths need this simultaneous membership change, but both endpoints are simple to name or can be constructed from the scalar gap identity.
