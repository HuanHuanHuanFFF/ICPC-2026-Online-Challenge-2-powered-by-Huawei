# MOORING: optimize the quartic family without scanning its physical seams

Static mathematical algorithm. No executable, timings or literature-priority claim. See STARBOARD for the incidence lower bound; the family and all implementation assumptions are restated here. The query primitive used below is justified at the end.

## 1. Class and result

Let n=2(k+l), k≥2 and l≥1. Start with all k jobs U_i preceding all k jobs V_j, plus two chains A₁<⋯<A_l and B₁<⋯<B_l. Use base windows

    U_i  [max(1,i−1), n],     V_j  [1, n+1−max(1,j−1)],
    A,B  [k, n−k+1].

Allow **any tighter individual windows** and **any extra DAG edges**, including between the four groups. Parameters k,l need not be proportional. Designate a scalar score

    λ C + Σ c(x,y),      C = Σ b_i + Σ_{i before j} O_i p_j,               (1)

where c is an arbitrary rank-independent directed adjacency price, both sums in C are over real jobs, and b_i can be the problem's p_i L+q_i O_i. Assume exact arithmetic and comparisons. The p,O need not be collinear or even strictly positive. For the original fee take λ=−1 and c=0; other choices may price both residual risk and neighboring gains. All structural requirements are enforced, **not** merely their relaxations.

In expected O(n³ log² n) arithmetic operations one can compute:

1. the exact maximum of (1), with a maximizing word, or report structural failure;
2. for every directed adjacent pair, the exact maximum of (1) with that pair required;
3. when c=0, all the answers in item 2 even conditioned on the **exact rank** of the pair.

An empty conditioned family has value −∞. Thus one can simultaneously find every arc and rank compatible with **some word of fee ≤B**. The theorem does not claim exact nonlinear maximization under B by a single scalar solve. The bound is for operators, not for listing n-symbol witnesses for Θ(n³) individual queries.

The first k−1 jobs have to be U jobs and the last k−1 V jobs. The middle consists of the remaining U_i and V_j, in this order, interspersed with all chain jobs. For the base instance each choice of i,j and pair of counts (a,b) in [0,l]² supports U_i immediately followed by V_j with chain prefixes of sizes a,b already emitted. Place the other U in increasing index order, then those prefixes, U_i V_j, the remaining chains and the other V in decreasing index order. Thus the single arc *type* U→V accounts for k²(l+1)² genuine two-step records. At k=68,l=182 these are 154,853,136 records on n=500 with 4986 base precedence edges. A naive consecutive-state scan really can be quartic.

## 2. Sparse remainder

Use the graph whose vertices are possible prefix sets I of the base instance and whose directed edges add one job. A dynamic programming state is an edge, recording also the last job; its source set and emitted job determine its target set and rank. Adjacent edges compose freely. Filter emissions by the new window and by containment of every listed predecessor in the source set. With the directed graph acyclic, a completed path is precisely a permitted word. Thus filtering individually is enough; states stranded on one side contribute −∞ from that side. The emission of job x after I has fee b_x+p_x O(I), writing P(S),O(S) for the two sums over a set.

In the early wing, any used set at rank r≤k−1 is the first r+1 U labels minus one exception. Each subsequent early step has at most two candidates. The late wing has the reversed description. In the middle, put z=(a,b) and Z_z=A₁…A_a ∪ B₁…B_b, with that notation denoting sets. The form of I is one of

    (U−U_i) ∪ Z_z,          U ∪ Z_z,          U ∪ Z_z ∪ {V_j}.             (2)

At the first type a nonempty chain prefix has at most two possible last chain labels; a step can emit its omitted U_i or one of two next chain jobs. At the third type a last label can also be V_j. At the second type there are k possible last U labels and k possible next V labels, as well as at most two additional labels on either side. The only potentially quartic transitions here are precisely U_i→V_j. At a wing junction one direction is sparse or there are only O(k²) possibilities at that one junction. The base graph has O(n³) states and, **except for these dense transitions**, O(n³) consecutive-state pairs. It is fine to generate supersets of the possible states by the displayed shapes, connecting by valid one-job additions only and using reachability in the two passes.

All local structural tests in this representation take constant time after quadratic preprocessing. For each job count its listed predecessors in each prefix of each group in the indicated index order. The U,V parts of a set are empty, full, all but one, singletons, index prefixes missing one, or complements of such prefixes. These counts and individual membership entries recover the number of satisfied prerequisites in O(1). Summed numerical features have the same property. For a backward computation reverse the order, DAG, windows, price direction, labels on the chains, and the roles of U and V. Swap p and O, retaining b. This preserves the fee of any subword computed internally.

For combining any optimal prefix and suffix at a set I, the exact cross fee is O(I)P(all−I), independent of their internal orders. Add it once times λ and add the central link price. Correctness holds because any choices of the two paths at matching sets splice: all precedence and window tests use the actual ranks and sets. This proves the usual two-pass formula for every forced **sparse** transition, including its rank. Empty and full endpoints can be treated as zero-cost sentinels. The remaining issue is executing the two passes and extracting their dense answers.

## 3. Separating the delayed job

Write V(x)=(p_x,O_x) and Z(z)=(P(Z_z),O(Z_z)). Use [X,Y]=X₁Y₂−X₂Y₁. Let F_i(z) be the forward optimum through U_i just after the chain prefix Z_z, so that the used set is U∪Z_z. There is no V yet; having U_i last proves it is the delayed U. For z≠(0,0), let f be the first chain label, one of A₁,B₁; let x be the last, A_a or B_b where defined.

Precompute L_{i,f} as the optimum early-wing score omitting U_i, including the link from the last early job to f **but no fee of f**, plus

    λ ( b_{U_i} + p_{U_i}(O(U)−O_{U_i}) ).

In particular L is −∞ if the early wing cannot make the indicated omission. Compute W_{f,x}(z) on just the two chains by their prefix grid, starting at the physical rank k, with those first and last labels. Use their actual windows, listed chain prerequisites, reject required V predecessors, and temporarily count all U as present, both for adjacency-independent feasibility of prerequisites and for charging chain fees. W includes chain-internal links only. These are constant-many start/end types per z and cost O(l²) in all. The deliberately fictitious U contribution to fees is corrected next.

For each i make a mask T_i of allowed z by imposing

* U_i at rank k+a+b passes its own window and predecessor test on (U−U_i)∪Z_z;
* no member of Z_z requires U_i as a predecessor.

The second test is precisely the correction to the fictitious availability. Predecessors of U_i in either chain give lower bounds on the counts. The second test gives upper bounds from the first required successor in either chain. Required V predecessors of U_i give immediate failure. Therefore T_i is given by interval bounds on a, b and a+b (possibly empty). These conditions, early-wing validity and W's tests jointly suffice for the prefix. This also covers edges *into* an early U from a chain: any such requirement invalidates that particular early omission choice unless the affected U is delayed. No assumptions on the extra edges are implicit here.

On T_i and z≠(0,0) one has exactly

    F_i(z) = max_{f,x} ( L_{i,f} + W_{f,x}(z) + c(x,U_i)
                         + λ [V(U_i), Z(z)] ).                           (3)

Off the mask it is −∞. Indeed U_i really contributes p_{U_i} O(Z_z) extra at its own emission, while the fictitious O_{U_i} P(Z_z) must be removed from chain charges. Neither depends on the chain path. At z=(0,0) just use the direct early-wing transition. Formula (3) can also be verified or computed by the sparse dynamic program; its use here is to remove a dense loop.

Let G_j(z) be the optimum **internal suffix** score beginning with V_j after U∪Z_z. Write z'=(l−a,l−b). This is the exact reversed version of (3), with masks T'_j on z'. In particular it needs no information about i. The mandatory cross fee at this cut is

    K(z) = (O(U)+O(Z_z)) (P(V)+P(A∪B)−P(Z_z)).

## 4. Passing the dense seam

For the forward update at the state emitting V_j after U∪Z_z, the part from preceding U labels is

    max_i ( F_i(z) + c(U_i,V_j) ),                                        (4)

plus the fee of V_j times λ. The window and predecessor tests of V_j are independent of i. Paths entering from other labels are sparse. All F_i(z) are known after the early and pre-U portion of the graph, so these dense contributions may be computed in a batch before completing the between-anchors portion and later states. The ordering is acyclic even when the two anchors need not be adjacent: there are no returns to a pre-U state. The reverse computation has the same property.

For each f and last chain type A, fix a≥1 and j. As b varies, insert the following plane for each i:

    h_i(X,Y) = L_{i,f} + c(A_a,U_i) + c(U_i,V_j)
               + λ [V(U_i), (P(A_{≤a}),O(A_{≤a}))]
               + λ ( p_{U_i} X − O_{U_i} Y ).

Use only the interval of b allowed by T_i at that a. Query all b at

    (X,Y)=(O(B_{≤b}), P(B_{≤b})).

Add W_{f,A_a}(z) to the returned maxima. Impossible terms need no insertion. Interchange A,B for the other possible last chain type; take the maximum over the constant-many types and f. This computes exactly (4), with witnesses. The z=0 case uses an ordinary quadratic loop once.

The interval-plane primitive below costs O((k+l) log² n) expected per batch including outputs and witnesses. There are O(lk) batches, giving the stated cubic-log bound. The backward computation in the reversed description is identical.

## 5. Forced answers

For U_i→V_j in particular the desired scalar optimum is

    max_z ( F_i(z) + c(U_i,V_j) + G_j(z) + λ K(z) ).                      (5)

Again fix f, x=A_a, and j. Reverse the role of queries and functions in the preceding batch. Each b contributes the plane in coordinates (X,Y)

    W_{f,A_a}(z) + G_j(z) + λ K(z)
       + λ ( X O(B_{≤b}) − Y P(B_{≤b}) ).

For i query at (p_{U_i},O_{U_i}) over the interval of b allowed by T_i. Add the terms independent of b from (3) and the central link price. The primitive supports this range-of-planes version at the same cost. Repeat with the chain roles reversed. Endpoint z=0 can again be handled directly. Together with sparse transitions this gives every unranked forced optimum and one global maximizing word by stored argmax links.

When c=0, (3) simplifies to L_i+W(z)+λ[V(U_i),Z(z)] on the mask, also at z=0 with W(0)=0. There is no first-label or last-label dependence left in L; W is the best grid cost over endpoints. Write Z_*=(P(A∪B),O(A∪B)). The reversed determinant in G_j is

    [V(V_j),Z(z)] − [V(V_j),Z_*],

because the coordinates are swapped and the remaining chain set is the complement. Absorb its second term times λ into the reversed constant R_j. Then (5) conditioned on a+b=d becomes

    L_i + R_j + max_z ( W(z)+W'(z')+λK(z)
                         + λ [ V(U_i)+V(V_j), Z(z) ] ),                  (6)

where z∈T_i, z'∈T'_j, a+b=d. The feasible a form an interval after intersecting these elementary restrictions; unavailable chain grids simply omit their planes. Build one range-of-planes query structure for each d: planes are indexed by a, evaluated at the sum vector V(U_i)+V(V_j). Thus O(l) batches of O(l+k²) objects give the same total order of work, now returning every rank-specific directed minimum fee. Sparse arcs already had their rank information. Formula (6) does **not** drop arbitrary prices to get a false rank claim; it explicitly uses c=0.

## 6. Exact interval-plane primitive

For completeness, here is one justification in the exact arithmetic model. A batch of m affine functions on the plane and q query points may return the maximum and a winning index at each point in expected O((m+q) log(m+q+2)) operations. Empty input has the obvious answer. An interval condition on the query indices for each plane is handled by a balanced segment tree on the indices: decompose each interval into logarithmically many nodes, and at each node batch the assigned planes with all query points below that node. Conversely, an interval of allowed plane indices per query is handled by the transposed construction over plane indices. Total input and query replication is logarithmic in both versions. This proves the stated squared-log bound.

Here are details of the unrestricted batch so the bound need not depend on a particular external hull library.

Enclose all query points strictly inside a rectangle. Build the upper envelope clipped there by inserting the planes in uniform random order. Comparisons may use distinct formal infinitesimal intercept perturbations (+ε^i for plane i, ε positive tending to zero). They select among ties without changing a strict answer. Distinct coincident slopes then have different intercepts, triple equalities with collinear slopes are absent, and the only finite diagram vertices are ordinary three-plane intersections, two-plane intersections on a side, and corners. All incidences with an extra independent equality are excluded since an extra plane has its own distinct intercept monomial. No query is on an internal edge. Geometric vertices can always be recomputed from their at most three original defining objects. Fixed-degree predicates on them expand to boundedly many powers of ε, so this tie rule uses boundedly many ordinary arithmetic operations and index comparisons per predicate; it is not a numerical tolerance.

At each clipped vertex store the list of future planes strictly higher there, with reverse pointers from those planes. The envelope has O(i) vertices and edges at stage i: its at most i upper cells are convex polygons, and its clipped planar graph has degree three except at corners. For an insertion, the plane's reverse list gives exactly the dead vertices. If empty the plane never wins, by linearity on each old polygon. Otherwise the winning region is convex, the intersection of the rectangle with half-planes above all previous functions. Its corners are the rectangle corners it captures and the crossings on old diagram edges joining a dead vertex and a surviving one. This follows by intersecting each old polygon with one affine inequality; ties of three planes yield a crossing of an old edge. Old edges with both ends dead disappear, and those with one end dead are trimmed. The new boundary is obtained by sorting its corners cyclically, e.g. by orientation from an extreme corner of this convex polygon. Each new crossing's conflict list is a subset of the union of the two old endpoint lists: interpolate the old envelope along that old edge. Test these candidates directly, using the old list alone at a captured rectangle corner. All surviving vertices retain their previous tests against future planes. With pointers and marks, deleting old lists and updating the graph thus costs, besides the boundary sort and a constant per insertion, a constant multiple of the total list lengths at dead vertices and their neighbors. Initializing with the first plane costs O(m).

For an explicit work bound, a potential vertex v has d≤3 defining planes and K(v) planes strictly above it in the whole input. It appears in a uniform i-subset exactly when the defining planes are present and none of those K(v) is present, for candidates with valid rectangle location and local geometry. For i≥8 and j=floor(i/2), the appearance probabilities obey

    Pr_i(v) ≤ constant · Pr_j(v) · exp(−(i−j) K(v)/m).

Indeed the inclusion probabilities of its d defining planes have bounded ratio, and conditional on inclusion the extra i−j draws avoiding the fixed conflicts give the exponential factor. Consequently the expected sum of squared conflict counts over the stage-i vertices is O(m²/i): use the maximum of x² exp(−(i−j)x/m) and the O(j) expected number of vertices at stage j. The same order with a larger constant holds for i<8 directly.

Conditioned on the stage-i diagram and subset, a vertex with list length K dies with probability K/(m−i). The expected length scanned at it and its neighbors is bounded in aggregate by a constant times Σ K²/(m−i), because degrees are bounded and 2xy≤x²+y². Summing O(m²/(i(m−i))) gives O(m log(m+2)). The total expected number of new polygon vertices over all insertions is O(m): in the stage-(i+1) diagram the last plane is uniform, and the sum of cell boundary sizes is O(i+1). Hence even comparison sorting each new boundary gives expected O(m log(m+2)) total. The graph can store the incident plane labels on each edge to evaluate either face.

Finally locate all queries by an offline left-to-right sweep of diagram edges. Between vertex abscissae, nonvertical segments have invariant vertical order; at an abscissa delete ending segments and insert starting segments using the order immediately to the right. The rectangle stays as a boundary. Vertical edges need no open-interval insertions, and the infinitesimal perturbation avoids query abscissae equal to interior vertex abscissae (or one may break sweep ties by a generic axis). A balanced comparison tree gives O((m+q) log(m+q+2)) work for sorting, updates and locating the adjacent segments around each query. Read the incident face and return its original plane value. Randomness affected only the work, not which optimal value was returned.

The construction is a structural compression of this family, not a recommendation to implement a general exact geometric library in a short contest submission. Materializing all dense seams, or confusing average budget clipping with an individual affordable optimum, would both miss what is being claimed.
