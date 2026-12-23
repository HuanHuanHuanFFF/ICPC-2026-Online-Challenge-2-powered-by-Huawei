# Research topics · 按对象检索

Search this page for a term in English or Chinese. [Find a section](README.md) · [Review evidence](../notes/review.md)

## Benchmarking

- [消融里的零并非总是基线 / Baseline drift in ablation studies](../engineering/benchmarking/ablation-baseline-drift.md) · ablation baseline drift paired control treatment confounding parameter zero 消融实验 因果归因 混杂因素 零参数
- [可以事后重建，不等于可以在线发现 / Replay, discovery and equal-budget endpoints](../engineering/benchmarking/discovery-versus-endpoint.md) · offline reconstruction online discovery endpoint full-budget validation trajectories replay oracle 离线重建 轨迹 终值
- [正权重与单调校准的反例 / When a finite benchmark cannot be recalibrated](../engineering/benchmarking/monotone-calibration-counterexample.md) · monotone calibration rank reversal domain transfer benchmark impossibility nonnegative weights counterexample 单调校准 排名反转 非负权重 21 implementations
## Correctness

- [局部合法不等于整稿合法 / Whole-process feasibility under hard budgets](../engineering/correctness/whole-process-budget-validation.md) · whole process budget validation DAG time windows feasibility final output hard constraints 全流程可行性 硬预算
## Implementation Contracts

- [缓存究竟保存了什么？ / Snapshot validity and cache scope](../engineering/implementation-contracts/snapshot-validity-and-scope.md) · snapshot validity cache invalidation reuse contract 缓存失效 复用边界
## Numerical Reliability

- [同一 binary64 不等于同一真值 / Certifying a rounding collision](../engineering/numerical-reliability/rounding-cell-certificates.md) · IEEE 754 binary64 double rounding collision rounding cell ULP interval certificate Taylor exact rational floating point equal values 浮点数 舍入碰撞 误差 4058fffcb90a146c
## Performance Engineering

- [时钟回放、固定工作量和自然运行 / Replay clocks versus wall-clock execution](../engineering/performance-engineering/replay-clock-versus-wall-clock.md) · replay clock fixed work wall clock CPU timing deadline benchmark 实际截止时间 时钟回放
- [工作区生命周期与峰值内存 / Workspace lifetime, ELF BSS and peak RSS](../engineering/performance-engineering/static-footprint-versus-peak-rss.md) · static footprint peak resident set size RSS memory ELF BSS working set 静态内存 常驻内存
## Reproducibility

- [身份核对、确定性重算与重建 / Identity is not reproducibility](../engineering/reproducibility/identity-and-replay.md) · source identity provenance fingerprint reproducibility deterministic replay evidence 证据溯源 指纹
## Affine Semigroups

- [仿射半群的导子分层与局部格洞 / Conductor strata and local semigroup holes](../mathematics/affine-semigroups/conductor-strata-and-local-holes.md) · affine semigroup conductor ideal lattice holes homogenized root polytope 格点空洞 导子
- [分次半群代数的关系模与极小自由分解 / Syzygies and a minimal graded resolution](../mathematics/affine-semigroups/minimal-graded-resolution.md) · graded minimal free resolution syzygy Betti numbers Ehrhart Hilbert series 关系模 极小自由分解
- [格洞、正规化和 Cohen–Macaulay 深度 / Normalization, lattice holes and Cohen–Macaulay depth](../mathematics/affine-semigroups/normalization-holes-and-depth.md) · normalization semigroup ring Cohen Macaulay lattice saturation depth root polytope 正规化 深度
- [正则三角剖分与不同首项理想 / Triangulations versus initial ideals](../mathematics/affine-semigroups/triangulations-and-initial-ideals.md) · regular triangulations Groebner Gröbner basis toric ideals initial ideal root polytope 三角剖分 首项理想
## Algebraic Geometry

- [两个整反射算子的等距中心化子 / Integral isometry centralizers of two reflection operators](../mathematics/algebraic-geometry/integral-isometry-centralizers.md) · integral reflection isometry centralizer algebraic torus Zariski dense 整等距中心化群
- [固定分量 ζ 曲线的唯一最小线性系 / Intrinsic minimal pencils of fixed-component zeta curves](../mathematics/algebraic-geometry/intrinsic-minimal-pencils.md) · algebraic curves gonality minimal pencil linear series normalization 固定分量 曲线 线性系
- [固定曲线间的非常值映射与公共覆盖 / Nonconstant maps and common covers](../mathematics/algebraic-geometry/nonconstant-maps-and-common-covers.md) · common cover nonconstant morphism smooth projective curve toral dynamics 公共覆盖 代数曲线
- [同一复曲线的实形式与实分歧值计数 / Real forms and counts of real branch values](../mathematics/algebraic-geometry/real-forms-and-branch-values.md) · real forms real branch points ramification isomorphism complex curves 实形式 分歧点
- [无实点曲线的实映射次数 / Real gonality of curves without real points](../mathematics/algebraic-geometry/real-gonality-of-curves.md) · real gonality real locus empty minimal degree real projective line 无实点 最小次数
- [反射多项式的分裂域与子树嵌入 / Splitting fields of reflection polynomials](../mathematics/algebraic-geometry/reflection-splitting-fields.md) · reflection polynomial splitting field Galois group induced subtree 伽罗瓦群 分裂域
- [两个整环面反射系统固定分量的 ζ 函数 / Zeta functions of fixed components in two toral systems](../mathematics/algebraic-geometry/zeta-functions-of-fixed-components.md) · fixed component zeta function integral torus automorphism dynamics 代数环面 动力系统
## Arrangement Topology

- [临界补空间中可由球面表示的同调类 / Spherical classes in the critical complement](../mathematics/arrangement-topology/critical-complement-and-spherical-classes.md) · spherical homology classes Hurewicz map complement metric space 球面同调类
- [交比与过点线性系的同时极小化 / Cross-ratios and simultaneous pencil minima](../mathematics/arrangement-topology/cross-ratio-and-simultaneous-minima.md) · cross ratio pencils rank two uniform metric simultaneous minima 交比 铅笔
- [有限方向族补空间的 Whitehead 模型 / A Whitehead model for finite direction complements](../mathematics/arrangement-topology/finite-direction-whitehead-model.md) · Whitehead product finite directions complement homotopy type 有限方向 补空间
- [正定内积的例外分支有限性 / Exceptional branches for a fixed positive definite metric](../mathematics/arrangement-topology/finite-exceptions-for-each-inner-product.md) · positive definite inner product exceptional pencil Lie dimension 正定度量 例外分支
- [两个线性系的极小值为何不相容 / Incompatible minima of a pair of pencils](../mathematics/arrangement-topology/incompatible-pencil-minima.md) · incompatible pencils Lie dimension minimum positive metric 同时极小
- [秩分层上的环绕类 / Linking classes on rank strata](../mathematics/arrangement-topology/linking-classes-on-rank-strata.md) · rank stratification linking cycles homology classes 秩分层 环绕
- [由关联关系恢复实分歧点 / Recovering real ramification from an incidence relation](../mathematics/arrangement-topology/recovering-real-ramification.md) · incidence graph reconstruction real ramification pencil 分歧点 关联图
- [补空间的楔和型与乘积型 / Wedge versus product in fixed complements](../mathematics/arrangement-topology/wedge-versus-product-complements.md) · wedge sum product homotopy type metric complements 楔和 同伦型
## Discrete Extremes

- [所有真子集都变差时，全体能改善多少？ / Collective improvement with no improving proper subset](../mathematics/discrete-extremes/collective-improvement-with-no-improving-subset.md) · collective improvement nonempty proper subsets strict deterioration adjacent separated blocks 全体改进 真子集
- [相邻块联合变化的极值幅度 / Extremal amplitude of adjacent-block interaction](../mathematics/discrete-extremes/extremal-interaction-amplitude.md) · adjacent blocks joint gain interaction amplitude extremal simultaneous changes 交互幅度
- [受限交互图上的严格局部极大点 / Extremal strict peak sets](../mathematics/discrete-extremes/extremal-local-peak-sets.md) · strict local maximum peak sets Boolean cube independent set Sperner single flip 局部极大点
## Equivariant Topology

- [循环群 C120 的模拟范畴与同伦不动点阈值 / Analog category of the cyclic group C120](../mathematics/equivariant-topology/analog-category-of-the-cyclic-group-c120.md) · acat(C120) C_120 cyclic group analog category homotopy fixed points EG Knudsen Weinberger 2411.14958 10.2140/agt.2026.26.1585 Postnikov 15 16 同伦不动点 模拟范畴
- [循环群作用的等变 K 指标测试 / Equivariant K-index tests for a cyclic action](../mathematics/equivariant-topology/equivariant-k-index-tests.md) · equivariant K theory representation ring index annihilator cyclic group 等变K理论 表示环
- [有限维可缩源与有限可缩源的差异 / Finite-dimensional versus finite contractible sources](../mathematics/equivariant-topology/finite-dimensional-versus-finite-sources.md) · finite dimensional contractible G CW source Smith theory C120 24 fixed point tree 可缩源 有限胞复形
- [同伦不动点的首个非平凡高阶族 / First nontrivial families of homotopy fixed points](../mathematics/equivariant-topology/first-nontrivial-families.md) · homotopy fixed point spaces nontrivial families connectivity C120 同伦群
- [图骨架与非交换基本群 / Graph skeleta and nonabelian fundamental groups](../mathematics/equivariant-topology/graph-skeleta-and-components.md) · graph skeleton fundamental group homotopy classes C120 非交换基本群
- [同伦不动点的素数分解与扩张数据 / Prime components and extension data](../mathematics/equivariant-topology/prime-components-and-extension-data.md) · Postnikov tower splitting prime components extensions homotopy fixed points C120 素数分解
- [固定同伦空间的自由 pro-2 秩 / Pro-2 rank of fixed homotopy spaces](../mathematics/equivariant-topology/pro-two-rank-of-homotopy-fixed-spaces.md) · free pro-2 group rank centralizer homotopy fixed point space C120 自由群
- [C120 的循环子群与三类临界阈值 / Thresholds for cyclic subgroups of C120](../mathematics/equivariant-topology/thresholds-for-cyclic-subgroups.md) · acat cyclic subgroups C12 C15 C24 C120 3-special analog category Sylow 循环子群
## Formal

- [机器检查的证明 / Machine-checked proof sources](../mathematics/formal/README.md) · Lean 4 mathlib machine checked proof certified declarations CF2291A 形式化验证
## Integral Linear Algebra

- [特征二中的互补不变直和分解 / Complementary decompositions in characteristic two](../mathematics/integral-linear-algebra/complementary-decompositions-in-characteristic-two.md) · characteristic 2 invariant complementary direct summands binary field 特征二 稳定直和
- [遗忘不变补空间后的提升障碍 / Forgetting an invariant complement](../mathematics/integral-linear-algebra/forgetting-the-invariant-complement.md) · Grassmannian rank six invariant subspace lift complement mod 4 模四 提升 障碍
- [整数双中心化子与模四提升失败 / Integral double centralizers and failure to lift modulo four](../mathematics/integral-linear-algebra/integral-double-centralizer.md) · integral double centralizer adjacency degree matrices modulo four lifting obstruction 模4 整数提升
- [幂等元概形与模二分解的提升障碍 / Idempotent schemes and obstructed lifts](../mathematics/integral-linear-algebra/integral-idempotent-scheme.md) · idempotent scheme mod 2 decomposition lifting integral algebraic geometry 幂等元概形
- [Grassmann 图册中的不变子空间计数 / Counting invariant subspaces across Grassmannian charts](../mathematics/integral-linear-algebra/invariant-subspaces-across-charts.md) · invariant subspace counting characteristic two Grassmannian Grassmann charts 不变子空间
- [模二的幂时不变子空间的提升与相容 / Lifting invariant subspaces modulo powers of two](../mathematics/integral-linear-algebra/lifting-invariant-planes-to-all-levels.md) · 2-adic lifting mod 4 mod 8 invariant planes Grassmannian compatible lifts 803 2560 模四 整数提升
## Inverse Problems

- [逐时完整边分布仍可能丢失路径事件 / Identifiability from edge marginals](../mathematics/inverse-problems/identifiability-from-edge-marginals.md) · edge marginals identifiability joint distribution trajectories cross time path events 边际分布 可识别性
- [从排列的全部读数能辨识哪些参数？ / Identifiability from permutation readouts](../mathematics/inverse-problems/identifiability-from-order-readouts.md) · inverse problem parameter identifiability permutation observations gauge freedom 参数辨识 规范自由度
## Foundations

- [排列模型与记号 / A constrained permutation model](../mathematics/model-and-notation.md) · permutation optimization model notation precedence constraints directed acyclic graph position windows scoring budget DAG 排列优化 先后约束 位置窗 记号
## Multiobjective Optimization

- [有限价格网格的指数收敛与振荡前因子 / Finite-price grids and oscillating asymptotics](../mathematics/multiobjective-optimization/finite-price-grid-asymptotics.md) · finite price grid asymptotics approximation exponential convergence oscillation 有限价格网格
- [共享扰动下的排名翻转半径 / Ranking reversal under a shared input perturbation](../mathematics/multiobjective-optimization/shared-input-ranking-stability.md) · ranking reversal radius common perturbation robustness sensitivity 排名翻转半径
- [正线性标量化会遗漏多少最优值？ / Supported points and the worst loss of scalarization](../mathematics/multiobjective-optimization/supported-points-and-worst-case-loss.md) · positive weighted sum scalarization supported solutions Pareto front worst case loss Specht ratio multiobjective optimization 8.213927409252 1908.01181 正线性标量化 帕累托前沿 加权和
- [以固定参考点作切线定价，一次比较能损失多少？ / Loss under tangent scalarization](../mathematics/multiobjective-optimization/tangent-price-loss.md) · tangent scalarization single linearization reference point one step loss 切线定价
- [两个控制变量下，四角何时足以认证赢家？ / Two-parameter winner stability](../mathematics/multiobjective-optimization/two-parameter-winner-stability.md) · rectangle corners winner stability parametric optimization budget quality 四角判定
## Permutation Geometry

- [正反断口的可行性与保序条件 / Circular cuts, reversals and rankings](../mathematics/permutation-geometry/circular-cuts-and-reversals.md) · circular permutation cuts reversal ranking order ties 圆周排列
- [环交错图与单路拼接计数 / Interlacement graphs and single-cycle recombination](../mathematics/permutation-geometry/cycle-recombination.md) · permutation crossover interlacement graph single cycle recombination cycles circuit nullity 环交错图
- [可行前缀不满足拟阵基交换：两个固定反例 / Failure of basis exchange for feasible prefixes](../mathematics/permutation-geometry/failure-of-prefix-basis-exchange.md) · basis exchange axiom matroid counterexample feasible prefixes 拟阵 基交换公理
- [抽插距离的四角交错差 / Mixed differences of insertion distance](../mathematics/permutation-geometry/mixed-differences-of-insertion-distance.md) · insertion distance interaction longest common subsequence mixed differences 抽插距离
- [端点位置窗与线性扩张计数 / Position windows and linear extensions](../mathematics/permutation-geometry/position-windows-and-linear-extensions.md) · linear extensions position windows precedence poset counting topological sorts 线性扩张 拓扑排序
- [两组日期配额刻画给定切口的前缀可行性 / Prefix feasibility from two sets of date quotas](../mathematics/permutation-geometry/prefix-feasibility-by-cut-quotas.md) · prefix feasibility date quotas cut calendars common order 前缀可行 日期配额
- [前缀搬运量与成对先后费用 / Prefix transport and pairwise ordering cost](../mathematics/permutation-geometry/prefix-transport-and-pairwise-cost.md) · prefix transport pairwise ordering cost weighted inversions 前缀搬运 逆序
- [何时存在沿途合法的最短相邻换位链？ / Shortest adjacent-transposition paths](../mathematics/permutation-geometry/shortest-adjacent-transpositions.md) · adjacent swaps geodesics Kendall tau distance shortest path linear extensions windows 最短相邻换位链 相邻交换
- [槽位支撑与邻边支撑何时等价？ / Slot support versus adjacency support](../mathematics/permutation-geometry/slot-and-edge-support.md) · adjacency support slot support feasible crossover common order 槽位支撑 边支撑
- [从弦的交错读出块换位费用 / Chord diagrams of block transpositions](../mathematics/permutation-geometry/transposition-chord-costs.md) · chord diagrams crossing block transpositions budget feasibility 弦图 块换位
## Permutation Statistics

- [局部邻接统计对全序费用的解释率 / Projecting pairwise order costs onto local adjacency statistics](../mathematics/permutation-statistics/adjacency-and-pairwise-cost-variance.md) · local adjacency statistics conditional variance pairwise costs 局部邻接 条件方差
- [扰动的方式如何改变排列统计量的记忆？ / Autocorrelation under permutation perturbations](../mathematics/permutation-statistics/perturbation-autocorrelation.md) · permutation perturbation autocorrelation random shuffle mixing time 自相关 扰动
- [已知环结构后，短环的条件期望 / Conditional orbit statistics of short cycles](../mathematics/permutation-statistics/short-cycles-conditioned-on-orbits.md) · conditional short cycles orbit interlacing expectations 短环 期望
- [两链交织：逆序统计与换链统计 / Inversions and descents of two-chain interleavings](../mathematics/permutation-statistics/two-chain-interleavings.md) · two chain interleavings binary words inversions descents 逆序 下降数
- [两个固定排列的费用差方差 / Variance of the cost difference between two fixed orders](../mathematics/permutation-statistics/variance-of-fixed-order-differences.md) · Kendall inversions rank displacement variance cost difference random weights 排列位移 方差
## Poset Polytopes

- [具有相同 Ehrhart 计数的凸体可以有不同的简单顶点 / Ehrhart equivalence and simple vertices](../mathematics/poset-polytopes/ehrhart-counts-and-simple-vertices.md) · Ehrhart equivalence simple vertices order and chain polytopes Hibi Li 格点计数 简单顶点
- [极大反链未必截到所有极大链：一个八元素面数反例 / Maximal antichains and facet bounds of order and chain polytopes](../mathematics/poset-polytopes/maximal-antichains-and-facet-bounds.md) · Bhandari Cunningham Morrell Oh Smith 2025 Gap Between the Number of Facets of the Two Poset Polytopes Theorem 10 upper bound counterexample correction facet gap order polytope chain polytope maximum maximal antichain missed maximal chains 10.1007/s00026-025-00776-9 arXiv:2405.17646 eight-element graded poset 论文错误 反例 勘误 定理10 定理 10 偏序 上界 极大反链 最大反链 面数差
## Reconfiguration

- [硬预算可以加倍峰间必付的接缝数 / Hard budgets and peak separation](../mathematics/reconfiguration/budget-constrained-peak-separation.md) · hard budget peak separation transition barriers nested windows 硬预算 屏障
- [从固定槽位放宽到完整可行域后，屏障还在吗？ / Energy barriers beyond a fixed-slot subspace](../mathematics/reconfiguration/energy-barriers-beyond-fixed-slots.md) · energy barriers full feasible domain fixed slots histogram path bottleneck 能垒
- [单条接缝能否认证全域路径低谷？ / Seam certificates in a fixed-slot space](../mathematics/reconfiguration/fixed-slot-seam-certificates.md) · fixed slot seam certificates valley depth paired switches 拼接 低谷证书
- [端点之间的连续插值与逐位整数路径 / Continuous interpolation versus integer paths](../mathematics/reconfiguration/integer-path-interpolation.md) · integer path continuous interpolation feasibility rounding 连续插值 整数路径
- [局部投影可以隐去必须同时发生的变化 / Local observations can hide synchronized changes](../mathematics/reconfiguration/local-marginals-and-synchronization.md) · local projections hidden Hamming barrier 63 64 65 125 250 switches local observability covering array strength 局部投影 同步障碍
- [嵌套区间窗与路径上的必经障碍 / Barriers in nested position windows](../mathematics/reconfiguration/nested-window-transition-barriers.md) · nested windows energy barrier transition tree permutation reconfiguration 嵌套区间窗 必经障碍
- [一条混合交互或一个三角形怎样改变同步界？ / Synchronization under pairwise interactions](../mathematics/reconfiguration/pair-interactions-and-extendability.md) · pairwise interactions synchronization extendability Hamming bounds 二元交互 同步
- [局部可扩展性对全局同步步幅的锐界 / Projection width and synchronized moves](../mathematics/reconfiguration/projection-width-and-synchronous-moves.md) · projection width synchronized moves sharp bound Hamming connectivity Boolean cube extendability concave modular covering array strength k-2d+2 同步步幅 汉明距离 可扩展性
## Notes

- [The analog category of C120 and three equivariant mapping thresholds](../notes/analog-category-c120.md)
- [原120窗的完整存在性定理：50道真壁，余62道全部有实际连续等变映射](../notes/c120-integral-tate.zh.md)
- [All 63-coordinate patterns occur, yet one move must flip 125 bits](../notes/local-projections.md)
- [An eight-element counterexample to the upper bound in Theorem 10 of Bhandari et al. (2025)](../notes/poset-facet-gap.md)
- [Evidence and literature review · 文献与证据边界](../notes/review.md)
- [A sharp Hamming connectivity bound from projection width](../notes/synchronized-moves.md)
