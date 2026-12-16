# AMPLIFIER: when the sparse physical-link inverse outgrows signed 128-bit

Pure hand counterexample after H14. SEXTANT.md uses a triangular integral change of coordinates, with determinant one, to convert slot-flow costs to physical link prices. **Unimodular does not imply well-conditioned.** Even the canonical ZIPPER can force a coefficient larger than a signed 128-bit integer for the *actual fee* on the specified sparse coordinate basis. This is not a lower bound for all possible tariffs using more links.

## 1. The script and the input

Take m≥2 and n=5m+1. Start with jobs 1,…,n in order. For i=0,…,m−1 name

    a_i=5i+1,    b_i=5i+2,    c_i=5i+3,    d_i=5i+4,    u_i=5i+5,
    a_m=n.

Perform all the adjacent transpositions

    F_i=(b_i,c_i),      G_i=(d_i,u_i)

on slots, and then perform the long transpositions

    E_i=(a_i,a_{i+1})      for i=m−1,m−2,…,0.

The terminal job n is carried from right to left through all marker slots a_i, and each earlier marker moves right by five. This is a canonical ZIPPER script to its final target. Each short pair begins with signs +,− and becomes fixed. Once the short pairs are done, only the marker slots remain active; the rightmost − job moves left past one + job at a time, over fixed interiors.

The script class includes all disjoint commutations and all intermediate ideals. In particular E_i requires F_i,G_i and, when i<m−1, E_{i+1}. A short pair remains in its two slots for the whole script. Job n can stand only at an a_i.

Take full windows, no DAG, L₀=q_j=1, p_j=10000 for every j, only O_n=50000 nonzero, and B=10¹⁵. One can take Q_j=1 and all link rewards and risks zero. Every order is affordable: the fee is

    C=10000 n+50000 + 500000000 · (n−rank(n)).

Short exchanges do not change this fee, and every E_i adds 2,500,000,000.

## 2. Exactly the distinguished coordinates of SEXTANT

Consider a probability weighting on the orders. Write f_i,g_i,e_i for the short and long event probabilities and M[j,k] for physical directed-link probabilities, using 0 for the start. The distinguished coordinates, after normalizing the total to one, are

    e₀=M[0,n],
    A_i=M[a_i,c_i],     B_i=M[c_i,d_i],       C_i=M[b_i,u_i]     (all i<m),
    D_i=M[u_i,a_{i+1}], H_i=M[d_i,n]                            (i<m−1).

Here C_i is a coordinate, not the total fee. To check that none were added or lost:

* At slot 1 the initial jobs are 1 and n, so the total and e₀ suffice.
* F_i starts after the marker slot. Before the common E_i the only source job there is the + job a_i, and the distinguished target is c_i (−).
* At the boundary between F_i and G_i, both exclusive events precede the common E_i. This is a two-by-two block. Its distinguished links are c_i→d_i and b_i→u_i.
* Between G_i and E_{i+1} there is another two-by-two block, before E_i. Its distinguished links are u_i→a_{i+1} and d_i→n. Here the new − job brought left by E_{i+1} really is n.

This accounts for every event starting at a slot other than 1, hence every branching row. There are 3m events and 2m−1 two-by-two blocks, giving 5m−1 normalized coordinates as required. By SEXTANT §4 they are affinely independent: at fixed mass a triangular change of coordinates from all branch splits, with an interior point given by a positive mixture of all paths.

## 3. An exact doubling recurrence

The following identities hold on each order and hence on its expectations:

    A_i=f_i−e_i.
    B_i=Pr(not F_i, not G_i),         C_i=Pr(F_i,G_i).
    D_i=Pr(not G_i, not E_{i+1}),    H_i=Pr(G_i,E_{i+1})−e_i.

The last line is for i<m−1. For A_i the marker a_i is still at home exactly before E_i; that event requires F_i. For C_i the two short pairs stay where they are, so the link is present even after E_i passes over them both. For H_i the link requires n already at a_{i+1} but not yet carried left through E_i. These are physical link counts, not implicitly rank-tagged transition flows.

Subtract the two complementary corner indicators for each pair of events. Then

    f_i=e_i+A_i,
    g_i=1−f_i−B_i+C_i,
    e_{i+1}=1+e_i−g_i−D_i+H_i
           =2e_i + A_i+B_i−C_i−D_i+H_i.

Holding the other distinguished coordinates fixed, the coefficient on e₀ in e_i is exactly 2^i. No assertion that the coordinates can independently range over [0,1] is needed: affine independence suffices.

The mean fee is

    C_initial + 2,500,000,000 · Σ_{i=0}^{m−1} e_i.

Thus on this basis the coefficient of M[0,n] after eliminating M[0,1]=1−M[0,n] is necessarily

    2,500,000,000 · (2^m−1).

For m=99, n=496, this exceeds 2^128 (already 2,500,000,000>2^31 and the factor 2^99−1>2^98). Even allowing an arbitrary additive constant and using both unnormalized first links, their price **difference** must be this value, and so at least one absolute price exceeds 2^127. The analogous coefficient on the real link A₀ is 2,500,000,000 · (2^98−1), itself also greater than 2^127. A signed 128-bit sparse inverse cannot be guaranteed safe. Floating-point cancellation is a separate concern.

## 4. A tiny tariff using other physical coordinates

There is no corresponding intrinsic blow-up of this particular fee in the full link basis. For i≥1, when job n is at a_i, its preceding job is one of d_{i−1},u_{i−1}. Conversely links from these jobs into n can occur only in that situation. At a₀ the incoming link is the dummy. Therefore

    Pr(rank(n)=a₀) = M[0,n],
    Pr(rank(n)=a_i) = M[d_{i−1},n]+M[u_{i−1},n]      (1≤i≤m).

Multiplying these by 500000000·(n−a_i) and adding the constant from §1 gives a tariff with magnitudes below 3·10¹¹ even if the constant is absorbed into first links. A longer coordinate list can be far safer.

The example rules out trusting a sparse transposed recurrence merely because its forward graph has quadratic size and its pivots are all one. Direct fee pricing in the slot graph avoids this particular issue. No claim here is made about an implementation that does not use the SEXTANT inverse.

