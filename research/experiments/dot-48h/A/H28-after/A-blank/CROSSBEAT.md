# CROSSBEAT: exact worst prefix bottleneck at all original sizes

**Theorem.** Let 5≤n≤500. No DAG edges. Each rank window excludes at most h positions, meaning (l_i−1)+(n−r_i)≤h. Impose the original true fee budget. A step's width is the maximum, over all t, of the number of labels in the old t-prefix missing from the new t-prefix. A pair's bottleneck is the minimum possible maximum step width along a finite path of legal permutations joining them. Then the worst bottleneck over all such instances and legal pairs is

    W(n,h)=min(floor(n/2),2h)    for h≥1,        W(n,0)=1.

This proof is self-contained and uses no runs or outside data. Even when n=500 and h=125, all windows have length at least 375, yet a width-250 jump can be forced. In this example **four** directed link changes suffice. Thus a legal-path statement about width can say little about a search that controls only the number of broken adjacencies.

## 1. Upper bound

An adjacent swap reversing a pair out of increasing O/p order to put it in that order cannot increase the fee, since the change is p_i O_j−O_i p_j for swapping the existing consecutive i,j. Break ties by label. Each such step has width one. If h=0 every word can thus reach the same sorted order, and different feasible words exist e.g. when all fees coincide.

For h≥1 the trivial bound is floor(n/2). When 2h is smaller, every label permits all ranks h+1,...,n−h. Sort that center in both endpoint words by the specified order. At any equal-length cut inside the centers, consider the word whose last consumed center label is earlier in that order (either word for a tie). Any consumed center label there missing from the other prefix must be among the other's last h labels: both centers are sorted. So at most h initial labels plus h consumed center labels can be lost. The outer cuts already have loss ≤h by prefix or suffix length. Join the two sorted words directly and reverse the second descent. This proves the upper bound, using that loss is symmetric at equal prefix length.

## 2. A single table for the lower bound

Let

    m=min(floor(n/2),2h),      a=ceil(m/2),     b=floor(m/2),      g=n−m−1.

Then a,b≥1, a=b or b+1, a≤h, and g≥m−1. If a=b+1 then n=2m or 2m+1. Use

    d=b ceil(2g/b),     D=25d,           c=24(a−1)+b+1,
    K=ceil(n/(12 max(2,b))),             δ=b−a+1 ∈ {0,1},
    U=D+(K+1)c−δ d/b,                   V=U−(K+1)b.

Take L₀=q_i=1. Use distinct labels in five types, some possibly empty:

    type     count             actual (p,O)          rank window
    H          1                  (1,U)              [1,n−b]
    F          1                  (1,V)              [1,n]
    S         a−1                 (24,24K+1)         [2,n−b+1]
    Y          b                  (1,0)              [a+1,n]
    E          g            (50,50K+2) or            [2,n]
                             (75,75K+3)

Of the E labels exactly d−2g have price 75, the rest 50. This is possible since 0≤d−2g<b≤g. Their total price is D. The maximum omitted count per label is a: in particular S omits one rank initially and b−1 at the end. The two desired words, using exponents for multiplicities, are

    P    H S^{a−1} Y^b E^g F
    Q    F E^g S^{a−1} H Y^b.

Both obey all windows. Define the budget as the true fee of P,

    B=Σ_{i in P} (p_i(1+Σ_{j before i}O_j)+O_i).

The order of E does not matter. We prove that P and Q tie exactly and no other type word is affordable. Relabelings within a type are allowed, including arbitrary permutations of the two sizes of E, which share a ratio.

### Ranges

All data are integers. We have K≤21, d<2g+b<1000, c≤25b+1 and b≤125. Thus

    U≤25d+25(K+1)b+22 < 33000,

using Kb≤n/12+b. Also V≥24d+(K+1)>0 since d/b≤d and c−b≥1. Every other output is at most 1578. All coefficients and the true budget fit the original limits.

For the comparisons put

    ε=1/25,     y=K+ε,      A=U−y,     Z=V−y.

Write the signal of a label i as s_i=O_i−y p_i. For H,F,S,Y,E the signals are respectively

    A, Z, ε, −y, 0.

We will use A>Z>74y+ε. Indeed Z>24d. For n≥7 use d≥2g≥n−2 and 24(n−2)>74(n/24+1+ε)+ε. For n=5,6 we have d≥4, K=1. Also

    A ≥ 24d+(K+1)(m−1),                                                    (1)

since c−1=24(a−1)+b≥m−1.

## 3. The two branches and their exact tie

After subtracting a constant, the ordering fee is just

    Σ_i s_i · (sum of prices strictly after i).

Indeed the terms y p_i p_j are independent of the order of each pair. The H signal contributes A times its suffix price, and F likewise Z. Writing M=D+c, direct subtraction between the two displayed words gives

    C(P)−C(Q) = A(M−b)−ZM+(a−1)εD−yb(D+1)
              = (U−V)M−bU−D(yb−(a−1)ε)
              = 0.

The last equality follows from yb−(a−1)ε=Kb+δε, U−V=(K+1)b and U=D+(K+1)c−δd/b. Thus the large signals pay exactly for the radically different suffix prices, not just approximately.

Only H and F can occupy rank one. At a minimum conditional on that first label, the other of H,F must be at its **last permitted rank**. To see this, suppose that remaining label has signal T=A or Z and a later S,E or Y of price p and signal s can exchange ranks with it. Let P_I,S_I be the intermediate price and signal sums. The fee change on that swap is

    s−pT+(1−p)S_I+(s−T)P_I.

Since S_I≥−yP_I, p≤75, s≤ε and T>74y+ε, it is strictly negative. If the current position is ≥a+1 and earlier than the last permitted rank, the next label suffices for this exchange. At a position in [2,a], use any later S or E no farther than the last permitted rank: through at least n−b there are ≥n−a−b≥m later slots, and at most b of them can hold Y. Such a label is eligible to move to the current rank. This argument does not need the current order to be locally sorted.

It suffices now to prove the conditional minimum unique in types at those final ranks. A word not using that placement of the other large signal then strictly exceeds its own branch minimum.

## 4. H first, F last

Between them, positions 2,...,a can contain only S,E. Let j of them be E, of total price D_j≥50j. Then exactly j jobs S are outside that strip. With the two endpoints fixed, all fee comparisons among the other types use ordinary pair inversions. In their natural increasing ratio order Y comes before E before S. The penalties per inverted pair E,Y and S,Y are respectively yp_E and 24y+ε=24K+1. For S before E the charge is εp_E.

The j promoted E must precede all Y. The j displaced S can save at most their entire S,Y penalty. The a−1−j retained S still pay against all E outside the strip. Therefore the excess over P is at least

    y b D_j − (24K+1)b j − ε[(a−1)D−(a−1−j)(D−D_j)]
      ≥ j[(26K−1)b−d],                                                       (2)

using yb−ε(a−1−j)≥Kb and D_j≥50j. The last bracket is positive whenever j can be positive. For b≥2, Kb≥n/12 and d<2g+b≤2n−3b−2 suffice. For b=1 a nonempty S means a=2, n=6 or 7, d≤6 and K=1.

Thus j=0 at a minimum. The strip is exactly S. What remains between it and F consists of Y and E, freely sortable as Y then E, with strict cross-type prices. This is P.

## 5. F first, H at n−b

In Q the final b slots are Y. In a competitor suppose j_S labels S and j_E labels E occupy that suffix; let j=j_S+j_E. Then j labels Y have advanced before H. The H signal charge increases by

    A[23 j_S + Σ_{delayed E}(p_E−1)].

We bound all possible savings in the other signals. For each advanced Y charge at most

    yD+(24K+1)(a−1)+y

for crossing every E and S, plus moving its own negative signal before H. For each delayed S allow savings (24K+1)b+ε for its crossings with all Y and moving its own signal past H. For each delayed E allow yp_E b. These upper bounds may overlap, which is harmless. S and E were already in their preferred mutual order, so no other savings are possible. In particular the H-crossing terms y and ε have not been dropped.

The increase from **one** delayed S strictly exceeds its savings allowance plus that of one advanced Y:

    23A > (25K+1)d+(24K+1)(m−1)+y+ε.

Indeed use (1), 23·24=552>25K+1 with gap ≥26, 23(K+1)>24K+1 for K≤21 and 26d>y+ε. For a delayed E of price p, subtract the comparison just made for an S: the extra cost is (p−24)A, greater than the extra allowance (p−24)yb−ε(b+1) since A>yb. Thus any j>0 is too expensive.

For j=0 the part between F and H contains just E,S and is cheapest in that order. This is feasible and strict across types. The unique minimizing type is Q.

## 6. Width and a numerical instance

The two conditional minima have fee B. All other feasible type words strictly exceed it. In P the first m labels consist entirely of H,S,Y; in Q they consist only of F,E because g≥m−1. Every legal path between the two types must therefore have a step losing m labels at this cut, completing the theorem.

At n=500,h=125 one has a=b=125, g=249, d=500, K=1, U=18700, V=18450. There are 124 copies (24,25) of S, 125 copies (1,0) of Y, and 247 copies (50,52) plus two (75,78) of E. The linear fee is 68853. The variable pair sum in P is

    291757400 + 39140600 + 4575600 + 80923050 + 13000 = 416409650.

These are H against its suffix, S against the later groups, S internal, E internal, E against F. For example the E-internal sum is (26/25)(12500²−628750)/2. Thus B=416478503. Both words differ at every label of the first half as a set. Yet with equal within-type orders, only the four boundaries between the five runs change. Every one of those boundaries differs in type, so the link bottleneck here is exactly four, not 250.

The proof maximizes over legal inputs and legal pairs. It does not predict how frequently such barriers arise, and is not an argument that an optimization algorithm must follow a legal path.
