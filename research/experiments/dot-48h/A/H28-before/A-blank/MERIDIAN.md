# MERIDIAN: a polynomial envelope for binary ordered area with arbitrary fields

Hand proof. No code run. RATCHET.md used special physical prices to reduce a pair of parallel job bands to a single minimum cut. The result below permits **arbitrary unary prices**, including all fixed intermediate jobs in both bands. It is a polynomial exact optimization result, not a claim of a competitive implementation.

For vectors V_i in the real plane, arbitrary h_i, and m binary choices, put

    H(y) = Σ_i h_i y_i + Σ_{i<j} det(V_i,V_j) y_i y_j,
    R_y  = Σ_i V_i y_i,     det(a,b)=a₁b₂−a₂b₁.

Both the order and the sign in the determinant matter. We maximize H. No restriction on the signs of the vector coordinates or the h_i is imposed. The order is fixed and all 2^m bit words are available. In §8 we explain the connection to fees.

## 1. Main bound

Define the two-dimensional price envelope

    F(X) = max_y [H(y)+det(R_y,X)].

Merge coincident affine functions and count only full-dimensional cells where one distinct function strictly wins over all other distinct functions. Then

    number of cells ≤ 1 + binom(m+1,2) + binom(m+1,4).               (1)

In particular one can compute an exact maximizing word without enumerating the binary cube. Section 7 gives an elementary O(m⁹ log(2+m)) arithmetic algorithm by direct upper-envelope pruning, with polynomial bit costs on rational data. This is a deliberately loose bound.

The geometry that gives (1) is not that the unshifted cells form a planar diagram. That alone would still permit 2^m sites. Instead translate **each** winning cell by the negative of its own R_y. A line only crosses polynomially many interiors of those shifted cells. Exactly such a line is needed when a new binary choice is appended.

## 2. Why one extra bit asks a line question

First suppose the subset sums R_y are all distinct. Every vector is then nonzero and every prefix also has distinct subset sums. Write C_y for the open strict-winning cell of y, possibly empty, and put D_y=C_y−R_y. All are convex. For any y≠y', the separator of their two original prices is parallel to R_y−R_{y'}, so these two translations move that separator to the **same** line. Thus distinct D interiors remain disjoint. They are not required to cover the plane.

Append a vector v with field h. The new envelope is exactly

    F_new(X) = max { F(X), F(X+v)+det(v,X)+h }.                    (2)

Every new full-dimensional winner is an extension of an old winner. If both extensions of y have open winning cells, compare them with each other:

* For a strict win of y0 at X, y wins at X in the old envelope. The difference in favor of y1 against this very y0 would have been det(v,X−R_y)+h, which is strictly negative.
* For a strict win of y1 at X, y wins at X+v in the old envelope. The same difference is strictly positive and equals det(v,X+v−R_y)+h.

Thus D_y contains open points on both sides of the straight line det(v,Z)+h=0. Its interior meets that line. Each old winner gives at most one new winner **plus** at most one such duplication. This is a necessary line-intersection condition, not an assertion that every intersection duplicates.

## 3. Pairwise comparisons on a line

Let Z=Z₀+t e on a line crossing some of the D_y, e≠0. We need only count cells meeting the line in their interiors. By an arbitrarily small perturbation of the line we can preserve all those incidences (finitely many open witnesses) and arrange det(V_i,e)≠0 for every i. Flip individual bits when necessary so that

    a_i=det(V_i,e)>0   for all i.

Indeed replacing y_i by 1−y_i negates the corresponding V_i, changes only a constant and the unary terms in addition to those signs, and adds a common translation to the representation of R. Hence the shifted cells after recoding differ from the old ones by a common translation and a relabeling. Translate the line with them.

Choose f with det(f,e)=1 and write V_i=a_i(f+s_i e). Then

    det(V_i,V_j) = a_i a_j(s_j−s_i).

Take two distinct intersected cells y,y' with witnesses Z,Z' in increasing parameter order, and put τ=t'−t>0. They are strict winners at X=Z+R_y and X'=Z'+R_{y'}. Denote

    w_i=(y'_i−y_i)V_i,    d_i=a_i(y'_i−y_i),    W=Σ_i w_i.

For any subset S containing at least one differing bit, let W_S=Σ_{i in S}w_i. At the first endpoint replace the bits in S by the second endpoint's choices; at the second endpoint make the reverse replacement. Sum the two strict optimality comparisons. All internal and all external terms cancel except the interactions across the bipartition and the price difference:

    det(W_S,X'−X)
       + Σ_{i<j, exactly one in S} det(w_i,w_j) > 0.

Substitute X'−X=τe+W. In det(W_S,W) the crossing terms with the earlier index outside S have the opposite sign, so they cancel; those with the earlier index in S are doubled. The result is

    τ Σ_{i in S} d_i
      + 2 Σ_{i in S, j not in S, i<j} (s_j−s_i)d_i d_j > 0.         (3)

The translation sign in §2 is essential for this cancellation. Ties would give weak inequalities; the strict-winner argument and the perturbation in §7 avoid using false strictness.

## 4. Two monotonicities force an irreversible charge

Set

    A_i=Σ_{j≥i} d_j,       B_i=τ/2+Σ_{j≥i}s_j d_j.

First, apply (3) to a suffix. Its second sum vanishes. Hence A_i>0 whenever there is any change in that suffix. In particular the last differing bit always changes from 0 to 1. This fact alone does not give a polynomial bound for unequal strengths a_i.

Second, a singleton in (3) gives

    d_i (B_{i+1}−s_i A_{i+1}) > 0                                   (4)

at every differing position. Where A_i>0 write u_i=B_i/A_i, and set u_i=+∞ after the last difference. If i is a differing position before the last one,

    u_{i+1}−u_i = d_i (u_{i+1}−s_i) / A_i > 0.

At an unchanged position with positive A_i the ratios are equal. At the last difference, d_i>0 and u_i=s_i+τ/(2d_i). Thus u_i is nondecreasing through the whole comparison, and

    d_i>0 ⇒ s_i<u_i,         d_i<0 ⇒ s_i>u_i.

For the nonlast differences this follows also by writing u_i−s_i=(B_{i+1}−s_i A_{i+1})/A_i. Therefore for **any** two changes in the comparison, not necessarily consecutive,

    i<j, d_i>0, d_j<0  ⇒  s_i<s_j.                                 (5)

Call a pair i<j with s_i>s_j an inversion. Along the ordered intersected cells, a 10→01 change on an inversion pair can occur at most once: no 01 may precede a later 10 by (5). This is true even when the two witnesses are far apart on the line.

## 5. Counting line intersections

List the words with nonempty open intersections in parameter order; by convexity and disjointness none repeats. At each transition with a negative change choose the **last** negative position i. All later changes are positive, with at least one such change by §4. By (4),

    τ/2 + Σ_{j>i}(s_j−s_i)d_j < 0.

Consequently there is a later positive position j with s_j<s_i. The inversion (i,j) makes an irreversible 10→01 change, so charge this transition to that pair. No other transition can use the same pair. There are at most i negative bit changes in this transition. The total number of individual negative changes is therefore at most

    Σ_{i<j} i = binom(m+1,3).

Every transition has at least one positive change, and the total number of positives exceeds the total number of negatives by at most m, by telescoping the number of 1 bits. Hence a line intersects at most

    L_m = 1 + m + binom(m+1,3)                                      (6)

open shifted cells. This counts **all** transitions, not only changes involving an inversion. If the a_i are all equal, every transition strictly increases the unweighted number of 1 bits by the full-suffix inequality, giving the smaller bound m+1.

A refinement will sometimes help. For each negative change k having any later positive j with s_k>s_j, charge the pair (k,j) itself. These direct charges are distinct, by (5). For an uncharged negative k use the last negative i of the same transition and its witness j above; now k<i<j and s_k≤s_j<s_i. Charge the triple (k,i,j). These triple charges are also distinct since (i,j) serves as an irreversible witness. This bounds the total negatives by

    #{i<j : s_i>s_j} + #{k<i<j : s_k≤s_j<s_i}.                    (7)

For m=3 this is at most three, since the single eligible triple would preclude two of the three pair inversions. Thus at most seven open cells intersect a line with three bits. Section 6 gives equality.

Combining (2) and (6), on appending bit k+1 the increase in full-dimensional cell count is at most L_k. Starting with one cell for zero bits,

    1 + Σ_{k=0}^{m−1} [1+k+binom(k+1,3)]
       = 1+binom(m+1,2)+binom(m+1,4),

which proves (1) in the distinct-sums case.

## 6. Sanity check: seven line cells really occur for three bits

Take e=(0,1), Z₀=0 and

    V₁=(1,1),   V₂=(3,0),    V₃=(5,−5),   h=(0,−6,−85/2).

For each row evaluate the unshifted prices at X=t e+R_y. The right column gives the least loss against the seven other bit words.

    y        t         least loss
    000     −1              1
    100      1              1
    010      3              3
    110     25/4           1/4
    001     23/2           3/2
    011     15              9
    111     27              1

For a direct hand check, the individual flip changes from y at this X are

    (1−2y₁)(t−6y₂−20y₃),
    3(1−2y₂)(t−2−10y₃),
    5(1−2y₃)(t−17/2).

For a nonempty subset sum its individual changes, then for each flipped pair i,j add det(V_i,V_j)(1−2y_i)(1−2y_j); the three determinants are −3,−10,−15. For instance at 110 the single changes are −1/4,−51/4,−45/4, the pair changes −16,−3/2,−9, and the triple change −9/4. These witnesses are strict. They also show that counting by only m+1 cells for arbitrary strengths would be wrong.

## 7. Degeneracy, enumeration and bit complexity

If some subset sums coincide, two different words might have identical price functions. Count each distinct affine function once. Every function winning on an open region has a witness neighborhood where it strictly beats all **other distinct functions**. Choose one bounded open neighborhood with a strict margin per winner. Now perturb the vectors arbitrarily little to make all subset sums distinct; this is possible by avoiding the finite union of proper linear equalities. Preserve those margins against all competing classes in the chosen neighborhoods. Within each class some perturbed word is uniquely largest on an open part of its neighborhood, since the perturbed tie lines cannot cover an open set. Thus each original open-cell class yields a different perturbed winner. Bound (1) survives. No actual perturbation is required in the optimizer.

Here is an elementary exact algorithm.

1. Begin at H=0, R=0 with the empty word. Keep one word per retained affine function.
2. For every retained (H,R), generate (H,R) with bit 0 and (H+h+det(R,v),R+v) with bit 1. Merge identical pairs. Discard any function dominated everywhere by a parallel one.
3. For each remaining function decide whether there is an X where its value is strictly greater than every other remaining function. Keep precisely those with such a witness.
4. Repeat. At the end evaluate the retained envelope at X=0 and return a word attaining the largest H.

A finite maximum of affine functions is unchanged if only the distinct open winners are kept: away from finitely many tie lines the assertion is immediate and on the lines it follows by continuity. In particular ties at X=0 are not a problem, and (2) shows that pruning remains exact for every continuation. This need not preserve **every** maximizing word.

With p candidate functions, the test for one candidate is a system of p−1 strict affine half-plane inequalities. Write X=(x,y). Some inequalities restrict x to an open interval, possibly empty or unbounded. The others put y strictly above a list of lines in x or strictly below another list. Compute the upper envelope of the lower bounds and the lower envelope of the upper bounds by slope sorting, discarding weaker parallel bounds, and keeping a stack of active lines and their breakpoints. A line whose interval of dominance has vanished is popped, so after sorting the stack processing is linear. Merge the two breakpoint lists on the allowed x interval to test whether the lower envelope of upper bounds ever strictly exceeds the upper envelope of lower bounds. Missing lists impose no bound; a nonempty open interval and a strict positive gap somewhere are required. This takes O(p log(2+p)) arithmetic work for the candidate; recomputing for all is sufficient. There are O(m⁴) candidates per stage and m stages. Keeping complete bit words alongside them uses O(m⁵) bits for witnesses and O(m⁴) coefficient tuples and temporary records, without retaining earlier stages.

For integer inputs of at most b bits per coordinate and unary, each retained R is a subset sum and H is a sum of at most m unary and binom(m,2) determinant terms. Their bit lengths are O(b+log(2+m)). Half-plane coefficients are differences of these values. Intersections and signs can be taken as ratios and cross-products of a bounded number of original coefficients; recompute directly from active lines rather than repeatedly combining previously rounded breakpoints. This preserves polynomial bit complexity. For rational inputs, a common positive denominator D of polynomial bit length suffices: replace V by DV and h by D²h. This scales H by D² and replaces the corresponding price argument X by DX. No random tie handling or floating-point tolerances are needed.

## 8. A direct fee application and its boundary

Suppose each of m independent paired choices changes the occupant vector in a first slot by V_i and in a second by −V_i, and the physical order of the 2m slots is

    1,2,...,m, 1,2,...,m.

Unmatched fixed jobs or fixed blocks may be placed **anywhere** between them. A slot may also stand for a consecutive block whose internal order travels with it. Every binary assignment must be allowed, or this is only a relaxation. The true variable fee has a constant plus unaries and the mixed coefficient det(V_j,V_i) for i<j. Indeed the order-dependent part is one half the sum of det(later,earlier); substituting the alternating impulses V_i,V_j,−V_i,−V_j gives that coefficient. Crossings with fixed vectors change only the unaries. The invariant terms and block interiors are constants. Thus minimizing this fee, even with arbitrary additional unary charges, is exactly maximizing H, using the negative of each one-bit fee change for h_i. The unaries can always be recovered from actual single switches. There is no common-middle or no-gap assumption here.

The result does **not** automatically cover an extra cardinality condition, a DAG restricting the bit cube, arbitrary adjacency interactions between bits, or overlapping pairs whose orders are not two parallel lists. Those alter the argument in (2) or (3). A score scalarization contributing only unary prices can be included in the optimization for that scalarization; this does not make it exact for a nonlinear score or an independent hard cap. The growth bound is an arithmetic result, not a 5-second production estimate.
