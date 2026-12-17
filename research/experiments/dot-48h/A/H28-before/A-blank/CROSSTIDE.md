# CROSSTIDE: two nontrivial windows save three more links

Hand proof, no enumeration. The matching finite tables are in CANAL.md; TURNSTILE.md is the previously checked n=500, h=63 special case.

Fix n≥5 with no precedence arcs, positive p, nonnegative O and any true fee budget. Linear and constant-in-order fees are immaterial. Assume at most **two** labels have nontrivial rank windows, each omitting at most h positions, h≥1. Two legal permutations are joined at threshold t if one can pass between them by a sequence of legal permutations, losing at most t directed real adjacencies in each step (no dummy links). We claim the whole legal set is joined at

    t = min(n−1,8h−3).                                                     (1)

CANAL.md shows (1) is exact throughout 5≤n≤500 with the original coefficient caps. In particular the least h making a jump of n−1 links necessary for *some* such instance is ceil((n+2)/8). For h=0 the usual adjacent inversion descent suffices at threshold 3. No claim about requiring a heuristic to follow a legal path is implicit.

The easy central sorting argument gives 8h, not 8h−3. The missing ingredient is this: even when the two sides interact in the inversion fee, one can bound it *from below* by the costs of two possibly overlapping shadow selections on that same support. These can be recombined across disjoint supports. The shadows need not themselves form a permutation.

## 1. The only remaining geometry

Let N=n−1. It suffices to consider N>8h−3, so n≥8h−1. Use a fixed total order refining increasing r_i=O_i/p_i by distinct labels. Write [u,v]=p_u O_v−O_u p_v, extending by bilinearity. Changing an inverted pair to increasing order by an adjacent swap saves its nonnegative ordered determinant. Consequently any interval available in full to every label may be sorted by this order at step cost ≤3 with no increase in fee.

Set a=max_i(l_i−1), b=max_i(n−r_i^{win}), where r_i^{win} is a window end. All labels permit the central interval [a+1,n−b]. For two words sorted in this center let u be the number of labels leaving it between the words; u≤a+b. Its common labels give a projection of length n−a−b−u in the same order in both. Inserting u noncommon labels per word destroys at most 2u of its projected adjacencies. Thus their direct distance is at most

    a+b+3u.                                                               (2)

When a+b≤2h−1 this finishes the proof. Otherwise a=b=h. Because each label omits at most h ranks and only two windows can be nontrivial, there must be precisely one release G with window [h+1,n] and one deadline H with [1,n−h]. All other labels are unrestricted.

Suppose the graph at threshold 8h−3 is disconnected. In two different components choose words P,Q each minimizing fee in its own component and, secondarily, minimizing inversions in the fixed total order. We use two consequences:

* Neither has an adjacent inversion whose swap is structurally allowed: that swap would remain under budget and stay in the same component. In particular the first h labels, the center and the last h labels are each independently sorted, since within each interval all occupants permit all its ranks.
* Any structurally allowed transposition has nonnegative change in fee. Otherwise it would remain affordable and delete at most four links, again staying in the component since 4≤8h−3.

Write A_P,B_P for the first and last h labels, T_P=A_P∪B_P, and similarly for Q. By (2) the two outer supports T_P,T_Q must be **disjoint**, since overlap even in one label gives u≤2h−1. Let C be the common center labels, of size n−4h≥3.

## 2. The guards must bind at both ends of both centers

Suppose G is not first in P's center. Then the first center occupant could swap with the last prefix occupant: only G is barred from the prefix. It follows that every A_P label precedes the entire P center in total order, including all T_Q labels. Thus G must start Q's center, or we would likewise have A_Q preceding A_P. Since G precedes A_P in Q's center, it is not in P's center. It is therefore in P's suffix.

Now Q's noncommon center insertions include G and all h labels of A_P, placed before the first C label. These h+1 insertions spoil no internal C link, reducing the direct distance bound in (2) from 8h to 8h−h−1. This suffices when h≥2. When h=1 those two insertions are **all** noncommon Q center labels. If P's center does not start with the first C label, one more insertion is wasted there. Otherwise the link from the sole A_P label to the first C label is common to both words (crossing the prefix boundary in P). Either way the bound falls to 5.

This contradiction also applies interchanging P and Q. By reversal H must end both centers. Formally reverse positions and the total order, exchange G,H and replace every O by Kp−O with K≥max r_i; reversal with this reflection preserves every inversion price and all links up to reversing their directions. Since every free label lies in at least one center, G and H are globally first and last in the total order.

## 3. Inversion account and shadow inequality

Consider either representative with prefix A and suffix B, disjoint subsets of the free labels F, both of size h. Write d(i,j)=max(0,[i,j]) and use the global sorted fee as common baseline (even if that order violates the windows). For subsets of **free** labels set

    L(A) = Σ_{x∈A}[G,x] + Σ_{x∈A, u∈F∖A} d(u,x),
    R(B) = Σ_{y∈B}[y,H] + Σ_{y∈B, v∈F∖B} d(y,v),
    J(A,B) = Σ_{y∈B, x∈A} d(y,x).

Sorting the prefix, center and suffix as above with G,H at the two boundaries gives the exact excess

    E(A,B) = L(A)+R(B)−J(A,B).                                             (3)

Indeed only inversions from suffix against prefix are charged twice. Formula (3) holds for every pair of disjoint h-subsets of F.

**Shadow inequality.** For each representative there exist h-subsets X,Y of A∪B, not necessarily disjoint, such that

    L(X)+R(Y) ≤ E(A,B).                                                    (4)

To see this, peel the last x of the residual A and first y of the residual B whenever r_x>r_y, stopping if either is empty or r_x≤r_y. The peeling list is defined on the **unchanged** original word. Write I for the vector sum strictly between these two positions, including G,H and all prior peeled pairs. Swapping the two free labels is structurally allowed. By transposition minimality,

    0 ≤ [I+x,I+y] = [x,y]+[I,y−x].

For Δ=r_x−r_y>0 this gives

    (p_x−p_y)(O_I−r_x p_I) ≥ p_y(p_I+p_x)Δ.                                (5)

In particular p_x≠p_y. If p_x>p_y, (5) implies O_I−r_x p_I>p_y Δ and hence the ratio of I+x+y is **above** r_x. If p_x<p_y the ratio of I+x+y is **below** r_y, by the reverse argument. The next I is exactly I+x+y and the next ratio interval is nested in [r_y,r_x]. Thus the sign of p_x−p_y cannot change across peeled pairs: an opposite sign in the next step would force the new I already to lie on the opposite side of that interval by (5) or its reversal.

If there are no pairs, J=0 and (4) holds. By symmetry it otherwise suffices to treat the positive sign. Keep Y=B unchanged. Starting from A, successively replace each peeled x by its y to obtain X. At one such step write K for the working set without x; it consists of the remaining earlier A labels and previously installed y labels, all preceding x in total order. The exact saving in L is

    L(K∪{x})−L(K∪{y})
      = [G,x−y]
        + Σ_{u∈F∖K, u<y} [u,x−y]
        + Σ_{u∈F∖K, y≤u<x} [u,x]
        + Σ_{v∈K, y<v} [y,v].                                             (6)

In the third sum the term u=y is included. In the last sum there is no charge against x in the new set because x follows all of K. Every term is nonnegative: for a preceding u with r_u≤r_y,

    [u,x−y] = p_u((p_x−p_y)(r_y−r_u)+p_x Δ) ≥ 0.

This includes u=G for the first term. The third sum covers all positive charges of J involving this x and the residual B, including y. The last sum covers the charges involving this y and residual A other than x. Every positive term in J is thus covered when its first endpoint is peeled, since at stopping there are no residual positive terms. Summation proves L(A)−L(X)≥J. For the negative sign reverse and reflect, performing only right replacements instead. This proves (4), including arbitrary ratio ties.

## 4. Recombination

Use (4) separately for P and Q. Although X_P and Y_P may overlap, X_P and Y_Q cannot, and neither can X_Q and Y_P. Form the two sorted words with these mixed prefix/suffix sets, G,H at the same ranks as before. Both are structurally valid. Since J is nonnegative, their combined excess by (3) is at most

    L(X_P)+R(Y_Q)+L(X_Q)+R(Y_P) ≤ E(P)+E(Q).

At least one is affordable. Its outer support overlaps T_P and T_Q each in h labels. By (2) its direct distances to P and Q are each at most 2h+3h=5h≤8h−3. This joins the components after all, proving (1).

The saving of three here is unconditional in the two-window domain, not a special feature of the coefficient design in the lower examples. The step using arbitrary *free* transpositions and recombination would have to be justified anew for additional windows or precedence edges.
