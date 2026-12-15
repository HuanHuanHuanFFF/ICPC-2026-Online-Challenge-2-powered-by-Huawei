# A · R17 offline research

## Turn 1, 07:04 UTC

Read problem.txt and TASK.md. INBOX.md absent at start. Scope is the supplied offline directory. No long runs requested. All diagnostics use one foreground process at a time.

**Baseline.** V131 scored 910.620 once, its parent V44.3 scored 910.301 and V131.2 scored 909.841. The only three V131.2 code changes touch rescue before any valid route is found (minimumDP, path and batch deadlines). The scored search is identical in source. No archived V131.2 trajectory was supplied. The two official observations do not identify a rescue effect. On long synthetic tests V44.3 has record snapshots and V131 has endpoints and epoch counts only. V131 uses a protected two-task jump only on chain-rich DAGs, with occasional opportunities after 32% and most after 64%. The hot search through 22.5% is shared. An improved best after jumping need not contain the requested edge. R16 jump_summary totals 133 retentions in 615 record epochs for 9681 completed jumps at 5 s. Epochs are neither independent nor matched for work.

**Hypothesis.** In long-chain DAGs a good edge can be scaffolded by an entire chain's placement. One constrained jump fixes a seam before learning how costly it is to place the rest of that chain. Try dynamic programming over all legal placements of a dependency path in the incumbent, pricing new weak seams by their estimated repair cost. Compare the same start and repair stream against ordinary moves, exact edge pricing, and fee-only perturbations. Record real costs, changed long orders, strong edges retained, return to start, time and true score. Keep rescue and true scoring unchanged. V127 independent cost branch, V136 cheap seed, V144 transfer of borders, V149 fee cut and V137 order guard already underperformed V131 officially. They do not justify another seed alone. Check for sensitivity to warmup and rules on unstructured graphs before considering release.

**Evidence sources.** FINAL.md, CATALOG.md, points.csv, jump/run.py and probe.cpp, jump_runs.csv, distance_summary.csv, traces/*.json and *.log. Synthetic diagnostics cannot estimate the official score.

### Archive reconstruction

archive.py recomputes all 231 V44.3 endpoint scores from trace records and verifies their orders against the corresponding .out files. It checks all 231 V131 endpoint component scores and orders as well. archive44.csv and phases44.csv use approximate elapsed phases from the last constructor record, since solve() actually starts its clock after market(). Record times and tree counters are times and work at *last improvement*, not total work through a phase. pairs131.csv and compare01.csv measure changed directed adjacencies, starting strong adjacencies that survive, and inversions whose starting separation was at least 33. Strong means among floor(n/32) highest S − 0.002*(Q+90*n)*R entries in a row in real units, ignoring reachability. A heuristic diagnostic only. For true points a,b, scale the three log changes by (b−a)/log(b/a) for an additive decomposition. For y before x changing to x before y the exact cost saving is O_y P_x − O_x P_y. Distance attribution depends on the starting route.

* V44.3 chains 5 s mean over 60 starts reached 38.102, 38.373, 38.428 at f=.225,.64,1. Its single 300 s full schedule reached 38.955, 38.979, 38.979. The 5 s middle phase reduced cost materially. The 300 s run set its last hot-phase record at 33.27 s, before much of the hot budget was spent. The late phase contributed about .155 on wide and .081 on tight at 5 s, compared with .055 on chains. There is no basis for shortening repair everywhere.
* V44.3 full vs repeating 300 s for chains was 38.979 vs 39.008 with 7.60M vs 7.27M trees, tight 33.321 vs 33.311 with 7.89M vs 7.33M, wide 55.072 vs 55.039 with 2.36M vs 2.18M. Single paths. Repeating preserves state. Comparing to 60 independent restarts confounds restarts, best-of selection, and setup.
* V131 full vs repeating scored +.175,+.248,+.139 on 0,1,143. Completed work proxies differ, e.g. 26,272 vs 30,520 entered epochs on 0 and 24,874 vs 23,181 on 1. Full schedule endpoints had a mean 2595/3116/4355 distance-33 reversals against their respective 60 short orders, versus 1803/2300/1739 for repeats. Full also retained fewer strong short edges, 42/38/33 vs 46/40/38. Full minus average 5 s fee contributions were +.288,+.794,+.222. The quality plus risk remainder switched sign across graphs. One common 300 s endpoint per graph gives no replication of that endpoint. V131 and V44.3 work counters differ. There is no claim of a matched-work long schedule effect.

### Intervention, negative evidence, next decision

* makeA.py + strand.inc generate probeA.cpp. pairsA.py produced pairA-192x1.csv. Starts were 12 archived V131 5 s endpoints on each of three graphs and 12 V44.3 records near 1.125 s on graph 0. Each arm reset market-based pricing, seed after perturbation, and used 192 top-level attempts followed by Ideal blend. Modes 0/1/2/3/4/5/6/7 mean no move with focused repair, jump without protection, full price DP, capped DP, cost only DP, capped DP with adjacent companions, jump with protection, ordinary burst repair. Protection arm used the same raw jump. Same initial RNG stream branches on state. The references use variable attempt counts and longer standard bursts.
* Mode 2 never displaced the start. Mode 3 moved 19 successor positions immediately, lost .421 points, and still trailed by .054 after repair with 311 remote reversals. Its best including incumbent gained only .00177, against .00253 for mode 0 and .00516 for 6. Mode 4 lost .292 after repair. Mode 5 prevented most distant flips. Exact returns after repair for 0/3/4/6 were 12/7/0/9 of 48. The evidence rejects simply replacing late jumps. PairA component columns are local first-order equivalents at the start score, delta is exact.
* Changed premise for early search. stages.py and runstage.py instrument V131.2 on the three chain inputs. Modes 0 parent, 1 cheapest constructed start, 2 full price path DP, 3 candidate mechanism, 4 fee only DP, 5 mode 3 with cheap start. Nominal 8192 attempted rounds with last-epoch overshoot gave +.343 for 3, −.009 for 2, +.302 for 4, +.604 for 1, +.617 for 5. Equal .48 s gave +.499 for 3 and +.499 for 1, +.552 for 5. The wall budget includes initial market setup. CSV time starts after that call and includes later refreshes. Both exclude input and construction. See stages-*.csv.
* stageB-*.csv modes 6/7 increased the loss cap over time without/with cheap start. Mode 7 minus mode 1 reversed from +.105 at .72 s to −.041 at 1.25 s. At 1.25 s it lost 21 strong edges to parent. In stageC-*.csv a halfway cost cutoff for DP (8) or additional cap proportional to mean current loss (9) gave +.139/+.252 against +.404 cheap only. stageD-*.csv mode 6 shortened the projection phase to 4.5%, +.266 vs +.238 for 3 and +.310 cheap only. Each was six pairs. Multiple comparisons, time noise, identical graph families. No robust evidence for combining these refinements.
* The original workgen.py and workcheck.py (archived in work_v1/) produced workcheck-10240-4-81-036-0.csv. Correction after review. All 12 pairs used exactly 10,240 attempts per arm including 5,120 hot. At work=8,192 f equaled .64, so the old >.64 burst gate could allow 660 more ordinary middle attempts while clipping already used the final boundary. Middle probes also used burst logic. The original CSV did not log per-branch counts and cannot establish the previously claimed 3,072 ordinary middle and 2,048 late split. Market refresh used epoch count. Mode 6 computes and discards DP. Modes 0/3/6 averaged 63714/63470/63197 nodes. Mode 3 beat 0 by .387 in 11/12 and sham by .386 in 12/12. A cost benefit of 1.007 paid for .620 quality and risk loss. Average strong count fell 17.3. This isolates part of the work/RNG explanation, though the trajectory changes tree depths. No long tests requested.
* Candidate01 is a mechanism test for independent screening. The full-time observation in compare01.csv has C/B .7860 and 127 strong edges, against .7997 and 155 on the archived 300 s route. The cost change overshoots. A cheaper start alone remains competitive. No official gain inferred. Next test a conditional reweave that reserves each high-value endpoint for several alternative neighbors by estimating its attainable local placement cost on the DP grid. Compare against capped DP and cheap only, matching attempts, using true score plus G and R recovery at fixed remote savings. Do not repeat cutoff tuning. An alternative is a suffix repair that can trade a controlled amount of already-earned fee gain for quality by freeing the recipient chain too. Research remains open, done=false.


## Turn 2, 07:24 UTC

Read problem.txt and checked INBOX.md (absent). Preserve candidate01 and all earlier evidence. The first test is a corrected phase audit. The new intervention tests whether uncapped reinterleaving of a second path incident to an exposed weak join can recover edge value while spending at most half the first projection's savings. Compare the same stored projection, incumbent and repair stream with no second path and a uniformly random other path. An end-to-end control retains the cheapest constructed start. No new long runs.

### Phase correction and provenance

* Archived the original three harness files in work_v1/. Original workcheck-10240-4-81-036-0.csv SHA256 remains 155c74838facf4a55fe3893a48b7b4994d6795d919d87a9c94fb622bb93e659b. Candidate01 and its documentation are unchanged. INBOX.md arrived during work, reporting V159 at 909.988 (402242529, 25 positive points, 4453 ms, 50569216 bytes). The message did not contain a source hash. It supplies no evidence of a new official high.
* Updated workgen.py, workcheck.cpp and workcheck.py. Fixed-work gates use integer work, floor(total/2) and floor(4*total/5), including exact branch clipping. Subphase thresholds use cross multiplication. f interpolates heat within a phase. An attempt is counted when its joinPair or tree call actually finishes. hotN, ordinaryN, probeN and lateN partition work. probeBondN and lateBondN are subsets that got a jump. Assertions check branch totals even with odd budgets. Fixed=0 uses wall time with no clipping. Evidence files are created exclusively using a new prefix.
* workv2-10240-4-81-0136-0.csv uses the original seeds with cheap start added. All 48 rows have 5120 hot, 3072 ordinary middle plus probes combined (127 to 287 probe attempts), 2048 late. Mode 3 minus 0 now gives +.3403, 11/12, versus +.4864 for mode 1 and −.0088 for sham. Case 1 mode 3 minus parent is +.2713 with 25.75 fewer strong edges. The original total comparisons remain valid for their old schedule. workv2-11523-1-25-03-0.csv splits 5761/3457/2305 and workv2-0-1-2-03-.1.csv exercises timed branches.

### Paired second-path repair

recgen.py uses workgen.py and recipient.inc, snap.inc, capture.inc, replay.inc to generate receiver.cpp. recpairs.py produced batch1-{0,1,143}.snap, batch1-receiver.csv and batch1-receiver-summary.csv. The input graphs have 12 independent chains, with 27 or 28 tasks each. On other DAGs a second path could intersect the first. These diagnostics only concern the supplied chains.

* Each graph contributed 16 candidate01 trajectories (run 101–116) with four snapshots from hot epochs indexed 4, 8, 12 and 15 starting at zero. At each, save the first projection, pre-projection order, donor membership, best, cheap, market origin, random state and bias. The ordinary branch exactly reproduced both the original next current order and incumbent after 256 attempts on every one of 192 snapshots. Market had not yet refreshed. Replicates from a trajectory are correlated. Standard errors for the best difference group them by trajectory within graph. Separately projected 24 archived V131 endpoints per graph (indices 12–35), giving 72 mature tests with 384 ordinary burst attempts and Ideal blend. The latter is a controlled intervention on a high-quality route. Candidate01 does not project in the late phase.
* Arm 0 uses ordinary repair, 1 samples a random background task, 2 chooses the worst new directed join by 0.000002 g R − S in the solver's integer units, excluding donor-only joins, and 3 samples a distinct eligible endpoint uniformly. Arm 2 chooses a background endpoint and breaks ties toward the worse other adjacency. Each selected endpoint releases its entire chain to be stably merged with the rest. The three intervention arms pay full uncapped edge charges. The DP minimizes the linearized objective with half the marginal fee price, retrying at full fee price on overspend. Accept only a true improvement over the projected state within B and at most half the first projection's nonnegative savings. This bounds the immediate transaction. Subsequent ordinary repair and later epochs are unconstrained except for the solver's standard budget checks on records. This is a feasible heuristic, with no claim to solve the fee-constrained DP exactly.
* All arms reset RNG before normal repair. The same number of top-level attempts can visit different internal nodes. Costs and G/E fields are recomputed. Raw g/e record G and E in thousandths, excluding constant Q. Summary G/E deltas below use real units. One bp means 0.0001 B. Retention is the signed saving on initially flipped pairs of original distance at least 33 which remain reversed. Net includes new flips. A negative pair disappearing can increase retained savings.

Hot means over the 192 snapshots. G and E changes and score differences compare the final current route or incumbent to the corresponding ordinary branch. Incumbent counts compare to the saved best.

| Arm | Immediate score Δ | After repair Δ | G Δ | E Δ | Kept / net bp | Best Δ | Best improved | Extra / ordinary μs |
|---|---:|---:|---:|---:|---:|---:|---:|---:|
| Ordinary | 0 | 0 | 0 | 0 | 18.33 / 17.47 | 0 | 129 | 0 / 1296 |
| Random path | .0577 | .0032 | 11.44 | .020 | 18.80 / 17.78 | .0090 | 126 | 103 / 1311 |
| Worst join | .0768 | .0163 | 38.31 | .101 | 18.46 / 17.09 | .0181 | 130 | 101 / 1306 |
| Random exposed | .0766 | .0236 | 30.05 | −.052 | 18.34 / 17.36 | .0233 | 133 | 91 / 1301 |

* First projection saved 21.03 distant bp on average. No hot current route reverted exactly to its start. The targeted arm directly gained 90.45 G and cut .181 E, then lost the E benefit in repair. Its best difference vs ordinary was +.0317, +.0092, +.0134 by graph 0,1,143. The random path controls gave +.0100,+.0099,+.0071. Targeted minus random was +.0091 overall with cluster SE .0054. The stronger random exposed control cautions against crediting worst-join selection.
* Mature targeted immediate +.0563 became −.0222 after ordinary repair and only +.00002 on the incumbent. Ordinary/random/targeted/random exposed set 4/4/5/7 records out of 72 and reverted to the starting order 11/11/9/8 times. Targeted kept 19.12 of 24.42 projected distant bp versus ordinary 18.17. Its added 94 μs preceded 9894 μs ordinary and 118 μs blend. No case for late deployment.

### End-to-end diagnosis

stage2-pairs.csv and stage2-summary.csv join each same-seed trial to its parent, cheap-start and candidate01 controls. Timing correction. The timed deadline is set on entry to solve, before market(cur). CSV time uses begin after this first market call, including subsequent market refreshes. Input and construction precede both. The .50/.51 s wall budgets and the logged search interval are distinct. Old rows did not record an exact initial-market duration, and subtracting time from the wall budget would include deadline overshoot. Across five short batches with the immediate targeted receiver (srepair, sselect, scredit) there are 17 matched starts per graph. Fixed budgets were 10240, 18432 and 15360 attempts. Wall budgets were .50 and .51 s. Totals across budgets describe these diagnostics only. The image of a remote reversal uses the candidate01 endpoint as reference, so these remote bp differ from the snapshot measure.

| Graph | Target vs 01 hot | End middle | Final | Fee | Quality | Risk | G Δ | E Δ | Strong Δ | Remote bp | vs cheap final |
|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|
| 0 | .101 | .002 | .030 | .020 | .013 | −.002 | 15.39 | .031 | 1.53 | −3.28 | −.083 |
| 1 | .118 | −.003 | −.016 | −.223 | .126 | .081 | 150.30 | −1.057 | 2.88 | −34.43 | −.151 |
| 143 | .045 | −.039 | −.030 | −.032 | .025 | −.023 | 30.56 | .306 | 2.00 | −11.16 | −.056 |

* The mean advantage of .0880 after hot search disappeared by the end of middle search (−.0133). Final vs 01 was −.0123 in 36 matched-work observations and +.0118 in 15 timed observations. Extra receiver time averaged 2.06 and 6.19 ms respectively. Combined −.0052, 26/51 wins, SE .0357. Against cheap start it lost .0964, 16/51 wins. On case 1 the improvement in both edge terms could not pay for the additional fee. The graph sample is three even when counting many seeds.
* audit2.py verified all 327 saved end orders including controls and exploratory arms, 1704 stored snapshot routes, and phase counts. verifySecond.cpp checked 960 single and joint uncapped surrogate DP optima by enumerating 9423 legal stable interleavings on generated small DAGs. No original input or scorer was changed.

### Counterexamples and next decision

Additional arms were exploratory, all reusing the identical snapshot files. batch1-*-summary.csv has paired timing and branch details.

* duplexgen.py / batch1-joint released both paths at once with at most one outstanding task on each across any prefix. Arm 4 gained .1375 immediately on hot starts, but retained only +.0097 on best. scattergen.py / batch1-scatter arm 4 released a background endpoint for every exposed join in one stable merge. Best +.0109, matched-size random +.0031. creditgen.py / batch1-credit arm 4 temporarily reduced marginal fee pressure while under the giveback limit. Best −.0018 alone and +.0115 with targeted repair. Its 18 end-to-end pairs gave +.0049 ± .0394 SE vs candidate01.
* seams2.csv explains the weak second-path selection signal. Ordinary hot repair preserved only 5 of 192 worst exposed joins, versus 1849 of 5936 exposed joins overall. Graph counts for the worst join were 0/64, 5/64, 0/64. aftergen.py / batch1-after tests targeting a surviving exposed join after ordinary repair, respecting any remaining allowance. It reads saved reference endpoints and makes no additional ordinary attempts. Its project columns use that endpoint and its inc columns use the reference best. The targeted extra DP improved 44/192 incumbents, +.0060 mean vs +.0047 for random. safter-*.csv found −.0975 in 12 end-to-end matched-work pairs vs candidate01, 3 wins.
* End-to-end mode key 0 parent, 1 cheap start, 3 candidate01. Modes 7/8/9 in srepair are random/targeted/random exposed. In sselect 7/8 are targeted/multi-endpoint. In scredit 7/8/9 are targeted/temporary fee pressure/both. In safter 7/8 are delayed random/delayed targeted. All end-to-end arms kept true scoring. No cap sweep, new release, or long-run request.
* Decision for the next turn. The hot advantage disappears during middle search. Investigate the middle transition directly by saving hot exit current and best with market and RNG. Cross current versus best as the continuation start with and without the 12-epoch reset. Measure whether the middle phase systematically drops earlier fee savings or recovers weak joins, including the cheap-start arm. This changes the premise from adding another receiver. Investigate propagation of high-quality moves beyond chain-rich graphs separately. No official improvement established. done=false.

## Turn 3, 07:44 UTC

Read problem.txt and INBOX.md. Only the earlier V159 report was present. Candidate01 stays frozen and official improvement is unverified.

### What happened to the early gain

phase3.py recomputed the log-mean additive point decomposition for the same 51 paired runs from srepair, sselect and scredit. phase3-pairs.csv and phase3-summary.csv distinguish between-arm comparisons at a checkpoint from each arm's own movement. All metrics refer to the best-so-far route. G and E use real units.

| Comparison | Score Δ | Fee | Quality | Risk | G Δ | E Δ | Strong Δ |
|---|---:|---:|---:|---:|---:|---:|---:|
| Target minus 01 at hot exit | .0880 | −.1309 | .1475 | .0714 | 178.14 | −.942 | 5.84 |
| Target minus 01 at middle exit | −.0133 | −.0962 | .0299 | .0530 | 36.25 | −.688 | 1.65 |
| Target minus 01 at finish | −.0052 | −.0783 | .0546 | .0185 | 65.41 | −.240 | 2.14 |
| Candidate01 through middle | .5244 | −.1576 | .4216 | .2604 | 510.47 | −3.440 | 11.98 |
| Target through middle | .4231 | −.1214 | .3032 | .2413 | 368.59 | −3.187 | 7.78 |
| Cheap start through middle | .4247 | −.0903 | .0412 | .4738 | 50.18 | −6.234 | 10.69 |
| Parent through middle | .5839 | .4651 | .0571 | .0616 | 72.73 | −.824 | −1.49 |

G rose in all 51 middle segments in each of 01 and target. The incumbent G gap shrank by 141.89 during the middle phase. Candidate01 gained more G across that interval. It includes ordinary moves, probes, route resets, blending and repricing, so phase endpoints cannot attribute the catch-up to any one operation. The reset experiment held later market origins fixed and compared cheap and 01 continuations only. It did not test the targeted arm. Individual edges may still have turned over. Target's quality contribution relative to 01 went from .2122 to .0695 at 10240 attempts, .1719 to .0614 at 15360, .0639 to .0041 at 18432, and .1136 to −.0194 across the timed pairs. The narrowing fee deficit cannot explain the overall loss. Stop receiver development. New hypothesis for continuation tests is that the route chosen when entering the middle, and independently the later periodic resets, may change the retention of profitable long moves and strong edges.

### Controlled continuation after hot search

make3.py instruments a copy of srepair.cpp with diary3.inc. run3.py, midanalysis3.py, effects3.py and verify3.py produced the tables in middle3/. Modes 1 and 3 are cheap construction as the starting current route and candidate01 respectively. Both keep the scored constructor as the initial best. No further receiver variants were tested.

**Design.** Save before the first middle route replacement, observation, pricing or probe. The snapshot includes current, best, cheap, the actual order that supplied the last market, constructor anchor, seeds, noise index, counters, bias and multiplier. Noise table regeneration uses the original run seed. Assert no prior jump history or outstanding edge penalties. First require an uninterrupted reference and a natural replay to agree at every recorded event. Then cross the entry choice (retain current or assign best once) with subsequent periodic resets (off/on). Suppress the normal entry reset in favor of the explicit choice. Later probe and late-burst resets remain independent of that choice.

Fixed-work comparisons start each subsequent epoch with the reference random stream, reference number of attempts and the original route as market input on every scheduled refresh. Candidate jumps still operate on the branch's own feasible state. This isolates direct effects with refresh origins held fixed, including when a reset and refresh coincide. It also means counterfactual paths can receive stale prices or reference knowledge. These are diagnostic comparisons, not directly deployable policies.

**Coverage and replay.** Per method and per graph use five 10240 runs (121–125), two 15360 (222–223), two 18432 (155–156), and one 36864 (301). At 18432 the first middle epoch is 36 with a native reset. There is no later periodic opportunity, so those six runs per method do not identify the periodic effect. At 36864 the first middle epoch is 72 with reset and market refresh, followed by a probe at 83 and another periodic slot at 84. At 10240 the probe at 23 precedes reset and market refresh at 24. At 15360 the probe at 35 precedes reset at 36 without a simultaneous refresh.

* All 60 reference continuations replayed exactly across 7134 event checkpoints. The factorial cell equivalent to native behavior also matched. The 54 preexisting runs matched archived final orders, phase scores, tree calls and node counts. The six extra 36864 trajectories tested simultaneous entry and refresh. Independently recomputed 4970 distinct route records within the twelve order dictionaries, including windows, precedence and budget. All 192 factorial probe opportunities produced a jump. The selected bond varied across the four branches on 31 of 48 probe slots. Probe timing, reset rule, branch RNG input and work were controlled. Forcing the same arc could be infeasible.
* Native cheap / 01 counts out of 30 each. Current differed from best at entry in 22 / 18 runs. Of nine native entry resets per method, six / nine changed the order. Of 24 subsequent periodic assignments per method, 20 / 10 changed it. Of 24 probes per method, 21 / 16 changed current on reset before jumping. Across factorial cells, 19 / 12 snapshots had both distinct entry orders and a later periodic opportunity. These counts explain why averaging all cells without reporting exposure understates uncertainty.

**Paired score effects.** Average over both settings of the other factor within each snapshot. Standard errors describe dispersion of the snapshot differences on three reused graphs. The changed subset restricts each paired contrast to an actual order change at that assignment, then averages available contrasts within the snapshot. It is descriptive.

| Factor | Method | Snapshots | Middle exit Δ | Final Δ | Final SE | Changed n | Changed final Δ |
|---|---|---:|---:|---:|---:|---:|---:|
| Best minus current entry | Cheap | 30 | .0090 | .0095 | .0164 | 22 | .0130 |
| Best minus current entry | 01 | 30 | −.0131 | .0008 | .0184 | 18 | .0013 |
| Periodic on minus off | Cheap | 30 | .0070 | .0023 | .0087 | 21 | .0020 |
| Periodic on minus off | 01 | 30 | −.0034 | .0005 | .0046 | 12 | −.0001 |

On the 24 eligible snapshots per method, periodic reset effects at finish were +.00285 cheap and +.00060 for 01. For 01, entry effects by graph were +.0372, +.0100, −.0447. On the twelve 01 snapshots with both opportunities the final interaction (entry effect with periodic resets minus without) was −.0201, SE .0093, after +.0133 at middle exit. Too few separate graphs and multiple contrasts to use this as a rule.

**Structure.** For a common anchor take the initial best-scoring constructed order, including in cheap-start runs. Remote fees use signed inversion savings on pairs separated by at least 33 in this anchor. Retained fees use just the subset still flipped from hot exit. The ordinary 01 incumbent kept 504.68 of 550.97 signed remote bp at middle exit, with net 523.58 after new flips. It kept 53.47 of 107.80 hot strong adjacencies and ended middle with 120.20 strong. Cheap kept 550.89 of 595.62 remote bp, net 564.71, and 51.77 of 101.70 hot strong adjacencies, ending with 114.17. Both lose many individual edges while the count of valuable edges grows. Resetting current can improve it immediately without improving best. Changing entry or periodic policy did not explain the bulk of the convergence.

### Pricing follow-up and timing

The cheap start supplied a lower Q+G to market, so a late price update could masquerade as a reset effect. mkprice3.py, price3.py and price3_summary.py restore the 54 archived-budget snapshots from the order dictionaries without a new hot run. One branch builds a fresh market at middle entry from the hot best. Another updates just the risk term of every loss and the cost slope at fixed scale and fixed candidate lists. Native resets are unchanged and later scheduled market inputs remain fixed. On 10240 attempts the cheap-start hot quality was 1.369 times the market input. The corresponding 01 ratio was .997. After a scheduled hot refresh at the larger budgets both ratios were within 1% of one on average at each budget. Across these 27 snapshots per method the two final effects were +.0320 / +.0242 cheap and −.0295 / −.0412 for 01.

refreshgen3.py then tested changing the actual epoch-24 refresh at 10240, checking agreement through the preceding reset. Skipping the update gave −.0431 cheap and −.0125 for 01. Updating only the two price terms using the same reference source gave approximately .0000 and −.0017 (SE .0238 and .0218). Approximate measured time was .074 / .072 ms against 8.06 ms mean for full refresh. The saved-work comparison cannot turn saved time into extra attempts.

sanity3.py generated a separate timed check changing only the first refresh. middle3/timing-0-3-333-0011-.50.csv has nine pairs per method, with one unchanged full refresh later. The deadline starts before initial market construction, with old CSV time beginning afterward. This instrument logs setup, actual search after setup and total solve interval separately. Full-control cheap means were 8.70 + 491.49 = 500.19 ms. Full-control 01 means were 8.49 + 491.63 = 500.12 ms. Input and construction are outside these diagnostic intervals. The cheaper refresh saved roughly 8 ms and added 794 / 674 mean attempts but finished −.0740 / −.0469 vs full control. The 01 treatment was already −.0826 at hot exit before that first refresh, evidence of wall-driven trajectory noise. Cheap was −.0006 then. No robust case for skipping market work.

**Decision.** Stop recipient repair, reset toggles and price-only replacement. No new release. Official improvement remains unverified. Next hypothesis is that repeated full candidate-list updates are valuable because they discover previously inaccessible successors. Test this directly by logging accepted edges newly admitted to the top-24 lists versus incumbent edges retained or dropped, then separately reuse the old lists with full refreshed loss potentials and use new lists with the old potentials. Hold price slope and risk fixed in that comparison. First check intersection and actual use, including on a sparse or wide graph, before implementing an alternative. No long runs requested. done=false.

## Turn 4, 08:02 UTC

Read problem.txt and INBOX.md, which still reports V159. Candidate01 remains frozen. Test whether the ordered market lists and the row/column potentials have separable effects after conditioning on identical current risk, scale and fee slope. Full-permutation sums include both sentinel edges, so every row and column occurs once. The potential part of a closed move cancels algebraically. Root choices, open continuation bounds, wing sorting, pruning and jump damage estimates need not be invariant.

### Epoch 24 audit

**Correction to Turn 3.** The 51-pair evidence concerns net incumbent G over a phase. It does not isolate the cause. I corrected the sentence above. The current experiment starts later, after the epoch-23 probe on these chain runs, and changes prices and list inputs only. It does not estimate a receiver effect.

**Design.** See lists4/README.md, outcomes.csv, cells.csv, effects.csv and summary.csv. The existing middle3/10240-*-121-refresh.plan files include hot snapshots and the event calendar. Restoring these and replaying up to epoch 24 also reconstructs witness and jump history. The reference state after the epoch-24 reset supplies all cells with one common market source, current Q+G, risk coefficient, scale and fee slope. The old ordered lists and old normalized potentials come from the earlier market. Old potentials are used with the current edge utility, so cell 0 differs from simply skipping a refresh. All cells use reference epoch RNG inputs and exact attempt counts, allowing internal work and actual decisions to differ. Ordered lists and row/column potentials are crossed independently. Full refresh matches all 2490 saved event checkpoints (30 runs) including orders, tree calls and nodes. Four short sparse controls made by the prior mid3 harness provide a separate mechanism check and matched all 234 checkpoints. audit4.py independently checked all 3734 order dictionary rows, costs, windows, precedence and scores.

**Cancellation.** Let w(x,y) be scaled risk-adjusted edge utility. Summing loss r[x]+c[y]−w(x,y) on a permutation including the two sentinel arcs uses every row and every column once. Old minus new total loss is exactly new minus old total w. This also holds for closed rotation, equal-length swap and join-pair placements because the multisets of heads and tails are identical. Term-by-term rent and protection are separate edge modifiers. They can affect gain. Travel fee uses its own price. Clipping or deferring the cost of one open arc breaks the cancellation in the partial objective.

* Across all four cells and four graphs, 738708 checks, including repeated proposals across arms. Sample the first 4096 eligible rotation and bridge checks per cell, improving provisional pair selections up to that cap, and all executed chain jumps. With the actual float market tables and double accumulation the largest old/new closed discrepancy was 1.61e−6 in normalized solver units. For rotations, swaps and pairs, subtracting the accumulated parent and restoring the fee term in the computed gain matched the current loss-table sum within 2.22e−6. For longer jumps a float-only sequential sum reached 3.06e−5. Rounding can matter at close ties. cancel-summary.csv has the per-shape maxima and denominators.
* Changes can still act through the worst proposed loss, partial queue, wing score, root tournament, damage estimates and pruning. In 60 chain comparisons changing only potentials, 44 first decision differences were on the first attempt. In 42 the old side was storing a continuation. In 15 the three logged cut indices were the same but the next endpoint differed. Changing only lists, the first difference involved a wing in 36/60, a bridge lookup in 8, a pair nomination in 4 and a pair insertion in 12. Median offsets for first logged decision / first different current order / first different incumbent were 0/2/329 for potentials and 1/4/324 for lists. The two contrasts per snapshot share data. Step hashes detect differences at attempt boundaries and can miss a transient change between attempts. One example on graph 0, cheap run 121, is in 0-diverge.csv. At attempt 7262, changing potentials switches the continuation port from 299 to 141 for the same logged cuts. Switching lists instead first changes wing selection at 7264.

### Does refreshed membership provide new profitable joins?

The answer is largely negative on this small archive. Prefix and rank changes are common even for edges retained in both lists.

* Across the full-refresh chain cells, 71933 of 474480 non-sentinel directed top-24 slots were newly admitted. Of 3382 actual list nominations on accepted paths, 302 came from outside that directional list, 197 advanced into the generator's prefix from elsewhere within the old top 24, and 1300 improved rank within a prefix they already occupied. Of the 302 admissions, 64 were already in the opposite list. Among top-9 nominations specifically, 12 were newly admitted and 37 promoted into the prefix. A nomination can help locate an insertion without its edge surviving the accepted transaction. The 3382 count includes both nominations of a two-list move, excluding sentinel queries.
* Of 19732 accepted top-level groups on chains including 170 jumps, 2359 had at least one non-sentinel nomination. Their 49557 component moves include 46295 local rotations, 2219 remote rotations, 442 pair placements, 403 band swaps, 28 list swaps and 170 jumps. Multi-step moves count only ancestors of the accepted closure. A rejected outer pair discards its nested tree trace. Unaccepted trial states may still have set the incumbent.
* 4246 final directed edges differed from the source across the 30 full chain cells. For 588, at least one directional list newly contained the edge. The first observed accepted appearance was local for 545 and directly nominated by a list for only 18. 580 appeared at some point through local moves. Of the 394 absent from both old lists before admission, 368 first appeared locally. Four final changes had no observed accepted origin. The trace does not claim exact ancestry through blend, transient record updates or incidental jump edges. On sparse, 33 of 36 newly listed final edges first appeared locally, none was first directly nominated. See first-totals.csv. An edge being reachable locally does not rule out an indirect effect of a list-guided search.

**Paired effects.** Mean marginal score change averages over the other factor inside each snapshot. Full minus old compares both refreshed to neither, conditional on common current prices. Fee, quality and risk use the additive log decomposition. Δ kept is the change in signed remote savings retained in the endpoint, in bp of B. Reference inversions are measured from the common scored constructor to the epoch-24 market source, original distance at least 33.

| Graph | n | Lists | Potentials | Full minus old | Fee | Quality | Risk | Δ strong | Δ kept bp |
|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|
| 0 | 10 | .0253 | .0166 | .0419 | −.0405 | .0196 | .0629 | 2.3 | −5.06 |
| 1 | 10 | −.0047 | .0325 | .0278 | .0107 | .0201 | −.0029 | .8 | −1.73 |
| 143 | 10 | −.0066 | −.0219 | −.0285 | .0013 | .0194 | −.0492 | −3.8 | 1.72 |
| Chains | 30 | .0047 | .0091 | .0137 | −.0095 | .0197 | .0036 | −.23 | −1.69 |
| Sparse | 4 | −.0132 | .0259 | .0127 | .0540 | .0305 | −.0718 | 2.0 | 3.80 |

The chain snapshot SEs for list and potential effects were .0099 and .0106. The list effect was +.0276 with old potentials and −.0182 with new, interaction −.0458 (SE .0244). Main effects also changed with starting scheme. Cheap-start list/potential effects were −.0164/+.0242. Candidate01 gave +.0258/−.0061. These are correlated synthetic observations on three graphs.

**Work and elapsed time.** Means in the full cell from the epoch-24 treatment point through the end. The extra market installation for the diagnostic and buffered file output are excluded from the search column. Measurements include trace computation. All cells compute a full market before mixing inputs and cannot estimate wall savings of a production shortcut. timing.csv includes the other three cells and both starts separately.

| Graph | Attempts | Tree calls | Nodes | Accepted groups | Market ms | Search ms | Retained / source bp | Strong held / final |
|---|---:|---:|---:|---:|---:|---:|---:|---:|
| 0 | 2931 | 2753 | 33883 | 664 | 9.49 | 105.01 | 520.43 / 534.59 | 81.4 / 119.4 |
| 1 | 2906 | 2732 | 33956 | 625 | 8.90 | 101.14 | 652.74 / 673.46 | 72.6 / 109.8 |
| 143 | 2930 | 2757 | 33791 | 684 | 9.74 | 107.05 | 386.07 / 401.19 | 79.6 / 122.6 |
| Sparse | 2320 | 2192 | 24956 | 331 | 5.98 | 84.90 | 117.49 / 129.02 | 203.0 / 249.5 |

**Rank-only diagnostic.** To distinguish membership and ranking, define a bijection T for each list direction. It fixes common entries and pairs dropped entries in old rank order to arrivals in new rank order. T(old) changes only membership. T⁻¹(new) gives old identities the new rank permutation. Their joint result is exactly new. hybrgen4.py and hybrids4.py ran both hybrids under each potential choice with a fresh full replay assertion. hybrids4_summary.py uses the original four cells for the endpoints of this decomposition. Hybrid-summary results depend on how dropped and arriving items are paired. This convention is one controlled intervention.

| Graph | Membership Δ | Rank Δ |
|---|---:|---:|
| 0 | .0199 | .0054 |
| 1 | −.0179 | .0133 |
| 143 | .0015 | −.0081 |
| Chains | .0011 | .0035 |
| Sparse | −.0020 | −.0112 |

Chain SEs are .0067 and .0083. For candidate01 the two effects are +.0132 and +.0126, for cheap −.0109 and −.0055. No independent expected-score claim is justified.

**Decision.** No candidate02. The new INBOX.md message reports V166 at 910.740, 25 positive points and 10/3/12 vs V131. It supplies no ablation establishing causal transfer. Keep this investigation independent. The short-term value of a remote expansion remains unresolved. The prevalence of local winners cannot tell us whether remote search was needed to obtain the earlier steps. Next instrument each expanded node immediately before remote() with the local closing margin and a copy of the top continuations. Measure how often remote enumeration overturns an existing acceptable local closure versus creating the first feasible continuation, and measure time spent on each. In a paired branch omit remote enumeration only when the local move already closes the tree, using an RNG-matched discard arm to distinguish changed decisions from throughput. Include a wide instance where proposals are less constrained. No long-run request. done=false.

## Turn 5, 08:19 UTC

Read problem.txt and checked INBOX.md. Candidate01 remains frozen. No new release. No long searches. The supervisor's later message reports a reversal between short and full V166 ablations on different input sets. Our local evidence cannot establish official gains.

**Trace repair first.** The original emitter ordered fields by version, then direction. Fixed tape4.inc, fork4.cpp, the compiled diagnostic, lists4/README.md and all five diagnostic legs headers to oldOut, oldIn, newOut, newIn. Verified byte-identical CSV bodies, recorded body SHA256s in lists4/named-ranks.csv. ranks4.check_columns independently reads the named columns and looks up source rows and destination columns in the ordered dictionaries. It passed 670720 rows, including smoke. The middle fields differ on 60514 full-cell chain rows. The prior positional analysis remains valid. No search was run to correct headers.

### Opportunity first

Baseline is the fully refreshed natural path from the prior epoch-24 checkpoints. Across 30 chain schedules the earlier logs show 19550 committed tree closures in 1016295 nodes, 18646 ending locally or with a band swap. 863 of these paths contain an earlier remote rotation. Of 545 locally first-observed newly admitted endpoint edges, 33 had earlier remote ancestry. In remote5/prior-local.csv, 22 had one, 10 had two, and one had three earlier remote moves. These are 45 edge–ancestor occurrences across 28 distinct affected groups. The denominator counts edges, and a single ancestor may contribute to several edges. The 1.93% ratio bounds committed closures per expanded node. It omits inner trees that close but are rejected by the outer pair move. The new profile found 22982 closures before that check, of which 3432 were rejected. There were 22048 local-stage closures, but only **4614 actual remote calls after one**. Those calls used 18.15 ms out of 2913.34 ms of traced search, 0.62%, or 0.79% of measured enumeration time. A threshold crossing alone supports no large speed claim.

Full replay was exact at all 3150 post-hot reference checkpoints, including the 426 new dense and wide checkpoints. All 210 matched-work endpoint orders and scores were checked against the instances. audit5.py additionally matches every winning tree path's sequence of generators to the prior full-cell logs for chains and sparse. Windows, degree and family all differ by graph. Each non-chain row has only four starts on one graph.

| Graph | Nodes | Remote calls | After local close | Time share | Improved closure | First closure | Previous parent led | Remote took next pop |
|---|---:|---:|---:|---:|---:|---:|---:|---:|
| 0 | 338830 | 68925 | 1586 | .64% | 86 | 247 | 41281 | 2360 |
| 1 | 339558 | 70712 | 1478 | .60% | 77 | 273 | 42189 | 2472 |
| 143 | 337907 | 68798 | 1550 | .63% | 76 | 269 | 41432 | 2397 |
| Sparse | 99822 | 10253 | 147 | .31% | 26 | 126 | 7121 | 922 |
| Dense | 89831 | 8957 | 209 | .37% | 33 | 116 | 5951 | 794 |
| Wide | 90454 | 70780 | 692 | .43% | 360 | 1912 | 55934 | 15583 |

The last column counts immediate pops from the newly evaluated node conditional on an earlier parent leading after local search. A qualifying leader beats the expansion floor and ties go to the older parent. The counts include actual band competition. A later pop of a buffered remote arc is separate. On chains 12684 remote continuations won the immediate global pop, but 14504 more remote pops used an older node. Of those immediate wins only 20 created a first viable continuation with no already competitive candidate. An existing choice does not imply that a remote candidate will go unused.

* Local, remote and band stages took 1372 / 638 / 277 ms in the chain sample. At roots 164 of 2041 eligible calls improved on a local closure, deeper 75/2573. Ordinary epochs gave 129/2729, protected jump epochs 110/1885. Mean closure improvement conditional on overtaking was .7275 in normalized search utility. In wide it was .9381. Search utility includes temporary rents, protection and cost pricing. It is not a point gain.
* Intermediate children set 28 chain records (+.1034 summed points), one immediately on a remote pop and two with earlier remote ancestry. Final closures set 865 (+5.3642). On wide all three intermediate records arose on remote pops, and 178 records came at closure. These counts exclude other paths to a record, including the pair's initial insertion and blending.
* Of 2219 committed remote-generated chain rotations, only 415 crossed any pair initially at least 33 positions apart in that component. Wide gave 3097/5230. With positions measured instead at tree entry, 394/1766 committed chain paths containing remote moves had a net distant flip, versus 554/17784 paths with none. Wide gave 1626/2032 and 156/377. These are associations with accepted paths. They exclude the initial pair move in a nested tree. Net inversion fees were checked against exact integer cost differences.
* With an older parent leading at key ≥0, remote took the next pop on 5164/90640 chain calls, 8926/31600 wide. Among these immediate displacements, 328 and 995 respectively survived in committed paths, with 24 and 146 occurrences on paths whose closing move set a record. Multiple occurrences can be on one path. The same condition produced 288 chain and 867 wide immediate remote closures which survived band competition. Rejecting this work can discard valuable closures as well as continuations.
* Counterexamples in remote5/examples.csv. Chain 0 run 125 mode 1 step 7872 has a prior leader .94242 displaced by .95616, with a distant flip and a local record-setting closure. Wide run 431 mode 1 step 8565 has two competing remote ancestors which both displaced leaders above 1.2, then closed locally. At wide step 9989 the local margin was already 1.43946 but remote raised it to 2.34360, with a record and net distant savings. Chain 0 run 123 mode 1 step 8948 is a remote continuation that beat a .74113 leader and reached a local record without a single net distance-33 flip.

### Matched interventions and decision

Compare the same epoch-24 entry and reference schedule, including the same attempt counts and epoch RNG starts. Compute-and-discard executes remote then restores answer, winner, local queue, count and threshold, retaining the actual noise advance. A separate skip omits the entire remote call. Both continue into the unchanged band code. The diagnostic checks actual unsigned noise advance against all post-filter candidates including possible() early exits. On chains those exits account for 31636627/32372090 remote draws. Later within-epoch RNG can diverge once search decisions change. Comparisons with discard diagnose sensitivity and do not separately identify all long-run randomness.

| Filter | Graph | Discard − full | Skip − full | Skip − discard |
|---|---|---:|---:|---:|
| Local closure | Chains | .0060 | .0142 | .0082 |
| Local closure | Wide | −.0076 | .0047 | .0123 |
| Prior leader ≥0 | Chains | −.0064 | .0075 | .0138 |
| Prior leader ≥0 | Sparse | −.0204 | .0171 | .0375 |
| Prior leader ≥0 | Dense | −.0275 | −.0365 | −.0090 |
| Prior leader ≥0 | Wide | −.0627 | −.0886 | −.0259 |

No timed treatment for the local-closure shortcut. The earlier-parent region at any competitive key used 12.18% of chain and 28.13% of wide profiled search time. For the narrower nonnegative condition, actual skip versus discard reduced measured remote time by 9.88 and 32.56 ms per continuation respectively. Absolute cross-batch clocks shifted substantially. Because of this opportunity, timed5.py tested only the nonnegative condition in a copy of candidate01 with no profiling. Four fresh paired seeds per graph, alternating order, 420 ms internal budget from before input. This applies throughout post-hot search, whereas the replay applies only from epoch 24. The wide shortcut lost 4/4, mean −.1308. Chains split 6/12, mean +.0637, median +.0141, SE .0675, graph means −.0239, +.2446, −.0294. The graph 1 gains do not generalize.

**Decision.** Drop both broad skip rules. The promising cost is the nearly always unsuccessful remote candidate check on long-chain constraints. Only 3.53 of about 155 remote draws per call got past possible() on chains, versus 47.83 sparse, 22.63 dense, 148.06 wide where this filter is inactive. The next experiment should separate wing construction from per-candidate checking time, then try grouping by the common middle cut and testing its cached admissible bounds before invoking full triangle evaluation. Preserve enumeration order, all failed-candidate noise draws and winning paths. Require exact replay and a speed benefit before considering changing the solver. No new release, done=false.

**Separate feasibility finding.** An inbox note prompted an isolated witness on frozen candidate01. rescue5.cpp includes it unchanged. After 20 initial synthetic attempts found no witness, tighter position windows and more precedence constraints gave rescue5.py seed 26. Start from the cheapest constructor in an in-memory 24-task case. Choose B retrospectively at the minimum cost in a first-temperature batch, then replay from the same state and seed. Cost 762577998 reached B=761598965 at step 298 and ended the batch at 783733832. The existing batch save missed feasibility. Immediate save after step(temp) at t.c<=B captured a legal route. This is a fee-loop witness only, bypassing earlier rescueSlots and later recovery. It does not establish an end-to-end failure. For future descendants check before the next step and call save() to recount stale g/e, verify legality, then return on record>=0. Do not pass the stale route straight to keep(). No frozen file changed.

## Turn 6, 08:36 UTC

Read problem.txt and INBOX.md. Recounted the edge–ancestor distinction above. Hypothesis is that offsets (3 and 5) disproportionately supply accepted remote moves on long chains. Measure opportunity, rejects, time, continuations and records by actual generator. First optimize the repeated tests with exact semantics. Existing possible() already memoizes lo/hi. Historical frozen files remain unchanged. Any future solver descendant must save a fee-feasible step immediately via Fee::save() and check record. Controls retain the original search.

### Generator evidence

makeprof6.py modifies a diagnostic copy of profile5.cpp. runprof6.py replayed the same epoch-24 reference intervals and summary6.py reconciled the generator totals with Turn 5. All 3150 reference checkpoints matched. Counts below use the 30 chain snapshots, including nested pair searches. Attempts are individual extra(i,j) calls, including repetitions. Pass is the number reaching triangle after geometry, radius and bounds. Held counts continuations that survive the local, remote and band competition in a still-expandable node. Pop includes delayed selections across parents. Commit counts winning-path components after outer acceptance. Far means the component inverted a pair starting at least 33 positions apart. Record counts committed components that themselves improved the incumbent, distinct from all occurrences on a record-setting path.

| Generator | Attempts | Pass | Held | Pop | Commit | Far | Record | Time share |
|---|---:|---:|---:|---:|---:|---:|---:|---:|
| 1 paired wings | 5631331 | 16101 | 276 | 224 | 49 | 9 | 3 | 8.93% |
| 2 outgoing + successor | 9694917 | 26068 | 728 | 490 | 95 | 16 | 7 | 15.66% |
| 3 outgoing + offset | 10772130 | 335483 | 28961 | 12877 | 958 | 187 | 20 | 18.04% |
| 4 incoming + predecessor | 9694917 | 26929 | 646 | 476 | 87 | 14 | 2 | 15.62% |
| 5 incoming + offset | 10772130 | 330882 | 28706 | 13121 | 1030 | 189 | 18 | 17.83% |

The two wing shortlists cost another 23.93% of measured remote work. Offsets 3 and 5 supplied 1988/2219 commits and 376/415 distant components. They used 35.86% of remote time and produced 92.28 committed moves per million attempts versus 9.23 for generators 1/2/4. Among 21544260 offsets, 136221 were out of range, 1452443 failed radius and 19289231 failed the cached middle-cut bounds. Of 666365 passed, 299615 lost to score thresholds, 95915 failed undo tests, and 209683 failed full move legality. Of 61152 remaining, 877 took provisional closure and 60275 entered a queue. One intermediate child and 38 final closures from these generators updated records before outer acceptance. There were 90 distinct record attempts containing a committed offset versus 14 containing another remote generator, with possible overlap. This describes use under an existing enumeration order and search policy.

| Graph | Wing % | Offset % | Offset commits / million | Other commits / million | Offset far / all far | Offset / other direct records |
|---|---:|---:|---:|---:|---:|---:|
| 0 | 24.21 | 35.85 | 92.48 | 10.27 | 105 / 121 | 10 / 4 |
| 1 | 24.09 | 35.57 | 92.64 | 4.95 | 163 / 173 | 16 / 2 |
| 143 | 23.47 | 36.18 | 91.70 | 12.59 | 108 / 121 | 12 / 6 |
| Sparse | 15.78 | 41.80 | 164.82 | 111.04 | 40 / 60 | 4 / 16 |
| Dense | 15.99 | 41.53 | 158.33 | 132.51 | 22 / 36 | 3 / 6 |
| Wide | 17.06 | 35.87 | 217.23 | 426.75 | 1015 / 3097 | 9 / 137 |

Wide reverses the chain result. Its 1593 offset commits include 144 closure moves, while the 3637 others include 1703 closures. Even on sparse, higher offset commitment did not imply a larger contribution to records. Per-generator clocks are short and noisy. Each inner-loop batch has one timer pair, adjusted by subtracting the run's mean empty-pair cost. This is approximate and still includes counters.

### Exact fixed-wing implementation

hoist6.inc normalizes an incoming wing by reflecting cut coordinates about n. Let p be the fixed wing and H the root in that orientation. For p below H only p < q < H can enter. If H−p is within radius no q can enter, otherwise both five-offset series lie strictly inside, with duplicates preserved. For p above H the admissible exterior intervals have q below H or above p. Radius cuts off the near ends. The same two possible() bounds at H and p apply to all exterior proposals, including partner and ranked lists. Evaluate them once in the correct orientation, keep original order and bulk-advance only a tail with no more eligible triangles. Rejected geometry and radius do not advance noise. An eligible but infeasible cut uses two draws hot or one later. Full Move::ok remains in triangle. The interior shortcut relies on radius ≥ 5 (current minimum 8).

check6.py matched all 42 original 10240-attempt endpoints from construction, including all six inputs and both starting schemes. The SHADOW build ran the old and new remote routines on the same expansions. It asserted identical ordered (i,j,noise index) for every evaluated triangle, reference noise consumption, final RNG state, queue entries and priority/port, answer, winner and threshold before band. This covered 167309 hot calls with 54411062 noise draws and 515580 later calls with 79211988 draws. Both uninstrumented binaries also matched final orders and both RNG states for every timed job.

speed6.py alternated baseline and optimized execution within pairs, reversing order for each repeated seed. Both use the same fixed-work driver with an unchanged baseline operator, no per-move profiling. Measured from immediately before solve through its return, including market, excluding input and construction. 24 pairs, two seeds per graph twice, 18 faster. Geometric throughput +5.43% overall and +6.94% on chains. Aggregating repetitions first gave 11/12 faster seed pairs. Improvements by graph 0,1,143,sparse,dense,wide were +.64%, +11.43%, +9.06%, −.50%, +5.94%, +6.52%. Code layout, workload and scheduling noise can affect these numbers. No conversion to official points.

### Distinct proposals and decision

* First screened unsupported wings before the top-k cut. For an exterior wing, test the nearest possible eligible cut on each side. For an interior wing, intersect window and dependency constraints of its extreme tasks on the middle split. This modest necessary-condition screen altered the shortlist but lost 12/20 pairs, −.0535 mean and about 6.3% more time per fixed workload. Shelved.
* An additional proposal used the other endpoint of a departing block of one to five tasks. Look up the far end's outgoing list for a right shift or the first task's incoming list for a left shift. Avoid existing wing combinations and preserve exact legality. Across 18 pairs it gained .0233 vs hoisting alone, 9/18 wins. The same-draw sham advanced noise on exactly the offered candidates without evaluating them. Proposal minus sham was −.0477 with 6/18 wins, including −.0044 in 9 chain pairs. These branches match noise at an identical proposal state, not after later divergent decisions. The instrumented active replay matched all 18 proposal orders and RNG states. On chains, 252 new components survived, 46 distant, in 248 accepted paths with 34 record attempts. Wide had 676 survivors, 438 distant, but lost all three comparisons to sham. No adoption based on raw survivor counts.
* Retain the exact speedup and rescue guard for review. offset6/hoist-review.cpp is an unreleased standalone 54852-byte draft, SHA256 e8204920f9f67b64aec76e3e99498381c95a0869476f9800bfa1940ef8d8e6a4. It excludes both speculative proposals. It compiled with GNU C++23 and passed both samples. Calling its actual cheapSearch on the seed-26 isolated witness saved the step-298 order with fee 761598965 and matched the manually replayed seed and permutation. This is an isolated check, not a full rescue guarantee. Frozen files and READY.txt remain unchanged.
* Next investigate extracting extra gain from the first still-open seam after a remote offset. Test a small directed lookup of the two *next* legal continuations for a competitive queue head against spending the same work on ordinary continuation. Limit the extra work to viable cuts, track ties and delayed pops, and compare at matched work and time. Do not just add more raw gap candidates. No long tests requested. Official improvement remains unverified. done=false.

## Turn 7, 09:00 UTC · Repeated continuation slots

Read problem.txt and INBOX.md. Candidate01 and the Turn 6 review source stay frozen. Hypothesis was that different generators, or repeated interior offsets, could spend several of the four continuation slots on one child and then expand that child repeatedly. Compare an exact max-key policy against both the hoisted parent and discarding repeats only after truncation. The supervisor welcomes independent review of a distinct mechanism with mixed evidence.

### Reproduction and opportunity

queue7/summary.csv aggregates 42 exact 10240-attempt replays using the Turn 6 inputs, seeds and construction modes. Final order, cost, quality, risk, RNG seed and noise index matched all archived rows in offset6/shadow.csv. The post24 rows match the Turn 5 interval, including 1016295 chain and 90454 wide nodes. The hot and cool rows partition the whole replay. Each occupied slot is counted once after all generators and band checks, only for open nodes with expansion budget left. Exact identity requires the four cut indices and the open port under one parent. Equal moves from different parents remain distinct. Excess counts a multiplicity k as k−1.

| Graph / interval | Excess / occupied slots | Repeated / all pops | Parents popped twice on same move | Accepted paths with repeats | With new next option or direct closure |
|---|---:|---:|---:|---:|---:|
| Chains hot | 1757 / 524335 | 528 / 135364 | 464 | 16 | 8 |
| Chains cool | 10520 / 5072230 | 5025 / 1471489 | 4475 | 63 | 3 |
| Chains post24 | 7020 / 3084624 | 3479 / 933879 | 3078 | 34 | 1 |
| Wide hot | 9967 / 62826 | 1443 / 15719 | 1262 | 22 | 7 |
| Wide cool | 84787 / 675492 | 18409 / 171221 | 15657 | 422 | 75 |
| Wide post24 | 44645 / 321608 | 10577 / 82493 | 8883 | 133 | 29 |
| Sparse all | 6380 / 628679 | 2491 / 213090 | 2091 | 26 | 3 |
| Dense all | 6118 / 742080 | 2343 / 209046 | 1900 | 44 | 1 |

* On chains 12109 of 12277 excess slots crossed generators, with 168 repeated within offset generators. On wide those counts were 94621 and 133 of 94754. The common wide combinations were outgoing ranked plus outgoing offset and the mirrored incoming pair. All 30239 repeated pops across six graphs were delayed relative to the originating parent. In 10846 of the 19852 wide repeats, at least one other expansion intervened after the first pop of that move. The chain count was 2308 of 5553. No immediate duplicate child itself set a new incumbent.
* The max-key shadow replay could fill 93889 of 94754 vacated wide slots and 11156 of 12277 on chains. Among 76861 wide parents containing a duplicate, 28132 were never selected. Of the remaining parents, 16849 both had a real repeat pop and a spare distinct alternative. On chains these counts were 11042, 2293 and 4545 respectively. This is opportunity rather than a realized gain.
* Repeats have value. Identical children had the same root, permutation, cost and gain. They never immediately closed during cool search because immediate closure then uses deterministic gain against one unchanged target. Different continuation noise still produced at least one option absent from the initial queue on 11047 of 17178 comparable wide cool repeats. Of 444 accepted wide paths with repeats, 82 used a new next option or a direct closure, and 57 occurred during record-setting attempts. Hot repeated children closed directly six times on wide and eight on chains. A new next option is a signature absent from the original child's four slots, not necessarily a previously unevaluated move.
* Counterexample from queue7/witnesses.csv. Wide run 431, cheap construction, work 9036, parent 1. The same rotation (362,395,395,399), port 486, was popped from generators 3 and 1. The repeated child exposed two new options and used one in a record-setting accepted repair. Graph 0 run 123 work 6765 also used a new option after a band move was picked twice from different generators. Blanket suppression loses these retries.

### Distinct queue test

Candidate02 retains all noisy samples and closure evaluations before duplicate merging. A better repeat moves its existing slot upward. The continuation threshold stays at the floor until four distinct live options have been found. Once full, the fourth key is monotone. A discarded lower sample cannot become a future top-four maximum. Local rotations are unique at a fixed root because each ordered cut triple places the root uniquely on the left, right or middle. Only remote and band insertions need to scan the existing queue, including its local entries. No cross-parent memoization.

* Proof build independently re-enumerated 140155 expansions with remote or band enabled, including hot and cool search. It removed top-four pruning while retaining the ordinary queue floor, stably sorted 4745499 offered continuations on open nodes, took the best four distinct signatures and matched all 433479 retained slots exactly. All closure decisions, RNG endpoints, and six active final outputs matched. Preserving draws means within an identical expansion. Once a different child is selected, the search trajectories can diverge.
* In queue7/matched-pairs.csv, 10240 top-level attempts per arm from the scored constructor. Max-key fill vs exact hoist gave +.0518, SE .0422, 12/21, including +.0485 chains, +.0161 sparse, +.1508 dense and +.0130 wide. The mean components were fee +.0336, quality +.0093 and risk +.0089. Net remote savings relative to the common scored constructor increased 5.73 bp and retained hot savings increased 9.69 bp. Full versus parent averaged 62732 vs 62513 expanded nodes, so this matches attempts, not node cost. Post-truncation removal alone vs parent gave +.0186, and max-key filling vs removal +.0332. In six extra wide pairs max-key vs parent gave +.0303 in 5/6, versus removal +.0157 in 3/6. Pooled fixed work vs parent +.0470 in 17/27. No component is independently proved to help.
* The two uninstrumented short timed builds alternate order across paired seeds and share 340 ms internal wall budgets including input. Across six graphs and four seeds each, mean +.0348 (SE .0227), 15/24. Wide gave +.0172 initially and −.0153 on six fresh pairs. All ten wide timed pairs averaged −.0023 (4/10). Pooling all 30 pairs gave +.0248 (SE .0187), 17/30. A high duplication rate is not a predictor of an end-score gain. Six reused synthetic inputs, varying resolution and extra sampling on wide preclude an official estimate.

### Conditional repair experiment

Because chains had only .35% repeated pops, I also tested the proposed seam continuation. At a still-open cold child reached through generator 3 or 5, require two viable child continuations, two remaining expansions and no enclosing pair transaction. Clone the exact decision state. The focus arm spends both expansions on the child's two top options. The ordinary arm takes the two sequential global queue winners, allowing a new grandchild to compete. Both branches use the same initial noise, evaluate exactly two nodes even if the first closes, and compare the best above-target closure by search gain. If no acceptable budget-feasible closure exists, use the unmodified tree root. This is a local best-of-two diagnostic, not the production early-stop policy. Restore the live search state after the comparison. All 21 mode-3 endpoints and final RNG states matched the archive.

On 15316 chain forks focus closed 330 times against 536 ordinary, with 28 vs 52 record opportunities. Of 6249 cases where this seam already led, focus closed 253 vs 315. The subset with initially positive savings from distance-33 flips comprised 1145 probes. The mean 0.923 bp initially saved left only .0146 bp in the focus answer vs .0173 bp ordinary. Focus changed actual G by −.0708 and E by +.00110 against the root. Ordinary changed G by +.0750 and E by −.00108. Focus won 8, lost 28 and tied the remainder. Probe rows share trajectories and record opportunities are counterfactual. Wide also lost on closures, 976 vs 1485. Do not reserve the next two expansions for the most recent seam.

**Decision.** Release candidate02 for independent screening, with its repeated-slot risk explicit. No official gain established. The immediate-save guard captured exactly step 298 of the isolated witness. Next test whether queue diversity should extend to children with different moves but the same unresolved seam. Measure follow-up overlap conditional on different tabu predecessors and position first, preserving distinct route states. Do not merge by port alone. No long-run request. done=false.

## Turn 8, 09:16 UTC · Priority from repeated noisy proposals

Read problem.txt and INBOX.md. Candidates 01 and 02 remain frozen. The supervisor now reports limited shared time. This turn studies priority within one parent's exact (four cuts, open port) signature. It makes no cross-state seam merges. Candidate02's previous +.04701 in 27 fixed pairs (SE .03282) and +.02475 in 30 timed pairs (SE .01867) were inconclusive. Graph 143 lost 4/5 original fixed pairs and 3/4 timed. Wide averaged −.00229 timed. The six repeated graphs, changes in expanded node count and short clocks do not establish an official ranking. The old two-expansion seam probe could spend both slots on the same child.

### Complete-offer evidence and provisional decision

On an open, expandable search parent the non-noise term of a signature is fixed. If draws were independent standard Gumbel, F(z)^k = exp(−k exp(−z)) = F(z−log k), so max has an amp log(k) shift. The actual generator uses a 65536-entry cyclic table. Eligibility, hot closure and reaching a particular parent can condition observed draws. The measured effect below is on the actual selected population, without an independence assumption.

mult8/heads.csv, multiplicities.csv and repairs.csv cover 42 runs on each of two policies. Arm 0 is the original maximum, arm 1 keeps only the first continuation draw. Every proposal still samples closure and priority. A legitimate first draw below even the initial floor still blocks later priority draws. Re-enumeration disables the floor and top-four pruning for collection, retains legality and no-undo requirements, and sorts the complete set for maximum, first and a shadow max minus amp log(k). All signatures including discarded ones are rescored. The latter is a same-state shadow only. No live-slot correction. Both live policies matched their respective ordered distinct top fours. Shifted thresholds affect how many losing proposals need a legality check. They do not affect closure decisions or RNG for a fixed input expansion. Each of the 84 non-audit fixed runs reproduced its audited endpoint order, seed and table index, with the released policy also matching all 21 prior mode-3 orders.

Initial comparison, first minus max: 42 matched-work pairs averaged −.0225 (SE .0256), 21 wins. 24 alternating short timed pairs averaged +.0028 (SE .0266), 11 wins. No release indicated. Next within this study, test marginal priority at the exact fork where it changes a real global pop. Compare one expansion each with the same parent pool, RNG and inherited taboo history before drawing a conclusion about generator agreement.

### Multiplicity and finite-table results

In the 42 max-key runs, 2639605 expansions included 112271 immediate closures and 300227 open terminal expansions with no further allocation. On the remaining 2227107 open parents, the unpruned oracle examined 217225187 legal, non-taboo continuation samples. 172254226 lay below the initial floor and 200124788 did not beat the live threshold. A closure candidate is still evaluated even when its continuation key is ineligible. 943561 signatures appeared at least twice, and 11363 of them had a first draw below the floor but a later one above it. All duplicate groups had more than one generator label, though a generator can also repeat inside a group.

| k | Signatures | Mean (max−first)/amp | log k | Actual bonus | Mean amp log k | Max heads | First heads | Corrected heads |
|---|---:|---:|---:|---:|---:|---:|---:|---:|
| 1 | 215242205 | 0 | 0 | 0 | 0 | 2017206 | 2028770 | 2028536 |
| 2 | 856784 | .6950 | .6931 | .06940 | .06922 | 62171 | 54008 | 54231 |
| 3 | 79373 | 1.0951 | 1.0986 | .11044 | .11088 | 13474 | 10591 | 10606 |
| 4 | 5803 | 1.4043 | 1.3863 | .14001 | .13886 | 1457 | 1029 | 1037 |
| 5 | 1533 | 1.6004 | 1.6094 | .16480 | .16467 | 477 | 336 | 326 |

Use multiplicities.csv for all cells including the 58 signatures with k=6 and 10 with k=7. The shared table behaves close to the independent maximum prediction on common multiplicities. All head columns in this table use the SAME max-trajectory expansions. They are not totals from different searches. Multiplicity ≥2 supplied 77609 max heads, 65983 first heads and 66219 corrected heads. Similar marginal head counts do not imply identical choices. Of all open parents, 16068 changed head identity under first-sample, 11889 under correction and 41746 changed the winning key under first-sample, including identity-preserving changes. In the proof pass all expansions with remote or band enabled were also evaluated under the opposite live policy (928418 on max, 923105 on first). Closure, RNG and sorted queue assertions passed. Purely local triples occur once so the two policies coincide there.

| Max-path slice | Open | Repeated signature present | Head changed to first | Corrected head changed | k≥2 pops | k≥2 committed legs | Repairs using k≥2 | Record opportunities on them |
|---|---:|---:|---:|---:|---:|---:|---:|---:|
| Chain hot | 135840 | 3061 | 133 | 101 | 1190 | 274 | 271 | 62 |
| Chain cool | 1478290 | 30145 | 490 | 444 | 7505 | 542 | 522 | 48 |
| Wide hot | 15760 | 15119 | 1425 | 1011 | 6654 | 1362 | 1040 | 376 |
| Wide cool | 168258 | 134119 | 13264 | 9738 | 57938 | 7485 | 4288 | 228 |

Across all phases, first changed 623/1614130 chain heads, 267/216563 sparse, 489/212396 dense and 14689/184018 wide. A repeated offer reaching the global queue is highly selected. For example, on wide cool 7485 of 57938 repeated-signature pops and 10888 of 110293 single-signature pops were on accepted ancestries. Parents, neighborhoods, legal move lengths and competition differ. This ratio does not establish generator consensus as an independent advantage.

On the max trajectory, 1544 committed hot tree repairs with at least one repeated signature had additive fee, quality and risk contributions of −1.076, +8.543 and +6.464 summed over occurrences. Cool counterparts numbered 5294 with −4.237, +3.126 and +7.884. Component-level retained distance-33 totals on those paths were −341.76 and −2108.69 bp. Each leg has its own starting order and the sum can count a pair repeatedly. These are signed payments for quality in search states, not terminal point totals. repairs.csv gives exact paths by maximum popped multiplicity. A record opportunity can be a different trial branch within that top-level attempt.

### Matched workload and timing

First minus released max. Distance-33 net uses the shared scored construction as anchor. Retained uses the subset already reversed in the arm's own hot incumbent. One bp is 0.0001 B. The 10240-attempt runs use the Turn 7 fixed schedule and both starts. All points use the true best-so-far order.

| Slice | n | Hot Δ | Middle Δ | Final Δ | Fee | Quality | Risk | Net bp Δ | Retained bp Δ |
|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|
| Chains | 30 | −.0116 | −.0264 | −.0267 | −.0388 | −.0135 | .0256 | −11.43 | −20.66 |
| Wide | 4 | −.0046 | .0193 | .0239 | .0216 | −.0150 | .0172 | 2.95 | .16 |
| All | 42 | −.0247 | −.0200 | −.0225 | −.0266 | −.0188 | .0230 | −8.26 | −17.49 |

There were 21/42 wins. First minus max was +.0305 under mode 1 and −.0754 under mode 3. This is a policy interaction. Mode 1 uses the cheapest constructor as current and no early Strand projection. Mode 3 uses the scored constructor and also projects on family 2. The split cannot be attributed solely to the starting order. First averaged 402 fewer expanded nodes despite equal attempt counts. At fixed time both scored-start builds use a 340 ms internal budget including input. Orders alternated within pairs. Seeds 711–714 across all six graphs averaged +.0028, then six extra wide pairs averaged −.0221. Pooled 14/30 wins and −.0022 (SE .0229). Ten wide pairs alone averaged +.0031, 5/10. Mixed signs and timing noise, no evidence that first-sample should replace max. The new comparison answers a different question than Turn 7 truncation.

**Historical phase correction.** Turn 8 audit aggregates used epoch 24 rather than work=8192 as their middle/late boundary. Trust only hot versus cool and pooled audit counts in heads.csv, multiplicities.csv, repairs.csv and their underlying tables. The phase.csv and fixed-summary.csv endpoint snapshots use the correct work boundaries. Branch rows with a step have been relabeled using [0,5120), [5120,8192), [8192,10240).

### Single-pop counterfactual and decision

To investigate the bonus where it actually displaces another option, branch only on a freshly expanded parent that won the next global pop on the max trajectory. Re-evaluate that parent from the same noise position with first-sample. If the selected move changes and both have an eligible continuation, give each exactly one child expansion with the same starting RNG. Other parents keep their original max queues. Use each branch's own route, port, inherited taboo mask and additional removed edges. Exclude nested pair repair. No grouping by seam. If no feasible closure passes the acceptance line, report the tree root as the outcome. A record opportunity also includes a better intermediate child. The live replay resumes untouched. All 42 final orders and RNG states matched.

* 11743 discriminating pop events, 10499 on wide. The max option yielded 710 immediate feasible closures and 72 record opportunities versus 642 and 68. True score improvements summed over these hypothetical forks were 1.7947 vs 1.7267. These events share trajectories and are not additive solver improvements. In 6573 same-parent decisions the sums were 1.7972 vs 1.6884. In 5170 cases where another parent instead won they were −.0024 vs +.0383.
* With two proposals, max yielded 54 record opportunities versus 45. With three or more it yielded 18 versus 23. A concrete counterweight to rewarding every extra generator. On chain forks max and the alternative each won 26 times with six record opportunities apiece. The released policy's head bonus is measurable and predictive value is ambiguous. It is neither a demonstrated general gain nor a demonstrated defect.
* Decision. Keep both candidates frozen and do not release a policy change. Keep seam overlap conditional on route differences, port position and taboo history. The next discriminating question before convergence is whether a genuinely new early child is worth exploring when a repeated signature displaces it, comparing the two choices at equal depth beyond the first expansion. Avoid widening based only on multiplicity or applying a penalty to live slots. No long run requested. done=false.

INBOX.md update during the study reports V179 (402253739) at 909.848, 25 positive preliminary points, 4328 ms, 50565120 bytes. No source hash or mechanism is identified in the message. This does not establish an official score for a priority ablation.


## Turn 9, 09:35 UTC · Earliest displacement with production continuation

Read problem.txt and INBOX.md. Both releases stay frozen. correct9.py fixed the stage predicates in make8.py and marginal8.py and their generated C++ sources, and corrected 70 middle rows previously marked late in mult8/branch.csv and the matching raw txt rows. The raw rows and combined CSV agree field by field. See follow9/relabeled.csv.

**Sensitivity before new search.** follow9/first8.csv retains the earliest event by file order for each (graph, run, mode, step). follow9/sensitivity8.csv reproduces the sign change. All 11743 events sum to +1.79472 max vs +1.72670 alternative. First-only gives 8688 attempts and +1.46659 vs +1.52037, including wide 7516 with +.79828 vs +.98412. These are summed hypothetical accepted-route changes. On all events five max and two alternative record opportunities lacked a closure (four and two in first-only). The earlier record flag saw the child but the route change counted zero in these cases. The old probe cannot quantify incumbent gains.

**Question.** At the earliest genuine displacement only, does the displaced option still lose out once the complete queues can compete normally for the rest of the tree? Measure remaining work, intermediate and closing records, accepted route and signed distance-33 retention separately.

### Design and checks

make9.py and follow9.inc produce follow9.cpp. The replay forks only on the earliest displacement in each non-nested top-level attempt, using the same immediate-pop eligibility rule as Turn 8. The fork is after the active parent has been expanded and before the next slot is removed. All eligible parents, including earlier ones with partly consumed queues, participate. Both active route and incumbent at the fork are common. Record gains start from the best already reached at that instant. Three continuations are logged.

* Max, variant 0. Pop the actual global winner using the native queues.
* Alternative, variant 1. Replace just the freshly expanded parent's full queue with its first-sample replay from the same noise point. Pop the resulting global winner. An earlier parent can win instead. The remaining entries of the replaced queue keep their first-sample keys. All subsequent new queues use max.
* Slot-only control, variant 2. Choose the alternative's move on the original parent, remove its actual slot from the original queues and leave every other option and priority intact. This isolates the choice from changes to the rest of the first-sample queue. The alternative was not among the original four in six cases, all wide same-parent. This comparison is available on 8682 attempts.

Each continuation makes a private copy of the live nodes and all their remaining slots, starts from identical noise/RNG state, updates the selected parent and extends the selected parent's lineage. Temporary removed-edge masks are restored in reverse order including earlier bits on the same edge. The algorithm uses the production key threshold, global parent tie order, first above-target closure, empty-queue stop and original remaining expansion cap. The first child counts as one expansion. A child can set the incumbent even if no move closes. The accepted route is measured relative to the tree root and the incumbent relative to the best before the fork. These have different denominators.

* All 8688 keys (case, run, policy, step) matched first8.csv. Both first-child closure and record flags, move keys, counts of initially distant inversions and their signed costs matched the earlier probe. The native branch was checked against the untouched live tree through every subsequent pop, expansion queue, lineage mask, noise state, acceptance, last current and best routes, cheapest route and record.
* audit9.py verified all 26058 branch arms and 34171 distinct route dictionary rows over 12 dictionaries against the input constraints, exact cost, gain, risk and score. All 42 full replay endpoints, orders and both RNG states matched the previous max runs. These short diagnostics use fixed attempts. No long search and no release.

### Results, max versus alternative

These are sums over hypothetical continuations from sampled search states. They cannot be added to an official score. The endpoint of one hypothetical branch is not fed into a later attempt. Counts of new records also include any intermediate child, including on searches with no closure.

| Graph or slice | Attempts | Expansions max / alt | Incumbent gain max / alt | Accepted route Δ max / alt | Record attempts max / alt |
|---|---:|---:|---:|---:|---:|
| 0 | 214 | 1498 / 1505 | .12436 / .13666 | .27539 / .21096 | 9 / 10 |
| 1 | 160 | 983 / 1005 | .01028 / .01028 | .19664 / .21946 | 3 / 3 |
| 143 | 192 | 1218 / 1241 | .03208 / .04285 | .17630 / .13809 | 7 / 6 |
| Sparse | 203 | 1303 / 1298 | .17999 / .23876 | .12874 / .13192 | 9 / 11 |
| Dense | 403 | 2725 / 2782 | .27390 / .19070 | .22945 / .14840 | 16 / 16 |
| Wide | 7516 | 53862 / 54261 | 1.69062 / 1.86588 | 4.15440 / 4.28766 | 225 / 227 |
| Same parent | 5398 | 39037 / 39381 | 2.02439 / 2.19933 | 4.84035 / 4.38294 | 223 / 230 |
| Competing parent | 3290 | 22552 / 22711 | .28683 / .28579 | .32057 / .75356 | 46 / 43 |
| All | 8688 | 61589 / 62092 | 2.31122 / 2.48512 | 5.16093 / 5.13650 | 269 / 273 |

* Max closed 2508 times and the alternative 2485 times. Intermediate children contributed .1173 vs .1024 before closing increments of 2.1939 vs 2.3827. Nine vs five attempts improved the incumbent without closing. The final incumbent orders matched in 8431 attempts. Max improved more in 122 and less in 135. Gain per 1000 actual expansions was .03753 vs .04002. This is a ratio of sums, not an equal-work trajectory experiment.
* The selected first continuation was on the final accepted lineage 1524 vs 1520 times. The other option was popped later on 6050 of 8682 available occasions for max, 3133 of 7293 for the alternative. The queues frequently revisit the initial competitor. This explains why counting an immediate win does not identify the winning path.
* In the slot-only comparison max versus forcing that alternative with all other original slots preserved gave 2.31122 vs 2.47966 incumbent gain and 5.14775 vs 4.93195 route change. Thus, the competing route could still improve the incumbent after allowing subsequent max competition. This is a single-decision experiment, not support for global first-sample priority.
* For all attempts the accepted-route log contributions (fee / quality / risk) summed to −2.0319 / +4.8256 / +2.3672 max and −1.3506 / +3.4737 / +3.0134 alternative. The corresponding **incumbent** contributions were +1.18087 / −.51960 / +1.64995 and +1.36490 / −.25446 / +1.37468. The difference between accepted trajectory and record is material.
* Each chosen move's original parent defines its distance-33 pairs. Gross positive savings retained at the endpoint were 456.63 of 1677.80 bp for max vs 523.49 of 1966.18 for the alternative. Net signed retained amounts were −347.23 vs −186.12 bp. These add repeated occurrences across hypothetical attempts. Parent references can differ. For same-parent decisions positive retention was 340.77/1063.17 vs 421.98/1323.36 bp. For competing parents it was 115.86/614.63 vs 101.51/642.82 bp.

### Concentration, counterexamples and decision

* Wide supplied 7516/8688 decisions. Its same-parent incumbent gain was 1.45215 vs 1.62802, compared with .23847 vs .23786 when another parent took the alternative pop. All non-wide inputs combined gave .62060 vs .61925. Sparse favored the alternative and dense favored max. Of 42 individual replay runs, eight favored max, eleven favored the alternative and 23 tied on summed incumbent gain. See follow9/runs.csv for every graph/run/mode split.
* The four wide runs had max-minus-alt incumbent differences +.01470 (431 mode 1), +.00969 (432 mode 1), −.15564 (431 mode 3), −.04402 (432 mode 3). One run accounts for most of the pooled −.17390 difference. Dropping any one run leaves the sum between −.24491 and −.01827. Wide has n=500 and m=40, hence family 0. Neither mode runs Strand on wide. Here the contrast isolates starting policy including its downstream market initialization, with only two paired seeds. The pooled family-2 contrast still bundles construction and projection. These samples are correlated within a reused graph.
* Hot contributed 1.55686 vs 1.76496 incumbent gain, middle .41609 vs .38867, late .33827 vs .33150. Most of the deficit occurred before convergence. The two-draw subset went from favoring max on immediate record counts in the old all-event analysis to 1.54832 vs 1.76559 gain here. With three or more offers max instead gave .76290 vs .71954. The sampling unit and outcome differ, so neither establishes a release rule.
* **Decision.** Both releases stay frozen. The fresh-parent alternative showed a local incumbent benefit in one narrow slice, not a transferable policy. Fixed end-to-end and timed Turn 8 results remain inconclusive. No new release or official claim. If the supervisor allocates further work, prioritize an independent pre-convergence check on different graphs with many admissible long rotations. Use the actual pre-fork incumbent rather than aggregate closure counts as the primary endpoint. Retain normal later queue competition and distinguish proposal multiplicity from time to first feasible improvement. No long tests requested. done=false.

### Survival check

follow9/survival.csv counts lineage explicitly. Max had 66 record opportunities on the first expansion and 203 only later. Of those 203 later improvements, 102 final incumbents descended from the chosen pop. The alternative had 62 on the first expansion and 211 only later, of which 126 descended from it. The max and alternative branches spent 61589 and 62092 of 75215 available expansions. They exhausted the cap without closure 6175 and 6196 times respectively, and stopped on an empty queue 5 and 7 times. A selected move can change subsequent competition even if a different lineage wins.

On wide, run 431, mode 3, hot step 2225, neither first expansion set a record or closed. The native tree closed after two expansions for −.00627 accepted-route points and no incumbent increase. Both alternatives closed after three for +.04155, improving the incumbent and retaining their initial .8594 bp of signed distant savings. This example is among the largest differences, not a typical fork. verify9.py checked the per-run rollups for each contrast and stratum. No candidate was changed.

## Turn 10, 09:49 UTC

Read problem.txt and INBOX.md. Corrected the wide attribution above. catch10.py reproduces 89, 32, 11 and 0 static alternative leads at the next sampled fork, 5th, 20th and native finish. Of 89, 88 were wide. For h additional attempts, native best after the last observed step up through step+h is a lower bound and its next observed pre-fork incumbent or final score is an upper bound. Thus static leads after 20 attempts are between 39 and 87 of 8668 in range, after 64 between 17 and 37 of 8599 and after 256 between 3 and 12 of 8262. See follow9/catchup.csv. This measures native catch-up only.

Preselection before fresh results. On wide, cost and corr, modes 1 and 3, seeds 811–814, target the first eligible slot-only displacement in each of the first 16 full hot epochs of the 10240 schedule. Use only the first eligible displacement within each selected epoch with 64 subsequent attempts still available in that epoch, without any outcome condition. Compare the same state through 64 additional ordinary attempts. No release.
