# D06 · Does the hot start predict the best later trajectory?

**Decision. Retire this early allocation scheme.** With all costs charged, the prospective rule lost to the matched single trajectory on all nine case means. The cheaper hindsight oracle fell short by 0.00267 points per case on average. Its sign is sensitive to case omission. The probe-charged oracle lost 0.01416 points and stayed negative under every omission. These results do not support a production candidate.

## Design fixed before outcomes

See protocol06.md. A bank contains three independently randomized short hot trajectories from the same feasible construction. Nine local cases × three generation seeds × two future streams gives 54 paired blocks. The same generator seed and future stream are reused across cases. Repeats measure algorithm and timing noise. The nine cases are the units for sensitivity analysis. The default parent seed is included.

- **Ref** runs the original V44.3 solve function with its native clock and 700 ms target, once per generation seed. It is an external comparison within the offline study. It has no forced terminal boundary or matched RNG resets. Its score is reused, not counted as two independent runs.
- **S** is the matched single control. It uses the parent's hot schedule for 22.5% of the remaining time after setup. Then it uses the same continuation and terminal conventions as the bank policies.
- **I** runs three hot starts, each using 10% of the remaining time after setup and covering the full hot temperature schedule. It chooses the highest feasible early record and spends the remainder on that trajectory. The first short start shares its initial stream with S. The other two have independent seeds.
- **P** uses the identical bank and evaluates each record with two independent, common-stream 128-decision cold probes. They use the V44.3 tree and joinPair with zero heat, no rents, and the ordinary budget multiplier. Predict by mean final probe score plus 0.75 times the mean improvement from step 64 to 128. Commit to the predicted winner before generating any held-out outcomes. Restore its unprobed trajectory, keeping all paid feasible improvements in an output archive. **Ip** chooses by immediate score at P's shorter continuation horizon, including P's archive. It isolates selection within identical trajectories. The archive never beat a terminal branch on these runs.
- **OI and OP** are unattainable upper envelopes across the three branches in each future stream after charging generation and the time of one continuation. OP also pays probe time. **BI and BP** choose one branch for both streams by hindsight mean. **XI and XP** pick the other stream's winner and evaluate it on the held-out stream. All six are offline diagnostics. No online choice uses these data.

The three hot descents differ by about 299 directed adjacencies on average. Every hot run stops on a complete 256-decision epoch. The last epoch is fully charged, including any overrun of the hot target. run06_*.state preserves the common market reference, feasible archives, control choices, prices fingerprint, and all four trajectory snapshots. These include active, best and cheapest orders, costs, reward, risk, RNG state, noise index, epoch and acceptance counters, bias, multiplier and age of market. Prefix sums and positions are rebuilt from the orders. The noise table is deterministic from input initialization. No temporary rents remain at these boundaries. Replay verifies a fingerprint covering the table, all active losses, prices and active candidate lists. The continuation deliberately overrides the saved RNG with independent substreams matched by epoch and decision. Adaptive movement and price changes can still diverge.

## Time and terminal operations

Each policy has a 700 ms allowance starting before input, irrespective of every other policy's work. Actual input, construction, market setup, all hot starts used by the policy, checkpoint copies, selection, paid probes, restoration and continuation are debited. Alternative-only costs never enter S. Serialization, file replay, rebuilding the already paid common market from its reference, offline verification and counterfactual enumeration are outside the simulated live clock. Seven continuations per matched block reveal all alternatives. Only one is charged and used by each policy. The choice and probe figures are in the saved state before future execution.

| Mean ms across main runs | Setup through selection | Before terminal | Complete | Mean pre-terminal decisions |
| --- | ---: | ---: | ---: | ---: |
| S | 181.75 | 599.16 | 622.45 | 12,076 |
| I | 234.23 | 599.20 | 622.55 | 10,621 |
| P | 273.10 | 599.23 | 622.14 | 9,815 |

Common setup averaged 29.11 ms. Each short hot run averaged 68.37 ms vs 152.64 ms for S. P paid 38.87 ms on average for all probes, ranging from 19.56 to 83.00 ms. The clock controls the pre-terminal search through a 600 ms handoff target. A partial epoch receives no extra cutoff blend. Search then uses one full ordinary burst from the branch's best, with the same number of decisions and one final blend call per arm. An infeasible active order is replaced by that arm's own feasible record for this call. Unused reserve is not spent. The primary comparison is S/I/P because native Ref instead runs to its own clock target, averaging 700.22 ms and reaching 700.95 ms at maximum.

All 378 main and 98 binding continuations completed the matched terminal operation. No block fell back to pre-terminal credit. Eight wide runs passed the intermediate handoff by 0.041–1.341 ms due to periodic polling. The maximum staged end was 662.392 ms. The first audit treated the intermediate boundary as a hard assertion and exposed these rows. The final audit logs all eight, verifies the hard total, and checks sensitivity without wide. Removing it gives P−S −0.06794, P−I −0.00870 and OI−S −0.00752. See overrun06.log and audit06final.log.

## Results

Scores are true points, averaged over the nine case means. Pre and post refer to the common terminal burst. Oracle maxima are taken separately at each checkpoint.

| Policy | Pre | Post | Post minus S |
| --- | ---: | ---: | ---: |
| Native Ref | — | 37.75722 | +0.01404 |
| Matched S | 37.73077 | 37.74317 | 0 |
| Immediate I | 37.67427 | 37.68801 | −0.05516 |
| Prospective P | 37.66552 | 37.67788 | −0.06530 |
| Immediate at probe cost Ip | 37.66952 | 37.68423 | −0.05895 |
| Oracle OI | 37.72732 | 37.74050 | −0.00267 |
| Oracle OP | 37.71446 | 37.72902 | −0.01416 |
| Hindsight mean BI / BP | 37.71518 / 37.70141 | 37.72599 / 37.71449 | −0.01718 / −0.02869 |
| Other-stream XI / XP | 37.68446 / 37.66036 | 37.69833 / 37.67194 | −0.04484 / −0.07123 |

The best short hot record averaged 37.28487 at handoff versus S's 37.45367. Most of that shortfall closed during continuation. P−S was −0.06526 before the terminal burst and −0.06530 afterward. P beat S in 11 of 54 comparisons before and 11 after, with nine wins persisting. P−I was −0.00876 before and −0.01013 after. Choosing the same immediate branch at P's horizon isolates −0.00635 for the decision itself and −0.00378 for the shorter continuation on average. These are observed paired contrasts with independent timing variation between budgets.

P lost to S for all three generation seeds, by 0.07031, 0.05760 and 0.06798 points per case. P−I was +0.00718, −0.01050 and −0.02708. The oracle comparison is less conclusive. OI beat S in six case means and 32 of 54 paired blocks. Its larger losses outweighed the wins. Its mean also fell 0.01672 short of native Ref. OP lost to Ref by 0.02820. A case-resampling interval for OI−S spans −0.03509 to +0.02313. This experiment does not prove every possible portfolio loses.

### Per-case post-burst effects

P errors count choices that did not finish first among the three branches at the P horizon. The table reports local values, not projected contest scores.

| Case | Ref | S | I−S | P−S | P−I | OI−S | OP−S | P errors |
| --- | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: |
| mix | 41.87636 | 41.82903 | -0.11291 | -0.14503 | -0.03211 | -0.05334 | -0.07115 | 5/6 |
| wide | 54.86416 | 54.80853 | -0.02262 | -0.04418 | -0.02156 | 0.03611 | 0.01375 | 5/6 |
| fixed | 33.82611 | 33.81755 | 0.01469 | -0.00890 | -0.02359 | 0.02226 | 0.01962 | 5/6 |
| sparse | 31.54428 | 31.46929 | -0.03560 | -0.02429 | 0.01131 | 0.03558 | 0.03047 | 3/6 |
| chains | 37.99301 | 38.08015 | -0.19926 | -0.19095 | 0.00831 | -0.10868 | -0.09258 | 4/6 |
| tight | 33.17527 | 33.17207 | -0.01709 | -0.01472 | 0.00237 | 0.00735 | -0.00447 | 4/6 |
| cluster | 32.56744 | 32.58205 | -0.04071 | -0.04279 | -0.00208 | -0.00157 | -0.01599 | 3/6 |
| risk | 33.16599 | 33.15744 | -0.04036 | -0.06154 | -0.02118 | 0.01271 | -0.02073 | 4/6 |
| cost | 40.80234 | 40.77245 | -0.04261 | -0.05527 | -0.01266 | 0.02554 | 0.01365 | 5/6 |

### Leave one case out

Each row is a mean over the other eight cases. The full pre and post grid is in omit06.tsv.

| Omitted | P−S | P−I | P−Ip | OI−S | OP−S | OI−Ref |
| --- | ---: | ---: | ---: | ---: | ---: | ---: |
| mix | -0.05533 | -0.00738 | -0.00471 | 0.00366 | -0.00703 | -0.00622 |
| wide | -0.06794 | -0.00870 | -0.00609 | -0.00752 | -0.01765 | -0.01637 |
| fixed | -0.07235 | -0.00845 | -0.00591 | -0.00579 | -0.01838 | -0.02052 |
| sparse | -0.07042 | -0.01281 | -0.00645 | -0.00745 | -0.01974 | -0.01388 |
| chains | -0.04959 | -0.01244 | -0.00714 | 0.01058 | -0.00436 | -0.01611 |
| tight | -0.07162 | -0.01170 | -0.00753 | -0.00392 | -0.01537 | -0.01932 |
| cluster | -0.06811 | -0.01114 | -0.00714 | -0.00281 | -0.01393 | -0.02043 |
| risk | -0.06577 | -0.00875 | -0.00714 | -0.00459 | -0.01334 | -0.01932 |
| cost | -0.06655 | -0.00982 | -0.00502 | -0.00620 | -0.01763 | -0.01826 |

## Rank reversals and predictability

- The three early records had no ties. P changed the immediate selection in 7 of 27 banks. At the probe-charged horizon those changes won 4 of 14 comparisons and picked the best of three twice. An unpaid retrospective use of the forecast at I's longer horizon would be invalid.
- At I's horizon the immediate winner lost the lead in 34/54 blocks before the final burst and 37/54 after. At P's horizon the forecast winner lost in 34/54 before and 38/54 after. The identity of the best future branch changed during the terminal burst in 6/54 and 7/54 blocks respectively.
- Of 162 pair comparisons, 78 reversed between immediate ranking and I's post-burst outcome. At P's horizon the forecast had 80 reversals vs 72 for immediate ranking. The average gap between the best and worst branch after the burst was 0.09450 points at I's horizon and 0.10030 at P's.
- The two independently drawn futures chose the same winner in only 10/27 banks under I and 9/27 under P. Pairwise ordering differed across streams on 34/81 and 44/81 comparisons. The same branch's two terminal scores differed by 0.06195 and 0.06419 points on average. Timing noise contributes to this disagreement. The retrospective best of one continuation is a poor basis for a live decision.

## Feasibility checks

The solver is never given an optimal order or a DP certificate. Each run obtains a feasible record before branching and keeps it in the archive. Active iterates may be over budget. The validator checks every archived incumbent and every reported result. Ordinary early records had C/B at most 0.94563.

Four disjoint nine-task groups use the budget01.py generator logic. The ten original seeds each have exactly one minimum-cost order. Four additional cases use the same generator but tie the cost ratios of seven tasks per group. They have 2,560, 288, 432 and 864 minimum-cost orders. Independent reverse subset DP verifies the forward certificates, and enumeration of all minimum orders gives the exact best nonlinear score. Six cases needed the inherited feasibility rescue. Ref, S, I and P all attained the exact feasible maximum on all 14 cases. In every such bank the three hot records had already converged to the same order. The stress cases test validity, not evidence for selection. The parent's unresolved large-instance rescue risk remains.

## Evidence and reproduction

- protocol06.md precedes outcomes. gen06.py and fix06.py produced bench06.cpp. The first compile failed because the helper name future conflicted with std::future. The repaired program names it continue06 and specifies the common terminal feasibility fallback. Only that compiled version ran. buildbench06.log records its hash.
- run06.py is the sequential driver. run06_*.state holds the generation snapshots. run06_*.results holds the native output, every matched continuation's pre/post local records and returned archives. run06_*.clock records actual subprocess time including the diagnostic IO. The counterfactual study takes substantially longer than a live policy. Each process is a short solve.
- branches06.tsv, picks06.tsv, timing06.tsv and policy06.tsv contain per-branch, per-stream and endpoint data. cases06.tsv and omit06.tsv report case and omission statistics. Refer to validate06.log, metrics06.log, extra06final.log and audit06final.log. The first extra06 report lacked a statistics import. Its correction changed no run.
- Run python -B audit06.py to recompute the results without writing artifacts. It checked 164 frozen states, 476 continuations, 2,560 saved route records including duplicate archives, case means, omissions and all minimum-budget certificates. It also checks the original parent solve source, the three frozen candidate hashes, READY and the new attachment. No production candidate or submission resulted.
