# B 回放提示

先看 STATUS.md 的阶段结论。所有正式运行前核实这轮范围。代码和合成输出供本人私有研究，不是线上点或新规则。命令在 B worktree 根目录执行，编译需要 GNU C++23。单线程评测一次只跑一组；允许与同一 B 的编译一步并行。临时目录 .run-b 不进 Git；追溯文件仅包含可审核源码和合成结果，不提交二进制、全量缓存、__pycache__、账户状态。
 
## 起始材料

只读 ../shared-bench/d184.cpp、bench.py、official_local_scorer.cpp；只读 ../prior-run-archive/persistent/qa 和 results/tape185，用于固定时钟和合成生成器回放。结果的 seed 是本地用户研究生成器数字。没有线上原始输入。
 
## 快速独立复核

- check_stable.py 无需编译求解器；穷举小图费用和窗/边/接缝状态。
- blockfee.cpp、blockwindow.cpp 可各自用 GNU C++23 编译运行，核对条件费用放松。
- trueclose.py 生成 .run-b/trueclose-b1.cpp（加 --curve），原 D184 不改；相关论证见 trueclose.md。固定 16 个计数、顺序 SHA 的稀疏优化回放见 sparsefactor.md、sparse_replay.py；先构建 sparsefactor.py，再 sparse_replay.py compile，最后 sparse_replay.py。
- 先 forkpilot.py compile (固定步数)，再 forkpilot.py compile-frontier (共同候选数)，再 ensemble.py compile。后者使用 .run-b/forkpilot.cpp 的 frontier 版本；suffix 留存行为见代码。试验组顺序由根统一排资源，不调用旧历史控制器。二枝路径的父轨迹、窗、DAG 和预算检查均在程序里。
- retry2 的 release 构建：retrypilot.py 2。retrycap.py 依赖 .run-b/retry1.cpp，已用于第一批后的不同作用点对照。正式计时借用新版本生成 slot，再使用 clockshift_run.py SEED d184 retry2 retrycap3 检查配对；评测要求先按 release.py 准备冻结的 d184、官方本地独立计分器及 .run-b 目录。未写入用户账户。
 
## 结果口径

带作品名与 seed 的小型 JSONL 可单独复核。CPU 是求解器进程用户态+系统态，独立评分另计。回放表中的 CPU 是 C++ 自报 clock()；同工意味着整数计数、指纹相等，不是物理时钟一样。多子分叉每次只运行一个子进程，父进程阻塞等待，子进程峰值来自 rusage，不是并行和。缺失记录、限流、重连以 STATUS 明示，不能用预期代替实测。

## 19:33 research bundle
- Confirmed controlled releases: `python3 chaincover_release.py` then `python3 chaincover_narrow.py release`; `python3 compact_narrow.py` byte-preserving token minifier; `python3 compact_narrow_test.py compile` and then same script without compile. Use path prefix `research/experiments/dot-b48/` from worktree root.
- `evidence/` only contains compact machine-readable summaries and scorer checks, no official hidden data or production account records. Solver output, intermediary binaries, generated synthetic input files (>MB) and clocks stay in ignored `.run-b/`. Old archive only read; all new commands purely local.
- See `match_delete.md`, `cost_certificate.md`, `trimap.md`, `chaincover.md` for mathematical invariants and fences. Tool sessions ephemeral: trust completed JSONL lines, not guessed resume states.

2026-12-15 20:41 UTC, PathSpine and SwapDrift:
- From the experiment directory, `python pathspine.py`, `python pathspine_full_trial.py`; use `python compact_narrow.py pathspine` then `python diagnostic_release_check.py pathspine_compact`.
- `python variable_swap.py` then `python frozen_operator_trial.py variable_swap`. Modes 0/1 variable, 2 equal only.
- `python drift_forecast175.py` then `python drift_swap175.py`, `python drift_swap175_test.py` and pipe each `.run-b/*89377-d184.order` preceded by corresponding input and one newline through the unit binary. Full paired counterfactual `python mechanism_trial.py driftswap 3968351` (modes 0,1,3).

Coupon/role follow-up:
- `python over_archive175.py`, `python budget_coupon.py`, `python budget_coupon_dp.py`, `python coupon_exact_unit.py`. Full probes: `python over_archive175_trial.py`, `python budget_coupon_probe.py`.
- `python budget_coupon_live175.py`; `python budget_coupon_live_trial.py`; then `python budget_coupon_release175.py verify` + `python budget_coupon_held175.py < /dev/null`. Last script accepts previous complete JSONL on stdin to skip whole paired cases after interruption.
- Release: `python budget_coupon_release175.py`, `python compact_narrow.py coupon175`, `python diagnostic_release_check.py budget_coupon_release175_compact`.
- For coupon purchase from valid roots, `python coupon_purchase.py` then `python coupon_purchase_probe.py`. For role refinements, `python dominance_role2_175.py` then `python dominance_role3_175.py`, corresponding small or budget trials in this directory.
- `python mirror175.py` then `python mirror_hop175.py`; `python mirror175_roundtrip.py` and pass D184 frozen raw inputs followed by frozen permutations; `python mechanism_trial.py mirror175 4801823`, `python mechanism_trial.py mirrorhop 4859309`.
- `python cycle_spine.py` then `python cycle_spine_trial.py`, and independent `python cycle_spine_unit.py && python cycle_spine_unit_run.py`. Min-fee DP certificate only for covering rotations; no exact nonlinear objective claim.

Coupon Inject, signed coupons and solver trajectory benchmark:
- `python coupon_inject175.py`; `python coupon_inject_trial.py`; `python coupon_inject_held175.py`; `python coupon_inject_release175.py` then `python compact_narrow.py couponinject175`, and `python diagnostic_release_check.py coupon_inject_release175_compact`.
- `python budget_coupon_blocks.py`, `python budget_coupon_blocks_trial.py` writes the four local genuine-overshoot fixtures to .run-b. `python budget_coupon_signed.py && python budget_coupon_signed_trial.py` for signed-vs-positive; `python role_window_dp.py && python role_then_coupon_trial.py` for role prepayments.
- `python trajectory175.py && python trajectory_trial.py`, then `python trajectory_summary.py`. Four broad inputs at seed 5734421 first established via mechanism trial. Retain both within-trajectory and independently optimized short comparators; do not mix them. `python soft_ideal.py && python soft_ideal_trial.py` uses these retained real parent roots.
- `python quota_mass.py && python mechanism_trial.py quota175 5881333`; `python quota_joint.py` then `python quota_joint_unit.py && python quota_joint_unit_run.py`. The prime estimates mass not true score.

LexCover proof-backed budget rescue (see lex_cover.md):
- G++ C++23 build exact helpers from experiment directory:
  `g++ -std=c++23 -O2 exact_tube.cpp -o ../../../.run-b/exact_tube` and same for `exact_tube_pareto.cpp`.
- `python exact_tube.py > ../../../.run-b/exact-tube-manifest.jsonl`; creation of strict held fixtures can also call `exact_tube.make` with the seeds embedded in evidence/exact-tube-held-manifest.jsonl. Split stem fields for (width,length,seed,style); append risk=True for risk variant.
- `python lex_cover175.py` builds experimental diagnostic mode. `python lex_cover175.py --release && python compact_narrow.py lex_cover175` rebuilds frozen v1; `python lex_cover175.py --tangent` builds v2.
- `python exact_tube_trial.py [manifest_basename] [binaries...]`; `python diagnostic_release_check.py lex_cover175_compact`. Timing evidence remains per-process and separate from scorer runtime.
- `python defer_close175.py` (base control/three censored variants) or `python defer_close175.py --rng` (alternate same-RNG continuation arm4). `python mechanism_trial.py deferclose175 13087711`. A strict downstream win means above its displaced legal closure, not merely accepted from its old search root.
- `python short_coupon_rank175.py && python short_coupon_rank_trial.py`. Window ejection and canonical unit generation/run each use existing candidate sources, independently verify tiny enumeration/metamorphic signatures.
- Window residual suite from experiment dir: `python window_lex175.py`, `python window_lex175.py --floor`, `python window_regret175.py`, `python window_regret_bound175.py`, `python window_bridge175.py`. Budget certificate and dimensions in window_regret.md. Immutable witness summaries filenames identify the manifest and variant.
- `python window_lex_unit.py && python window_lex_unit_run.py`; `python window_regret_unit.py [--wide]`; `python window_regret_unit_run.py [window_regret_unit_wide]`; `python window_bound_unit.py && python window_regret_unit_run.py window_bound_unit`. Tiny checks independent by whole permutations; production-oriented caps may abort, never approximate a certificate.
- `python exact_window_width.py` for initial high DAG width / low overlap manifest. For other manifests use the stem width/seed in evidence and pass density from manifest; add `wide=True` for spines. `python exact_tube_trial.py window-wide-manifest.jsonl window_lex175 guard175_compact lex_cover175_compact` and `python window_regret_trial.py window-wide-held-manifest.jsonl window_regret175:0 window_regret175:3`. `python window_tube_probe175.py` frozen-phase tube bounds; `python window_bridge_trial.py` paired real-parent corridors after trajectory tapes.
- `python shortlist_anchor175.py && python mechanism_trial.py anchor175 15127306`; `python shortlist_anchor_probe.py && python shortlist_anchor_probe_run.py` uses a zero-noise fixed sweep diagnostic; do not confuse with live noisy timing.
- `python defer_close175.py --gate && python defer_release175.py && python compact_narrow.py deferclose175` for compact frozen diagnostic.
- `python phase_race175.py && python phase_race_trial.py` resumes complete cases by case/salt JSONL. `python phase_race_analysis.py` debits all other probes and compares only observed checkpoints at or under available CPU; it does not emulate retimed future actions.

Later control recipes (from experiment dir):
- python hard_arc_unit.py && python hard_arc_unit_run.py; python hard_arc_probe.py && python hard_arc_probe_run.py.
- python forecast_open175.py && python mechanism_trial.py forecastopen175 19707341; python dag_eject175.py && python dag_eject_trial.py.
- python phase_shared175.py && python phase_shared_trial.py; python phase_race_analysis.py phase-shared175.jsonl. Common warm hashes must agree per seed, time-adjusted score replay is not exact retimed behavior.
- python shared_race_release175.py; python mechanism_trial.py sharerace175 22478317; python mechanism_trial.py sharescreen175 25570479; python shared_race_freeze175.py && python compact_narrow.py sharerace175 && python diagnostic_release_check.py shared_race_frozen175_compact.
- python lexcoupon_release175.py && python compact_narrow.py lexcoupon175; standard release checks then python lexcoupon_trial175.py.
- python feeclass175.py; python feeclass_unit.py && python feeclass_unit_run.py; python feeclass_cycles175.py; python feeclass_cases.py and feeclass_exact_cases.py create manifests for feeclass_trial.py. Decoys use make(...,True) in the exact generator.
- python position_cycle_join175.py && python position_cycle_join_unit.py; position_cycle_join_trial.py [binary] [runtime arguments] runs genuine legal and over-budget donor orders. python position_cycle_relax175.py; python position_cycle_factor175.py && python position_cycle_join_unit.py position_cycle_factor175; position_cycle_barrier175.py and position_cycle_barrier_trial.py measure precise subset-path minima on the two-parent representation.
- python coupon_posjoin175.py && python coupon_posjoin_trial.py; python coupon_answer175.py && python coupon_answer_trial.py were active integrated controls. python factor_archive175.py && python factor_archive_trial.py for clean separate archive; held manifests via factor_hold_cases.py.
- python prefix_rotate175.py lex; python prefix_rotate_unit.py with frozen graph pipe. python prefix_rotate175.py horizon; python prefix_rotate_fixed_trial.py. Histogram case: python prefix_rotate175.py horizon hist then prefix_length_profile175.py.
- python block_weave_global175.py && python block_weave_global_trial.py; verify fixed blocks by python block_weave_unit.py && python block_weave_unit_run.py. Warm integration uses python block_weave_warm175.py then mechanism_trial.py blockwarm175 63547549.
- python cutcover175.py && python cutcover_trial175.py; pure free-stage trial uses python cutcover_live175.py && python cutcover_live_trial.py.
- Cost homotopy alternate objective: python cost_epoch175.py; python mechanism_trial.py costepoch175 62216287; independent python mechanism_trial.py costhold175 74166913. Release prior: python cost_epoch_freeze175.py && python compact_narrow.py costepoch175.
- python shared_race_lenses175.py and python shared_race_factor175.py enter independent same-warm modes. Full comparisons through mechanism_trial.py racelenses175 50650883 and racefactor175 51972247.
- python near_feeclass175.py && python near_feeclass_trial175.py checks intended unary fee error bounds and actual fully verified score on historical synthetic roots.
- python flat_assign175.py && python flat_assign_unit.py; pinned generator uses dual_route_cases.make(..., True) and manifest stems identify n/seed/role. python flat_assign_trial175.py --guard performs actual full side-by-side. LexFlat: python lexflat_release175.py && python compact_narrow.py lexflat175.
- Alternate near-fee cheap warm: python near_fee_warm175.py; python mechanism_trial.py nearwarm175 75048691. Corridor: python corridor_seed175.py && python corridor_seed_trial175.py, then python corridor_warm175.py and python mechanism_trial.py corridorwarm175 59087071. Standalone three lanes use exact remaining minimum fee but are not full nonlinear Pareto.
- One-chord position-cycle splice: python position_cycle_splice175.py; python position_cycle_join_trial.py position_cycle_splice175 [1 for per-state complete verification; 2 for second splice round].
- Independent closed-cycle-splice enumeration: python position_cycle_splice_unit.py; algebra/complexity in position_cycle_splice.md.
- Two crossed chords: python position_cycle_cross175.py && python position_cycle_cross_unit.py; tests target output no single chord can construct. Broader check via position_cycle_join_trial.py position_cycle_cross175. Factor then splice control: python position_cycle_composed175.py, then position_cycle_join_trial.py position_cycle_composed175 [1|2] for single/cross with exact factor parent.
- Fractional moment assignment: python fractional_assignment175.py && python fractional_assignment_trial175.py. Relaxed nonlinear stationary points and hard budget roots are analytic; all retained results are real vertices rescored and budget checked.
- Smith ideal: python smith_ideal175.py && python smith_ideal_unit.py && python smith_ideal_trial175.py. Smith pivot completion: python smith_pivot175.py && python smith_pivot_trial175.py. Proof in smith_ideal.md.
- Exact negative-pair roof relaxation: python roof_partition175.py && python roof_partition_unit.py && python roof_partition_trial175.py; never infer hard-window feasibility from the doubled graph alone.
- Ghost unused-over-budget closure: python ghost_coupon175.py && python ghost_coupon_trial.py; sparse mode via ghost_coupon_sparse175.py and ghost_coupon_sparse_trial.py. Compare actual GH direct gains with full score and sampled-probe count.
- Sparse soft-fee coupons: python sparse_coupon175.py && python sparse_coupon_unit.py && python sparse_coupon_trial175.py. Nonzero interleaving fee exact determinant; same-unit brute physical swaps independently validate complete small supports.
- Ghost coupon release: python ghost_coupon_freeze175.py && python compact_narrow.py ghostcoupon175, then python diagnostic_release_check.py ghost_coupon_frozen175_compact. Fresh held: python ghost_coupon_held175.py. Report CPU, RSS and strict C=B separately.
- Reproduce rotation scan mask proof and replay: python sweep_masks_unit.py; python sweep_masks175.py && python sweep_masks175_fixed_trial.py. Runtime result is relative fixed work, not an online claim.
- Interval saturation: python hall_window175.py and python hall_window_unit.py, then python mechanism_trial.py hallwindow175 124584561.
- Stronger structural hull: python support_window175.py && python support_window_unit.py; full python mechanism_trial.py supportwin175 135639271. Budget-supported endpoint proof: python budget_support175.py && python budget_support_unit.py.
- SmithStrata: python smith_strata175.py --probe && python smith_strata_unit.py; python smith_strata_cases.py writes manifest; python smith_strata_target_trial.py [binaries]. --release then compact_narrow.py smithstrata175. SmithBands: python smith_bands175.py probe && python smith_bands_unit.py; smith_bands_cases.py; smith_bands_target_trial.py [binaries]; plain build then compact_narrow.py smithbands175.
- Joint ordinal split: python ordinal_dp175.py probe && python ordinal_dp_unit.py. Generate through ordinal_dp_cases.py and score randomized private fixtures with ordinal_dp_target_trial.py. Proof/cap distinctions in ordinal_budget.md.
- OrdinalClosure: python ordinal_dp175.py to build the parent, then python ordinal_closure175.py probe and python ordinal_closure_unit.py. Fixtures: ordinal_closure_cases.py then ordinal_closure_target_trial.py; plain build and compact_narrow.py ordclosure175 for release.
- OrdinalTriangle: depends on plain ordinal_closure175.py. Run ordinal_triangle175.py probe, ordinal_triangle_unit.py, ordinal_triangle_cases.py and ordinal_triangle_target_trial.py; plain build and compact_narrow.py ordtriangle175 for stripped release.
- Distinct first-defect sibling fallback: python sibling_walk175.py && python mechanism_trial.py sibling175 146702621. First arm capture only, second repeats original first choice under equal shallow work, third tries genuinely distinct cached predecessor choice.
- Conditional cone closure: python ordinal_conditional175.py probe && python ordinal_conditional_unit.py. The sum of residual capacities remains independent of already packed forced reversals and triangles.
- Masked rail exact shifts: python rail_rotation175.py && python rail_rotation_unit.py && python rail_rotation_cases.py; then rail_rotation_trial175.py for broad frozen roots.
- Whole block segmentation and virtual fee glue: python segment_market175.py && python quotient_budget175.py && python quotient_budget_trial175.py.
- Rank chart: python rank_chart175.py && python rank_chart_unit.py && python rank_chart_trial175.py. Live candidate decoder python rank_chart_edges175.py and rank_chart_edges_trial175.py. Antisymmetric open seam gauge: python seam_gauge175.py then mechanism_trial.py seamgauge175 158013721.
- Oracle forcing: python forced_orientation175.py (requires our saved trajectory and private synthetic tapes). Closure build must satisfy both supplied witnesses on each arm; audit original as separate score.
- Augmented rescue: python augmented_rescue175.py && python augmented_rescue_cases.py then augmented_rescue_trial175.py. Broad hidden-band construct uses augmented_rescue_hidden_cases.py and augmented_rescue_hidden_trial175.py.
- Two temperature pockets: python pocket_temper175.py && python mechanism_trial.py pocket175 180521383; contrast same-heat reserves, hotter independent reserves, and hotter exchange.
- Near-separator exact: python near_separator175.py && python near_separator_cases.py && python near_separator_trial.py; independent near_separator_unit.py. Extended last-job/tangent through near_separator_score175.py and near_separator_score_unit.py.
- Paid near-separator integration: python near_seed175.py && python near_seed_trial.py. Cardinality compact exact prototype: python near_separator_sparse175.py && python near_separator_sparse_unit.py && python near_separator_sparse_trial.py; optional --extended targets wider masks with cap.
- Same-binary clock/RNG variability benchmark: python noise_floor175.py 168524677 (three independently timed repeat orders per owned synthetic input). Do not count repeated soft timer differences as a structural payoff. Closing-stock hard held: python closing_guard_hold175.py after building the frozen compacts.
- Pure nonlinear proof probe: python tangent_hull_unit.py and python tangent_search175.py. These generate local finite frontier arrays, no external data. Scores are dimensionless logs; the bracketing conclusion is confined to this probe.
