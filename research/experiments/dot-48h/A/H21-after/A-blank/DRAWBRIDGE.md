# DRAWBRIDGE: moving one prescribed word through every feasible start

Pure hand proof after H14. We impose a precedence DAG and closed absolute rank windows on n distinct unit jobs. A fixed ordered list U of h jobs must occur consecutively. No hard fee filter is imposed. This note strengthens the feasible-start test in ALLGAPS.md by coupling the **witness orders** at all feasible starts.

## 1. The simultaneous bridge property

List all structurally feasible starts as

    t₀ < t₁ < … < t_k,       d_i=t_{i+1}−t_i.

There can be holes. For example, with five slots, a free two-job word and another task fixed at slot 3, the only starts are 1 and 4. A claim of connectedness by single-job shifts of U alone would be false.

There is a fixed exterior prefix P, a fixed exterior suffix Q, and a partition of the other jobs outside U into disjoint groups D₀,…,D_{k−1}, with |D_i|=d_i. Each D_i has two internal orders L_i and R_i. Every following concatenation is legal:

    P   L₀ … L_{j−1}   U   R_j … R_{k−1}   Q          (0≤j≤k).     (1)

The start of U is t_j. From witness j to witness j+1, nothing changes outside the local replacement U R_j → L_j U. Thus each job in a group crosses U **exactly once**, regardless of other gaps. With d_i=1 this is an ordinary swap of a block and one job. With d_i>1 the two internal orders L_i,R_i must differ: if identical, one can insert U at every intermediate cut of that group. Each outside job would stay at one of its two legal ranks, U's jobs would be between their legal ranks, and every crossing job is incomparable with U. This would contradict consecutiveness of the feasible starts.

In particular, on each maximal run of consecutive feasible starts there is one common exterior permutation into which U can be inserted at **every** start of that run. Conversely two insertions into a common exterior force every intervening insertion feasible. Hence these runs are exactly the maximal common-exterior start intervals, not merely intervals obtained from individual task windows.

## 2. A matching fact and one-sided preservation

Propagate releases forward and deadlines backward along the DAG. Unit strict inequalities may be used; we only need both endpoints nondecreasing on every precedence. This does not change the legal orders.

For intervals of jobs and an arbitrary specified set K of slots, a matching covering those jobs exists iff for each physical interval [a,b] the number of jobs with their **whole** windows inside [a,b] does not exceed |K∩[a,b]|. To prove sufficiency, take any subfamily and split the union of its physical intervals into consecutive components. Each of its intervals lies inside one component, so the inequalities summed over components give the matching condition. This also catches a window containing no allowed slot. With as many jobs as slots the matching is bijective. If both endpoints are monotone along precedences, any inverted comparable pair may be swapped to respect both windows; this strictly decreases the sequence of topological labels lexicographically. Alternatively take the least deadline among released jobs, breaking ties by a topological order. This usual interval-matching greedy is feasible whenever a matching exists, by exchanging the first chosen job with its later copy in a matching. An unscheduled predecessor would also be released and would win the comparison, so the result is topological.

**Preservation lemma.** Fix any legal schedule Y at a later feasible start t′. At **every** earlier feasible start t one can preserve the entire suffix of Y after U in its original slots. Reversing the order gives the corresponding preservation of an earlier prefix at any later start.

Let T be the t′−1 jobs before U in Y. Use the slots

    K = [1,t−1] ∪ [t+h,t′+h−1]

for them. Cap the deadlines of all outside predecessors of U at t−1. Those jobs all belong to T, and their modified intervals are nonempty because some schedule at t is feasible. The cap preserves monotonicity: it applies to an ideal. A job of T cannot be a successor of U, as witnessed by Y.

For [a,b] with b<t′+h−1, any job of T now confined to this interval is assigned within it by an arbitrary legal schedule at t. That schedule leaves exactly the slots of K available there, proving the count. If b≥t′+h−1, every confined job has release at least a. In Y it is assigned between a and t′−1; there are at most max(0,t′−a) such jobs. The t′−1 increasing slots of K are each at least their own rank within K, so at least this many are in [a,b]. This argument does not need Y to respect the modified deadlines.

Thus the jobs of T fit topologically into K. Insert U at t and keep the suffix of Y fixed. All crossing precedences hold: T is an ideal, the outside predecessors of U were capped, and no successor of U lies in T. This proves the lemma. In particular at any two feasible starts one may obtain nested before-sets, even when the starts are in different runs.

## 3. Fixing both sides and filling the strip

There is a stronger gluing statement. Suppose two legal schedules at t<t′ have before-sets S⊆T. Keep the exact prefix on S from the earlier schedule and the exact suffix after U from the later one. Then these two exteriors simultaneously admit **every globally feasible** start s between t and t′.

The remaining d=t′−t jobs D=T minus S are incomparable with every job of U: each crosses the entire block between the two schedules. Use

    K_s = [t,s−1] ∪ [s+h,t′+h−1]

for D. All crossing precedences are automatic because S and T together with U at the appropriate boundaries came from legal prefixes. Within D the propagated windows are still monotone.

For interval Hall consider the strip [t,t′+h−1]. If [a,b] lies inside it, any globally feasible schedule with start s places jobs confined to [a,b] in exactly the available slot set there, proving the inequality. If [a,b] reaches beyond both ends, the inequality follows from |D|=d. For one reaching across the left end only, use the earlier schedule: D then lies entirely at or after t+h, so the number of confined jobs is at most the capacity through b of [t+h,t′+h−1]. Moving the hole from t to s only increases this prefix capacity. For one crossing the right end only, use the later schedule symmetrically: D lies no later than t′−1 and moving the hole left from t′ only increases suffix capacity. Intervals completely to one side have no confined jobs by the corresponding witness. This proves the matching, so D can be placed in the strip as claimed.

## 4. Simultaneous construction

Start with any witness at t_k. Apply §2 successively to obtain witnesses at decreasing starts with nested before-sets S₀⊆…⊆S_k. Put D_i=S_{i+1} minus S_i, keep the initial prefix on S₀ and the last suffix outside S_k and U. By §3 there are orders of D_i in each of

    [t_i, t_{i+1}−1]       for L_i,
    [t_i+h,t_{i+1}+h−1]   for R_i.

Choose them independently. Every S_i is an ideal, so the order of the groups respects every cross-group precedence. Each group is incomparable with U. Each job in (1) is in exactly one of the already checked slots, so these independent choices coexist. This proves (1).

After feasible starts are known, preparing the witness chain takes O(n² log n+M) elementary work: compute the predecessor closure of U and a topological order once, and do at most n interval matchings of at most n jobs with deadline and release queues. The strip matchings total only 2Σ_i d_i job occurrences. Ties use the global topological ranks; do not rescan all DAG edges at every matching. Formula (1) needs only O(n) job labels once built. Copying out every full witness costs O(n²) in the worst case. Feasible starts can independently be obtained by pinning the word and doing the same matching test at every start with both the outside predecessor caps and successor releases, or with ALLGAPS.md. A word reversing an internal precedence or with a forced outside intermediate must be rejected.

## 5. Sharp width for moving between starts

Measure a step by the number of jobs outside U that change side relative to the word; this is **not** physical arc distance. At one fixed start, any two legal orders are connected by legal transpositions of outside jobs. Indeed pin U at that start and repeatedly exchange consecutive +,− among the unsettled slots toward the target, as in ZIPPER.md. Each transposition changes at most two sides. Between starts use (1), crossing exactly d_i jobs per bridge.

Consequently all orders containing U are connected by steps of side-change width at most max(2,max_i d_i), with the empty gap maximum taken as zero. Every path from the earliest to the latest start must cross every gap in net before-set size, so max_i d_i is a lower bound and the bound is exact whenever a gap is at least two. Width two may still be necessary when the feasible starts form a single consecutive interval. With n=4 let U be a singleton, let U and a second job v both have windows [2,3], and let the other jobs a,b have full windows. There is no DAG. The possible before-sets are {a},{b},{a,v},{b,v}. Width-one links cannot change which of a,b is first.

None of these paths is guaranteed to respect a hard C limit. In particular one may not infer a connected budget-feasible search space by applying this result before the budget check.
