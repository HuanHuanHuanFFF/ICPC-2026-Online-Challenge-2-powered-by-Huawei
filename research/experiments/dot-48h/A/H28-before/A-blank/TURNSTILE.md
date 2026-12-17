# TURNSTILE: 500 jobs, all windows of length at least 437, no common link

**Exact hand construction at the original integer limits.** There are no precedence arcs. Out of 500 windows, 498 are completely free. One release is [64,500] and one deadline is [1,437]. The true budget allows just two labeled permutations of unequal fees B and B−1. They have **no common directed real adjacency**. Any legal path between them must replace all 499 links in one step. The minimum possible maximum prefix width of its steps is only **63**.

In fact 63 is the least possible maximum number of excluded ranks on any one label for this all-link obstruction, **even if arbitrarily many labels may have windows**. The two constraints do not merely juxtapose two smaller barriers: a single unreplicated job Z is cheap at either extreme but cannot serve both. The main issue is showing that no substitute from the opposite family, or movement of either guard, gets around that coupling. The proof below gives an inequality charging each such outsider, not a guess that the two families separate.

## 1. Necessary number of exclusions

For general n≥5, N=n−1, no precedence edges, suppose every window excludes at most h positions. When 2h<n every label's window contains the central interval [h+1,n−h]. Sort that interval by nondecreasing ratio O/p with a fixed label tie order, using adjacent inversions. This is legal and nonincreasing in fee. Each such step deletes at most three directed links.

Compare two words with their centers thus sorted. At most 2h labels leave the center. If u leave, the n−2h−u common central labels occur in the same order. Of their consecutive projected links at most 2u can be disrupted by inserting the noncommon labels in the two words. So there are at least n−2h−u−1−2u ≥ N−8h common links. Join the sorted words directly and reverse the second descent. For an unavoidable N-link step one therefore needs

    h ≥ ceil(N/8).

For n=500 this says h≥63. Below we attain it. This argument uses no bound on the number of nontrivial windows.

## 2. Complete job table

Use L₀=q_i=1. For the left family the displayed pair (p,o) is a design vector: actual output is O=p+2o. Write [U,V]=p_U o_V−o_U p_V for determinants in these design coordinates; true pair determinants are then twice these numbers. Use ⟨U,V⟩=p_U O_V−O_U p_V for actual data, including the exceptional tilt and reflection below.

    G=(6631,−749)       actual O=5133, release at 64.
    A=(9500,−650).
    W_i=(126−i,1)       for 1≤i≤125.  Z:=W₁₂₅, actual (1,3).
    D₀=(9472,20).
    D_i=a_i(125.5−i,1)  for 1≤i≤124 except i=62,
                          a_i=40 for i≤20 and 2 otherwise.

The exceptional D₁₂₄ is called M. **Increase its actual output by one**, giving (p,O)=(3,8) rather than (3,7). It still has the prescribed order between W₁₂₄ and Z.

The native left labels are A,W₁,...,W₁₂₄ and all the displayed D labels, including M. There are 249. For every native left label except M, add a distinct native right label by reflecting its **actual** vector:

    (p,O) ↦ (p,6p−O).

There are 248 native right labels. Reflect G to obtain the second guard H=(6631,34653) in actual coordinates, with deadline 437. Z is one physical job, not two. Thus 249+248+2+1=500. All windows not specified above are [1,500].

All input coefficients fit: G,H as stated, A and its opposite have outputs 8200 and 48800, D₀ has outputs 9512 and 47320 on the two sides, and D_i with i≥1 have p≤4980 and outputs within [0,25000]. The W outputs are smaller still. In increasing actual ratio order the list is

    G,   A,D₀,W₁,D₁,...,W₆₂,W₆₃,...,W₁₂₄,M,   Z,
         reflected native labels other than M in reverse order,   H.           (1)

The omitted D₆₂ accounts for the consecutive W₆₂,W₆₃. The order follows from the two anchor ratios and the midpoints in the table; G has smaller ratio than A, and M has 8/3 between 2 and 3. Reflection reverses the ratio order and preserves inversion charges after reversal. All ratios are strict. The only actual ordered pair determinant of size one is ⟨M,Z⟩: until the tilt every within-family determinant was an even positive integer, and against earlier labels M's tilt increases it. Across the two families one can use the separation by Z and p_Z=1, as in §5.

Define the two extreme sets

    S₀={A,W₁,...,W₆₂},       S₁={W₆₃,...,W₁₂₄,Z}.

An overbar means take the reflected counterpart, with Z mapped to itself. Define P,Q by the following table; put G at 64, H at 437, and all remaining jobs in the center. Sort **each** of the three free intervals by increasing actual ratio.

    word       first 63        last 63
    P             S₁              S̄₀
    Q             S₀              S̄₁

Let C_* be the ordinary true fee of the completely ratio-sorted list (1), regardless of its rank feasibility. Set

    B = C_* + 36691871,       C_* = Σ_{V in (1)} (p_V(1+Σ_{U before V}O_U)+O_V).  (2)

This explicit sum defines an integer below 10¹⁵. We show C(P)=B, C(Q)=B−1 and that these are the only legal words.

## 3. One-sided design without foreign labels

For a single working half use the unscaled vectors of §2, including D₁₂₄=(3,2) *before the tilt*. Work with a left selection S of size 63; in the right working half reflect and reverse first. The ordered design list of free labels ends in Z. Put

    F(S)=Σ_{V∈S}[G,V]+Σ_{U<V,U∉S,V∈S}[U,V].                                  (3)

This is the unscaled inversion fee for placing S before G and leaving its complement after G, sorted on both sides. A missing D₁₂₄ on the right is represented by a dummy unselected design label for (3); we account exactly for its deletion later.

**Claim.** Over actual subsets of this design list, with at most one Z, the unique minimizing sets are S₀ and S₁ at

    F₀=9172968.

First exclude the D anchors. For a comparison remove a selected D to form T with 62 labels. For a candidate V not in T use the marginal

    M_T(V)=[G,V]+Σ_{U<V,U∉T}[U,V]−Σ_{Y>V,Y∈T}[V,Y].                          (4)

Some W_j with j≥63 is absent. Call D₀ through D₂₀ large; they sum to (101472,820). For the chosen W_j, which follows them all, allow every nonnegative preceding term and discard subtractions. The large anchors and G give at most 108103 because their sum is (108103,71) including G. The preceding W contribute at most 125·124/2=7750, the ordinary D at most (124−20)²=10816 by summing 2(j−i−1/2). Let I indicate that A is absent. Since p_j≤63,

    M_T(W_j) ≤ 126669+I(9500+650·63) ≤ 177119.                               (5)

If any large anchor is selected, remove the last such D. All later selected jobs have o≤2. Consequently

    M_T(D) ≥ 6631 o_D+(749−124)p_D ≥625·4220,

and replacing it saves more than 2400000. Once none is selected, remove any selected ordinary D. Its p_D≤209. The unselected large anchors, G, possibly A, and the worst bound on later selected o give

    M_T(D) ≥ 2·108103−195p_D + I(19000+650p_D).

For I=0 this is at least 175451, greater than 126669; for I=1 it is above 177119. Hence no D can occur in a minimum.

With no D selected, let Y_t be the number of selected W through W_t and h their total (62 when I=0 and 63 when I=1). For t=1,...,124 let

    H_t = 2t−1+38 min(t−1/2,20)−v_t,
    v_t = 0 if t<62,   1 if t=62,   2 if t>62.

Summing over gaps of the W list gives

    F = (1−I)2805350 + (16103+9500 I) h
       + (729+650 I)Σ_{i selected W} p_i
       + Σ_t (t+H_t−Y_t)(h−Y_t).                                             (6)

Indeed [G,A]=9500·749−6631·650=2805350; G,D₀ and possibly A give the displayed linear W field. A W-W inversion costs j−i and a D_i,W_j inversion costs a_i(j−i−1/2). The latter contributes half weight to gap i and full weight thereafter, giving H_t including the omission. Also Σ p_i on selected W equals h+Σ_t Y_t.

For I=0 the desired prefix is U_t=min(t,62). Reducing it by one costs

    b_t−729,       b_t=|t−62|+H_t+1.

Further units cost more by convexity. The b_t are nondecreasing. Every nonempty layer of U_t−Y_t is an interval containing 62, since this difference increases weakly through 62 and decreases weakly thereafter. Its average b_t is therefore at least the average on [1,62],

    93.5+760−7601/62 >729.

This proves uniqueness of S₀ here. For I=1 use L_t=max(0,t−62), the prefix of S₁. Increasing by one costs 1379−(t+H_t+62−2L_t), positive because the bracket is nondecreasing with maximum 1067. Again the quadratic is convex. This proves uniqueness of S₁ in that branch.

For direct arithmetic the two values computed from the guard/A/D₀ field and the remaining inversion terms are

    S₀: 2805350+998386+4271211+1098021 = 9172968,
    S₁: 1612989+2780064+244125+4535790 = 9172968.

For example the last term in S₀ is Σ_{i=1}^{61} i² + 19Σ_{i=42}^{61} i², and in S₁ it is 4183200+271215+81375 from D groups 1..20,21..61,63..124. The claim follows, with a gap at least one to any other unscaled membership.

## 4. Repeated Z copies and the cost of missing heavy anchors

Still in the design half, allow t≥0 **selected copies** of Z, consecutive at the end of the design list, with the other selections native and total size 63. If t=0 an unselected last Z has no effect. Denote by λ the number of large D selected.

For t≥1 we have

    F ≥ F₀ + 2400000 λ − 35898(t−1).                                          (7)

Indeed remove any selected large anchors in descending order as before. With t≥1 and a large anchor present at most 61 native W can be selected, so among W₆₃,...,W₁₂₄ there is an absent one. Bounds (4),(5) apply unchanged, since copies at the end have o=1 and any extra subtractions can be discarded. Thus each removal in exchange for such a W saves more than 2400000, without changing t.

Now with large anchors all unselected, if t≥2 replace one Z by an absent native W_j with j≥63. Again at most 61 native W were selected. In (4) subtract the marginal for Z from that for W_j. Contributions of unselected labels between the two positions are nonpositive in the difference; so are any subtractions for later selected labels against W_j. Since W_j−Z=(p_j−1,0) in design coordinates, the remaining upper bound is

    (p_j−1)(749+650−820) ≤62·579=35898.

Here all large anchors are earlier unselected, every other D and W has nonnegative design o, and allowing A as unselected gives the 650 term. Repeating to t=1 and using §3 proves (7). For t=0 we simply have F≥F₀ with equality only for S₀.

Let Φ denote the actual one-sided inversion fee on the selected native labels and virtual Z copies, including the real tilt on the left or the actual omission on the reflected right. Then

    Φ ≥ 2F − δ t,       δ=1 on the left,   δ=2 on the reflected right.            (8)

Indeed with M unselected its row against each Z changes from 2 to 1 on the left, or vanishes on the right. With M selected on the left the tilt instead increases its guard term and any earlier unselected contributions, with no later unselected penalty. The reflected right never selects its dummy M. Equality in (8) holds for S₀ and S₁ in their respective halves.

## 5. A two-sided projection charging every outsider

Assume now the guards are at ranks 64,437 and the three free intervals are sorted. Call a job selected in the left or right extreme a foreigner if it is native to the opposite family. The physical Z, if selected, is never called foreign.

Project each extreme selection to its native design by keeping its native labels and replacing **each foreigner** by a virtual copy of Z, retaining the physical Z if present. Let f be the number of foreigners on that side and e the indicator that the physical Z is there. Thus t=f+e, and the two e's sum to at most one. Use the original orientation on the left; reverse and reflect on the right. In each local orientation all native jobs i have ratio below Z, all foreigners X above Z, and p≥1. In particular ⟨Z,X⟩ is a positive integer.

**Claim.** The true excess over C_* is at least the sum, over both sides, of

    Φ + f (108082−9472 λ),                                                    (9)

with the local parameters of §§3–4. This is a lower bound for *arbitrary simultaneous* foreign selections. It does not double-charge inversions between two foreigners.

Compare actual inversion pairs in (1) directly. Locally on the left, replacing a selected foreign X by Z leaves additional guard charge

    ⟨G,X⟩−⟨G,Z⟩ = p_G ⟨Z,X⟩ + (p_X−1)⟨G,Z⟩ ≥ p_G ⟨Z,X⟩.

The reflected guard gives the same formula on the other side. Inversions of two native labels of the same family required in its projected fee occur also in the physical word: a native selected on its own extreme precedes every unselected native in local orientation. This also covers the native inversions charged by a selected physical Z. Other physical pairs involving Z can be ignored if not charged.

For the cross-family pairs take native i not selected on this side and foreign X selected on it. There is a physical inversion of i,X. Its exact cost is

    ⟨i,X⟩ = p_X ⟨i,Z⟩ + p_i ⟨Z,X⟩,

since p_Z=1. The local projected copy of Z charges ⟨i,Z⟩. Reserve also (p_i−1)⟨Z,X⟩ as a surplus on this side. If i is simultaneously foreign on the other side, that side charges ⟨Z,X⟩ for its projected copy and reserves (p_X−1)⟨i,Z⟩. These four terms add to **exactly** the physical inversion. If i is not foreign the one-side charges are already weakly smaller. Pairs needed only on the reflected side have the identical argument after reversal. This accounts for every projected cross-family contribution, including the case when M itself is a foreign label on the right.

Just using the large anchors among the unselected native i gives a surplus at each foreign X of at least

    (p_G+Σ_{large D unselected}(p_D−1)) ⟨Z,X⟩ ≥ 108082−9472 λ.

Indeed the actual coefficient is nonnegative, each selected large D can withhold at most 9472, and p_G+101472−21=108082. Use the actual nonnegative coefficient before replacing the determinant by one; the crude bound on the right can itself be negative. This proves (9).

By (7)–(9), if t≥1 the contribution of a side is at least

    2F₀ − δ e
      + (108082−71796−δ) f
      + (4800000−9472 f) λ.

Here t−1≤f and f≤63. The f coefficient is at least 36284 and the λ coefficient is strictly positive. For t=0 the lower bound 2F₀ holds independently. It follows that even **one** foreigner is too expensive at the target excess 4F₀−1.

With no foreigner, both halves really are independent except for the single copy of Z. Their projected fees add exactly: no cross-family inversions remain. If Z is in neither extreme the excess is at least 4F₀. If Z is selected on exactly one side the two extreme sets must be S₁ on that side and S₀ on the other, because any different membership costs at least two more by (8) and the integer uniqueness in §3. These give

    P: 4F₀−1=36691871,        Q: 4F₀−2=36691870,

in excess over C_*. Thus (2) leaves precisely the intended two sorted words at the fixed ranks. Neither permits any disorder within an interval: the only pair determinant one involves M and Z, which lie in different intervals in both words. Any inversion introduced within an interval costs at least two.

## 6. Allowing the full two one-sided windows

If H precedes G their own inversion alone costs

    ⟨G,H⟩=6631·29520=195747120 >36691871.

All inversion costs against the globally sorted list (1) are nonnegative, so no such word is affordable. Otherwise G precedes H. Slide G earlier to rank 64 and H later to rank 437. These movements do not cross each other and respect both windows. Each actual slide saves more than one because G and H are the extreme ratios and the ordered determinants against free jobs are much larger than one. Any nontrivial slide from an affordable word would beat the fixed-rank minimum B−1 already proved. This excludes all other positions.

## 7. Every link changes, even though the prefix width is only 63

The common middle labels are G,H and the 247 D anchors from the two families, including the unpaired M. Every gap between successive labels in this common ordered projection is interrupted in at least one word. On each family the gap incident to the guard contains A or its reflection in one word; the other gaps through to M contain W's. In particular between D₆₁ and D₆₃ the two labels W₆₂ and W₆₃ have opposite extreme memberships. At M the last W₁₂₄ of each family occurs between the adjacent common labels in one word.

The two extreme sets on the same side are disjoint across the words. A switching native label is on an extreme in one word and in the center in the other, so an adjacency with a common anchor cannot persist. At the guard itself its side changes, making a directed common link impossible. Two natives of the same family switching together are separated by a D anchor when they lie in the center: this includes A and W₁ separated by D₀. The only omitted midpoint D₆₂ is between **different** switching groups. Natives of opposite families cannot be on the same extreme, and are separated by M in the center. Z changes from the left extreme to the right extreme, and its possible real neighbors in these two words are disjoint. These exhaust the cases. All 499 real directed links change.

For prefix width the first 63 positions already witness 63. In the 372 free central slots, P starts with 124 left anchors including M and 63 left native switchers in sorted order; Q starts with the same 124 anchors and 62 left native switchers. Thus through the first 186 central slots both scans are still on that family. If at a cut there they have consumed i and j switching natives, respectively, these labels have already occurred on the other word's left extreme. The common anchors consumed in both lists are consistent prefixes. Counting missing labels gives

    63−j + max(0,j−i) = 63−min(i,j) ≤63.

At any cut at or after 187 central slots the remaining central suffix has at most 185 jobs, all from the right family in both words. The same argument on reversed suffixes applies. The outer prefixes or suffixes of length ≤63, with identical adjacent guards, give no larger difference. Hence direct width is 63. Since there are just two legal words, their two path bottlenecks equal their direct distances.

For an original scoring instance one may take every Q_i=1, all risks zero and S=100 exactly on Q's links, zero elsewhere. Then P scores 100·500/50400 times exp(−1), and Q scores 100 times exp(−1+1/B). This is a statement about the legal permutations, not an empirical assertion that any particular solver must traverse a path between them.
