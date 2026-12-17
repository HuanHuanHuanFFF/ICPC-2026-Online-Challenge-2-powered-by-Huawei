# LOWTIDE: even the *transitions* of an exact first-moment model are small

Paper derivation only. No binary, runs or numerical speed claims. This applies to arbitrary precedence DAGs and integer closed rank windows. The word family throughout is structural, **before** clipping by a fee threshold. The main size estimate is parameterized: one need not assume moment exactness.

## 1. Observable defect

For a job v at rank r let F(v,r) consist of the sets A of jobs preceding it in structural words. Put N(v,r)=|F(v,r)|. The nullity e(v,r) of the columns

    [ 1 ; χ_A ]       (A ∈ F(v,r))

is the number of independent signed discrepancies invisible to both mass and one-label tests. Let e be the sum over the n² occurrences. Empty families cost zero. All columns satisfy Σ χ_A = r−1, so

    N(v,r) ≤ n + e(v,r),        E := Σ N(v,r) ≤ n³ + e.                  (1)

All sums here count sets, not their particular witnessing orders. A useful strengthening of (1) is N(v,r)≤max(1,n−1)+e(v,r), since v is never in A.

Why expect e small? In the first-label ranked seam model one keeps nonnegative unit masses over actual admissible records (gap t, physical arc u→v, exact first-t set), with sentinel endpoints. At (v,r) match mass and each membership moment of the before-v set on entering and leaving. Finally require y_ij+y_ji=1 for distinct jobs, with y_ij the aggregate incoming mass at j that has already emitted i. These are constraints on a *joint* record, not separate membership constraints without a common distribution.

The full record polytope equals the hull of structural words iff on the direct sum of the local nullspaces the following map is injective:

    δ ↦ ( Σ_{v,r} Σ_{A∈F(v,r): i,j∈A} δ(v,r,A) )_{i<j}.                 (2)

Indeed take entering minus leaving measures at each occurrence. Telescoping the product of membership bits i,j gives one at the finish, y_ij+y_ji in total from the emissions of i,j, and minus the corresponding entry of (2) from the remaining discrepancy. Zero δ allows ordinary unit-flow decomposition joining each exact before-set, hence gives only words obeying every window and every precedence. Conversely a kernel vector can be realized up to positive scale: for each nonzero local discrepancy take prefixes ending at the incoming record of v from words witnessing its positive entries, and suffixes starting at the outgoing record of v witnessing its negative entries with opposite sign. Both totals coincide. Add these separate splices and normalize. All discrepancies are as prescribed; no decomposition can have nonzero δ. This recaps the first-degree case of DELTACHAIN.

In particular full exactness implies e≤binom(n,2). For n≥3 even

    e ≤ n(n−3)/2.                                                        (3)

The pair array is symmetric with zero diagonal and every row sums to zero, since for a fixed (v,r) and fixed i each A containing i contributes r−2 times to that row sum. The n row tests are independent: weights c_i with c_i+c_j=0 on all distinct pairs must vanish. Without the additional pair tests exactness is simply e=0. This includes every family on at most three chains, since at fixed v,r the count on v's chain is fixed, the other two counts sum to a constant, and the tail probabilities of the first of them already determine the entire distribution.

## 2. A two-layer lemma

Take subsets of a finite ground set at cardinalities t and t+1. Assume each layer separately is affinely independent in its incidence-vector representation. The bipartite graph joining pairs differing by one element is **2-degenerate**, so it has at most twice as many edges as vertices.

Suppose instead some nonempty subgraph has minimum degree at least three. Pass to a connected component, then a 2-connected piece C all but at most one of whose vertices still have degree at least three in C. To see this directly, at any cut vertex retain one component avoiding the previous exceptional vertex, together with the cut vertex as the new exception. If the cut vertex was the exception, any component works. Every step strictly reduces the size, and a graph of at most two vertices cannot satisfy the preserved condition.

Let d count the distinct coordinates flipped along edges of C. All other coordinates are constant on C. Each side lies in an affine space of dimension at most d−1 because the cardinality is fixed. Hence |C|≤2d counting vertices.

Start with a shortest cycle in C. While some vertices remain unvisited choose a shortest path joining two distinct visited vertices, with at least one internal vertex and all internal vertices unvisited. Such an ear exists: every remaining component has at least two distinct old neighbors by 2-connectivity. Each coordinate used on the initial cycle is flipped at least twice. Each coordinate new on an ear is also flipped at least twice there, because the old connected subgraph had constant value on that coordinate. At least one old coordinate must change, since the endpoints differ. Thus an ear of length l adds l−1 vertices but at most (l−1)/2 new coordinates. Edges between visited vertices never introduce further coordinates.

It follows that |C|≥2d, with equality forced at every stage. If no ear was needed the shortest cycle is chordless, contradicting the degree condition. Otherwise the last ear has odd length at least three, so at least two internal vertices. Each has degree exactly two in C. A chord would shorten the ear; an additional edge from an internal vertex to an old vertex would likewise give a shorter ear, going to the opposite endpoint if the old vertex is one of the two endpoints. All outside vertices of the ear were already visited at this last step. This contradicts the one-exception condition, proving the lemma.

## 3. True two-step records

Make a vertex for each first-t set I appearing in any structural word, including the empty and full sets. Arcs A→A+v are indexed by (v,r,A) above; + denotes adjoining an element. There are E arcs and at most E+1 vertices. Paths splice freely at I: preceding jobs form exactly the same set, all window ranks are preserved, and the common prefix set is a down-set. Thus the number D of genuine adjacent records with real endpoints, including their exact sets, is

    D = Σ_I indeg(I) outdeg(I).

Here is a bound that does **not** multiply all of E by n. With m listed DAG edges,

    D ≤ 4E + (2n+m)n² + 4ne.                                             (4)

Consider a word with u,v at ranks t,t+1 and prior set A. If they can be interchanged, then A+u ∈ F(v,t+1) and A ∈ F(v,t). This incidence edge identifies the original record uniquely, since u is the coordinate added. For each v remove e(v,r) sets per rank to leave independent columns. The lemma gives at most 4E edges in total between the retained layers, counting each layer at most twice. Removed vertices have at most n cube neighbors apiece, adding at most ne.

Otherwise either v's release equals t+1, u's deadline equals t, or u must precede v. The first case contributes at most n times N(v,release(v)) per v, as there are at most n candidates for u. Similarly the second contributes at most n times N(u,deadline(u)) per u. Together these cost ≤2n³+2ne. In the precedence case the two jobs must form a **cover**: an intermediate job on a longer directed path could not be placed. A cover is a listed edge. For fixed u→v, the records inject into all before-u sets over its ranks, at most n²+Σ_r e(u,r). Sum over covers; the excess term is at most ne because u has fewer than n distinct out-neighbors. This proves (4). Using the actual number of covers can help. Endpoint records add at most 2n.

In particular a first-degree exact instance has O(n³) states and O(n³+mn²) transitions. A sparse DAG with m=O(n) has only cubic many transitions. More generally e is allowed to be nonzero, even when (2) is not injective. No width parameter or assumption about numerical fees entered (4).

## 4. Enumerate without an oracle per trial

First propagate releases forward and deadlines backward on the DAG, separating endpoints by at least one along every edge. This preserves all legal words. Reject empty windows. Given a legal prefix, completion is equivalent to matching the remaining windows on the remaining ranks. In a matching, any inverted comparable pair can exchange labels: both endpoints of the earlier-required label's window are strictly earlier. Exchanging increases the sum of occupied ranks times any fixed strictly increasing topological numbering. This ends in a precedence-respecting assignment. The prefix was a down-set, so no edge across it is violated.

For intervals, matching requires and suffices that each interval of ranks contain at most its length in job windows wholly contained there. Indeed a set violating Hall's condition has a union of windows split into interval components, at least one of which also violates it. For the Hall step, from an unmatched job of a maximum matching search alternating unused job-to-slot and used slot-to-job edges; no unmatched slot is reachable, so the reachable jobs outnumber their neighboring slots. Empty clipped windows are rejected separately. The first global matching may also be found by filling slots in increasing order with a released unplaced job of smallest deadline: in any feasible assignment that job can trade places with the one in the current slot.

Now assume a prefix with at least one completion. At the next rank t let

    s_b = b−t+1 − #{unplaced i: deadline(i) ≤ b},   b≥t;
    b*  = first b≥t with s_b=0.

All slacks are nonnegative and n is tight. A job i can be emitted next iff

    all its predecessors are placed,  release(i) ≤ t,  deadline(i) ≤ b*.

The last inequality is necessary by the tightest initial interval. It suffices because after removing i and rank t, intervals starting later than t+1 have unchanged containment tests, except that removal of i can only help. The intervals [t+1,b] impose precisely that i belonged to every formerly tight [t,b]. If some deadline equals t, the b=t test forces that unique job, so no remaining clipped window becomes empty. Empty suffix is immediate.

Enumerate the graph by memoizing its reached prefix sets. A depth-first traversal can roll back remaining predecessor counts, the ready mask and a range-minimum tree for s. On choosing i update slacks by −1 for b<deadline(i); past slots are ignored in every first-zero query. Roll back after returning. Intersect the ready mask with precomputed release and deadline masks to list precisely the children. Including rollback the total number of successor counter touches is bounded up to a constant by

    Σ_{v,r} N(v,r) outdeg_DAG(v) ≤ mn²+ne.

Exact bit-vector keys in a comparison dictionary give O(ceil(n/W) log(E+2)) word operations per lookup with W-bit words. One can copy the whole key per inserted vertex. A collision-checked hash table is an alternative; an unchecked fingerprint changes the problem. Masks, range updates, adjacency lists, and the dictionary give a deterministic graph construction bound

    O(n² + mn² + ne + (E+1) ceil(n/W) log(E+2))

in elementary word operations, taking W large enough for indices. The range-tree logarithm is covered since a nonempty instance has E≥n. Memory in words is O((E+1) ceil(n/W)+n²+m), including the incidence lists. Even without a promise of exactness, stop if E exceeds n³+binom(n,2) to refute it. Otherwise ordinary linear elimination on the columns indexed by (v,r,A), testing local masses and memberships and common pair rows, decides injectivity in polynomial time; these are small integer entries, and the minor bounds give polynomial bit size. For n=1,2 the local defects vanish directly.

## 5. What the algorithm optimizes

Use arcs as states and consecutive arcs as transitions, generated by the two incidence lists at each I rather than materializing D. The fee to enter v after set A is exactly

    p_v (L + Σ_{i∈A} O_i) + q_v O_v.

Maintain prefix sums with the set keys. Any linear combination of total fee, directional adjacent gains, risks, and unary rank costs now takes O(E+D) arithmetic operations by a longest path in increasing rank. A reverse pass gives best continuations; scan transitions once more to recover the best value forcing every directed adjacent pair at each rank, taking maxima for repeated occurrences. A sparse answer table can be used, or a dense O(n³) output. Minimum fee alone needs just the set vertices and E arcs, and compares to the hard cap exactly. In particular all forced-link minimum fees, hence their budget-feasible support, are available by this procedure.

Maximizing the actual nonlinear objective under an individual hard cap is another matter. Multiple resource labels at a state may be needed. The size bounds above are for structural states and physical transitions, **not** for such labels, and exact structural hulls clipped by an average cap need not be integral. Nor does a cubic asymptotic bound alone imply a 5-second or 256 MiB implementation at 500 jobs. These are positive structural and oracle results, not test scores.
