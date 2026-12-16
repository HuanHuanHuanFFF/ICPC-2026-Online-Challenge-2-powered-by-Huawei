# RATCHET: one minimum cut for the cheapest orientation of two entire parallel bands

Static hand proof for CF2291A. No execution or benchmark. The fee is the **original** all-pairs fee, not a distance approximation. An independent block orientation problem that seems to contain positive and negative binary interactions admits an exact minimum cut. The key is a moving ratio that cannot decrease at a one-flip local minimum.

## 1. Scope

Take the following ordered pattern of nonempty blocks, with any fixed exterior and a fixed middle M that may be empty:

    exterior   [a₁ ... a_m]   M   [b₁ ... b_m]   exterior.

For each i independently choose which of the two corresponding blocks comes in the first band and which in the second. Each band uses the same column order. There are no intervening unmatched slots inside either band. Internal block orders are fixed. Blocks can consist of single jobs. Their sizes do **not** have to match for the fee calculation.

The theorem assumes the full product of orientations. It minimizes C on that product. If every orientation obeys the DAG and windows it gives a structural optimum on this neighborhood, as well as a conclusive yes/no answer for meeting the one cap C≤B in it. If the product is only a relaxation, the minimum is still a lower bound; a minimizing order verified separately as structural remains optimal there. Arbitrary restrictions cannot simply be added after the reduction. There is also no assumption that the true score is ordered only by C.

Compress each block into its vector (p,O) of totals. The internal fees, initial and q terms, and all cross fees with the fixed exterior are constant. For two blocks A before B the relevant cross fee is O(A)p(B). The compressed p values are strictly positive, since every job has p≥1. Only the aggregates of M matter.

A direct sufficient structural check for equal-length paired blocks: all jobs meet their windows in each of their possible ranks; each DAG edge is legal under both choices of its column, or all four corners for two distinct columns. Fixed jobs have one rank. This costs O(n+#DAG arcs), since no other orientation affects a block's slots. With unequal lengths further rank checks are required.

## 2. Two orientations and exact coefficients

In each column name the lower-p block a_i, the other b_i, breaking equal p by lower O first. Set

    v_i=b_i−a_i=(w_i,z_i),     w_i≥0,
    x_i=0 if a_i is early, 1 if b_i is early,    s_i=1−2x_i.
    t_i=z_i/w_i       when w_i>0.

Write E_i,F_i for the actual early and late blocks of column i. Define the sequence of vector sums

    U_i = M + Σ_{j≤i} F_j + Σ_{j>i} E_j,       0≤i≤m.

This is a moving window of one representative per column plus M. It satisfies U_i−U_{i−1}=s_i v_i. In particular every P_i=p(U_i) is strictly positive when m≥1. Write A_i=O(U_i).

The exact fee difference with other bits fixed is

    D_i(x_{−i}) = C(x_i=1)−C(x_i=0) = z_i P_{i−1}−w_i A_{i−1}.        (1)

Indeed the blocks strictly between i's two occurrences are the later early blocks, M and the earlier late blocks. With their vector sum W, the difference is

    O(b_i)p(a_i)−O(a_i)p(b_i) + z_i p(W)−w_i O(W).

The first two terms equal z_i p(E_i)−w_i O(E_i) for either choice of E_i. Adding E_i to W gives U_{i−1}. One may equally use U_i, since adding any multiple of v_i leaves (1) unchanged.

Consequently

    C(x)=C₀+Σ_i d_i x_i+Σ_{i<j} H_ij x_i x_j,
    d_i = D_i at the all-zero assignment,
    H_ij = z_i w_j−w_i z_j   for i<j.                               (2)

For example when i<j, setting x_j to one changes E_j by v_j and hence changes (1) at i by H_ij. The absence of higher terms also follows directly from the pair-fee formula. Compute C₀ and d_i in one scan using the all-zero U vectors. No all-pairs table over individual jobs is needed.

## 3. The ratio ratchet and the tight majorant

At any one-column local minimum, s_i D_i≥0 at every i. Therefore the moving ratios satisfy

    r_i−r_{i−1} = A_i/P_i − A_{i−1}/P_{i−1}
                = s_i D_i/(P_i P_{i−1}) ≥ 0.                        (3)

If w_i>0, then x_i=1 requires t_i≤r_{i−1}, and x_i=0 requires t_i≥r_{i−1}. If i<j and H_ij>0 with both w positive, (2) says t_i>t_j. The corner x_i=1,x_j=0 would force

    t_i ≤ r_{i−1} ≤ r_{j−1} ≤ t_j,

a contradiction. If w_i=0 then z_i≥0 by construction. Positive H_ij in this case requires z_i>0, and (1) forces x_i=0. If w_j=0, H_ij cannot be positive. Thus the same conclusion always holds:

    H_ij>0  ⇒  x_i≤x_j at every one-flip local minimum.              (4)

Replace every positive term H_ij x_i x_j by H_ij x_i. Leave all other terms alone. This gives C⁺ with

    C⁺−C = Σ_{i<j:H_ij>0} H_ij x_i(1−x_j) ≥ 0.

By (4) equality holds at **every global minimizer of C**. It follows that C⁺ and C have identical minima and exactly the same minimizers. No infinite-capacity implication arc is needed. Neither equality away from local minima nor equivalence of the two complete landscapes is claimed.

## 4. One ordinary directed cut

Put x_i=1 on the source side. Initialize unary coefficients h_i=d_i. For each i<j perform:

* If H_ij>0 add H_ij to h_i only.
* If H_ij<0 add H_ij to h_i and add an arc i→j of capacity −H_ij.
* Skip zero.

For a negative coefficient the two pieces sum to H_ij x_i+(−H_ij)x_i(1−x_j)=H_ij x_i x_j. For each h_i≥0 add i→sink of capacity h_i; otherwise add source→i of capacity −h_i and add h_i to the constant. The minimum fee equals the minimum capacity plus C₀ and those negative constant corrections. The cut labels directly give an optimal order. Recompute its original fee and all structural conditions when using a witness.

The graph has m+2 vertices and at most m(m−1)/2+m arcs before residual edges. For n=500, m≤250. Preparation after choosing blocks is O(n+m²), plus one max-flow computation. This is a size statement, not an elapsed-time claim.

Signed 64-bit operations suffice for these unscaled integer fees, coefficients and total capacities. Write K=(Σp)(ΣO)≤125000000000000. The bound Σ|d_i|≤2K follows from (1) and Σ|z_i|≤ΣO, Σw_i≤Σp. Also Σ_{i<j}|H_ij|≤K by expanding the determinant and summing over distinct ordered index pairs. Thus all unary absolute values and arc capacities together total at most 4K. C₀≤K+L₀Σp+Σq_i O_i. Use 64-bit multiplication from the start. There is no need to divide for either (2) or graph construction.

## 5. A six-job example with two over-budget endpoints

Take L₀=q=1, full windows, no DAG, no middle, B=63. The first band has three distinct jobs a₁,a₂,a₃ with (p,O)=(1,0). The second has

    b₁=(2,1),    b₂=(4,15),    b₃=(2,2).

Here t=(1,5,2) is unsorted. The baseline has 11 initial fee, 18 output fee and 36 cross fee, so C₀=65. In (2) the unary coefficients are (3,57,−2) and

    H₁₂=−12,   H₁₃=−1,   H₂₃=9.

The all-one opposite parent costs 119. Replacing 9x₂x₃ by 9x₂ gives the majorant. Its unique minimum is 001: when x₂=1 the large positive unary outweighs the negative interactions, and with x₂=0 the coefficient on x₁ stays positive and x₃ should be one. The order

    a₁ a₂ b₃ b₁ b₂ a₃

costs exactly 63. The moving ratios are 2/4, 3/5, 18/8, 16/7, all increasing. This example also cautions against a single threshold in the **globally sorted** t order: t₁<t₃, yet the low-p job is early at 1 and late at 3.

## 6. Failure if the one-flip freedom is lost

Take m=2, no middle, a₁=a₂=(1,0) in values only, b₁=(2,2), b₂=(6,5), L₀=q=1. Require b₁ before a₂ and a₁ before b₂. Full windows. These two edges allow exactly 10 and 01 among the four orientations. Their actual fees are 33 and 34. Indeed C₀=29, d=(4,5), H₁₂=5. The majorant instead charges 38 and 34. Its constrained minimum is wrong and would miss the only affordable assignment at B=33. Allowing B=34 makes both assignments affordable without repairing the minimum.

This is why the full-product condition or a proof of the relevant one-flip inequalities cannot be silently dropped. The minimum cut is a mechanism for a fixed neighborhood, not a theorem that all two-parent rank problems reduce to cuts.

## 7. Parametric extension and a linear special case

Add a virtual output λ to the middle for pricing only, with any real λ. This shifts every d_i by −λ w_i and changes no H_ij. Ignore additive constants independent of x. The proof needs positive P_i, not positive A_i, so the same reduction is exact for

    C(x)−λ Σ_i w_i x_i

at every λ. As λ increases, optimal source sets are nested on all positive-w columns. Indeed for minima X at λ and Y at μ>λ, compare to X∩Y at λ and X∪Y at μ. The sum at X,Y minus the sum at those competitors is the nonnegative submodular gap of C⁺ plus (μ−λ)Σ_{i in X outside Y}w_i. Optimality forces both terms to zero. This gives at most m+1 successive extreme weights on the supported lower envelope. Equal-price ties can yield many intermediate weights at a single breakpoint. Unsupported tradeoffs are not supplied by this argument.

For a second consequence suppose all w_i>0 and write ψ_i=D_i/w_i=t_i P_{i−1}−A_{i−1}. The same expression holds with P_i,A_i. Hence ψ_{i+1}−ψ_i=(t_{i+1}−t_i)P_i identically, for **every** assignment. If the t_i are monotone, the signs at an optimum are a single threshold in column order, except for ties. A run with ψ=0 has equal t throughout, hence zero mixed coefficients within the run. Holding the exterior fixed, all its assignments are tied, so some threshold optimum always exists. The m+1 threshold assignments in the appropriate direction can be scanned in linear work, using (1) and updating prefix/suffix block sums as the threshold moves.
