# TANDEM · sharp independent redraw for a weighted order gate (AI734–740)

Pure algebra. No build, run, performance claim, or change to any received candidate. This extends the d=2 case of BEADS and QCHAIN to *arbitrary positive endpoint prices*, including exact discrete slot weights. The proof uses conditional variances rather than stochastic monotonicity of the reverse update, which need not hold.

## 1. The class and optimum

Consider a pair of slot labels X=i,Y=j with mass proportional to a_i b_j for 1≤i≤j≤M, all a_i,b_j>0. A strict order on two original slots 1..n is represented by i=x,j=y−1,M=n−1. More generally each endpoint can have a different list of possible physical slots. We require only that the allowed pairs form a Ferrers table (row supports nested by inclusion), and that the weights on this support are products. Delete empty rows and columns; collapse identical row supports, then identical column supports, adding the weights within each class. With rows decreasing in support, columns grouped by the last supporting row, the nonempty differences of successive row supports give precisely one column class per row. The reduced table is the square staircase above. To lift any reduced redraw, regenerate each original name independently from its class weights. Conditional means of functions of one endpoint against the other already factor through the classes, so the maximal correlation is unchanged. Within-class fluctuations do not slow a lifted redraw. If M=1 an independent full redraw is possible, gap 1 (on a singleton the same convention).

A certificate Z may be any auxiliary variable, of unrestricted size. We first draw Z conditional on the actual pair, then independently redraw X,Y from their conditional laws given Z. The joint law must have the stated prior on X,Y and **conditional independence** X ⟂ Y | Z. The resulting pair kernel is reversible positive semidefinite; its gap is

    inf_{nonconstant f} E Var(f(X,Y) | Z) / Var f(X,Y).

Let r be maximal correlation, the largest E[s_X t_Y] among centered, unit-variance real functions of each endpoint. For M≥2, the largest achievable gap is exactly

    γ = (1−r)/(1+r).

The optimum needs only M certificate values, the minimum possible number of rectangles since no two diagonal cells may share one. Furthermore, on the reduced staircase the optimal *M-value* joint law is unique up to relabeling. The claim is not a lower bound on any outer annealing chain with moving supports, hard fee rejection, arbitrary adjacency, or non-product site weight.

## 2. Strictly increasing canonical functions

Take a maximizing pair s,t, satisfying E[t_Y|X]=r s_X and E[s_X|Y]=r t_Y. Indeed, the two conditional-mean operators are adjoints in the marginal probability spaces. Their composition on X has all nonnegative eigenvalues, constants at 1 and largest nonconstant eigenvalue r². The staircase has full matrix rank, so r>0, and connected support gives r<1 (no nonconstant common random variable).

We can and do take s,t strictly increasing. In consecutive differences of the input function modulo constants, averaging over j≥i with weights b_j gives an upper triangular matrix with every entry on and above the diagonal strictly positive: row i subtracts the mean including i from the mean after removing i. In fact the result is b_i/(Σ_{j≥i} b_j) times the suffix mean over j>i of f_j−f_i. The prefix average with weights a gives the analogous lower triangular matrix. Their product has all entries positive, so its Perron eigenvector is strictly positive, simple and associated to r² on the quotient by constants. Center and scale the first function and recover t by the prefix average divided by r.

For any certificate, f=s_X+t_Y and h=s_X−t_Y have equal conditional variances by conditional independence. Thus E Var(f|Z)≤Var h. Since Var h / Var f=(1−r)/(1+r), this upper bounds the gap. Equality requires E[h|Z]=0 and f an eigenfunction at the top nonconstant eigenvalue 2r/(1+r).

## 3. The Cauchy cut

Write

    c_i=s_i+t_i,    d_i=s_{i+1}+t_i   (i<M for d),   ν=r/(1+r).

Then c_i<d_i<c_{i+1}. Define upper triangular matrices with diagonal one,

    U_ik=∏_{h=i}^{k−1} (c_k−d_h)/(c_k−c_h),
    V_kj=∏_{h=k}^{j−1} (d_h−c_k)/(c_{h+1}−c_k).

For i≤k≤j let Pr(K=k | i,j)=U_ik V_kj. These are the residues at c_k of

    ∏_{h=i}^{j−1}(z−d_h) / ∏_{h=i}^j (z−c_h).

Comparing the 1/z and 1/z² coefficients at infinity shows they sum to one and E[c_K|i,j]=Σc−Σd=s_i+t_j. The induced redraw is independent: given K=k take X with weights a_i U_ik, i≤k, and Y with weights b_j V_kj, j≥k. No artificial rectangular holes are present. Products for all entries can be tabulated in O(M²) operations once the canonical pair is known. Matrix-vector products for the two canonical operators use only prefix/suffix sums; numerical convergence or precision is not asserted by the theorem.

Since E[c_K|X]=(1+r)s_X and E[t_Y|X]=r s_X, conditional independence gives E[E[t_Y|K]−ν c_K | X]=0. The conditional matrix K|X is triangular with positive diagonal, hence invertible. The column argument is symmetric. Therefore

    E[t_Y|K]=E[s_X|K]=ν c_K,

so f is an eigenfunction with eigenvalue 2ν. It remains to rule out any slower mode. This is essential: finding one eigenfunction does not certify the gap.

## 4. A sharp Poincaré inequality inside every row

For each i,

    Var(E[g(Y)|K] | X=i) ≤ ν Var(g(Y) | X=i).                    (1)

Let B°_i=Σ_{j≥i}b_j, B_k=Σ_{j≥k}b_j V_kj and m_k(g)=Σ_{j≥k} b_j V_kj g_j/B_k. The difference right minus left in (1), multiplied by B°_i, is

    Q_i(g)=ν Σ_{j≥i} b_j g_j² + (1−ν)(Σ_{j≥i} b_j g_j)²/B°_i
           − Σ_{k≥i} U_ik B_k m_k(g)².

Its polarized form has 1 and t in its nullspace, even before we prove nonnegativity. For t, the coefficient from the last term divided by b_j is E[m_K(t)|i,j]=ν(s_i+t_j); this cancels ν t_j+(1−ν)r s_i since (1−ν)r=ν. Constants cancel by normalization.

Induct downward from Q_M=0. For i<M we may subtract an affine function of t from g to arrange simultaneously

    m_i(g)=0,                 Σ_{j>i} b_j g_j=0.                 (2)

The functionals are independent on span{1,t}: the mean of t with weights b_j V_ij over j≥i is strictly less than its ordinary b-weighted mean on j>i. This follows from positive mass at i, t increasing, and V_ij decreasing as j increases. Now Q_i(g)≥Q_{i+1}(g), since U_ik < U_{i+1,k} for k>i, the k=i term vanishes, the second term in Q_{i+1} vanishes, and all other differences are nonnegative. This proves (1). Equality at i<M after adjustment requires g_i=0 and m_k(g)=0 for all k>i, so triangularity of V leaves only the zero adjusted function. Thus the bound is sharp on each nonsingleton row, with nullspace exactly span{1,t}.

Reverse the order, exchange endpoints and replace (s,t) by the negatives in the reversed labeling. Then U and V exchange by antidiagonal reflection and the same proof gives

    Var(E[g(X)|K] | Y=j) ≤ ν Var(g(X) | Y=j).                    (3)

## 5. From row bounds to the full spectrum

For any g(X), apply (3), the variance decomposition given Y, conditional independence, and the maximal correlation bound:

    Var E[g|K] ≤ ν Var g + (1−ν) Var E[g|Y]
               ≤ (ν+(1−ν)r²) Var g = r Var g.

Taking the adjoint yields Var E[h(K)|X]≤r Var h for all h. Within each row X=i, (1) and its adjoint give

    Var(E[h(K)|X,Y] | X=i) ≤ ν Var(h(K) | X=i).

Taking total variance once more,

    Var E[h(K)|X,Y] ≤ ν Var h + (1−ν) Var E[h|X]
                    ≤ (ν+(1−ν)r) Var h = 2ν Var h.

Hence the squared norm between the full pair and the cut, on centered functions, is at most 2ν. It is attained by f from §3. The pair Gibbs kernel is a conditional operator times its adjoint. Its gap is exactly 1−2ν=(1−r)/(1+r).

## 6. Minimal optimum is unique

Any M-value certificate supported on the reduced table and attaining the upper bound uses one rectangle per diagonal cell. Relabel so that k covers (k,k). Its support must have i≤k≤j. Dividing the joint masses by a_i b_j up to normalization gives triangular nonnegative factors U′,V′ of Pr(k|i,j), which we normalize to diagonal 1. Put H_ij=[i≤j]. Then U′V′=H. The eigenfunction condition in §2, applied on (k,k), forces E[f|K=k]=2ν c_k. Applied on the rest it gives

    U′ diag(c) V′ = diag(s) H + H diag(t),
    U′ diag(c) (U′)⁻¹ = diag(s)+H diag(t) H⁻¹.

The right side is fixed and upper triangular with distinct diagonal entries c_k. Its eigenvectors with kth coordinate one at eigenvalue c_k are unique, proving U′=U and hence V′=V. No uniqueness claim is made for auxiliary spaces with extra certificates.

## 7. Where this applies

Two slot choices on the same tape ordered strictly, possibly with distinct arbitrary unary fields from crossing a fixed other tape, fit the model. So does a contracted pair of fixed-length pieces once minimum separation has been subtracted, provided its residual weights factor and support is nested. Conditioning on other frozen tasks can induce arbitrary different endpoint windows, handled by compression. A direct seam score depending jointly on i,j, a non-Ferrers support from other interactions, or a remaining global budget does **not** qualify automatically. Even on a qualifying edge the optimum concerns one locally independent redraw, not the benefit per CPU second. In particular, ordinary full conditional sampling of this small table is easy and has gap one; its two names are not drawn independently given a single retained certificate in the sense of §1.
