# Evidence and literature review · 文献与证据边界

Snapshot of 24 December 2026. HuanF and AI agents. The archive separates a mathematical claim from the evidence for it and from the question of priority. The links below lead to the exact argument or a runnable check. This review selects contributions from the 79 source documents. It is a targeted comparison, with no claim of exhaustive bibliographic coverage.

| Result | Evidence available | Boundary |
| --- | --- | --- |
| [Bhandari et al., Theorem 10](poset-facet-gap.md) | Published statement checked against the witness. Small verifier and original 426-element calculation rerun. | Counterexample to the upper bound only. No global minimality or discovery priority claimed. |
| [Analog category of C120](analog-category-c120.md) | Published lower bound, internal paper proof, compact source and finite-source comparisons. | The proposed upper bound 16 for the support is a candidate for external review. |
| [Hamming connectivity](synchronized-moves.md) | Paper proof, separate Lean declarations, archived axiom list and a fresh run of the rational construction check. | The sharpness examples require stated parameter ranges. |
| [63 to 65 local observations](local-projections.md) | Explicit construction, exact count check and archived data. | A worst-case example for set projections. |
| [Positive weighted sums](../mathematics/multiobjective-optimization/supported-points-and-worst-case-loss.md) | Model-specific derivation and attaining instance. The displayed expression evaluates to 8.213927409252… raw units. | Unsupported optima are known in general. The normalization, tie handling and bounded data domain matter. |
| [Invariant planes](../mathematics/integral-linear-algebra/lifting-invariant-planes-to-all-levels.md) | Case study of a fixed matrix pair. | Distinguish a subspace from a specified complementary decomposition. |
| [Calibration](../engineering/benchmarking/monotone-calibration-counterexample.md) | Recomputed the fixed 21 × 6 panel. One pair reverses on every coordinate. | Refutes exact shared monotone calibration of that panel only. |
| [Rounding collision](../engineering/numerical-reliability/rounding-cell-certificates.md) | Recomputed both rational enclosures and the common binary64 word 4058fffcb90a146c. | Two fixed expressions only. |
| [Lean formal sources](../mathematics/formal/lean/README.md) | Checked the declaration list against the archived verification report. | No fresh Lean build in this review. Only named declarations carry that evidence. |

## Literature trail

- **Poset polytopes.** Compare [Stanley (1986)](https://math.mit.edu/~rstan/pubs/pubfiles/66.pdf), [Bhandari et al. (2025), Theorem 10](https://doi.org/10.1007/s00026-025-00776-9) and [Fourier (2026), Theorem 2.1 and Corollary 3.1](https://arxiv.org/abs/2608.19989). The local formula and gap-two classification belong to prior work. Searches included the paper title, DOI, maximal antichain, counterexample and correction.
- **Analog category.** [Knudsen and Weinberger](https://arxiv.org/abs/2411.14958) supply the finite-group bounds. See the [dependency map](analog-category-c120.md) before citing any sharper claim. Queries included cyclic groups, analog category, distributional category, 3-special and C120.
- **Connectivity.** The [covering-array survey](https://tsapps.nist.gov/publication/get_pdf.cfm?pub_id=51256) concerns pattern coverage. [SAT connectivity](https://arxiv.org/abs/cs/0609072) studies solution graphs. Compare the quantifiers, permitted moves and threshold structure before transferring any theorem.
- **Scalarization.** Compare [weighted-sum approximation](https://arxiv.org/abs/1908.01181) and [general scalarization theory](https://arxiv.org/abs/2305.15173). An approximation guarantee for an objective vector and an additive loss in one nonlinear score ask different questions.

## 中文说明

公开资料检索按论文标题、作者、定理编号和相关数学对象展开。未找到相同结果不能推出首创。复算一个构造只能验证相应实例，不能替代一般证明。Lean 的范围以具体声明和前提为准。数值上界、构造的可实现性和论文优先权需要分开引用。历史材料保持原样。
