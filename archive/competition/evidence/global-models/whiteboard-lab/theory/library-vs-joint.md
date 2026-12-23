# Pool coverage, simultaneous reconstruction, and later score are different outcomes

These are two source-sealed uses of **owned past solver trajectories**. At each earlier root we have a list of at-most-eight physically disjoint adjacent-pair charts; every member is an original complete word. Reject any order disallowed by the original hard cost. Each chart was fixed before opening its later root. Later *new* arcs are labels only; they are not used to draw words. A sweep independently takes one uniform affordable word from every nonempty chart, not one from the whole root.

| Population | H10, 10 graphs | Fresh, 12 graphs |
|---|---:|---:|
| Earlier strict transitions | 145 | 108 |
| Transitions with at least one obtainable later new arc | 127 | 88 |
| Obtainable later new directed arc records | 419 | 383 |
| All eligible nonroot directed arc records | 161,779 | 124,928 |
| Mean physical words per sweep per earlier root | 49.57 | 50.68 |
| Sum of most later arcs obtainable in **one** earlier word per root, even when told which arcs | 181 | 140 |
| Informative roots with all attainable targets in one word | 51 | 30 |
| Informative roots with at least two chart-incidence components | 76 | 58 |

| Sweeps | H10: expected future / all-pool coverage | Fresh: expected future / all-pool coverage |
|---:|---:|---:|
| 1 | 43.14% / 43.28% | 41.17% / 42.18% |
| 4 | 85.83% / 86.32% | 84.13% / 85.37% |
| 8 | 96.61% / 96.81% | 96.01% / 96.48% |
| 16 | 99.70% / 99.71% | 99.64% / 99.68% |

Averaged on informative earlier roots, after eight sweeps the probability of including **every** attainable future arc somewhere in the collection was 89.50% and 85.14%, respectively. Future coverage did not outperform coverage of the full unlabeled pool. Counts can repeat the same arc at different earlier roots. This is not a claim about completely new graphs or the probability of reaching a higher-quality endpoint.

**How exact?** For a named set F, count the affordable masks at each chart u that contain none of F. Independence across charts and sweeps gives the exact all-missing probability as the product of those fractions raised to k. Inclusion/exclusion gives the all-seen probability. A disjoint chart–arc incidence graph separates the events into independent components, the largest only 3 and 5 arcs here, below the announced cap 12. This avoids pretending that individual arcs within one sampled word are independent. The benchmark records all numerator and denominator counts and a literal small-product oracle. [H10](../raw/chart-library-h10-summary.json) · [fresh](../raw/chart-library-fresh-summary.json) · [fixed protocol](../tests/CHART-LIBRARY-SAMPLING.md). To ask if inserting one such bond actually helps the same search host, use the independent [paired fixed-work intervention](../tests/BOND-CONTINUATION.md), with later labels explicitly separated from blind controls.
