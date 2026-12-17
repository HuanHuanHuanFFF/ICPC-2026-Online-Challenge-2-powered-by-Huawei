# MASTHEAD: the exact moment threshold at a ranked meeting of arbitrary chains

Hand proof. Unlike the triangle test in DELTACHAIN, the main equivalence here uses a complete fixed-sum box of chain counts. The degree obstruction works for any subfamily; the converse on a smaller family needs actual admissibility. No runtime or literature priority claim.

## 1. Statement

A prefix at a specified rank has h chain counts

    0 ≤ x_i ≤ L_i,     Σ x_i = R,

where all quantities are integers, 0≤R≤L=ΣL_i. A count includes exactly that many initial jobs of the corresponding chain. We are given all membership moments through order d: total mass and, for every set of at most d jobs, the mass containing all of them. Equivalently, these are all joint marginals on at most d count axes. Indeed, thresholds within one chain reduce to the largest one, and joint tail probabilities recover point probabilities by finite differences.

Set M=min(R,L−R). The exact minimum order that determines **every** distribution on this layer is

    d_* = h − b_*,

where b_* is the fewest blocks in a partition of the h axes satisfying

    |B| ≤ 1 + min_{i∈B} L_i        for every block B,
    Σ_B binom(|B|,2) ≤ M.                                                 (1)

For zero axes take b_*=0. Empty chains may be retained. A singleton block costs zero, so the minimum always exists. Fixed lower bounds can first be subtracted from the counts, lengths and sum in the evident way.

## 2. Polynomial and the difficult direction

Suppose two measures have the same moments through order d, and take their nonzero signed difference δ. Its polynomial is

    P(X) = Σ_x δ(x) ∏ X_i^{x_i}.

It is homogeneous of degree R with individual degrees ≤L_i. If d≥h−1 the last count is determined by the others, so no difference is possible. Otherwise put b=h−d−1≥1. The zero marginals say exactly that **P vanishes whenever any b+1 variables are equal**. Indeed when these variables are identified, their joint exponent is fixed by the other d exponents and homogeneity, so the coefficients give the corresponding marginals.

We first prove that nonzero P forces a partition into at most b blocks satisfying the individual capacities and having total cost at most R. Order variables by nondecreasing L_i. Let P₁=P. For j=1 through h, take m_j to be the degree in X_j of P_j, and P_{j+1} its leading coefficient in X_j, a nonzero polynomial in the remaining variables. Thus Σm_j=R, m_j≤L_j. Each P_j still vanishes whenever b+1 of its remaining variables coincide, by taking coefficients of an identity.

Now assign real values in **reverse** order, from h down to 1, keeping P_j nonzero after each step. At step j the already assigned values make P_{j+1} nonzero. As a function of the new coordinate, P_j is therefore a nonzero degree m_j univariate. Among values where it is nonzero choose one whose current multiplicity g among the already assigned coordinates is largest. A fresh value of multiplicity zero is always possible. Necessarily g<b.

Put axis j into block g+1. At this moment the old size of that block equals the number of distinct values already having multiplicity **greater than g**. In fact block t gets one entry whenever some value first rises from t−1 to t. Each distinct value of multiplicity greater than g is a root of the current univariate, by maximality. Thus

    old block size ≤ m_j ≤ L_j.

The last axis inserted in each nonempty block has the smallest capacity there. This proves the individual bounds in (1). The sum of old block sizes across all insertions equals the total number of within-block pairs, so this cost is at most R.

If L−R<R instead apply the same proof to

    (∏ X_i^{L_i}) P(X₁⁻¹,...,X_h⁻¹).

This nonzero polynomial has degree L−R and the same individual bounds. It vanishes on the same equal-coordinate diagonals, either by complementation of marginals or by the polynomial identity on nonzero values. Only one of the two applications is needed, so it is a **single partition** satisfying both cost bounds.

## 3. Construction in the reverse direction

Suppose (1) holds with at most b blocks. Form a product of Vandermonde polynomials, one per block:

    V = ∏_B ∏_{i<j in B} (X_i−X_j),      T=Σ_B binom(|B|,2).

Every monomial assigns exponents 0,...,|B|−1 in some order in each block, with alternating sign. Any b+1 equal variables force V=0. Choose integers

    0≤g_i≤L_i−(|B(i)|−1),     Σg_i=R−T.

The available upper bounds sum to L−2T, so this is possible since T≤R≤L−T. Multiplying V by the monomial with exponent g gives a nonzero signed measure on the required layer, with all marginals through d zero. Its positive and negative parts have equal positive mass and normalized separately give two distinguishable distributions that the moments cannot separate.

Thus order d fails precisely when b_*≤h−d−1, proving the formula. A general clipped subfamily still inherits the upper bound d_*. Conversely, any product constructed above with **all** its monomials admissible certifies failure there. This need not exhaust subfamily obstructions by anything proved here.

## 4. Finding the partition without enumerating set systems

Sort capacities L_i increasingly. For a prescribed number b of nonempty blocks, on the current h' remaining axes and b' remaining blocks take the first block of size

    s = min(1+smallest remaining L_i, floor(h'/b')).

Repeat, testing that the resulting sizes cover everything. This is optimal for minimum cost whenever feasible. Indeed one can sort the block sizes increasingly and fill them by consecutive segments of the sorted capacities: crossing assignments can be exchanged, moving the smaller capacity to the smaller block. Thus the smallest size cannot exceed the stated s. If it were smaller, some other block would be at least two larger, since otherwise the floor of the average could not exceed that smallest size. Moving one member from the larger to the smaller preserves every capacity and strictly lowers the sum of binomial costs. Therefore an optimum must start with s, and the rest follows recursively. If the last block cannot cover the remainder, no partition into that many blocks exists.

Splitting blocks only helps both tests. So b_* follows by a binary search with linear work per trial after sorting, O(h log(h+1)) total. For all ranks of one box one can tabulate the minimum cost for each b once in O(h²) and use the threshold M. For example lengths (1,1,1,1) at R=2 admit two blocks of size 2, so d_*=2. Lengths (2,2,2) at R=3 admit a single block of size 3, also d_*=2. With (1,2,2) that last trade is impossible and the order is at most one.

### Testing a proposed trade on actual windowed ideals

For counts after fixing a pivot occurrence, the pointwise structural tests in DELTACHAIN §3 consist of subset bounds supplied by interval Hall tests, and forbidden DAG corners. For a proposed shift and blocks, distinct axes i,j can simultaneously take their largest and smallest exponents respectively, even in the same block. Thus each forbidden corner is checked at those extremes. For each Hall sum of positive parts, maximize independently in each block. In a left test the terms have form (a_i+u_i)₊ with fixed a_i and exponents u_i permuted inside the block. Pair increasing a with increasing u: the increment from raising u is nondecreasing in a, so uncrossing proves this is a maximum. For a right test use −u in the same argument. Ordinary fixed bounds use the one-coordinate extremes. This checks the full translated product without visiting factorially many terms.

## 5. Sharp size transition for the ranked seam system

Recall the local setup. At an occurrence of a job v one chain is fixed. The possible preceding sets are specified by prefix counts in at most h=w−1 other chains, where w bounds the size of a chain partition of the DAG. A ranked seam system keeps at each gap a distribution on (arc, earlier set including tail) witnessed by structural words, and matches the moments of the set before v across its entering and leaving records. Full distribution matching is equivalent to path flow on the actual states and yields exactly the joint structural record hull.

A local kernel can be realized by taking true incoming prefixes with its positive part and true outgoing suffixes with its negative part at that occurrence; all other occurrences agree completely. This is a defect of the joint record hull, not necessarily of every projection. For d≥2 the complementary ordered-pair equations are automatic by telescoping products of membership bits. Without those extra global equations the construction also applies at d=0,1.

For fixed d put q=d+1. Width bound w≤d+2 guarantees exactness. Otherwise let

    b = min(q, w−1−q).
    Φ = min { Σ_j t_j(t_j+1)/2 : t_j≥0 integers, Σ_{j=1}^b t_j=q }.

The minimizers have sizes differing by at most one by a one-unit transfer. The first possible number of jobs with a nonzero local kernel, over all DAGs that admit at most w chains and all closed windows, is

    n_* = 1 + 2Φ.                                                         (2)

Indeed for a failure the number of axes minus the number of blocks must be at least q. Split to obtain equality and delete singleton blocks. The remaining t_j=|B_j|−1 sum to q, their count is at most b, and the capacity test alone requires at least Σ t_j(t_j+1) jobs on these axes, besides the pivot. Conversely give each of t_j+1 independent chains length t_j in block j, add an independent singleton pivot and use full windows. There are at most w chains. At the pivot rank Φ+1, the unshifted product attains the requirement with n_*. Extra jobs may be placed in a fixed initial chain segment below every one of these jobs without increasing the width. For sufficiently many chains the first size is 2d+3; when w=d+3 it is 1+(d+1)(d+2).

For d≥2 this is also the first failure of the full ranked seam system including the global pair equations. At d=1 with the pair equations, width through three stays exact, width four first fails at n=8 rather than 7 (DELTACHAIN), and width five or more first fails at n=5. For the last assertion, (2) rules out fewer than five. Use five completely free jobs indexed cyclically modulo five. At each pivot v in rank 3, on the four others labeled 1,2,3,4 by displacement from v, put signed weights on the two-element earlier sets:

    +1 on 12,34,13,24;      −2 on 14,23.

Each singleton moment vanishes. The total coefficients on cyclic-distance-one pairs sum to 1+1−2=0, and those on distance-two pairs also sum to 1+1−2=0. Summing the five rotated pivot defects therefore cancels every second-moment discrepancy. Combine the five prefix/suffix splices and normalize by their total positive mass. This gives a nonzero defect passing all paired-visit equations, as in the telescoping test of DELTACHAIN.

In particular for n≤500, even without a width restriction, order 249 always suffices for exact local synchronization; order 248 can fail already at 499 jobs. This describes an information threshold, not a compact LP, an efficient unrestricted solver or a claim after imposing a hard fee cutoff on averages.
