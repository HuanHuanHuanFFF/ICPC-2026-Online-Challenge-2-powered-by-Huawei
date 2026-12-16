# FLASHLOCK: the joint width/link frontier at a prescribed single window

Hand proof. There are n≥5 labeled jobs. One job G has any rank window [l,r], the other N=n−1 jobs are unrestricted, and there are no precedence constraints. Each p is positive, the output O is nonnegative, and the full true fee must not exceed the budget. For a pair of distinct legal permutations define

* W: the least possible largest **prefix width** of a step on a legal path between them. Step width is the maximum number of missing old labels at an equal-length prefix.
* D: the least possible largest number of **deleted directed real adjacency links** of a step on a legal path between them.

The paths need not be the same. They need only stay affordable and obey the window; there is no monotonicity requirement on score or fee.

**Theorem.** Let Q={l−1,r−1} and s(q)=min(q,N−q). The possible widths are all integers

    1 ≤ w ≤ max(1, min(floor((N−1)/2), max_{q∈Q} s(q))).

For a prescribed such w, the maximum D at W=w is the maximum over q∈Q with s(q)≥w of

    D(q,w)=N−(q−3w)₊−(N−q−3w)₊−2(3w−N−1)₊,                                   (1)

where u₊=max(0,u). If there is no such q the only possible width is one and the answer is three. In particular when placement and size of the window are free the exact frontier at each 1≤w≤floor((N−1)/2) is

    max D for W=w   =   min(6w, N, 3(N−2w)+2).                                (2)

The upper bounds hold under the original restrictions. The lower construction uses integer p,O of polynomial magnitude, **not** necessarily within the contest's finite caps. It has only two legal words of unequal fee. See PADLOCK.md, SEALED.md and LOCKSTEP.md for several sharp classes with the original ceilings.

## 1. A nonexpanding projection onto one cut

Use one total order ≺ by increasing O/p and then a fixed label tie order. Sorting any unrestricted interval by adjacent inversions never increases the fee. A swap of adjacent labels has width one and breaks at most three links.

If G's natural rank in ≺ lies strictly inside [l,r], all words descend to the same sorted word. At a terminal, an inversion immediately before G would require G at l, and then G is strictly later than its natural rank because no label following it on the sorted right can be smaller. An inversion after G yields the opposite contradiction. The boundary cases, including a fixed G, deserve a stronger projection.

Suppose G's natural rank is at most l. Set

    q=l−1,         U={all free labels preceding G in ≺},         |U|≤q.

For an arbitrary legal word, let T be its **first q labels**, not the possibly larger set of labels before G. Define the projected word by sorting the following left and right sets and placing G between them:

    left = first q labels of T∪U in ≺,     right = all remaining free labels.

This word is affordable. Moreover the map can be realized from the original word by nonincreasing-fee steps, each of width one and breaking at most four links:

1. Sort T and the intervening interval J between T and G separately. If J still contains a member of U, exchange its first job with the last job of T, then sort both intervals again. This is an adjacent inversion since |U|≤q and a low label remains outside T. Repeat until J contains no U. Each repetition inserts a member of U and drops the current greatest member of T.
2. Slide G left across J to rank l. Every crossed label follows G in ≺.
3. Sort everything right of G. While a member of U remains there, swap the last left label and first right label **across** G and sort both sides again. This distance-two exchange replaces an inverted triple by its sorted order; all three original pair contributions weakly decrease. It has width one and breaks at most four links. In particular no intermediate crossing of the guard through a forbidden rank is needed.

These steps retain exactly U and the smallest q−|U| elements of the original T outside U on the left. Empty intervals, including q=0, require no special actions. If the natural rank is at least r, apply the symmetric construction using a fixed suffix. Equivalently reverse the ordering and negate every output, and reverse the tie order; this preserves fee differences because each pair adds a fixed constant, and signed outputs in that proof are harmless.

The map T ↦ first q of T∪U is **nonexpanding** for the number of exchanged labels. Two sets T,T' differing by one exchange have unions differing by at most one deletion and one addition. In the two q-truncations at least q−1 labels coincide, since each retains an initial segment of the ordered common part of length at least q−1. An arbitrary exchange distance is a sum of one-exchange distances, without a feasibility requirement on the intermediate abstract sets. This proves the assertion. In particular a physical step of width k changes at most k projected left labels, even when G itself moves a long way.

Between two projected words changing k labels on each side the direct width is exactly k. Indeed the retained labels on each side keep their relative order, so every left prefix and right suffix loses at most k labels, and the guard cut has loss k. This also proves an exact reduction: for distinct endpoints, W is the maximum of one and the minimum bottleneck of exchanged-label counts on the affordable projected left sets between the two projected endpoints. Every input path projects without increasing that bottleneck, and a projected path can be lifted by the two endpoint descents.

## 2. Upper bounds, using two different paths

Write vectors (p,O), [a,b]=p_a O_b−O_a p_b. The projected jump always has width ≤s(q). For equal halves N=2d with d≥2, even a jump between complements can be replaced by steps of width at most d−1. Choose the dearer terminal first (either in a tie) and write the two terminals A₁...A_d G B₁...B_d and B₁...B_d G A₁...A_d. Define

    Z_i=G+Σ_{j≥i} A_j+Σ_{j<i} B_j,       1≤i≤d+1.

Exchanging A_i and B_i at their current physical slots changes the fee by [Z_i,Z_{i+1}]. Exchanging the full sides costs [Z₁,Z_{d+1}]≤0. Some single swap therefore costs at most zero, else the ratios of all Z_i increase strictly. That swap has width one. Sort each side and jump to the other terminal; the new sorted sides exchange only d−1 labels each. Together with §1 this proves the asserted width upper bound.

First project a path realizing W=w. Each projected step changes k≤w labels on each side. Look at the ordered common left labels followed by G and the ordered common right labels preceded by G. The respective q−k and N−q−k projected links can lose at most 2k each to insertions in the two words. Therefore the lifted path requires at most

    N−(q−3w)₊−(N−q−3w)₊

deleted links per step when s(q)≥w, since the expression is at least four and the endpoint descents use at most four. If both projected endpoints are the same this four-step bound still applies (four **links**, not four moves). If s(q)=0, the descents do not need the across-G swap and three suffice.

**Why not 4w?** In general both lists can be long, and each of the k inserted labels in one word may spoil a different common gap from the k inserted in the other. The deduction from N is then only N−6k. The factor four in the excluded-position bound of PADLOCK.md is on the smaller whole side, not the jump width. The lower construction realizes the factor six when there is enough space.

For a second path join the two projections directly, and let k denote their exchange distance. When w≥2 we have k≥w, else the two projections and their descents would give a narrower path. Each of the two groups of k labels that switch sides has the same internal order in both projections. There are only N−2k common free labels, each able to interrupt at most one projected link within each group, because it remains on the same side. So at least 2(3k−N−1)₊ links survive. This bounds D by N−2(3w−N−1)₊; the endpoint descents are harmless since N−2w≥1. For w=1 this second bound merely says D≤N.

If 3w>N+1, both deductions in the first bound vanish. Otherwise the last deduction in (1) vanishes. Thus taking the smaller of the two bounds proves (1), without assuming the two paths coincide. The common number w is the **minimum** width, not the width of an arbitrarily chosen direct jump.

## 3. Exact link layout for the lower bound

Fix q with s(q)≥w and 2w≤N−1. Construct a release q+1 for G. We will choose 2w switching labels V₁,...,V_{2w} in increasing free ratio order, grouped into w successive pairs. Two endpoint words will select complementary left subsets containing exactly one label per pair; each side is sorted. The other free labels are anchors: c=q−w common left, d=N−q−w common right. In particular c+d≥1.

There are 2w−1 internal gaps between successive V's. In an internal gap one may place **one left and one right anchor at once**. The external gap before V₁ may house left anchors only, and the gap after the last V may house right anchors only.

* If c+d<w−1, use the first c+d even gaps (after V₂,V₄,...), one anchor each in any allocation meeting the two counts.
* Otherwise cover all w−1 even gaps, one anchor each initially. Supply these from the available sides in any allocation, then fill all remaining anchors on each side in unused gaps for that side, using external slots last. For a side with more than 2w anchors, the excess joins its single external slot. This is possible since each side has 2w distinct slots.

Thus when w≥2 the second gap is always occupied. Two anchors sharing an internal gap will have the same ratio but opposite forced sides. No two anchors on the same side ever share an internal gap.

Every pair of complementary within-pair choices has the **same** link count. Within either switching group, adjacent members of the group belong to successive pairs. The link between them survives precisely when there is no anchor between the two labels in ratio order: a left anchor interrupts in one word, a right anchor in the other. All such links are broken if the even gaps are full. When fewer than w−1 gaps are filled, there are no odd-gap anchors, so the number surviving per group is exactly w−1−c−d. This gives the last deduction of (1).

Within the common left sequence followed by G, and G followed by the common right sequence, any consecutive gap with at least one switching label in ratio order is interrupted in at least one word. The external slots are on the specified sides so the only exceptions are consecutive labels **within** one external slot. Their count is (c−2w)₊+(d−2w)₊, the other deductions in (1). No edge with exactly one switching endpoint can persist. Two switching labels in different groups lie on opposite sides of G and cannot be adjacent. This verifies (1) for the intended endpoints.

## 4. A fee field enforcing that layout

Here are details adapting the construction in WEIR.md to the gaps with two opposite anchors and to interrupted prefixes of even gaps. They are included to specify all data and the effect of same-ratio anchors.

Start with rational coordinates. Use κ=1/(10n). For each internal gap i write a_i,b_i∈{0,1} for the presence of a left and a right anchor, respectively. Set σ_i=b_i−κa_i and put σ_{2w}=0. Define

    M=10000 n⁴,    ε=1/(10⁶ n⁵ M²),    τ₁=M, τ_i=1 for i>1,
    H=2κΣ_i a_i,    V₁=(1,1),     L₁=(1,0)+(w+H+σ₁)(1,1).

For i<2w define successively

    V_{i+1}=V_i−ε τ_i L_i,
    L_{i+1}=L_i+(σ_i+σ_{i+1}) V_{i+1}.

In gap i place left anchor κ(V_i+V_{i+1}) if a_i=1 and right anchor V_i+V_{i+1} if b_i=1. Denote these vectors by A_i and B_i, setting them to zero in sums when absent. Use

    G=L₁−σ₁V₁−(1/2)Σ_j V_j−Σ_i A_i.

External left anchors, in order, are (1,1/4+i/(12n)) and external right anchors (1,2+i/n), indexed from i=1 on each side. The H here counts **all** left internal anchors, not just the gaps with negative σ_i.

At ε=0 we have V_i=(1,1), G=(1,0), and

    L_i=(1,0)+(w+2Σ_{j<i} b_j + 2κΣ_{j≥i} a_j + σ_i)(1,1).

In particular each coordinate of L_i is at least w. For actual ε use the max norm and δ=10 n² M ε. The recurrences give |L_i|≤10n, |V_i−(1,1)|≤δ: the former bound through the previous index implies the latter at the next, and |V_i|≤2 suffices to bound the sum of increments of L. Hence |L_i−L_i(0)|≤4nδ. All V decrease strictly in both coordinates; the definition of G gives G≥(1,0) coordinatewise and |G−(1,0)|≤2nδ.

The identity [L_i,V_i]=1 persists, so [V_i,V_{i+1}]=ε τ_i>0. The two anchors in a shared gap have equal ratio in its strict interior. All other ratios are in the prescribed order, G strictly first. Any two distinct ordered ratios among the free labels have determinant at least ε/(1440 n³): consecutive distinct internal directions have determinant ≥κε using the explicit vectors, and distinct external directions are spaced by ≥1/(12n) or separated by the fixed exterior margins. Passing to ratio gaps and back using 1/(6n)≤p≤2 gives the stated conservative bound. This bound is needed only for pairs that can lie on the same side in an intended membership. Co-located opposite anchors are never such a pair.

For a fixed rank q+1 of G, sort both sides. The excess over G followed by all free labels in ratio order for a left set S is

    Σ_{i∈S}[G,V_i] + Σ_{i<j, i∉S,j∈S}[V_i,V_j],                              (3)

where here the indexing in (3) includes anchors. At ε=0 all switching labels have guard price one, all left anchors at most 1/2, all right anchors at least two. With the intended anchor memberships every free inversion in (3) has zero price at ε=0. Any wrong membership thus costs at least 1/2 more at fixed q. With ε positive the margin still exceeds 1/4: changes of guard prices are bounded by 20nδ, internal inversion prices by 32δ, the wrong membership has nonnegative inversion charges, and the comparison can lose at most 40 n²δ<1/4. External anchors do not incur inversions in an intended membership. From now on the anchor memberships are fixed.

## 5. Selecting complementary pairs, exactly

Let x_i indicate left membership of V_i and z_i=2x_i−1, so Σ z_i=0. Expanding (3) around all half memberships on the switching labels gives the nonconstant part

    (1/2)Σ_i [K_i,V_i] z_i − (1/4)Σ_{i<j}[V_i,V_j] z_i z_j,
    K_i=G+(1/2)Σ_j V_j+Σ_{j<i} B_j+Σ_{j≥i} A_j.

The increment K_{i+1}−K_i=σ_i(V_i+V_{i+1}) uses the **net** coefficient at a double gap. Induction gives K_i+σ_i V_i=L_i. Therefore every linear price [K_i,V_i] equals one, and the whole linear term cancels.

For S_i=Σ_{j≤i}z_j, substitute z_i=S_i−S_{i−1}, S₀=S_{2w}=0. Four times the nonconstant part is

    ε Σ_{i<2w} τ_i S_i² − ε² Σ_{i<j<2w} τ_i τ_j [L_i,L_j] S_i S_j.             (4)

Indeed the diagonal uses [V_i,V_{i+1}] and the negative mixed coefficient is the determinant of V_i−V_{i+1} against V_j−V_{j+1}. The diagonal sum T=Στ_i S_i² is at least M+w−1 by parity. Equality holds precisely when the even prefixes are zero and each odd one equals ±1. This is precisely one selection per consecutive pair.

The second term cannot spoil that restriction: divided by ε its absolute value is at most γΣ S_i² with γ=100 n³ M² ε=1/(10000 n²), using |[L_i,L_j]|≤100n² and 2|xy|≤x²+y². Since Σ S_i²=T−M+1, the excess in (4) divided by ε over any minimum-diagonal pattern is at least

    (T−M−w+1)(1−γ)−2γw,

which exceeds 1/2 if the diagonal is not minimal.

For odd i≥3 the zero-ε value of [L₁,L_i] is

    σ₁+2Σ_{j=2}^{i−1} σ_j+σ_i.

Gap two is occupied, so this sum has magnitude ≥κ. In fact if any right anchor occurs the positive contribution is ≥1 and all negative contributions total less than 1/4 in magnitude. Otherwise the first occupied contribution is negative. The actual determinant differs by at most 16n²δ, so |[L₁,L_i]|≥1/(20n). Fix S₁. In the remaining odd signs the first-row interaction in (4), before the ε² factor, has magnitude at least M/(20n)=500n³ at each i, against at most 100n³ from all other rows. Therefore the unique minimizer for this S₁ has

    S_i=S₁ sign([L₁,L_i])           at every odd i≥3.

Changing just this sign is feasible because it exchanges the two choices in that pair. The two minimizing patterns complement each other. Every other minimum-diagonal pattern costs more by at least ε² in the unmultiplied fee. For w=1 no further odd signs exist and the same conclusion is immediate.

Increase G's output alone by ξ=ε²/(100n). This separates those two words: their left p-sums differ by

    ε |Σ_{i odd} S_i τ_i (L_i)_p| ≥ ε

using the leading term ≥M and the remaining total ≤10n². The tilt changes any comparison at the guard cut by at most 2nξ, leaving the other exclusions strict, including unsorted sides of either intended word by §4. Moving a later G to the release by adjacent slides saves much more than the difference of the two words, as G has the strictly least ratio with guard prices bounded away from zero. Thus only the intended pair is affordable at the dearer of the two fees. The gap between them and the gap of any other structurally eligible word above the dearer one are both at least ξε.

## 6. Integrality and endpoints

Round each coordinate to the nearest multiple of 1/S with S=10⁶ n⁴/ε³, and then scale all p and O by S. Every coordinate before rounding is at most three, so the change before scaling of a pair price O_i p_j is at most 8/S and of any comparison of words at most 16n²/S<ξε. This is a comparison of fixed physical words, so even if two formerly co-located opposite anchors change ratio order under rounding it creates no loophole. Nonnegativity of O and positivity of p persist. S is an integer polynomial in n. Scaling multiplies fee differences by S². Set L₀=q_i=1 and take the budget at the dearer word. All numbers are polynomially bounded integers.

The resulting words have direct width w by the common-ordered-subsequence argument at the cut; their directed-link distance is exactly (1) by §3. There are only these two legal words, so these are their actual path bottlenecks as well.

If q=l−1 impose the additional upper endpoint r; both words remain. To target q=r−1 build for release n+1−r instead and reverse the words, replacing outputs by T p−O for a sufficiently large positive integer T. Every unordered pair adds a constant independent of order under reversal and this output change. All coordinates remain polynomial, and recomputing the budget preserves the two legal words. The additional lower endpoint l is harmless. Formula (1) is symmetric in q and N−q.

If neither endpoint can support w=1, the only window endpoints are extreme ranks. Put p=1 everywhere, assign globally increasing outputs 0,3,4,7,10,..., place G naturally first or last as allowed, and set the budget one above that of the sorted order. Only an adjacent inversion at positions 2,3 is also affordable, giving W=1,D=3.

For (2) take q=floor(N/2) in (1), balancing the two positive parts. This proves the whole frontier with polynomial magnitudes. It does not prove the whole frontier at n=500 under the original caps, and neither width nor link bottleneck by itself models real search time.
