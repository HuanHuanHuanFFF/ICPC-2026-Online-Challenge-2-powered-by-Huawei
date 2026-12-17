# STARBOARD: one good layer suffices, but sparse-to-dense transition growth is real

Static addendum to LOWTIDE. The first result is a standalone incidence inequality. The second is an explicit family showing that even zero local defect does not keep the **actual number** of ranked physical records cubic for dense precedence. It does not assert a lower bound on optimization time.

## 1. One-sided incidence

Let F be any affinely independent set of incidence vectors of t-subsets. For each (t+1)-set H let

    Q_H = { H−a in F : a∈H },     q_H=|Q_H|.

Then, summing over **all** H of that size,

    Σ_H max(q_H−2,0) ≤ max(|F|−2,0).                                   (1)

In particular incidence to any higher layer G costs at most 2|G|+max(|F|−2,0) edges; G needs no independence at all. Complementation gives the down-going version. Equality can be attained by making all of F the single deletions of a fixed H.

### The three-branch obstruction

Form the exchange graph on F: two sets are adjacent iff one label is exchanged. Each Q_H is a clique. Two different such cliques have at most one vertex in common: two distinct single deletions reconstruct their union.

Fix Q_H of size at least three. Every component outside it can touch at most two of its vertices. Otherwise choose three distinct touched vertices A_i=H−a_i and, inside the component, a tree to their neighbors, with one edge to each A_i. Taking its minimal subtree spanning the three leaves gives three paths from some exterior vertex P to the A_i, disjoint except at P and with no interior clique vertices.

Orient the edges of this tree arbitrarily. Their incidence-vector differences are independent over the reals. Indeed a dependence would give a zero-sum affine dependence among its points; if all point coefficients vanish, leaf elimination forces every edge coefficient zero. Each difference is itself a directed coordinate edge e_b−e_a. Thus, on the ground labels, these edges form a forest: a repeated edge or cycle would be dependent.

The path between A_i and A_j now uses precisely the unique forest path from a_i to a_j, with its appropriate signs. Its vector is e_{a_j}−e_{a_i} when directed A_j to A_i, and this has a unique representation on the forest, obtained by routing one unit between the indicated labels. In particular all three labels are in a single coordinate tree. Write d for the common median of a₁,a₂,a₃ in that tree, i.e. the single intersection point of the three pair paths. The branch from P to A_i is the common edge set of the two paths ending at A_i; in the coordinate tree this is exactly the path between d and a_i. Its signed displacement is e_d−e_{a_i}. Consequently

    χ_P = χ_{A_i} − (e_d−e_{a_i}) = χ_H−e_d.

Since P is itself a subset this forces d∈H and P∈Q_H, impossible. This proves the obstruction. No assertion that every abstract graph isomorphism of the two edge systems preserves their vertices was used.

### Counting

Induct on |F|. If all q_H≤2 the result holds. Otherwise choose a large clique Q_H. For each component outside it take the subfamily consisting of that component and its touched clique vertices. Its size is at most the component size plus two, and it is strictly smaller than F. Every other large Q_{H'} occurs entirely in one of these subfamilies, since it shares at most one vertex with Q_H and all its exterior vertices are adjacent. Applying induction bounds all their contributions by the total number of exterior vertices. Add |Q_H|−2 and obtain (1).

For example, if the lower layer is not independent but has affine nullity e₀, deleting e₀ points loses at most n e₀ incidences on an n-label ground set. Thus incidence to an arbitrary upper layer costs ≤2|G|+|F|+n e₀. In LOWTIDE this replaces the 4E+ne interchangeable-record term by 3E+ne without ever requiring independence simultaneously on two sides.

## 2. A cubic-state family with quartic physical records

Take n=2(k+l) with k≥2, l≥1, all jobs distinct. Windows use one-based ranks. The precedence DAG is exactly

* every U_i before every V_j (1≤i,j≤k);
* two further disjoint chains A₁<⋯<A_l and B₁<⋯<B_l, given by consecutive links only.

There are m=k²+2(l−1) listed edges. Use the windows

    U_i   [max(1,i−1), n],
    V_i   [1, n+1−max(1,i−1)],
    A,B   [k, n−k+1].

The first k−1 ranks must all be U jobs, since no chain job can occur there and no V can occur before all k U jobs. The last k−1 ranks must similarly be V jobs. Therefore the middle has exactly one U and one V among the chain jobs, with U earlier. Call them the delayed and advanced jobs, respectively.

For any fixed job x at a fixed rank, its distinct feasible before-sets are affinely independent.

* At a rank r≤k−1, exactly r+1 U labels have been released. After excluding x a before-set chooses r−1 of the remaining r. All single-deletion vectors of the same set are affinely independent. The last k−1 ranks follow by reversal and complementation.
* At a middle occurrence of a U or V, the U/V parts of the before-set are fixed. For a U they are all other U and no V. For a V they are all U and no other V. The chain parts are prefixes with fixed total length. The first chain's threshold bits alone distinguish their distributions by finite differences.
* At a middle chain job x, its own earlier chain members are fixed. Among U and V either exactly one U is missing, or all U and no V are present, or all U and exactly one V are present. These are an origin translated by distinct signed coordinate units, together with possibly the origin itself. The rank then determines the count on the other chain. This again is affine independence.

Thus e=0, without even the global paired-visit tests. Nevertheless for **every** i,j and a,b∈{0,...,l} the following word is feasible:

    U except i, in increasing index
    A₁…A_a B₁…B_b
    U_i V_j
    A_{a+1}…A_l B_{b+1}…B_l
    V except j, in decreasing index.

Indeed the early U have index at most their rank plus one, and the final V obey the reflected test. The two middle anchors and the chains fit. These give k²(l+1)² **different** records of just the type U_i→V_j, because the before-set or the ordered endpoints distinguish all quadruples. The number of before-job states itself is at least k(l+1)² by the delayed U alone.

Taking k,l proportional gives Θ(n³) states and Θ(n⁴) records. Taking k of order √n with l proportional to n already gives Ω(n³) records at m=O(n); intermediate densities interpolate the m n² term. At the contest sizes k=68,l=182 one gets n=500, m=4986, and

    4624 × 183² = 154,853,136

real records from the indicated anchor pairs alone. All can be made affordable simultaneously: p=q=L=1, O=0, B=500 gives the same fee 500 on every word. This last choice is only to check admissibility, not needed for the structural count. A solver need not materialize these records. In particular (1) does not preclude compressing the **optimization** by exploiting the special price structure.
