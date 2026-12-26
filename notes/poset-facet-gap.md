# An eight-element counterexample to the upper bound in Theorem 10 of Bhandari et al. (2025)

**Follow-up (26 December 2026):** [Smallest counterexamples to a facet-gap bound for order and chain polytopes](../mathematics/poset-polytopes/facet-gap/README.md). This earlier note demonstrated only deletion-minimality. The new paper proves global eight-point minimality, gives structural templates and independently checks all unlabelled orders through nine points; priority is still not claimed.

**Order and chain polytopes · Maximal antichains · Facet gap**  
HuanF (HuanHuanHuanFFF) with AI agents · Independent research note · 24 December 2026

In *[Gap Between the Number of Facets of the Two Poset Polytopes](https://doi.org/10.1007/s00026-025-00776-9)*, Binaya Bhandari, Debra Cunningham, Grace Morrell, SuHo Oh and Paxton Smith state a two-sided bound in Theorem 10. For the graded poset below, the actual gap is **2** and the proposed upper bound is **1**. The selected antichain even has maximum cardinality. The counterexample concerns only the right-hand inequality as published in *Annals of Combinatorics* (2025), DOI 10.1007/s00026-025-00776-9, [arXiv:2405.17646](https://arxiv.org/abs/2405.17646).

**中文摘要**　一个八元素分层偏序的最大反链漏掉了四条极大链。定理 10 右侧给出的面数差上界为 1，实际为 2。下文给出完整见证、可复算程序及补上遗漏项后的上界。[中文推导与原始 426 元例子](../mathematics/poset-polytopes/maximal-antichains-and-facet-bounds.md)

## The witness

![Hasse diagram. The highlighted maximum antichain consists of 3, 11 and 7. The dashed route from 144 through 1 to 110 misses the antichain.](poset.svg)

Read upward. The nine covers are 144→1, 8→1, 1→11, 1→110, 1→86, 144→3, 3→110, 8→7 and 7→86. The labels retain their meaning in the archived order. No input file is needed.

The set A = {3, 11, 7} is an antichain. The three disjoint chains (144, 3, 110), (1, 11) and (8, 7, 86) cover all eight elements. Thus no antichain can be larger. Every maximal chain has three elements.

| Count | Calculation | Result |
| --- | --- | ---: |
| Facets of the order polytope O(P) | minima + maxima + covers | 2 + 3 + 9 = 14 |
| Facets of the chain polytope C(P) | elements + maximal chains | 8 + 8 = 16 |
| Facet gap Δ | facets of C(P) minus facets of O(P) | **2** |
| Proposed upper bound | maximal chains through each member of A, less one per member | (1−1) + (2−1) + (1−1) = **1** |

There are six maximal chains through 1 and two through the side branches. Four of the six through 1 avoid A entirely. Choose either minimum, then 1, then either 110 or 86. This is exactly where counting chains at A loses information.

## A corrected upper bound

For a finite nonempty poset, write n for its size, e for its cover count, c for its number of maximal chains and m₀, m₁ for its numbers of minima and maxima. Set K = e + m₀ + m₁ − n. By [Stanley's facet counts](https://math.mit.edu/~rstan/pubs/pubfiles/66.pdf), Δ = c − K. Let u(v) and d(v) count saturated paths from v to a maximum and from a minimum to v, respectively, allowing a path of length zero.

For any antichain A let M(A) count the maximal chains disjoint from A. A chain meets A at most once. Hence the proposed expression U(A) = Σ (u(v)d(v) − 1), summed over v in A, equals c − M(A) − |A|. It follows that

**U(A) − Δ = K − |A| − M(A).**

To prove |A| ≤ K, keep one incoming cover at every nonminimal element. In the resulting rooted forest each element of A has a descendant leaf, possibly itself. These leaves can be chosen distinctly because two ancestors of one leaf are comparable. The leaf count equals m₀ plus the sum of max(outdegree − 1, 0) over the forest. Replacing forest outdegrees by the original outdegrees can only increase this expression, giving m₀ + e − (n − m₁) = K. Consequently

**Δ ≤ U(A) + M(A) = c − |A|.**

The original bound holds exactly when M(A) ≤ K − |A|. Meeting every maximal chain suffices. For the witness K = 6, |A| = 3 and M(A) = 4.

## Reproduce and cite

Run [the independent Python verifier](../tools/verify-poset.py) with Python 3.9 or later, without optimization flags.

```sh
python3 tools/verify-poset.py
```

Only one of the eight inclusion-maximal antichains violates the upper bound. The verifier also checks 728 maximal antichains in all 254 nonempty proper induced subposets. None violates it. Minimality here is relative to deleting vertices of this example. Global minimality and priority are open in this note.

[Ghislain Fourier, *On facet gaps of order and chain polytopes*](https://arxiv.org/abs/2608.19989) gives a local formula and a classification for gap two. This note claims neither of those results. It documents a specific witness and a repair to the published inequality. It is an independent note, with no claim of endorsement by the authors or journal.

[Download the two-page note](poset-facet-gap.pdf) · [Research index](../README.md) · [Reuse and attribution](../LICENSE.md)
