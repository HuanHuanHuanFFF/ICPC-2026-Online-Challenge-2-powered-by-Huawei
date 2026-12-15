# D07 · Dependency-closed interior partitions on crossing131

**Decision. The new family passes the reachability test. Its paid score advantage fails the robustness test.** Keep the parent unchanged and pivot. Only one supplied case has the native gate open. Neither expanded method remains positive under omission of each capture seed on that case. The broader ungated diagnostic is negative. No candidate was frozen or announced.

## Hypothesis and search state

The parent forces an arc between two anchors. Its split and short endpoint expansions cannot freely decide which interior tasks cross. I predicted that a search over closed interior partitions could expose better repaired routes and that counting all unseen order changes could distinguish those opportunities.

For old endpoints u,v at l,r and oriented anchor pair x,y, assign each interior job to a stable left list A or stable right list B. Emit A, x, y, B. The scan starts with successors of u banned from A. Sending a job to B bans its transitive successors from A. Predecessors of v cannot go to B. Endpoint comparability is screened by the parent. Thus A is a down-set in the interior and no predecessor in B can be left behind. Dependencies outside the interval keep their order. The fixed-position left list checks windows immediately. The piece consisting of the two anchors and the right list can start anywhere in the intersection of its window interval with the possible final lengths of A. This permits arbitrary alternation within the original interval.

An assignment to A inverts the appended task with u and all previous B jobs. Assignment to B inverts it with v. The sum of the corresponding cross products, including the possible anchor inversion, gives the exact cost difference. Partial ranking also tracks the parent's predicted seam damage and its anchor novelty. A beam retains eight states per layer, up to 128 on intervals with at most twelve interior jobs. This is a restricted search and can prune good partial assignments.

- N uses the native split sweep.
- E keeps all native options and adds completed nonmonotone partitions. It uses the native ranking. For the new assignments the number carried is the smallest mismatch with a contiguous split, equal to total A minus the largest prefix difference between counts of A and B. Native proposals retain their original bonus.
- W ranks the same pool as E. It replaces the anchor novelty count by the full count of inversions absent from the accumulated history. For every new A job, count earlier B jobs that have never followed it. On the native sweep incrementally add or remove the affected counts as the split moves. The history transpose is updated on observation. W pays its update time. All proposals still pay the forced bond's full edge damage. No fitted ranking or gate changes were used.

The expanded frontier consumes no additional random draws. Competing proposals inherit the same offset for their sampled anchor. The implementation is in expand07.inc and mod07.py. The isolated diagnostic source paired07.cpp includes snapshot, timing and replay code. live07.cpp integrates the search only for short tests under the original gate.

## Correctness and preserved state

proof07.log reproduces 24 distinct native outputs for the supplied twelve-job witness, none reversing e and f. The expanded scan visited the requested order once among 89 nonmonotone completions. Only reachability was asserted. No witness scores were used for design or selection. On a checkpoint from each of 13 capture files, the AUDIT build independently materialized 84,060 candidate evaluations, checking full legality, exact cost delta and the appropriate novelty count.

snap07.py records actual pre-jump crossing131 states in short 902 ms target runs. Native captures retained the exact family gate. Five seeds on chains produced 135 complete score-jump calls. The remaining eight benches had no calls with that gate. The **separate ungated diagnostic** forced mode 2 only for collecting trajectories on those eight inputs. It produced 178 calls, including a no-move checkpoint. It does not estimate native transfer on those inputs.

The captures preserve every observed permutation and the observation count at each checkpoint, earlier accepted bonds, current route equal to the incumbent, cheapest route, last price reference, price, multiplier, record, epoch state, RNG seed and noise index. Replay rebuilds witnessed and attempts in sequence. It checks the history hash and effective price and neighbor fingerprints, then matches the native jump's endpoints, resulting permutation hash and RNG exit state. The anchor sequence hash, trial count and post-discovery RNG must match within each triplet. The checks use 7–109 prior observations for native calls and 5–147 for diagnostic calls. Only two native chosen bonds had been attempted before. Each arm restores history before the next intervention. No previous arm's repaired output is imported.

An independent reachability check in reach07.py enumerates both endpoint-bundle sizes and tests the resulting legal range of split positions for each selected order. E chose 78/135 orders outside every native split and endpoint choice for the same bond, W chose 79/135. Of these, 23 and 24 respectively kept the native winning anchors. Including changes of anchor, E changed 90 native jump orders and W changed 91. W and E differed on only eight proposals. On the ungated cohort, 102/178 and 110/178 chosen orders were outside the native family.

## Clocks and comparisons

See protocol07.md. Three independent repair streams per checkpoint share substreams for parameters and each decision across arms. No repair outcome informs the N, E or W selection. Root nomination and adaptation use each arm's current state. A subsequent ordinary burst restarts from the arm's own exact feasible record. Its random stream is separate from discovery and repair. Every arm gets the same number of ordinary decisions and one terminal blend call. If the active order is over budget, its feasible record substitutes for it in that call. Earlier repair blend checks follow the same phase gate across matched arms.

The fixed comparison uses the native number of repair decisions, with no timing truncation. Identical choices and bonds yielded identical records there. The paid comparison gives each method 12 ms through discovery and repair, with phase normalized to the remaining allowance, then 3 ms reserve for checks and blend. Ordinary bursts use a common fixed 320–639 step schedule with a 90 ms ceiling. No triplet missed either ceiling. The maximum measured repair plus checks was 12.820 ms and the longest ordinary burst 58.409 ms. Adaptation by elapsed time can change results even when the chosen jump is identical. Thus both clocks are necessary.

The table averages the three streams per checkpoint, checkpoints per seed or diagnostic case, then those units equally. Gains are true feasible points above the saved incumbent, including zero gains. These are alternative outcomes at correlated checkpoints. They cannot be summed as a contest gain.

| Cohort and clock | Method | Discovery µs | Repair steps | Repair gain | Post gain | Total ms |
| --- | --- | ---: | ---: | ---: | ---: | ---: |
| Native fixed | N | 128.2 | 198.4 | 0.0045414 | 0.0105067 | 19.986 |
| Native fixed | E | 617.2 | 198.4 | 0.0051380 | 0.0122653 | 20.393 |
| Native fixed | W | 1009.6 | 198.4 | 0.0052447 | 0.0123049 | 20.758 |
| Native timed | N | 127.9 | 419.3 | 0.0069480 | 0.0126712 | 25.964 |
| Native timed | E | 610.2 | 406.5 | 0.0068455 | 0.0127679 | 25.972 |
| Native timed | W | 1009.0 | 394.8 | 0.0065688 | 0.0128686 | 26.018 |
| Ungated fixed | N | 79.3 | 203.3 | 0.0033009 | 0.0116508 | 28.073 |
| Ungated fixed | E | 637.5 | 203.3 | 0.0030847 | 0.0104473 | 28.466 |
| Ungated fixed | W | 928.7 | 203.3 | 0.0030315 | 0.0102554 | 28.890 |
| Ungated timed | N | 79.9 | 359.1 | 0.0042775 | 0.0126681 | 31.831 |
| Ungated timed | E | 633.8 | 346.0 | 0.0037876 | 0.0115547 | 31.781 |
| Ungated timed | W | 928.2 | 338.2 | 0.0036323 | 0.0115291 | 31.814 |

### Capture sensitivity, after the ordinary burst

| Cohort | Checkpoints | E−N fixed | W−N fixed | E−N timed | W−N timed | W−E timed |
| --- | ---: | ---: | ---: | ---: | ---: | ---: |
| native seed 4 | 33 | +0.003433 | +0.003515 | -0.001406 | +0.001818 | +0.003224 |
| native seed 3 | 27 | +0.005191 | +0.004404 | +0.005080 | +0.003741 | -0.001339 |
| native seed 2 | 30 | -0.000153 | -0.000153 | +0.000009 | +0.000057 | +0.000049 |
| native seed 1 | 19 | -0.000384 | +0.000519 | -0.001406 | -0.002410 | -0.001003 |
| native seed 0 | 26 | +0.000707 | +0.000707 | -0.001792 | -0.002219 | -0.000427 |
| ungated wide | 7 | -0.001500 | -0.002942 | -0.001499 | -0.001666 | -0.000166 |
| ungated tight | 20 | -0.000460 | -0.000408 | +0.000571 | +0.001151 | +0.000580 |
| ungated sparse | 31 | +0.000126 | +0.000114 | +0.000042 | +0.000047 | +0.000005 |
| ungated risk | 16 | -0.001497 | -0.002244 | -0.000740 | -0.001081 | -0.000341 |
| ungated mix | 20 | -0.003026 | -0.002831 | -0.000622 | +0.000098 | +0.000720 |
| ungated fixed | 32 | +0.000016 | +0.000016 | +0.000024 | +0.000024 | +0.000000 |
| ungated cost | 20 | -0.003482 | -0.002944 | -0.006139 | -0.006598 | -0.000459 |
| ungated cluster | 32 | +0.000195 | +0.000077 | -0.000543 | -0.001086 | -0.000543 |

Fixed-length native E−N was +0.001759 and W−N +0.001798. Timed repair itself gave −0.000102 and −0.000379. Timed post-burst differences were +0.000097 and +0.000197. The native post-burst leave-one-seed-out ranges were [−0.001149, +0.000569] and [−0.000689, +0.000849]. W−E was +0.000101, range [−0.000680, +0.000461]. For the ungated timed comparison the corresponding E−N and W−N means were −0.001113 and −0.001139, negative under every case omission.

Hindsight is a different quantity. With discovery charged on the native cohort, choosing the best of N/E/W after seeing each post-burst outcome would add 0.003805 over N. Choosing one method per checkpoint by its mean over all three streams would add 0.003095. Choosing by the other two streams and testing on the held-out stream added 0.000616, with an omission range touching zero. These diagnostics are unavailable online. They include timing noise. On the ungated cohort the per-stream oracle added 0.00358934 while the other-stream rule lost 0.000424. means07.tsv and loo07.tsv separate the actual rules and these diagnostics.

The timed arm also changed the repair horizon from about 198 decisions to 395–419 and advanced the phase by time. In 127 native checkpoints E and W chose the same order. Their mean timed W−E was +0.000545 despite zero fixed-work difference. Timing and trajectory variation can exceed the overall effect. Discovery cost alone cannot account for the change between clocks.

### Interpretation

Expanded proposals raised mean native unseen inversions from 227.6 to 276.7 for E and 264.8 for W. Mean changed task links rose from 15.0 to about 19.8. The mean raw jump deficit grew from 0.476 points to about 0.605. W did not produce the greatest average novelty. On the eight changed choices, its mean timed post effect against E was −0.003460. This tiny, selected subset cannot establish causation. E and W also spent more time in discovery, leaving roughly 407 and 395 decisions against N's 419. The apparent fixed-work advantage shrank markedly.

Eight additional short live seeds used only the original gate and a target of 800 ms per solve. On the one enabled case E gained 0.036641 on average with six wins. W gained 0.062700 with four wins. Leave-one-seed-out minima were −0.002703 and −0.005386. A large win can change the conclusion. The primary robustness condition failed even before these additional checks.

## Budget and reproducibility

Every emitted result was verified against the original constraints, cost and nonlinear score. Native checkpoints had maximum incumbent C/B 0.821125. Binding tests were kept separate. All three methods passed all 20 minimum-budget cases with C=B. The fourteen D06 certificates also met the exact nonlinear optimum. Six extra 36-job inputs have independent nine-slot windows with three chains each and mode 2 enabled. Their exact cost certificates use a three-count DP and an independent last-job subset recurrence. Across 60 solves only six selected jumps were expanded. Feasibility is supported, but there is little evidence of effectiveness at binding budgets. The parent's general rescue fallback remains heuristic.

Run python -B validate07.py to recheck the native and ungated logs, 1,878 triplets, 16,902 proposal and result permutations, 24 live outputs, 60 binding outputs, derived means, omissions, and frozen hashes. python -B reach07.py reruns the native-family reachability test. See proof07.log for the witness and candidate-level audit. Native and diagnostic snapshots use native07_*.state and diag07_*.state. runs07_*.log retains each proposal and both records. scores07.tsv contains raw details. The first binding checker stopped on a missing Python math import before its first scored output. bind07.tsv and bind07.log are from the corrected complete run. No official submission was made.
