# SPILLWAY: exact temporary fee needed for one-at-a-time crossings

Pure hand derivation for the **same 500-label input** as SLUICE.md, including release [126,500] and no precedence restrictions. Let P,Q and B=212704589506 be as there. At strict budget, only these two words are legal and **all 499 directed links** must switch at once. Here allow the fee to exceed B temporarily while always respecting the structural constraints.

**Theorem.** For paths from P to Q the least possible peak fee **above B** is

    1931142.

This holds under either of these two step rules:

1. The first 125 labels as a set may lose at most one member.
2. At *every* equal-length prefix cut the old prefix may lose at most one member.

An attaining path satisfies the stronger second rule, and each step on that path additionally breaks at most six old directed links. This is not a lower bound for a link-only rule without the prefix restriction. The required relative excursion is only about 9.08·10⁻⁶ of B. A combinatorially extreme barrier need not require a large fractional fee penalty.

## 1. Project every crossing onto two sorted words

Any path under rule 1 has a step at which A leaves the first 125 labels. Call that set the left set. Slide G to rank 126 in both endpoints and sort each side. This cannot raise either fee or change either left set. The two sets now have the form

    {A} ∪ X,             Y=X ∪ {j},

where X has 124 free labels different from A, and j is a new label different from A. Temporarily X,Y may include D anchors. They can be removed without damaging this crossing property:

* If any large anchor is present in Y, choose its last one in ratio order. If it also belongs to X, it is the last such one there too. If there are no large anchors left, use any ordinary one in Y.
* Replace the chosen anchor by the same W_i with i≥21 absent from Y, in every set that contained the anchor. There are 229 candidates before excluding Y. The comparisons of SLUICE.md §2 lower every affected fee. If the anchor is only in Y this just changes j.

Iterate until the two sets contain no D. Thus minimizing the larger fee of these projected crossing pairs bounds every path below. In the rest of the argument identify W_i with i.

## 2. Marginals on the two branches

For sorted words with G at rank 126 and no selected D, use branch + for A on the left and − for A on the right. Relative to B denote the excesses E₊(X) and E₋(Y); they vanish at P and equal −1 at Q, respectively. Ignoring constants depending only on the branch, each has the form

    Σ_{i selected} g(i) − 2 Σ_{i<k both selected}(k−i),
    g₊(i)=444676−245i+3i² + 38(21−i)₊²,
    g₋(i)=688886−1142i+3i² + 38(21−i)₊²,                        (1)

where x₊=max(x,0). Indeed the unary price on branch + is

    2(714+9983) + 1760(250−i) + i(i−1)
       + 2(i−1)² + 76 Σ_{1≤j≤20, j<i}(i−j−1/2).

The last sum accounts for the large anchors in excess of the ordinary scale. The branch − price has an additional 19960+897(250−i). Each selected pair cancels its inversion charge, proving (1).

### Which W joins when A leaves?

Fix Y of size 125. To minimize E₊(Y without j) we remove a label maximizing

    h(j) = g₊(j) − 2 Σ_{k∈Y}|j−k|.

As a function of the integer argument, h is strictly convex: g₊ has second difference at least 6 and the distance terms subtract at most 4 at any index. It suffices to compare the endpoints a=min Y and b=max Y. In fact b always wins. Write m=124 and b=a+m+t with t≥0. The sum Σ_{k∈Y}(|b−k|−|a−k|) is at most (m−1)t, by putting the interior m−1 labels as early as possible. Hence

    h(b)−h(a) ≥ (m+t)[3(2a+m+t)−245] − 38(21−a)₊² − 2(m−1)t.

The right side increases in a and t (even its t derivative is ≥6a+4m−243). It is 1292 at a=1,t=0. Thus we may require j=b throughout the lower bound, since this choice does not change E₋.

## 3. An exact two-branch balance

Write X's increasing indices as x_i=i+h_i for 1≤i≤m. Then

    0≤h₁≤...≤h_m≤124,       H=Σ h_i,      j>x_m.

The upper bound uses j≤249. For sorted indices y_i of a set of size k, the sum of pair distances is Σ_i (2i−k−1)y_i. Substituting into (1) and normalizing by E₊(P)=0 gives

    A(h) := E₊(X)
          = Σ_i [3h_i²+(2i+5)h_i+38(21−i−h_i)₊²] −109060.          (2)

For the other branch the coefficients of h_i decrease by 895 (a price decrease by 897, but the new last item contributes +2 per earlier index). The j-dependent part is f(j)=3j²−1390j, since j≥125. Consequently

    E₋(X∪{j}) = A(h) + 6150926 − 895H + f(j)−f(232).              (3)

For a short check, f is minimized over integers at 232, and f(249)−f(232)=901. At Q every h_i=124, H=15376, j=249; (2) gives 7609692, and (3) becomes −1.

At fixed H, (2) is minimized by the balanced sequence

    h_i = d on the first m−s indices and d+1 on the remaining s,
    where H=m d+s,  0≤s<m.

Indeed if the largest and smallest h differ by at least two, increase the last smallest and decrease the first largest. Sortedness and H remain valid. Each summand's forward difference in h is strictly increasing in h and increasing in i, including the positive-part correction. Hence this balancing strictly lowers (2). No constraint on j was used except h_m≤124; dropping the possible inability to take j=232 only strengthens the relaxation for the lower bound.

Let A_min(H) denote the balanced value. Equations (2),(3) bound the peak from below by

    A_min(H) + max(0,6150926−895H).                                (4)

The switch lies between H=6872 and H=6873. For H≤6872, moving to H+1 increases A_min by at most 6·55+8+2·124=586, since one coordinate of height ≤55 increases and its positive-part term cannot rise. Thus (4) is decreasing **up to** 6872. For H≥6873 every relevant height already exceeds 21; (2) makes A_min strictly increasing. Compare the two central cases directly:

    H       h pattern               A_min     max correction     peak bound
    6872    72×55, 52×56           1930660         486             1931146
    6873    71×55, 53×56           1931142           0             1931142

The better value is lower by just four units. For H=6873 the balanced X is

    {56,...,126} ∪ {128,...,180}.

Thus j=232 is allowed. The sorted pair using these sets has branch excesses 1931142 and 1930733, attaining the lower bound on crossing pairs.

## 4. Paths to the crossing pair with no extra peak

All statements so far remain valid for arbitrary unsorted paths and any placement of G. To attain the bound we use only rank-126 words sorted on both sides.

On branch +, if X differs from the first 124 W's, replace the last selected late W by the first missing early one. With early and late separated after W₁₂₄, this removes the outermost layer of the nonnegative prefix deviation in SLUICE.md §3. The interval spans t=124, so the suffix-prefix average bound there makes this a strict fee decrease, regardless of the other layers. Repeat until P.

On branch −, replace the first selected early W by the last missing late one. The same argument on the other branch decreases the fee to Q. Reverse the first descent and join the two crossing words by exchanging A for W₂₃₂ in the left membership. This realizes the peak above.

Each of the steps changes one label in each side's set. Within either side the retained labels preserve their total ratio order. For left-side prefixes the common labels contain an initial segment of all but at most one of the prefix length; on the right use the corresponding suffix fact. Hence the full prefix width per step is at most one. Deleting the two changed labels from the old and new words leaves the very same sequence. At most four old directed links are incident with them and at most two other old links can be broken upon reinsertion. This proves the additional six-link bound, without any restriction on how far those labels travel.
