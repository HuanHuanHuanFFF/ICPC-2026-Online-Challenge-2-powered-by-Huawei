# AQUEDUCT: one quadratic scan for all two-terminal disjoint path prices, with witnesses

Pure hand derivation, no computation or priority claim. An application in §5 is **every forced directed consecutive assignment** in cubic total work, with arbitrary forbidden entries. This is an assignment result, not a claim that an arbitrary precedence-constrained schedule reduces to assignment.

## 1. The two-source problem

Take a finite directed graph on n vertices, nonnegative edge lengths, arbitrary missing edges, and two distinct sources s,t. For distinct terminals x,y let F(x,y) be the minimum total length of two **vertex-disjoint** directed paths, one starting at s, the other at t, ending in {x,y} in **either** pairing. The two paths must be disjoint including endpoints; length zero from a source to itself is allowed. Use +∞ if impossible. This does not solve a prescribed pairing.

**Theorem.** All F(x,y) can be obtained in O(n²) arithmetic work on a dense input, including filling the full table. In fact there is an O(n)-word auxiliary description from which one can recover both paths for a specified finite entry in O(n) time. No uniqueness or perturbation assumption is needed. For d_i the distance to i from the nearer source, the surcharge

    F(x,y) − d_x − d_y

on reachable distinct pairs is the height of the first separating split in a rooted hierarchy, with nondecreasing heights down each branch. In particular it is at least the minimum of the other two surcharges in any triple; bases with infinite entries are allowed.

The key is to charge the **first cheap second entrance to a zero tree**, not to look for all shortest-path intersections separately.

## 2. Normalization and the basic suffix operation

Find all d_i by starting both sources at zero and repeatedly settling the closest unsettled distance and relaxing its outgoing edges. Nonnegative lengths make this correct: on any alleged shorter path the first unsettled vertex would already have a no-larger tentative distance. This is quadratic by plain scans. Ignore unreachable vertices; no feasible pair ending there exists. Replace each remaining finite length by

    r_ij = length_ij + d_i − d_j ≥ 0.

This subtracts d_x+d_y from every feasible path pair's length. Record a shortest-path forest with two roots s,t and edges of reduced length zero. At ties, for a newly reached nonroot keep a parent settled strictly earlier, allowing arbitrary zero-length ties. Never change the two root parents. The forest consists of two outward directed trees R_s,R_t, possibly singletons. There may be other zero arcs in the graph; keep them all in the length table, using the chosen trees only for free access.

We repeatedly use the following operation. In a vertex subset U with a zero arborescence rooted at c, take two disjoint directed path suffixes inside U terminating at the queried pair. A free path from c can be substituted for the beginning of **one** of them without disturbing the other:

* Follow a zero tree path from c toward the beginning of either suffix, stopping at the very first vertex on **either** suffix.
* Continue from there to the end of the suffix hit; keep the other suffix untouched.

These two paths inside U are disjoint. The untouched suffix avoids c, even if c occurred on one of the original suffixes. No cost inside the suffixes has increased. The remaining issue in a recurrence is to pay for reaching the untouched suffix through a second entrance.

If x,y are in different initial trees, their reduced price is zero. For x,y both in one tree U of root c, keep only internal lengths and add a formal backup source * with arcs

    * → j of cost b_j = min_{i in the other tree} r_ij,     j∈U, j≠c.

The other source can follow its zero tree to the minimizing i. Thus two disjoint paths from c and * inside this smaller instance lift at exactly their cost. Conversely, in an original pair take the two final suffixes in U, i.e. the portions after the last entries from outside, or from the source for a path always in U. Use the suffix operation. The untouched suffix cannot start at c and hence has an entry from outside, paid for by its b_j or more. This proves equality of the prices. An empty minimum is +∞ throughout.

## 3. The single-tree recurrence

Now work in one set V with an outward zero tree T rooted at c, nonnegative internal lengths r, and backup prices b_j≥0 as above. The required sources are c and *, with * able only to take an initial arc to a vertex j≠c and thereafter absent. Write H_V(x,y) for this pair price. We never need b_c, since the primary path already occupies c.

If V is a singleton there is no queried pair. Otherwise put

    δ = min_{j∈V, j≠c} b_j.

If infinite, every pair in V is impossible. Otherwise choose **any** v attaining this minimum. Split T at the tree edge entering v, into its descendant subtree S rooted at v and the remainder R rooted at c. Both retain zero trees. Then:

1. For x,y in different parts, H_V(x,y)=δ. Every pair pays a backup charge at least δ. The primary tree reaches any R target and the backup via v reaches any S target for exactly δ and no collision.
2. For a pair in one part U with root u, keep its internal graph and use new backup prices

       b'_j = min( b_j−δ,   min_{k∈V∖U} r_kj ),     j∈U, j≠u.            (1)

   Then

       H_V(x,y) = δ + H_U(x,y).                                         (2)

All the b'_j here are defined since a nonroot of a child is not c. Nonnegative shifted values are essential.

**Lifting proves ≤ in (2).** Suppose a finite child solution uses backup entry j.

* If its price in (1) comes from b_j−δ, give it the old backup arc of cost b_j. Extend the child's primary path back to c by the zero tree path to u. If U=S, this extra portion is outside S until it reaches u=v. If U=R, it is empty.
* If instead its price comes from an arc k→j across the split and U=R, use the old backup entry v, then the zero tree in S from v to k, then this arc and the child's backup suffix. Its primary path is unchanged.
* In the cross-arc case with U=S, use the old backup entry v for the **child's primary** path. Send the old primary source c through its zero tree in R to k, then across to j for the child's backup suffix. This exchange of path identities is the reason the target pairing must be free.

Every lift is disjoint and adds exactly δ.

**Restricting proves ≥ in (2).** Take an original finite pair ending in U. Extract the two final suffixes lying entirely in U. Apply §2's zero-tree substitution from u. The untouched suffix starts at a nonroot j. Its entry was either the old backup arc directly to j, costing b_j, or an internal arc k→j from the other part, costing r_kj. It cannot be an original primary start, since that would start at c=u.

Reserve δ from the price of the original backup's first arc, regardless of which suffix is retained. The two final internal suffixes contain no backup arc and no entry arc, and their costs are still available. For a direct backup entry to j, its residual cost b_j−δ covers b'_j. For an entry k→j, that separate arc's cost covers b'_j and was not touched by reserving δ. All discarded lengths are nonnegative. Thus after paying δ there is enough for a feasible child pair, proving the reverse inequality, including the impossibility case.

This proof does not assume a path entering U stays there until its last entry. It allows both original paths to have crossed back and forth repeatedly.

## 4. Work and compact recovery

Set the initial separation of the two source trees to height zero. In each single-tree call add δ to the inherited height. This is the price surcharge for every pair separated there. If δ is infinite label all pairs in that set impossible. Otherwise recurse on the two sides. Every ordered pair of vertices appears on opposite sides for the **first and only time** at its separating split. Hence scanning both directions across each split to update (1) and recording cross answers costs O(n²) in total. Splits with infinite δ can fill their remaining submatrix once. Linear work in the size of each call to scan prices, mark the chosen subtree and partition the list totals O(n²) even on a chain of splits. The forest has O(n) arcs and the binary split description has O(n) nodes.

One may maintain a single active b_j per vertex, overwriting it with (1) after the split; the two children have disjoint labels. No history of all those arrays is required. Keep with b_j the **origin** of the price: the split where the most recent cross arc k→j supplied it, with k itself, or the initial two-tree interface and its minimizing tail. When (1) uses b_j−δ, just retain the same origin; ties may be broken either way. When choosing a splitting vertex v, permanently record its current origin at that split node before overwriting anything.

For recovery of a finite pair first locate its split, for example by scanning ancestor lists in the split tree. Start with the two tree paths of part 1 of §3 there and the backup arc to that split's v, whose origin is stored. Ascend the split ancestors, applying the lifting rules. Until the recorded origin is reached, the active backup entry j was inherited by subtraction; it stays j. At its origin use the stored cross arc, and the active backup entry now becomes that ancestor's own splitting vertex with its recorded origin. The topmost two-tree interface uses §2. Distinct initial-tree targets need only their two free paths. All extra tree portions are obtained by following forest parent pointers backward, adding only new vertices outside the already reached set. Paths stay simple and disjoint, so this takes O(n) steps including ancestor bookkeeping. A split with infinite value needs no such pointers. This proves the O(n)-word recovery statement exclusive of the input and optional full output table.

### A small check with a genuine split entrance

Use vertices 1 through 6, sources 1,2, and zero arcs 1→3,3→4,3→5,5→6. Add 2→3 of length 2, 2→5 of length 9, 1→6 of length 4, 6→4 of length 1 and 4→5 of length 3. There are no other required arcs. All d are zero. Inside the first tree, b₃=2,b₅=9 and the other backup prices are infinite. The first split uses 3 at price 2. Its child rooted at 3 gets b₅=7 by inheritance and b₆=4 from the cross edge 1→6. It splits at 6, giving height 6. The remaining {3,4,5} now gets b₄=1 from 6→4 and b₅=3 by inheritance. It splits at 4, height 7. Finally {3,5} gets b₅=min(2,3)=2, height 9.

Thus F(3,4)=7 via 2→3 and 1→6→4, and F(3,5)=9 via 1→3 and 2→5. The route 2→3 and 1→6→4→5 also costs 9. In particular neither a fixed source-to-terminal correspondence nor unique cheapest disjoint paths were used.

## 5. Every directed forced neighbor price for a linear assignment

Take an n by n array A of costs for assigning distinct labels to rank slots. Any entries may be forbidden. Find a minimum perfect assignment π, writing π(i) for the slot of label i, and dual numbers u_i,v_k with

    u_i+v_k ≤ A_ik     for allowed entries,       u_i+v_{π(i)}=A_{i,π(i)}.

If no perfect assignment exists no query is feasible. These data can be found in O(n³) by the primal-dual augmenting construction recalled below. Form the directed graph on **labels** with arcs

    i → j at cost r_ij = A_{i,π(j)}−u_i−v_{π(j)} ≥ 0                    (3)

for allowed entries. Every self arc has zero cost. The cost of any new assignment is the old optimum plus the sum of its chosen reduced arc costs: every row and column still occurs once.

Fix two distinct slots a,b, originally occupied by s,t. To force x to a and y to b for distinct x,y, use x→s and y→t. If either arc is forbidden the answer is infinite. Otherwise the minimum new cost is exactly

    old optimum + r_xs + r_yt + F_{s,t}(x,y),                           (4)

where F is the two-source answer for (3).

Indeed a permutation of assignment arcs decomposes into directed cycles. Deleting the two forced arcs leaves directed paths from s,t to x,y in some pairing and possibly extra disjoint cycles. The paths can be trivial: a vertex missing both an incoming and an outgoing edge contributes a length-zero path. Any unneeded cycles can be replaced by self arcs without increasing cost. Conversely add the two forced arcs to any two disjoint paths in **either** pairing and fill unused labels by self arcs. Every indegree and outdegree is one. This includes both possibilities of two separate directed cycles and one common cycle, as well as self-assignments. No implicit prohibition on using the two forced columns inside a path is required: disjointness and simplicity already keep the sources from being entered by the paths.

For directed physical adjacency take a=k,b=k+1 for k=1,...,n−1. Each fixed k takes O(n²) time to compute the complete table (4), **O(n³) total** including all Θ(n³) triples (x,y,k). At each directed pair keep a best slot and cost if desired. With no need to store all per-slot tables, O(n²) memory suffices including all n−1 compact route descriptions of §4. Recover a minimizing full assignment for any best pair in O(n) further work. Additional charges depending just on the forced labels and the two positions can be included after (4). It is also possible to process any list of fixed slot pairs, not necessarily consecutive.

### Why the initial assignment step is enough

For completeness, start with empty matching, v=0 and u the row minima (an empty row means failure). Maintain dual feasibility and equality on matched arcs. To augment from an unmatched row, grow an alternating search tree: rows in a set S, columns in T, initially just that row and no columns. Keep the minimum slack A_ik−u_i−v_k from S and an attaining row for each column outside T. Increase u on S and decrease v on T by the smallest finite such slack, subtracting it from the outside slacks. This preserves feasibility and all matched equalities: every matched row in S was reached from its matched column in T and conversely. Some new outside column now has a tight edge from S. Add it to T. If unmatched, augment along the tight alternating path. Otherwise add its matched row to S and update the remaining slacks. If no finite slack is available, the rows of S have neighbors only in T with |S|=|T|+1, impossible in a perfect assignment. Each step needs O(n) work, at most n steps per augmentation. A perfect tight matching proves optimality by summing the dual inequalities.

## 6. Scope in the scheduling problem

Windows are forbidden entries, so they require no changes to (4). With no DAG and no extra nonlocal charges this directly gives every forced neighbor's true **minimum fee** whenever the vectors (p_i,O_i) lie on an affine line. Indeed write

    Δ_ij = O_i p_j − O_j p_i.

All cyclic sums Δ_ij+Δ_jk+Δ_ki vanish exactly under this collinearity condition. Thus Δ_ij=h_j−h_i with h_i=Δ_{ri} for any fixed reference label r. Swapping adjacent labels changes the variable fee and Σ_i h_i rank(i) by the same amount, so the two differ only by a constant, determined from any word. In particular either common p or common O suffices. Conversely any rank-slot price matrix representing the fee on **all permutations** would force the same cyclic condition: at a fixed adjacent pair of slots the difference on swapping i and j is a difference of their two row increments, hence a gradient on labels. This necessity is not asserted on an already restricted family of words.

For noncollinear vectors one honest lower-bound use is to choose arbitrary h_i. With c_ij=O_i p_j, for i before j charge h_j to the later job, leaving c_ij−h_j. The sum of h terms is Σ_j h_j(rank(j)−1). For each unordered pair take the smaller residual over its two orientations, or its necessary orientation if known, and add the fixed base fee. This is a constant plus a linear assignment lower bound, directly usable for every forced adjacency. A known forced orientation such as x before y can tighten the constant for a given query without rerunning the scan. More sophisticated assignment bounds can be substituted if already valid.

Ignoring DAG edges, even after necessary window propagation, is in general a relaxation. Thus a best forced **lower** price above B excludes a link, while a low price alone does not make it feasible. In the exact linear-fee window-only case, (4) really does decide affordability for every directed link and supplies a witness. Arbitrary other rewards and risks on all remaining links are not summed by an assignment matrix; the result is not an optimizer of the original nonlinear score.
