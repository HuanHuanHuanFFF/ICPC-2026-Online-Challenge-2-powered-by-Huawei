# A188: simultaneous extreme milestones and exact forced order

Ignore the fee. Assume a legal order exists and l,r are nondecreasing on every DAG edge (not necessarily strictly). For any down-set A write E(A) for its earliest attainable completion, i.e. min over legal schedules of max rank in A. For an up-set B let U(B) be its latest attainable start, max over schedules of min rank in B.

## Two-sided pinning

Suppose some legal order puts all of A before all of B. Then one legal order **simultaneously** completes A at E(A) and starts B at U(B). In fact take arbitrarily many nested nonempty down-sets A₁⊆...⊆A and nested nonempty up-sets B₁⊆...⊆B. A legal order simultaneously attains **all** these individual optima as well.

Proof. For every milestone A_i tighten the deadlines of its members to at most E(A_i). For every B_j raise member releases to at least U(B_j). Each interval stays nonempty by individual attainability and disjointness. Tightened windows remain monotone by the closure assumptions. A feasible interval assignment suffices: repeatedly swap the slots of a reversed edge. Monotone windows ensure both tasks are still legal, and the word of topological ranks strictly decreases lexicographically, eventually sorting all edges.

Check Hall inequalities on any interval I=[L,R], counting tasks whose tightened windows are contained in I. Those counted originally are unconditionally assigned to I. Any newly counted task x on the early side has l_x≥L, r_x>R, and belongs to a requested set A_i with E(A_i)≤R. Among such A_i choose the largest; **all** newly counted early tasks belong to this set. The same argument on the other side gives l_y<L, r_y≤R for every newly counted late task y, all belonging to the largest B_j with U(B_j)≥L. If one side adds nothing, an individual witness for the other chosen milestone places every counted job in I. If both sides add something, in the original separating witness every added early job occurs before an added late job with deadline ≤R, and every added late job after an added early job with release ≥L. Thus again all counted jobs lie in I. No deficit is possible. Hall on intervals suffices by connected components of any union of candidate intervals. This proves the theorem.

For individual tasks use A_i = {i}∪anc(i), B_j={j}∪desc(j). A legal order placing i before j is equivalent to simultaneous occurrence of i at its individual earliest slot and j at its individual latest slot, **with the former slot strictly smaller**. Consequently every cut between these extrema can separate i from j if any can. This is not an assertion about arbitrary prescribed internal slots.

## Simultaneous all-pairs screening

For each interval [L,R] let h=length−number of original windows contained in [L,R]. Define
    a_i = # { x∈A_i : l_x≥L, r_x>R },
    b_j = # { y∈B_j : l_y<L, r_y≤R }.
Then E_i=max(l_i, max{R+1:a_i>h}) and U_j=min(r_j,min{L−1:b_j>h}). E.g. if a_i>h, completing A_i by R is impossible. Conversely imposing that extreme deadline on A_i yields no Hall deficit: only intervals ending at or after the new deadline can gain, and on each their extra count is a_i≤h. The reverse is symmetric.

The direction i before j is impossible exactly when j∈A_i, E_i≥U_j or some interval has a_i>0, b_j>0 and a_i+b_j>h. Necessity of exclusion in the third case follows by the separating witness argument. Otherwise apply the joint deadline/release restrictions above: one-sided additions are safe individually and two-sided additions are bounded by a_i+b_j. Thus Hall is sufficient, with no optimality assumption on cost.

Counterexample to checking the individual extrema alone: n=4, no DAG, windows i=[2,4], j=[1,3], x=[2,3], y=[1,4]. Orders j,i,x,y and y,x,j,i attain E_i=2 and U_j=3 separately. But interval [2,3] has h=1, a_i=b_j=1. i before j would force all three of i,j,x into two slots.

compass188 sweeps R for each L, maintaining a,b as expiry events and threshold bitsets X[k]={i:a_i≥k}, Y[k]={j:b_j≥k}. For mixed intervals only iterate i with a_i≥max(1,h+1−max b); OR Y[max(1,h+1−a_i)] into the row of exclusions. O(n³ + n³·ceil(n/wordbits)) worst case, O(n²) bits for thresholds besides input and closures. The profile clock is measured, not a bound.

theorem188.cpp tested 26,000 n≤11 synthetic cases with weak and strict monotone windows against independent subset reachability. 1,151,312 distinct ordered pairs, 901,832 attainable, all simultaneous-extrema witnesses and exclusions agree. 753 extra exclusions beyond disjoint extrema and explicit closure; 104,000 two-sided nested sets, 678,632 requested milestones simultaneously attained. See results/theorem188.txt. profile188.cpp columns in results/profile188.txt: n,m,redundant arcs,total endpoint shrink,initial candidates,new exclusions,of which by unary extrema,threshold changes,mixed intervals,row joins,CPU,independent Frame CPU. All unary results matched Frame's separate parking formula. Across 15 development graphs only 40 additional mixed exclusions at .001–.200s per instance, too few to motivate unconditional use in production. The theorem is useful separately from its screening implementation.
