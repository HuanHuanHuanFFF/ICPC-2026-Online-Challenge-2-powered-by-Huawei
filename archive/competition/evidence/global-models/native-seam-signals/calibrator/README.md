# Learning which physical adjacencies survive an owned strong solver

**Conclusion.** On a privately frozen auxiliary panel of twelve newly self-generated inputs, raw outgoing top-8 recovered 67.31% of two fixed-work Gale teacher paths' physical arcs; a train-only fitted 22-feature original-input score recovered 77.90%, beating raw on all twelve. The unlabeled port-competition baseline gets 68.74%, static-only learning 69.40% and DAG/fee learning without the clock descriptors 72.91%. After excluding *every* edge present in any of the three cheap input-only clocks, raw/full still get 67.58%/76.81%. The two teacher schedules agree on only 38.40% of their own adjacencies. These are imitation labels, not global-optimum or official labels.

The fixed-work complete solver has a much smaller effect: 24 sweeps × top-8 both-sided relocations from an identical seven-clock portfolio, independently rescored and compared to a fully paid raw-discard control. All 60 outputs legal. Full/raw mean 25.0116/24.9761 (+0.03550 per graph, median +0.06392, 8W/4L); fresh seeds of fitted families +0.06161 (7W/1L); two previously untrained families −0.01673 (1W/3L). Mean current native start 23.8686, corresponding strong fixed-pseudoclock teachers 31.9467. All twelve active words took 24 original score-improving moves, but the active arm is weaker than the teacher and this is not a tournament 5-second improvement. The original-price baseline would cost less if it did not pay for discarded features.

| auxiliary family (two fresh graphs each) | raw/full teacher recall@8 | full minus paid raw, complete solver original points |
|---|---:|---:|
| wide-mesh | .642 / .732 | +.11044 |
| chain-braid | .595 / .702 | +.01675 |
| window-pins | .781 / .858 | +.02908 |
| fee-front | .615 / .876 | +.09017 |
| directed-affinity (absent from fit) | .668 / .760 | −.01377 |
| risk-coupled (absent from fit) | .738 / .746 | −.01969 |

The learned top-8 found 1,614 held-out teacher arc observations raw missed while losing 477. Both teacher words are counted, so these are not graph-distinct arcs. The actual C++ rank order and all 1,246,356 candidate memberships matched an independent Python implementation exactly across the five arms; the separate checker verified every output's score, original monetary recurrence, pair expansion, windows and DAG.

## Mechanism

For arc u→v, a necessary certificate computes tightened time range, all predecessor/successor unions, no reversed/intervening DAG task, and minimum achievable *unconstrained monetary* price of the two-job word. Let H(o,p)=Σ_w min(O_w p,o p_w). Contracting u→v into a single adjacent block changes the minimum over all original permutations (without windows/DAG) by H(Ou+Ov,pu+pv)−H(Ou,pu)−H(Ov,pv)+max(0,Ou pv−Ov pu). Proof: every outside task competes with the bundle, the bundle is Smith-sorted amongst outsiders, and its fixed internal orientation pays its pair regret. The self summands at u,v cancel because the bundle ratio lies between their two ratios, including zero O or ties. It is a true lower bound for original constrained schedules but is not sufficient. Other relational features price extra ancestors/successors whose comparison orientations become compulsory given this adjacency, distinguish row/tail and incoming/head competition including a dummy-port Sinkhorn approximation, and compare 3 cheap geometry-clock distances. Feature definitions and coefficients are human-readable in features.py/weights.json. Input-only scoring never consumes case family, training/test identity, known target order or previous solver run. Pairwise L2-logistic training uses only independently generated training inputs and two owned solver outputs per input.

## Reproduce / audit

The strong teacher is byte-pinned GaleBarge with only a seed and deterministic work-clock diagnostic overlay. Each virtual 4.52s corresponds to 4,200,000 RNG calls+24×clock queries, **not** 4.52 real seconds. Exact original CPU and RNG counts, all orders and score receipts are in train-teacher.json.gz / aux-teacher.json.gz. Tie handling, compiler flags and provenance are in build_teacher.py and teacher-build.json. The split-and-model freeze hashes (including controls and evaluate.py) predate every auxiliary teacher query. No validator holdout or hidden input was used. All 24 graph bytes regenerate from the released seeds, with SHA checks.

```sh
# From this directory. Use fresh scratch, fixed one core for timing-independent diagnostics.
D=/tmp/cf2291-calibrator-reproduce
python3 regen.py train --tmp "$D" && python3 regen.py aux --tmp "$D"
python3 build_solver.py --out "$D/calibrator"
"$D/calibrator" < "$D/aux/aux-fee-front-0.in" > "$D/new.out"
python3 ../../../validation/paired-continuations/checker.py "$D/aux/aux-fee-front-0.in" "$D/new.out" --double-fee
python3 audit_features.py --tmp "$D"
# Re-evaluate fixed archived teachers; exact-compiler-environment binary must match frozen SHA.
python3 evaluate.py aux --tmp "$D"
```

Development re-training is separate: build_teacher.py, labels.py train, train.py fit and build_solver.py. Archival label files contain per-process CPU and therefore a live re-run need not recreate their file SHA; run rebuilds in a separate copy. Rank/word/score are deterministic. Compiled source takes only one standard input and emits only the complete permutation on stdout; optional safe diagnostics --arm 0..4, --k, --sweeps, --ranks. Original unoptimized tests: 42 bounded random instances, 202,692 complete orders, 968 independently brute-forced directed Smith block minima, 4,564 feasible original words and 420 real CLI invocations (micro-check.json).
