# ARBOR · optimum for any positive weighted support tree (AI749–754)

This is an independent extension of TANDEM, allowing arbitrary pair prices and a quite different support geometry. It is a hand proof only.

## 1. Weighted edge model

Let W_xy>0 on the edges of a bipartite tree, zero off it. Choose a cell (X,Y) with probability proportional to W. Parallel copies of the same choice are not distinguished. A latent ticket Z is sampled given the cell; its conditional cell distribution must be a product. The resulting reversible Gibbs move independently redraws both names given Z. As usual for a conditional redraw, the chain on cells and the dual chain on positive-mass tickets have identical nonzero spectrum.

Let r be the maximal correlation of X,Y (zero if one is constant). The greatest possible gap of the cell move is

    γ = (1−r)/(1+r).

This includes arbitrary weights on a band of allowed gaps zero and one, since the corresponding bipartite graph is a path or a disjoint union of paths. Arbitrary disconnected supports have gap zero if more than one component has positive mass: every product ticket stays within one component. Isolated names of zero mass are ignored.

Write d_u for the sum of the incident weights at an endpoint u, and T_uv=W_uv/d_u for the ordinary endpoint random walk, using the undirected edge weight. T is self-adjoint in weights d_u and similar to H=D^{−1/2} W D^{−1/2}, here W denoting the undirected adjacency matrix, D=diag d. Its second largest eigenvalue is r when the tree is not a single edge: on the two color classes its blocks are the two adjoint conditional means, so its spectrum is ± the positive singular values plus any zeros. Connectedness gives r<1. A star has r=0 and a single product ticket suffices. Conversely a nonstar has a three-edge path with a missing corner in its two-by-two table, hence r>0. We treat nonstars below.

Take an eigenfunction z of T at r. Restricting to the two classes gives centered canonical functions, with equal nonzero second moments by adjointness. Conditional independence makes the conditional variances of z_X+z_Y and z_X−z_Y equal. Therefore the Rayleigh quotient of z_X+z_Y bounds the gap by the ratio of their unconditional variances in the order difference over sum, namely γ. It remains to attain this bound, not merely to find one eigenfunction.

## 2. Edge ownership

On a tree every allowed product rectangle is a star or a singleton, since a two-by-two rectangle would be a four-cycle. A ticket can just name a vertex u; on an edge e=uv, assign the ticket to u with probability p_eu, or v with p_ev=1−p_eu. Its mass is m_u=Σ_{e∋u} W_e p_eu. Given u, independently retain u and redraw the opposite endpoint with probabilities W_e p_eu/m_u. Omit zero-mass tickets. More generally any ticket scheme can be merged by star center (choose either center for a singleton) without reducing the gap: this is a coarsening that preserves the product property and increases every expected conditional variance.

The ticket chain Q is reversible with weights m_u, and off its diagonal

    Q_uv=W_uv p_eu p_ev / m_u      (e=uv).

We use the following rule on a branch where a field z and a number b∈[0,1) have been specified:

    p_eu = (z_v−b z_u) / [(1+b)(z_v−z_u)].                      (1)

The same formula interchanging names gives p_ev and the two sum to one. All uses below have z_v≠z_u. In particular the mean of the two endpoint values under ownership on e is b(z_u+z_v)/(1+b). If all edges incident to u use the same b and Tz(u)=b z_u, then

    Σ_{v∼u} W_uv p_eu (z_v−z_u)=0,

and hence, whenever m_u>0,

    Qz(u) = [2b/(1+b)] z_u.                                     (2)

For positivity, root a branch with positive z inside, with value zero or negative at the outside parent. Suppose Tz=b z holds inside, b<1. Starting at a leaf v with parent u, z_u=b z_v<z_v. By induction if all children of v have larger values, then z_u<b z_v<z_v since b z_v is the weighted average over its neighbors. Thus on each such edge 0≤p_ev<1, equality to zero exactly at a leaf. The other side has positive probability. An edge between opposite nonzero signs has both weights positive. Negating an entire field preserves the rule. A singleton branch with b=0 attached to a zero center simply assigns full ownership to the center.

## 3. Finding a spectral center

In a component B of the tree after deleting a vertex, use the principal submatrix T_BB, **not** a newly normalized walk. Let ρ(B) be its largest eigenvalue. It is a nonnegative Perron root. At any vertex u at most one such component can have ρ(B)>r by symmetric interlacing. Point u toward that component if present. There is either a vertex with no outgoing arrow or a pair of opposite arrows across an edge, since the tree is finite.

One strictness fact will be useful. When one component B has ρ(B)>r, every other component A at u has ρ(A)<r. If ρ(A)=r, compress H to the two unit positive Perron vectors on B,A and the unit coordinate u. After subtracting rI, this three-by-three compression has form

    [ ρ(B)−r    0    b₁ ]
    [   0       0    b₂ ]
    [   b₁      b₂   −r ],        b₁,b₂>0.

Eliminating the first positive pivot leaves a two-by-two matrix of negative determinant. There would be two strictly positive eigenvalues in the compression, impossible since r is the second eigenvalue of H.

## 4. A vertex center

Let u be a vertex with no outgoing arrow. Every branch B has b=ρ(B)≤r. Use its own positive Perron vector in that branch, with z_u=0, exactly the field of §2. Assign ownership by (1), including the edge to u. The fields and even the numbers b can differ across branches; no eigen-equation is demanded at u. The center owns positive mass.

In every branch, (2) holds for the principal block Q_BB after omission of empty leaf tickets, since z_u=0. If this block is nonempty, its strictly positive field gives largest eigenvalue 2b/(1+b)≤2r/(1+r). After deleting the one ticket u all remaining blocks therefore satisfy this bound. Symmetric interlacing in weights m proves the same bound on the second eigenvalue of Q.

## 5. An edge center

Otherwise take mutual arrows across uv. Use a global second eigenfunction Tz=r z. Every branch hanging off u away from v has ρ(B)<r by §3, so

    z_B=(rI−T_BB)⁻¹ T_Bu z_u.

The multiplying vector is strictly positive by the power series for the resolvent and connectivity within B. The symmetric statement holds at v. Neither z_u nor z_v can vanish, since a zero on one side would force a zero at the other endpoint by the center equation, then everywhere. The two center signs are opposite by orthogonality to constants. Thus z has a strict single sign on each side of uv. Apply (1) with b=r throughout. The positivity proof works on every branch, and the central edge itself has both ownership shares positive. Equation (2) holds on every active ticket.

To bound all modes let J=diag(√m) Q diag(1/√m), h=diag(√m)z on the active tickets, and a=J_uv>0. Subtract the following positive semidefinite rank-one matrix on the two center coordinates:

    a [ −h_v/h_u      1     ]
      [    1      −h_u/h_v ].

It annihilates h and splits the matrix across the central edge. In each block h has one strict sign; the off-diagonals are nonnegative. After a scalar diagonal shift, Perron's theorem shows that 2r/(1+r) is the top eigenvalue in each unshifted block. Restoring the rank-one term can raise at most one eigenvalue above it. This proves the required bound in the edge case, completing the theorem.

## 6. Cost and scope

The display (1) and every ownership share are local once the center and fields are available. Exact finite spectral claims use real arithmetic. For a smaller practical table one can find r via symmetric tree elimination and inertia with careful handling of zero pivots, or use direct eigendecomposition; the proof is not a claim of numerical robustness for near-degenerate instances. Even an approximate set of shares clipped to [0,1] yields a valid stationary move if the same shares are used to form the redraw, but its gap need not attain the proof bound. Ordinary full joint redraw of a small table is trivial if independence conditioned on one retained ticket is not needed. A tree submodel is useful when shared proposals on many neighboring ports would otherwise force a cascade of serial decisions. No spectral conclusion for that larger model follows automatically.
