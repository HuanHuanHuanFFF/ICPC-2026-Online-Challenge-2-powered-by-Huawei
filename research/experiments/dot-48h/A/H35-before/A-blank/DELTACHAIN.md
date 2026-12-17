# DELTACHAIN: when one-label seam moments glue, and the triangle test in width four

Hand proof. No code, runs, or literature priority claim. The model is a ranked strengthening of the suffix-flow idea, defined here from scratch. It treats any precedence DAG and closed position windows. A **structural** word lists each real job once and respects those two restrictions. Do not cut by budget before defining the model. The structural word hull supports linear objectives containing both the true ordered-pair fee and true adjacent rewards. A fee cutoff on its average need not give the hull of individually affordable schedules.

## 1. What is kept at a seam

Add distinct start and finish symbols, not real jobs. For each gap t=0,...,n admit a record

    (t, u→v, J)

if some structural word has that arc across that gap and exactly J as the set of its first t jobs. Use the obvious sentinel conventions. Give every record a nonnegative mass λ. Require one unit across gap zero. At a real job v occupying rank r, compare two measures on the set of possible jobs-before-v sets A:

    I(A)  from records (r−1, u→v, A), summed over u;
    U(A)  from records (r, v→w, A∪{v}), summed over w.

They depend on v,r. Write δ=I−U. A moment indexed by S sums the measure over A⊇S. Match moments of degrees 0 through d, i.e. for |S|≤d, at every (v,r), where d≥1. Degree zero already gives one unit per gap. Let y_ij be the total incoming mass at occurrences of j for which i is in A. Require in addition

    y_ij + y_ji = 1    (i≠j).                                               (1)

Arc masses and their first label moments are the ranked adjacency and suffix variables: the latter count labels already emitted at the tail. Thus for instance the mean bill is exactly

    C₀ + Σ_{i≠j} O_i p_j y_ij.

On real words, δ=0 everywhere. Conversely, if δ=0 everywhere, split unit flow at each state (v,r,A) according to its outgoing records. This gives a mixture of paths with the indicated λ: a path adds precisely its current real label at each step and adds it only once. Each realized arc has a structural witness with the same labels on the two sides, so every rank window and precedence holds on the assembled word. This proves the full **record** hull statement. It also explains why arbitrary global restrictions cannot simply be added to the definition of a permitted record: then the spliced words may have lost them.

For d≥1 the total mass of all occurrences of each real job is one. Indeed telescope across gaps the moment for membership of that job in J: at other labels the moment is conserved. For the product of the two membership bits i,j the same telescoping gives

    1 = y_ij + y_ji − Σ_{v,r} Σ_{A⊇{i,j}} δ_{v,r}(A).                     (2)

On emitting i or j, the change uses just the other label's first moment before that emission. In particular (1) is automatic for d≥2 but not automatically justified by d=1.

Here is a useful exact criterion. At each v,r take all signed vectors on possible A with moments zero through d. Take the direct sum of these spaces. The record relaxation is the structural record hull iff the map

    δ ↦ (Σ_{v,r} Σ_{A⊇{i,j}} δ_{v,r}(A))_{i<j}                           (3)

is injective there. Sufficiency follows from (2). For necessity, any nonzero family in its kernel can be realized up to common scale. For each local δ, choose any witnessing word per nonzero entry. Use its records through the incoming arc of v with the positive part of the entry as mass; use its records from the outgoing arc onward with the negative part in absolute value. These two total masses are equal. They splice the two distributions at precisely that v,r and nowhere else. Sum over all local defects and normalize by their total positive mass. Equations (1) follow from (2), but a nonzero δ rules out any full decomposition. Without (1) one needs each local signed space itself to be zero.

## 2. The elementary width threshold

Use a partition of the jobs into w precedence chains (not necessarily disconnected components). The jobs of the chain of v that precede v are fixed. A preceding set A is specified by the w−1 prefix counts in the other chains; their sum is fixed at this rank. Moments through w−2 recover the complete distribution: for w≥3 use one threshold in each of w−2 chains, with threshold zero requiring no label, and take successive finite differences of the resulting joint tail probabilities. The last count follows by subtraction. For w≤2 the set at the given rank was fixed already.

Consequently **one-label matching suffices for every problem on at most three chains**, even without (1). This is about matching conditional means on the entering and leaving sides of each occurrence, not merely matching the mean position of each job. For four chains it is the first moment order below the elementary threshold that has a nontrivial answer.

## 3. Shape of the admissible count sets

Fix (v,r), let h=w−1, and use absolute prefix counts x_i of the other chains. Invalid occurrences may be skipped. The count sets are described on their constant-sum layer by:

* lower or upper bounds on subset sums of the x_i;
* forbidden corners x_i≥a and x_j<b, for distinct i,j.

To see this, first propagate releases forward and deadlines backward along the DAG, requiring a unit of strict separation per edge, and reject any empty window. This preserves all structural words. Given A, require that A and A∪{v} be ideals and that v be available at r. This gives the forbidden corners by comparing chain indices across edges, plus coordinate bounds for the fixed chain.

It remains to assign A to [1,r−1] and its complement other than v to [r+1,n]. Test window matchability separately on these two intervals. This suffices: in any such assignment within a side, an inverted precedence pair may exchange labels, since the propagated lower and upper endpoints are both strictly ordered. Exchanging increases the sum of occupied rank times a fixed topological index. Eventually no inversion remains. Between sides the ideal tests already suffice.

Here are details of the window test. Require every job with deadline ≤r other than v on the left, and every job with release ≥r other than v on the right. Thus all clipped windows on the assigned side are nonempty. For intervals of slots, existence of a matching means that the number of job windows contained in any subinterval is at most its length. Indeed a set of jobs witnessing failure of Hall's condition has a union of windows whose interval components give such a violation in some component. For completeness, if a maximum matching leaves a job unmatched, alternate unused job-to-slot and used slot-to-job edges from that job. Every reachable slot is matched or one could augment; the reachable jobs then outnumber their neighboring slots. This proves the needed Hall criterion.

A left interval [a,b] with b<r−1 sees only jobs already forced left, hence its test is independent of x. For [a,r−1] count the selected jobs with propagated release ≥a. In chain i this is max(0,x_i−s_i) where s_i counts jobs there with smaller release. The fixed chain adds a constant. A sum of positive parts is the maximum over all subset sums of the arguments, giving precisely bounds of the asserted kind. On the right, the only nonconstant tests are [r+1,b], counting the remaining jobs with deadline ≤b, with summands max(0,t_i−x_i). Empty sides pose no exception. The argument also shows how to test a proposed count tuple in polynomial time, without enumerating words.

## 4. The alternating basis

The following statement works for any h≥2. Take local signed measures with moments zero through h−2 (including the mass even for h=2). Form the homogeneous polynomial

    P(X) = Σ_x δ(x) X₁^{x₁} ⋯ X_h^{x_h}.

In a chain a product of membership indicators is just a single threshold. Thus all marginals on any h−2 count axes vanish, by finite differences, and conversely these zero marginals suffice. Since total count is fixed, this is equivalent to identically zero evaluations on every diagonal X_i=X_j: the coefficient there records all other counts and the sum of the two omitted ones. Hence

    P = V H,      V = ∏_{i<j} (X_i−X_j).                                 (4)

Division by one factor follows by substitution; on each other diagonal that first factor is not the zero polynomial, so division continues through the list. The quotient H is an ordinary homogeneous polynomial. The terms of V are the permutations of 0,1,...,h−1 as exponents with alternating signs. For example this follows by expanding the determinant of the h columns of descending powers: it vanishes on all diagonals, has the same degree and same leading monomial with coefficient one.

Crucially, **each monomial of H separately gives a permitted trade**: translating the whole alternating support of V by its exponent g stays in the admissible set. It is not enough to argue that the sum cancels outside.

Suppose some translate would violate a subset upper bound. Use a permutation placing the largest powers on that subset. Among exponents of H choose one maximal for that subset sum, breaking ties lexicographically; likewise choose such a leading exponent of V. Their product term cannot cancel, by additivity of the ordering, yet lies outside. Lower bounds use the reversed weight. For a forbidden corner i,j, a bad translate has

    g_i+h−1 ≥ a,       g_j < b.

Among such g first maximize g_i, then minimize g_j, then take a lexicographic maximum in the other coordinates. Use the term of V assigning h−1 to i, zero to j and lexicographically greatest powers elsewhere. Any other contribution to its product term would have g'_i≥g_i and g'_j≤g_j, hence would also be bad. The extremal choices force equality first there and then in all remaining coordinates. Again there is no cancellation, a contradiction.

Conversely each admissible translate individually has the required zero moments. The translates are linearly independent by (4). So we have a basis, valid even after window clipping and extra cross-chain precedence. In particular, at this degree one may stop at a simple local check in the absence of (1): is there a translate with all h! corners? A short chain with fewer than h−1 potentially varying labels suffices to rule it out.

## 5. Four chains: the entire global test is a triangle boundary

Fix the numbering of the four chains. Make a vertex (i,a) for each consecutive pair of labels a+1,a+2 of chain i, with a starting at zero. For each possible (v,r) consider the three other chains i<j<k with counts called x,y,z. In (4) use

    V = (X−Y)(X−Z)(Y−Z).

For each permitted translate X^a Y^b Z^c V add a triangle [(i,a),(j,b),(k,c)] with its occurrence tag (v,r). Parallel copies count separately. Its signed boundary is

    [(j,b),(k,c)] − [(i,a),(k,c)] + [(i,a),(j,b)].                       (5)

The first-moment ranked record model **with** (1) equals the structural record hull iff these columns have no nonzero real combination with zero boundary.

Indeed, within a chain a product of two membership indicators is already a first moment. The pivot chain is fixed. For i,j the generating polynomial of the pair moments, with exponent indices one below the real chain indices, is

    Σ_{u,l≥1} X^{u−1}Y^{l−1} Σ_{x≥u,y≥l} δ(x,y,z)
      = P(X,Y,1) / ((X−1)(Y−1)).

The z coordinate is also summed. This is just summing finite geometric series, with the other evaluations vanishing by first-moment matching. For the stated translate it is (X−Y)X^aY^b. Similarly on i,k and j,k the answers are −(X−Z)X^aZ^c and (Y−Z)Y^bZ^c. On each chain pair the common nonzero polynomial factor is injective. After summing over all pivot occurrences, the remaining monomial coefficients are precisely the signed edge sums in (5). Now use (3).

This gives a polynomial decision procedure. There are at most O(n⁴) tagged columns before tests: for each pivot and other-chain offset triple, the rank is fixed by the total exponent and the number of earlier jobs in the pivot chain. Each column has just three ±1 entries and there are O(n²) rows. One may stop when the number of columns exceeds the row count, or use exact elimination; minors of order m have magnitude at most 3^{m/2} by the column length bound. The nullity also counts the number of independent linear consistency equations needed if one adds homogeneous tests on the local defects. In fact adding all local second moments works by §2; select a row basis on the kernel. Fewer linear tests leave a nonzero direction realized as in §1.

With four independent chains and full windows, a useful closed form follows. Four lengths ≥2 give a repeated triangle, from two pivots of one chain. If fewer than three lengths are ≥2, no triangle occurs. In the remaining case only the singleton chain can supply a pivot. If one of the other lengths is two, each edge on the opposite two colors appears in just one triangle, so there is no cycle. If all three other lengths are at least three, take two consecutive-pair vertices in each and all eight faces with coefficients alternating independently in the three choices: each edge cancels. Thus failure is exactly having four lengths ≥2 or three lengths ≥3 and the fourth ≥1. This particular list is for **independent** chains.

## 6. Smallest width-four failure, visible already on timed arcs

Four independent two-label chains suffice. Write three as a_i≺b_i for i modulo 3, and the fourth as v≺w. Use full windows. For signs ± put

    P_i^± = a_i b_i a_{i±1},      T_i^± = b_{i±1} a_{i∓1} b_{i∓1}.

T uses exactly the complement in the first three chains. The three P sets under one sign have the same one-label mean as under the other sign: 2/3 for each a and 1/3 for each b. Their count triples are the two parities of the permutations of (0,1,2).

Use the following two families, each i with mass 1/6. The vertical stroke marks the only split; the label just before it is the pivot.

    α      P_i^+  v | T_i^−  w
    β      v  P_i^−  w | T_i^+

For the incoming part use the true word obtained by keeping its indicated P and completing with the same-sign T. For the outgoing part, **including the arc leaving the pivot**, take the true word obtained by keeping the indicated T and replacing P by its partner of the same sign as T. These instructions specify every record including its set, even though neither spliced row is a word. First moments agree at the two splits. Their second-moment discrepancies cancel by opposite signs; the extra fixed v preceding the β split adds only first moments. Hence (1) holds.

No word can use just the positively weighted timed arcs. The possible types at the eight positions in the two rows are

    α      a b a v b a b w
    β      v a b a w b a b.

They are disjoint at every position. Within each P or T the timed arcs force exactly one of the three displayed triples. The two parities of prefix sets are disjoint, so the required complement never occurs. In fact even forgetting times on both arcs and their first moments is not enough to rescue the **joint** projection here: every incoming arc a_j→v in the mixture has deterministic preceding set of type P⁺. Each outgoing v→b_l has deterministic preceding set of type P⁻ before v, while any v→a_l puts v first. These conditional indicators, all 0 or 1, could not come from any distribution on words. This last argument does not assert a gap on unranked arc masses alone.

Why is eight minimal within width at most four? A triangle requires two jobs in each of three chains and a fourth-chain pivot. On seven jobs that leaves at most a single tagged triangle, since the offset and rank are forced. Shorter or narrower instances cannot fail. Every step of the argument allows arbitrary closed windows.

## 7. Interpretation and limits

The record domain can itself be large. The result identifies how much **information must agree** between local distributions, not an automatic runtime improvement over an ideal DP. It also pinpoints why apparently strong tests can coincide on a false route: two opposite, first-moment-invisible swaps across a pivot can erase one another in the global pair equations. The triangle test diagnoses exactness of this specific joint lift. Depending on the objective, projection to fewer variables, cost clipping, or other valid cuts can change what remains observable. No claim here about a solver's wall time, objective gain, or a hidden input family.
