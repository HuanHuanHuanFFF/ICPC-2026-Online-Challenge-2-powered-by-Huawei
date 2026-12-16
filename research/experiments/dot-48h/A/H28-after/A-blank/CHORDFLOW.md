# CHORDFLOW: minimizing the true fee on interleaved tight assignment faces

Private hand derivation. No experimental run. This is an exact polynomial reduction for a restricted neighborhood. The directions of the convex clock are common to all groups. The assignment faces must first be taken on complete within-group choice sets. Arbitrary interchange with a sparse, already constrained assignment is not justified.

## 1. The result

Partition the jobs and the actual ranks into corresponding groups, with equal sizes on each side within a group. A job must be assigned to a rank of its own group. Groups may be interleaved arbitrarily in the real order. Give each rank t a clock index ρ(t), nondecreasing in real order and **strictly increasing within each group**. Take common clock points X₁,...,X_R in counterclockwise order on a strictly convex polygon. Each vertex is distinct and no three vertices are collinear. One or two clock indices can be extended with unused vertices.

For example use k bands in row order and one group per column, assigning the same clock vertex to every slot of a row. A fixed guard job can instead be a singleton group of its own. No relation is required between the clock coordinates and the original p or O totals.

Write V_i=(p_i,O_i), and det(a,b)=a₁b₂−a₂b₁. For each group independently retain **all** assignments minimizing the auxiliary cost

    Σ_{ranks t in group} det(V_{job at t}, X_{ρ(t)}).

The resulting product of tight assignment faces is the starting domain. Minimize the **true** all-pairs fee C over it, after imposing:

* arbitrary original rank windows;
* arbitrary DAG edges within each group;
* any cross-group DAG edge whose two job supports do not strictly alternate in the real order. The supports here are their possible ranks in the starting faces. Strict alternation means four distinct ranks a<b<c<d with a,c possible for one job and b,d for the other, in either orientation.

The minimum, or a proof that this restricted structural family is empty, follows from one ordinary directed minimum cut with O(n) vertices and O(n²) arcs, after polynomial preprocessing. Equal-(p,O) jobs are allowed. Compare this minimum to B for feasibility on the specified domain. This is not a reduction of arbitrary DAG-constrained assignment, nor a claim of true-score optimality. An expensive or empty face does not prove infeasibility outside the face.

The mechanism is as follows. A tight matching is planar in each group. Its independent face heights vary by at most one. Each unit height increment redistributes job vectors by nonnegative forces along chords of the common clock polygon. Two such redistributions have nonpositive mixed physical fee, even for faces sharing ranks. Remaining constraints are differences of heights.

## 2. Tight supports and planar graphs

Use an optimal assignment and potentials w_t,z_i in each group satisfying

    w_t+z_i ≤ det(V_i,X_{ρ(t)}),   equality on assigned edges.

Their existence and the tight-edge characterization follow by the negative-cycle argument in NONCROSS.md §2. Equal vectors within a group have equal z and identical tight supports. Merge those jobs into a type h with demand equal to the number of its jobs. Slot nodes have demand one. A matching now means zero-one incidences meeting these demands. For a type h write V_h and z_h for its common values. Although individual jobs can have different windows and precedence edges, do not impose them yet.

Find the incidences used by at least one matching and those used by every matching. One method is to orient unused edges from slot to type and used edges from type to slot for an arbitrary tight matching. An edge is flexible exactly when on a directed cycle. Indeed any such cycle can be toggled and the difference of two matchings decomposes into such cycles. Discard never-used edges and put aside the fixed incidences with their demands accounted for. Keep the complete list of possible slots per type for the later window test, including any fixed incidences. Every remaining edge lies on a cycle.

Place the slot vertices of one group at their clock points. For fixed notation in this group put H_t=−w_t. Then the plane

    L_h(X)=z_h+det(X,V_h)

is below all the lifted heights H_t of the group, and attains equality at every possible slot of h. For two distinct types h,g, the convex hulls of their possible slot points lie on opposite closed sides of the line L_h=L_g. In particular their interiors cannot cross. This also proves the no-alternation condition for different types in the same group.

For an explicit planar embedding of the flexible graph, use the convex hull of the **flexible** slot points of each type. With three or more of them place its type vertex in the interior, and join it radially to its own slots. With two use the segment between them, placing its vertex in the middle. Hulls can share vertices or a boundary segment, but radial spokes from an interior point do not follow a boundary segment. A segment used by two two-slot types needs a precaution: both types then have remaining demand one and occupy the two ranks between them. No other flexible incidence touches those ranks. Draw this isolated four-cycle separately; its height orientation will be specified in §5. No flexible type has degree one. Incident spokes around a type follow the cyclic order of its ranks. Every slot is on the external boundary of its own component.

Every bounded face has a simple cycle boundary. One justification is to split a connected component at cut vertices into biconnected blocks. There are no bridges. A simple cycle of a block cannot enclose any part of another block: the other block, sharing at most one vertex with it, would need at least one of its two or more slot vertices strictly inside. All slot points are extreme vertices of the ambient polygon. Hence the simple bounded faces of the blocks remain faces in the whole embedding. Their number adds to the full bounded-face count by the cycle-rank formula. Equivalently one may use separate block embeddings, with all exterior heights zero.

## 3. Only one bit per bounded face

Orient every incidence edge e from slot to type. Let l(e),r(e) denote its left and right faces. For a fixed tight matching x⁰ every other matching can be written

    x_e=x⁰_e+h_{l(e)}−h_{r(e)},       h_exterior=0.

Use separate exterior normalizations per connected component. Indeed the assignment difference is an integral circulation. Decompose it into oriented simple cycles, adding +1 or −1 to the heights of their enclosed faces according to orientation. Conversely face differences automatically conserve every vertex sum by telescoping around that vertex. Thus the full conditions are integral heights and 0≤x_e≤1.

At any slot, traverse incident edges from its exterior sector to an arbitrary incident face f. The height difference between two matchings at f is, up to sign, the difference of the numbers of selected edges in that consecutive run. All edges point out of the slot and a matching uses exactly one. Therefore this difference is at most one in absolute value. Every bounded face touches a slot. This bounds the variation between **any two** allowed height vectors, not merely between one vector and the reference.

The inequalities are difference constraints h_b≤h_a+c with lengths 0 or 1. In the graph of these constraints the coordinatewise maximum is distance from the exterior, and the coordinatewise minimum is minus distance to the exterior. Both are feasible, by the triangle inequality; every face can reach and be reached from its exterior. After subtracting the minimum vector each height is therefore one bit or a constant. All remaining bounds are implications, bit fixings, tautologies or contradictions.

No assertion of independent realizability of any four bit corners is needed. The fee below will first be extended algebraically to the entire bit cube.

## 4. The displacement created by a face

Increasing one bounded-face height by one changes each incident slot's vector by the outgoing type vector minus the incoming one, walking the boundary with the face on the left. The slot vertices on that walk occur in counterclockwise polygon order. Indeed arcs connecting alternating boundary vertices of a disk could not be disjoint, and the positive orientation agrees with the ambient hull at a supporting line. Outside this cycle the displacement is zero.

For a face with q≥3 slot vertices, list their clock points as Y₁,...,Y_q in that order, cyclically. Write A_i for the type vector between Y_{i−1} and Y_i on the walk. The displacement at vertex i is

    d_i=A_{i+1}−A_i.

The two incidences of this type witness a supporting plane with slope A_i in the convention L(X)=constant+det(X,A_i), attaining the two lifted heights on that side of the q-gon. The inequalities at all other q-gon vertices hold because the auxiliary assignment was complete within its group. In particular the heights need not be chosen anew for each face.

**Chord-force lemma.** There are symmetric γ_ij=γ_ji≥0 such that

    d_i = Σ_{j≠i} γ_ij (Y_j−Y_i).

To prove it, lift the q points by their H heights. Project the lower faces of their convex hull and triangulate any coplanar cells. This gives a triangulation of the convex q-gon: every boundary vertex is extreme even after projection. In the coplanar case use any triangulation. Write g_T for the slope of the lower supporting plane of a triangle T in the same determinant convention.

Across a boundary edge Y_{i−1}→Y_i with adjacent triangle T, its prescribed slope satisfies

    A_i−g_T=γ_{i−1,i}(Y_i−Y_{i−1}),      γ_{i−1,i}≥0.

The planes agree along that edge. At the third triangle vertex, on the left of the oriented edge, the prescribed plane is no higher than the triangle plane. Since det(point−Y_{i−1},Y_i−Y_{i−1}) is negative on the left, the sign follows.

Across an interior diagonal Y_i→Y_j with left and right triangles L,R, the two lower planes similarly give

    g_R−g_L=γ_ij(Y_j−Y_i),     γ_ij≥0.

At a point of the right triangle its own plane is no lower than the other one. The determinant with the directed edge is positive on that side. Reversing the diagonal reverses both differences, so the coefficient is symmetric. Coplanar triangles just give zero.

Around vertex i move through its triangle fan from the incoming boundary plane to the outgoing one. The first change is γ_{i−1,i}(Y_{i−1}−Y_i), every interior change crosses a diagonal outward from i from left triangle to right, and the last is γ_{i,i+1}(Y_{i+1}−Y_i). The telescope gives the lemma. Chords unused by the triangulation have coefficient zero.

## 5. The two-slot face and geometric exceptions

For q=2 the two incident type planes agree at both slot points Y₁,Y₂. Their slope difference d₁ is parallel to Y₂−Y₁. It has the required nonnegative orientation as well. In a positively oriented boundary Y₁→g→Y₂→h→Y₁ the outgoing type g lies to the right of the directed chord, or on it, and h lies to the left, or on it. This follows from their opposite supporting half-planes and the radial embedding. At least one lies strictly off the chord unless both flexible hulls are this very segment. On the hull of g one has L_g≥L_h, and on the hull of h the reverse. Since

    L_g(X)−L_h(X)=det(X−Y₁,V_g−V_h),

it follows that d₁=V_g−V_h=γ(Y₂−Y₁) with γ≥0, and d₂=−d₁. In the isolated identical-segment case one may choose the cycle's orientation so this holds. It has no adjacent bounded face, and either orientation is a valid exterior-normalized height variable. Equal vector types within the group have already been merged.

The argument also covers a group with just two slots. Repetition of a clock index **between** groups is harmless; within a group it would destroy the distinct-vertex argument. Arbitrary collinear supporting triples are not covered. Coplanarity of lifted faces is a different issue and was allowed in §4.

## 6. The true fee is submodular in the face bits

For an actual permutation put V_t=(p,O) of the job at real rank t. Up to a constant independent of the assignment the pair fee equals

    (1/2) Σ_{s<t} det(V_t,V_s).

Indeed the symmetric half is (1/2)[(ΣO)(Σp)−ΣO_i p_i], and the antisymmetric half is displayed. The initial and q terms are also constant. Express each V_t as a base vector plus the sum of face-bit displacements from §4. This affine expression is exact on the allowed heights by the assignment-flow equations. Substitute it into the antisymmetric half and keep the same constant off-domain. This defines a specific quadratic extension. Replace squared bits by bits. The extension does not pretend that incidences violating 0≤x_e≤1 are real assignments.

A single chord from slot u to a later slot v contributes +a at u and −a at v, with

    a=γ(X_{ρ(v)}−X_{ρ(u)}),     γ≥0.

This is precisely the lemma, writing one term at each end. Consider a second chord +b at w and −b at z>w from the other face. For four distinct real slots the bilinear coefficient is zero for disjoint or nested pairs. When u<w<v<z it is det(b,a), by the four terms in the antisymmetric sum and its factor 1/2. For w<u<z<v it is det(a,b).

In the former case the projected clock indices obey

    ρ(u)≤ρ(w)≤ρ(v)≤ρ(z).

The point for w is on or to the right of the directed chord from the point of u to that of v, and the point for z is on or to the left, by counterclockwise convexity. Hence det(a,b)≥0, so det(b,a)≤0. Coincident indices or a common endpoint on the clock polygon cause no sign problem. The latter real order is symmetric.

Two faces in the same group may change the **same physical slot**. For each pair of chord contributions in that situation, break ties by placing the first chord before the second at every shared real slot. Then do the opposite. In each of the two virtual orders, weak clock order still holds, and neither chord has equal clock indices at its own endpoints. Each bilinear coefficient is nonpositive by the preceding proof. Their average is the exact physical coefficient: different-slot terms are identical in both orders, and same-slot terms cancel by antisymmetry. This is an algebraic device, not an assertion about feasible corner assignments.

Adding the chord contributions proves that every mixed coefficient between **distinct** face bits is nonpositive. Diagonal terms merely change a unary coefficient. Thus the exact minimum of the fee on the height domain is a binary submodular optimization with difference constraints.

## 7. Restoring windows and DAGs without assigning identities too early

Call a type the equal-vector jobs **within one group**. For every DAG edge i→j between different types, use the prescribed non-alternation of their supports (automatic in one group) to tighten

    r_i≤max support(j)−1,       l_j≥min support(i)+1.

These are necessary and sufficient for that edge on distinct occupied slots: a remaining inversion b=rank(j)<a=rank(i) would give min support(i)<b<a<max support(j), a strict alternation. Propagate all DAG edges in topological and reverse topological order for strict release and deadline bounds. Empty windows immediately fail.

For a type with demand d let t₁<...<t_s be its possible real slots, including fixed incidences. Each of its d jobs now has an interval of permitted **indices** in this list. An empty one fails. To be able to match the individual jobs to the d selected slots of this type, require for every index interval [a,b] that

    number of selected slots in [a,b]
        ≥ number of jobs whose entire permitted interval lies in [a,b].

Necessity is clear. For sufficiency, take any subset of jobs and split the union of their permitted intervals into connected components of indices. Applying the bound on each component and adding gives at least the number of jobs in the subset as selected neighbors. This is the matching condition, or equivalently one can run earliest-deadline assignment to the selected slots. Same-type DAG edges are then satisfied by earliest deadlines with propagated windows: any still missing predecessor of a released job would itself be released and have a strictly earlier deadline. The exchange proof for choosing earliest deadline simply exchanges the chosen job with the one assigned now in any feasible matching. Other-type edges remain automatic. Job identities inside a type do not change C.

The left side above is a fixed count plus a sum of flexible incidence flows around a consecutive angular sector at the type. Their order is the cyclic order of their rank points around its radial center. Including or skipping the fixed incidences does not change that order. Since all arcs point into the type, the sum of their height differences telescopes to **one difference of two face heights**. A sector crossing the cyclic start works the same way; the full sum is fixed. For degree two either sector order works. Thus each interval bound adds only a difference constraint. The potentially many labels of a type need not be tracked through the graph cut.

## 8. Work, reconstruction and boundaries

Use any ordinary directed-cut representation of a nonpositive mixed term: for −w x_i x_j with w≥0, add the directed capacity w from i to j and the unary correction −w x_i, taking one on the source side. Apply standard terminal arcs for unary terms. A constraint x_i≤x_j is the same arc with a capacity exceeding the sum of all finite capacities. Fixings use the corresponding terminals. First exclude contradictory implications/fixings or check afterwards that no hard arc was cut. Doubling the true fee avoids half units. The geometric coefficients γ need never be computed; they certify the signs of the **directly expanded** integer objective.

The planar incidence graphs have O(n) total vertices, edges and faces. All initial within-group assignments and potential computations fit O(n³) arithmetic work. Flexible edges can be identified by directed strongly connected components. Embedding and angular orders may use the convex hulls and the known cyclic order. Total nonzero face-slot displacements are O(n), by counting face incidences, so direct expansion costs O(n²) work. For a type with s possible slots the interval right sides in §7 can be tabulated in O(s²+d) by counting lower and upper endpoints and taking two-dimensional cumulative sums. The total of s over types is O(n), giving O(n²) such constraints. The rest is one cut on O(n) vertices with O(n²) arcs. These are theoretical counts, not a tested five-second implementation.

Recover the selected slots from the heights, reassign individual jobs within types, and recompute the original fee, budget and all structural conditions. If a cross-group DAG edge has alternating supports the individual trimming proof is unavailable. One must further restrict or otherwise handle it before treating the result as a structurally legal optimum. With a single global strictly convex group, NONCROSS.md gives a simpler second-assignment solution. Interleaved groups are where the signed interaction proof adds value.

TREFOIL.md gives a three-row example in which two columns must simultaneously take their other tight cyclic assignments. Each changes the true fee by +11 on its own, but their mixed coefficient is −60. The cut captures the joint −38. In the example's clock triangle, the X column face has chord coefficients γ₁₂=7, γ₁₃=1/2, γ₂₃=1 and the Y column has 2,1/2,1 respectively. This illustrates why the auxiliary face is not just a way to select one fixed permutation.
