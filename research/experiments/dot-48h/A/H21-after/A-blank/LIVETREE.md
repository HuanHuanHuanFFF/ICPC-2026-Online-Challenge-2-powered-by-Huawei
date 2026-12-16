# LIVETREE: the hard budget preserves the whole live path lattice

Hand proof after H14. This supplies a budget extension to WEATHERVANE.md and an integer strengthening of the cheapest-bridge argument in SPANNING.md. No execution or solver change.

## 1. One additive budget

Let a finite acyclic directed graph have a source s, sink t, an edge fee c and at least one s→t path with total fee ≤B. This is the sole resource constraint; the graph already encodes the structural language. Define d_v as the cheapest v→t fee, p_v as the cheapest s→v fee. An edge e:u→v is **live** iff

    p_u + c_e + d_v ≤ B.

That is exactly existence on some affordable path. Keep only live edges and their vertices. Distances p,d there have not changed, since a cheapest prefix or suffix of a live vertex can be combined with an appropriate affordable continuation or beginning.

Take one outgoing edge attaining d at each nonterminal vertex, forming a directed tree toward t. Write S_v for this tree suffix and P_v for an arbitrary cheapest prefix. For each edge outside the tree use the bridge

    B_e = P_u e S_v.

The base path S_s and all B_e are affordable. The distinction between deleting **dead edges** and deleting just dead vertices is essential.

**Theorem.** The integral signed path-flow lattice of the whole live graph, including unaffordable recombinations, has an integer basis of these affordable paths. There are exactly |E|−|V|+2 of them for distinct source and sink, with counts in the live graph. Thus for any linear projection, the integer span and affine hull of the affordable paths agree with those of the whole live graph under that projection.

To prove it, give a signed flow the coordinates consisting of its total source mass and its values on all non-tree edges. Conservation at the internal vertices in topological order uniquely recovers each remaining outgoing tree flow by subtraction. Integral coordinates give integral flows. In these coordinates the base path has total one and no non-tree entries. Sort the remaining coordinates by topological order of their tails. Bridge B_e contains e, no later non-tree edge and no other non-tree edge of that same tail. The bridge columns therefore have triangular pivots all equal to one. This is an integer basis. Path vectors all have mass one, so their integer expansions use coefficients summing to one, which also proves the affine claim.

A useful direct identity for any live path R, with χ denoting edge incidence, is

    χ(R) = χ(S_s) + Σ_{e:u→v on R} [χ(P_u e S_v) − χ(P_u S_u)].

Both terms inside every bracket are affordable. The prefix terms cancel separately per bracket and the suffixes telescope. For a tree edge the bracket vanishes. This gives a short signed expansion even when a basis-coordinate computation would produce large coefficients.

The statement is **not** equality of convex hulls. For example two independent binary choices with costs 0,1 each and cap 1 have affordable words 00,01,10. All edges are live but 11 is not a convex combination of the affordable words.

## 2. Transporting tied prices through the cap

Suppose the true quantity is an additive edge sum and the proposed representation is another edge sum with linear constraints on its prices, such as a common price for each emitted physical word. Given any proposed coefficients, the discrepancy is linear in the path vector. It vanishes on affordable paths iff it vanishes on the affordable basis, equivalently iff it vanishes on every live-graph path. Constants can be charged against total source mass. Thus the cap creates **no further additive identities once the live graph is fixed**.

For the windowed prefix/context graph of WEATHERVANE.md the consequences are explicit. Keep only the before-sets of actual live occurrences of each h-word state and each (h+1)-word transition. Take an arbitrary tree on each remaining before-set family; the former one-job exchange witnesses and cross-gap bridges need not still be affordable. The same potential equations (1) there, on these sets, are necessary and sufficient. Indeed their source, destination and edge occurrences are precisely those of the live graph, where the ordinary common-suffix proof applies without cap. A path consisting entirely of live edges may exceed B; it is used to check price equality, never to claim affordability.

Even without the graph proof, two affordable histories ending at a common state always have the cheapest suffix in common. They need not have identical affordable continuation sets. This distinction explains why discarding states alone is not a valid argument.

If a nonlinear objective is not known to be edge additive, first apply the affordable-rectangle criterion of SPANNING.md. On success take its edge prices as an additive extension on the live graph, then apply the preceding test for the desired price tying. On failure no such tied representation exists. Equality on affordable paths uniquely determines the extension's path values on the live graph; individual edge potentials remain nonunique.

## 3. Nonnegative deviations from the cheapest tree

For any live edge set

    r_e=c_e+d_v−d_u ≥ 0.

The tree edges have r_e=0, and every path has exact fee d_s+Σ r_e. Every path is uniquely determined by its ordered non-tree edges: between those edges follow the tree. Replacing the last non-tree edge and all that follows by the tree suffix from its tail removes precisely one non-tree edge and never increases cost. Iterating connects any affordable path to the base by affordable suffix replacements. This does not imply connectivity by single task exchanges or by bounded physical-link distance.

If every non-tree r_e is at least a positive δ, at most floor((B−d_s)/δ) deviations are possible. The number of affordable paths is then bounded by the sum of binomial coefficients of the number of non-tree edges through that depth, since their order is fixed topologically on any path. Zero-price alternatives invalidate this particular counting bound.

These are one-resource facts. With several separate budgets two live histories may have no affordable suffix in common, and a live graph need not possess an affordable basis of the above form.
