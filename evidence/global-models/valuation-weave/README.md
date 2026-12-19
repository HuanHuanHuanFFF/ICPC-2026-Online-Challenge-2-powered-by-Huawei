# Native fee on prescribed type positions: irreducible fluctuation = physical alternation × data area

Each native task has a type; a physical type word fixes which seats each type can occupy. In this mathematical domain start by allowing every independent label permutation within a type. A common arbitrary DAG or native windows/B may remove orders; the universal formulas apply exactly to the stated ensemble, and any explicit lower certificate on a restricted domain must verify its witnesses there. This extends the single-class centered fee area result and complements (does not claim priority for) affine-direction special cases in FEE-FIRST-FINDINGS. No constraint on the number of colors, sizes, interlacing, p variation, sign or magnitude of centered differences, equality of color offsets, or existence of a known good donor.

## 1. Orthogonal levy and the exact minimum mean-square error

Let μ_A be the mean of v_i=(O_i,p_i) within color A, w_i=v_i−μ_A, S_A=Σ_{i in A}w_i w_iᵀ. In 2C the symmetric pair sum is constant; the skew part is Σ_{r<s}[v_{πr},v_{πs}]. Expand each v=μ+w: mean–mean is fixed by the color positions, mean–w and w–mean are exact ID×seat charges. Let L be this tariff plus the constant terms. The only remaining native currency is
```
R=C−L=(1/2) Σ_{r<s} [w_{πr},w_{πs}].
```
Under independent uniform within-color permutations R has zero conditional mean at every single ID×seat event: within the conditioned type the average of the other vectors is a multiple of the conditioned w, with zero determinant against it; ordered pairs among the rest are symmetrically distributed. Every other type independently has mean zero. Thus R is orthogonal to every possible placement table and its exact variance is the minimum MSE over **all** additive native ID/seat quotations. Internal to A, its contribution is det S_A / 12 by the one-type area formula. Everything below describes the true cross-color contribution that a within-type check alone would miss.

For the a slots of A and b slots of B, K_st=1 when physical A-slot s is before B-slot t, zero otherwise. For the actual vector identities D_ij=[w_i,w_j] between these colors. Both D row and column sums vanish, so their cross term R_AB=Σ K_st D_{π_A(s),π_B(t)} is unchanged on replacing K by its doubly centered matrix K°=P_a K P_b, P_a=I−11ᵀ/a. If both sizes ≥2, independent row/column shuffles give
```
Var(R_AB) = ||K°||_F² ||D||_F² / ((a−1)(b−1)).
```
Proof: each (s,t) entry has second moment ||D||²/(ab); a distinct row in the same column multiplies this by −1/(a−1), a distinct column by −1/(b−1), both differences multiply both factors (sum the zero rows/columns). The covariance matrix over the slot pair is therefore the projector product P_a ⊗ P_b, times ||D||²/((a−1)(b−1)). All different within-color and unordered cross-color components are uncorrelated, even if they share a color: condition on that color and average first over a color present only once.

Now pick uniformly two slots of A and two of B. Let p_cross(A,B) be the probability their four slots alternate A B A B or B A B A. Define it as zero when a or b<2. The squared sum of all 2×2 rectangle differences of K is ab||K°||²: expand the squares twice using Σ_{i<j}(z_i−z_j)²=aΣ(z_i−mean z)². Since K is a step matrix, each *nonzero* rectangle difference is precisely ±1 at an alternating four-slot pattern, with all others zero. Consequently:
```
min_table E[(true C − tabulated C)²]
 = Σ_A det(S_A)/12
   + (1/4) Σ_{A<B} p_cross(A,B) Σ_{i in A, j in B} [w_i,w_j]² .
```
This separates the *physical color word* from the *actual native O,p scatter* rather than fitting a price from samples. The data energy of a pair is S_A,xx S_B,yy + S_A,yy S_B,xx − 2 S_A,xy S_B,xy. Count alternating slot quadruples without enumerating four labels: for each pair of A slots with d B slots between them, add d(b−d). Use the smaller type as the enumerated pair; summed over all color pairs this costs O(n²) with type prefix counts, since min(a,b)²≤ab. Matrix determinants within types cost O(n) in total. The reference evaluator uses exact rational arithmetic.

## 2. Sharp zero-error classification and physical swap witnesses

The complete native invoice is representable by some arbitrary assignment tariff **iff** (a) each individual color cloud is affinely collinear and (b) for every pair of colors whose slots alternate at least once, either one color consists of identical vectors or their nondegenerate affine directions are parallel. Equivalently nonpoint colors in each connected component of the alternating-color graph must share a direction. The lines need **not** have the same intercept. Noncrossing colors may have entirely different directions. Necessity and sufficiency follow because all summands above are nonnegative; zero MSE on a finite uniform product is pointwise equality for every native typed permutation. For universally noncrossing patterns the same centroid tariff also minimizes worst error, giving exactly the sum of the individual type areas: cross terms vanish and independently rotating each color's maximizing cycle makes every per-color ID×seat marginal uniform; reverse all to realize the negative extreme. This last minimax formula need not hold with crossing nonparallel directions.

A local all-deterministic check follows without probabilities. Swap two labels a,A inside one color and b,B inside another, yielding four schedules 00,10,01,11, with all other labels left exactly as before. Then
```
 C00−C10−C01+C11
   = η [(v_a−v_A),(v_b−v_B)],
```
where η=+1 for the four physical ranks A B A B, −1 for B A B A, zero otherwise, naming first-color slots in increasing order. Any placement table cancels on this rectangle, so four *individually verified feasible* schedules certify at least |det|/4 worst error on their true hard domain. The 2×2 kernel also shows exactly which active interchanges can jointly distort B. It does not state that switching independent native contacts always respects raw DAG, dates, or B.

## 3. More alternation can reduce worst error while increasing average error

Native n=4h family, h=125 for the raw fixture. Color A consists of h positive and h negative horizontal deviations (±a,0), color B of vertical (0,±b); both have common mean (25000,5000), a=25000,b=4999, hence four actual vector types all within CF ranges. Each sign has its own chain of h distinct labeled native jobs, a total 496 arrows for n=500; q=L0=1; full original windows. Each prescribed physical color word still admits arbitrary independent balanced sign strings, with stable (chain-ordered) physical labels inside a sign. The original raw instance does not require the chosen color word. Use B=25,358,218,125,000, the actual upper invoice obtained by sorting the four native ratios in decreasing order, so all displayed schedules are affordable.

For a given sign layout, let α exchange every positive-A label with its corresponding negative-A label, and β analogously in B. Both maps preserve actual chain order. Any placement tariff has identical total on the two ensembles {π,αβπ} and {απ,βπ}; their residuals are R,R versus −R,−R. Therefore the minimax error on this genuine native color domain is **exactly max|R|**. The same optimal MSE also applies to the original chain-preserving distribution (uniform balanced sign strings): conditioning on any one labeled seat leaves the other color's independent centered, symmetric sign expectation zero; here there is no within-color area.

With m=2h slots per color:
- Nested A^h B^(2h) A^h: no alternation, hence error identically zero despite independent horizontal and vertical fee directions.
- Four runs A^h B^h A^h B^h: maximum ab h², achieved by signing the four runs +A,+B,−A,−B, tracing a rectangle. No orthogonal ordering of these edge vectors encloses more signed area (polar sorting). p_cross=h²/(2h−1)².
- Strictly interlaced (AB)^(2h): maximum ab ceil(h²/2). Bundle each pair of axial steps into a diagonal (±1,±1), normalized by ab. If t are (++), there are t (--), h−t (+−) and h−t (−+). Given counts, the maximum area of the closed diagonal polygon is 2t(h−t), attained by polar sorting these diagonals. Restoring the A-then-B elbow on each adds (1/2)Σ signA signB=2t−h. Maximize over integer t to get ceil(h²/2); flipping all A signs gives the negative extreme. Alternation probability is (m+1)/(3(m−1)): there are Σ_{d=1}^{m−1}d(m−d)²=m²(m²−1)/12 alternating slot quadruples.

So moving from **four runs** to **five hundred runs** halves the sharp worst error (from **1,952,734,375,000** to **976,429,675,000**, or **7.70060% to 3.85055% of the same actual B**), yet increases the unavoidable RMS (from **7,842,306,727** to **9,055,443,355**). This is about the invoice represented by an assignment tariff, not original leaderboard score, budget failures or the accuracy of algorithms that also evaluate the true pair fee. Separate signed-cycle results allow arbitrary dense binary interactions on multi-occurrence donor cycles; the present result is a new typed full-permutation error classification and an input-only magnitude formula.

185 small type models/58,817 literal permutations: raw invoice, conditional seat means, MSE, zero iff, 203 native four-placement contrasts, alternation counts checked. Independent sum of individual unit-step shoelace contributions tested all 16,020 sign pairs over h=1..4 across three layouts. A separate parser of the gzipped actual n=500 CF input verifies all 496 original arrows, every native date, all matrix entries, the true maximum B and the 12 physical ensemble schedules. See weave-audit.json and weave-independent.json. Lean 4.19 Std, without sorry/admit, verifies for the six possible physical patterns the native four-label fee rectangle and equivalence of its slot-incidence coefficient with alternation. The variance/projection theorem and the large extremal formulas have natural proofs here; they are not fully formalized in Lean.
