# Combinatorics and Discrete Optimization

**组合数学与离散优化** · Proofs, counterexamples, formal verification and reproducible experiments

[Research notes](notes/review.md) · [数学 / Mathematics](mathematics/README.md) · [工程 / Engineering](engineering/README.md) · [Search & cite](catalog/README.md) · [An Afternoon of Compute](https://github.com/HuanHuanHuanFFF/An-Afternoon-of-Compute)

## Smallest counterexamples: order and chain polytope facet gap

[**New paper: Smallest counterexamples to a facet-gap bound for order and chain polytopes**](mathematics/poset-polytopes/facet-gap/paper.pdf) · [Proofs, data and reproduction](mathematics/poset-polytopes/facet-gap/README.md) · [25 Hasse diagrams](mathematics/poset-polytopes/facet-gap/figures/eight-point-atlas.pdf) · [中文导读](mathematics/poset-polytopes/facet-gap/research-zh.md)

Eight vertices are necessary, not just sufficient. Five structural template families describe all 25 smallest failing orders; an independent census finds 901 at nine vertices. The published lower inequality remains valid.

**Original witness and short note**

[**An eight-element counterexample to the upper bound in Theorem 10 of Bhandari et al. (2025)**](notes/poset-facet-gap.md) · [Two-page PDF](notes/poset-facet-gap.pdf) · [Python verifier](tools/verify-poset.py) · [中文证明](mathematics/poset-polytopes/maximal-antichains-and-facet-bounds.md)

A maximum antichain can miss maximal chains, even in a graded poset. Here the chain and order polytopes have 16 and 14 facets. Their gap is **2**, while the proposed upper bound is **1**. The note gives a corrected inequality and checks every induced restriction of this example.

**Source under discussion** · Bhandari, Cunningham, Morrell, Oh and Smith, *Gap Between the Number of Facets of the Two Poset Polytopes*, [DOI 10.1007/s00026-025-00776-9](https://doi.org/10.1007/s00026-025-00776-9) · [arXiv:2405.17646](https://arxiv.org/abs/2405.17646).

八元素分层偏序的最大反链漏掉四条极大链。反例针对已刊定理 10 的右侧不等式。文中给出哈斯图、漏计项、修正上界和可手算的证据。

## Selected results / 从问题出发

| Question | Result and scope |
| --- | --- |
| [Can every local pattern occur while a path requires a large jump?](notes/local-projections.md) | All 63-coordinate patterns occur in a 250-bit example. One move must flip 125 bits. [复算](tools/verify-projections.py) |
| [How does projection width control Hamming connectivity?](notes/synchronized-moves.md) | A sharp bound for concave scores over additive weights. [Lean scope](archive/competition/evidence/interpolation/visibility-general/formal/README.md) |
| [What is the analog category of C₁₂₀?](notes/analog-category-c120.md) | The archive proposes acat(C₁₂₀) = 15. Paper proof and dependencies for independent review. |
| [What can positive weighted sums miss?](mathematics/multiobjective-optimization/supported-points-and-worst-case-loss.md) | Worst loss of scalarization in one normalized permutation model, including all ties. |
| [Which invariant planes lift modulo powers of two?](mathematics/integral-linear-algebra/lifting-invariant-planes-to-all-levels.md) | 803 starting planes modulo 2, seven lift to 4, five to 8 for this matrix pair. |
| [Can six local benchmarks reproduce an external ranking?](engineering/benchmarking/monotone-calibration-counterexample.md) | A rank reversal rules out common monotone calibration of one 21 × 6 panel. |
| [Do equal binary64 results imply equal real values?](engineering/numerical-reliability/rounding-cell-certificates.md) | Two rational enclosures certify the same IEEE 754 rounding cell. |

[All topics and terminology](catalog/topics.md) · [Lean 4 declarations](mathematics/formal/lean/certified.txt) · [Verification scope](notes/review.md) · [Section index TSV](catalog/sections.tsv)

从偏序多面体、排列重构到等变拓扑，也可直接按论文、数学对象或工程问题检索。引用具体结论时请保留假设、对象、证据和提交版本。形式化结果以声明和对应证明工程为准。

```sh
python3 tools/verify-poset.py
python3 tools/verify-projections.py
python3 tools/find-research.py "Bhandari Theorem 10 counterexample"
python3 tools/find-research.py "局部投影" --json --limit 3
```

## Origins / 研究起源

These questions grew out of the [ICPC 2026 Online Challenge 2 powered by Huawei, Codeforces 2291A](https://codeforces.com/contest/2291/problem/A). The [original research history](archive/README.md) preserves scores, decisions, unsuccessful attempts and reproducibility records. 竞赛背景、研究路径、代码与历史实验均保留在原始快照中。

[Licensing and attribution / 许可与署名](LICENSE.md) · [How to cite](catalog/README.md)

> 希望这些成果能在你检索到的成本超过重新证明它的成本之前,为你节省一个下午的算力
>
> May these results save you an afternoon of computation before finding them costs more than proving them again.
