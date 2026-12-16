# TIDEGAUGE: the exact mountain pass for every width 1 through 125

Hand proof on the 500-job, 125-exclusion input of SLUICE.md. That note gives the input, budget B=212704589506, and two affordable words P,Q of fees B,B−1. Here temporary excess fee is allowed. SPILLWAY.md treated width one separately. We obtain a closed formula for every width, using neither a crossing enumeration nor a profile assumption about intermediate states.

For a path between P and Q, measure the largest C−B along it. For 1≤w≤125, let E(w) be the minimum of this peak if each step loses at most w members of the first 125 as a set. The answer is **unchanged** when imposing the same bound at every equal-length prefix cut. No restriction on order inside a step's endpoints, except structural legality, is needed for the lower bound.

## 1. Formula

Write m=124, k=125, c=125−w and r=m−c=w−1. E(125)=0. For 1≤w≤124 define two small constants, using x₊=max(0,x):

    A₀ = −109060 + min_{0≤a≤20} { r[3a²+(r+6)a] + 38 Σ_{i=1}^r (21−i−a)₊² },
    B₀ = −1 + min_{0≤b≤18} (125−c)[3b²+(20−c)b].

Take integer minima. Empty sums vanish. Set

    R = c²(145+2c)+B₀−A₀,        D = 4c+399.

For each of the two integers u=floor(R/D), ceil(R/D), put d=floor(u/c), s=u−cd and form

    A₀ + c[3d²+(254−c)d] + s(6d+257−s) + max(0,R−Du).             (1)

The **smaller** of these values is E(w). In particular:

    w       c       A₀       B₀         R       D    best u     E(w)
    1     124   −109060     −902     6150926    895     6873     1931142
    2     123   −107810    −1769     6021480    891     6758     1892338
   32      93    −74360   −14209     2922970    771     3791     1001315
   64      61    −38248    −8961     1022794    643     1591      393598
  100      25     −7372     −201      129046    499      259       60150
  124       1         0       −1         146    403        0         146

These are hand substitutions, not measured search outcomes. For w=1 and 100, choosing the other neighboring integer raises the peak by only 4.

## 2. Project just one crossing

Any path must have a step with A leaving the first 125 positions. Project the two words to G at rank 126 with both sides sorted, as in SLUICE.md. Projection does not raise fee or change either left set. Write the two sets as

    {A} ∪ X,       Y,          |X|=124,    |Y|=125,    |X∩Y|≥c.

They initially may contain D anchors. The following detail permits deleting all such anchors **at both endpoints while preserving their overlap**. Choose the last selected large anchor in the union, if any; otherwise any ordinary one. Choose a W missing from the union, possible since there are 249 W's and only 249 total occurrences in X,Y, at least one of which is an anchor. Replace this anchor by the same W in every set containing it. Repeat. The intersection size cannot decrease.

For large anchors the marginal comparison in SLUICE.md §2 permits any missing W. For ordinary anchors it was stated for an absent W_j with j≥21; it remains true when only an earlier W is available. For j≤20 the upper bound on that increment is

    403794+160 p_j + I(19960+897 p_j) + j(j−1) + 40(21−j)²,

where p_j=250−j and I indicates that A is on the right. The last correction removes the negative terms from treating all large D as though they preceded W_j: it equals Σ_{h=j}^{20}80(h−j+1/2). This upper bound is below 460100 for I=0 and below 704000 for I=1, each strictly below the corresponding ordinary-anchor lower bound 654036 or 847508. So projection is valid at every width.

Identify W_i with i. List X as x₁<...<x_m, Y as y₁<...<y_k. Define the heights

    h_i=x_i−i       (nonnegative, nondecreasing),
    e_j=m+j−y_j     (nonnegative, nonincreasing).

The excess fees of the two projected words are

    A(h)=−109060+Σ_i F_i(h_i),   F_i(h)=3h²+(2i+5)h+38(21−i−h)₊²,
    B(e)=−1+Σ_j G_j(e_j),       G_j(e)=3e²+(146−2j)e+38(e−103−j)₊².    (2)

Here B(e) is a relative fee function, not the bare input budget B. To derive (2), the unary fees conditional on A on the left and right respectively are

    444676−245i+3i²+38(21−i)₊²,     688886−1142i+3i²+38(21−i)₊².

Each selected pair i<j cancels 2(j−i), as in SPILLWAY.md §2 or directly by expanding (4) of SLUICE.md. In increasing index order the sum of pair distances for a list z of length l is Σ_i(2i−l−1)z_i. Substitute x,y and normalize to excesses 0 at P and −1 at Q.

## 3. Overlap implies a sum inequality

For each t=1,...,c, the t-th member of any ordered c-element subset of X∩Y has index at most r+t in X, at least t in Y. Therefore

    x_{r+t} ≥ y_t,        h_{r+t}+e_t ≥ c.
    U=Σ_{i>r} h_i,         V=Σ_{j≤c} e_j,          U+V≥c².         (3)

No assumption that the common elements already occupy those ranks was made. We will prove the weaker sum condition alone admits an optimum with actual overlap c.

The forward differences of F_i are increasing in the height and increasing in i. The forward differences of G_j are increasing in height and **decreasing** in j. These include the squared positive-part corrections. Two elementary consequences are useful.

* In a nondecreasing h block with prescribed sum, balancing all heights to the floor and ceiling of their average minimizes the sum of F. Move one unit from the first largest to the last smallest if the range exceeds one. Order is preserved and cost falls. For a nonincreasing e block, balance with the larger values first. The same argument applies to G.
* With no sum constraint a block has a minimizer at a **constant** height. For each unit level the occupied indices are a suffix for F, and its incremental terms increase with index. The least possible sum over a suffix is thus achieved by taking the whole block or none. The analogous G increments decrease with index and its occupied set is a prefix. At successive levels, taking whole blocks until their incremental sum becomes nonnegative is consistent.

Drop the ordering constraints **between** the two blocks on each branch. On the first r indices of X and the last k−c indices of Y, the second fact gives the constants A₀,B₀ of §1, including each branch's fixed term. For F an optimal height is ≤20 since raising it beyond 20 only increases the cost. For G the uncorrected constant-height expression has its optimum at an integer nearest to max(0,(c−20)/6), which is ≤18; the correction vanishes there.

Write A*(U) for A₀ plus the balanced cost of the remaining c F terms at total U, and B*(V) analogously for B₀ and the first c G terms. These are lower bounds for (2). At 0≤U≤c² use complementary heights h_{r+t}+e_t=c with the h's balanced, larger values last. The e's are balanced with larger values first, and their sum is c²−U. Then the positive-part corrections agree term by term because x_{r+t}=y_t. Subtracting (2) now gives the exact identity

    B*(c²−U) − A*(U) = R−DU.                                     (4)

Indeed G_t(c−h)−F_{r+t}(h)=3c²+(146−2t)c−(4c+399)h. It is the overlap inequality, not an assumption of a contiguous block solution, that makes this comparison useful.

## 4. Why just two integers suffice

The switch satisfies

    c²/3 ≤ R/D ≤ 2c²/3.                                          (5)

For the lower bound use A₀≤0 and B₀≥−1−125c²/12 by completing the square at nonnegative height. For the upper bound B₀≤0 and A₀≥−109060 suffice at c≥30. Indeed 109060/c²≤122<121+2c/3. If c<30 then r≥95. At a=0 the expression defining A₀ is zero, its first forward difference is

    r(r+9)−15200 = 1292−257c+c²,

and successive differences increase by at least 6r. Hence the value at a≥0 is at least 3r a²−257c a. It follows that A₀≥−257²c²/(12r)>−58c², sufficient for (5).

Put h₀=floor(c/3). At U≥floor(c²/3), A*(U) is increasing in U. The smallest balanced height is at least h₀, so every relevant index i has i+h_i≥125−c+h₀≥42 and all the positive-part terms vanish. Similarly B*(V) increases for V≥floor(c²/3): the uncorrected forward increments are at least 6h₀+149−2c>0, and its correction is nondecreasing with height.

If U≥ceil(R/D), the peak of the two actual projected words is at least A*(ceil(R/D)). Otherwise U≤floor(R/D); by (3) and (5) it is at least B*(c²−floor(R/D)). Taking the smaller of these two lower bounds gives precisely the result in (1), by (4). To see its closed form, the balanced F heights at either candidate are d on the first c−s indices and d+1 on the last s. With no positive-part correction their sum of costs is

    c[3d²+(254−c)d] + s(6d+257−s).

Note that the argument also covers projected pairs with U>c² and those with **more than** c common members. Neither the global monotonicity of A*,B* at low sums nor equality in (3) was needed for the lower bound.

## 5. Simultaneous attainment at actual ranks

Choose either candidate U=u of §1. Use the balanced h tail and its complementary e head from (4). Both blocks have smallest height at least h₀ by (5). It remains to attach the unlinked blocks using their constant minimizers a,b.

Both constants can be chosen ≤h₀. For b the uncorrected forward difference at height h₀, divided by 125−c, is 6h₀+23−c>0. For a this is immediate when h₀≥20 or r=0. Otherwise r≥122−3h₀≥65, so the forward difference at h₀ is

    r(6h₀+r+9)−38(20−h₀)²
       ≥ 782+1493 h₀−47 h₀² > 0     for 0≤h₀≤19.

Consequently the concatenated full h and e have the required monotonicity and give strictly increasing index lists in 1,...,249. The equality x_{r+t}=y_t holds for all t. X consists of its r earlier items followed by the common block, Y of that block followed by k−c later items. The earlier and later items are disjoint. Hence the left sets of the two words lose exactly 125−c=w members going from one to the other. Equations (2),(4) give peak (1), so using the better integer attains the projected lower bound.

To complete the path, descend from each crossing word to its own branch minimum by exchanging one W at a time, as in SLUICE.md §3. Explicitly, in the A-present word replace the last selected late W by the first missing early W until P. In the other word replace the first selected early W by the last missing late W until Q. The intervals of change each span the split after W₁₂₄; the layer average inequalities there make every step strictly descending. Reverse the first descent. All words have G at rank 126 and are sorted on each side. Thus retaining the common-side labels in order bounds the loss at every prefix by the loss at the guard cut; on the right use suffixes. The path attains the result even with the stronger full-width condition. For w=125 simply take P to Q in one step.

## 6. Link counts on this path

The descent steps break at most six directed links: deleting the two exchanged labels leaves identical residual words, and reinserting them can destroy at most two additional old links. For 1≤w≤124 the central crossing in §5 deletes exactly

    4w+1 − [b=0]

old directed links, where b is the chosen constant on Y's final k−c positions. On the left including the arc into G, the two words share the c−1 internal adjacencies of their common block and no others, losing w+1. On the right the slots of A,W₁,...,W₂₄₉ are separated by D anchors; use G as the initial boundary. At a changed slot an old right occupant disappears, losing two links, or an absent occupant appears, losing one. There are w of each kind. The terminal W₂₄₉ slot lacks a following boundary, saving one loss exactly when W₂₄₉ changes membership, i.e. b=0.

Conversely, for **any two sorted words with G at rank 126 and all D on the right**, a left-set loss v with 1≤v<125 breaks at least 4v total links. The right contributes 3v or 3v−1 as just counted. The left loses at least v, since at most 125−v common labels remain besides G and a shared left link must join two common vertices (the interleaving D's prevent a transferred left pair from reappearing together). If W₂₄₉ moves, the left loses at least v+1: that last possible label follows all common left labels in the word where it occurs on the left, spoiling their terminal projected link into G. For v=125 all links change. Thus for a cap K in [4w+1,4w+3] with K≥6 and K<499, the exact peak among paths **restricted to those sorted anchor memberships** is E(w), with 1≤w≤124. This last conclusion is deliberately restricted: cheap inversions can alter the link counts of unsorted intermediate states.
