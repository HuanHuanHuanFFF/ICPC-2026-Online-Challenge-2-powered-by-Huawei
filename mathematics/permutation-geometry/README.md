# 排列几何 / Permutation geometry

When do endpoint constraints permit a shortest path or a common order?

- **[何时存在沿途合法的最短相邻换位链？ / Shortest adjacent-transposition paths](shortest-adjacent-transpositions.md)**  
  For two permutations, the disagreement count is the unconstrained length. Without positional or budget bounds the intermediate words on shortest paths are precisely the linear extensions of the common precedence order.

- **[端点位置窗与线性扩张计数 / Position windows and linear extensions](position-windows-and-linear-extensions.md)**  
  Restricting each label to one of its two endpoint slots leaves exactly two to the number of alternating components assignments. Allowing every integer position in each endpoint interval can leave exponentially more. This counting statement does not include the budget predicate.

- **[槽位支撑与邻边支撑何时等价？ / Slot support versus adjacency support](slot-and-edge-support.md)**  
  With two fixed permutations, a sentinel and their common precedences, the note characterizes the binary choices that satisfy both support requirements. This is not an independent budget certificate.

- **[从弦的交错读出块换位费用 / Chord diagrams of block transpositions](transposition-chord-costs.md)**  
  For disjoint swaps with completely alternating endpoints and matching gap totals, a path can flip each pair once without exceeding the larger endpoint cost. An unmatched gap can break that inference.

- **[环交错图与单路拼接计数 / Interlacement graphs and single-cycle recombination](cycle-recombination.md)**  
  Fix two cycles on the same labels. Their relative cycle lengths constrain how many edge recombinations are themselves single cycles; with the actual circular order the interlacement graph controls the cycle count for each mask. A single cycle need not meet other scheduling constraints.

- **[正反断口的可行性与保序条件 / Circular cuts, reversals and rankings](circular-cuts-and-reversals.md)**  
  For a fixed labelled circular order, simultaneous legality at forward and reverse cuts is restricted. Once the prescribed legality pattern is realizable, the model can realize arbitrary rankings among the legal words, including ties; this existential statement allows changing the input.

- **[前缀搬运量与成对先后费用 / Prefix transport and pairwise ordering cost](prefix-transport-and-pairwise-cost.md)**  
  The exact cost difference between specified orders is a signed sum over reversed pairs. Weighted displacements give a second expression for the same difference. The identity does not assert feasibility of intermediate moves.

- **[抽插距离的四角交错差 / Mixed differences of insertion distance](mixed-differences-of-insertion-distance.md)**  
  For the specified two-parent slot-flip model on 500 labels, the positive extreme of a mixed difference in insertion distance is 91 and the negative extreme is −228. Different concrete instances attain the two ends.

- **[两组日期配额刻画给定切口的前缀可行性 / Prefix feasibility from two sets of date quotas](prefix-feasibility-by-cut-quotas.md)**  
  Fix the endpoint permutations and their stated precedence and position constraints. A certificate in this domain does not automatically add a budget or other objectives.

- **[可行前缀不满足拟阵基交换：两个固定反例 / Failure of basis exchange for feasible prefixes](failure-of-prefix-basis-exchange.md)**  
  Fix the endpoint permutations and their stated precedence and position constraints. A certificate in this domain does not automatically add a budget or other objectives.

[数学入口](../README.md) · [跨主题章节检索](../../catalog/README.md)
