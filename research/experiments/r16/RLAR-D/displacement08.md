# D08 · Retaining a jump's collective displacement

**Archive the hypothesis.** A temporary projection reward kept more of the jump in the active route than removing protection. It did not beat both controls after an ordinary burst. Under simulated timing it lost to no protection on all five native capture seeds. At fixed work it also lost to no protection on average after the ordinary burst. No production integration, trial, freeze or READY entry.

## Design

The three arms use the same immutable crossing131 jump and D07 repair streams. N retains the original bond reward. Z removes that reward. P replaces it with a position potential and allows either anchor to detach. Discovery, direction, jump price, move proposals, rents on previous links, initial repair focus and true record checks are shared. The area near the anchor can still be nominated in all arms. Z removes the direct incentive, not the repair context.

For task i define d_i = pos_jump(i) − pos_base(i), D = sum d_i². On a route p, compute

    raw(p) = sum_i d_i (pos_p(i) − pos_base(i))
    F(p) = clamp(raw(p)/D, 0, 1).

For a zero jump use F=0. The coefficient follows the parent's original update every eight decisions, clamp(4.4 (0.64 − phase), 0, 1.85). P adds coefficient × [F(after) − F(before)] to each branch transition. Clipping limits the incentive for overshooting the jump. The term also applies to joinPair proposal and final acceptance, including the inner repair tree. It is zero in the ordinary burst. No bonus enters the true record value.

Positions are permutations, so sum d_i pos_base(i) = −D/2. A prefix sum of d in the current order yields raw in linear time per expanded node. For a rotation of adjacent lists A,B the change is |B| sum_d(A) − |A| sum_d(B). For an equal-length bridge it is the separation of starts times the difference between sums. For the join, include both extracted jobs' individual shifts and all other jobs crossing extraction or insertion boundaries. proof08.cpp checks these increments by explicitly playing the permutations on 939 saved active orders. The 178,857 cyclic triangle evaluations, 58,672 bridges and 59,017 paired insertions all matched.

## Controls and clocks

The primary set is the original 135 checkpoints from five captured histories of the one gate-enabled input, chains. There are three independent, paired repair streams per checkpoint. The other 178 checkpoints from eight ungated diagnostics are analyzed separately. The history and active market fingerprints, attempts, true incumbent and RNG are restored. The exact native jumped order and post-jump RNG are asserted in all arms. N reproduces every D07 native-method fixed-work repair and post-burst record hash, including on the ungated captures.

Work control runs exactly the captured native number of decisions with phase z/rounds. The simulated time control keeps the identical schedule, with no extension and no phase rescaling. The allowance per checkpoint and stream is the median D07 N fixed-work jump time at this checkpoint plus that stream's scheduled length times the median D07 N time per repair decision at that checkpoint. This calibration was specified before observing D08 outcomes. It never uses a competitor's endpoint.

**Timing is simulated.** The harness measures a full repair, then retrospectively selects a prefix using discovery time and per-decision timestamps held in memory (paired08.cpp:1718,1770). It reuses full-length results or replays a shorter prefix from the snapshot. The original per-step timestamps and state hashes were not saved. validate08.py:30 checks the reported prefix length and time against the cap. The archive cannot independently show that the next decision would have exceeded the cap or that the replay state equaled the original state at the selected step. The fixed-work contrast is independent of this reconstruction. Every comparison has the parent's phase-dependent blend check and a common complete ordinary burst with one final blend. The latter starts from each arm's best. The 3 ms merge and 90 ms subsequent burst reserves were never exceeded. Maximum measured check/merge and burst times were 1.010 and 66.679 ms. Time comparisons are sensitive to scheduler jitter; the fixed-work contrast controls for this. Diagnostic serialization, hash validation and counterfactual replay are outside the simulated online cost.

## Native results

Equal means across the five capture seeds after averaging checkpoints and streams within seed. Gain is the true point improvement over the original feasible record including zeroes. Active is the clipped projection of the repair exit order, and saved is that of the feasible record. The exit order can differ from the record. Bond is the fraction of active orders retaining the forced edge. Fee saved is 10,000 × (C_base − C_post)/B for the record.

| Clock | Arm | Steps | Paid ms | Active | Bond | Saved at repair | Repair gain | Saved after burst | Post gain | Fee saved |
| --- | --- | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: |
| Work | N | 198.37 | 6.982 | .621 | .273 | .0967 | .004541 | .1083 | .010507 | 2.615 |
| Work | Z | 198.37 | 6.950 | .467 | .078 | .0921 | .004705 | .0978 | .010942 | 2.382 |
| Work | P | 198.37 | 7.285 | .594 | .122 | .1012 | .005245 | .1065 | .010730 | 2.179 |
| Simulated | N | 178.29 | 5.963 | .637 | .297 | .0894 | .004061 | .1013 | .010430 | 2.310 |
| Simulated | Z | 178.44 | 5.953 | .469 | .076 | .0876 | .004414 | .0928 | .010684 | 2.111 |
| Simulated | P | 171.57 | 5.963 | .614 | .135 | .0928 | .004314 | .1018 | .010113 | 1.919 |

At equal work P gained 0.000703 over N and 0.000540 over Z during repair. After the ordinary burst P−N was +0.000224 and P−Z was −0.000211. Under simulated timing P−N was +0.000253 during repair and −0.000317 after the burst. P−Z was −0.000101 and −0.000570. Removing protection alone had a small positive mean relative to N, but its simulated-time post-burst omission interval spans −0.000084 to +0.000746. This is not reliable evidence for releasing the bond as a policy.

### Seed sensitivity

Post-burst gains and paired differences. The last two columns exclude the named seed. Repeated jumps from the same input and incumbent are correlated.

| Clock | Seed | N | Z | P | P−N | P−Z | Omit P−N | Omit P−Z |
| --- | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: |
| Work | 0 | 0.0145918 | 0.0131297 | 0.0134923 | -0.0010995 | 0.0003626 | 0.0005543 | -0.0003549 |
| Work | 1 | 0.0154699 | 0.0155577 | 0.0148477 | -0.0006222 | -0.0007100 | 0.0004349 | -0.0000868 |
| Work | 2 | 0.0053226 | 0.0053762 | 0.0050181 | -0.0003046 | -0.0003582 | 0.0003555 | -0.0001747 |
| Work | 3 | 0.0031403 | 0.0051417 | 0.0038075 | 0.0006672 | -0.0013342 | 0.0001126 | 0.0000693 |
| Work | 4 | 0.0140086 | 0.0155025 | 0.0164852 | 0.0024765 | 0.0009827 | -0.0003398 | -0.0005099 |
| Simulated | 0 | 0.0150270 | 0.0133091 | 0.0123425 | -0.0026845 | -0.0009666 | 0.0002747 | -0.0004714 |
| Simulated | 1 | 0.0145544 | 0.0143973 | 0.0139273 | -0.0006270 | -0.0004699 | -0.0002397 | -0.0005956 |
| Simulated | 2 | 0.0053226 | 0.0053483 | 0.0049795 | -0.0003431 | -0.0003688 | -0.0003107 | -0.0006209 |
| Simulated | 3 | 0.0031403 | 0.0046544 | 0.0041236 | 0.0009833 | -0.0005308 | -0.0006422 | -0.0005804 |
| Simulated | 4 | 0.0141077 | 0.0157096 | 0.0151934 | 0.0010857 | -0.0005162 | -0.0006679 | -0.0005840 |

P−Z under simulated timing was negative under every omission. P won 41, tied 317 and lost 47 of the 405 raw post-burst comparisons against Z. P vs N had 50 wins, 305 ties and 50 losses. The number of repair improvements retaining the bond is descriptive only. On the fixed clock N retained it in 15/72 improving records, Z in 8/86, P in 14/84. Under simulated timing these counts were 14/69, 8/83 and 11/78.

### Does displacement without the bond survive?

Under simulated timing the active clipped projection multiplied by the indicator of a broken bond averaged .371 / .401 / .484 for N / Z / P. Excluding both anchors from the projection and renormalizing yielded .672 / .531 / .634 in the active order and .111 / .110 / .116 in the final record. P moved the intended quantity even in the interior. Most of the difference vanished in the record.

fees08.py decomposes the exact fee delta into reversed pairs and checks the total against the logged cost. Counting only pairs initially separated by at least 33 positions, mean final fee savings were 1.047 / .791 / .483 basis points of B for N / Z / P under simulated timing. A strong new nonbond seam here means its reward minus risk at the incumbent slope exceeded that tail's old outgoing value. Of .969 such seams per jump, .068 / .061 / .058 remained in the final record on average. These diagnostics do not select a new policy. The unweighted geometric projection cannot identify which part of the displacement saves fees or preserves a valuable seam.

## Ungated diagnostic only

With equal weight per other input, fixed-work active projections were .417 / .238 / .502 and post-burst gains were .011651 / .012147 / .011310. Under simulated timing the corresponding projections were .443 / .236 / .550 and gains were .011227 / .011696 / .011048. P−Z after the burst was −0.000649, with all eight leave-one-input-out means negative. No change to the native gate is warranted.

## Handoff

protocol08.md records the prediction and comparisons. gen08.py, tilt08.inc, epoch08.inc, main08.inc and collect08.py generate paired08.cpp. trace08_*.log stores the active repair exit, feasible repair record and final record, component totals, time cap, prefix length and measured charges. results08_native.tsv and results08_diag.tsv store raw projections, bond indicators, exact gains and timing. native08.log and diag08.log give equal-unit means and omissions. The final wide batch exceeded a process timeout before writing any rows. It was rerun one checkpoint per process with small08.py after correcting a file-opening error. The audit covered all saved cohort rows. No rows were dropped.

Read-only checks are python -B audit08.py and python -B fees08.py. audit08.log includes the separately compiled formula proof. The audit compares the generated harness to its source, all 5,634 arm/clock rows to the saved permutations and schedules, the full-work N records to D07 and the immutable file hashes. No new binding-budget stress was run for this rejected intervention. The saved native incumbent costs were at most 82.12% of budget. No extrapolation to tight budgets or hidden cases. No submission was made.
