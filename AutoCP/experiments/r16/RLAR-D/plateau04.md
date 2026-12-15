# D04 · Paired plateau forks

**Drop temporary precedence protection.** At equal decisions its incremental post-burst effect was −0.000163 points per call, with no positive case mean. After six decisions it kept the reversal in 91.2% of active routes, against 29.8% without protection. After a burst the saved record retained it in 57 vs 56 of 648 comparisons. The intervening score loss was not repaid. No production candidate or READY line was added.

## What was captured

The capture hook is between p.release() and p.take(guard) at candidate03.cpp:1361, conditional on a selected proposal. In particular this is after offer() and any intermediate keep() calls. We do not reconstruct the record from the epoch start. Under the 0.82 s diagnostic cap, 66 actual D03 walks produced 1,364 forks across the nine local cases. Each raw04_*.forks line contains the following fields, in order.

- Index, walk, decision, historical guard, prior jump count, witness x and y, changed list length, previous split index, captured RNG seed and noise index, time, price, multiplier, record value, market fingerprint, offer merit.
- Six permutations of length n in order of current, selected proposal, already updated incumbent, cheapest, walk origin and last market reference. The prior witness pairs and changed list follow.

The replay checks feasibility, order, record equality, the price and a fingerprint of the actual losses, scale, slope, quality and both sets of active candidate lists. No guard is pending at the fork. Dead local loop variables and scratch memory that the next search overwrites are not serialized. A shared intervention plan replaces the captured root history and future RNG draws. The initial record is already at least as good as the offered route. One primary fork already has the proposed reversal in the incumbent. No credit goes to an incumbent improvement that occurred before the fork.

## Design

See protocol04.md for the rules set before outcome analysis. The primary sample is 24 uniformly selected forks per case, 216 in total, from 62 walks with 61 distinct record scores. Three randomized continuations per fork give 648 matched triplets. The supplement includes every fork obstructed on all three direct moves. Thirteen of its 72 forks were already in the primary sample. The 275 distinct forks across the two analyses required 2,475 continuations. They are not independent instances.

- **S** keeps the live order. **J** takes the closure. **G** takes the same closure with the temporary precedence, released after the first accepted move or six decisions. All arms start with the same record and cheapest state.
- The next 128 decisions allow no further jumps. We draw one list of five candidate tasks per decision, including three nominations around either endpoint for the first twelve steps. The neighborhood is indexed on the pre-jump order. The focus pool includes changes from either order vs the walk origin. Ranking uses the mean outgoing loss across the two orders plus shared noise. Even the winning root task is identical across arms. It is looked up at its current location. Every arm gets the same tree parameters and joinPair frequency of one in nine. RNG and Gumbel indices restart by captured key, replicate, step and phase. This controls the comparison, rather than replicating the entire original walk.
- After the cold window, call the ordinary end blend if feasible, restart from each arm's own best and run one ordinary D03 burst of 320–639 decisions with its normal dynamic edge rents and final blend. Plan length, initial root, radius draw, goal, move families, and random streams are shared. Ordinary burst nominations adapt to each descendant order as in D03. There are no extra jumps. There is no timed market refresh during the two phases. Use the captured reference even if it predates the fork.
- Arm execution order rotates across streams. A reverse-order replay on 27 arms reproduced all non-time trace fields and their 144 improved record permutations. Score checks reconstruct integer cost, g and risk, verify windows and all precedence edges, and recompute the true nonlinear points from the permutations. All saved record gains are over the captured feasible record. Auxiliary tree records count. Zero-gain forks remain in all denominators.

## Primary outcomes

Means per fork, averaging the three streams before weighting cases equally. Values are true points, without multiplying by 25. D gives the same number of scheduled decisions. N truncates each arm to the last completed decision at or before the smallest total search-node count in that triplet. A node is a Search enumeration, plus one for a joinPair trial. Its internal tree also counts. This is a work proxy, not equal CPU cost. T applies the same prefix rule to the minimum elapsed time. All prefixes start at the intervention, and all post prefixes reached the burst. The full burst comparison D measures persistence. The prefixes may omit some final moves or a blend, and are sensitivity checks. Neither truncation reallocates unused time.

| Endpoint | Match | S | J | G | J−S | G−J |
| --- | --- | ---: | ---: | ---: | ---: | ---: |
| 128 decisions | D | 0.001509 | 0.001558 | 0.001488 | +0.000049 | −0.000070 |
| Window | N | 0.001460 | 0.001547 | 0.001478 | +0.000087 | −0.000069 |
| Window | T | 0.001446 | 0.001494 | 0.001398 | +0.000049 | −0.000096 |
| After burst | D | 0.007458 | 0.007385 | 0.007222 | −0.000073 | −0.000163 |
| After burst | N | 0.007059 | 0.007140 | 0.007024 | +0.000082 | −0.000116 |
| After burst | T | 0.006967 | 0.006806 | 0.006722 | −0.000161 | −0.000084 |

Full-path time S / J / G averaged 24.762 / 24.805 / 24.769 ms, including failed decisions and blends. Average node counts were 6793 / 6782 / 6778. Common-time prefixes consumed 24.138 / 24.140 / 24.127 ms. Common-node prefixes consumed 6756 / 6759 / 6760 nodes. Per-arm timing excludes offline restore, common plan preparation, route output and independent verification. All paths including the supplement took 57.746 s summed over the separate short runs.

After the burst S / J / G beat the initial record 371 / 377 / 373 times. G and J ended with identical record routes in 630 of 648 trials. There were 6 G wins and 12 losses. Averaging streams within a fork leaves 5 wins, 12 losses and 199 ties. Even though jumps helped a few forks, the J−S post contrast depends on the work measure. Historically protected forks alone, spanning eight cases, had a G−J post contrast of −0.000012 at equal decisions and −0.000109 at common elapsed time.

### Case and leave-one-case-out means after the burst

The last two columns recompute the contrast excluding the named case. These are D results. balance04.tsv has the full per-case and omission tables for D, N, T, subgroups and endpoints. contrasts04.tsv reports ranges. At equal nodes the G−J omission range was [−0.000149, −0.000028]. At common time it was [−0.000149, +0.000006]. A descriptive case bootstrap for D gave [−0.000310, −0.000038] for G−J. Only nine synthetic cases and correlated snapshots underlie this interval.

| Case | S | J | G | J-S | G-J | Omit case J-S | Omit case G-J |
| --- | ---: | ---: | ---: | ---: | ---: | ---: | ---: |
| mix | 0.013335 | 0.012626 | 0.012132 | -0.000709 | -0.000494 | 0.000007 | -0.000121 |
| wide | 0.009949 | 0.010741 | 0.010572 | 0.000792 | -0.000169 | -0.000181 | -0.000162 |
| fixed | 0.001990 | 0.001990 | 0.001990 | 0.000000 | 0.000000 | -0.000082 | -0.000183 |
| sparse | 0.005145 | 0.005344 | 0.005344 | 0.000199 | 0.000000 | -0.000107 | -0.000183 |
| chains | 0.007419 | 0.007419 | 0.007419 | 0.000000 | 0.000000 | -0.000082 | -0.000183 |
| tight | 0.001343 | 0.001343 | 0.001343 | 0.000000 | 0.000000 | -0.000082 | -0.000183 |
| cluster | 0.005622 | 0.005613 | 0.005613 | -0.000008 | 0.000000 | -0.000081 | -0.000183 |
| risk | 0.011391 | 0.011235 | 0.010979 | -0.000155 | -0.000257 | -0.000063 | -0.000151 |
| cost | 0.010924 | 0.010151 | 0.009604 | -0.000774 | -0.000546 | 0.000015 | -0.000115 |

### Retention

Counts are summed across trials, including repeated arcs in different trials. An offered arc is a directed task adjacency in the proposal absent from both the pre-jump order and the incumbent. A fresh arc is absent from all three. Depot arcs are excluded. Continuous retention below means present in every saved record from the 128th decision through the last blend. It does not imply continuous presence in cur or that an arc caused a win.

| Recorded feature | S | J | G |
| --- | ---: | ---: | ---: |
| Reversal at window end | 17 | 36 | 38 |
| Reversal after burst | 42 | 56 | 57 |
| Reversal continuously retained | 17 | 33 | 35 |
| Offered arcs at window end | 70 | 200 | 193 |
| Offered arcs after burst | 153 | 238 | 230 |
| Offered arcs continuously retained | 69 | 166 | 158 |
| Fresh arcs at window end | 1,913 | 2,151 | 1,977 |
| Fresh arcs after burst | 11,363 | 11,322 | 11,183 |
| Fresh arcs continuously retained | 1,622 | 1,793 | 1,634 |

## Obstruction

For each witness try moving the later task just before the earlier one, moving the earlier one just after the later one, and swapping the two. Deduplicate identical permutations. Test all original input windows and DAG edges on the resulting orders, separately from budget or edge quality. In all04.tsv each digit is 0 for feasible, 1 precedence only, 2 windows only, 3 both. The inverse column repeats this from the proposal toward the old direction. Free means none blocked, mixed means some, sealed means all. The cause rows classify which kind of violation occurs anywhere among the three tests. Counts shown here are forks. Averages within each row give equal weight to represented cases.

| Group | Forks | Cases | Post J−S D | Post G−J D | Post J−S T | Post G−J T |
| --- | ---: | ---: | ---: | ---: | ---: | ---: |
| Free | 132 | 9 | −0.000172 | −0.000199 | −0.000361 | −0.000005 |
| Mixed | 71 | 9 | +0.000057 | −0.000068 | +0.000042 | −0.000133 |
| Sealed in primary sample | 13 | 6 | 0 | 0 | +0.000827 | +0.000063 |
| Precedence alone | 22 | 4 | +0.000032 | −0.000046 | −0.000264 | −0.000203 |
| Windows alone | 50 | 6 | +0.000070 | −0.000082 | −0.000088 | +0.000020 |
| Both causes represented | 12 | 6 | 0 | 0 | +0.000841 | +0.000127 |
| All sealed forks, including supplement | 72 | 7 | +0.000484 | −0.000216 | +0.000905 | −0.000209 |

In the complete sealed stratum J−S was positive in five cases, zero in one, negative in one. The D leave-one-case-out range was [+0.000146,+0.000675]. The G−J range crossed zero. Only 15 fork means favored J over S and 5 favored S. All 13 primary sealed forks tied at equal decisions. Treat the supplemental result as a lead. These events are only 72 of 1,364 selected closures and expose very little aggregate benefit. Most of the direction was easy to undo, with 63/72 free inverse tests.

## A different search state

The follow-up used the same captured routes, with no additional rollout arms and no temporary precedence. For each sealed witness I tested every adjacent-block rotation pivot between the endpoints. Trimming a longer crossing rotation to this interval only shrinks shifts toward original positions and removes reversals. Thus no feasible pivot rules out any one crossing rotation. Of 72, 51 had none. For 33 of those the minimum-failure pivot had a single bad window and no failed dependencies. For 29 of the 51, some equal-length exchange of up to three tasks per side could reverse the witness. The other 22 could use neither tested family. These counts ignore candidate ranking, scan radius and budget. The strongest J−S mean was actually in the 21 with a feasible rotation. Sparse strata do not establish that harder crossings are more valuable.

**Two moving vacancies.** Remove the endpoints, allow each empty slot to move monotonically inward by pulling in a later or earlier task, and reinsert the endpoints in opposite order when the vacancies become adjacent. Tasks skipped by the paths retain their positions. For either direction a partial path needs the hole position and only two possible neighbors, depending on whether the last pull skipped an island. Score the exact changed edges for that label and the inversion cost of crossing the island. At the meeting pay both endpoints' crossings and the pair itself once. The two paths can skip an arbitrary number of fixed islands, with quadratic work in the separation. Unlike a temporary order rule this searches how to move the other tasks.

The first diagnostic mistakenly prevented an endpoint meeting a predecessor or successor's vacated slot. v04b.inc repairs that bound. The corrected solver found feasible crossings in 56/72 sealed forks, 49 with fixed islands. Against all 1,364 preorders it found 1,347 feasible crossings but only 14 better than the chosen closure and zero better than the current route or record. This restriction also forces adjacency although only 908 selected proposals had adjacent witnesses. Exhaustive enumeration at 442 separations up to seven checked 21,568 vacancy patterns, 15,375 legal, with maximum absolute linear-score error 0.00000149.

**Order-free interval control.** A second offline decoder used the positional hull of the current and proposed permutations, optional slack and a 10-color live-set DP. It does not require the reversal or preserve agreed order. It completed 1,158 of 1,364 events. With up to two extra slots of slack, 13 improved cur and none improved the record. It tests one proposed displacement envelope at a time. No benefit justifies production integration.

## Trace and verification map

- capture04.py, capture04.cpp, capture04.log, raw04_*.forks and obs04.py document the hooked solver, full frame and pre-outcome selection. protocol04.md specifies the comparison.
- fork04.inc, fork04.py and generated fork04.cpp are the measurement harness. trace04_*.log stores T rows with id, stream, arm, burst length, hold duration, plan and schedule fingerprints followed by elapsed microseconds, nodes, record index and active reversal per decision. R rows hold improved record permutations and their cost, reward and risk. Record zero is the captured incumbent. The post trace includes an index-zero starting snapshot and two blend checkpoints.
- score04.py, scores04.tsv, analyze04.py, balance04.tsv and contrasts04.tsv contain the primary analysis. persist04.py tracks saved-route continuity and bridge feasibility. barrier04.py tests all pivots. extra04.py reports counts and wall totals. See testvac04b.log, brute04.log, testc04.log for the alternative state checks.
- Run python -B validate04.py for read-only verification. It checks frozen hashes, route components, all 29,700 checkpoint rows and the main case and omission contrasts. The 4,564 R rows are observations, not necessarily unique permutations. Experimental output writers deliberately use exclusive creation. No official evaluation was attempted.
