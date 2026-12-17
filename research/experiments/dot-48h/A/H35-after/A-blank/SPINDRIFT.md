# SPINDRIFT: sharp additive prices for forcing successive pairs in a ratio order

Hand proof only. No execution or bibliographic priority claim. For the original, unshifted fee, the sum of the individual forced-neighbor penalties is at most **10/3** times the actual excess fee. This improves the factor four obtained by counting incidences. It is asymptotically sharp with just six labels as the numerical ranges grow. Under the contest caps the lower example gets to 49992/14998. This theorem needs a common positive mass coordinate, and does **not** replace the factor four for general centered closed polygons in SUNDIAL.md.

## 1. Statement and notation

Number the labels 1 through n in the order being assessed, not in sorted order. Use arbitrary p_i>0 and real O_i; t_i=O_i/p_i. A directed pair i before j pays O_i p_j. Put

    D = Σ_{i<j} p_i p_j (t_i−t_j)₊.

This is the actual fee minus the minimum over all unconstrained permutations, since sorting by nondecreasing t realizes every cheaper orientation. A constant part of the fee cancels.

For any directed link u→v define the direct reversal penalty and the fan penalty as follows. Let a,b be u,v sorted by t:

    ρ_uv = p_u p_v (t_u−t_v)₊,
    F_uv = Σ_k p_k max(0, min(p_a(t_k−t_a), p_b(t_b−t_k))).

Their sum is the **exact minimum D** if one requires just u immediately before v in an otherwise free order. A ratio strictly between the two must be placed either before both or after both and pays at least its cheaper charge. These choices are simultaneous: place the block at the ratio (O_u+O_v)/(p_u+p_v) in the sorted list of all other labels. Ties may be resolved either way.

Sum over the n−1 physical adjacencies, with no closing link:

    F = Σ_i F_{i,i+1},          ρ = Σ_i ρ_{i,i+1}.

**The sharp universal bound** for any c≥0 is

    F + cρ ≤ K(c) D,     K(c) = 3                   for 0≤c≤1/2,
                                (8+2c)/3           for 1/2≤c≤2,
                                2+c                for c≥2.                (1)

There is also a spread-sensitive bound. For κ=max p_i/min p_i,

    F ≤ (3−1/κ) D.                                                        (2)

Any positive coordinate p'_i=αp_i+βO_i may be used for the spread in (2). In particular if the points (p_i,O_i) are on an affine line, F≤2D and F+cρ≤(2+c)D. The latter constants are sharp even for equal masses. The proof of the universal sharpness varies the coefficient ranges, not n. None of these inequalities assumes that sorting or contracting a link would satisfy the actual DAG or windows. They are pointwise lower bounds on the fee for **any** assessed word, including restricted ones.

Two elementary inequalities are

    ρ ≤ D,            F+2ρ ≤ 4D.                                          (3)

For the second, each fan term for a link can be charged to a true inversion of its intermediate-ratio label with the endpoint on the wrong side. Each such inversion is charged at most once per link incident to one endpoint. A nonadjacent pair has at most four such incidences. An adjacent inversion has at most two usable ones, since its own link cannot use either endpoint as a third label. This proves (3). The main new inequality is

    F + ρ/2 ≤ 3D.                                                         (4)

Interpolating (3) and (4) proves (1): for instance at c=1 take two thirds of (4) and one third of the second bound in (3).

## 2. An exact midpoint identity

Let P_i=Σ_{j≤i} p_j, P₀=0. For this proof include two zero fan terms at the ends by putting p₀=p_{n+1}=0 and O₀=O_{n+1}=0. At physical cut i=0,...,n put

    a_i=p_i+p_{i+1},      s_i=(O_i+O_{i+1})/a_i.

Thus s₀=t₁ and s_n=t_n. For a continuous ratio threshold r from the smallest to the largest t, write

    u_i=[t_i≤r]   (1≤i≤n),       v_i=[s_i≤r]   (0≤i≤n),
    L=Σ_i p_i u_i,
    I=Σ_{i<j}p_i p_j(1−u_i)u_j.

Call the jobs with u=1 low and the others high. The inversion at this threshold is a high occurring before a low. Then

    D = ∫ I dr,      I = Σ_i p_i (P_i−p_i/2) u_i − L²/2.                  (5)

Indeed the second equality subtracts the low-low mass in the sum over earlier jobs for each low, including the half-diagonal on both sides.

Write g(t)=Σ_j p_j(t−t_j)₊. For a link i the fan is the two-point Jensen gap

    F_{i,i+1} = p_i g(t_i)+p_{i+1}g(t_{i+1})−a_i g(s_i),

taking a zero coefficient term as zero at the ends. To check it, for a third t_j between the endpoint ratios, the piecewise-linear gap from its hinge is the smaller of the two weighted distances; outside that interval the gap is zero. As g(t) is the integral of L(r) up to t, summing the gaps gives

    F = ∫ L (Σ_{i=0}^n a_i v_i − 2L) dr.

Also ∫ a_i v_i dr = ∫ (p_i u_i+p_{i+1}u_{i+1}) dr, since s_i is the weighted mean (zero coefficients again irrelevant). Multiplying by P_i, summing, and using (5) gives the key identity

    2D−F = ∫ [ L² + Σ_{i=0}^n a_i(P_i−L)v_i ] dr.                       (6)

The mean substitution holds **after integration**, not pointwise.

Let H=0 if L is any physical breakpoint P_i. Otherwise let k be the unique job with P_{k−1}<L<P_k, set z=L−P_{k−1}, w=P_k−L, and put H=zw. Define

    Φ_i = a_i [ v_i(P_i−L)₊ + (1−v_i)(L−P_i)₊ ],        Φ=Σ_i Φ_i.

For fixed r the smallest possible bracket in (6), allowing each v_i to be chosen independently, is −H. In detail,

    Σ_i a_i(L−P_i)₊ = L²+H.

The left is twice the trapezoidal sum for x↦(L−x)₊ on the physical partition, and its integral times two is L². Only a straddled cell can give excess, and there it is p_k z−z²=zw. The actual bracket exceeds this minimum by exactly Φ. Consequently

    F = 2D + ∫(H−Φ) dr.                                                   (7)

When all masses coincide H vanishes identically. Unequal masses can incur substantial H, but also then the Φ term must not simply be forgotten in a joint bound.

## 3. The spread-sensitive inequality

At any boundary i let h_i be high mass through i and l_i low mass strictly after i. Then h_i−l_i=P_i−L. When H>0 first take the case that the straddled job k is high. Put A=high mass strictly before it and U=low mass after it. Thus

    z=U−A,      w=A+p_k−U,      I≥(A+p_k)U,
    H/I ≤ (1−A/U)(1−U/(A+p_k)).                                         (8)

Each factor lies in [0,1]. If the number of jobs giving U is at most the number giving A, then A/U≥1/κ. Otherwise U/(A+p_k)≥1/κ. Hence H≤(1−1/κ)I. The straddled-low case is the same by reversing the physical sequence and interchanging high and low, which preserves I and interchanges the two cuts' distances. If H=0 no estimate is needed. Substitution in (7) proves (2).

To change masses choose real γ,δ with αδ−βγ=1 and transform each point to

    (p'_i,O'_i)=(αp_i+βO_i,γp_i+δO_i).

For positive p'_i all pair determinants, their signs, and therefore D,F,ρ are unchanged. Ratios may be negative; the derivation allowed this. For affine collinearity on a line missing the origin, take a nonzero normal functional giving a constant positive mass. A line through the origin makes all determinants zero.

## 4. Charging each descending seam to only one endpoint

For fixed r a descending seam has u_i=0,u_{i+1}=1. Give it a direct charge

    J_i = v_i p_i² + (1−v_i) p_{i+1}²,

and every other seam charge zero. These charges do not equal the ordinary inversion weights pointwise, but

    ρ = ∫ Σ_i J_i dr.                                                     (9)

For t_i>t_{i+1}, the fraction of that threshold interval with v_i=1 is p_{i+1}/a_i, and the fraction with v_i=0 is p_i/a_i. This proves (9).

At this threshold temporarily change the masses to m_i. When H=0 change nothing. If a cell k straddles L, retain only z of its mass if it is high, or w if it is low. All other masses stay the same. Keep the original u,v,L,P and Φ; this device is just an allocation of inversion credit at this r. Let I' be the total inversion mass at the fixed high/low labels with these new m's. Then

    I' ≤ I−H.                                                            (10)

In the high case one removes w of high mass from job k; the low mass after k is U=A+z≥z by (8). In the low case use the symmetric argument.

For a descending seam i with v_i=1, let l'_i be the remaining low mass strictly after i. We claim

    p_i² ≤ m_i l'_i + 2Φ_i.                                               (11)

First suppose the high endpoint did not itself shrink. If no removed low mass was after it, l'_i=l_i≥p_i−(P_i−L)₊ because h_i≥p_i. If a later low k shrank, the removed amount z≤L−P_i. Hence l'_i≥h_i≥p_i. Either way (11) follows since Φ_i=a_i(P_i−L)₊ and a_i≥p_i. If the high endpoint itself shrank, i=k, so m_i=z, l'_i≥z and P_i−L=w. Then

    p_i²−z² = w(p_i+z) ≤ 2a_i w,

again giving (11).

For a descending seam with v_i=0 the symmetric statement is

    p_{i+1}² ≤ m_{i+1} h'_i + 2Φ_i,

where h'_i is remaining high mass through i. Equivalently reverse the sequence, swap high/low and replace v by 1−v on the reversed seams. This preserves each Φ contribution and the rule defining m; threshold ties have measure zero.

In either case the charge apart from 2Φ_i draws on the inversions of a **single designated endpoint** using the modified masses. A high can be designated only by the one descending seam starting there, and a low only by the one ending there. Thus an inversion's mass appears at most twice:

    Σ_i J_i ≤ 2I' + 2Φ ≤ 2(I−H+Φ).

Integrate, and (7),(9) give (4). Merely counting an adjacent descent with its original p_i p_{i+1} in every threshold would not prove this inequality; the midpoint-dependent split in (9) is essential to the argument.

## 5. Sharpness, with concrete integer ranges

Here are three families in the assessed physical order. Full windows and an empty DAG suffice. Extra identical jobs of the first type placed before the first one, when that type has minimum ratio, can pad the examples without changing their D,F,ρ: no new fan or inversion involves such a job. Set q_i=L₀=1 and, at contest sizes, take a loose legal budget such as 10¹⁵.

**Small c.** Five jobs with

    p=(2,1,1,N,N),     t=(0,3,1,2,4).

Then D=N+2, ρ=2, the four fans are N+2,N,0,N and F=3N+2. Thus F/D tends to 3, already 30002/10002 at N=10000 with integer outputs at most 40000.

**Middle c.** For an integer r≥1 take six jobs

    p=(r+1, 2r+1, 1, 1, 2r, r),
    O=(0, 3r+2, 1, 2, 3r, 3r).

The ratios are 0, 3/2+1/(4r+2), 1, 2, 3/2, 3. The only inversions are (2,3), (2,5), (4,5) with weights r+1,r,r respectively. The five fans are

    2r+1,   r,   2r,   r,   2r.

For example across link (3,4) the two intermediate-ratio jobs are 2 and 5; each pays r to its cheaper endpoint. The first link's two intermediate jobs 3 and 5 pay r+1 and r, and the last link's two intermediate jobs 2 and 4 each pay r. Thus

    D=3r+1,       ρ=2r+1,       F=8r+1.

The ratio (F+cρ)/D tends to (8+2c)/3. With r=4999 all inputs are legal, and (F+ρ)/D=49992/14998. This also shows why the tempting 3D bound on the full **sum of exact forced-link penalties** is false even though the fans alone are bounded by 3D.

**Large c.** Four unit-mass jobs with t=(0,2,1,3) have one adjacent inversion of weight one and fans 1,0,1, so (F+cρ)/D=2+c. This also proves sharpness for equal masses.

Together the examples attain every corner of (1) as an equality or limit. For the numerical contest bounds the two limiting examples give explicit finite lower estimates, not a proof of exact finite-cap optimal constants.

## 6. Additive use, not an unrestricted exact solver

If C_min is the unconstrained pair-sort fee including the constant, (1) gives

    actual C ≥ C_min + Σ_{real links u→v} (F_uv+cρ_uv)/K(c).

In particular for c=1 the multiplier is 3/10 on the exact forced-neighbor losses. For c=2 the coefficient is the earlier 1/4 on the fans and 1/2 on direct reversals. At c=1/2 it is 1/3 and 1/6. These are alternative valid bounds; one may optimize a chosen bound or take the maximum of the totals, not automatically the sum or the per-link maximum. The same weighted-midpoint expression g computes every F_uv in O(n² log n) total by sorting once and storing prefix sums of p and O.

A nonnegative fee multiplier can therefore subtract these physical-link charges inside an additive assignment, subtour, or path relaxation. Neither a cheap individual link nor a low relaxed total certifies a legal schedule. And none of the argument says the centered variant with directions covering a whole circle has the same constants: the proof used a **positive** mass coordinate throughout.
