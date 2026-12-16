# CROSSWIND: exact physical word length on any three unequal chains

Pure hand proof, after H14. The family is all stable shuffles of three independent nonempty chains A,B,C of lengths a≥b≥c, not all equal. No additional windows or budget filter is imposed. PINWHEEL.md covers equal lengths. A physical tariff sums arbitrary functions of consecutive job words of lengths up to k, with the same prices at every start. Write h=k−1 and D_XY(i,j) for the directed pair coefficient of X_i before Y_j minus that of Y_j before X_i. For the contest fee this is O_{X_i} p_{Y_j}−O_{Y_j} p_{X_i}.

## 1. Formula

Assume the original fee is nonconstant. The shortest exact length k is one more than

    max( c+1,
         [D_AC is not identically zero] · ceil((b+c)/2),
         [D_BC is not identically zero] · ceil((a+c)/2) ).       (1)

Thus if some B and C job have different ratios, the answer depends only on the longest and shortest lengths. Even at width three a large physically necessary word is possible. It does **not** follow that optimization itself requires such a word: e.g. a three-count state already gives the exact incremental fee.

The same formula applies to an arbitrary nonconstant pair objective except for one case: if a>b=c, D_BC=0 and

    D_AB(i,j) = −D_AC(i,c+1−j)         for every i,j,             (2)

the shortest h is c instead. This exception cannot apply to the original nonconstant fee.

## 2. Necessary inequalities and the one exception

We use OCCULT.md: a job with d incomparable jobs has just one hidden-history core if d>2h; two such jobs with at least h common incomparable jobs must have D=0. In particular h<c forces all cross differences to vanish. At h=c, if b>c, the same is true because even the smallest incomparable neighborhood has size b+c>2h.

If h=c=b<a, B and C jobs still have a single core, giving D_BC=0. Each A_i has a core at a single cut of its two visible chains B,C, of size 2h. Index the core by the count t of B jobs in the first h. Write Q(i,t)=f_i(t)−f_i(t−1) for its free first differences. For squares varying A_i,B_j, the common h-context is the whole C chain. Inserting B_j increases the core's B count from j−1 to j. For squares varying A_i,C_j the common context is the whole B chain, and inserting C_j drops the B count from c+1−j to c−j. Thus the exact equations are D_AB(i,j)=Q(i,j) and D_AC(i,j)=−Q(i,c+1−j), proving (2) necessary and sufficient by OCCULT. With original products, D_BC=0 makes every B and C job have one common ratio. For fixed A_i all its differences against those jobs then have the same weak sign, so (2) forces them all to vanish.

Now suppose h>c. If b+c>2h then b>h and the two neighborhoods of an A job and a C job have sizes b+c and a+b, both >2h. They have b common incomparable jobs. Thus D_AC must vanish. Likewise if a+c>2h, the two neighborhoods of a B and a C job have sizes a+c and a+b and they have a>h common incomparable jobs. Hence D_BC must vanish. This proves every lower bound in (1).

## 3. Direct compact pricing, no history table

For h>c all A,B terms are priceable: delete C, use an exact two-chain physical link tariff on the projection, and realize each projected link by a word of its endpoints and only intervening C jobs. The word length is at most c+2≤h+1. A concrete projected formula is given below.

For A,C terms it suffices to assume b+c≤2h. Up to a fixed constant their contribution is

    Σ_{C_j} V(i,j),      V(i,j)=Σ_{r=1}^i D_AC(r,j),

where i counts A jobs before C_j. Consider a maximal run of B,C between consecutive A jobs, allowing the start and finish as boundaries. Its i is fixed and known from **either** adjacent A label or the corresponding endpoint. Call the global position in the order obtained by deleting A the visible clock. There are b+c≤2h visible positions.

Price each C_j in the following three ways:

1. Give V(i,j) to each C_j among the first h slots of its run. This is physical: read the word from the preceding A_i up to C_j, of length ≤h+1 and with no internal A. A prefix run has i=0 and gives zero.
2. If the run has at least h slots, use its first h letters and the preceding A. **Subtract** the V values in these h letters that are at visible times strictly after h.
3. Also in every run of length at least h, use the last h letters and the following A. **Add** the V values in these h letters at visible times strictly after h. Use a suffix price for the terminal run.

The clock is available in both corrections: a visible h-word containing any C also contains a B since c<h. The B and C subscripts determine both visible counts and hence every visible time in the word. If there is no C the correction vanishes. Endpoint h-word prices are physical as well, by subtracting words with one extra predecessor or successor from all occurrences.

A run shorter than h needs only step 1. In a run of length at least h, every job not in the first h letters occurs after visible time h, and every job after that time is in the **last** h letters of its run since the entire visible order has length at most 2h. Thus the two corrections count every such C exactly once, including a run of precisely h. Reflection with the roles of A,B exchanged gives the B,C terms when a+c≤2h. No such interaction needs pricing if its D table vanishes. This proves sufficiency in (1).

For clarity, a compact A,B projected link formula is obtained by putting V_AB(i,j)=Σ_{r≤i}D_AB(r,j), and U(i,j)=Σ_{t≤j}V_AB(i,t). Every maximal B run in the projection, from B_l to B_r after i A jobs, contributes U(i,r)−U(i,l−1). Charge the negative term at the A_i→B_l transition, and the positive term at B_r→A_{i+1}. Initial and terminal runs use the known count 0 or a. A projected last-B charge is recoverable as a physical suffix of B_r followed by only C jobs, length ≤c+1≤h. This includes all boundary cases.

The formulas use O(n²) prefix tables. On an order given with chain-count prefixes, each correction uses a consecutive range of C indices, so its V sum is available in constant time. The projected links and run starts/ends can all be located by a scan. The complete tariff can therefore be evaluated in O(n) time after preprocessing, without a dictionary of all local words. This is a constructive complexity bound, not a speedup claim over computing C directly.

## 4. A broader sufficient condition

For a general poset, a single job i has visible set I_i of incomparable jobs, size d. Suppose some z∈I_i always has visible rank between d−h and h inclusive in every extension of I_i. For instance check that one plus z's predecessor count in I_i is at least d−h and d minus its successor count there is at most h. Then arbitrary pair terms of i against I_i admit a physical (h+1)-tariff.

Take maximal runs of I_i jobs. Each run is entirely before or entirely after i, and its side is revealed by either neighboring outside job: an outside job is i, a known predecessor or a known successor. Include start and finish as appropriate. Up to constants the contribution sought is a sum of fixed weights of the visible jobs occurring after i. Use the same three charges as §3, correcting only runs on the desired side, with "after visible time h" replaced by "strictly after z." The rank bounds guarantee the first h of every long run cover everything through z in that run, and the final h cover everything after z. Any h consecutive visible jobs determine which of them are after z: if z is absent it cannot still be ahead of those h jobs because its rank is at most h. Thus the corrections are physical. For d<h direct pricing from a neighboring outside job suffices.

Independently, a pair i∥j with fewer than h common incomparable neighbors is always priceable: project out exactly those common neighbors, apply TRIDENT §3, then realize projected links by words with only deleted jobs inside. Consequently one may cover a general pair table by these two rules whenever each nonzero incomparable difference has either such a short common neighborhood or an endpoint with a visible marker z as above. This is a sufficient test; the full necessary and sufficient system remains OCCULT.md.
