# D03 matched continuations

**Decision. Abandon the cost-recovery policy.** Lower cost remained measurable. It did not predict more recovered score than a matched alternative. Continuing the record had the best aggregate return. No second live incumbent was built.

## Selection before outcomes

cohort03.py reads the original local instances and tape02_*.trace, validates each permutation, and recomputes integer cost, scaled g = Q+G and scaled risk. Only complete epochs are eligible. Ignore the entry, final and post-merge samples. Each retained pair uses the identical incumbent present at both interior timestamps. Both interiors are feasible and below that record in true score. L has strictly lower C and g than the record. C is a control with no cost saving vs the record. It can have higher or lower g. R starts at that common record.

Require max/min ≤1.35 for each of relative positive deficit, sum of absolute changes in task positions, and count of changed successors including the depot. Take one pair per epoch minimizing the sum of squared log ratios. This gave 50 epochs from nine cases and 38 distinct record scores. The median ratios were 1.1185, 1.0477 and 1.0522. Median time separation was 64 decisions, mean signed separation L minus C was +7.68. Initial mean deficits were 45.24 vs 46.37 bp. L started ahead 31 times. These observational matches leave some imbalance. See protocol03.md, cohort03.log, match03.tsv and match03.log.

## Continuation and measurement

The diagnostic compiles the V44.3 tree and joinPair with a cold driver. Each arm resets cur, best, cheap and record to its own route, clears tree state, recomputes its own market and uses zero heat, no extra edge rents, no other parent's score or route as a fallback, no recombination and no restart. The static input and noise table are shared. Scratch caches are stamped or overwritten. Identical streams keyed by match, replicate and decision reset both RNG and noise index before every decision. The same sampled positions and method choices need not pick the same tasks. Branch lengths may differ. The cap is 19 tree nodes for ordinary decisions, and the original joinPair logic handles one in nine choices in expectation.

Each of six streams per triplet runs all three arms, rotating execution order. Checkpoints are nested at 64, 192 and 512 outer decisions. The outcome is the best feasible route seen by that arm, including intermediate records. Legality and exact components are checked in C++. The original record is used only for measurement. Basis points of signed score are 10,000 × (best value / R value − 1). Positive bp floor this at zero, retaining failures in the denominator. Cost saved is 10,000 × (C_R − C_best) / B. New arcs are directed task adjacencies absent from all three starts, excluding depot arcs. Wall time includes setup, market and search, excluding input loading and checkpoint reporting. All 900 continuations took 26.920 s summed. The market and reset averaged 9.65 to 9.70 ms per arm. Search averaged 20.18 to 20.38 ms at 512 decisions.

## Results

Each cell with three numbers is ordered **L / C / R**. Rows weight matched epochs equally within the case. The final row weights all 50 epochs equally. Wall ms are per continuation.

| Case | Epochs | Hit % | Positive bp | Signed bp | Cost saved bp | New arcs | Wall ms |
| --- | ---: | --- | --- | --- | --- | --- | --- |
| mix | 5 | 40.00 / 56.67 / 83.33 | 1.82 / 4.21 / 9.77 | -1.74 / 1.10 / 9.77 | 2.22 / 5.47 / 5.22 | 47.03 / 49.57 / 19.77 | 40.62 / 41.52 / 39.92 |
| wide | 3 | 88.89 / 83.33 / 100.00 | 13.66 / 12.48 / 18.21 | 12.28 / 11.58 / 18.21 | 11.93 / 9.93 / 5.52 | 128.22 / 134.11 / 75.17 | 69.41 / 69.29 / 72.27 |
| fixed | 9 | 35.19 / 33.33 / 75.93 | 3.44 / 2.65 / 1.86 | -7.12 / -6.72 / 1.86 | -2.82 / -3.96 / -3.40 | 38.78 / 37.69 / 6.00 | 14.37 / 14.38 / 14.58 |
| sparse | 5 | 20.00 / 20.00 / 53.33 | 1.56 / 0.99 / 1.13 | -6.24 / -4.81 / 1.13 | 2.78 / -1.91 / 2.19 | 14.17 / 12.30 / 4.13 | 20.06 / 19.70 / 19.17 |
| chains | 6 | 44.44 / 27.78 / 50.00 | 2.30 / 2.05 / 2.49 | -3.41 / -4.51 / 2.49 | 6.63 / 3.96 / -0.91 | 24.03 / 20.44 / 9.19 | 28.05 / 28.39 / 27.95 |
| tight | 5 | 36.67 / 36.67 / 100.00 | 2.47 / 4.16 / 5.44 | -5.13 / -4.12 / 5.44 | 2.35 / -1.86 / -0.00 | 49.77 / 55.20 / 20.27 | 21.85 / 21.90 / 22.27 |
| cluster | 6 | 61.11 / 63.89 / 75.00 | 2.74 / 4.71 / 4.10 | 1.08 / 3.35 / 4.10 | 2.70 / -0.64 / 1.42 | 32.67 / 31.22 / 9.06 | 27.48 / 27.11 / 27.46 |
| risk | 8 | 77.08 / 62.50 / 100.00 | 7.63 / 8.72 / 13.95 | 6.72 / 7.54 / 13.95 | 9.93 / 8.44 / 6.36 | 97.10 / 98.67 / 54.38 | 34.52 / 34.63 / 35.35 |
| cost | 3 | 83.33 / 66.67 / 100.00 | 6.13 / 5.96 / 10.08 | 4.90 / 2.45 / 10.08 | 9.22 / 6.58 / 5.87 | 63.67 / 66.78 / 30.61 | 44.00 / 43.76 / 43.58 |
| All | 50 | 51.33 / 47.33 / 80.33 | 4.22 / 4.73 / 6.69 | -0.77 / -0.08 / 6.69 | 4.21 / 2.20 / 1.89 | 51.93 / 52.53 / 22.73 | 29.83 / 29.89 / 30.02 |

| Decisions | Hits out of 300 each, L / C / R | Positive bp | Signed bp |
| ---: | --- | --- | --- |
| 64 | 12 / 10 / 178 | 0.069 / 0.116 / 1.435 | −26.875 / −27.223 / 1.435 |
| 192 | 52 / 42 / 215 | 0.737 / 0.729 / 3.494 | −12.418 / −12.024 / 3.494 |
| 512 | 154 / 142 / 241 | 4.217 / 4.727 / 6.689 | −0.766 / −0.083 / 6.689 |

- Recovery measured from the arm's own start was 44.48 vs 46.29 bp for L and C at 512. Their mean positive point gains over R were 0.01625 and 0.01795 vs 0.02586 continuing R. The L−C advantage in saved cost fell from 7.92 bp at entry to 2.01 bp. Among record hits L saved 6.95 bp on average and 115/154 retained positive savings. C saved 5.14 bp and 104/142 retained positive savings. Conditioning on hits selects different routes in each arm.
- L lost 0.511 positive bp vs C overall and lost in every deficit tercile, by 0.206, 0.581 and 0.749 bp respectively. In 32 strictly matched epochs with all ratios ≤1.20, the difference was −0.016 bp. It was −0.191 bp when L saved at least 2 bp initially and −0.365 when controls also had lower g.
- L hit 4.0 percentage points more often than C, but that difference became −3.51 points in the 19 pairs where L started behind. A descriptive paired regression on three log ratios and signed timestamp difference estimated +2.25 percentage points for hits and −0.604 positive bp at exact balance. The case-balanced mean L−C positive score difference was −0.467 bp. A nine-case resampling interval was [−1.299,+0.325] bp. The corresponding cost saving difference was +2.104 bp [0.484,3.357]. These intervals describe nine local cases with correlated epochs. Repeats do not add independent support.
- L and C found similar numbers of new arcs. R found fewer and still earned more. Novelty alone was a poor admission rule for a new incumbent.

## Reproduction and bounds

main03_*.tsv contains all 2,700 checkpoints, including exact c, g and e, route hashes and wall times. groups03.tsv has the full per-case and subgroup results, including changes vs each arm's own start and vs R. paired03.tsv collapses the six repeats. See report03.log for contrasts and validate03.log for component checks. python -B validate03.py rechecks logged quantities without overwriting artifacts. The reverse-order mix replay matched all 270 non-time rows. The logs record hashes rather than every full route, so independent permutation recovery requires replaying continuation03.cpp using match03_*.dat. No counterfactual conclusion is implied for a long hot search, other deadlines or hidden cases.
