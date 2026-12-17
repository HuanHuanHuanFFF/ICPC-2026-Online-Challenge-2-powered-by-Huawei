# LANDFALL: exact all forced arcs and arbitrary block queries on any number of chains

Hand proof. No code, execution, or performance claim. This treats the **raw** ordered-pair fee with arbitrary nonnegative outputs and positive weights. The DAG consists of disjoint chains, the rank windows are full. Unlike adjusting all slopes to make them isotonic, this keeps each original pair charge, including the internal costs of chains in arbitrarily bad ratio order.

After O(n²) preprocessing and space, any directed adjacency's exact minimum fee is found in O(log n) arithmetic operations. Thus all n(n−1) directed prices take O(n² log n) in total. A prescribed nonempty, repetition-free word of length s touched across k chains can be forced contiguous at an unspecified location in O(s+k²+k log n) time per price. A witness can be restored when requested. For a pair it needs linear time. We also characterize all starts attaining the minimum.

Other precedences or rank windows turn this into a relaxation, or one may instead enforce chain orders chosen from an incumbent and then check the remaining constraints explicitly. These are different uses.

## 1. Chains and strict batches

Each job i has p_i>0, O_i≥0, with ratio t_i=O_i/p_i. Write P(W),O(W) for sums on a word or set W. Let E(W) be the ordered-pair fee within a word:

    E(W) = Σ_{i before j in W} O_i p_j,
    E(XY)=E(X)+E(Y)+O(X)P(Y).

Add C₀=L₀Σp_i+Σq_i O_i once for the entire instance. Every interleaving below preserves each chain's given order. A batch is a contiguous segment of a chain, with ratio O(batch)/P(batch).

Start with singletons on a chain and repeatedly merge any consecutive batches X,Y whose ratios strictly descend. Merging stops at nondecreasing ratios. A stack suffices in linear time: append each singleton, merging the last two while they violate the order. The resulting batches can be taken as indivisible in every minimum-fee interleaving. In detail, inductively the two current batches are already kept intact. If a nonempty run W from outside their chain lay between them, it could be moved as a unit before X when t_W<t_X, or after Y when t_W≥t_X>t_Y. One of these moves **strictly** lowers the fee by the two-block comparison. The outside jobs keep their relative order. This argument remains valid for an untouched chain if the outside jobs include a fixed consecutive block constraint: if W meets the block, it contains it entirely. The two ends X,Y are outside that block.

Within one side of a prescribed block, the same argument applies separately to prefixes or suffixes known to lie wholly on that side. In particular, for either unconstrained side, merge the strict batches of its chains in ratio order, maintaining each chain's tie order. This realizes the individual minimum fee on every pair of participating chains: all comparisons between batches of different chains have the cheaper direction. It also works for a prefix of the list of batches, or a suffix. Strict, not weak, merging matters for the tie statement later.

### Cross prices on grids

For distinct chains c,d of sizes m_c,m_d and prefix lengths a,b let L_cd(a,b) be the minimum **cross** fee between the prefixes, excluding the internal fees of c,d. Similarly R_cd(a,b) is the minimum cross fee between the tails **after** deleting these prefixes. Either table needs O((m_c+1)(m_d+1)) operations. For L, appending the last c job to the other prefix costs its p times the O of the d prefix, and conversely for appending d; take the smaller total. For R, prepend the next c job at cost its O times the P still on d, or conversely. Empty-side axes are zero. Use no interchain constraints here.

Write H_cd=L_cd(m_c,m_d). Summing over all chain pairs and including internal fees gives the unconstrained minimum

    E₀ = Σ_c E(c) + Σ_{c<d} H_cd.                                      (1)

The ratio merge proved simultaneous attainment. All grids together use O(n²) work and space even with many singleton chains.

## 2. The chains touched by the requested block

Test the requested word Z, of length s, on the given chains. In each chain c that meets it, the projection of Z must be a nonempty **consecutive run of that chain in its own order**. This is necessary since no other job can occur inside Z. It is sufficient for some interleaving: write all earlier chain prefixes, then Z, then the remaining tails. A chain need not appear contiguously within Z itself. The test and the endpoints in each touched chain take O(s) operations with chain and position arrays and a dictionary indexed by chain, clearing only the touched entries. For an inadmissible block report infinity.

Let D denote the k touched chains. For c∈D, its chosen run is positions a_c+1 through b_c inclusive. Denote the earlier prefix, chosen run, and later suffix by U_c,T_c,V_c. Write U and V for the respective exterior unions over c∈D. In any answer all U come before Z, all V after. The exact minimum internal to these k chains alone is

    E_D^Z =
       Σ_{c∈D} [E(U_c)+E(V_c)]
       + Σ_{c<d in D} [L_cd(a_c,a_d)+R_cd(b_c,b_d)]
       + E(Z) + O(U)P(Z) + (O(U)+O(Z))P(V).                          (2)

Indeed the first two lines of fees inside U,V are realized by independent ratio merges on the two sides. All the other displayed terms are fixed. With chain prefix data and the grids this takes O(s+k²). Write E_D^free for the part of (1) internal to D. The first necessary increase is E_D^Z−E_D^free. In general this is not the whole price; even a zero increase here can coexist with a strictly positive total penalty.

## 3. Free chains: the one-switch formula

Call chains outside D free. Consider a strict batch j of an entire free chain, with total weight w_j and ratio t_j. By §1 every optimum keeps j intact. Thus j is either before Z or after Z; one choice must work simultaneously against all touched chains.

For a touched chain c and its gap h=0,...,m_c, write P_c(h),O_c(h) for prefix totals. If a whole batch j lies in that gap on projection, its cross charge with c is

    w_j g_{c,h}(t_j),       g_{c,h}(t) = O_c(h) + t (P_c(m_c)−P_c(h)).

Let the unconstrained gap minimum be g_c(t)=min_h g_{c,h}(t). Define nonnegative penalties

    A_{c,j}(a) = w_j [ min_{h≤a} g_{c,h}(t_j) − g_c(t_j) ],
    B_{c,j}(b) = w_j [ min_{h≥b} g_{c,h}(t_j) − g_c(t_j) ].

The contribution w_j g_c(t_j) was used in the optimum (1). To see it directly, every proper nonempty prefix of a strict batch has ratio strictly higher than the batch. This follows inductively from merging X,Y with t_X>t_Y: a prefix in X has ratio at least t_X; for one entering Y, the omitted proper suffix has ratio below the merged mean, using the equivalent suffix property for Y. Therefore for any probe t, passing through a whole batch changes the gap function by P(batch)·(t_batch−t), and a proper interior gap never beats both of its endpoint gaps. Equivalently, the prefix polygon of a strict batch lies above its chord. The globally best gaps of c are realized by insertion among whole batches sorted by ratio. This proves the stated accounting. Applied to the prefix through a or suffix after b, the same reasoning realizes the corresponding restricted minimum by a ratio merge there, using those **separately batched pieces**. Their batch boundaries need not match the original chain's.

The exact minimum ordered-pair fee with the block is

    E₀ + E_D^Z − E_D^free
       + Σ_{j in free chains} min( Σ_{c∈D} A_{c,j}(a_c),
                                   Σ_{c∈D} B_{c,j}(b_c) ).              (3)

The formula is a lower bound because (2) is obligatory inside D, free-free fees cannot beat their own minimum, and each free batch pays the indicated price for whichever side of Z it occupies.

For equality, define

    f(t) = Σ_{c∈D} [ min_{h≤a_c} g_{c,h}(t) − min_{h≥b_c} g_{c,h}(t) ].

Each left line has slope at least P_c(m_c)−P_c(a_c); each right line has slope at most P_c(m_c)−P_c(b_c). For any t'>t the increase of the difference of minima is thus at least (t'−t)P(T_c). This bound follows by taking a minimizer at t' on the left and one at t on the right. In particular f is strictly increasing. For batch j the first argument of the minimum in (3) minus the second is exactly w_j f(t_j), so the preferred sides are separated by **one threshold**. Choose before for f≤0, after otherwise. This respects every free chain's batch order.

Now merge the U_c batch lists and all early free batches in ratio order, write Z, and merge the V_c batch lists and all late free batches likewise. These merges attain (2), all free-free optimal comparisons, and each restricted gap minimum simultaneously. This proves (3). In particular it proves sufficiency of considering the free chains' original strict batches, not individual jobs with arbitrary nonmonotone ratios.

## 4. A quadratic table rather than a fresh solve for each arc

Form the global sorted list of M≤n strict batches of all original chains, ordered by t and preserving each chain's order. This list is fixed for every query. At each c, each of its m_c+1 prefix endpoints a and tail endpoints b, and every global batch j, compute A_{c,j}(a),B_{c,j}(b) by the two running gap minima in §3. Pretend j is an external probe even for the chain that owns j; those values are purely auxiliary. The total size and time are O(nM), since Σ_c(m_c+1)≤2n. All comparisons of weighted gap prices can be made by integer products when the input coefficients are integers.

The query word need not have length two. Binary-search the global list for the largest index q with f(t_j)≤0, taking q=0 or M when appropriate. Evaluate each sign by the difference of sums of A and B over the k touched chains, in O(k). The sum in (3) is a prefix through q of the A columns plus a suffix after q of the B columns, **excluding all batches owned by chains in D**.

For every table row (chain, endpoint, side), store both global prefix sums and separate prefix sums in each owner chain's subsequence of the global list. The total storage remains O(nM) as the subsequences partition the list; even a row-by-owner index needs only O(n²). Store the count of each owner's batches through each global index q. A global prefix excluding D is now one full sum minus k owner-prefix sums per row; suffix sums use differences. There are k touched rows on each side. Thus the exclusion costs O(k²), including cases where both operands in a synthetic probe came from touched chains and must disappear. Combining with (2) proves the announced O(s+k²+k log n) query time. The global sort, the preparation above and all the two-chain grids together cost O(n²) time and space.

For x→y in different chains, k=2. In the same chain only the original immediate next label is possible, with k=1; in particular the forced arc can still be costly because outside jobs could otherwise separate the two labels. For a witness of a queried pair, rebuild the at most two prefix and two suffix batch lists by the linear stack procedure, filter free batches from the global order and merge the constant number of lists as in §3. This takes O(n) time. For general k a heap merge suffices in O(n log(k+1)). No storage for all witnesses is needed.

### Which starts can attain this exact minimum?

In any optimum, every free batch with f(t_j)<0 lies early and every one with f(t_j)>0 lies late. The lower bound is attained and no one term of it can be undercut. If no probe on a free chain has zero f, the start is determined:

    1 + Σ_{c∈D} a_c + sum of job counts of all strictly early free batches.

At a tie every zero-f free batch has the same ratio. In each free chain that has such batches choose **any prefix of its tied run**, independently of the other chains. Place exactly those tied prefixes early. The two ratio merges still attain (3), including all comparisons between tie batches of different chains. Conversely any solution must make such prefix choices because each free batch is kept intact. Therefore the set of optimum starts is precisely the displayed base plus the sumset of the possible prefix **lengths in jobs**, one finite set per tied chain. This need not be an interval. These sets may be expanded separately for a query, for example by elementary subset-length dynamic programming; the O(log n) time per link is for its minimum fee, not listing all its starts.

## 5. Nine labels: the core can pay nothing and still need outside credit

Take p_i=q_i=L₀=1. List labels on each of the three chains in their mandatory order with outputs:

    a:6  x:0  c:4
    d:2  y:7  e:1
    f:5  g:2  h:6

Their strict batch means are (3,4), (2,4), (7/2,6). A free optimum is

    d  a  x  f  g  c  y  e  h.

The variable fee is 118 and the base is 9+33=42. Forcing x→y costs nothing extra on the first two chains alone: the words d a x c y e and d a x y e c both have internal ordered-pair fee 49, and both are ratio merges of the original strict batches.

For the free batch (f,g) the cross-price triples (unconstrained, before, after) are

    against (a,x,c): (19,21,19),       against (d,y,e): (18,18,20).

For example on the first chain the original best gap is just after x, costing 6·2+7·1=19. Staying before x costs at least 7·3=21. The combined extra price is two in **either** direction. Batch h can stay late at no penalty. Thus the minimum total C under x→y is 162, not 160. Both

    d  f  g  a  x  y  e  c  h,          d  a  x  y  e  f  g  c  h

achieve it. The starts are exactly 5 and 3: rank 4 would split the tied irreducible free batch. For y→x the total instead rises by seven to 169, since interchanging consecutive x,y is a legal bijection and changes just their mutual fee.

## 6. Scope

This can be used with a cover by **mandatory** chains of a general DAG, discarding all other constraints. A forced price above B rules the arc out; one below B is not proof of a true solution. Several valid covers can be combined by the maximum of their bounds, not by summing their penalties. Optimal start lists for the relaxation are useful at an exactly matching budget, but a larger budget can allow other starts. Structural windows and DAG support from SLIPWAY are complementary, not a guarantee of simultaneous attainment.

In a different use, one can choose voluntary chains and treat their orders as hard inside a neighborhood. Then a high forced price excludes the link **inside that neighborhood only**. Recover actual words and verify all external DAG edges, windows, budget and original score. The formula neither includes the other adjacent gains and risks nor justifies adding the single-link penalties of several links. Formula (3) does jointly price all links forming one requested consecutive word.
