# HORIZON: universal arc pricing explains exactly 6(n−1)/(n(n+1)) of pair-fee variance

Pure hand result after H14. No data, run, code change or assumption about the competition distribution. This is a counterpoint to SEXTANT.md and MATCHLIGHT.md: on **one** monotone corridor physical links suffice exactly. What if we try to price every permutation by the same links?

On the uniform distribution over all n! orders, every nonconstant ordered-pair sum, including the original fee C, has **exactly the same** least-squares explained fraction under unrestricted directed adjacency tariffs:

    6(n−1)/(n(n+1)).

At n=500 that is 499/41750, about 1.195%. The prices may use both directed links and dummy first/last charges; they are not required to preserve positivity. The conclusion also applies with n replaced by the number of arbitrary independently permutable **blocks**, within a frozen exterior. It need not apply to a nonuniform population of good schedules.

A second result gives the exact length of contiguous words required for universal equality, even allowing arbitrary nonlinear prices of individual words. For n≥4 and a nongradient pair fee this length is ceil(n/2) if word prices may see their starting position, and **ceil(n/2)+1** if not. For n=500 the two thresholds are 250 and 251. Below those thresholds a small least-squares problem computes the exact error, with no enumeration of words or orders.

## 1. Centering the pair fee

Write the order as π₁,…,πₙ. A directed pair table c contributes c_ij if i is earlier than j. Its constant part is Σ_{i<j}(c_ij+c_ji)/2. All that remains, of mean zero, is

    H(A) = Σ_{s<t} A[π_s,π_t],       A_ij=(c_ij−c_ji)/2.

A is skew-symmetric. Let r_i=Σ_j A_ij, g_i=r_i/n and split

    A_ij = (g_i−g_j) + D_ij,          Σ_j D_ij=0.

The first summand is a gradient. Its total is H_g=Σ_s (n+1−2s) g[π_s]. The second D will be called balanced. The split is orthogonal for the ordinary matrix inner product ⟨A,B⟩=Σ_ij A_ij B_ij, using both orientations. It is also orthogonal for H under the uniform law.

For C take c_ij=O_i p_j and add L₀Σp_i+Σq_i O_i to the constant. Then r_i=(O_iΣp−p_iΣO)/2. D equals half the skew product of the centered O and p vectors, so D≠0 precisely when the points (O_i,p_i) are not collinear. These formulas use real arithmetic; they are not changes to the integer budget.

## 2. Best physical links with and without endpoint charges

Let L(B)=Σ_{s<n} B[π_s,π_{s+1}]. Dummy start/finish charges add no span beyond the real links and a constant: job i is first iff it has no real predecessor, and similarly for last. Reversing the whole order negates H(A), so constants and the symmetric part of any real-link table are orthogonal to it. Restrict B to skew tables.

With b_i=Σ_j B_ij, counting uniform pairs and triples gives

    Var H(A) = ||A||²/6 + ||r||²/3,
    Cov(H(A), L(B)) = ⟨A,B⟩/n,
    Var L(B) = ((n+1)||B||² − 2||b||²)/(n(n−1)).            (1)

Here vector norms are ordinary squared sums under the squared symbol, and matrix norms count both orientations. For the first identity each unordered pair contributes its squared value. Disjoint orientations have zero correlation. Two orientation signs referenced to one shared job each have correlation 1/3, from its three equally likely relative ranks. The cross terms are therefore (||r||²−||A||²)/3, in addition to ||A||²/2. For the covariance, conditioned on link i→j, its two jobs form a block in a uniform order. Every other pair has mean contribution zero, leaving A_ij. The link occurs with probability 1/n. For the last identity disjoint link terms cancel under reversal of one pair; neighboring links contribute twice

    Σ_{i,j,k distinct} B_ij B_jk / (n(n−1)) = (||B||²−||b||²)/(n(n−1)),

in addition to the diagonal ||B||²/n. These formulas include n=2 by the empty triple sum.

The gradient and balanced subspaces have no cross terms in (1). On gradients the optimal B is (n−1) times the gradient of A. On balanced tables it is (n−1)/(n+1) times D. Equivalently the complete answer is

    B*_ij = (n−1)/(n+1) · (A_ij + r_i − r_j).                 (2)

The r part telescopes to a first-minus-last charge. Equation (1) gives

    Cov(H,L(B*)) = Var L(B*) = 6(n−1)/(n(n+1)) · Var H.

This is the orthogonal projection, so no other link choice improves it. The residual fraction is (n−2)(n−3)/(n(n+1)). Equality on **every** permutation is therefore impossible for any nonconstant pair fee when n≥4. When n=2 or 3 every such fee has an exact link tariff. A constant fee has zero variance, and no explained fraction is defined.

The block version is immediate. Freeze an exterior before and after m distinct, internally ordered blocks. Allow every permutation of the blocks. All pair terms internal to blocks and against the exterior are constant; between blocks use the summed pair table. A physical link price on the full order is a block-link price plus constants and endpoint terms. Conversely arbitrary directed cross-block prices can be assigned to the links from a block's last job to another's first. Thus (2) and the explained fraction hold with m in place of n when the induced fee varies. Internal rearrangements or interleaving are not covered.

## 3. Arbitrary prices of contiguous words

A position-aware k-tariff sums arbitrary functions of each consecutive window of length at most k, with possibly different functions at different starts. A **physical** k-tariff uses one function for all starts of each length. Constants are allowed. Physical one-letter totals are constant. Dummy endpoint words of total length ≤k do not enlarge the span: any real prefix or suffix of length j<k can be priced by subtracting its occurrences having a predecessor or successor from all its occurrences.

The surprisingly small exact projection for all these functions is as follows. Put h=k−1. On position indices s,t define an edge array X by its upper triangle X_st, s<t, extended antisymmetrically. Define

    F(X) = Σ_{s<t} X_st D[π_s,π_t].
    J_st=1 for s<t, so F(J)=H(D).

Gradients on **positions** z_s−z_t make no contribution to F because D is balanced. Let P be the orthogonal projection of position arrays onto balanced arrays, subtracting the row-sum gradient as in §1. Norm and inner product on position edges below count each s<t once.

Allow X as follows:

* For position-aware tariffs, X_st is arbitrary for t−s≤h and zero elsewhere.
* For physical tariffs, X_st is arbitrary inside the first h positions or inside the last h. On all remaining pairs with lag d=t−s≤h, it is one common coefficient x_d per lag. It is zero on every other pair.

Every such F(X) is allowed. The first assertion is direct. For the second, a lag-d term can be priced uniformly by words of length d+1. Individual pairs within the first or last h jobs can be adjusted using the prefix and suffix identities above. Conversely the position masks obtained by summing a fixed pair of offsets in a length-l word over all starts have this shape: each mask is a lag-d interval missing at most l−d−1 terms at the two ends. Each missing term lies inside a priced tail. When the two tails overlap use their union; there is no conflict because pair-specific corrections are independent.

The exact unexplained variance of the balanced component for **arbitrary word functions** is

    ||D||² / ((n−1)(n−2))  ·  min_{X,z} Σ_{s<t} (1−X_st−z_s+z_t)²,     (3)

where n≥3, ||D||² counts both directions, and the masks are as above. In particular the minimization needs only position potentials z and, for physical words, at most h lag coefficients: discard the terms with individually free X. No factorial or exponential table appears.

Proof. For any balanced position array Y,

    E[F(Y)²] = ||D||² / ((n−1)(n−2)) · Σ_{s<t} Y_st².

Indeed a single pair has second moment ||D||²/(n(n−1)). Disjoint pairs cancel. Two pairs sharing the same first position, when oriented away from it, have product mean −||D||²/(n(n−1)(n−2)) by balance. The corresponding ordered cross terms of Y sum to −2Σ_{s<t}Y_st² by its row balances. Polarization gives the matching inner product formula. F kills gradients, so this also computes the error of F(J)−F(X) after subtracting the optimal position gradient.

What remains is to prove that no nonlinear local word function beats this restricted search. Let Y be the optimal residual position array in (3). It is balanced and orthogonal to each permitted mask. For a fixed length-l window I, l<n, condition on all jobs in its slots. Two unobserved jobs have mean pair contribution zero. For one fixed position s∈I and one outside, the expected D contribution oriented from s is

    −Σ_{t∈I} D[π_s,π_t] / (n−l).

The sum of the Y coefficients from s to the outside is −Σ_{t∈I}Y_st. Thus the conditional expectation of F(Y) is a linear combination of the observed pair values with coefficients

    Y_st + (Σ_{v∈I}Y_sv − Σ_{v∈I}Y_tv)/(n−l)      for s<t in I.        (4)

In the position-aware case every internal Y entry vanishes, hence so does (4). In the physical case, for each pair of offsets the sum of Y entries over all legal starts is zero by orthogonality to the corresponding mask. This kills the sum of (4) over starts as well. Every fixed ordered l-tuple of distinct jobs has the same probability at every start. Therefore F(Y) has zero inner product with the sum over starts of **any** function of that tuple. At l=n the residual is zero directly. The entire residual is orthogonal to the stated word span; (3) follows.

## 4. Gradient part, with independent error

Position-aware prices recover H_g with one-letter words. For physical words one can price the first and last h positions individually. Let m=max(0,n−2h). The exact residual is H_g restricted to the m middle positions, with variance

    ||g||² · m(m²−1)/(3(n−1)),                                (5)

taking zero when m≤1. Indeed the rank weights w_s=n+1−2s restricted to the middle and zero elsewhere sum to zero. For any offset in a word of length l≤k, the sum of w at that offset over all starts is zero, since only zero tail weights are omitted. Conditioning on an ordered word, the remaining jobs have the same expected g at each outside position. Consequently the sum over starts of the conditional residual is zero, as in §3. The variance follows from sampling a centered vector without replacement and Σw_s²=m(m²−1)/3.

Every balanced F(X) is orthogonal to every unary position price because conditioning on a single position gives zero. Hence the two residuals are orthogonal and (3)+(5) gives the total optimal error. In particular a nonzero pure gradient needs exactly floor(n/2)+1 physical word length for equality when n≥2.

## 5. Sharp threshold for the nongradient part, n≥4

Suppose D≠0. Exactness is equivalent by (3) to

    1−z_s+z_t = X_st     for all s<t.                         (6)

If n≥2k+1, the jobs at positions 1, k+1, 2k+1 give a contradiction: all three lags are at least k, so each forward difference of z would be 1. Conversely for n≤2k split the positions into two consecutive parts of size at most k. Take z=1 on the first and 0 on the second, with X=1 on pairs internal to either part and zero otherwise. This proves the threshold ceil(n/2) with positions. Equivalently a balanced table sums to zero across any cut, so its two part totals suffice.

For physical words the same construction works when each part has size at most h=k−1. There are exactly two boundary cases to exclude.

* n=2k. The pairs of lag at least k force z to be 1 on the left half and 0 on the right after a common shift. Every left position is linked to the last, and every right position to the first. By (6), the lag-one coefficients at starts k−1 and k would be 1 and 0 respectively. Neither pair lies inside the first or last h, contradicting the common lag price.
* n=2k−1, k≥3. Similarly z is 1 to the left of slot k, 0 to its right, and arbitrary a at slot k. The lag-two coefficients at starts k−2, k−1, k would have to be a, 0, 1−a. All three are outside the individually priced tails and cannot agree.

This proves the physical threshold ceil(n/2)+1. It also suffices for the gradient. All obstructions here are about the universal **additive representation**, not impossibility of using local contexts to rank particular proposals. Restricting to one monotone exchange script changes the domain radically, and a population satisfying a hard cap or concentrated by optimization need not resemble a uniform block permutation.
