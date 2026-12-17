# SLIPWAY: all positions of a forced block under arbitrary DAG and rank windows

Hand proof. No numerical run or software change. Here **structural** means a permutation meeting all precedences and all closed integer rank windows; no budget or score is included. The input admits at least one structural word. Unlike an assignment-only price relaxation, this support calculation keeps the full DAG.

## 1. Result

For a specified ordered nonempty block of distinct labels, determine every rank at which it can begin as a contiguous substring of a structural word. After the preliminaries below, the answer for a pair x,y takes one linear scan plus at most n operations "remove the first available integer at least t" on a shrinking set of integers in [1,n]. These operations use two levels of 64-bit masks at n≤500 and an elementary O(log n) ordered structure at arbitrary n. Hence all triples (x,y,k) saying that rank k can hold x immediately followed by y take O(n³) work with the bounded masks (O(n³ log n) with a general elementary tree), including filling the entire table. Rank sets may have holes. One structural witness can be recovered on demand by earliest deadline scheduling.

No shortest paths, optimization oracle, assignment recomputation per trial rank, or iteration over all ideals of the DAG is needed. The principal observation is a pair of **growing eligibility sets** and the fact that each right-side hole appears at most once as the left-side demand grows.

## 2. Preliminaries and reduction to intervals

Number ranks from 1 through n. Make the original windows [l_i,r_i] strictly increasing on every precedence edge i→j, by raising l_j to at least l_i+1 in a forward topological pass and lowering r_i to at most r_j−1 in reverse. No structural word is removed. Use these propagated windows throughout. Compute reachability in the DAG, for example by one graph traversal per label.

More generally let the requested block be Z=(z₁,...,z_p), p≥1, m=n−p. A proposed start k leaves a=k−1 exterior ranks on the left and b=m−a on the right. Test the following:

* Z itself obeys the internal order of all comparable labels. Each z_j admits rank k+j−1, i.e. k belongs to the common intersection of the translated windows and [1,m+1].
* Let A be the exterior labels preceding at least one member of Z in the DAG, and B the exterior labels following at least one member. Use transitive predecessors/successors. Reject if A∩B is nonempty: a label cannot be placed strictly inside the block. Write N for all other exterior labels.

The membership sets A,B,N do not depend on k. At a proposed start k, pin Z as specified, truncate A deadlines at k−1, and raise B releases to at least k+p. Leave all other endpoints unchanged. Empty intervals are impossible.

**Claim.** With no empty interval, a perfect assignment to these modified intervals is equivalent to a structural word with the prescribed block at k.

Necessity is immediate. In the modified system both endpoints are weakly increasing on every precedence edge. Inside A the common deadline ceiling keeps the order, and inside B the common release floor keeps it. A is downward closed among exterior labels, B upward closed there. Edges from A to B or N, or from N to B, preserve both endpoint orders. All edges touching Z respect the pinned positions because the remaining endpoints of A,B are on the required sides, and internal order was tested.

For sufficiency, process ranks 1 through n, each time choosing an unscheduled available job of earliest deadline, breaking ties by a fixed topological order. If an assignment exists after the preceding choices, put the chosen job at the current rank by exchanging it with that rank's occupant. The displaced job was available and has at least as late a deadline; it fits the chosen job's former slot. Thus an assignment still exists after this choice. The chosen job has no unplaced predecessor: every such predecessor would also have been available, weakly earlier in deadline and earlier in the tie order. This gives the desired structural witness.

## 3. The exact two-ended test

For 0≤u,v≤m define

    L(u) = { exterior i not in B : l_i ≤ u },
    R(v) = { exterior i not in A : r_i ≥ n+1−v }.

These are computed from the propagated but **unclipped** intervals. For a start passing §2's two bullet tests the remaining necessary and sufficient condition is

    |L(u) ∪ R(v)| ≥ u+v     for every 0≤u≤a, 0≤v≤b.                 (1)

Necessity: the first u and last v ranks require this many distinct exterior labels drawn from the indicated union.

For sufficiency first note that (1) at (a,b) demands all m exterior labels in the union. In particular no A or B interval can have been made empty. We can use the interval assignment criterion: for every rank interval I, at most |I| job intervals can be contained in I. To see sufficiency of this familiar criterion, any subset of job intervals has a union of disjoint runs of ranks, each member contained in one run. The criterion adds over the runs, giving at least as many available ranks as jobs. For completeness, if a partial matching of maximum size left a job unmatched, all ranks reached by alternating paths from that job would be matched, and their partners reached too. Every neighbor of a reached job is a reached rank. The reached job set would outnumber its available ranks, a contradiction.

Intervals containing the entire pinned block have the form [u+1,n−v] with u≤a,v≤b. The exterior intervals **not** contained in this run are exactly L(u)∪R(v): an A interval can stick out only to the left and a B interval only to the right. The block contributes p contained intervals. The criterion is therefore exactly (1).

No other rank interval can give a new violation. An interval touching part of the block can be enlarged to contain the whole block; every added rank comes with a new pinned singleton. The same argument works for an interval just adjacent on either side. An interval farther away cannot have gained a contained job: the only new finite endpoints that matter on the outside are precisely k−1 and k+p, and all new pins are inside. Originally the criterion held by the structural feasibility assumption. This proves sufficiency.

## 4. Parking the right-side jobs, once

Put h(u)=|L(u)|−u. At left demand u take all tokens

    i exterior,  i not in A,  i not in L(u),       with release t_i=n+1−r_i.

For 0≤v≤m let C_u(v) be the number of such tokens with t_i≤v. They count R(v)∖L(u). A token released after m never changes C_u. For fixed u, the condition (1) through v is

    h(u) ≥ B_u(v),     B_u(v)= max_{0≤w≤v} (w−C_u(w)).                (2)

The letter B_u with a subscript denotes a number, distinct from the label set B. There is a concrete way to see B_u(v). Start with positions 1 through m empty. In any order park each token at the first empty position at least its release t_i; if there is none, ignore it. **B_u(v) is the number of final holes in positions 1 through v.**

Here is an order-independent proof. Initially the record maximum in (2) is v, giving a hole at every position. Adding one token with release t decreases w−C_u(w) by one for all w≥t only. The running record maximum begins at zero and makes upward jumps only of size one. Up to the first old jump at or after t, the record already attained before t suffices. Starting with this first jump and thereafter, the old record is reduced by exactly one: the old record was then strictly higher than every value before t. Hence exactly the first such jump disappears; with no such jump nothing changes. Jumps are precisely holes. This is the insertion rule above, also for an ignored token.

Now sweep u **downward** from m to 0. The token set only grows, since L(u) shrinks. Insert all tokens initially eligible at u=m and add all new ones on each descent, once per label. The new ones are neutral labels i in N crossing from u=l_i to u=l_i−1. Eligibility is automatic for B at the start, and an N with l_i>m is also present at the start. An A never enters. Buckets by l_i suffice.

For each position j store its **birth** d_j, the first u for which j is a hole when u is traversed in increasing order. A position filled at the initial u=m has d_j=m+1 (never a hole). If newly filled during descent to u<m, it has d_j=u+1. Positions still empty after u=0 have d_j=0. Thus

    B_u(v) = number of j≤v with d_j≤u.                                 (3)

We do not need all B_u(v). The next scan enumerates just the relevant boundary of (1).

## 5. Walking the frontier forward

Initially set V=m and c=0. Sweep u from 0 up through m. At step u:

1. Add to c the number of newly born holes d_j=u with j≤V. Bucket positions by d_j in advance.
2. If h(u)<0, this and all later left demands fail, since the row u violates (1) even at v=0. Stop.
3. While c>h(u), subtract one from c if d_V≤u and then decrease V by one. In this case V>0 since c>0. 
4. The start k=u+1 passes (1) exactly when m−u≤V. Intersect with the pin test in §2.

In fact V after step 3 is the largest 0≤v≤m for which **every** row up to u passes through v. Earlier rows already gave the preceding V, the current row cuts it down just enough by (2) and (3), and the cap cannot grow back. This invariant justifies using this monotone frontier even though the desired points have the form (u,m−u) and the set of successful starts can be disconnected.

Outside parking, each sweep takes O(n) work: the pointer V decreases at most m times in all, each birth is counted just once and h comes from a histogram of eligible releases. Exterior membership for a pair is determined with two lookups per predecessor or successor test after reachability. For longer blocks one can also union the p closures, check the internal order and mark all exterior classes before these two sweeps. Thus the scan itself, once membership and the common translated pin window are supplied, does not grow with the number of precedences.

At the contest cap store the free positions in at most eight 64-bit words and a summary mask of their nonempty words. A successor search from t first tries the suffix of its own word, then the next nonempty word found from the summary. Restrict to positions 1..m; t>m simply fails. Locate a lowest one only in a nonzero word and handle the last-word boundary without a shift by the word length. A removed position can empty its word, in which case clear the corresponding summary bit. Each insertion takes constant work. For unbounded n a balanced binary tree storing whether an interval has a hole finds and removes the first eligible hole in O(log n) work: ascend to the nearest nonempty eligible right sibling, then descend to its first hole.

The overall pair calculation thus takes O(n³) at the stated mask cap with O(n²) preprocessing space and O(n) scan scratch, plus any retained output. The elementary unrestricted version takes O(n³ log n). The cubic bit table for all (x,y,k), if kept, uses at most 500²·8 words of 64 bits ≈16 MB with alignment to one word per group of 64 ranks. If only existence or the first successful rank per pair matters, quadratic output space suffices. Testing an individual witness by §2 needs sorting or bucketing by release and keeping the earliest available deadline/topological key; a comparison heap gives O(n log n) additional time per recovered word. Detecting structural infeasibility from scratch is possible by an initial §2 earliest-deadline pass without pins. The problem here supplies a structural word in principle.

## 6. A small hand example: the two sides really interact

Take n=7 and block (x,y). Add just a₀≺x and y≺b₀. Label c is entirely free; d and e have windows [3,5]. The other five labels initially have full windows. For example

    a₀  x  d  e  y  b₀  c

is structural. We have A={a₀}, B={b₀}, N={c,d,e}. Propagation gives l_x≥2, r_y≤6, leaving candidate starts 2..5. At k=3 the leftmost two and rightmost two positions each have two eligible labels, yet together their choices are just a₀,b₀,c, a violation of (1). There is no single exterior job stuck entirely in the two pinned positions.

Here m=5, h(0..5)=(0,1,0,1,0,−1). At u=0 the right releases are 1,1,3,3, leaving hole 5. At u=1,2 they are 1,3,3, leaving holes 2,5. At u≥3 only b₀ remains, leaving holes 2,3,4,5. Thus the birth sequence by position is

    (6,1,3,3,0).

The frontier values are 4,4,1,1,1, then failure. Comparing to m−u gives only starts 2 and 5. Indeed witnesses are

    a₀  x  y  d  e  b₀  c,        a₀  c  d  e  x  y  b₀.

## 7. Exact scope and combination

A success is an exact structural witness opportunity, **not** a budget certificate. A negative result excludes the pinned block at that start for every fee and score. For pairs the membership sets are shared between (x,y) and (y,x); internal order and the translated pin window are not. For a longer block the same frontier serves every internal ordering of the same subset that passes its own internal and translated checks.

One can intersect these masks with lower prices such as those from AQUEDUCT. For instance for a fixed ordered pair take the minimum of a valid assignment lower bound only over structurally permitted ranks, rather than over every rank. This can only improve the pinned lower bound. It still need not be the actual minimum fee: the assignment relaxation may make other labels violate the DAG even when some structurally feasible word exists at that rank. In particular none of (1)–(3) asserts the existence of a structural word attaining a separate assignment bound.
