# SEXTANT: physical adjacency probabilities invert the entire slot flow

Pure hand proof after H14. No test, code or timing claim.

**Result.** Fix *one* position-monotone transposition script and allow all its commutations of disjoint closed slot intervals. Include all intermediate permutations, not just the two endpoints. On this family:

1. The probabilities of the ordinary directed consecutive links, with no slot labels, determine the **entire flow** through the layered slot graph. A left-to-right inverse uses only additions and subtractions. The inverse remains valid for signed linear combinations of orders.
2. Consequently every additive full pair-order objective (in particular the original fee), any arbitrary unary rank cost, and even **rank-specific** adjacent rewards can be rewritten exactly as tariffs on the ordinary directed links. Tariffs depend on the chosen script, not on the unknown order within the family.
3. Construction, inversion, checking whether a proposed adjacency matrix is in the convex hull and computing a tariff all use O(n²) arithmetic operations. This is not a bit-complexity or floating-point stability guarantee. The hull also has the integer decomposition property proved in §6.

Unlike STAR.md the tariff is **not universal across scripts**. It can price repeated pair flips inside a script, because the allowed combinations of links constrain one another. The result does not solve a nonlinear or hard-budget problem just by taking an expectation.

## 1. Domain, including long jumps and passive stays

Take two permutations P and Q of n jobs. A script is a sequence of transpositions of slots l<r, from P to Q, where each job's successive positions are monotone. The moving job at l travels right and is called a + job; the one at r travels left and is a − job. Each job has a single sign, given by its final minus initial position. A job with equal positions has sign 0 and never moves. An interior occupant of (l,r) is **not** moved by this exchange, even if it is still due to move later. A transposition can jump over arbitrarily many jobs and the same pair of jobs can reverse order more than once.

Each event e covers the **closed** slot interval [l,r]. Keep its order relative to every other event with intersecting interval; take transitive closure. This defines a poset. Every linear extension is a valid script since adjacent incomparable events are disjoint and can commute. Any prefix of any such extension is an ideal of events, and conversely every ideal occurs this way. Its permutation is well defined since all commutations are disjoint. The orders to be studied are the permutations of these ideals. If the recorded script has structural feasibility at every step, this property persists under these commutations: every prefix set at a fixed cut is one that occurs in the recorded script, because the events spanning the cut form a chain. Thus each prefix is a DAG ideal, includes all jobs due and excludes those not released, as for the ZIPPER rules and the topological lines of ZIPSET.md. The algebra below does not require feasibility; it also restricts to any chosen subfamily of orders.

For completeness, at slot t let L_t be all events covering it in order. The possible stages are h=0,…,|L_t|, selecting the first h events there; store the job i(t,h) at that stage. An event passing through an interior slot contributes a **separate stage with the same job**. Never collapse such stages.

For boundaries t=1,…,n−1, partition the stages on either side by the number k of selected events common to L_t and L_{t+1}. Each k gives a complete bipartite block linking the left stages to the right stages. No other links are allowed. A graph path, one stage per slot, specifies an ideal: the linked stages select the same initial segment of their common events, so an event is selected consistently throughout its interval. The slot lists then enforce exactly all required precedences of events. Conversely every ideal gives a path. Every stage and edge lies on a complete path: individual stages are realized along the original script, and for any edge the prefix to its first state can be attached to the suffix from its second.

Each side of a block has **one or two** stages. Between common events, a change on t alone must be an event ending at t. It replaces a − job by a + job. A subsequent event ending at t cannot occur before the occupant has changed again. An intervening event changing the occupant must start at t and would cover both slots. Likewise a change on t+1 alone must start at t+1 and replaces a + job by a − job. In particular:

    if there are two rows in a block, their jobs are distinct, − then +;
    if there are two columns, their jobs are distinct, + then −.

Passive events at either of these slots necessarily cover both, so are between blocks, not inside a block. This argument allows the newly arrived job to be already at its target.

Write e for the event count, d_f=r_f−l_f for spans, and F=Σ_i |pos_Q(i)−pos_P(i)|. Then Σ_f d_f=F/2≤⌊n²/4⌋ and e≤F/2. There are n+F/2+e stages and at most 4(n−1+F/2) transition edges. The recorded script builds the lists in O(n²) time by scanning each event's interval. A fully live system of shortest prefix lines has exactly this form by ZIPSET.md, but that equivalence is unnecessary for the proof here.

## 2. Two uniqueness lemmas for *physical* links

For two real jobs i,j the physical link i→j means that j immediately follows i in the permutation. Its label does **not** disclose its position.

**Lemma A.** If i and j have opposite signs, or either sign is 0, then any appearance of i→j in this family is at the same physical boundary t.

Proof. A 0 job fixes the boundary immediately. Otherwise suppose ideal A has the link at t and ideal B at u>t. Both i and j stand farther right under B. Suppose i is + and j is −. All events moving i occur in a fixed chronological chain: each departure from a reached slot shares that slot with the arrival. The extra moves of i under B therefore belong to B\A, with intervals covering the whole slot segment [t,u]. The extra moves of j under A belong to A\B and cover [t+1,u+1]. These segments share at least slot t+1, even for u=t+1 and even if a move jumps **over** that slot. Thus an event of B\A and one of A\B touch the same slot, making them comparable. This is impossible for two ideals. Reverse the roles for the other signs. ∎

**Lemma B.** For a stage s at slot t with two outgoing transitions, call its source job i and the two possible jobs at t+1 x (a +) and y (a −). Select the distinguished link

    i→y if i is +,    i→x if i is − or 0.

For any one distinguished physical link, there is **only one** stage with two outgoing transitions at which that link can occur. All other occurrences, if any, are in rows with a single outgoing transition at that same boundary.

Proof. Lemma A fixes t for every occurrence, whether distinguished or not. In a two-column block the right + job x departs from slot t+1 in an event starting there; the right − job y arrives there in that event. A particular + job can depart from that slot at most once, and a particular − job can arrive there at most once, by monotonicity. Thus the selected target can be one of the two alternatives in at most one block. Within that block the source occurs in just one row, by the signs in §1. This proves the assertion even if the same source occupant stays put through many passive events and faces several different two-column blocks. The target then distinguishes the blocks. A settled target can recur later in many single-column blocks; these occurrences must be subtracted rather than ignored. ∎

The last proviso is essential. For example P=123456, script (2,3), (4,5), (1,6), Q=632541. The physical link 2→5 occurs after the first two exchanges as the distinguished link from the settled + job 2, and persists in a different, forced row after the third exchange passes over both jobs. Treating its total frequency as the first edge's flow would be wrong.

## 3. Explicit inverse

For a possibly signed weighting of complete orders let W be the total mass and M[i,j] the total mass of orders using physical link i→j. Include dummy 0 before the first and optionally after the last job. For ordinary probability distributions W=1. Even without dummy entries,

    M[0,i]=W−Σ_{j real} M[j,i],     M[i,0]=W−Σ_{j real} M[i,j].

Maintain the mass a_s at every stage s of the current slot. First-slot jobs distinguish its stages: there is either no event touching 1 or exactly one, since the − job arriving there has settled and no event can pass through slot 1. Thus initialize a_s=M[0,i(1,s)]. At n=1 this is the whole procedure.

At each boundary t:

1. Every row s with only one successor sends its full a_s there. Group these forced amounts by the emitted physical link. Call the total D_t[i,j].
2. For each row with two successors, let i→j be its distinguished link. Assign flow **M[i,j]−D_t[i,j]** to that edge and the remaining a_s minus this value to the other.
3. Sum incoming flows at each right stage to obtain its mass, then move one slot forward.

Lemma B ensures the formula accounts for *every* occurrence of the distinguished link, and so the induction determines all transition and stage masses exactly. Forced totals require only one array with the touched entries cleared per boundary; do not clear an n² table at every step.

The incoming flows represent potentially many different earlier histories. Only their sum into the **same stage**, not into the same job label across stages, is used. This is exact for recovering consecutive stage pair masses; the distribution of earlier histories jointly with their later continuations need not be determined. No Markov assumption about the supplied weighting was made.

## 4. A sparse integral coordinate system

Let b be the number of 2-by-2 blocks. Let a be the number of initial stages (one or two). Without specifying the total W, arbitrary signed graph flows have independent coordinates given by those a initial masses and one freely chosen outgoing flow in every branching row. Conservation determines the rest.

Each event starting at a slot l>1 gives exactly one two-column block at boundary l−1, accounting for one branching row, or two when the block is 2-by-2. The number starting at 1 is a−1. The number of independent flow coordinates is therefore

    a + (e−(a−1)) + b = e+b+1.

Choose the a first-job links and the distinguished physical link of each branching row. They are distinct by Lemma B. The map from independent flow coordinates to these physical masses and the inverse of §3 are integer linear maps inverse to each other. Indeed the chosen masses at a boundary are the selected branch flows plus forced flows already determined from earlier coordinates. This gives a triangular integer change of coordinates with diagonal one. For fixed W the affine dimension is e+b, and the nonnegative hull has that dimension too: averaging paths that visit every edge gives a strictly positive flow on all edges.

In particular the ordinary link vector has enough information to recover all stage and edge masses **linearly**, not by using inequality constraints, tie-breaking or an optimization oracle. Coefficients need not be chosen once for all possible scripts.

## 5. Exact tariffs by running the linear inverse backwards

For an additive objective with arbitrary weights on slot stages and adjacent stage pairs, substitute the linear inverse in §3. The transposed calculation produces physical link tariffs in time linear in the number of arithmetic operations of that inverse. Explicitly, record each assignment as an addition or subtraction of earlier entries. Initialize output adjoints with the objective weights. In reverse order, for v=x+y add the adjoint of v to both x and y; for v=x−y add it to x and subtract it from y. Inputs M then carry the desired tariffs. Constants can be assigned to all first links, whose total mass is W. This proof applies to unit point masses on individual orders, so the identity is exact **per order**, not just for a particular mixture.

An arbitrary directed ordered-pair objective H(π)=Σ_{i before j} c_{ij} also fits. At an exchange x M y → y M x (M here a word of interior jobs), the increment is

    c_{y,x}−c_{x,y}
      + Σ_{z in M} (c_{z,x}−c_{x,z} + c_{y,z}−c_{z,y}).

The interior word at execution is fixed under disjoint commutations. Sum these increments over selected events and add H(P), even when a pair flips repeatedly. Charge an event's increment at its left endpoint in all stages after its selection there, using cumulative sums by slot. This costs O(n²) in total. For the original fee use c_{ij}=O_i p_j and add L₀ Σp_i+Σq_i O_i. Unary position functions, including nonmonotone ones, are direct stage prices. Slot-dependent adjacent prices are direct transition prices.

Thus, for example, for this script one can compute tariffs T_{ij} such that

    C(π) = Σ_{i→j in π, including 0→first} T_{ij}

for every represented order, with arbitrary constant terms absorbed. Sparsity here refers to needing only the selected coordinates of §4. An endpoint gauge or a different basis may be preferable numerically. The proof counts arithmetic operations and does not assert an implementation-safe magnitude for every transposed intermediate.

## 6. Recognition, integrality and limitations

For a proposed physical matrix, run the inverse. Reject if any flow is negative, if the initial sum is not W, or if summing the resulting flows back to **all** physical labels does not reproduce every supplied entry. Otherwise conservation gives a nonnegative path decomposition: repeatedly follow positive flow from start to finish and subtract the smallest flow there. Each path is a represented order. This proves membership in W times the convex hull for W>0. The verification uses O(n²) arithmetic operations, not counting an explicit path listing. Integer W and entries give integer reconstructed flows; subtracting integral path weights decomposes the matrix into exactly W represented orders with multiplicities. No rounding is necessary.

Several limits matter.

* A list of allowed physical links alone does not characterize the family. For P=123456,Q=456123 the canonical script gives all stable merges of 123 and 456. Order 152436 uses only supported links including the endpoints but violates the order of 456. The inverse must still check the reconstructed flows.
* The local graph flow is not generally the complete path law. With P=12345 and disjoint swaps (1,2),(4,5) separated by fixed job 3, equal mixtures of both/neither and of exactly one swap have identical stage and two-stage masses but different long-range correlations. They need not have the same distribution of total fee or nonlinear score.
* The inverse applies to a single script class. Arbitrary multi-line unions in ZIPFAN.md need not admit this tariff. Nothing here turns an expected budget bound into guaranteed feasibility for every sampled order.

