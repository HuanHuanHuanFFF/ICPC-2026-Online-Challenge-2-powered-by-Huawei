# The analog category of C120 and three equivariant mapping thresholds

**Research claim for independent review · Equivariant topology**  
循环群 C₁₂₀ 的模拟范畴。三种源空间对应三个不同问题，本文整理原证明的依赖关系。最值得复核的是整 Tate 提升与不同骨架上的映射如何相容。

Let G be cyclic of order 120 acting regularly on the vertices of a simplex. Let Kₘ be its (m−1)-skeleton, so each point has support at most m. How small can m be for a continuous G-map from a contractible G-CW complex to Kₘ?

| Source condition | Minimum m claimed in the archive | Critical step |
| --- | ---: | --- |
| A free contractible source EG of unrestricted dimension | 16 | Integral Tate argument and a finite Postnikov tower argument at each truncation |
| Some finite-dimensional contractible source, allowing stabilizers | 24 | Smith theory and an action on a tree |
| Some contractible source with finitely many cells | 120 | Lefschetz fixed point theorem applied to a generator |

## What the literature supplies

[Knudsen and Weinberger, *On the analog category of finite groups*](https://doi.org/10.2140/agt.2026.26.1585), [arXiv:2411.14958](https://arxiv.org/abs/2411.14958), Proposition 2.1, Proposition 4.3 and Theorem 1.2 give the convention and bounds used here. The largest Sylow subgroup has order 8 and is normal and proper. Thus 16 ≤ acat(C₁₂₀) + 1 ≤ 24. The archive proposes equality at the lower end, **acat(C₁₂₀) = 15**.

## Where the proposed improvement enters

1. In the [archived integral construction](c120-integral-tate.zh.md), specialize to j = 17. The only divisor of both 17 and 120 is 1, and 17 exceeds twice each Sylow order. Sections 1 and 2 are the critical argument for an equivariant self-map of K₁₆ which is null-homotopic after forgetting the action. The [v5 source bundle](../archive/competition/evidence/given-routes/fixed-window120-actual-full-map-classification-v5.tar.gz) includes the classification and arithmetic checks.
2. Postcompose with the self-map before extending over the next free cell orbits. This provides a map on each finite skeleton individually. Compatibility across the whole tower needs a separate argument.
3. The [Postnikov argument](../mathematics/equivariant-topology/analog-category-of-the-cyclic-group-c120.md) uses finite positive-degree group cohomology with finitely generated coefficients. The nonempty finite sets of homotopy classes of truncated sections have a compatible branch. The proof then passes to the homotopy limit.
4. Compare the [finite-dimensional case](../mathematics/equivariant-topology/finite-dimensional-versus-finite-sources.md) and [cyclic subgroup calculations](../mathematics/equivariant-topology/thresholds-for-cyclic-subgroups.md). For 16 ≤ m < 24 the C₈-fixed graph is the complete graph on 15 vertices with a residual C₁₅ action. The finite-dimensional source hypothesis matters in the fixed-set argument.

**Review boundary.** The numerical bounds from the cited paper and the arithmetic at j = 17 are directly checkable. The construction of continuous maps and the inverse-limit step remain paper proofs in this archive. No Lean verification, journal endorsement or priority is claimed. A useful independent review would check the extension over stabilizer strata and the integral transfer argument first.
