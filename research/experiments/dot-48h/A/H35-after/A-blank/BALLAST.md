# BALLAST: one-sided incidence from arbitrary moment order

Standalone hand proof. No runs or literature-priority claim. This generalizes the one-good-layer inequality in STARBOARD; the argument is algebraic instead of a graph separation.

## 1. Inequality

Let F be a family of t-subsets of a finite ground set. Assume its columns

    ( 1[S⊆A] : |S|≤d )          A∈F

are linearly independent over the reals, for an integer d≥0. For each (t+1)-set H write q_H=#{i∈H:H−i∈F}. Then

    Σ_H (q_H−d−1)₊ ≤ max(0, d|F| − d(d+3)/2).                            (1)

In particular the number of one-coordinate edges from F into an arbitrary next layer G is at most d|F|+(d+1)|G|. The reverse bound follows by complementation, which preserves the span of moments through d by expansion of products of complementary bits. No assumption at all is needed on G.

For d=1, (1) gives |F|−2 when nontrivial. For d=2 it gives 2|F|−5. The coefficient d cannot be lowered uniformly: take all complements of d-subsets on n elements, letting n grow for fixed d≥1. Their columns are independent since the product of the d specified absence bits isolates each point. Each complement of a (d−1)-set has n−d+1 deletions. The left side divided by |F| tends to d.

## 2. Two ends of an incidence

Use different real numbers c_i for the ground labels. Put T(A)=Σ_{i∈A}c_i. Give each incidence H=A+i a signed scalar a_{H,i}. Impose

    Σ_i a_{H,i} c_i^j = 0     at H,  0≤j≤d,
    Σ_i a_{A+i,i} c_i^j = 0   at A,  0≤j<d,                               (2)

with sums over its incident edges only. At the H ends the free dimension is exactly Σ_H(q_H−d−1)₊ by the univariate Vandermonde rank.

We claim that the A tests kill every remaining vector. Fix a set S of at most d labels. Add the H equations for H containing S, and subtract the A equations for A containing S, initially for powers j<d. Only incidences completing S in the last coordinate survive. Thus

    Σ_{i∈S} c_i^j D_i = 0,       D_i = Σ_{H⊇S} a_{H,i}

where i ranges only over S and a missing edge has weight zero. The distinct c_i give D_i=0 individually. Consequently the same difference of sums vanishes also for j=d. For S empty it vanishes identically at all powers. Since the H tests at power d hold, the values

    b_A = Σ_i a_{A+i,i} c_i^d

have all moments through d equal to zero on F. The hypothesis implies each b_A=0. This includes the case d=0, with no lower A equations.

Now multiply every edge weight by T(H). The H tests remain true. The A tests through d−1 remain true as well because T(H)=T(A)+c_i and we just proved the A test at degree d. By repetition, (2) and the degree-d extension hold for weights multiplied by every nonnegative integer power of T(H). At a fixed A, the incident numbers T(A)+c_i are distinct. Their powers, already in the A mass tests, force every edge weight to vanish.

This proves injectivity on the H-end solution space, giving the simpler bound d|F| immediately. To see the subtraction in (1), let B_{A,j} denote the A output rows for j<d before imposing them. For each j=0,...,d−1 and h=0,...,d−j there is a row relation over the H-end solution space:

    Σ_A T(A)^h B_{A,j} = 0.

Indeed T(A)^h c_i^j=(T(H)−c_i)^h c_i^j, of degree at most d in c_i at that H. If the H-end space is nonzero, some H has ≥d+2 eligible deletions, with that many distinct T(A). Therefore these relations are linearly independent for each j by Vandermonde and use disjoint row indices across j. Their count is d(d+3)/2. This proves (1).

## 3. Another first-degree consequence of the geometric proof

This observation uses STARBOARD §1, not needed for (1). In the single-exchange graph on affinely independent t-sets, consider all cliques of size at least three obtained by single deletions of a shared (t+1)-set, and all such cliques obtained by single additions to a shared (t−1)-set. Call these negative and positive cliques. Join opposite types when they share an edge. The resulting bipartite graph is a forest.

Indeed suppose a cycle passes through a negative clique Q. Each positive neighbor on the cycle meets Q in just two vertices: their intersection and union are fixed, leaving only two choices. Distinct positive neighbors use different edges of Q. After deleting Q's vertices in the original exchange graph, every other clique on that cycle still has an exterior vertex. Consecutive ones on the remaining path still have a shared exterior vertex because a different negative clique shares at most one point with Q. They therefore lie in one exterior component touching the endpoints of two distinct edges of Q. This contradicts the three-branch obstruction of STARBOARD. By (1) and complementation, the total number of these signed cliques, and hence of shared-edge incidences, is at most 2 max(0,|F|−2).

The general argument in §2 does not require the existence of any clique graph or any underlying scheduling interpretation.
