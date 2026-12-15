# Exact fixed-stream certificate and its interpretation

## What is proved

Use the code's integer units: g is `QG_milli`, e is `E_milli`, and the log objective (up to an instance constant) is

F = log(g) - C/B - e/500000.

At the supplied root, let g0 > 0. Concavity gives

log(g) - log(g0) <= (g-g0)/g0.

Define the integer proxy

T = 500000 B g - 500000 g0 C - B g0 e.

For every candidate x,

F(x) - F(root) <= [T(x)-T(root)] / [500000 B g0].

The exact DP maximizes T over all window- and DAG-legal fixed-stream interleavings, without restricting C. The root is in that neighborhood. If Tmax = T(root), no route in the whole neighborhood can improve F. In particular, no budget-feasible route can improve it. When g differs, the log tangent inequality is strict. The result uses the tangent at the current root and the original fee multiplier exactly 1.

This is different from a positive-proxy candidate failing final validation. If Tmax > T(root), an overbudget or true-score-losing maximizer does not establish neighborhood exhaustion; another label can be feasible and improve. The single-label proxy DP is sufficient for a zero-gap *upper-bound certificate*, while being insufficient for exact constrained optimization in general.

All proxy arithmetic is signed `__int128`. Under the stated n, B, O, P, S, R, Q bounds, absolute terms are below roughly 1e29, far below signed 128-bit capacity. The implementation does not use floating comparisons to decide zero gap.

## Independence from the production implementation

The root's floating implementation advances background layers and updates selected-chain states in place. `exact_certificate.cpp` instead advances total occupied positions; every transition is between two distinct rolling arrays. It explicitly checks direct predecessor requirements in all streams. Backtrace is checked against its exact terminal integer value and independently rebuilt route fields. The input parser and base `Route` type come from the supplied V44.3 harness, but the DP and objective arithmetic are separate.

## Small-instance cross-check

`test_dp_exhaustive.cpp` generated 160 disjoint-chain inputs with n=4..9, zero outputs, both small and extreme allowed job coefficients, broad/narrow/fixed windows, and budget boundaries. It enumerated every legal fixed-stream merge for 1704 neighborhoods, totaling 191072 legal orders. The production DP, exact DP, and enumeration agreed on the optimal proxy and returned argmax legality/stream ordering. This includes 413 exact zero-gap certificates, none of which admitted a better true objective. Among 1291 positive-gap cases, 178 proxy-optimal candidates exceeded budget.

The tested production header was copied to `coalition_observed.hpp` only to expose its raw decoded route; no transition or acceptance logic was changed. Its original SHA-256 is in `coalition_under_test.sha256`. The check does not certify unsupported general DAG decomposition: both programs deliberately require the selected complete chains to come from a disjoint-chain input.

## Group interpretation: a vertex-cover lower bound

For a candidate order, form a graph whose vertices are dependency chains. Connect two chains if at least one task pair between them changes relative order from the root. A fixed-stream neighborhood selecting chain set G allows exactly the orders whose changed cross-chain pairs all touch G, because the complement's relative order is fixed. Equivalently, G is a vertex cover of that change graph.

If all one- and two-chain selected neighborhoods are exactly certified, then every improving order must have a change graph of minimum vertex-cover size at least three. This is sharper than saying “three chains must move”: arbitrarily many chains can participate in a star-shaped change still covered by one selected chain. A certificate for one chosen triple rules out that specific vertex cover only. It cannot by itself prove that every three-chain selection is exhausted.

## CLI

```sh
g++ -std=c++23 -O3 -DNDEBUG exact_certificate.cpp -o exact_certificate
./exact_certificate root.order allpairs < input.in > certificates.csv
./exact_certificate root.order group 1 7 10 < input.in > triple.csv
```

The companion `v44_harness.cpp` must be alongside the source at compile time. `allpairs` enumerates all single chains followed by all unordered pairs. Chain IDs are zero based, with chain roots ordered by task ID. `group` accepts one to three IDs. Full state allocations above 40000000 labels are declined; a declined/incomplete run is not a certificate. This program is an offline verifier, not the five-second intervention solver.
