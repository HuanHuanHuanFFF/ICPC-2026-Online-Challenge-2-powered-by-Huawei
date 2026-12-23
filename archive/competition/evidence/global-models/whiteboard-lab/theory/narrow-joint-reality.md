# Very small physical displacement can still require joint changes far apart

The exact-oracle lab's [independent complete budget ladder](../../../structural-discovery/exact-oracle-lab/NARROW-BUDGET-LADDER.md) admits exactly one order on each of seven narrow-calendar inputs at their actual B. Changing just B to the smallest integer admitting at least 2, 16, 256 or 2048 orders gives four separately labeled artificial choice tests on these same original ingredients. We independently checked the archived input hashes and recomputed actual calendars/DAG, original C, G, R and scores on **15,055 distinct complete words across the seven source graphs**. At the original B all 7 have precisely one feasible word. In three of them B is 17 above the true minimum; calling those three literally C=B would be incorrect.

From the original sole feasible root, at the four artificial levels an exact optimum always has maximum physical job displacement **at most one** on all seven graphs. At the roughly 2048 level it is exactly one on all seven. That allows an arbitrary matching of disjoint adjacent swaps, including separated slots of odd and even parity. A single 3..8 chunk of the earlier same-parity chart cannot do the same thing.

| Minimum desired hard words | 1(original) | 2 | 16 | 256 | 2048 |
|---|---:|---:|---:|---:|---:|
| Feasible chart optima found from minimum root by one old 8-flip chunk | 7/7 | 7/7 | 6/7 | 0/7 | 0/7 |
| Full single-parity cube (both choices evaluated separately) | 7/7 | 7/7 | 7/7 | 5/7 | 3/7 |
| Entire displacement-1 domain | 7/7 | 7/7 | 7/7 | 7/7 | 7/7 |

At the highest artificial cap, original ingredient sums/complete-source scoring give 0.99052 cumulative point room above the old reference (across seven levels, not a leaderboard score). The best one-small-chart words leave 0.35026 of that on the table. All **62/62** newly acquired adjacencies in the selected exact optima are individually present somewhere among those actual affordable small-chart words. Even told which adjacencies matter, the sum of maximum simultaneous new adjacencies in one such word per graph is only **23/62**. At the ≥256 level the analogous numbers are 51/51 and 21/51. This is a real representational obstruction on these inputs, not a problem of finding a rare single new edge.

A higher initial score need not improve reach in the same fixed small chart. At the ≥16 N18 narrow-0 level, the preceding ≥2 optimum starts +0.00416 actual points above the original minimum root. From the minimum root the same 8-chart family reaches the exact ≥16 optimum; from the better previous winner every such word misses by at least 0.06614. At ≥2048 the previous winner generally helps (7/7 previous-root end gaps shrink; see all records rather than extrapolating this single reversal). These are deliberately narrowly calendared, **modified-budget** results with all settings visible. Neither proves that the same close-displacement structure exists on ordinary strong wide-calendar instances or that an optimizer can find that member without complete-menu information.

[Per-graph full records](../raw/narrow-offset-transfer-records.json.gz) · [aggregate](../raw/narrow-offset-transfer-summary.json) · [source-only protocol and reproduced original graph conditions](../tests/NARROW-OFFSET-TRANSFER.md).
