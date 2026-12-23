# A sharp Hamming connectivity bound from projection width

**Combinatorial reconfiguration · Boolean cube · Concave function of an additive weight**  
局部可扩展性给出同步步幅的锐界。开关数、一次改变的坐标数和整条路径的长度是三个不同量。

Let H be a nonempty family of subsets S of k coordinates satisfying

**φ(Σ(i∈S) wᵢ) − Σ(i∈S) tᵢ ≥ b**, with φ concave, wᵢ ≥ 0 and arbitrary real costs tᵢ.

All corners must be feasible before thresholding. Define d so that every binary assignment on every set of d coordinates extends to H, taking the largest such d. This is a covering-array strength condition. Let r be the least positive Hamming radius at which the graph on H becomes connected.

## The bound

**r ≤ max(1, k − d₀ − d₁ + 2) ≤ max(1, k − 2d + 2).**

Here d₀ and d₁ are the analogous maximal widths for all-zero and all-one assignments after orienting the coordinates by nondecreasing weight. For a singleton use r = 1. In the proof, splitting a transition into two groups with same-sign weight changes guarantees that at least one intermediate corner is good, by concavity and additivity. An argument across two components then bounds the possible separation. The [full derivation and sharpness construction](../mathematics/reconfiguration/projection-width-and-synchronous-moves.md) gives the parameter ranges and the special handling of small radii.

A fixed family of 250 switches with d = 63 has upper bound 126. The [125-step example](local-projections.md) shows why even very rich projections can be misleading. The separate sharpness construction also attains 126 for these width parameters.

## What was checked

- The [Lean scope](../archive/competition/evidence/interpolation/visibility-general/formal/README.md), [source](../archive/competition/evidence/interpolation/visibility-general/formal/Visibility.lean) and [archived axiom report](../archive/competition/evidence/interpolation/visibility-general/formal/axioms.txt) cover the exchange-rule argument, dyadic case and abstract sharp examples. See Visibility.connectedLarge and Visibility.sharp.
- The [rational check](../archive/competition/evidence/interpolation/visibility-general/sharp.py) was rerun on 24 December 2026. It covers 164,059,875 parameter tuples by reduction to 497 distinct center shifts and checks nine selected physical examples. The passage to the real score and its encoding is separate from the Lean proof.
- A hard budget that removes corners, arbitrary pair interactions, or counting moved tasks instead of switches can change the conclusion. See [pairwise interactions](../mathematics/reconfiguration/pair-interactions-and-extendability.md).

[Background on binary covering arrays](https://tsapps.nist.gov/publication/get_pdf.cfm?pub_id=51256) · [Background on reconfiguration](https://arxiv.org/abs/cs/0609072). These provide search vocabulary and related questions. The exact priority of the stated inequality remains unassessed beyond a targeted literature search.
