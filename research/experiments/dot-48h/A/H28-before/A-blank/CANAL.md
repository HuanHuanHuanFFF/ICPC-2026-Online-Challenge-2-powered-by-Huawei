# CANAL: finite sharpness of the two-window bound

Hand construction for CF2291A. No DAG, n from 5 through 500, at most two nontrivial windows, each omitting at most h ranks, h≥1. The maximum necessary legal-path jump in directed real links is

    min(n−1,8h−3).                                                          (1)

CROSSTIDE.md proves the upper bound. Here is a matching construction under the **original** integer limits. There are just two legal types; within a type only identical filler jobs can be relabeled. Except in the padded case the two types are literally two labeled words. Some residues need a tie in the two fees; others have fees B,B−1. No feasibility outside the hard budget is used.

This extends the two-sided projection of TURNSTILE.md. It uses the one-sided algebra of HEADWATER.md §§2–5 with changed constants. The details most sensitive to those changes, including both conditional uniqueness claims and every small end case, are below. Notation [·,·] is the determinant on design coordinates (p,o); ⟨·,·⟩ uses actual (p,O). All q_i and L₀ are one.

## 1. Sizes, omissions, padding

Reduce h to min(h,ceil((n+2)/8)); this preserves (1). Write k_L,k_R for the excluded ranks of the release G and deadline H. Use

    n = 5 or 7..9:   use the one-window examples in HEADWATER.md §§2–7;
    n ≥ 8h−5:        k_L=k_R=h;
    8h−9 ≤ n ≤ 8h−6: k_L=h, k_R=h−1.

The first case has priority. There the one-window requirement ceil((n−1)/4) is 1 or 2, as permitted. All remaining cases have k_L,k_R≥1 and at most 63; they differ by at most one. Their complete core size is

    n₀ = 4(k_L+k_R)−2.

When n≤n₀ one may remove up to three anchors to reach n: one midpoint in each family and a final M on the left. Remove the two midpoints first, left before right, then M. The only remaining cases with k_R=1 are n=6 or padded k_L=k_R=1, and n=10 with k_L=2,k_R=1. None needs an omission. For n>n₀ retain every anchor in the core and add d_pad=n−n₀ unrestricted copies of the actual vector E=(10000,30000). Padding occurs only for k_L=k_R=h.

Take G with window [k_L+1,n], H with [1,n−k_R]. Every other job is unrestricted.

## 2. Each working half

Use the following recipe independently with k=k_L or k_R and m=k−1. In its own orientation each half is a **left** selection. For m≥1 let η be 1 if its midpoint was removed in §1, else 0. Set

    b=min(m−1,20),   C=38b,    x=450 if m≤20 else 650,
    z=C+floor(3m/2−19b²/m)−1,       d=z+19−m,
    R_b=b(2b²+9b+1)/12,
    L=x k(k+1)/2−z(m²−1)+3m³+(9m²+m)/2+C m(m+2)−38R_b−ηk²,
    g=floor((9500d−L−9000)/(x+1)),        u=9500d−L−(x+1)g.

The design vectors, in increasing order of o/p, are

    guard G=(g,−z−20),     A=(9500,−x),     D₀=(u,20),
    W_i=(p_i,1),           p_i=2m+2−i,        1≤i≤2m+1,
    D_i=a_i(p_i−1/2,1),    a_i=40 if i≤b else 2,   1≤i≤2m.

Interleave W₁,D₁,W₂,D₂,...,W_{2m},D_{2m},W_{2m+1} after D₀. Omit D_m if η=1. Call D_{2m} the final anchor and W_{2m+1}=Z. The two desired extreme selections are

    S₀ = {A,W₁,...,W_m},           S₁ = {W_{m+1},...,W_{2m},Z}.

For **m=0** use instead

    G=(5998,−2999),   A=(2000,−998),   final anchor=(3,2),   Z=(1,1),
    S₀={A},           S₁={Z}.

For all m the final anchor is (3,2); the design comparison always includes it, **before** the following physical adjustment. Convert each half to actual coordinates O=p+2o. On the left, retain the final anchor as M=(3,8) in actual coordinates, unless removed in §1. On the right always discard its final anchor. Reflect every actual right vector by (p,O)↦(p,6p−O); its guard becomes H. Use only **one** physical Z=(1,3), common to the two halves. Call the remaining non-guard labels of each family native, including M if present. Each half contains 4m+1 native jobs before midpoint removal and before counting M, confirming n₀.

In global increasing ratio order all left natives precede Z and all right natives follow it in reversed local order. G,H are the two extreme ratios. Any E ties Z. The only positive determinant of size one can be ⟨M,Z⟩. Indeed all unadjusted determinants are even, the tilt of M increases its determinant against earlier labels and leaves it below Z; against opposite labels use the decomposition through Z in §5. Its determinant against E is 10000.

## 3. Ranges and the single-half minima

Here and in §4 first use only the design coordinates of one half, including the unadjusted final anchor. For a k-subset S of its free labels in the local order define

    F(S) = Σ_{V∈S}[G,V] + Σ_{U<V, U∉S, V∈S}[U,V].                              (2)

For m=0, the actual vectors before adjustment are (5998,0),(2000,4),(3,7),(1,3). Choosing A costs 23992 in actual excess; choosing Z costs 17994+5996+2=23992. Choosing the final anchor costs at least 41986. Thus precisely S₀,S₁ minimize (2), at F₀=11996.

Hereafter in this section 1≤m≤62. All the identities in HEADWATER.md §§2–5 holding before conversion of outputs are unchanged when every occurrence of 10000 from p_A is replaced by **9500**, including 20000 becoming 19000. For clarity the following checks give the inequalities and uniqueness directly.

Write z=C+1.5m−19b²/m−1−λ with 0≤λ<1. Then

    L=xk(k+1)/2+1.5m³+(5.5+λ)m²+(19b²+76b+0.5)m+z−38R_b−ηk².

Since R_b=Σ_{t=1}^b(b−t+1/2)(t+1), 38R_b is integral and at most 19b²(m+2). Thus L>x k(k+1)/2. We have 0≤z≤730 and 9000≤u≤9650. Through m=20 use z=20.5m−19/m−1−λ; thereafter use z=759+1.5m−7600/m−λ. To see g≤9500 it suffices that d−L/9500≤x+1. On the successive ranges 1..20,21..45,46..62, use d≤408,632,687 respectively, and on the last L>325·46². Lower bounds follow by inserting the lower endpoint in d and upper endpoint in the displayed L, dropping the omission, using λ≤1 and replacing 38R_b by 0 for m≤20 or 62130 otherwise:

    m           d≥          L below          g≥
    2..5        47            15000          900
    6..20      131           286000         2100
    21..60     426          2100000         2975
    61..62     683          2300000         6400

For m=1, z=0,d=18,L=1358−4η,g=356. These bounds give O_G=g−2(z+20)≥0 and its reflection ≤49000. The other largest outputs are at most 48800 for reflected A, 48290 for reflected D₀; later D have p≤4980. The m=0 data likewise fit. Since 9500(z+20)−xg=k·9500+g+u+L>0, G precedes A. The inequality 20/u<1/(2m+1) puts D₀ before W₁, and all other placements follow from the given midpoints.

### Elimination of anchors

For T of size m use the exact marginal

    M_T(V)=[G,V]+Σ_{U<V,U∉T}[U,V]−Σ_{Y>V,Y∈T}[V,Y].

When removing a selected anchor D to form T, an absent W_j with j≥m+1 exists. Let I be 1 if A is absent, 0 otherwise. Call D₀ through D_b large, and set

    p* = u+40b(2m+1−b/2),   β=z−40b≤0,    U=2m²+m+(2m−b)².

Their total vector is (p*,20+40b). Allowing every large predecessor, the sum of preceding W terms ≤2m²+m and preceding ordinary D terms ≤(2m−b)², and dropping all subtractions, gives

    M_T(W_j) ≤ g+p*+I(9500+xk)+U.                                           (3)

If a large D was selected, choose the last such. Later selected o values are ≤2. Hence

    M_T(D) ≥ g o_D+(z+20−2m)p_D.

In fact for Δ=M_T(D)−M_T(W_j) we have **2Δ≥k p_D**, needed again for foreign projections. For m≤20 the p coefficient is ≥18, p*=u+60(m²−1), U=3m²+3m+1. Thus (3) is below 65000, and below 35000 for m≤5. For D₀, 15p_D≥135000 suffices as k≤21. For any other large D, o_D=40 and 40g already exceeds the corresponding bound in (3) for m≥2. For m≥21 the p coefficient is ≥405, using 779−m/2−7600/m−λ and the endpoints; p_D≥940. Since p*=u+1600m−7200≤101650 and U=6m²−79m+400≤18566, (3) is below 181000. Thus Δ≥200p_D here.

Once no large anchor remains selected, remove any selected ordinary D. Since all large anchors are unselected predecessors,

    M_T(D) ≥ 2(g+p*)+(β−2m)p_D+I(19000+x p_D).

Here p_D≤4m+1−2b and 2m−β=m/2+2b+19b²/m+1+λ≤415<x. When I=1, (3) is strictly smaller since g+p*+9500>U+xk. Indeed use p*≥9000, U≤1261 for m≤20, or p*≥1600m+1800 and the displayed quadratic U thereafter. For I=0 it suffices that

    p* > (2m−β)(4m+1−2b)+U.

For m≤20 the right side is at most 21.5m(2m+3)+3m²+3m+1, below 8940+60m². For m≥21 bound it by

    (m/2+42+7600/m)(4m−39)+6m²−79m+400
       = 8m²+69.5m+29162−296400/m < 1600m+1800

by omitting the negative term and checking both endpoints. This excludes every D from any conditional optimum.

### Two separate branches, unique each

When no D is selected let Y_t count selected W through t, s=m+I be their total, and for 1≤t≤2m put

    H_t=2t−1+38 min(t−1/2,b)−ηv_t,     v_t=0,1,2 for t<m, t=m, t>m.

The exact sum (2) is

    (1−I)[G,A]+(g+u+9500I)s+(z+xI)(s+Σ_t Y_t)
                          +Σ_t(t+H_t−Y_t)(s−Y_t).                           (4)

As in HEADWATER.md, a W inversion spans j−i unit gaps, D_i contributes half mass a_i at gap i and full mass afterward against a later selected W. Summing gives H_t. Also Σ p_i over selected W equals s+Σ Y_t.

For I=0 the prefix of S₀ is U_t=min(t,m). Decreasing it one unit costs |t−m|+H_t+1−z. Further units cost more by convexity. Each nonempty layer of U_t−Y_t is an interval spanning m. The displayed unit cost is nondecreasing in t, so the layer average is at least its average on [1,m],

    (3m+1)/2+C−19b²/m−η/m−z > 0.

For I=1 the prefix of S₁ is L_t=max(0,t−m). Increasing by one costs z+x−(t+H_t+m−2L_t), nonincreasing in t. Every nonempty layer of Y_t−L_t spans m. Its average cost is at least that on [m,2m],

    z+x−(4.5m−1+C−η(2m+1)/(m+1)) > 0

since 3m+19b²/m+1<450, by the two ranges of b. This proves both uniqueness claims. Subtracting the S₀ value from S₁ in (4) gives u+(x+1)g−9500d+L=0. In this subtraction the H_t multipliers are t+1 up to m and 2m+1−t thereafter, producing the R_b sum above and −ηk² (see HEADWATER.md §5).

The common minimum is

    F₀=k(g+u+9500)+L+1.5z m(m+1)+Σ_{i=1}^{m−1}(a_i/2)(m−i)².                  (5)

Any other membership costs at least one more in design units.

## 4. Repeated Z and the physical correction

Allow t≥1 selected copies of Z at the end of one half's ordered list, with the other selections native, total k. A discarded final anchor is retained as an unselected dummy for (2). Let Λ be the set of selected large anchors. Then

    2F ≥ 2F₀ + k Σ_{D∈Λ} p_D − R(t−1),     R=2m max(0,x+β).                    (6)

For m=0 take Λ empty, R=0; t can only be one. Otherwise, strip selected large anchors from the last backward. For each, a native W_j with m+1≤j≤2m is missing, since t≥1 and at most m−1 native W were selected. The same marginal bounds give 2Δ≥k p_D even with copies at the end. Then, while t≥2, substitute an absent such W_j for a Z. In M_T(W_j)−M_T(Z) the unselected labels between the two positions and later selected terms can only lower the result. For the earlier contributions use W_j−Z=(p_j−1,0), all large anchors now unselected, and allow A unselected. The difference is at most (p_j−1)(x+β)≤R/2. At t=1 apply §3. For t=0 use 2F≥2F₀ independently.

Write Φ for the true local inversion fee on the projected selection after the actual final-anchor adjustment. Put δ=1 if M is retained on that side, 2 if not (always 2 on the right). Then

    Φ ≥ 2F−δ t.                                                            (7)

An unselected final anchor charged 2 against each Z; this becomes 1 or 0. If selected, the tilt instead increases all its preceding charges. Equality holds for S₀,S₁.

## 5. Excluding foreign selections

Fix G,H at ranks k_L+1,n−k_R and sort the three free intervals. Write C_* for the true fee at global ratio order. Use

    B = C_* + 2F₀,L + 2F₀,R − min(δ_L,δ_R).                                (8)

Here F₀,L and F₀,R mean the two values of (5) or the m=0 value; subscripts after commas designate the family. The budget is positive and below 10¹⁵ by the original caps. Padding cannot occur on an extreme at this budget; the numerical separation, also used to certify the guard ranks, is in §6.

For either side in its own orientation let f be the number of selected foreigners (opposite natives), e the indicator of selecting the physical Z. Keep the natives selected on their own side and project each foreigner X to another copy of Z. Then t=f+e and e_L+e_R≤1. For m≥1 set S=g+p*−(b+1); for m=0 set S=g. The physical excess over C_* is at least the sum over the two sides of

    Φ + f ( S − Σ_{D∈Λ} p_D ).                                             (9)

Here is the pair accounting. In local orientation all native i lie below Z and foreign X above Z. The foreigner's guard charge exceeds the projected one by

    p_G ⟨Z,X⟩ + (p_X−1)⟨G,Z⟩ ≥ g ⟨Z,X⟩.

Native-native inversions and charges involving a selected physical Z required in Φ are present physically. For unselected native i against selected X the true cost is exactly

    ⟨i,X⟩ = p_X ⟨i,Z⟩ + p_i ⟨Z,X⟩.

Charge the copy's ⟨i,Z⟩ and reserve (p_i−1)⟨Z,X⟩ on this side. If i is simultaneously foreign on the opposite side, there one charges ⟨Z,X⟩ and reserves (p_X−1)⟨i,Z⟩, exactly exhausting the pair. Otherwise this is an undercharge. Thus even simultaneous crossings are covered. Using only unselected large D for the reserve gives the coefficient g+Σ_{large unselected}(p_D−1), nonnegative, at least S−Σ_{D∈Λ}p_D. Since ⟨Z,X⟩ is a positive integer this proves (9). Other physical pairs, including padding, need contribute nothing to this lower bound.

For t≥1 use (6),(7),(9), t−1≤f and f≤k. Each side contributes at least

    2F₀−δe + f(S−R−δ) + (k−f) Σ_{D∈Λ}p_D.

In all ranges S−R−δ>2. For m≤20 use p*≥8940+60m² and R≤900m, for m≥21 use p*≥1600m+1800 and R≤1300m. The m=0 case is immediate. For t=0 the simpler 2F₀ bound applies. Thus even one foreigner exceeds (8).

Without foreigners both local excesses add exactly, since Z and any copies of E have the same ratio and there are no cross-family inversions. If neither extreme uses Z the excess is at least 2F₀,L+2F₀,R, too much. When one side uses Z, its selection must be S₁ and the other's S₀: every nonminimal choice costs at least two more by integrality and (7). Thus the only two possibilities are

    P: S₁ on the left, S₀ on the right;
    Q: S₀ on the left, S₁ on the right.

They have excess 2F₀,L+2F₀,R minus δ_L or δ_R respectively, hence fees B,B−1 if M is present, both B otherwise. The only positive determinant of size one could be between M and Z, on different intervals in these words. No internal disorder fits except relabeling E copies.

## 6. Guard and padding checks

The following deliberately loose upper bounds on F₀ follow from (5) using the table in §3, g≤9500, u≤9650 and the explicit z. For the last sum of (5), use 20Σ_{j=1}^{m−1}j² through m=21 and thereafter its value 1098021 at m=62 as an upper bound. At m=21 one can use L<312000 directly.

    m         0        1        2..5       6..20       21       21..62
    F₀ ≤    11996    61000     200000     1300000    1400000    9600000.

The allowance above C_* is below four times the larger F₀. A reversed guard pair alone costs at least 4g_L g_R. For min(m_L,m_R)≤20 this exceeds the allowance by the tables, since the sizes differ by at most one (use the m=21 column at the boundary). When both m≥21 we have z+20≥448 on each side, so the true guard charge is at least 4·2975·(2975+448)>4·9600000. Hence G precedes H. For padding, both sizes agree and a misplaced E before G or after H costs at least 20000g against the respective guard, also greater than the allowance.

Slide G earlier to its release and H later to its deadline. No guard crosses the other; every swap saves at least two by their extreme ratios and the determinant bounds. The fixed-rank minimum already proved is at least B−1, so an affordable word admits no nontrivial slide. This also proves that the earlier fixed-rank analysis omitted no affordable word.

## 7. Broken links

In both words G and H border the sorted central free interval. On each family A and every native W switch from an extreme to the center or vice versa. Two labels switching together on the same family have a separating D whenever both are in the center: D₀ separates A,W₁, and only the midpoint D_m between **opposite** switching groups can be missing between consecutive W. A switcher and a fixed central label cannot retain a directed link; at its own guard the order reverses. Cross-family switchers cannot be adjacent on the opposite extremes, and switchers moving opposite ways cannot stay adjacent across the guards. Z is last on the left extreme in P and first on the right extreme in Q, so its possible links are disjoint.

Within each family every gap of the common ordered anchor list starting with its guard is interrupted in one word by A or a W. This includes the gap to M when present. Without M, the seam from the last common anchor of one side to that of the other is interrupted as well: each family's last W is in the center in one word. On a side with m=0, use the guard as the only common label before the optional M and A as the switcher. Therefore without padding no link survives. With padding, M is present and at most d_pad links survive: M to the first filler, and internal filler links. The link leaving the filler block cannot survive, as the last local W of the right family (or A if m=0) appears there in only one word. Taking the same filler order attains all d_pad common links.

Any legal path between types must therefore change at least n−1−d_pad links at a step (d_pad=0 in the unpadded cases). This is exactly (1). In the n=500,h=63 instance both midpoints are omitted and M is retained, reproducing TURNSTILE.md; TURNSTILE-ABS.md supplies its absolute fee arithmetic.
