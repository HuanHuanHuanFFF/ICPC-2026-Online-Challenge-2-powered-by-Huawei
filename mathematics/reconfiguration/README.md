# 重构与同步障碍 / Reconfiguration & synchronization

When can legal local moves connect given configurations?

- **[局部可扩展性对全局同步步幅的锐界 / Projection width and synchronized moves](projection-width-and-synchronous-moves.md)**  
  In a binary cube whose corners are all hard-feasible, assume both quality and penalty are affine in the switches. Uniform extendability of partial assignments bounds the largest Hamming step needed to connect the threshold set. The additive hypotheses and coordinate metric matter.

- **[一条混合交互或一个三角形怎样改变同步界？ / Synchronization under pairwise interactions](pair-interactions-and-extendability.md)**  
  Starting from the additive-cube comparison, one mixed edge and a triangle have different sharp effects on the necessary Hamming step. The model bounds the order of its interaction terms; the result is not about arbitrary higher-order objectives.

- **[局部投影可以隐去必须同时发生的变化 / Local observations can hide synchronized changes](local-marginals-and-synchronization.md)**  
  Some fixed endpoint constructions admit all patterns on small coordinate sets yet require a large simultaneous Hamming move to stay above the endpoint threshold. Coordinates are switches, not individual tasks or edges.

- **[从固定槽位放宽到完整可行域后，屏障还在吗？ / Energy barriers beyond a fixed-slot subspace](energy-barriers-beyond-fixed-slots.md)**  
  Two inputs can agree on extensive histogram information yet have entirely different attainable path minima. Conversely, a local seam can sometimes certify the full barrier. Always specify the ambient domain and permitted move.

- **[单条接缝能否认证全域路径低谷？ / Seam certificates in a fixed-slot space](fixed-slot-seam-certificates.md)**  
  For 433 selected endpoint pairs, 212 had a barrier in the specified binary recombination space; a single seam certified the full depth for 164 of those. This is a fixed retrospective corpus, not a frequency estimate for new inputs.

- **[嵌套区间窗与路径上的必经障碍 / Barriers in nested position windows](nested-window-transition-barriers.md)**  
  Nested windows can force any admissible path between two endpoints below their common value, even with detours and revisits. In the constructed family the binary description covers the full window-feasible space; an arbitrary binary restriction need not do so.

- **[硬预算可以加倍峰间必付的接缝数 / Hard budgets and peak separation](budget-constrained-peak-separation.md)**  
  Within the specified nested-window tree model, an added hard budget can double the minimum peak number of simultaneously bad seams. This counts seams, not the numerical depth measured in raw objective units.

- **[端点之间的连续插值与逐位整数路径 / Continuous interpolation versus integer paths](integer-path-interpolation.md)**  
  Continuous interpolation can control three totals without providing an admissible discrete path. The note bounds discrete losses with bounded component support and explicit seam accounting, without requiring every corner to pass the budget.

[数学入口](../README.md) · [跨主题章节检索](../../catalog/README.md)
