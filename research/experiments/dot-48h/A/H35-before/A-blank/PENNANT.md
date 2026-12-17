# PENNANT: Õ(n^(7/2)) from the original input under zero first defect

Static strengthening of HARBORMASTER. The objective and scope are unchanged: arbitrary DAG and closed rank windows, true ordered-pair fee with any scalar multiplier plus arbitrary directed adjacency prices, and all **unranked** forced-arc optima. Promise (A): at each occurrence (job,rank) its different before-sets are affinely independent. Exact values, randomized expected work. This is not an unconditional bound, an implementation benchmark, or a hard-cap nonlinear scalarization theorem.

Use the definitions and proofs of WATCHGLASS (gates), COMPANIONWAY (exact graph), HARBORMASTER (batched optimization), STARBOARD (one-sided incidence), and MOORING §6 (interval planes). We change the sampling, the gate registration rule, and the counting of internal states. The new features are a two-label certificate, an injection into newly released replacements, and a past-collision packing argument valid for **any discovery order**.

## 1. Pair gates

Fix a structural prefix I of size t. Its possible last labels are U(I). For distinct w,z∈U(I) with l_w≤l_z put

    h_I(s) = |{i∈I:l_i<s}|,      b = min{s>l_z : h_I(s)=s},
    H = {i∈I:l_i<b},    Z=I−H,    K = {u∈U(I):l_u≤l_z}.

This uses propagated releases. As in WATCHGLASS §3, the minimum exists; h_I(s)≥s for l_z<s≤t. We call b the gate. If b=t, z can immediately precede w. Otherwise z cannot, and all u∈K have precisely the same possible penultimate labels p, namely the feasible last labels of Z on [b,t−1]. Indeed the prefix ending in any such u is forced to be H−u, Z, u in those blocks, and internal Z orders are independent of u. The set of possible p is thus also U(I−w₀) where w₀ is the earliest-release member of U(I), **independent of the choice of nonadjacent pair gate**. It has size at most two: two distinct internal before-sets at one job/rank of Z, combined with the two delayed choices w,z, would give a rectangle in the full before-sets. Apply WATCHGLASS §2 to Z.

Fix w,z,p in this nonadjacent case. All resulting sets I are nested, even before fixing b. As in WATCHGLASS, w,z can trade positions b−1 and t keeping p immediately before the last job. Give both labels their intersected window, require all original predecessors of either before both and all successors after both, and impose w≺p≺z. Every such word can interchange the two labels in the original instance. At p two before-sets at a shared rank in that restricted family would give a rectangle after the interchange. Thus the p before-set is unique per rank and nested by the rank-interval argument of WATCHGLASS §2. Adding back p,z gives the claimed nested I.

Along this chain b is nondecreasing. If b is fixed, H is the same by inclusion and size. All the remaining conclusions in WATCHGLASS §4 hold with just the two labels w,z **once b is fixed**: K shrinks, smaller interior problems D=Z−p extend as prefixes of the largest one, and the latter has unique before-sets internally. The proof of the extension used only common H and nesting. The inner uniqueness needs only the two delayed alternatives. Hence these fixed-gate pair groups can replace the triple groups in both algorithm papers.

It is unsafe to assume that an earliest pair's H contains all but two possible last labels of I. Width two on Z concerns ranks [b,t−1], not [b,t] with a job from H also allowed in that interval. With no edges, l_i=max(1,i−1), deadlines n, the full prefix allows every label last, while w=1,z=2 gives b=2. This is why we sample z from the *high* release end.

## 2. A new job has to consume nearly every old alternative

Here is the main charging lemma. Let J be a reachable prefix of size t, with the gate for w,z as above, b<t, and fix a feasible p last in Z. Let J'⊃J be another reachable prefix, of size t'>t. Suppose w,z are maximal in J' with deadlines at least t'. They need not have been certified as possible last in J'. If J'−J contains any label released before b, choose j of smallest release there. Then among the K of J,

    j has as strict predecessors precisely K−{w,z}.                       (1)

Only the intersection of its predecessor set with K is being asserted. It cannot require w,z by maximality. Its predecessors lie in H: J' is an ideal, and strict release propagation and the choice of j exclude all new labels. It has deadline ≥t+1 since it was outside J. Suppose a third label u∈K−{w,z} is not its predecessor.

For each d=w,u we can replace H−d by H−{d,z}+j in the first b−1 slots. Its earlier-ending Hall intervals cannot gain a contained window. For a suffix starting at s≤l_z the deletion of z pays for j. For l_z<s≤l_j, h_J(s)≥s+1 gives spare room; for s>l_j nothing is added to the count. The block is an ideal: d,z are maximal in J and j needs neither of them. The same Z ending with p can follow. The resulting t−1 jobs form the ideal T=J−{d,z}+j.

To complete it, compare the remaining jobs with the old suffix starting at t with d. Only j is lost and z gained. Since l_z<b and r_z≥t', no right-side Hall test strictly after t or ending before t' is worsened. For [t,s] with s≥t' use T⊆J': at most t'−t+1 labels in J'−T and at most s−t' labels due outside J'. All clipped windows remain nonempty. Thus there is a completion by WATCHGLASS §1. At p in slot t−1 we have both J−{d,p} and J−{d,p,z}+j for d=w,u, a forbidden rectangle. This proves (1). Notice that u need only be maximal in the old J, not the new one.

## 3. How many sampled keys could clash?

Take g=ceil(8√n), scanning directly if a=|U(I)|≤2g. Otherwise choose dyadic k≤a<2k. Use a fixed release order with ties broken by label. Candidates are pairs

    w among the bottom floor(k/2),     z among the top g of U(I).

Then |K|≥a−g+1>g and the ungrouped tail has at most g members. A nonadjacent candidate has at most two p choices and these agree for all such candidates at I. The key is (k,w,z,p). When first used, a key is assigned its gate b; later uses must agree. We show that only a small fraction of all candidates at any I could ever find a conflicting assigned gate, regardless of arrival order. In counting potential conflicts we only consider other nonadjacent uses that satisfy the same large-list rule at their own set. The current upper and lower pools are always disjoint.

### Larger-set conflicts

If a strict superset I' uses this key at a different b', then b'>b. It must have a new label released before b. Apply (1) from I to I', since w,z are also end choices at I'. Thus the offending pair is exactly the pair omitted from j's predecessors in its K. For distinct candidate pairs at the *same* I the K families are nested by the threshold l_z. A single j cannot certify two different pairs: both missing labels of the smaller K would have to be missing in the larger K, which also misses exactly two. The orientation of an unordered pair is fixed by the two pools. Therefore at most n candidate pairs can have a larger-set conflict, even counting both p choices together.

### Smaller-set conflicts

Fix p. For each current candidate that could clash with a smaller set, choose one such witness J⊂I. Its gate b_J is smaller than the current gate for that pair. Write

    D_J = K_J−{w,z}.

All members of D_J are nonmaximal in I by (1) from J to I. They are eaten by the new j, whereas w,z are maximal in I. Each D_J has at least g−1 labels.

We claim that the D sets of **different current pairs** for this p intersect in at most one label. Suppose J,J' share two such labels d,e. In each old set their own pair gate is no later than the displayed old gate, because their releases are no later than its upper anchor. The label p ends the interior also for this earlier gate: both choices d,e may use the displayed Z ending in p, and the earlier cut just includes additional preceding jobs. Therefore J,J' are nested by §1 with anchors d,e and the same p. Write J⊆J', and use (w,z) and (w',z') for the respective pairs.

No label of J'−J is released before b_J. Otherwise (1) from J to J' would make d,e nonmaximal there, impossible. Its hypotheses hold since w,z lie in J and are maximal in I, with deadlines ≥|I|. Thus J and J' contain exactly the same labels released before b_J. This is also true for J=J'.

Use the elementary monotonicity that if w can end J then a maximal label h∈J with deadline ≥|J| and l_h≥l_w can also end it. In a witness with w last, put w at h's old position and h last, which fits the windows. The preceding set J−h is an ideal, so sorting inverted comparabilities in the earlier slots recovers feasibility. We do not assume w's predecessors were already present at h's original position.

If l_z≤l_{z'}, then z∈J', is maximal there with sufficient deadline, and its release is no earlier than that of w' by the *current* two-pool order. Thus z∈K_{J'} by monotonicity. It cannot be in D_{J'} since z is maximal in I, and it cannot equal w' by disjointness of the pools. Hence z=z'. If l_z>l_{z'}, then z'∈J because it was released before b_J. The same argument in J gives z'=z. With the upper labels equal, when l_w≤l_{w'} the lower w' belongs to J by the same early agreement and belongs to K_J by monotonicity, forcing w'=w. When l_w>l_{w'}, use w∈J' instead. This proves the claim in all tie cases.

Each pair of labels within a D_J can therefore be charged at most once. At most

    binom(n,2)/binom(g−1,2)

current candidates can clash with a smaller set for this p, at most twice that many over both choices. By nesting there are no other possible conflicts. This argument charges *potential* conflicts, not just ones encountered in a particular traversal.

## 4. Online selection and total work

There are g floor(k/2) candidates. For the nontrivial a>2g the bounds of §3 together exclude less than half: k>g and g²≥64n. Adjacent cases are always usable for direct scanning. For each scale use O(log(n+2)) independent trials. Each trial takes independent uniform samples of labels of sizes min(n,ceil(16n/k)) for the low pool and min(n,ceil(16n/g)) for the high pool, with independent random order within a sample. Reuse the same trials on all lists at this scale. On each list use the first sampled member of each pool. Missing either pool has probability below 1/4 by the elementary without-replacement avoidance estimate (a fixed h-set is missed with probability ≤exp(−dh/n) by d samples). Conditional on hitting both we obtain a uniform independent pair. The probability that no trial gives a usable candidate on a fixed list is O((n+2)^−16) for a sufficiently large logarithmic trial count. The set of universally good candidates was defined without using the random samples or traversal order, so no adaptive independence is needed. If no trial succeeds, scan directly. The true lists number at most n³+1, giving negligible expected overhead. Sample priority ranks for each label allow all trial choices by scanning the list with a polylogarithmic factor.

For a trial, z immediately preceding w detects b=t. Charge the corresponding scans as in COMPANIONWAY §3: all sampled upper labels together number Õ(n/g), and for fixed z,t the incidences S−{u,z} to S−z run between two independent before-set layers of z for u∈K−z. The total direct work in the adjacent case is Õ(n⁴/g). For any nonadjacent trial, read the at most two possible p by the same single larger-set query as in COMPANIONWAY (in the construction direction this is the reversed view). Test all needed keys before committing. If a stored gate differs use another trial. Otherwise store the common gate on each new key. In construction one p suffices; in optimization assign both if present.

For clarity, finding b does not require an n scan per trial. In the persistent set tree indexed by release, aggregate counts by release value and maintain prefix minima of the running count minus slot number. Equivalently use increments c_i−1 for i=1,...,n where c_i counts selected labels released at i; the partial sum through s−1 equals h_I(s)−s+1. To find b search for the first value 1 from s=l_z+1 through t, all values there being at least 1. Counts and minima concatenate by adding the left total to the right-hand minimum; a balanced tree permits a logarithmic search and updates. In the online construction direction use the **reversed releases**, i.e. original deadlines in reverse order on the unplaced labels. An ordinary emission just deletes one label there. During a skip to a reachable J of size s in COMPANIONWAY, delete f and zero all remaining counts at deadlines ≤s: the skipped labels W all have such deadlines and no other unplaced ones can remain that early in any witness for J. This is one persistent range replacement, and requires no simultaneous reordering of the membership-key tree. For optimization the complete graph is already known and either direction can build its release aggregates by ordinary edge additions.

The number of groups at scale k is now

    Õ(n · (n/g) · (n/k)) = Õ(n³/(g k)),

including p. Each group still has nested K lists with union size <2k. Thus the online filtering procedure of COMPANIONWAY and the two passes and transpose queries of HARBORMASTER still have Õ(n k) startup per group. Their total startup is Õ(n⁴/g); the accumulated real query counts, scans of tails and small lists have the same bounds as before.

One more saving is necessary. In HARBORMASTER §4, for a fixed interior emission i at rank r every contributing union T now has at least g single deletions in F(i,r). By the one-sided inequality of STARBOARD §1 the number of different such T is at most n/(g−2), **not** merely O(n²/g²). The remaining split is determined by the integer gate b, so the total shared internal graph size is O(n⁴/g). All seed traces and membership lookups fit the other bounds. Consequently the total expected work of construction and optimization is

    Õ(n³ g + n⁴/g) = Õ(n^(7/2)).

The argument uses no general assumption that numerical fees are monotone over the gates. It is the structural equality of the early sets, not a rounding of prices, that permits the interval-plane batches.
