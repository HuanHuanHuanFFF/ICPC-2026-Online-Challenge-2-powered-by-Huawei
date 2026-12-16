# PINWHEEL: exact word length on three equal chains

Hand proof after H14, using OCCULT.md. No execution, estimate of solver throughput or submission claim. A physical k-tariff is a constant plus arbitrary prices of consecutive words through length k, not using their positions. The domain is **all stable shuffles** of three independent chains, with no other filters.

## 1. A quarter-turn and just two possible lengths

Let the chains A₁…Aₘ, B₁…Bₘ, C₁…Cₘ each have m≥2 jobs. For a directed pair sum H with coefficients c, set

    D_AB(i,j)=c[A_i,B_j]−c[B_j,A_i]

and define D_AC and D_BC similarly. Comparable pairs only contribute constants. H is nonconstant exactly when some cross difference is nonzero: any cross pair can be placed consecutively and exchanged. Assume this from now on.

For indices in 1,…,m let ī=m+1−i. Define the quarter-turn ρ and matrix R by

    ρ(u,v) = (v̄,u),
    R(u,v) = D_AB(u,v) − D_AC(v̄,ū) − D_BC(v,ū).

**Theorem.** The shortest exact physical word length for H is

    m+1    if  R(q)−R(ρq)+R(ρ²q)−R(ρ³q)=0   at every cell q;
    m+2    otherwise.

There is one independent equation per four-cycle, hence exactly floor(m²/4) independent restrictions on an arbitrary cross-difference table. A fixed center cell when m is odd gives no restriction. Checking the criterion takes O(m²) work without listing any shuffles. No claim is made about explicitly storing a price for every possible length-m word.

At the largest balanced size allowed by n≤500, m=166 and n=498: these thresholds are 167 and 168. Already **width three**, without any wider antichain, permits no exact universal tariff of length≤166 for any nonconstant fee on this family.

## 2. Why only the boundary length needs work

Put h=k−1. For each job its incomparable poset is the other two chains, of size 2m. Two incomparable jobs have all m jobs of the third chain as their common incomparable poset. If h<m then both single-job sizes exceed 2h and the common size is at least h, so OCCULT (2) forces every cross difference to be zero. If h>m there is no common h-context, so the OCCULT equations are empty and exactness follows.

There is a simpler upper construction for k=m+2. Price A,B interactions on their two-chain projection, which has an exact link table by TRIDENT.md. A projected link is a physical word whose endpoints are the two linked jobs and whose interior consists solely of C jobs. Its length is at most m+2. Dummy costs in the projected order can first be absorbed into the projected real-link prices and constant. Repeat with the other two projections. This construction does not require identifying a central core.

## 3. The boundary h=m

For job A_i, the visible poset consists of B and C with total size 2h. The entire core data are the number t of B jobs among the first m visible jobs. Call its potential value f_A(i,t). For a hidden B_j count A jobs among A,C, giving f_B(j,t). For a hidden C_k count A among A,B, giving f_C(k,t). Each t runs from 0 to m. Write

    Q_A(i,t)=f_A(i,t)−f_A(i,t−1),    1≤t≤m,

and similarly Q_B,Q_C. These first differences are unrestricted real numbers: recover the f by summing from an arbitrary value at zero.

For a square hiding A_i and B_j, the common m-context must be the **whole C chain**. In the ideal before either hidden job is inserted, there are i−1 A jobs and j−1 B jobs, then the C context. For the hidden A_i, the first m visible jobs contain exactly j−1 B jobs, or j if B_j is inserted before the context. Similarly for the hidden B_j. The square gives D_AB(i,j)=Q_A(i,j)−Q_B(j,i).

For a square hiding A_i and C_k the common context is all of B. In the view hiding A_i, its count of B in the first m visible jobs drops from m−(k−1) to m−k when C_k is inserted. This gives the negative reflected difference. In the view hiding C_k, the A count increases normally. Finally for a square hiding B_j and C_k, both visible A counts go down on insertion of the other hidden job. In full the equations are

    D_AB(i,j) =  Q_A(i,j) − Q_B(j,i),
    D_AC(i,k) = −Q_A(i,k̄) − Q_C(k,i),
    D_BC(j,k) = −Q_B(j,k̄) + Q_C(k,j̄).                          (1)

There are no other equations: each common invisible context is one fixed chain.

The first two lines determine Q_B,Q_C once Q=Q_A is known. Substitute into the third and set u=k̄, v=j. The result is

    Q(u,v) + Q(v̄,u) = D_AB(u,v) − D_AC(v̄,ū) − D_BC(v,ū) = R(u,v).

On a four-cycle this has a solution exactly when the alternating sum of the four R entries vanishes: choose the first Q arbitrarily and propagate, with the last equation checking that sum. On a fixed cell take Q=R/2. This proves both directions by the sufficiency part of OCCULT.md. Since varying D_AB alone varies R arbitrarily, the disjoint four-cycle tests are independent for unrestricted pair tables.

## 4. Genuine contest-fee examples in both branches

Use full windows, L₀=q_i=1 and B=10¹⁵. Unless stated otherwise p_i=1 and O_i=0. In these examples c_xy=O_x p_y.

* **Shorter boundary.** Let O_i=1 on every A job. Then D_AB=D_AC=1 and D_BC=0, so R is identically zero. The fee varies under across-chain moves. Its exact length is m+1.
* **Longer boundary.** Let O of A₁ alone equal 1, and set p of B₁ to 2. Then D_AB(i,j)=[i=1](1+[j=1]), D_AC(i,k)=[i=1], and D_BC=0. In the orbit (1,1), (m,1), (m,m), (1,m), the R entries are 2,0,−1,0; the alternating sum is 1. Thus m+2 is necessary.

The examples do not require a vanishing budget margin, nonlinear scoring or fine-scale floating-point perturbations.

## 5. Unequal chains: one long chain and two singleton jobs

A different sharp family attains the full even-n universal threshold of HORIZON.md at width three. Take one chain Z₁…Zₘ with m≥2 and free jobs x,y. A singleton in gap a has exactly a Z jobs before it, 0≤a≤m. Two singleton gaps may coincide, in which case their relative order is specified separately. Write Δ_xy=c_xy−c_yx.

For k≥3 all interactions with Z are priceable. A contribution depending only on x's gap can inspect its immediate predecessor: if this is Z_a it knows the gap, and a dummy start means gap zero. If that predecessor is y, use the preceding Z job or the start of the order, by a triple or prefix charge. The construction for y is symmetric. Thus the only residual question is the indicator [x before y].

If Δ_xy≠0, the shortest possible k is exactly

    floor(m/2)+2.                                               (2)

For necessity, whenever m≥2h choose gaps a=0,b=h,c=2h. Compare the three orders given by gap pairs for (x,y)

    (a,b), (b,c), (c,a)     against     (b,a), (c,b), (a,c).

No word of length ≤h+1 sees both singletons: their positions differ by at least h+1. Words with neither singleton have identical totals because the multiset of unordered gap pairs is the same. A word with just one singleton sees only the surrounding Z slots determined by that singleton's gap; a second singleton at this distance cannot change those words. Each singleton has the same gap histogram on both sides. Thus **every** physical word count through length k=h+1 agrees, but x is first among the two in two orders on the left and only one on the right. All other pair contributions cancel. This proves failure when m≥2h, including k=2.

For sufficiency take h>m/2. When the two gap indices a,b differ by at least h, the indicator [x before y] is simply [a<h]: a later x must have a≥h, and an earlier x has a≤m−h<h. Charge that unary function of x's gap everywhere. Correct the remaining cases |a−b|<h with the physical word spanning both jobs. At a nonzero gap difference this word has length |a−b|+2≤h+1, identifies the earlier gap by the first included Z label, and determines both gaps and orientation. At equal gaps, use the consecutive x,y or y,x together with the immediately preceding Z label, or price a prefix of two jobs if the gap is zero. These are available at k≥3. This is enough because m≥2 makes the candidate in (2) at least three.

When Δ_xy=0 a nonconstant contest fee in this family has threshold three by the unary construction and TRIDENT.md. Arbitrary pair objectives can additionally pass the two-letter criterion there.

In particular m=498 gives n=500 and the three-words-versus-three-words trade at gaps 0,249,498 rules out **all lengths through 250** for Δ_xy≠0; length 251 suffices. This is not a statement that a 251-word table is economical. It quantifies the difference between pricing an entire three-chain state space and a single exchange corridor.
