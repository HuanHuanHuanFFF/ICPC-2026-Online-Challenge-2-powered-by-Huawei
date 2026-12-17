# WINDROSE: the tournament and the order have the same weighted rank hull

Hand proof only. No bibliographic priority claim. Here the DAG is arbitrary, the rank windows unrestricted, all p_i>0. The objective of the first part is a **linear** functional of weighted ranks, which includes the raw ordered-pair fee of the scheduling problem. No assertion about arbitrary adjacent profits or satisfaction of a hard budget by every draw.

## 1. A relaxation in which directed cycles are allowed

Use ≼ for the reflexive transitive closure of the DAG, ≺ for the strict order. Orient every pair of distinct jobs one way, obtaining a tournament T. Require:

* T agrees with every precedence;
* for each v, the in-neighborhood I_v={x:x→v} is an order ideal.

Thus the out-neighborhood J_v={x:v→x} is a filter: if v→x and x≺y then y→v would imply x→v, and y=v would contradict the precedence. Equivalently, for every oriented pair i→j, all pairs in

    (↓i) × (↑j)                                                          (1)

have that direction. Here the down/up sets include their named elements. The rectangle never meets the diagonal. Another equivalent condition, given agreement with the precedences, is that no directed triangle uses a comparable pair. Indeed a failure of the ideal condition is just a triangle x→y→v→x with x≺y, and conversely. Call such a tournament admissible. A linear extension is an admissible tournament but not conversely.

For each job define the outgoing mass

    q_i(T) = Σ_{j:i→j} p_j.                                              (2)

This q is local notation, **not** the original input output-price q_i. The incoming mass, weighted midpoint, and weighted completion rank of a job are all obtained by subtracting q_i(T) from fixed constants. For an arbitrary coefficient list O_i, the variable fee is

    C(T) = Σ_i O_i q_i(T).

For a linear extension this is exactly Σ_{i before j} O_i p_j. It is meaningful on every tournament.

**Theorem.** Every vector q(T) of an admissible tournament lies in the convex hull of the vectors q of actual linear extensions. Thus the two convex hulls are equal. One can generate an extension with exactly this vector in expectation or, for specified O, deterministically get one of cost at most C(T).

## 2. A pivot identity

Select a pivot v with probability p_v/P where P=Σp_i. Keep the orientations inside I_v and J_v, place I_v before v before J_v, and orient all cross pairs from I_v to J_v. The two induced subinstances are admissible and every extension made by this concatenation respects the DAG. The only flipped pairs are u→w for u∈J_v,w∈I_v. Each is in precisely the directed triangle

    v→u→w→v

with this pivot. For that choice of pivot its fee increment is O_w p_u−O_u p_w. A given directed triangle contributes to the expected increment numerator exactly

    p_v(O_w p_u−O_u p_w) + p_u(O_v p_w−O_w p_v)
       + p_w(O_u p_v−O_v p_u) = 0.                                       (3)

These are exactly the three possible ways its opposite edge is flipped at this step. Summing by triangles proves the weighted mean increment is zero, for every coefficient list O. Recursing independently in the two sides preserves this equality at each stage. Cross terms between distinct already separated parts depend only on their contents. The eventual tournament is an actual extension. Applied to each coordinate in turn the same distribution has expected q equal to the initial q(T), proving the theorem.

Nothing here preserves every pair indicator. A directed triangle in an empty DAG can have all three desired indicators equal to one but no linear extension can have that. Nor does this preserve absolute ranks in expectation when p is nonconstant. If p is constant it does preserve expected ranks, which still need not give pointwise rank-window legality.

### A constructive form

At each step at least one pivot has nonpositive fee increment by (3); take any such pivot and recurse. One can maintain all one-pivot increments in O(n³) time and O(n²) storage over the entire procedure. Initialize by visiting all triples and adding each directed triangle's three opposite-edge increments. After splitting a current part, for every triple not contained in either child subtract its contributions to the surviving pivot candidates. To visit exactly these triples, enumerate those containing the pivot and then those meeting both children (two vertices on one side and one on the other). Each triple is discarded at its first separation only. Orientations **inside** children have not changed, so remaining contributions are correct. Scanning current parts for pivots and forming the partition costs O(n²) in total. This is an arithmetic bound, not a performance estimate.

Even an explicit convex combination of at most n words may be obtained with polynomially many arithmetic operations. A partial object is an ordered concatenation of already fixed singletons and active induced subtournaments, with all interpart arcs forward. At each of n rounds expand one active part per object, choosing one vertex as pivot in each child of this expansion, and declaring that pivot fixed. Use the probabilities from §2 normalized inside the active part, taking a one-vertex part literally. Each object now has one more fixed vertex. This preserves the weighted average vector q. Compress the new list of at most n² objects to at most n by linear dependence elimination: all q lie on the affine hyperplane Σ_i p_i q_i=Σ_{i<j}p_i p_j. When there are too many, take coefficients of affine dependence and shift mixture weights in that direction until one becomes zero, preserving nonnegativity and the mean. Repeat. At the final round all objects are extensions. This is not necessary just to obtain one nonworse witness.

## 3. A conflict graph with a single vertex for each incomparable pair

Sort labels by nondecreasing O_i/p_i, breaking ties in any consistent total order. Use i<j for this numbering in this section, independent of ≺. Write

    d_ij = O_j p_i−O_i p_j ≥ 0           for i<j.

Relative to the unconstrained sorted fee C_S, every reversal of i<j costs d_ij. Reversals j≺i are compulsory, i≺j forbidden. For each incomparable pair give the preferred orientation i→j one graph vertex of weight d_ij. Two **distinct** preferred orientations i→j and h→k conflict exactly when

    j ≼ h    and    k ≼ i.                                                (4)

In particular shared endpoints are possible since ≼ is reflexive. This graph need not be bipartite. The fully explicit graph can have O(n²) vertices and O(n⁴) edges.

Then the minimum ordered-pair fee over all extensions is exactly

    C_S + Σ_{i<j, j≺i} d_ij + minimum weight of a vertex cover in (4).       (5)

First, an extension cannot retain both preferred arcs of a conflict: i before j, j≼h, h before k, k≼i is impossible. Therefore its reversed incomparable pairs form a cover.

Conversely, from the independent complement of a cover, take the union of the preferred rectangles (1) and all strict precedences. No rectangle hits the diagonal or contradicts a precedence because i,j were incomparable. Two rectangles contain opposite orientations iff (4) holds: opposite entries would give j≼h and k≼i by transitivity; in the other direction (1) for i→j forces k→h. Thus the partial orientation is consistent. It is closed under (1) by construction. Fill every missing pair in the direction of any one fixed topological order. For a filled i→j that order also directs (1) forward; if an opposite direction of a rectangle entry had been present already, closure would already have forced j→i. Hence filling in this way gives an admissible tournament. Its reversals form a subset of the given cover apart from the fixed costs, and all weights are nonnegative. Apply §2 to get an extension costing no more. This proves (5), with no assumption that a minimum cover itself is a transitive orientation.

For an optimal cover and any consistent filling as above, the resulting tournament costs exactly the optimum. Every pivot has zero increment, and every recursive outcome is optimal: no final outcome is cheaper than the minimum, while their finite positive-weight average is that minimum. This concerns the **cost**, not the preservation of initially selected preferred arcs of zero penalty or even of all original positive preferred arcs across the later pivot process. Conditioning on an arc of the DAG does preserve it.

A generic weighted vertex cover is still a discrete optimization problem. Formula (5) is an exact reformulation with a route back to a feasible order, not by itself a polynomial-time solver of arbitrary precedence scheduling. For a bipartite conflict graph it is the usual minimum cut: source capacities are left vertex weights, right vertex weights lead to sink, and each left-to-right conflict gets capacity greater than all vertex weights combined. A finite optimal cut selects the left vertices on the sink side and right vertices on the source side, exactly a minimum cover.

## 4. Forced blocks

For a prescribed consecutive word Z check its internal order against all comparable pairs, and reject if an outside job must lie between two members. Otherwise contract it to one superjob of weight P(Z), output O(Z) and fixed internal pair cost E(Z). The induced DAG is acyclic: a cycle through the superjob would give a forbidden strict intermediate outside Z. Extensions of the contraction expand to exactly the desired orders. Apply (5) to the contraction, add E(Z), and add the original instance constant L₀Σp_i+Σq_i O_i exactly once. This handles one directed link as the special case of a two-label block. It does not say that one minimum cover simultaneously gives every conditional answer.

For general hard rank windows, valid implied precedences can be added first, dropping the windows then giving a lower bound. For example, disjoint windows force an order. Imposing arbitrary restrictions by simply demanding that all tournament degrees lie in windows would not make the weighted pivot procedure preserve them pointwise.
