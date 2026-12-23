# 排列统计 / Permutation statistics

How do displacement, inversions and observable signatures differ?

- **[局部邻接统计对全序费用的解释率 / Projecting pairwise order costs onto local adjacency statistics](adjacency-and-pairwise-cost-variance.md)**  
  Under the uniform distribution on 500 labels, the quadratic adjacency projection explains at most 2.38086% of the nonconstant cost variance in the stated model. Low linear or low-degree explainability is not information-theoretic nonidentifiability.

- **[两链交织：逆序统计与换链统计 / Inversions and descents of two-chain interleavings](two-chain-interleavings.md)**  
  A binary word interleaves two fixed chains; inversion count and switch count measure different things. Without windows, two equal chains of length 250 give only 2.32485% linear explanation of switch-count variance from precedence indicators. The conditioning population is part of the result.

- **[扰动的方式如何改变排列统计量的记忆？ / Autocorrelation under permutation perturbations](perturbation-autocorrelation.md)**  
  For the uniform starting permutation, random insertion retains the specified ordering cost more strongly than any adjacency sum for n at least 9. Block cutting and reordering can reverse this comparison. Rejected, score-dependent moves use a different transition law.

- **[已知环结构后，短环的条件期望 / Conditional orbit statistics of short cycles](short-cycles-conditioned-on-orbits.md)**  
  Keeping relative-cycle lengths and retaining the actual color order are different conditioning operations. On 145 archived endpoint pairs, the latter explains much of the aggregate short-cycle discrepancy, with cancellation across pairs. This is a finite observation, not a universal distribution.

- **[固定顺序费用差的方差 / Variance of fixed-order cost differences](variance-of-fixed-order-differences.md)**  
  Separates squared rank displacement from inversion count under independent sampling across labels.

[数学入口](../README.md) · [跨主题章节检索](../../catalog/README.md)
