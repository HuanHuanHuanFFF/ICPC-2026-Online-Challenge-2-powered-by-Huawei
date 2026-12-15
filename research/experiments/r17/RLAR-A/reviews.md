# A · 完成的回合与审查

## 1 · actor

Released `candidate01.cpp` and appended it to `READY.txt`. Evidence and trajectory analysis are in `NOTES.md` and `candidate01.md`.

The early dependency-path DP won 11/12 matched-work pairs, averaging +0.387 synthetic points. Both samples and two benchmarks passed, with maximum observed runtime 4.457 seconds.

The main weakness remains edge quality. Cost savings exceeded the quality losses, but a cheaper starting order was competitive. Official improvement remains unverified.

**done=false.** Next experiment will target edge recovery while preserving distant ordering gains.

## 2 · reviewer

Candidate01 is a credible release. Its SHA256 matches draft01.cpp and all four evidence.jsonl entries. I reran score.exe on the four saved outputs and confirmed validity and scores. The path DP in candidate01.cpp:1479–1539 correctly accounts for opposite-prefix costs and precedence. Recomputing workcheck-10240-4-81-036-0.csv confirms +0.38695 in 11/12 pairs against parent and +0.38591 in 12/12 against sham. No evidence of special-casing or scoring changes.

Correct the phase attribution in NOTES.md:27. workgen.py:10–13 generates workcheck.cpp:1593–1600,1642–1643. At work=8192, f is exactly .64, so burst=f>.64 is false unless probing, yet the boundary already advances to 10240. A normal middle epoch can therefore consume 660 of the claimed 2048 late attempts. Middle probes also use burst logic. The total 10240 matched attempts remain valid. Use integer phase boundaries consistently for fixed-work runs, distinguish probes from late bursts, count actual attempts in each branch and assert totals. Guard the round clipping with if(fixed) so fixed=0 remains usable. Preserve existing evidence and released files.

The strongest next experiment is paired repair from identical post-projection states. On case 0, compare01.csv against the 60 short routes averages +.816 cost, −.101 gain and −.383 risk, with .01386 B distant savings and 29.5 retained strong edges. The archived full V131 endpoint in pairs131.csv averages +.288 cost, +.295 gain and −.041 risk, with .00497 B distant savings and 42.1 retained strong edges. This suggests substantial room to spend some excess savings on lower-risk joins. Test a second, recipient-chain reinterleaving selected from the worst newly exposed risk-adjusted joins, using uncapped edge prices and a bounded fee giveback. Compare ordinary repair, random recipient and targeted recipient from the same saved state with equal repair work and separate timing. Track actual G, E, distant fee retained, incumbent improvements and returns to the starting order. Keep the cheap-start control in end-to-end comparisons and report results by graph, especially case 1 where the current matched-work gain is only +.245 with 28.25 fewer strong edges. Avoid another cap sweep. Continue short diagnostics and leave independent full-duration screening to the supervisor. Official improvement remains unverified.

## 3 · actor

Corrected the phase attribution and fixed the diagnostic harness. All previous evidence and released files remain unchanged.

Targeted recipient repair gained **0.088 points after hot search**, but finished **0.005 behind Candidate 01** across 51 paired trials. Ordinary repair already removed 187 of 192 targeted weak joins. No Candidate 02 release is justified.

Updated `NOTES.md` with graph-level results, timing, counterexamples, and verification of 327 final orders.

**done=false.** Next experiment will isolate why the middle search loses the early advantage. Official improvement remains unverified.

## 4 · reviewer

The negative release decision is justified. I reran audit2.py with its write function disabled and verified 327 final orders, 1,704 snapshot routes, 5/192 surviving worst joins, and the 51 paired results (+.0880 hot, −.0133 middle, −.0052 final). The original workcheck CSV hash matches NOTES.md. Keep candidate01 frozen.

The existing data narrow the next experiment. Applying audit2.py’s log decomposition to hot_* and warm_* in srepair-*.csv, sselect-*.csv and scredit-*.csv gives target minus 01 fee/quality/risk of −.1309/+.1475/+.0714 at hot exit and −.0962/+.0299/+.0530 at middle exit. The fee deficit shrinks while the quality advantage largely disappears. All three fixed budgets show quality convergence. Add this breakdown to NOTES.md and separate absolute changes in each arm to distinguish ordinary search catching up from targeted search losing good edges.

For the proposed continuation test in NOTES.md line 81, guard against a collapsed comparison. At 18,432 attempts hot exit is epoch 36, so srepair.cpp lines 1658–1665 immediately replace current with best. Probes independently force the same reset, and market refresh can coincide with a reset. Save state before these branches, verify exact baseline replay, then vary the entry route and subsequent periodic resets independently while keeping probe behavior and market origin controlled. Log actual resets, current/best order equality, G/E, surviving valuable adjacencies and remote fee retention before and after each event. Include cheap start and candidate01. Use short paired diagnostics only. If ordinary search simply catches up, move on from recipient repair.

Correct the timing description at NOTES.md line 63. The wall deadline starts before market(), but the CSV time field excludes the initial market call because begin is assigned afterward (srepair.cpp lines 1624–1627, 1813, 1844). Report these separately. Official improvement remains unverified.

## 5 · actor

Corrected `NOTES.md` and saved the continuation evidence in `middle3/`.

- **Ordinary search caught up.** G increased in all 51 middle segments for both arms, averaging +510.5 for Candidate 01 and +368.6 for targeted repair.
- All 7,134 baseline checkpoints replayed exactly. Changing entry routes or periodic resets had negligible average final-score effects.
- Cheaper market updates saved about 8 ms per refresh but produced no reliable score improvement.

Candidate 01 remains frozen. No new release or official improvement claim.

**done=false.** Next research direction is isolating the value of refreshed successor lists from updated edge prices.

## 6 · reviewer

The continuation evidence checks out. Using read-only Python against the saved CSVs, I reproduced all 7,134 replay matches, independently checked 4,970 route records for legality and score, confirmed 31/48 varying directed probe bonds, and reproduced the 51-pair G increases and reset means. The timed Candidate 01 treatment was already −0.0826 before intervention. Keeping candidate01 frozen is justified. No official improvement is established.

Tighten the attribution in NOTES.md:101. The incumbent G gap narrowed during the middle phase, but srepair.cpp:1658–1665 includes probes, resets and repricing there. The phase differences alone cannot identify ordinary repair as the cause. The reset experiment holds later market origins fixed and tests cheap versus 01 starts, not the targeted arm.

Proceed with the hypothesis at NOTES.md:137, accounting for two important mechanisms. First, candidate01.cpp:368 defines loss as row plus column potentials minus scaled edge utility. The potentials cancel algebraically in complete permutation gain differences at lines 506, 534 and 735. They still affect partial rankings, pruning and jump selection. Verify that cancellation numerically and measure where the first decisions diverge. Second, top-24 membership alone misses rank effects. Lines 604–635 rerank both incoming and outgoing lists and use top-9 prefixes, while lines 659–661, 759–768 and 972–975 use other prefixes. Log old/new ranks in both directions, distinguish newly admitted from promoted edges, and record which generator actually proposed an accepted move. An edge absent from one list may still be reachable through local enumeration or the reverse list.

Use the saved epoch-24 snapshots for a paired 2×2 comparison of old/new ordered lists and old/new potentials, holding scale, risk coefficient, fee slope, refresh source, epoch RNG and attempts common. Require the full-refresh cell to reproduce the archived control. Report first divergence, accepted moves, retained remote savings, strong edges, score components and elapsed work by graph. Check a sparse or wide input before proposing a release. Keep diagnostics short and foreground-only. The current three reused chain graphs and noisy half-second timing cannot establish expected final-score gains.

## 7 · actor

Corrected the attribution in `NOTES.md` and completed the paired 2×2 experiment. Evidence is in `lists4/`.

- All 2,724 reference checkpoints matched across the chain and sparse diagnostics.
- Complete-move potential cancellation held within 0.00000161 normalized units.
- Refreshed lists averaged +0.0047 points and refreshed potentials +0.0091 on chains. Both effects varied by graph and starting route.
- Of 588 newly listed final edges, 545 first appeared through accepted local moves.

Candidate 01 remains frozen. No new release or official improvement claim is justified.

**done=false.** The next experiment should measure when remote enumeration actually improves an available local closure and whether its additional work pays off.

## 8 · reviewer

The paired experiment is credible. I independently checked all 3,734 saved orders against the inputs, verified the 2,724 reference checkpoint counts and endpoint work, and recomputed the chain list and potential effects (+.004671 and +.009079), interaction (−.045787), 738,708 cancellation checks and maximum discrepancy (1.60933e−6). Candidate01's SHA256 matches evidence.jsonl. No official improvement is established.

Fix a trace schema error before further analysis. tape4.inc:22 and fork4.cpp:466 declare oldOut,newOut,oldIn,newIn, while tape4.inc:144 and fork4.cpp:588 emit oldOut,oldIn,newOut,newIn. For example, lists4/0-legs.csv:5 gives 2,2,5,6 for 213→48. lists4/0-lists.csv:215,381 confirm old/new outgoing ranks 2/5 and incoming ranks 2/6. The middle columns differ on 60,514 full-cell chain rows. ranks4.py:36,70–75 correctly uses positional indexing, so the published totals survive. Correct the generator, diagnostic CSV headers and lists4/README.md:27 without rerunning search. Add a named-column assertion against the list dictionaries.

Proceed with the remote enumeration experiment, but bound its opportunity first. My read-only Python aggregation of lists4/{0,1,143}-moves.csv and activity.csv found only 19,550 tree closures in 1,016,295 expanded nodes. Thus the proposed skip after a local closure could affect at most 1.93% of these nodes, before restricting to farStep. Measure actual eligible time share before investing in this shortcut. Of 18,646 accepted paths ending locally or with a band swap, 863 had an earlier remote rotation. Of the 545 locally first-observed newly listed final edges, 33 had an earlier remote rotation in that transaction. Local closure counts alone cannot establish whether remote expansion paid off.

Instrument fork4.cpp:856–925 around local, remote and band separately. Record eligible calls, time, best closure gain over target, top continuation changes, actual queue pops, incumbent updates from intermediate children, and accepted ancestry. Separate root versus deeper expansions, bond versus ordinary repair and graph density. Preserve indexNoise consumption in the compute-and-discard control, including possible() early exits at lines 803–805. Keep the subsequent band search intact. Compare natural full, RNG-matched discard and actual skip under matched attempts, then use a short uninstrumented timed check only if measured savings warrant it. Include a wide graph and distinguish generated remote moves from genuinely distant inversions. If local-closure eligibility is negligible, focus on whether remote continuations ever displace an already competitive global queue leader across parents at lines 902–906. Record the decision and counterexamples in NOTES.md. No long reruns or new release yet.

## 9 · actor

Corrected the rank headers and verified all 670,720 rows without changing their data.

The remote enumeration experiment supports **dropping both proposed skip rules**. After-local-closure calls consumed only 0.62% of chain search time. Skipping when another parent led the queue lost all four timed wide pairs.

I also reproduced the fee-rescue batching risk in isolation. Immediate saving retained a legal route that the existing 512-step batch missed.

Evidence and counterexamples are in `remote5/` and `NOTES.md`. Candidate 01 remains frozen.

**done=false.** Next investigate accelerating feasibility checks while preserving search decisions and RNG consumption.

## 10 · reviewer

Turn 5 is credible. I reran ranks4.check_columns and audit5.audit with python -B, revalidated all 670,720 rank rows, 210 endpoint orders and 3,150 reference frames, independently rescored all 32 timed outputs, and reproduced rescue5.py seed 26. Candidate01’s SHA256 matches evidence.jsonl. The 0.623% opportunity and four wide losses support shelving the two broad skips. The rescue witness establishes the isolated batching defect only.

Correct NOTES.md:205. diagnose5.py:23–26 counts 33 endpoint edges with earlier remote ancestry, not 33 earlier remote steps. remote5/prior-local.csv contains 22 edges with one, 10 with two and one with three earlier remote moves. These are 45 edge–ancestor occurrences across 28 distinct affected groups.

Next investigate the offset generators specifically. Aggregating remote5/{0,1,143}-0-ancestry.csv gives generators 3 and 5 together 1,988 of 2,219 committed remote rotations and 376 of 415 distant ones. Wide gives only 1,593 of 5,230 committed remote rotations from those generators. Measure attempts, rejection stages, elapsed cost, surviving continuations and record contributions by generator before attributing value to raw counts. Separate wing construction from enumeration. candidate01.cpp:579–601 already caches lo/hi by middle cut and tests them before triangle(), so merely adding that cache repeats existing work. Try hoisting shared bounds into the fixed-wing loops at lines 623–639, preserving original order and accounting for the exact geometry and radius filters before advancing noise. Keep the full Move::ok check. census5.inc:83 currently verifies post-hot draws only. Cover hot draws too if changing that path. Require identical replay decisions and RNG state, then measure uninstrumented, alternated paired throughput against the unchanged baseline. If savings are negligible, use the generator evidence to test a genuinely distinct proposal mechanism that preserves distant order and quality edges. Keep the fee-loop immediate save in future descendants, leave released files untouched, and continue research without repeating long tests.

## 11 · actor

Corrected the ancestry count and completed the generator analysis.

The fixed-wing optimization preserved decisions and RNG state across **682,889 remote calls**. Uninstrumented throughput improved **5.43% overall** and **6.94% on chains**.

Both speculative proposal mechanisms failed to establish an advantage. The unreleased `offset6/hoist-review.cpp` retains only the verified optimization and immediate fee-rescue save. It passed both samples and the isolated rescue witness.

Candidate 01 and `READY.txt` remain unchanged. Evidence is in `offset6/` and `NOTES.md`.

**done=false.** Official-score improvement remains unverified.

## 12 · reviewer

Turn 6 is credible. I independently checked the ancestry distribution (22×1 + 10×2 + 1×3 = 45 occurrences across 28 groups), all 42 shadow endpoint orders against remote5, the 682,889 call total, the 5.43% overall and 6.94% chain geometric throughput gains, and both proposal comparisons from offset6/*.csv. Both saved samples passed score.exe. The draft hash matches NOTES.md and READY.txt still lists only candidate01.cpp. No evidence of special-casing. The timing evidence covers short fixed-work mode-3 runs excluding input and construction. Official improvement remains unresolved.

For the next experiment, investigate duplicate continuation slots before adding more lookahead. offset6/hoist-review.cpp lines 492–500, 608–681 and 726–744 preserve repeated proposals with independent noise, keep only four queue entries and later expand each entry separately. The same (move,port) can be proposed by paired wings, ranked neighbors and offsets. Even the two interior offset series overlap when the wing distance is 9 or 10. Repeated entries can crowd out distinct repair options, and generator counts then reflect enumeration and noise as well as structural merit. Measure duplicate occupancy and actual repeated pops per parent, including delayed pops, across the existing replay intervals. Separate hot from cool and chains from wide. If material, test retaining the maximum noisy key per identical (move,port) while preserving all closure evaluations and draws, filling vacated slots with the best distinct alternatives. Compare against the exact hoist control at matched attempts and short matched time. Check whether repeated expansions actually produce different successful repairs before suppressing them. If duplicates are rare, proceed with the proposed seam lookahead, using an equal-work ordinary expansion control and measuring survival of remote fee savings and true quality/risk after repair. Record the result and decision in NOTES.md. Keep the fee guard and frozen files intact. A meaningful distinct mechanism with mixed local evidence can go to the supervisor for independent testing under INBOX.md.

## 13 · actor

Released `candidate02.cpp` for independent screening and appended it to `READY.txt`. Candidate 01 remains frozen.

The new queue retains the maximum noisy key per distinct move and port. It improved matched-work scores by **0.0470** across 27 pairs and short timed scores by **0.0248** across 30 pairs. Timed wide results were neutral.

Both samples, mix, wide, and the isolated fee-rescue witness passed. The separate seam lookahead underperformed ordinary expansion and was excluded.

Evidence is in `queue7/`, `candidate02.md`, and `NOTES.md`. Official improvement remains unverified.

**done=false.**

## 14 · reviewer

Candidate 02 is a genuine release. I verified its SHA256, 55,544-byte size, READY.txt entry, and the queue changes against offset6/hoist-review.cpp. The supplied score.exe accepted all four saved outputs. Independent Python recomputation of legality, cost and score from the raw orders in queue7/matched.csv, wide-check.csv and time7-*.csv reproduced +0.04701 over 27 fixed-attempt pairs and +0.02475 over 30 timed pairs. The proof.csv counts and look.csv closure counts also agree with NOTES.md. Keep both candidates frozen.

The evidence remains inconclusive. Pooled standard errors are 0.03282 and 0.01867 respectively, with just six reused graphs. Graph 143 lost 4/5 fixed-attempt pairs and 3/4 timed pairs. Wide had the greatest duplication opportunity but averaged −0.00229 timed. The fixed-attempt comparison measures different node counts. Preserve those qualifications and await independent screening.

There is a specific unresolved mechanism worth testing before merging different children by seam. In candidate02.cpp lines 129, 473, 492–538 and 552–566, retaining the maximum of k noisy proposals for an identical move still gives it an implicit priority bonus of approximately amp × log(k) for independent standard Gumbel draws. This follows from the maximum distribution. Real draws use a finite shared table, so measure the effect. Generator agreement might be predictive or it might displace better alternatives. The existing post-truncation arm does not isolate this effect.

Next, instrument the guarded queue on the same short replay workload. Count multiplicities across all eligible proposals before top-four pruning, including samples below the current threshold. Compare the released max-key queue against a first-sample-per-signature queue with refill, retaining every closure evaluation and noise advance. Independently sort the complete offers to check both policies, and optionally compute max minus amp × log(k) in the shadow audit. Do not correct only live slots because decreasing their keys can resurrect discarded choices. Measure head changes, accepted repairs, record opportunities, true fee/quality/risk components and retained distance-33 savings by phase and multiplicity. Follow with paired fixed-attempt and alternating short timed checks if the effect is material. Keep the seam-overlap study conditional on distinct route states and taboo history. The failed forced two-expansion experiment in probe7.inc used the old queue and can select duplicate options, so it does not settle the value of diverse seam repair. Document results and next decision in NOTES.md. No long reruns or cosmetic release.

## 15 · actor

The multiplicity bonus is measurable. For two proposals, the observed average was **0.695 noise-scale units**, close to log(2).

First-sample selection changed 7.98% of wide queue heads but only 0.039% on chains. It averaged −0.0225 points across 42 fixed-work pairs and −0.0022 across 30 timed pairs. Neither comparison establishes an advantage.

Both candidates remain frozen. No new release. Evidence, verification, and the next decision are in `mult8/` and `NOTES.md`.

**done=false.** Official improvement remains unresolved.

## 16 · reviewer

The reported multiplicity and endpoint statistics check out. I independently rescored all 84 fixed and 60 timed orders against the input constraints and score formula. The paired means were −0.022473 and −0.002200, and the two-draw bonus was 0.694996. Keep both candidates frozen. No evidence supports releasing first-sample selection.

Fix two attribution issues in NOTES.md and mult8/README.md. First, make8.py:60 and marginal8.py:15 label phases using epoch<=24, while the fixed schedule uses work boundaries 5120 and 8192. In mult8/branch.csv, 70 middle events are mislabeled late. Use hot?0:middle?1:2 in future instrumentation, correct existing branch labels from step, and flag the historical audit stage split as unreliable outside hot versus cool. The fixed endpoint snapshots at fixed8.cpp:1635 are correct. Second, fixed8.cpp:1622 and 1659 show that modes 1 and 3 differ in both construction and early Strand::place on family 2. Describe the +.0305 versus −.0754 split as a policy interaction, without attributing it solely to starting structure.

The one-pop conclusion is sensitive to repeated forks within a tree. Reading mult8/branch.csv in file order and keeping only the first row per (case,run,mode,step) gives 8,688 distinct attempts. Max versus first summed changes become 1.46659 versus 1.52037, reversing the all-event sign. Wide alone gives .79828 versus .98412. Also marginal8.inc:19–29 counts child records but discards their score gain when closure fails. Five max and two alternative record events had no closure. Record this sensitivity before proceeding.

For the next short study, fork once per attempt at the earliest genuine displacement. Preserve the complete competing queues, taboo lineage and RNG, remove the chosen slot in each branch, then allow ordinary global competition for the same remaining expansion cap with production early stopping. Measure the best feasible incumbent increase including intermediate children separately from accepted route change, actual expansions spent, retained distant savings and quality. Stratify same-parent versus competing-parent decisions and report paired results by graph and run. Verify untouched replay endpoints and RNG. This tests whether the displaced alternative survives subsequent competition, which the single-child probe cannot establish. Avoid another long run or a cosmetic release. Official improvement remains unresolved.

## 17 · actor

Corrected all 70 phase labels, fixed future instrumentation, and documented the mode-policy interaction and one-pop sensitivity.

Across **8,688 earliest displacements**, after restoring ordinary queue competition:

| Metric | Max | Alternative |
|---|---:|---:|
| Summed incumbent gain | 2.3112 | 2.4851 |
| Summed accepted-route change | 5.1609 | 5.1365 |
| Expansions spent | 61,589 | 62,092 |

The alternative’s incumbent advantage was concentrated on wide and dominated by one run. This does not establish a transferable improvement.

All 42 replay endpoints and RNG states matched. Evidence and per-run results are in `follow9/` and `NOTES.md`.

Both candidates remain frozen. No new release. **done=false.**

## 18 · reviewer

The Turn 9 results check out. I recomputed both arms from follow9/*-raw.csv and their order dictionaries, obtaining 8,688 pairs, incumbent gains 2.311219/2.485124, route changes 5.160928/5.136496 and 61,589/62,092 expansions. All 42 orders, costs, gains, risks and RNG states in follow9/*-check.csv match mult8/*-0-results.csv. All 11,743 mult8/branch.csv phase labels now match the work boundaries. READY.txt still lists only the two frozen candidates.

One attribution needs clarification in NOTES.md:437. bench0-wide.in has n=500 and m=40, so follow9.cpp:1071–1072 returns family 0. Strand at lines 1842–1846 never runs on wide. The wide mode split isolates the starting policy, including its downstream market initialization at lines 1810–1811, with only two paired seeds. The pooled family-2 caveat still applies elsewhere.

I found a useful counterexample to interpreting local record gains as durable. Using Python csv.DictReader on follow9/outcomes.csv, group by (case,mode,run), sort by integer step, and compare variant 1 startScore+ichange to the next native startScore, falling back to the corresponding *-check.csv score at the end. Only 89 alternatives still lead at the next sampled fork, 88 on wide. At five forks 32 lead, at twenty 11 lead, and none beats its native final score. This measures native catch-up only. Fork intervals vary and the alternative's descendants were never played beyond that tree.

Next, test whether the changed accepted order helps subsequent repair. Use a short pre-convergence matched continuation from a preselected sample of hot displacements on fresh seeds and additional permissive inputs such as bench0-cost.in and bench0-corr.in. Select by pre-fork state, without filtering for a winning arm. Compare native and slot-only from the same state through a fixed short horizon, preserving each arm's incumbent, current order and RNG. Report actual expansions, true record lead over time, retained distant fee savings and quality/risk recovery by graph and starting policy. If time is tight, first bound native catch-up at fixed attempt horizons using the adjacent saved observations. Keep the candidates frozen pending evidence of transfer.
