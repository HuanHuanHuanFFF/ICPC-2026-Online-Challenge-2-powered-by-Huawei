# WATCHGLASS: three possible last jobs determine a common gate

Static proof. No run, estimate of elapsed solver time, or literature-priority claim. This is the structural part of a subquartic algorithm for *arbitrary DAGs and closed rank windows* under one exactness promise. No numerical fee enters the promise. COMPANIONWAY constructs the graph and HARBORMASTER uses the gate to optimize.

## 1. Ground rules

Use one-based ranks. A structural word lists all labels once, respects the given DAG and places each i in [l_i,r_i]. Assume there is at least one. Propagate lower endpoints forward along the DAG and upper endpoints backward with strict separation on every edge. This preserves the structural words; use the propagated endpoints below.

For each label a and rank s, let F(a,s) be the family of different sets of labels strictly before a in such words with a at s. Our hypothesis is

    (A)  For each a,s the columns (1,χ_I), I∈F(a,s), are independent.

Equivalently the total first-moment nullity e of LOWTIDE is zero. This is about *before* any cost cutoff. In particular no F(a,s) can contain a rectangle: four distinct incidence vectors with equal opposite sums. The hypothesis includes width at most three, but does not bound the width or the number of immediate precedences: see STARBOARD.

A prefix set I is the set of the first t labels of some word. Write U(I) for the labels possible **last** in that prefix among such words and V(I) for those possible next. Prefix and suffix witnesses at the same set splice freely, since that set is an ideal and all physical ranks on both sides are unchanged. All nonempty subsets of words obtained by adding edges and tightening windows retain (A).

Two elementary facts will be useful.

* On any interval of ranks with a prescribed set of labels, feasibility under internal precedences is equivalent to matchability of their clipped windows. In a matching, exchange any inverted comparable pair: both original endpoints are strictly ordered, so both new positions fit. Each exchange increases the sum of occupied rank times a fixed increasing topological index, and the process terminates. Matching requires and suffices that the clipped windows be nonempty and the number wholly inside every subinterval be at most its length. Indeed a subset violating Hall has an interval component of its window union violating this count. For the Hall step take alternating paths from an unmatched label of a maximum matching: every reachable slot must be matched to a reachable label, leaving fewer neighboring slots than reached labels.
* All structural words are connected by single label transpositions keeping every intermediate word structural. To prove this, at the next free rank t choose among all released unplaced labels one f with earliest deadline, breaking ties consistently. No predecessor of f is unplaced, since it would be released with earlier deadline. In the current word, if f is at s>t, let i be the occupant at t. Choose a maximal element j among i and its descendants before f, so no label between j and f can be its successor. We have r_j≥r_i≥r_f≥s. The label f has no unplaced predecessor and the current word excludes it being a predecessor of j. Thus exchanging j and f is legal and moves f left. Repeat until f is at t, then continue with the remaining suffix. Every word reaches the same deterministic earliest-deadline word. The proof also applies after adding precedence edges and narrowing intervals, using fresh endpoint propagation if necessary.

## 2. An intermediate criterion: unique occurrences

For an arbitrary nonempty structural family of this kind, the following are equivalent:

    (i) every F(a,s) has at most one set;
    (ii) the order common to all the words has width at most two.

Here the common order contains a≺b precisely when a precedes b in **every** structural word. It need not be the input DAG. For (ii)⇒(i), all labels incomparable with a form a chain; the number of them before a is determined by the rank.

For the converse fix a. Its before-sets are nested by rank. In fact for any two consecutive attainable ranks s<s' impose the additional interval [s,s'] on a. The transposition connectivity proof gives a move taking a from s to s'. This enlarges its before-set, and uniqueness at each rank proves the assertion. Iterate over rank gaps.

If three labels formed an antichain in the common order, project every word onto them. A transposition can do nothing to that projection, can swap two neighboring labels there, or can exchange the two outer ones. The last is impossible: the middle label would have incomparable before-sets. Hence the projections form a connected subgraph of the hexagon of the six orders with adjacent-exchange edges. They must realize both directions of each of the three pairs. Three consecutive vertices realize at most two pair reversals, so at least four consecutive vertices are required. At the first and fourth the same middle label has opposite singleton predecessors in the projection. This again contradicts nesting.

A further consequence is that **every feasible transposition is physically adjacent** in a family satisfying (i). An intervening label would have two different before-sets at its fixed rank. Each prefix has at most two possible last and at most two possible next labels, by (ii) and splicing. There are at most m² distinct emissions on m labels, one per label and rank. These observations will give a small exact graph without testing every possible prefix.

## 3. A late pair can trade seats

Fix a prefix I of size t and distinct x,y in U(I). They are incomparable maximal elements of I with deadlines ≥t. For an integer s put h_I(s)=|{i∈I:l_i<s}|. For s>max(l_x,l_y) up to t we have h_I(s)≥s: schedule x last, so the first s−1 slots already use s−1 other labels released before s. Since different labels can end I, none in I is released at t, so h_I(t)=t. Define

    b₀ = min{ s>max(l_x,l_y) : h_I(s)=s },
    H₀ = {i∈I:l_i<b₀}.

With x last the early b₀−1 slots are exactly H₀−x. The remaining t−b₀ labels of I−H₀ occupy b₀ through t−1. The label y can be put at b₀−1 in the early block: it is maximal, meets that deadline from above, and can be released there. To check the other jobs after removing it from that block, intervals ending before b₀−2 are unchanged up to deletion. For a suffix [s,b₀−2] the capacity is b₀−1−s. If s≤l_y, removing y pays for the lost slot. If s>l_y but s≤l_x, the original last x is among the late-release jobs in H₀, and we need a little care: **choose the names initially so l_y≥l_x**, which excludes this case. For s>l_y the strict inequality h_I(s)≥s+1 up to b₀−1 gives precisely the needed count. The s=b₀−1 empty-suffix check also excludes a remaining job released too late. Thus the early block admits y last. Equivalently one may apply the same argument directly to H₀−{x,y}, using the larger of the two releases.

Consequently x and y can occupy ranks b₀−1,t and can interchange there. Both are maximal with sufficient deadlines and early enough release. The intervening block may keep **any** order realized there with one of them last: neither can be required by that block, and all their prerequisites are in the earlier part by strict release propagation. This includes the case b₀=t, an adjacent swap.

## 4. The three-label gate

Fix a prefix set I and three distinct labels x,y,z∈U(I), with l_x,l_y≤l_z. Define

    b = min{ s>l_z : h_I(s)=s },
    H = {i∈I:l_i<b},        Z=I−H,
    K(I) = {u∈U(I): l_u≤l_z}.

Here |H|=b. For every u∈K(I) the ending with u factors as

    H−u   |   Z   |   u.                                                   (1)

The middle ranks are b,...,t−1. This is forced by releases and sizes. The internal order of Z can be chosen independently of u and of the early order on H−u. Indeed every u is maximal in I, no label of Z can precede a member of H by release propagation, and the suffix after I splices freely. All legal internal orders of the indicated blocks therefore work. If b=t, z can immediately precede x by §3. Conversely if b<t, z is in H and cannot immediately precede x. This is a convenient graph test if the prefix graph is known.

Suppose b<t. Designate p any possible last label of Z. Consider **all** occurrences of the same four labels (x,y,z,p) under these rules, at possibly different prefix sets I and sizes t. Then:

1. the sets I form a chain under inclusion, strictly increasing with t;
2. b and H are common to the entire chain;
3. K(I) decreases by inclusion along it;
4. the sets Z−p are nested, and every feasible internal order on a smaller Z−p extends as a prefix of such an order on the largest Z−p;
5. on that largest internal problem each label at a given rank has a unique before-set, in the sense of §2.

These claims hold for any subcollection, not only for a maximal chain of occurrences.

### Proof of nesting

At p, which is at t−1, the pair x,y can be made swappable on its two sides while p remains there. Apply §3 to x,y. Since b₀≤b and p∈Z, the desired p can be kept last among the intervening labels, using a witness with p there and replacing just the early block. To see that all such choices can be analyzed in *one* structural family, make both windows of x,y their intersection. Require every predecessor of either to precede both and every successor of either to follow both, and add x≺p≺y. These are feasible added restrictions by the displayed interchange. Every resulting word remains legal in the original instance after transposing x,y, since all their original comparisons and both original windows are then respected.

At any fixed rank of p in this restricted family, the original F(p,rank) thus contains, for every before-set, the alternative exchanging x for y. Two different restricted before-sets at that rank would give four distinct points forming a rectangle. Hence the before-set of p is unique at each rank. The nesting argument in §2 needs uniqueness only for that particular label, so it applies here. At an occurrence under consideration the before-set is I−{p,y}. Adding p,y back proves claim 1.

### Why the gate cannot change

Write I⊂I' and t<t'. The larger h counts give b'≥b. If b'>b, then h_{I'}(b)>b, so there is a new j∈I'−I with l_j<b. Choose such a j of smallest release. Its predecessors lie in H, by strict propagation, minimality of its release among new jobs, and the fact I' is an ideal. None is x,y,z, which are all maximal in I'. Also r_j≥t+1 since I occurs as a prefix not containing j.

For w=x and again for w=y replace the early block H−w of (1) by

    H−{w,z}+j.

It still fits [1,b−1]. Its size is unchanged; intervals ending earlier do not gain a contained job, since r_j≥t+1. For suffixes [s,b−1] with s≤l_z, the deletion of z pays for j. For s>l_z and s≤l_j we have h_I(s)≥s+1 by minimality of b, so even before deleting z the number of late jobs in H is at most b−s−1. This leaves room for j; s>l_j gains none. The resulting early block is an ideal by the preceding comparison checks. Follow it by the same Z ending with p. These first t−1 jobs form an ideal D=I−{w,z}+j.

They have a structural completion. Compared with the old suffix starting at t with w, the remaining set has lost j and gained z. The extra z has release <b and deadline at least t'. All right-side interval tests starting after t cannot worsen, nor can [t,d] for d<t'. For d≥t' use instead D⊆I': at most t'−t+1 extra jobs in I'−D must be counted, and outside I' there are at most d−t' jobs due by d. Every remaining window is nonempty after clipping, and the ideal property deals with the precedence across the cut. The matching argument of §1 finishes the completion.

Thus at rank t−1 of p both

    I−{p,w}       and       I−{p,w,z}+j

are attainable for each of the two choices of w. This is a genuine rectangle, impossible by (A). Therefore b'=b, and H'=H by their common size. This proves claim 2.

### Valid alternatives and the inner problem

If u∈K(I'), then u belongs to the common H. Its early order on H−u is available. It is maximal also in I, has deadline at least t', and any order of Z previously valid with x last still works with u last. This proves claim 3.

For claim 4 put D=Z−p, D'=Z'−p. Their ranks start at b; the larger ends at t'−2, the smaller at t−2. D is an ideal within D' by the ideal property of I. Jobs in D'−D can be assigned the remaining ranks [t−1,t'−2]. Tests starting after t−1 are inherited by deletion from the old assignment of D'. For an initial interval [t−1,d] ending strictly before t'−2, jobs in D'−D are outside I, whose full witness places all of them after t, so none is due before t+1 and at most max(0,d−t) are due by d. The full count is automatic at the last rank. Releases are not too late by the old assignment of D', and clipping does not empty a window. Matching and inversion exchanges now give the extension. This includes an empty smaller D.

Finally consider the internal problem on the largest D. Every order satisfying its induced edges and its physical windows is feasible with p appended, since p was possible last and the exterior blocks splice. If two different internal before-sets occur at the same label and rank, prepend either H−x or H−y and complete by (1). The four choices form a forbidden rectangle at that internal occurrence. This proves claim 5. It also proves the analogous uniqueness on every individual Z, **even without prescribing its last p**. Thus there are at most two possible choices of p per I.

## 5. One reason the third label matters

The nesting step needed only x,y. The gate step replaces the additional label z by the same newly introduced j while varying w between x,y. It is exactly the availability of this common third label, maximal in both prefixes with the larger release threshold and the later deadline guarantee, that turns two possible reorderings into a forbidden rectangle. Simply assuming a preferred ending job stays exchangeable as the prefix grows would bypass that requirement.
