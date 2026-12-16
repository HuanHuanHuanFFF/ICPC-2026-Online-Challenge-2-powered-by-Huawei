# TIDALLOCK: the third restricted label suffices for the full 8h jump

A hand construction entirely inside the original CF2291A integer bounds. Links here are directed adjacencies of real labels only. The *necessary jump* between two legal words is the minimum, over paths of legal words between them, of the maximum number of old links lost in one step. No restriction on the number of steps.

**Theorem.** For every 5≤n≤500, h≥1, no precedence arcs, windows each excluding at most h ranks:

* With at most two nontrivial windows the worst necessary jump is min(n−1,8h−3), by CROSSTIDE.md and CANAL.md.
* With at most **three** it is min(n−1,8h). This is already the answer for arbitrarily many windows.

For the latter upper bound there is nothing to prove if n−1≤8h. Otherwise every job permits the central interval [h+1,n−h]. Sort it by increasing O/p with deterministic tie order, using adjacent inversions at no fee increase and losing ≤3 links per step. Two such words have at least n−4h common center labels in the same order, whose projected links are spoiled by at most 4h insertions altogether. Their direct distance is at most 8h, proving the claim. When n≤8h−2 the two-window lower examples already suffice.

The rest gives the **three-window** construction for

    n≥8h−1,      1≤h≤62,       m=h−1.

In particular every size 8h−1 or 8h has a full-link obstruction that cannot be obtained with two such windows. At n=500 and h=62 the exact jump rises from 493 to 496. These are statements about paths under the actual fee constraint, not measured solver outcomes.

## 1. The mechanism

All q_i=L₀=1. For any jobs i,j use ⟨i,j⟩=p_i O_j−O_i p_j. Relative to increasing O/p order, the true fee excess is the sum of these nonnegative ordered determinants over inverted pairs. Equal ratios may be ordered freely.

Put one release G at [h+1,n], one deadline H at [1,n−h]. Each side has an inactive and an active h-subset of its own native labels. Use a third window [h+1,n] on the right terminal Y; all remaining windows are full. The two terminals and middle fillers have actual (p,O)

    left X=(7,13),        right Y=(5,9),        E_a=(6a,11a).

Use w=max(1,n−8h) distinct filler labels, each a≥3 with Σa=K=1665; for example take the first w−1 values 3 and assign the remainder to the last. This works even at w=492; p≤9990. Their common ratio is strictly between Y and X:

    ⟨Y,X⟩=2,           ⟨Y,E_a⟩=⟨E_a,X⟩=a.

Activating a side selects its own terminal instead of a different group of natives. The **local** fee, before cross-family and filler terms, falls by 1666 on that side. A single activation pays back 1665 in fillers and 2 against the other terminal: it is too expensive by exactly one. Simultaneous activation pays each filler charge but pays the terminal inversion of 2 only **once**. Thus both-active ties neither-active. A one-unit premium is useful here, not a rounding effect.

What must be proved is that no other selection, including outsiders using the opposite extreme, can do as well. The third window matters precisely there: Y may not occupy the left extreme. X has no such restriction; the proof pays explicitly for moving X to the right.

## 2. Complete input table

Each family is specified in a local orientation with a left extreme. Right local vectors (p,O) are turned into physical data by reflection (p,4p−O), and that family's order is reversed in the physical word. These two operations together preserve pair prices. In the following the letter G on either side means its own local guard; the right one becomes H physically.

Mark omissions as follows: remove one anchor on the left if n≤8h, and one on the right as well if n=8h−1. Let η be 1 on a side with the omission, 0 otherwise.

### 2a. m=0

Use these actual local vectors in the listed order, dropping D when η=1:

    left:   G=(2876−8η,0),    A=(100,14),   D=(13,23),   X=(7,13);
    right:  G=(2714−8η,0),    A=(100,12),   D=(13,27),   Y_local=(5,11).

The inactive set is {A}, the active one the terminal. In the local sorted selection fee (defined in §3), A costs 14g or 12g with g the local guard price. On the left X costs 13g+1202+8(1−η); on the right Y costs 11g+1040+8(1−η). Each difference is −1666 as intended. A retained D costs at least 23g or 27g, respectively. This establishes the one-sided claims for this case.

### 2b. m≥1

The following formulas use the gap sum in HEADWATER.md §5. They are included explicitly because the offsets, determinant scale, last anchors and one terminal are different. Write k=m+1=h. Use P=7 on the left and P=6 on the right. Set

    b=min(m−1,20),    C=38b,    x=450 for m≤20 and 600 otherwise,
    z=C+floor(3m/2−19b²/m)−1,   β=z−40b,   d=z+19−m,
    R_b=b(2b²+9b+1)/12,
    L=x k(k+1)/2−z(m²−1)+3m³+(9m²+m)/2+C m(m+2)−38R_b−ηk²,
    L_P=L+(P−1)(z+xk),
    T=−β−x+5m−2b−2η,
    t₀=−278 on the left,    t₀=−276−T on the right,
    g=floor((10000d−L_P+t₀−9000)/(x+1)),
    u=10000d−L_P+t₀−(x+1)g.

For the design use coordinates (p,o) with local O=p+6o. Write [U,V]=p_U o_V−o_U p_V for the unscaled determinant, so ⟨U,V⟩=6[U,V] locally. Begin with

    G=(g,−z−20),        A=(10000,−x),        D₀=(u,20),
    W_i=(p_i,1),         p_i=P+2m+1−i,           1≤i≤2m+1,
    D_i=a_i(p_i−1/2,1),  a_i=40 for i≤b, else 2,   1≤i≤2m.

Omit D_m if η=1. In order after G,A,D₀ interleave W₁,D₁,...,W_{2m},D_{2m},W_{2m+1}. The first comparison table, called **virtual**, uses these data without the next changes. For the actual local table replace

    D_{2m}  by (p,O)=(13,23) on the left, (13,27) on the right;
    W_{2m+1} by (p,O)=(5,11) on the right only.

Thus in actual design coordinates the final anchors have o=5/3 and 7/3 respectively, both p=13. Terminal W_{2m+1} is X or local Y. The local order is still strict: the last triples in actual (p,O) are

    left    (8,14), (13,23), (7,13);
    right   (7,13), (13,27), (5,11).

In the physical ratio order every left nonterminal native precedes Y, then come all fillers, X, and every right nonterminal native. G,H are the extreme ratios. The two side sets are

    S₀={A,W₁,...,W_m},           S₁={W_{m+1},...,W_{2m+1}}.

A native means any job of the side except its guard, **including** its terminal. Each side has 4h−1−η natives in both cases m=0 and m≥1, giving n jobs after adding the two guards and w fillers.

## 3. Target words and arithmetic bounds

At fixed G,H ranks h+1 and n−h sort the three remaining intervals by physical ratio. Take word P₀ with S₀ on both extremes, P₁ with S₁ on both extremes. All unused jobs belong to the center. The third window is respected. Use as budget **B the true fee of P₀**, i.e.

    B=Σ_{V in P₀}(p_V(1+Σ_{U before V}O_U)+O_V).

This is independent of filler tie order and below 10¹⁵ by the original caps.

The local excess for a selected h-subset S, in local increasing order excluding its guard, is

    Ψ(S)=Σ_{V∈S}⟨G,V⟩ + Σ_{U<V, U∉S, V∈S} ⟨U,V⟩.                            (2)

This does not charge the other family or fillers. Set B_s=Ψ(S₀) on side s. Thus B=C_*+B_L+B_R, where C_* is the unconstrained global ratio-sorted fee. We shall establish for **actual** local data

    terminal absent:   Ψ≥B_s,         equality only S₀;
    terminal present:  Ψ≥B_s−1666,    equality only S₁.                       (3)

Here are range checks for §2b and later estimates. They are given through m=62 though only 61 is needed. Write z=C+1.5m−19b²/m−1−λ, 0≤λ<1. Then

    L=x k(k+1)/2+1.5m³+(5.5+λ)m²+(19b²+76b+0.5)m+z−38R_b−ηk².

The identity R_b=Σ_{j=1}^b(b−j+1/2)(j+1) gives integrality of 38R_b and 38R_b≤19b²(m+2); in particular L>x k(k+1)/2+1.5m³. For m≤20, z=20.5m−19/m−1−λ; for larger m use z=759+1.5m−7600/m−λ. Thus 0≤z≤730, β≤0, and 0<2m−β=m/2+2b+19b²/m+1+λ≤415. Also T<0: for m≤20, T=3m+2−β−450−2η and −β≤352; thereafter use 2m−β≤415 and 3m−40≤146. Hence −278≤t₀≤324.

The remainder gives 9000≤u≤9600. For g≤10000 it is enough that d−L/10000≤x+1, since L_P−t₀>L. On 1..20,21..35,36..45,46..55,56..62 use d≤408,579,632,668,687 respectively and the preceding lower bound on L. For the other direction:

    m           d≥       L below     L_P−t₀ below     g≥
    1           18         1359           7040        360
    2..5        47        15000          32100        950
    6..20      131       286000         346000       2100
    21..45     426      1150000        1330000       4800
    46..62     635      2100000        2340000       6600

These use the low endpoint for d and high endpoint in L with λ≤1, omission ignored, 38R_b dropped up to m=20 and equal to 62130 thereafter. For 2..5 use u≤9450 and more precisely L_P−t₀<15000+6(103+2700)+278=32096. For m=1, L=1358−4η. Thus g−6(z+20)≥0: in 6..15 use z≤306 and in 16..20 use d≥328 giving g≥6400. Reflected guard outputs are at most 34500. All other data fit as well: reflected A has O≤33600, D₀ has price ≤9600, and D_i with i≥1 have p≤5220. In each half G precedes A since

    [G,A]=10000(z+20)−xg = 10000k+g+u+L_P−t₀>0.

D₀ precedes W₁ by 20/u<1/(2m+P). The other ratio comparisons follow from the midpoints and the displayed final triples.

## 4. One-sided proof: elimination of anchors

Here m≥1. We also allow a multiset of t≥1 selected copies of the local terminal, with other choices native, total k. Treat copies as consecutive final labels. With t=0 the single unselected terminal may still be included, as it adds no term to (2).

For T' obtained by removing one selected anchor D, compare unscaled marginals in **actual** coordinates:

    M(V)=[G,V]+Σ_{U<V,U∉T'}[U,V]−Σ_{Y>V,Y∈T'}[V,Y].

Use I=1 if A absent and 0 otherwise. Some W_j with j≥m+1 is missing; if t≥1 a nonterminal such W is missing. Call D₀,...,D_b large and put

    p* = u+40b(2m+P−b/2),             U'=2m²+m+(2m−b)²+6m+1.

The total large vector is (p*,20+40b). By allowing every positive earlier term and dropping all subtractions,

    M(W_j) ≤ g+p*+I(10000+x(m+P))+U'.                                         (4)

Indeed the guard and large anchors give g+p*+β p_j. The virtual preceding W terms sum to at most 2m²+m and ordinary D terms to at most (2m−b)². At a changed terminal reducing its p by one adds at most 2m from preceding W and 4m from ordinary D. The modified final D contributes 8/6 rather than the virtual 1 when preceding the terminal. Thus the allowance 6m+1 suffices.

If any large D is selected remove the last one. The m other selections later than it have total o at most 2m+1/3 (at most one right final anchor, terminal copies with o=1). Consequently

    M(D) ≥ g o_D+(z+20−2m−1/3)p_D.

For Δ=M(D)−M(W_j) the following quantitative bound holds:

    Δ ≥ k p_D/3 > 278.                                                      (5)

For m≤20 the p coefficient is ≥17+2/3, p*=u+60(m²−1)+40b(P−1), and U'=3m²+9m+2. The right side of (4) is below 72000, below 38000 through m=5. D₀ has p≥9000, so even after subtracting k p_D/3 its p term suffices. For other large D, g o_D=40g already suffices, using the g table starting at m=2. Their p is at least 380 and k≥3. For m≥21 the p coefficient is ≥404, since z+20−2m=779−m/2−7600/m−λ. Each large p is ≥1140, while p*≤106400, U'≤18939 and (4) is below 187000. This proves (5).

After all large anchors are unselected take any ordinary D. Then

    M(D) ≥ o_D(g+p*)+(β−2m−1/3)p_D+I(10000 o_D+x p_D).

In particular o_D≥5/3. We claim **Δ>278** again. The following estimates include the margins because a bare strict inequality would not be enough for the absent-terminal claim.

* For I=1 the net coefficient of p_D is positive. It suffices that (2/3)(g+p*+10000)−U'−x(m+P)>278. For m≤20 use p*≥8740+60m²+200m and U'=3m²+9m+2. For m≥21 use p*≥1600m+5800 and U'=6m²−73m+401. The lower bounds are at least 37m²−326m+9341 and −6m²+539m+5932, respectively.
* For I=0 and the final anchor, it suffices that (2/3)(g+p*)−13(2m−β+1/3)−U'>278. Through m=20 use 2m−β≤21.5m and the same quadratic bounds. For m≥21 use p*≥39400, 2m−β≤415 and U'≤18939.
* For I=0 and other ordinary D use o_D=2 and p_D≤4m+2P−1−2b. Through m=20 the sum (2m−β+1/3)p_D+U' is at most (21.5m+1/3)(2m+15)+3m²+9m+2. For m≥21 it is at most

      (m/2+42+1/3+7600/m)(4m−27)+6m²−73m+401
           ≤ 8m²+83m+29658.

  Both are below p*−278 by the preceding bounds (in the last case check the two endpoints).

Thus every selected anchor can be stripped by these exchanges. For a native subset with at most one terminal, the first exchange alone saves **more than 1668** in actual fee. In particular a terminal-absent selection with a D cannot exploit the fact that the exchange might insert the terminal: even the lower minimum in (3) is only 1666 below B_s.

## 5. The two native optima and the missing-terminal check

Assume no D selected. First take the virtual data of §2b and write F for (2) in design units. Let Y_j count selected W through W_j, with s=m+I selected in total. For j=1,...,2m define

    H_j=2j−1+38 min(j−1/2,b)−ηv_j,    v_j=0,1,2 for j<m, j=m, j>m.

Then

    F=(1−I)[G,A]+(g+u+10000I)s+(z+xI)(Ps+Σ_j Y_j)
                            +Σ_j(j+H_j−Y_j)(s−Y_j).                           (6)

Indeed the selected p-sum is Ps+ΣY_j. Every W inversion spans unit gaps at price one per gap; an unselected D_i contributes half its weight to gap i and full weight after i against later selected W, producing H_j. This is the HEADWATER.md §5 calculation with price offset P−1.

For I=0, decreasing the prefix min(j,m) of S₀ by one costs

    |j−m|+H_j+1−z.

This is nondecreasing in j. Every nonempty layer of prefix loss is an interval spanning m, so its average cost is at least that on [1,m], namely (3m+1)/2+C−19b²/m−η/m−z>0. Further units cost more by convexity. Thus S₀ is uniquely cheapest.

For I=1, increasing the prefix max(0,j−m) of S₁ by one costs

    z+x−(j+H_j+m−2 max(0,j−m)).

This is nonincreasing. Each nonempty layer spans m, so its average cost is at least that on [m,2m], which equals

    x−3m−19b²/m−λ + η(2m+1)/k > 0.

Thus S₁ is uniquely cheapest here. **If the terminal is absent** in this branch, the first such layer includes j=2m, hence covers all [m,2m]. Any extra earlier positions have positive costs, and every further nonempty layer has positive total. Its penalty above F(S₁) therefore exceeds 278: on 1..6 use the average >350 and k≥2, on 7..20 use >46 and k≥8, on 21..62 use >170 by convexity of 3m+7600/m and the endpoints. This extra check is essential when the virtual optima do not tie.

Subtracting the S₀ value from S₁ in (6) gives

    F(S₁)−F(S₀) = u+(x+1)g−10000d+L_P=t₀.

For example H_j has difference multiplier j+1 up to m and 2m+1−j thereafter, giving the R_b and η terms in L, while the offset in selected p contributes exactly (P−1)(z+xk). The base value is

    F(S₀)=k(g+u+10000)+L_P−t₀
             +z(1.5mk+(P−1)m)+Σ_{i=1}^{m−1}(a_i/2)(m−i)².                      (7)

Now restore the actual data. If the terminal is absent, Ψ=6F, so its minimum B_s=6F(S₀) is unique by t₀≥−278 and the previous paragraph. If the terminal is present on the left, Ψ=6F+2 by the change in the final anchor's inversion. On the right, changing the terminal from (6,12) to (5,11) adds 6o_U against every earlier unselected U including G. In the I=1 branch the sum of those o_U before the anchor change is

    −z−20−x+20+40b+2(2m−b−η)+m = T.

In the I=0 branch it is T+x+1 instead. The right final anchor charge after the terminal change was 18 and becomes 8, so the total correction on the right is 6T−10 for I=1 or 6(T+x+1)−10>0 for I=0. Hence with terminal present the unique minimum is S₁, at

    B_L + 6(−278)+2 = B_L−1666,
    B_R + 6(−276−T)+6T−10 = B_R−1666.

Together with §4 this proves (3).

## 6. Extra copies

For the outsider argument repeat the local terminal t≥1 times, all copies selected, with the remaining selections native and total k. Let Λ be the set of selected large anchors. Then

    Ψ ≥ B_s−1666 + 2k Σ_{D∈Λ} p_D − R(t−1),      R=6(m+1)(x+β).               (8)

For m=0 take Λ empty and R=0. Otherwise first strip large D by (5), at actual savings at least 2k p_D each. With t≥2 replace one copy at a time by an absent native W_j, m+1≤j≤2m. Such a W exists since at most m−1 native W are selected. In the unscaled marginal difference M(W_j)−M(terminal), intervening unselected contributions and later selected subtractions only decrease the difference. For the common earlier terms use W_j−terminal=(p_j−p_terminal,0), all large anchors unselected, and allow A unselected. The difference is bounded above by (p_j−p_terminal)(x+β)≤R/6. At t=1 use (3). This proves (8). For t=0 use Ψ≥B_s directly.

## 7. Projection with two different terminals

G,H are for now at the stated ranks and the free intervals sorted. Y is barred from the left extreme. Call each selection of an opposite native or a filler on an extreme an **outsider** on that side. Project each outsider to a copy of that side's own terminal. All selections of own natives remain. Let f_s be the number of outsiders, t_s the projected number of terminals on side s, so t_s−1≤f_s, f_s≤k. The local Ψ_s now refers to this projection, not including the other family or fillers.

Use physical coordinates and put

    U_i=2p_i−O_i for left i,           V_j=O_j−2p_j for right j.

In particular U_X=1, V_Y=−1. For any left native i one has p_i≥7 and U_i≥1; if i≠X then U_i≥2 and U_i/p_i≥3/13. For a right native j≠Y, either p_j≥7 and V_j≥1, or j is the final D with (p_j,V_j)=(13,−1). For large D on either side the corresponding U or V equals p_D−6o_D in its local design, positive and at most p_D. We claim the physical excess over C_* is at least

    Ψ_L+Ψ_R − 2 + Σ_{s=L,R} f_s ( S_s − 2Σ_{D∈Λ_s} p_D ),                    (9)

where for m≥1

    S_L=2(g_L+p*_L)−12(20+40b),
    S_R=2(g_R+p*_R)+12β.

For m=0 set S_L=2g_L, S_R=4g_R and Λ_s empty. Here g_L,g_R are local guard prices, not outputs.

### Guard and native charges

A right native j≠Y used on the left costs against G more than the copy of X by

    p_G(V_j+1)+(p_j−7)U_G ≥ 2g_L.

Indeed U_G≥g_L and in the exceptional V_j=−1 case p_j=13. A left native i used on the right similarly costs more against H than Y by

    (p_i−5)V_H+(U_i−1)p_H ≥ 2V_H.

For fillers E_a on the left the analogous difference is g_L(1−a)+(6a−7)U_G≥2g_L; on the right it is (6a−5)V_H+(a−1)p_H≥2V_H. Local inversions among native labels required by Ψ_s are present physically, since selected own natives precede all unselected own natives in local orientation. A projected extra copy is handled next.

### A cross-family pair can be charged on both sides

Let i be any left native and j a right native other than Y. All such pairs have i earlier in ratio order. If j is used on the left and i not used there, their physical inversion is required; it pays ⟨i,X⟩ in the left projection. If i is used on the right and j not used there, this inversion is likewise required and pays ⟨Y,j⟩ there. The two charges can occur simultaneously. Even after deducting **both**, its remaining value is

    Z_ij=⟨i,j⟩−⟨i,X⟩−⟨Y,j⟩
        =(p_i−5)V_j+(p_j−7)U_i+p_i−p_j
        =(p_i−5)(V_j−1)+(p_j−7)(U_i−1)+2p_i−12.                               (10)

When V_j≥1 this covers 2U_i if i is a large D and 2V_j if j is a large D, **simultaneously** when both are large. In fact 2p_i−12≥2U_i if i is large; then p_i−5≥3 and V_j≥3 for large j, so the first term also covers 2V_j. If only j is large, p_i−5≥2 and 2p_i−12≥2 suffice. For the exceptional j, (10) is 6U_i−8. This is ≥2U_i for U_i≥2. The one possible shortfall, i=X, is exactly two. There is only one such physical pair, explaining the single −2 in (9).

A pair with j=Y does not require this argument: Y cannot be selected on the left, and a copy on the right would charge ⟨Y,Y⟩=0 there. For any pair used only once, deducting the second nonnegative charge in (10) was conservative.

### Fillers as outsiders

For an E_a used on the left and an unselected native i≠X the surplus against i beyond its copy charge is

    ⟨i,E_a⟩−⟨i,X⟩=(1−a)p_i+(6a−7)U_i ≥ 2U_i,

using a≥3 and U_i/p_i≥3/13. With i=X no charge is required. On the right for unselected j≠Y the surplus is

    ⟨E_a,j⟩−⟨Y,j⟩=(6a−5)V_j+(a−1)p_j.

This is ≥2V_j for V_j≥1, and equals 7a−8>0 for the exceptional j. With j=Y no charge is needed.

Thus for each outsider the guard surplus plus twice U or V of all unselected large D is available. With no large D selected these lower bounds are exactly S_L,S_R as stated: V_H=g_R+6(z+20) for m≥1. Each selected large D can withhold at most 2p_D. Discarding all other physical charges proves (9).

### Numerical margin and consequence

For m≥1 both S_s≥2(g_s+p*_s)−12(20+40b). For m≤20, β≤39−19.5m, hence

    S_s−R ≥ 14786+237m²−2897m+2g_s > 3334,

using p*≥8740+60m²+200m. For m≥21 use β≤−70, p*≥1600m+5800 and g≥4800. Then

    S_s−R ≥ 3200m+2g_s+1760−3180(m+1)>3334.

The bounds of §2a give the same strict separation for m=0. Combining (8) and (9), using t_s−1≤f_s and k≥f_s, every word with at least one outsider costs strictly more than C_*+B_L+B_R. This includes filler selections, and in particular excludes X going to the suffix even though it is structurally free.

## 8. Only the two types are affordable

Without outsiders the two local terms add exactly except for the filler and terminal inversions. Writing e_L,e_R for whether the respective terminal is selected, these extra charges are

    K(e_L+e_R)+2(e_L+e_R−e_L e_R).

Indeed all nonterminal natives stay on their own side of the middle ratio gap, and the Y,X inversion occurs precisely when at least one is selected. By (3) the least excess **over B** is

    (K−1666)(e_L+e_R)+2(e_L+e_R−e_L e_R)
      = e_L+e_R−2e_L e_R.

This is zero at 00,11 and one at 01,10. Equality on either affordable type requires the unique local selections S₀,S₀ or S₁,S₁. Since both cost exactly B, internal disorder at any positive determinant is impossible; the only ties are among fillers.

It remains to justify guard ranks. The following bounds follow from (7) and §3. For m≤21 use 20Σ_{i=1}^{m−1}i² for its last sum, then use the endpoint values at m=45 or 62 bounded respectively by 500000 and 1098021. In particular

    m        0        1        2..5       6..20       21..45       46..62
    B_s/6 ≤ 7000     67000    220000     1340000      5450000      9900000.

If H precedes G each filler must precede G or follow H. The corresponding fee is at least min(⟨G,E_a⟩,⟨E_a,H⟩). For m≥1 these lower bounds sum to at least

    K(5 min(g_L,g_R)+36(z+20)).

This already exceeds B_L+B_R through m=45 by the table and the lower bounds on g (for 21..45 use z+20≥448). In 46..62 add the reversed-guard charge ≥2g_Lg_R to get the same strict conclusion. At m=0 the filler bound ≥11K min(g_L,g_R) suffices directly. Thus G must precede H.

Slide G left to its release and H right to its deadline. No guard crosses the other; the extra release on Y remains satisfied, since a right-moving H starts strictly after G and any Y passed stays after G. Every actual slide saves positive fee. Therefore any affordable word must already have these guard ranks, or it would yield a fixed-rank word below the proven minimum B.

## 9. Link count

Except for the filler permutations, there are only the two words P₀,P₁. Both guard ranks are fixed. The extremal native sets of a side are disjoint between words. On each side the guard and retained D anchors remain in a common increasing central projection. Every such gap is interrupted in at least one word by A or W. Two labels switching together from the same extreme to the center have a separating D in the center, since the optional missing D_m lies between *different* switching groups. A switcher cannot keep a directed link with a fixed anchor; at its guard it changes sides. Opposite families cannot share an extreme.

The final-anchor-to-filler gaps have different contents as well. In P₀ the center has Y immediately before the fillers and X immediately after, while in P₁ it has neither terminal there. In the m=0 cases a missing final anchor simply leaves A before or after the central gap on its own family in P₁, while A is on an extreme in P₀. The links to fillers still differ. Hence the only possible common links are internal to the w fillers, at most w−1, and these all survive with identical filler order.

Any legal path between the two types has a step losing at least n−w=min(n−1,8h) links. This attains the claimed upper bound at every remaining size. No statistics, solver runs or external data are used in this result.
