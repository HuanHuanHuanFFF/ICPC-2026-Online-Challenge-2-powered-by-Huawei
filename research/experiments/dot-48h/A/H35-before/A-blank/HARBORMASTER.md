# HARBORMASTER: a subquartic exact oracle on every zero-first-defect family

Static theorem. Dependencies: WATCHGLASS (gates and internal width), COMPANIONWAY (constructing the graph and choosing sampled triples), LOWTIDE §2 or STARBOARD §1 (adjacent case), MOORING §6 (one interval-plane primitive). No executable, benchmarks, or literature-priority claim.

## 1. Theorem

Take arbitrary precedence DAG, closed position windows, λ, directed rank-independent adjacency prices c, and numerical p_i,O_i,b_i. Use the promise:

> At any fixed rank of any fixed job, the distinct sets of earlier jobs, represented by their incidence vectors, are affinely independent.

Equivalently, mass and every single-label moment determine a distribution on those before-sets. This concerns all structural words before any budget clipping. It holds for at most three input chains, but also for families with quartic many genuine two-edge records and unbounded width (STARBOARD).

In expected Õ(n^(11/3)) word and exact arithmetic operations, including structural preprocessing, one can maximize

    λ C + Σ c(u,v),       C=Σ b_i + Σ_{i earlier than j} O_i p_j,           (1)

return one optimal word and compute the maximum subject to **each** directed adjacent pair u→v, without prescribing its rank. Empty cases have value −∞. The random choices affect only work, and the tilde suppresses polylogarithms. Taking λ=−1,c=0 and b_i=p_i L+q_i O_i therefore gives every forced pair's exact minimum fee and hence its compatibility with the hard budget. Other scalar choices price true fee and arbitrary directed gains and risk together.

This is a structural result. No unconditional runtime bound in seconds or contest-size memory guarantee follows. It does not optimize a nonlinear clipped utility with one scalar solve. The all-pair statement is **unranked**. The related special family in MOORING admits stronger ranked minimum-fee answers.

## 2. Baseline and grouping

Use the exact prefix-set graph from COMPANIONWAY; E≤n³ is its edge count. For each reachable I of size t let U(I) denote its possible last labels and V(I) its possible next labels. For u∈U(I) let F(I,u) be the best internal prefix score ending in u. The update into v∈V(I) adds the emission λ(b_v+p_v O(I)) to

    max_{u∈U(I)} ( F(I,u)+c(u,v) ),                                       (2)

where P(S),O(S) denote label sums over a set. Emit the first label without a link. A reverse problem with order and arc directions reversed and p,O interchanged computes G(I,v), the optimal internal suffix score starting v after I. The directed transition at I then has best whole-word value

    F(I,u)+c(u,v)+G(I,v)+λ O(I)P(all−I).                                 (3)

All formulas are exact by splicing at a set. Prefix sums can be attached during graph traversal. The task is to avoid enumerating Σ_I |U(I)||V(I)| transitions.

Use g=ceil(n^(2/3)) and apply the sampling rule of COMPANIONWAY §3 to the **incoming** lists U(I) in the current computation direction. We give the details needed for the bounds. For a=|U(I)|≤2g just scan (2). Otherwise take dyadic k≤a<2k, select z among the top g labels in release order by a common sample of Õ(n/g) labels and x,y among the bottom floor(k/2) by a sample of Õ(n/k) labels. With suitable constants failure at a fixed true list has probability O((n+2)^−16); if this occurs scan all its transitions. Put

    K(I) = {u∈U(I) : l_u≤l_z}.

At most g labels are excluded, so their transitions are always cheap by direct scan. The successful K(I) has size at least g and at most 2k. The adjacent-gate case where z can immediately precede x is scanned directly as well: the two-layer incidence argument of COMPANIONWAY bounds all its scans by Õ(n⁴/g). To identify this case simply test z∈U(I−x) in the graph.

In the remaining case WATCHGLASS gives the decomposition

    H−u   |   Z   |   u,       H={i∈I:l_i<b},    |H|=b,    Z=I−H,

where b is the first s>l_z with |{i∈I:l_i<s}|=s and Z is nonempty. Its last label p can be any member of U(I−x); there are **at most two**. Make a group entry for I in each such choice of p. A group key consists of k,x,y,z,p. The number of nonempty groups at scale k is at most

    Õ(n⁴/(g k²)).                                                         (4)

Within one group the sets I are nested with at most one per t; b and H are common; the K(I) shrink by inclusion as t increases. All this is WATCHGLASS §4. Sorting the group entries, obtaining the common b by scanning one member per group, and making interval endpoints for membership in K(I) take Õ(E+n times the number of groups). Indeed the incoming lists are scanned at most twice in forming these groups. In particular the union of the K(I) in a group has size <2k. We also have

    Σ_groups Σ_{I in group} |V(I)| ≤ 2E.                                  (5)

This is a sum over *needed* query points, not n queries blindly charged for every entry.

## 3. Separating an early and a late piece

Write X(S)=(P(S),O(S)), X(u)=(p_u,O_u), and [X,Y]=X₁Y₂−X₂Y₁. For fixed H, a candidate delayed label u, and the first interior label f, take

    L(H,u,f) = best prefix score on H−u including its link to f
               + λ ( b_u + p_u (O(H)−O_u) ).

Here the fee of f is not yet included. These values come from already computed prefix states at rank b−1 by scanning the possible preceding labels there. If H−u is empty the corresponding empty value is zero without a link. Let W(H,Z,f,p) be the optimum for the internal problem on Z at ranks b,...,t−1 starting at f and ending at p, including only internal links and charging its fees as if **all H** were already present.

Then the best value in (2) from a group, with this particular first f and penultimate p, is

    W(H,Z,f,p) +
    max_{u∈K(I)} ( L(H,u,f) + c(p,u) + c(u,v) + λ[X(u),X(Z)] ).           (6)

Indeed delaying u removes O_u P(Z) from the fictitious interior charges and adds p_u O(Z) to its own. All window and precedence constraints between pieces are exactly those already checked by the structural decomposition. Every early prefix on H−u combines with every allowed Z order and endpoint u, because H−u is the required set, u is maximal in I and the exterior suffix splices. The formula does not presume additivity of actual pair fees under a change of interior *set*.

For a fixed group there are at most three relevant f values altogether. Set D=Z−p. By WATCHGLASS claims 4 and 5, every internal word of every nonempty D extends as a prefix of a word for the largest D in the group, and that largest problem has common width at most two. It therefore has at most two possible first labels. An empty D admits the extra f=p. Even computing every L anew by scanning at most n early predecessors for each u,f costs only O(nk) per group after the necessary earlier layer has been completed.

## 4. Computing the interior tables without a quadratic bill per group

A separate quadratic grid per sampled group would cost too much. Instead **share internal prefixes over all groups with identical H**. For each group take only its largest D, at the physical interval [b,t_max−2]. Obtain one seed order there in O(n) graph steps by tracing any prefix path backwards from I_max−{x,p} to H−x. This set exists by the p choice; completing it with p then x shows that the intervening ranks must contain precisely D. If D is empty nothing needs tracing. Use exact persistent set keys, keyed also by H, with polylogarithmic overhead.

For a fixed H we seek the union of the internal prefix graphs on those largest D. Vertices are internal sets S starting at rank b, and edges add one label. Put in the seed paths, then close under swapping **adjacent** labels: on seeing both steps S→S+i→S+i+j, test whether i,j can interchange by their actual windows and the absence of a direct precedence i→j. If so insert the two edges through S+j. This criterion is exact on a witnessed consecutive pair, as there is no position for an intermediate label of a longer precedence path.

Here are the reasons the union, rather than a separate closure per target, is safe and small.

* Any two steps meeting at a set in this union can be witnessed together. Use a target whose internal path witnesses the second step. Every internal order so far on the same earlier set can replace the old prefix, because all those words use the physical ranks starting at the same b and the same internal comparisons. For the chosen target, every other block of jobs is fixed in **set**, and an alternative internal order cannot change a comparison across that boundary. The earlier set in the target is an ideal within it. Thus the swap closure never leaves the desired union.
* Each target individually has unique before-sets at fixed job/rank. WATCHGLASS §2 implies all structural transpositions there are physically adjacent. Transposition connectivity therefore shows that square closure from the seed contains its whole internal prefix graph. By extension, it contains all the smaller D problems too.
* Every nonempty internal set S has at most two incoming labels in the union: take one target through S; all other possible last labels on S splice into that target, whose common order has width at most two. Its possible first labels are likewise at most two. Thus both closing the graph and evaluating a dynamic program that retains the first and last label take only constantly many operations per edge apart from dictionaries. More explicitly, each ordered consecutive pair is processed when both edges have appeared, once, and their count is at most twice the number of edges by the incoming bound. During the dynamic pass charge λ(b_i+p_i(O(H)+O(S))) when extending S by i, plus the entering link if not the first step. This computes exact terminal values for any D in the union: any such prefix can be completed within a target containing D. Append p separately at the next rank using at most two last labels of D; for empty D just charge its single emission. This yields W.

For a size bound, consider an internal edge emitting i after S at physical rank r=b+|S|. Some sampled largest target D witnessed this occurrence with at least g possible delayed labels u. Thus, putting T=H∪S, all the different sets

    T−u    (u∈K at that target)

are in F(i,r). For fixed i,r, each pair of such sets uniquely reconstructs T by union. There are at most n points in F(i,r), so there are at most binom(n,2)/binom(g,2) different T for these edges. At fixed b the split of T into H and S is uniquely recovered by the release threshold b, since all internal labels have release at least b. Hence the total number of **distinct** shared internal edges over all H is

    O(n³ · n²/g²) = O(n⁵/g²).                                            (7)

Here the three factors n count i,r,b. Empty initial vertices, seed traces and all terminal lookups cost at most Õ(E+n times the number of groups) in addition. In particular one must not expand every seed for every I: one seed per group suffices. A key for a requested D can be read from I by zeroing the prefix of release-sorted labels with release <b and removing p, with the persistent representation of COMPANIONWAY. Similar operations give H. The argument is unchanged in the reverse pass.

## 5. Batched transitions and forcing

At a group and first label f, fix any v that is needed. In (6) every u contributes an affine function of the two coordinates X(Z), with intercept

    L(H,u,f)+c(p,u)+c(u,v).

Its active group entries are an initial interval by nesting of K(I). The needed queries are those I with v∈V(I) and a finite W. Restricting to this subsequence preserves the interval property. Use the interval-plane primitive of MOORING §6: a segment tree on the ordered queries and offline maxima of planes, in expected polylogarithmic work per input or query and retaining a winning index. Adding W gives the actual maxima. Over all v, startup is Õ(n k) per group and the total additional query count is O(E) by (5). The query lists can be built by reading only those outgoing adjacency lists, without an n per entry loop.

These updates are causal in the forward pass. Process a group as soon as rank b−1 is complete. All its L inputs are then available, and all its outputs are contributions to later edges at ranks t+1>b−1. Store the best incoming value per target emission and an argmax, finally combining also all direct scans. The group uses no arbitrary uncomputed prefix value at rank t. Processing each possible p and f gives exactly (2) over the group labels. Repeat in the reversed problem to obtain the suffix values.

For forced arc scores use (3) directly on the sparsely scanned transitions. At the remaining groups take the **transpose** of the preceding batch. For fixed v,f and each needed I the affine function of X(u) now has constant

    W(H,Z,f,p) + G(I,v) + λ O(I)P(all−I)

and variable part λ[X(u),X(Z)]. Query each u in the union of K(I) over its applicable interval of entries. Add L(H,u,f)+c(p,u)+c(u,v) afterwards. This uses the range-of-planes direction of the same primitive. Taking the best result per u,v across all types and groups gives exactly the forced answers, again with Õ(n k) startup and (5) total input size apart from replication by polylogarithmic factors. Empty endpoints and n=1 are immediate. A maximizing word is recovered by recorded predecessors, using the early and interior witnesses in a compressed step. The certificate for that step is a genuine concatenation, not just a numerical price.

## 6. Total cost and scope

Summing group startup by (4) over dyadic k>g gives Õ(n⁵/g²). With (7), direct scans, the adjacent cases and graph construction, all parts are bounded by

    Õ(n³ g + n⁴/g + n⁵/g²) = Õ(n^(11/3)).

The same asymptotic order bounds storage by charging materialized lists and structures to their work; geometric tables can be processed sequentially. The arithmetic model is exact, as in MOORING. Random choices are for work reduction, not for accepting a possibly wrong upper bound. The zero-defect condition is substantive: absent it, gates need not be common, an internal closure may miss non-adjacent motions, and blindly grouping by four labels can fail.
