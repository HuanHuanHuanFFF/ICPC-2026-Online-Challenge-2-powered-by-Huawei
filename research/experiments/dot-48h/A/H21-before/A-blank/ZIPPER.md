# ZIPPER: a canonical exchange corridor between any two structural orders

Hand proof after H14. **No experiment or new code.** Two orders P,Q need only obey the same DAG and closed integer rank windows; either or both may exceed the hard fee budget. The corridor below is produced by a particular exchange rule, not by an observed search history, and is independent of tie choices in that rule.

Main result: a layered acyclic graph with at most **125,500 states and 251,996 transitions** at n=500 represents the entire corridor, with one path per distinct order. The graph has exactly additive ordered-pair fee, actual directed adjacency quality and risk. Construction, minimum fee and any fixed linear combination of these three totals take O(n²) time. All graph paths automatically obey the DAG and windows. The hard budget and nonlinear score jointly need additional work.

## 1. A monotone swap and its exact path length

Given a current order and target Q, mark each slot + if its current occupant must move right, − if it must move left and 0 if already in its target position. Remove the zero signs only for choosing a pair. Unless all slots are fixed, the first remaining sign is + and the last is −. Choose any consecutive +,− in this reduced list. Let their **original slot indices** be l<r, their jobs x,y and d=r−l. Swap x and y.

Every intervening slot already contains its target job. The target of x is strictly to the right of l and cannot be any of those intervening positions, so is at least r. Likewise the target of y is at most l. Thus neither job overshoots. Their intermediate ranks stay inside the two-parent rank envelope and hence their windows. Their mutual pair and all their pairs with the intervening fixed jobs reverse to agree with Q. These are all changed pairs, so no common precedence can be lost and no pair can be flipped twice. This gives the exchange connectivity lemma in ALLGAPS.md with a shorter, two-endpoint proof.

Write F=Σ_i |position_P(i)−position_Q(i)| and K for the number of unordered pairs whose orientations differ. One swap drops these remaining distances by 2d and 2d−1. Hence there are exactly

    E=F−K events,         Σ_e d_e=F/2.

Moreover this is the minimum number of exchanges among paths introducing no new disagreement relative to Q. For such an exchange all 2d−1 flipped pairs were disagreements, while the foot distance can decrease by at most 2d. Thus F−K can decrease by at most one in a step. The claim is not a lower bound on paths allowed to create new disagreements.

This need not be a budget-feasible path. For example n=3, DAG 2≺3, all windows full, O=(1,2,0), p_i=q_i=L₀=1, B=10. The structurally legal orders 123, 213, 231 have fees 10,11,10 respectively. The two affordable orders do not differ by a single transposition, so even the graph of arbitrary feasible two-job swaps can disconnect under the budget.

## 2. The events are canonical up to disjoint commutations

An event covers the **closed interval of slots** [l,r], including every fixed slot in between. Distinct events simultaneously enabled by the rule have disjoint intervals: +,− occurrences cannot overlap in the reduced sign list, and every interval covers only zeros internally. Once enabled, an event remains enabled until performed. No other available operation can touch its interval, so the signs, endpoint jobs and intervening fixed jobs on that interval persist.

Any complete execution must eventually perform a specified currently enabled event. All preceding events are disjoint from it, so it can be moved to the front by pairwise commutations. Induct from the residual order. Thus all complete executions use the same events and differ only by commutations on disjoint intervals. Conversely two consecutive events in an execution on disjoint intervals can be interchanged: the rule's test depends only on the covered interval, including endpoint jobs and all interior signs.

Record any one full execution and order earlier events before later ones whenever their intervals intersect. Take the transitive closure. Equivalently, for each slot t keep the chronological chain L_t of all events whose interval covers t. Every linear extension of the resulting event poset is an execution: an extension is reachable by commuting adjacent incomparable events, which are disjoint. Every execution is a linear extension by the preceding commutation proof.

It follows that the intermediate orders obtainable by the rule are exactly the **ideals** of this event poset, executed in recorded order or any extension. Each has a unique resulting permutation, since disjoint commutations preserve results. Distinct ideals have distinct orders: the endpoint pair of any event in their difference changes orientation in precisely that event of the complete execution and never otherwise.

The corridor is not defined by allowing all inversion-monotone swaps of arbitrary spans. For P=1234, Q=4321 the rule must swap the middle pair first, then the outside pair. Swapping the outside pair alone is also monotone in rank and pair disagreement, but the rule excludes it because its interior was not yet fixed.

## 3. Layered graph of all ideals, with at most two successors

Layer t for slot t has stages h=0,…,|L_t|. Stage h means selecting exactly the first h events covering that slot. Store its occupant J_t(h), the actual job in the recorded execution after these h events on the slot. An event passing through an already fixed interior slot contributes a **new stage with the same occupant**; do not erase the stage when testing dependencies.

Between slots t and t+1 let C_t be their common events, in chronological order. These are precisely the intervals spanning this boundary. Connect two stages if they select the same number of events in C_t. Because both select a prefix of the same list, this means selecting the same common events.

A path is equivalent to an ideal. For any event, these neighboring equalities identify its bit throughout the consecutive interval of slots it covers. Each slot imposes the prefix constraint along its own chain, exactly the whole poset condition of §2. Conversely any ideal gives the required stage at every slot. All initial and final stages are free: a path begins in any state of layer 1 and ends in any state of layer n. The case n=1 has one state.

The transition graph is sparse. Between two successive common events (including before the first and after the last), an event on t alone among these two slots must end at t: its right endpoint is t, with its old occupant marked −. **After this swap, the incoming job now at t either still needs to move right (+) or is at its target (0).** It cannot become a − job permitting another such event without a change spanning the boundary. Thus at most one exclusive event can occur on that side of this gap in C_t. Symmetrically at most one event can affect t+1 alone, since its new occupant is − or 0 after an event starting there. Therefore each common-prefix count gives a complete bipartite transition of size at most 2 by 2.

There are exactly n+Σ_e(d_e+1)=n+F/2+E states. There are at most 4Σ_{t=1}^{n−1} (1+|C_t|)=4(n−1+F/2) transitions. Since every d_e≥1, E≤F/2. Further F/2 is total rightward movement from P to Q; across boundary t at most min(t,n−t) jobs can move right. Thus F/2≤⌊n²/4⌋. These give the numerical bounds in the introduction. Passive stages have already been included.

## 4. Exact objective on the graph

At an event e exchanging x,y around the fixed middle M, the cost increment is

    Δ_e = O_y p_x − O_x p_y
          + (O_y−O_x) P(M) + (p_x−p_y) O(M),

where P(M) is the sum of p, not a parent name. The event's endpoint jobs and all jobs in M are the same whenever it is performed. No outside pair changes. Thus the increment is independent of the chosen ideal. Equivalently each inversion belongs to exactly one event. This is the crucial distinction from TIMECUT.md, whose general recorded slot events can carry genuine quadratic fee interactions.

Choose one owner slot, e.g. l, for each event. At each stage store the cumulative Δ of the selected events owned there, adding zero for all other covering events. Then

    C(path) = C(P) + Σ_t ownerCost_t(h_t),
    G(path) = Σ_{t<n} S[J_t(h_t), J_{t+1}(h_{t+1})],
    E_risk(path) = Σ_{t<n} R[J_t(h_t), J_{t+1}(h_{t+1})].

Every quantity is exactly additive as a state or transition value. One forward dynamic program, with backpointers if wanted, gives the global optimum in this corridor for any fixed linear combination. In particular, minimizing the actual integer cost determines exactly whether the corridor contains an affordable order and recovers one when it does.

To construct the graph, keep nonzero slots in a linked list and a worklist of enabled adjacent +,− pairs, checking stale entries if necessary. Deleting newly fixed slots and updating neighboring pairs requires O(1) list operations per event. At an event scan its d+1 slots to append their stages and collect M totals. For each appended stage record whether this event also covered the next and previous slots, so common-prefix counters can be merged directly along each boundary. Total time and storage O(n+F), excluding input parsing, verifying the two parents if needed and monolithic score tables. A linear DP takes the same time, with the transition count of §3. The complexity is worst-case quadratic, not a measured wall time or a claim that every pairing improves.

For positive U=Q_base+G and fixed U₀>0, ν≥1/B, an upper bound on the log objective log U−.002 E_risk−C/B over affordable corridor paths is

    log U₀−1+(ν−1/B)B
       + max_path [U/U₀ − .002 E_risk − ν C].

This uses the additive DP. If the maximizing path is affordable and positive its certified log gap is U/U₀−1−log(U/U₀)+(ν−1/B)(B−C). Otherwise the bound remains valid but one must not return an unaffordable winner. A nondominated frontier in (C,−G,E_risk) per state is exact but may be large. A single linear score does not solve the budgeted nonlinear problem. The structural and fee claims do not depend on the tangent or on a positive numerator.

## 5. Exact expressiveness: the 321 boundary

Let H be the partial order of all pair orientations common to P and Q. The corridor is contained in the linear extensions of H. It equals **every** linear extension of H if and only if the target ranks read in P order avoid the pattern 321 (three jobs appearing in opposite orders in the two parents). The comparison here is to H alone, before unrelated constraints.

If there is no reversed triple, the disputed partners of each job all lie on one side of it in P. Otherwise one disputed job on each side, with the center job, would form a reversed triple. Thus in any order extending H, each job lies within its parent rank envelope. For any such desired extension T, transform P into T by adjacent swaps correcting only inversions relative to T. Every reversed pair is a disputed pair of P,Q. The left job x still has at least one pending rightward crossing toward Q, and the right job y still has a pending leftward crossing, because each job's disputed crossings have just one direction. Their current signs are +,−, and physical adjacency suffices for the rule. Hence the entire path to T is admitted.

If a reversed triple exists, its middle job has some disputed predecessors in each parent. Its earliest possible position in H is one plus the number of common predecessors, strictly earlier than both parent positions. This position is attained by ordering those predecessors first, then the job, then completing topologically. No rule path leaves the parent envelope, proving strict containment.

In particular, take two disjoint chains A and B and parents AB, BA. The corridor contains every stable merge. Its quadratic work is order-optimal for general dense adjacency data in an entry-query model: every cross-chain pair can occur as an adjacent link, so on a zero-profit input any unqueried such link not in the returned order could conceal a strict gain.

As a concrete pure-budget fusion, use n=4, chains 1≺2 and 3≺4, full windows, O=(1,0,0,1), p_i=q_i=L₀=1. Both 1234 and 3412 cost 9. At B=8 their corridor contains and recovers 3124, which costs 8. Its links 3→1 and 2→4 need not be present in either parent. The assertion is about this specific family, not the existence of an affordable order for every two-parent choice.

