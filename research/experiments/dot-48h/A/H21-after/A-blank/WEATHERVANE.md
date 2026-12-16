# WEATHERVANE: a fixed-word transposition lift and the windowed price equations

Pure hand proof after H14. Allowed permutations obey a DAG and integer rank windows. A **physical** k-tariff is a sum of prices on consecutive words of length up to k, using a single function for all occurrences of the same ordered word. Constants are allowed. We do not impose the hard fee filter here. OCCULT.md gives a more compressed single-job core system in the absence of additional windows; fixed windows can disconnect that particular core argument.

## 1. Hidden one-job exchange has a literal witness

Fix a feasible ordered consecutive word U of length l at one start t. Suppose the two sets of jobs preceding U

    A ∪ {i},       A ∪ {j},       i≠j and i,j outside A and U,

are both possible. The actual realizing schedules may be very different.

**Lift.** There exist two legal schedules with precisely these before-sets differing by just the transposition of i and j. In particular the word itself, the orders outside it, and the ranks of all other jobs can be identical. The two swapped slots need not be adjacent to U.

Propagate releases forward and deadlines backward on the DAG, as in DRAWBRIDGE.md. Both i and j are incomparable to each other and to every member of U, since their relative orders reverse between the two witnesses. Their outside predecessors are all in A and their outside successors are all on the common right side.

On slots 1 through t−1 match A and one completely free placeholder, ignoring precedences. This is possible by replacing the one exceptional job in either left witness. Among all such matchings choose the **latest** placeholder position s. Every job after s in this matching has release greater than s. Otherwise it could be swapped into s, giving a later placeholder.

Every predecessor of i or j has a position strictly earlier than the relevant exceptional job in some left witness. Each such exceptional-job position is ≤s, so all those predecessors have releases <s. They must therefore be before s in our latest-placeholder matching. The position s itself satisfies both jobs' releases because it is at least their respective left-witness positions. It satisfies their deadlines because each can also be placed on the right. Cap the deadlines of the union of the two predecessor sets at s−1, and pin the placeholder. The remaining jobs A have a matching on the remaining slots, as just proved. The cap was applied to an ideal and preserves monotonicity; sorting by feasible deadline order or repairing inverted comparable pairs yields a legal topological placement of A.

On the common right side take instead the **earliest** free placeholder. Every job before that placeholder there has a deadline strictly below the placeholder's slot: otherwise swapping would make the placeholder earlier. Each successor of i or j has a later deadline than the placeholder in view of its corresponding right witness. Thus those successors are all later. Raise their releases as required, repair the right side topologically, and use the same two filled sides with i and j interchanged. All crossing relations to U and between the common sides agree with the original sets. This proves the lift.

This argument is only for a **single difference on each side**. It does not assume that any two arbitrary legal before-sets can be transformed into each other using a prescribed matching of their differences.

## 2. The fixed-word graph

For each realizable ordered word U, let B_U be the family of distinct before-sets. At a fixed start, connect sets whose difference consists of one exchanged job. This subgraph is connected: pin U at that start and apply the ZIPPER exchange towards another schedule, swapping consecutive opposite signs among unsettled jobs. The pinned slots stay fixed. Each step leaves the before-set unchanged or exchanges one job on each side. By §1 each graph edge can also be realized on its own by one physical transposition.

Across different starts use DRAWBRIDGE.md: between each two successive feasible starts one can choose a nested pair of before-sets, joined by exchanging the word with one neighboring group whose size is the start difference. Choose just one such bridge across each gap. This gives a connected graph, even when the start set has holes. Let T_U be any spanning tree using these edges. If only the consistency system below is wanted, any tree of B_U works, but the described choice gives concrete local witnesses.

## 3. A necessary and sufficient pricing system with windows

Take 2≤k≤n and h=k−1. Let the true path objective be the sum of arbitrary **set-dependent** increments g(S,v) for appending job v to prefix set S. For the original integer fee one may take g(S,v)=p_vΣ_{i∈S}O_i with the fixed terms external. An arbitrary directed pair sum takes g(S,v)=Σ_{i∈S}c_iv.

For each feasible h-word u introduce one potential difference per oriented edge of T_u, using the negative when traversing backwards. Denote the signed sum along the unique tree path from A to B by d_u(A,B). These differences represent potential values Φ_u(A) up to an arbitrary per-word offset.

For each feasible word w of length k write u for its first h letters, u′ for its last h, a for its first letter and v for its last. For each oriented edge A→B of T_w impose

    d_u(A,B) − d_{u′}(A+a, B+a)
        = g(B∪set(u), v) − g(A∪set(u), v).                     (1)

All the indicated shorter-word sets exist. For the fee the right side is simply p_v times the change in total O of the before-set. In particular on a one-job exchange it uses only the two exchanged O values.

**Theorem.** This system is consistent iff the objective admits a physical k-tariff on every structural schedule. The number of real variables is Σ_{h-words u} (|B_u|−1); the number of equations is Σ_{k-words w} (|B_w|−1). Both can be exponential. The formula does not depend on the choice of tree.

Proof. A k-tariff is equivalently a function on the initial h-word, a price on each k-word, and optionally a function on the final h-word. Charge shorter words at their ending letter through each length-k window, and handle their initial occurrences via the first h letters. Conversely a first or last h-word price is physical by subtracting its occurrences with a predecessor or successor from its total occurrences.

With a tariff in hand, record at each state (A,u) the cumulative tariff less the true prefix objective through u, excluding the possible terminal price. Two histories reaching this same state have exactly the same continuation choices: position is fixed by |A|, previous jobs are fixed as a set, the context is u, and no prefix resource is being filtered. Hence their differences must agree, by following a common feasible suffix and using the full-path identity. Call this value Φ_u(A). The transition price for w must then be

    g(A∪set(u),v) + Φ_{u′}(A+a) − Φ_u(A).                      (2)

Equality of (2) at both ends of an edge in T_w gives (1).

Conversely integrate the chosen differences along each tree, starting with any root value. Equation (1) makes (2) constant over the connected family B_w, so use it as a physical price. Start by charging the true first-h prefix sum plus Φ_u(∅). Finish by subtracting Φ of the final state, whose before-set is exactly the complement of its final word. Everything telescopes to the required objective. This proves the equivalence.

If all legal occurrences of a k-word have identical total preceding output O, the fee's right side in (1) is zero there. If this holds for every k-word then zero differences suffice. Conversely nonzero right sides are not by themselves obstructions; a solution may transport them through the two neighboring h-contexts. Local feasibility of words without their compatible before-sets is not adequate.

## 4. A direct negative check

Suppose a literal transposition of i and j is legal around a middle list M, with the relevant part changing from i M j to j M i. For the original fee the change is

    O_j p_i − O_i p_j + (O_j−O_i) Σ_{v∈M}p_v + (p_i−p_j) Σ_{v∈M}O_v.

If two such pairs of schedules have identical ordered neighborhoods through h positions on both sides of each exchanged job, including end truncations, and the two exchanged slots are more than h positions apart in each pair, then every physical k-tariff gives the same change in the two pairs. Indeed every affected word sees just one exchanged job and its specified neighboring letters. A difference in the displayed true changes is an immediate four-schedule obstruction, without solving (1). The check is sufficient to refute, not guaranteed to find every failure.

The hard budget cannot simply be included by deleting individual states: two prefixes with the same set and context may have different remaining resources. For a budget-filtered path graph the affordable-rectangle test in SPANNING.md is the relevant comparison.
