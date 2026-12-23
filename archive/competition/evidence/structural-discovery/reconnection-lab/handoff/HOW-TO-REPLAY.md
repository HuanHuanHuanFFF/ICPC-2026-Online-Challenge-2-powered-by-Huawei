# Replaying the private structural lab
Compile self-contained variants under GNU++23 (for example g++ -std=gnu++23 -O2 src/ArcFeeBoxBridge.cpp). The repository's assigned path is evidence/structural-discovery/reconnection-lab. Each solver reads the original CF2291A format on stdin and emits one task permutation on stdout. No script calls a submission client.

Evidence entry points:
- Tests startbox_test.cpp, fee_start_box_test.cpp, calendar_winding_test.cpp and boundary_cut_test.cpp compare against independent enumeration; slot_superposition_test.cpp uses separately recomputed rank-one fees and adjacent G/R.
- scripts/fee_start_plant.py generates the nonzero-budget fixture n12/n500. Compile tests/fee_start_plant.cpp and run the same input with and without --no-widen (both cap 16) for the structural budget-region witness. Independent Python judge confirms the true final permutation and integer C.
- scripts/graphset.py reserveC 2 and reserveD 2 regenerate the ordinary graphs from SHA-encoded keys; paired cases and binary hashes are in raw/past-reserveC and raw/arc-reserveD. Replaying a clock-based result need not reproduce the exact terminal word. Fixed scan comparisons instead audit baseline duplicate hashes.
- Input artifacts were read in isolation with zip manifest, path safety, CRC and SHA before copied-script execution. FROZEN declarations separate raw proposals from post-label inspection; do not use later ancestry as a generator input.
- Folder STATUS.json records the active authorization and hard stop. Notes explain scope (mathematical decoding, blind natural or designed discovery, and same budget end-to-end are three different claims).

14:34 UTC additions (one worktree and this theme only):
- g++ -std=gnu++23 -O2 tests/regret_cut_test.cpp, tests/calendar_credit_test.cpp, tests/dynamic_smith_frontier_test.cpp and tests/quotient_cuts_test.cpp. They are independent complete enumeration at their respective scopes; run separately to stay within shared CPU policy.
- scripts/frontier_width_plant.py + tests/frontier_width_fixture.cpp reproduces the 120-switch exact B fixture. Do not call its supplied stock blind.
- scripts/regret_pockets_plant.py + tests/regret_pockets_fixture.cpp and scripts/quotient_ports_plant.py + tests/quotient_ports_fixture.cpp are graph-only conditional constructors. Generate input, execute the C++ with only that file on stdin, then run the generator again to invoke the independent score agreement check.
- Research main wrappers: WedgeEvolve.cpp, RegretBridge.cpp, SmithFrontierBridge.cpp, SurgeryBridge.cpp compile standalone. See frozen source binaries, exact argv/env, seed manifests and raw outputs in each named suite. Derived sources are intentionally larger than potential online-size wrappers; no CF submission.
- On an approved continuation, compile with -std=gnu++23 -O2 -DPF_RELEASE -DPORT_RESEARCH_STANDARD for the intended default full stdio path of WedgeEvolve/RegretBridge/SurgeryBridge. A bounded online-like 5 CPU/256 MiB proof uses real output under scripts/bench.py, not the special-case theorem or a direct function call.

15:34 additions: see the timestamp in notes/CHECKPOINT.md. raw/zero-mirror-v0
pins old three generated files first (actual O=0 made P'=0 in mirror); use fixed
BrokenRouteRepair.hpp plus three assemble_*escape*.py for rerun. The four proof
kernels BrokenRouteRepair, RegionalMenus, ProjectedBands, PinRecruit have true
cost and independent direct-permutation tests in tests/, not just endpoint
decoders. Fixtures use scripts/fixture_run.py INPUT BINARY OUTPUT_STEM RAWFILE;
all input .in.gz, actual output, source and independent budget runtime are in
raw/scored-structural-fixtures. Main full negative and matched controls are in
raw/escape-evolve-reserve and raw/direct-debt-screen.

At 16:34 the important actual timed suites are pin-clock-reserve,
pin-stdio-exact, and pin-stdio-ordinary. PinLive-standalone.cpp is a
benchmark-only single file, too large for known contest upload. Use the
COW fixtures for shape survival only: pin, sponsor, sticky, independent
long and latent-order. The proof unit and replay scripts do not depend on
compiled binaries from the archive; reproducibility is standard GNU++23
with independent Python judge. Older checkerboard v0 has a verified integer
endpoint bug; use corrected v1/v2 and source hashes in the test calibration.
Any omitted bulky replay payload at this checkpoint is named in the manifest;
the full working tree still holds the raw complete receipts.

~17:30 UTC: main proof entry points now in HALF-ANCHOR-CIRCUITS.md,
ANCHOR-CAVITY-FLOW.md, PHYSICAL-CHORD-CUTS.md, INTERVAL-WARM-PINS.md, and
COHORT-CUT.md. Self-contained focused C++ validators in tests/ support exact
regeneration by GNU++23 + independent scripts/judge.py. Real designed source
inputs + before/after + freeze in raw/half-anchor-fixtures and generator
code in scripts/*_plant.py. A fixture command needs the original-format
.in as stdin, and for some phase-specific probes, a .prior/.parents/.anchors
argument with only the clearly allowed earlier order/hard-cell setup, not
a known future solution. Full native 5-second original-input proof
is separate: src/CavityLive-standalone.cpp with -DPF_RELEASE
-DPORT_RESEARCH_STANDARD, scripts/bench.py and raw/cavity-stdio-exact /
raw/cavity-clock-reserve. Default full standalone budget is tested, upload
size/CF not. The current unconditional native vacants code builds in
src/VacancyLive.cpp, with status below; not a claimed score gain or a
submittable artifact. Chronological actual controls and raw audits are never
interchangeable with partition tests or fixture calibration.

### Affine, adaptive membership and real fee faces

The current source-level explanations are AFFINE-STRATA.md,
COLOURED-MEMBERSHIP-FLOW.md and THRESHOLD-FEE-PLANES.md. The live work
is STATUS.json and notes/CHECKPOINT.md; all time claims here
are CPU seconds on the shared cloud single core, not online.

- GNU++23 unit oracles: tests/parallel_strata.cpp, near_parallel.cpp,
  parallel_route.cpp, coupled_holes.cpp, dual_membership.cpp,
  fee_threshold.cpp, threshold_face.cpp, incident_budget.cpp and
  pinned_debt.cpp. Compile one at a time with g++ -std=gnu++23 -O2 and
  use taskset/nice/exclusive lock; a cap is never feasibility proof.
- Raw affine/physical-budget fixtures are self-contained in
  raw/affine-budget-faces/fixtures.tgz (original .in and old prior only),
  plus matching independent per-child judge JSON, .out, .log and
  source-generated .input.json. Compile src/DualMembershipProbe.cpp
  then call scripts/fixture_run.py with real input and .prior plus
  fixture-cuts or fixture-face. The fixture-cuts negative on noncollinear
  vs successful fixture-face is expected for the archived experiment.
  fixture_run uses the specific child's wait4 RSS instead of inherited
  compiler memory peaks.
- Full MembershipLive-standalone.cpp: non-release for telemetry
  and role diagnostics; add -DPF_RELEASE -DPORT_RESEARCH_STANDARD
  for default true stdin with no private past file. 366,334 bytes:
  research only, larger than normal CF upload. Fixture U/V root/flow
  reports are not official submission authorizations.
- True 4.52 sec all-paid contrast replay:
  copy scripts/membership_live_arms.json into ignored build,
  preserve existing run design/seed, run scripts/bench.py using
  scripts/graphset.py and original manifest if fresh. Use
  scripts/summarize_membership_clock.py through the same real scorer.
  Each record contains original input, timed binary and output hashes.
  For replication use --suite membership-replication. Primary is raw
  vs paid-drop, same-root reset and pooled old baseline; own weak-root
  evolution is secondary.
- Analysis only, no direct CF endpoint: proofs and phase telemetry in
  raw/vacancy-clock-reserve, raw/membership-clock-reserve,
  raw/membership-stdio-exact, raw/dual-membership-* and new
  raw/budget-contact-stock-* once complete. Actual .out and .log
  have separate replay ZIP hashes, not approximate reconstructed graphs.

### Rootless date/cash reconstruction, anonymous vs labeled actual calendars

- The smallest private baseline binaries are produced by scripts/assemble_calendar_portables.py. Compile src/WordGapJointProbe.portable.cpp, WordGapDebtorProbe.portable.cpp, AnonymousWordProbe.portable.cpp with g++ -std=gnu++23 -O2. These have original decision scopes, not universal CF fallback. They take only the original graph on stdin. Independent binary/input/output exact SHA and wait4 under 5s/256MiB are in raw/portable-calendar-check. Original .in.gz seed fixtures and all raw receipts: raw/word-gap-fee-recruit, raw/word-gap-cash-repayment, raw/anonymous-calendars. Source sizes 38,992, 39,626, 24,087 B. These do not depend on another tree or external app.
- Generate exactly those owned fixtures with scripts/word_gap_joint_plant.py, word_gap_debtor_plant.py (optional calendar variant), anonymous_word_plant.py and anonymous_word_labels_plant.py. Negative open-window cash control is a real failed scope, not infeasibility. GNU++23 solved fixtures are scored by the independent scripts/fixture_run.py INPUT EXEC OUTPUTSTEM; meaningful flags cross-only, order-only, without-layers, without-labels. Scope limits and true counts documented in notes/ROOTLESS-WORDS.md and notes/ANONYMOUS-WORD-CALENDAR.md.
- Module-level exact tests: word_gap_{flow,cut,joint,debtor,sweep}.cpp, anonymous_word_{calendar,solver,labels}.cpp, compressed_word_calendar.cpp, open_word_rail.cpp. Only one actual process per timing graph; synthetic micro brute tests are not paired wall times. Relaxed I, actual C, rooted score quality, and non-uniform risk tangent evidence are separate.
- The membership third frozen 20×7 panel in raw/membership-inci-control controls independently evolving unchanged incumbent with identical synthesis paid. Use scripts/summarize_membership_clock.py --suite membership-inci-control (negative vs matched control; not a version to submit).
- Nominal4.52 CPU all-paid warm multi-request native is src/WordGapWarmNative-standalone.cpp (research only at 440,910B). Designed comparison raw/word-gap-paid-verification, independent helper scripts/summarize_gap_warm_native.py; its binary SHA and seed are frozen in design.json. Cold blind panels word-gap-warm-{ordinary,pressure,fresh} are availability only. Optional own incumbent controls must create a real candidate to be eligible; no different source code between paid and adopted arms.
- The new generalized OpenWordRailProbe.cpp takes original stdin and a file with just a salt and one earlier root. Replay scripts/word_gap_warm_audit.py ordinary --rail (also pressure or fresh, with fresh input key open-word-rail-shadow). Its floating exterior labels are selected only if no required original cross DAG to active words. Approximate fee term is a candidacy quote only. Inspect their raw stage2 outputs with independent scorer before deciding any equal-clock follow-up.

20:28Z research entries, GNU++23 original stdin and independent hard 5s/256MiB:
- `scripts/assemble_calendar_portables.py TypedWordProbe TouchRailProbe ComplementStockProbe FeeTriggeredStockProbe CoupledDockProbe DockRecruitedProbe` creates six standalones without changing earlier frozen three. `raw/portable-2020/sources.txt` has byte sizes and SHA; `ComplementStockProbe` is a 75KB local standalone not a contest source-size-cleared variant. `fixture_run.py` takes args after output stem; each fixture raw contains original `fixture.in.gz` or descriptive `.in.gz`, original JSON receipt and exact argv. Role-coupled no-geometry arms can intentionally emit no full word; a tested failure/exit code is not an official solver. All real `C,G,R`, warm clocks and raw judge SHA belong to their scope.
- Recreate original fixtures from scripts `complement_stock_plant.py`, `fee_triggered_stock_plant.py`, `coupled_dock_plant.py [--parity]`, and `dock_recruited_plant.py`. `CoupledDockProbe` run 0=raw, 1=Hall prices, 2=Hall+time rents, 3=competitive-face recurrence certificate where additive domain applies. `FeeTriggeredStockProbe` 0=raw, 1=clip, 2=direct refill, 3=two-pair repartner. `DockRecruitedProbe` 0=raw, 1=real DAG-conflict price. See each raw fixture to reproduce original proofs and baseline failures. Tests `complement_stock.cpp`, `fee_triggered_stock.cpp`, `coupled_dock.cpp`, `dock_hall_recurrences.cpp`, `dock_precedence.cpp` compare literal scopes independently and cover rule-out cases.
- `market-rail-native-paid` complete 20×8 source+binary hashes, telemetry, original output SHA and receipts, paired by truly same cap/CPU. Use `scripts/summarize_market_rail.py` with matching local compiled data; rights don't include sharing externally or official run. `touch-rail-fresh` 20 true prior-only seeds; does not prove stable warm gain. `scripts/graphset.py duodock-shadow 3` and `scripts/dock_warm_audit.py` strictly earlier input roots (one per native call) and independent original result check; initial same-cap natural restocking not yet at user-scoring level.
- Shared pinned Lean source lives at `proofs/lean-cf2291a/CF2291A/FeeDebt.lean`, SHA at drafting `ff34054ae18d27721dd128ce485a10740e02253b89dc9000b38a9f57dff00bff`. Root owns package config and unified build. Until output says checked, do not treat the named Lean declarations as completed machine certificates. No online submission, all scopes and remaining C++ caveats retained.
