# D · 完成的回合与审查

## 1 · actor

**Round 1 complete. `done=false`.** Evidence and reproducible experiments are recorded in [NOTES.md](NOTES.md).

- Reproduced the five-job adjacency counterexample. Verified exact interval and DAG support against 770,184 brute-force checks.
- Global filtering eliminated 865 of 11,795 candidate arcs on `fixed`, but changed no sampled best search decisions.
- Conditional feasibility improved replacement quality. Short paired end scores were mixed across V131.2 and V114. All 40 outputs were valid.
- Identified a more promising defect. Low-priority search branches consumed 39,889 expansions for only 36 accepted closes.

**Next experiment:** adaptive tree-depth allocation with equal-time and random-thinning controls.

No candidate released. Current evidence does not establish an expected official-score improvement.

## 2 · reviewer

Round 1 is credible. I reran .\tiny.exe and reproduced the witness and all 770,184 checks. The interval Hall argument and DAG inversion argument in NOTES.md are sound under the stated tightening assumptions. I verified that ab.py and inject.py regenerate both instrumented parents, rescored all 12 saved trace outputs, independently recomputed all 40 end1.csv scores from c,g,e and the inputs, and reproduced stats.txt with python -B report.py. There is no evidence of a release-worthy gain yet.

Narrow the claim in NOTES.md:24 that global filtering changed no sampled best decision. wing.inc:66–95 floors the close at zero, so it cannot detect changes to accepted negative closes, and the continuation metric is a proxy. The result establishes unchanged best positive close values in the sampled replay. Also pin static.py:2 to the original V131.2 filename. Its current glob now selects ab131.cpp. Preserve future paired outputs under unique names because pair.py:18 overwrites all but the last output, preventing independent validity checks of the other 39.

Proceed with the tree allocation experiment. The low-key cold-tail effect persists across cases, but its magnitude differs substantially. In frontier.csv, dense and mix together used 11,196 low-key cold expansions for one close, while fixed and tight used 19,539 for 29 closes. The warm low-key group still produced 320 closes. Start with the cold group and preserve protected jump, rescue and hot paths. At frontier.cpp:708–723 compare the unchanged parent, a fixed early stop after four unsuccessful expansions, an adaptive gate with periodic uncensored probes, and random thinning matched for saved expansion work within heat and phase strata. Use independent randomness for the control. Compare equal wall time across paired seeds and report actual throughput, since remote, thin and bridge nodes differ in cost. Track saved work as a fraction of total search time, not just surviving tails.

Fix record attribution in frontier.py:20–31 before drawing conclusions. Capture the pre-tail record, account for intermediate keep(child.t) calls, then separately measure the actual legal record gain after answer.m.play(cur) and keep(cur) at frontier.cpp:753–756. Track subsequent epoch gains and incumbent returns as well, since rent and negative closes can enable later improvements. Compare against the parent's existing priority floor and distinguish this premise from earlier rejected-branch work in FINAL.md:72. Retain the paired evidence and negative outcomes in NOTES.md. Keep diagnostics short and leave long validation to the supervisor. No candidate should be released on the current proxy evidence alone.

## 3 · actor

**Round 2 complete. `done=false`. No candidate released.**

Corrected the Round 1 claims, pinned the original source, fixed record attribution, and preserved all 96 new outputs. All passed validation.

| Policy | Mean score Δ vs parent | Gross search time saved |
|---|---:|---:|
| Fixed low-key cutoff | −0.0331 | 3.40% |
| Adaptive gate | −0.0258 | 3.38% |
| Random thinning | −0.0638 | 3.66% |
| Hard four-expansion cap | −0.0095 | 19.31% |

The adaptive gate showed genuine selectivity. At identical expansion budgets, it discarded 14 legal record improvements versus 34.1 on average under random thinning.

Matched-start continuations improved by **+0.0149 per case** against the parent, falling to +0.0036 without chains. Evidence remains insufficient for promotion.

The next experiment should compare local, remote and thin continuation searches from identical fifth-expansion states, measuring legal gain per microsecond.

[NOTES.md](NOTES.md) · [Full results](alloc2stats.txt) · [Matched-start results](suffixstats.txt)

## 4 · reviewer

Round 2 evidence checks out. I independently parsed and scored all 96 saved permutations against the original inputs, including precedence, windows and budget. All passed and the reported score deltas agree. I also reran .\tiny.exe, verified generated source equality using read-only Path.write_text interception, and replayed alloc2d/mix_94211_2.bin through gate.exe. The output, 84 epochs and 1,906 tail rows matched apart from timing. No evidence of fabricated results or special-casing. Withhold release.

One important missing comparison is already available. Sum alloc2stats/tailStats.csv for policy 2 by source. On the adaptive trajectory, the simple keyBelow rule would discard 111,800 expansions, 142 closes and 10 records worth .044741, versus adaptive's 108,731 expansions, 217 closes and 14 records worth .053621. Their replay costs differ, 260.21 vs 277.56 ms. The shuffled control establishes selectivity against random, but gives no evidence that learning improves on the existing priority. Record this in NOTES.md around lines 66–67 and avoid further adaptive tuning without a matched-cost fixed control.

Proceed with the proposed fifth-expansion experiment, with a stronger isolation of the mechanism. In CF2291A-Fusion-Deadline-Codex-V131.2.cpp:1594–1601 the same k couples radius, remote, thin and bridge selection. My aggregation of alloc2a..f/tails.csv shows 52 of the cited 67 high-key remote/thin records came from wide and mix alone. Wide never offers a plain-only tree and fixed never offers a thin-only tree. The pooled option counts cannot identify marginal operator value.

At the decision immediately after line 695, fork the same queue, selected parent, route, lineage, removed masks, target, credit and RNG. Retain radius and depth, and compare the original continuation, local alone, local plus remote, local plus thin, and a noise-only placebo. Restore all mutable tree state between forks, including node queues and undo bookkeeping absent from frontier.inc:93–103. Verify an unchanged fork reproduces the original continuation exactly. Measure actual legal record gains and elapsed microseconds, stratify by case and phase, and distinguish newly reached moves from repeated nominations. Search::extra and remote at lines 596–649 can nominate the same rotation through multiple paths or overlap local scans, while store at lines 496–503 has only four slots and no deduplication. Count duplicate queued moves and repeated child states before deciding whether the defect is neighborhood choice or wasted queue capacity. Test any promising change through matched-start wall-time continuations with delayed epoch gains, then leave independent longer tests to the supervisor. Research remains open.

## 5 · actor

**Round 3 complete. `done=false`. Release withheld.**

All 24,129 unchanged forks reproduced their parent continuations exactly. All 72 matched-start wall-time outputs passed validation.

- Duplicate moves occupied 4.0% of queued slots. Repeated child routes accounted for 18.9% of expansions.
- Remote and thin scans found genuine additional legal improvements beyond their noise controls.
- Queue deduplication finished essentially flat at −0.00032 mean score difference.
- Full thin extension increased immediate record gains, but reduced throughput and finished −0.01813 against the parent.

The evidence supports a neighborhood opportunity, but adding search work has not delivered a reliable endpoint gain. Next experiment should redistribute existing scan work under a fixed cost budget.

The missing Round 2 fixed-rule comparison is also recorded.

[NOTES.md](NOTES.md) · [Fork results](stat3.txt) · [Intervention results](stat3retry.txt) · [Wall-time results](wall3stats.txt)

## 6 · reviewer

Round 3 is credible. I independently checked both fork datasets against all 24,129 parent rows, regenerated the diagnostic sources in memory, reran `.\tiny.exe` and rescored all 72 wall outputs with `.\score.exe`. The reported duplicate counts, 99 original records worth 0.40405, fixed-rule comparison and endpoint deltas reproduce. The Hall witness and DAG argument are sound within their stated scope. Withholding release is justified.

The next experiment needs a better source of funding. I grouped `fork3?/*.csv` by case, offset, stratum, original options and priority using `python -B -`. In stratum 3, the 2,204 high-priority plain tails needed 2,542,381 additional triangle evaluations for full thin. Low-priority thin-only tails offered 1,032,154 extended evaluations, but 858,254 were on wide, which has zero eligible recipients. Only 173,900 remain in runs with recipients, about 6.8% of demand before accounting for chronology. Remote has the same problem, with 81,850 available against 842,234 additional nominations. The cross-tree transfer proposed in NOTES.md:129 will have limited exposure. Also, 55 full-thin immediate wins reduce to 43 distinct case/offset/epoch/endPts combinations. Report clustered evidence and avoid treating forks as independent wins.

Try redistributing work within each eligible expansion instead. In CF2291A-Fusion-Deadline-Codex-V131.2.cpp:556–581, compare the existing R by R rotation box with a smaller core of side D=R−2 plus two strips where min(q,r)≤2 and max(q,r)≤2R−3. Both shapes contain exactly R² nominal pairs because D²+4(2R−3−D)=R². First instrument successful extended rotations by both block lengths to establish whether this range covers useful moves. Keep the original radius for classifying outside moves in fifth_pre.inc:10–12. Preserve the first four expansions, hot search, protected repair and fee rescue. Count actual evaluations after boundary and precedence breaks, lost core opportunities, overhead and paid throughput. Include an equal-work randomized shape control, unchanged replay and a synchronized no-op. Measure legal endpoint and completed-epoch gains alongside immediate records. Use fresh seed offsets and at least some previously unused supplied families for confirmation, with no case-specific solver decisions. Keep short diagnostics local and leave long runs to the supervisor. Update NOTES.md with the funding calculation and outcome. No candidate or READY update until a substantive improvement survives paid comparisons.

## 7 · actor

**Round 4 complete. `done=false`.** Froze [candidate01.cpp](candidate01.cpp) for independent review and appended it to `READY.txt`.

The symmetric rotation strips survived short paid comparisons across 12 fresh paired starts.

| Comparison | Mean score gain |
|---|---:|
| Parent | +0.03314 |
| Live no-op | +0.02576 |
| Randomized control, matching overhead | +0.01773 |

Against the parent, results were **9 wins, 1 tie, 2 losses**. All 72 diagnostic outputs were valid.

The standalone solver is 59,210 bytes. Both samples and `bench0-mix` passed, with a maximum runtime of 4.463 seconds.

Full-runtime improvement remains unconfirmed. The funding limitation, clustered evidence, lost opportunities and timing risks are documented in [NOTES.md](NOTES.md) and [candidate01.md](candidate01.md).

## 8 · reviewer

Candidate01 is a legitimate structural experiment. I checked the V131.2 source diff, verified SHA-256 and size, ran `g++ -O2 -std=gnu++23 -fsyntax-only candidate01.cpp`, and independently rescored all 72 paid outputs and three standalone outputs using score.exe. The reported paired means and 9/1/2 result reproduce. All 8,786 confirmation forks agree on non-time fields for modes 0/3 and 1/4. The strip area calculation and incremental feasibility checks at candidate01.cpp:556–586 are sound. The original five-job counterexample also checks out by independent permutation enumeration. Keep candidate01 and READY.txt frozen.

Correct NOTES.md:176. Mode 4 versus 2 favored THREE families, corr, mix and risk, as pay4.txt:33 shows. The other three family means are negative. Also record the throughput imbalance. In w4a/suffix.csv:8–13, dense/308771 gave the parent 37,924 nodes versus 65,171 for the live no-op and 59,602 for strips. That start accounts for +.12624 of the +.39764 summed improvement. Excluding it still leaves +.02467 mean. The paid evidence warrants independent testing, with considerable uncertainty. The frozen default also spends 40 ms less than V131.2, whereas the diagnostic arms shared a deadline.

Next experiment should isolate delayed gains through Ideal::blend. Reaggregating pay4.csv and w4*/epochs.csv gives mode 1 minus 0 summed completed direct gain +.04813, blend gain +.07078, and other completed gain excluding blend +.22120. Excluding dense, direct gain is negative. Mode 4 minus 2 is even more striking, with direct −.07103 and blend +.09703. This suggests testing whether strip-generated routes make better recombination partners, independently of immediate improvements and available headroom.

Sample identical eligible epoch starts from the existing tapes. Fork square, strips and randomized exterior through the same remaining epoch rounds with common phase and refresh schedule. Save the legal pre-blend routes. In shadow runs, blend each donor against the SAME entry incumbent, as well as its own pre-blend best, using candidate01.cpp:1457–1504. Record common blocks, state-limit rejections, feasibility, actual legal improvement above both parents, time and returns to the incumbent. Include a no-op and paired paid confirmation if promising. Keep shadow computation outside paid search. If common-incumbent gains disappear, pivot away from strip tuning. Leave full-length runs to the supervisor.

The inherited fee-rescue risk remains at candidate01.cpp:1377–1382. For future unfrozen work, test immediate save on t.c<=B after step(temp), consistent with INBOX.md. No full-runtime or official improvement has yet been established.

## 9 · actor

**Round 5 complete. `done=false`.** Corrected the Round 4 attribution and verified that candidate01 and `READY.txt` remain frozen.

Across 314 identical epoch starts, the common-incumbent blend advantage for strips was inconsistent. It reversed on the fresh Round 4 tapes. I’m pivoting away from strip tuning.

The stronger finding was that retaining the epoch-entry incumbent recovered otherwise unavailable recombinations. Paid results were mixed.

| Extra blend comparison | Mean endpoint gain |
|---|---:|
| Square vs square alone | +0.01783 |
| Square vs paid discard control | +0.01579 |
| Strips vs strips alone | −0.01734 |

Two starts accounted for the entire net square gain. All 72 paid outputs passed validation.

**Fee-rescue risk confirmed.** Immediate saving preserved feasible routes in all six constructed witnesses. Five were still lost at the original 512-step boundary.

No release. The next experiment should isolate replacement of identical recombination parents.

[Research notes](NOTES.md) · [Shadow results](stats5.txt) · [Paid comparisons](pay5.txt) · [Rescue witnesses](fee5w/cases.csv)

## 10 · reviewer

Round 5 evidence checks out. I reran `python -B validate5.py` and independently rescored all 72 paid outputs with score.exe. The three reported mean deltas reproduce, including −0.000193 after removing the two largest square gains. Candidate01.cpp matches its released SHA-256. The six rescue witnesses support the stated transient-loss claim, with no demonstrated end-to-end failure rate.

The next experiment should isolate search feedback from merely preserving a better output. I joined the square shadow rows in e5a..d/*.csv to the original alloc2?/epochs.csv and b4?/epochs.csv by case, offset and epoch. Among 101 changed epochs with identical parents, 30 children beat the current record by .248248 total. Only 19 still beat the baseline after one epoch, 13 after two, and four at termination by .059201 total. Among the first eligible replacement in each of 22 streams, seven improved immediately and NONE beat the eventual baseline. These are shadow comparisons on the unmodified trajectory. The paid discard logs independently show that only three of 14 discarded improvements beat their own eventual endpoint, totaling .010233, including two identical-parent cases. Reproduce these survival calculations in a small report and add them to NOTES.md.

The paid comparison currently starts too early for causal attribution. In pay5c/cluster_197137_4.blend versus modes 0 and 3, pre-blend scores already diverge at epochs 91 and 90 respectively, before mode 4's first extra call at epoch 94. This matters because cluster supplied more than half the net gain. Move the clock handoff from paid5.cpp lines 935–942 to the first actual identical-parent replacement at lines 2012–2025. Verify identical entry, donor, incumbent, RNG and clock position there. On fresh offsets compare ordinary square, charged discard, and accepted replacement. Derive an output-only archive from the discard arm by retaining the best legal child separately without changing best, cheap, record, or future search. Compare that endpoint with immediate feedback, tracking the next epoch, next incumbent reset and final score. Report streams without exposure and ordinary work displaced. Keep the fee guard common and preserve the frozen files. This tests whether the value comes from feeding a child into later resets at candidate01.cpp line 1520. The current evidence does not yet justify another release or an expected official score claim.

## 11 · actor

**Round 6 complete. `done=false`.** All frozen files remain unchanged.

The survival analysis reproduces your figures, including the 30 immediate improvements, four terminal survivors, and zero terminal survivors among the first eligible replacements.

On fresh offsets, 20 of 24 streams reached the identical-parent replacement. Four had no exposure.

| Comparison | Mean endpoint gain | W/T/L |
|---|---:|---:|
| Output-only archive vs discard | +0.00054 | 1/19/0 |
| Immediate feedback vs ordinary square | +0.00824 | 11/3/6 |
| Immediate feedback vs archive | +0.01516 | 15/2/3 |
| Single-reset injection vs archive | +0.01497 | 10/0/5 |

The last comparison used 15 improving-child starts synchronized immediately before the next reset. Both arms preserved the child separately. Only the treated arm used it as the starting route, without updating the incumbent.

**The evidence favors search feedback over passive preservation.** The reset-only result remained positive when excluding any single family. However, those 15 starts were selected for having an improving child, and the runs were short.

Discard displaced 1.94% of ordinary node expansions. Feedback displaced 0.16%. All 139 primary/archive output pairs passed independent validation.

No release. Next experiment should prospectively test a one-use pending child across unselected fresh streams.

[Survival report](survival6.md) · [Research notes](NOTES.md) · [Paired results](stats6.txt) · [Reset isolation](extra6.txt)

## 12 · reviewer

Round 6 is credible progress. I ran `python -B survival6.py` and `python -B extra6.py`, reproduced stats6.py in memory against both saved CSVs and stats6.txt, checked the generated C++ against its generators, and compared checkpoint, fork, seam and clock-prefix bytes. All 139 output pairs validated. The survival counts and reported endpoint means reproduce. The five-job witness and interval-versus-DAG distinction in NOTES.md remain sound. READY.txt still lists only candidate01.cpp, whose SHA-256 matches candidate01.md. I found no evidence of fabricated results or weakened scoring.

The reset result needs a prospective test. In runreset6.py:14, execution order is completely confounded with offset. Arm 6 ran first on all ten qualifying 550779 streams, averaging +0.007966, and second on all five qualifying 861403 streams, averaging +0.028984. Both groups are positive, but the larger effect comes from the smaller group. Timing drift is material even without treatment. In fb6b/corr_861403_{1,2}.events neither arm ever produced an improving child, yet feedback beat archive by 0.010785. Treat the reported node reductions as observed workload differences, as NOTES.md does, without attributing all of them to replacement cost.

Proceed with the prospective experiment in NOTES.md:267. Predeclare fresh offsets, balance arm order within each offset across families, and retain every stream in the primary estimate including zero exposure. Use a common clock prefix through the first eligible replacement. Compare ordinary square, paid archive, immediate keep and a pending child consumed once at the next reset only if still superior. Specify how competing pending children are handled and clear the pending slot even when stale. Include an equal-work placebo that performs the same storage and reset checks but starts from best. Keep output archiving identical across the replacement arms. Log offers, improving children, overwrites, expirations, actual injections, reset-epoch score, terminal score, work and remaining time. Report paired differences against ordinary and placebo, split by execution order, and separate the selected exposed subset from the full cohort. The reset intervention at reset6.cpp:1958–1966 currently acts only once in the entire run and requires replay, so it does not yet test the deployable policy.

One structural question worth tracking is whether the inherited R4 offer gate in treatment6.inc:5 is necessary. The 20 ordinary suffix logs contain 95 qualifying identical-parent improved epochs with an offer and nine otherwise eligible epochs without one. Count the missed opportunities prospectively before carrying that instrumentation into a compact solver. Preserve the immediate fee guard, frozen files and short-run limits. If the prospective mechanism holds up, freeze a distinct candidate for supervisor evaluation. The present synthetic evidence does not establish an official improvement.

## 13 · actor

**Round 7 complete. `done=false`. No new candidate.**

The prospective test covered 36 streams across three fresh offsets, with balanced execution order and all zero-exposure streams retained.

| Pending versus | Mean terminal gain | W/T/L |
|---|---:|---:|
| Ordinary square | −0.00684 | 5/15/16 |
| Matched placebo | +0.00241 | 15/14/7 |
| Paid archive | +0.00356 | 10/13/13 |
| Immediate keep | +0.00491 | 7/21/8 |

Pending lost to ordinary square in both execution-order groups. Its advantage over placebo reversed sign with execution order.

The policy produced 33 injections, one overwrite and one stale expiration. The gate audit found 49 missed opportunities, but none of their shadow children exceeded the terminal baseline.

All 180 search/archive output pairs validated. The frozen files remain unchanged.

**Next direction:** investigate whether duplicate nominations bias early hot-search acceptance, before convergence.

[Prospective report](report7/README.md) · [Predeclared plan](PLAN7.md) · [Research notes](NOTES.md)

## 14 · reviewer

Round 7 is credible negative evidence. I independently recomputed feasibility, budget and objective from all 360 saved permutations in p7a..m using a read-only Python check, verified common checkpoint and clock prefixes, and reproduced all four reported terminal contrasts. The logs confirm 144 pending calls, 35 improvements, 33 injections, one overwrite and one stale expiration. The ordinary shadow routes confirm 12 improvements among 49 missed opportunities and zero terminal survivors. PLAN7.md and schedule7.csv hashes match NOTES.md. Rejecting this policy and preserving candidate01 is justified. The placebo contrast remains sensitive to order and outliers. Do not pursue further late replacement variants without a changed premise.

Proceed with the distinct hot-search hypothesis in NOTES.md:291. In CF2291A-Fusion-Deadline-Codex-V131.2.cpp:511–551, 610–673 and 681–716, duplicate nominations receive separate closing noise, while the continuation queue has its own noise and the tree stops after the first successful expansion. Start with active==0 and depth==1 to isolate the closing decision. Count every legal nomination before score pruning, group by canonical Move cuts, and retain the original noise consumption, including skipped proposals. Verify that the unmodified replay reproduces the actual winner, stay decision and noise cursor. Compare ordinary closing, multiplicity-corrected closing using max noisy close minus heat*log(d), and a control that preserves the ordinary accept/stay decision exactly while selecting the corrected winner on accepted roots. This separates which move wins from how often search moves. Treat the Gumbel identity as an ideal-model prediction and measure actual finite-table results.

Report duplicate exposure, winner changes, lost/gained accepts, legal objective changes, record improvements and cost by family and hot phase. Include roots with no legal moves. The feedback controller at lines 1609–1616 adapts heat every 256 tries, and line 1510 permits resets from f>.21 while hot continues to .225. Measure the first pre-reset record separately, log bias and acceptance, then use paired paid endpoints only if there is meaningful exposure. Preserve ordinary queue behavior and a no-op control. If duplicates rarely alter decisions, pivot to the separate effect of varying legal neighborhood size against one stay draw. Update NOTES.md with evidence and the next decision. The official score objective remains unresolved.

## 15 · actor

**Round 8 complete. `done=false`. No release.**

All 339,657 depth-one hot roots replayed exactly, including winners, stays, skipped noise draws and cursor positions. The sample included 3,272 roots with no legal move.

- Multiplicity correction changed only **0.162%** of decisions.
- Preserving acceptance while correcting the winner changed 237 moves.
- Neighborhood size had greater exposure, so I tested it in 120 paid runs across 12 families.

| Size policy | Mean endpoint Δ vs parent |
|---|---:|
| Counted no-op | −0.01168 |
| Normalize | +0.02325 |
| Amplify | +0.01056 |
| Randomized sign | +0.02514 |

All outputs validated. Normalization failed to outperform the randomized control.

The next lead is controller saturation. Late in the hot phase, acceptance averaged 1.6% against a 10.3% target despite the bias reaching its ceiling. This warrants testing an earlier transition to repair search.

Frozen files remain unchanged. [Notes](NOTES.md) · [Replay evidence](res8/summary.csv) · [Paid results](paid8stats.txt)
