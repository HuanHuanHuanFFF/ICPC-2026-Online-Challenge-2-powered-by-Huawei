# D05 · Conflict-directed repair on the failed-tree frontier

**Decision. Retire the rejected-transition family.** Explicit displacement repaired otherwise inaccessible intermediate orders. Direct repairs failed to beat any captured record. Subsequent search from the repaired orders produced two distinct immediate wins, both on one case. On the common elapsed budget, repair lost to both direct controls in all nine cases. No new production file, READY entry or submission.

## Observation and design

D04 tested already closed offers. A promising rotation could have disappeared much earlier because moving one task breaks multiple dependencies or a window. The prediction here was that explicitly removing that task, recutting the unresolved connection and choosing the landing jointly would recover value that ordinary legal expansion and D01's generic allowance of two violations both miss.

The sampling frame was 1,975 complete packets of ten consecutive failed D03 probes across nine short runs, with protection disabled, 0.90 s per input. Capture the current route, incumbent, cheapest route, latest market reference, prices and record before the first call. Capture all ten actual roots, random states, search flags and depth caps. All ten used the same current route. The original record never increased inside a sampled packet. Select 24 packets per case without looking at repair outcomes. The sample spans 72 walks and includes 18 packets with no D03 offer. It conditions on the original ten failures. It is not a general sample of arbitrary roots or budgets.

Replay every selected call with the original seed and the market fingerprint checked. The shadow scan in block05.inc runs before the legality decisions. For local rotations it enumerates the geometric domain before bound truncation or the first blocked position stops the scan. This includes counterfactual cuts suppressed by those checks. For remote and bridge attempts it observes geometry before the fast screen and again at the full check. No shadow call consumes RNG. Each replayed root resets the actual entry seed and noise index. Only the post-search offer bookkeeping uses a dummy packet start, since there is no jump selection in discovery. The recorded and replayed post-packet records agree. Repeated hooks are deduplicated by parent and cuts in the short list. A later gate label identifies where geometry would fail if passed through the score filter. It does not say every raw candidate survived score pruning.

For each trial recompute the score before legality with the worst new link provisionally unpaid. Apply the existing lineage tabu, require gain plus 0.965 times positive worst loss at least −0.4, rank with a penalty of 0.04 for each extra broken condition. Track up to six candidates per root. Window offenders give singleton sets, reversed original edges give two endpoints. Their intersection gives all possible single-task covers. Discard empty intersections. An online score bound avoids fully checking low-ranked geometry. probes05 logs store the retained parent orders, cut indices, offending window task or example reversed edge, all candidate cover tasks, full failure counts, score and open arc. Replaying the permutation against all original edges and untightened windows verifies the cover. Stored projections with multiple broken edges can be reconstructed from these orders and cuts.

Of 2,160 trees, 156 had no retained candidate. The other trees supplied 10,803 short-list entries. The first two per root entered the comparison, giving 3,891 attempts with 3,336 distinct packet/projection combinations. Of these 2,440 came from below the root. No missing slot or failed landing was replaced by a newly sampled root.

| Rejection path | Attempted repairs | Feasible landing |
| --- | ---: | ---: |
| Local rotation before window / DAG break | 2905 | 2602 |
| Remote middle-cut screen | 343 | 220 |
| Remote full check | 445 | 443 |
| Bridge endpoint screen | 149 | 57 |
| Bridge full check | 49 | 48 |
| Total | 3891 | 3370 |

The attempted repairs have 1,839 window-only, 1,818 precedence-only and 234 combined conflicts. Using D01's counting convention, 87 exceed its two-violation limit and 57 of those yielded landings. Using raw input constraints, 85 exceed two and 56 yielded landings. A large number of coverable attempts says nothing about the unknown distribution below the pruning bound.

## Explicit carried item

For each retained projection P, lift each possible common offending task x in turn, keeping the better feasible result. Remove x from the order altogether. The remaining n−1 sequence respects every original dependency among retained jobs. Its slots are provisional. If x touches the open link, use the new cut at the deletion site. Otherwise use the surviving open link.

Enumerate a recut of that link with two other cuts in a radius-eight neighborhood, plus distant recuts involving the deletion site. Also allow direct insertion into the open link or relocation when removing x already broke that link. Reject residual rotations that flip an unrelated dependency. For a residual job at position i, inserting after g puts it at i + [i > g]. Its window gives a lower or upper bound on g, or rules out the rotation. Intersect those bounds with x's window and the positions of its predecessors and successors. Prefix and suffix bounds cover unchanged intervals. Search **every** permitted gap in each tested residual order. The variable cost added is P_x times prefix output plus O_x times suffix price. Apply the exact edge changes and linearized score to select a landing, then recompute cost, legality and true score. A valid landing must change x's projected position, break the open edge and keep at least one of the proposed new arcs. Reopening the weakest replacement edge for an ordinary tree allows further completion.

This is a different intermediate representation from D01. For instance, cluster packet 3, root 7, rank 0 put task 273 at 191 outside [215,382] and reversed dependencies from 61, 259, 285 and 434. Lifting 273, recutting the residual sequence and reinserting at 299 resolved all five conflicts while retaining a proposed link. It still lost 0.059921 points to the record. This establishes reach from that projection, not a claim that D01 can never reach the same final permutation by a different path.

## Paired experiment

The common discovery uses the captured ten trees and the original market. Each selected branch has a fixed parent, open root and schedule. The three parent arms each pay the full measured discovery cost. They clear prior lineage tabu and start a fresh completion from the legal parent. The carrier uses the nominated blocked transition on that parent, while both controls may choose another transition at its root. Each gets exactly 20 completion units per retained branch. A tree expansion counts as one. R counts the carried-item scan as one and pays its full actual time. A failed scan also costs one. A common node count understates R's work, so report elapsed comparisons as well. Repeated ordinary or D01 calls fill unspent units using fresh streams. Every active arm uses exactly the same total discovery-plus-completion unit budget per packet, on average 485.56 units. U and V spend the whole budget on direct searches, with the allowance per original root determined by its discovery work and number of retained branches. They do not get the projected moves and do not pay a discovery debit.

- S stays on the original current route with no completion work.
- O retries ordinary completion from the retained pre-transition parents at their open roots.
- D does that using D01's dual expander, including its ordinary fallback, with the same caps.
- R starts from those same parents, forces the blocked move, lifts the blocker and searches from the repaired connection. If the repair fails or effort remains after its completion tree, ordinary retries fill the remainder. They are logged separately.
- U and V use ordinary and D01 dual searches respectively from the original pre-packet state on the original ten roots.

Keep the highest exact feasible nontrivial visited completion for continuation, even when worse than the record. The original start is the fallback. All arms retain the same initial record, with legitimate improvements booked immediately. There is no restart to best before testing that descendant. Give every arm 128 cold decisions with identical root tasks, move families and streams, then the usual blend, a restart from its own record, one matched ordinary burst and final blend. Ordinary burst root ranks adapt to the descendant. Two streams per packet and rotated execution order give 432 paired observations per arm. The same cases, origins, archive and deterministic landings recur. They do not supply 432 independent instances.

## Results

Mean exact feasible points above the original record. All failures are zeros. Times include discovery where used, full scan cost, landing validation, timers, completion and failed trials. Common tape restoration, output and post-run checks are excluded. Discovery averaged 2.481 ms, including replay of the ten failed calls. Scores are arithmetic means over streams and packets with all nine cases equally represented.

| Arm | Completion wins | Completion gain | Completion ms | After 128 | After burst | Full ms | Burst gain at common time |
| --- | ---: | ---: | ---: | ---: | ---: | ---: | ---: |
| S | 0 | 0.00000000 | 0.000 | 0.0016574 | 0.0069415 | 23.881 | 0.0068087 |
| O | 4 | 0.00000760 | 3.370 | 0.0017768 | 0.0069328 | 27.125 | 0.0058614 |
| D | 5 | 0.00000427 | 3.889 | 0.0017901 | 0.0070500 | 27.758 | 0.0056760 |
| R | 7 | 0.00002029 | 4.436 | 0.0016961 | 0.0070146 | 28.302 | 0.0053007 |
| U | 7 | 0.00002424 | 1.307 | 0.0017764 | 0.0070947 | 25.232 | 0.0068759 |
| V | 10 | 0.00002088 | 1.608 | 0.0017787 | 0.0072545 | 25.489 | 0.0069188 |

The common elapsed prefix starts before discovery and ends at the smallest arm total among O,D,R,U,V at each endpoint. Credit only completed operations. S has no discovery phase and is a reference. Mean used times at the post endpoint for O,D,R,U,V were 24.863, 24.863, 24.861, 24.885 and 24.875 ms. One comparison in each of O,D,R stopped before entering the burst at this cap. Full bursts all completed. Work-matched prefixes similarly cap summed expansions. They count each joinPair nomination plus any internal tree work. The time cap at completion alone is so short that R never completes the entire packet at that cap. The last column is a throughput comparison, not a substitute for the full persistence comparison.

At equal scheduled decisions R minus O after the burst was +0.0000818, with 10 wins and 7 losses. R minus D was −0.0000354, R minus U −0.0000801 and R minus V −0.0002399. At a common cumulative node count R minus V was −0.0002001. At matched elapsed time R lost to U and V in all nine case means. Removing one case at a time kept R minus V between −0.001803 and −0.000995. Restricting the elapsed comparison to the three parent controls still left R below O by 0.000706 and D by 0.000535. paired05.tsv gives all contrasts, observed ties, case counts and leave-one-case-out ranges.

| Case | O | D | R | U | V | R−V equal time |
| --- | ---: | ---: | ---: | ---: | ---: | ---: |
| mix | 0.0148619 | 0.0142491 | 0.0149837 | 0.0139725 | 0.0143430 | -0.0023306 |
| wide | 0.0212620 | 0.0229572 | 0.0219667 | 0.0234957 | 0.0244557 | -0.0066030 |
| fixed | 0.0003796 | 0.0003796 | 0.0003796 | 0.0003796 | 0.0003796 | -0.0001653 |
| sparse | 0.0004904 | 0.0004904 | 0.0004904 | 0.0004904 | 0.0004904 | -0.0003743 |
| chains | 0.0003264 | 0.0003264 | 0.0003264 | 0.0003264 | 0.0003264 | -0.0001375 |
| tight | 0.0025721 | 0.0025721 | 0.0025721 | 0.0025058 | 0.0025058 | -0.0007975 |
| cluster | 0.0032168 | 0.0033324 | 0.0034059 | 0.0033828 | 0.0033828 | -0.0006331 |
| risk | 0.0121288 | 0.0126257 | 0.0125627 | 0.0121312 | 0.0121639 | -0.0019226 |
| cost | 0.0071575 | 0.0065175 | 0.0064438 | 0.0071675 | 0.0072425 | -0.0015993 |
| all | 0.0069328 | 0.0070500 | 0.0070146 | 0.0070947 | 0.0072545 | -0.0016181 |

## Did an identified obstruction actually matter?

There were 693,058 residual trials, 393,978 nonempty admissible intervals and 37,604,149 scored gap positions on the deterministic first pass. Of 3,370 feasible landings, 2,773 used a second rotation and 2,388 moved the blocker away from its legal parent position. No landing alone beat the original record. Across 432 R trials the selected route came directly from a lift 85 times, from its follow-up tree 119 times, and from ordinary fallback 228 times.

Of seven immediate R record gains, three came from ordinary retries. All four repair-descended gains were repetitions of just two packets on risk. Packet 0 broke 139 → 234, displaced 234 from projected slot 250 to 292, then continued to 281 while retaining 179 → 281. It gained 0.002597 points twice. The record still had that link and 234 at 281 or 280 after both bursts, beating every control. Packet 79 displaced 199 from illegal slot 398 back to 396. The completion earned 0.000292 twice but no proposed link survived and all arms tied after the burst. The two repeated outcomes are not four distinct discoveries.

A conservative footprint requires the record to keep a non-depot proposed seam retained at landing and either have x away from both parent and start positions or keep a new landing adjacency incident on x. Of the 218 post-burst R hits, 93 started the cold phase on a repair-descended completion. Only 11 hits across eight packets retained this footprint, four throughout successive records from the cold checkpoint onward, and three both retained it and beat every other arm. Of the 93, 77 tied the stay arm's record route. These structural checks measure retention. Later search can rediscover the same arcs independently. There is no evidence for a general production gain.

## Limits and verification

All sampled multipliers were 1. Maximum incumbent C/B was 0.941682. Do not transfer these findings to binding budgets. The experiment covers high-ranked single-cover blocked moves in already failed trees under this repair policy, not arbitrary multi-blocker strategies. Direct controls use fresh streams to reduce the mechanical disadvantage of reusing only known failures. Even so this remains conditional on D03's plateau selection.

- snap05.py and roots05_*.txt preserve packet starts. block05.inc, setup05.py, audit05.inc and probes05_*.log preserve the pre-filter detector and parent order for each short-list hit. Gate numbers 0 to 4 follow the first table. Original matrix and constraints remain unchanged.
- protocol05.md records the design. pilot05.log is **invalid for comparisons**. Its D01 globals were not initialized to each root's parameters and its quick display read the selected-route delta instead of the record delta. verifyfirst05.py fixes the parameter wiring. verifyfirst05.log and d01verify05.tsv show identical current, incumbent and cheap route hashes, return status and RNG outputs on 2,160 roots against the frozen D01 implementation.
- repair05.inc, start05.inc and trials05.py produce trials05.cpp. paths05_*.log preserves C selections, L landings, T timelines and R record permutations. Reverse-order replay matched 24 paths apart from timing. scores05.tsv, lifts05.tsv, info05.tsv, summary05.tsv and paired05.tsv are derived data. In scores05.tsv src 1 and 2 are lift and lift-tree origins. strictEver is the footprint at that checkpoint. Require hit=1 before counting it as a success. keptEver checks continuity of that predicate from an improved record seen by the cold checkpoint. attribut05.log gives hit-qualified counts. The exploratory example05.log also counted unchanged records, so use attribut05.log for the counts and example05.log only for the route examples.
- Run python -B validate05.py for a read-only reconstruction. It checks the original constraints and nonlinear objective, recomputes blocker coverage and residual changes, and reproduces 38,016 checkpoint rows, 3,891 attempts and 2,592 arm summaries. The quick option checks frozen hashes, equal completion counts, arithmetic means and omission ranges without decoding the raw routes. No CF evaluation was performed.
