# 从问题找成果 / Find a result

不知道求解器的名字也可以用这页。找最像自己问题的小节；每个入口同时给出对象、证据和不能推出的事。阅读原证时保留文中的假设。跨课题复用的是结论成立的条件，不只是关键词。找不到？读[完整专题目录](README.md)，或用页末的检索命令。


## 加权目标会漏掉最优解吗？ / Weighted-sum scalarization

**也叫** 正线性定价、受支持的非支配解、多目标优化、supported / unsupported Pareto points、scalarisation、price visibility。
[原分损失与取等边界](price-loss.md)区分“有没有选中赢家”和“到底损失多少”；[固定父本切线](parent-prices.md)研究的是另一个量词。并读[全局定价](global-pricing.md)与[有限个价格的边界](finite-prices.md)。最坏情形与已保存答案菜单的覆盖率不矛盾；两者都不是对未来未见实例的提分预测。

## 局部可行为什么推不出全局连通？ / Reconfiguration and barriers

**也叫** 同步步幅、组合重构、汉明距离、投影宽度、reconfiguration graph、Hamming distance、landscape connectivity、higher-order interaction。
[异质加性开关及锐界](visibility.md)先假定所有二态角均满足硬约束、质量与惩罚分别可加，再研究越过分数门槛的好角如何连通；[逐步构造与局部不可见的见证](synchronous-moves.md)区分“能指定少数位”和“能按小步移动”。一旦不同开关之间存在真实的[接缝交互](visibility-seams.md)，要换假设。允许所有位置窗内排列时看[完整域和反例](full-domain-barriers.md)，不能沿用只许换开关的步幅结论。

## 局部边能解释多少全局费用？ / Identifiability and permutation statistics

**也叫** 逆序费用、换位距离、邻接统计、可辨识性、linear projection、pairwise ordering cost、Kendall distance、inverse problem。
[费用与邻边矩](route-moments.md)从均匀排列或指定洗牌总体出发；[固定两条链的交织](interleaving-law.md)另有精确正交分解。线性解释率低不等于信息论上无法恢复；均匀抽样也不是算法择优后的样本。[全排列读数可辨识什么](route-gauge.md)明确区分保原分、保比值和保排序；[两固定顺序的随机费用差](path-selection.md#用实际改边和位移衡量一次搜索跳跃)给出和实际改边数、名次位移相联的计算，不能脱离采样假设套用。

## 位置窗或共识能代表原约束吗？ / Precedence-constrained scheduling

**也叫** 先后约束、合法前缀、区间窗、线性扩张、两亲重组、poset linear extension、position windows、prefix sets、matroid basis exchange。
[可行性与精确预算](feasibility.md)是模型入口。[两端点之间能有多少合法排列](window-rigidity.md)区分原槽拼接和放开原槽；[父本日期切口的判据](../evidence/geometry/parent-cut-quotas/CUT-QUOTAS.zh.md)没有硬预算或邻接奖励。[固定前缀的基交换反例](../evidence/given-routes/fixed-prefix-exchange/PREFIX-BASE-EXCHANGE.zh.md)给出原箭与合法词作为证书：能否交换要看哪个切口，观测到多个解的共识不等于全体解都受它约束。

## 序多面体和链多面体的面数 / Order and chain polytopes

**也叫** 余维一面、极大链、最大反链、facets、maximal chains、maximum versus maximal antichain、Stanley polytopes、order polytope、chain polytope。
[八元素偏序、边表和见证](../evidence/given-routes/precedence-order-chain-426.md)与[原文定理、逐项诊断及归属](literature-and-formal-proof.md)对照读。存档指出 2025 年论文定理 10 的**右界**漏计没有遇到所选反链的极大链。证据支持该见证在自身诱导子序中不可再删，并非所有反例都至少八个点；也不等于期刊已经勘误或整篇论文失效。

## 从有限对象得到的代数、几何与拓扑 / Finite-object mathematics

- **整数提升、稳定补、Grassmannian、idempotent scheme、lifting modulo powers of two：** [从十二词到两种不同的提升问题](fixed-object-geometry.md)；[所有层的单平面原证](../evidence/given-routes/fixed-twelve-grassmann-all-levels.md)。忘掉稳定补会改变所数对象；原排列的预算和评分未进入矩阵方程。
- **梳树、整等距群、动力系统、zeta curve、integral centralizer、gonality：** [两棵树的整等距群](../evidence/given-routes/fixed-comb-integral-isometries.md)和[固定分量 ζ 曲线](../evidence/given-routes/fixed-comb-component-zeta-curves.md)。这里数的是固定分量，不是固定点，不是比赛评分。
- **等变拓扑、同伦不动点、analog category、equivariant maps、finite-dimensional vs finite CW complex：** [循环群 C120 的证明](../evidence/given-routes/fixed-window120-homotopy-fixed-threshold.zh.md)与[有限维源的边界](../evidence/given-routes/fixed-window120-finite-dimensional-source-boundary.zh.md)。同一群动作的三个阈值 16、24、120 分别对应不同源空间，不能混成一个阈值，也不是全部循环群的结论。[文献与证据范围](literature-and-formal-proof.md)。

## 什么实验证据能支撑算法归因？ / Benchmarking and causal attribution

**也叫** 成对对照、机会成本、方差、排序翻转、selection bias、paired comparison、ablation、measurement noise、simulation-to-benchmark gap。
[实验与分数](experimental-evidence-and-method.md)保存历史切片；[有限菜单的多数环](fixed-menu-win-relations.md)甚至能找到 A 胜 B、B 胜 C、C 胜 A 的三稿，对这组图成立，不给出总体胜率。[最后四稿及对照缺陷](engineering-lineage.md#最后冲刺的路径选择与预算修复)把整稿收益和单个设计的归因分开：Axis 的 912.256 是 25 点初测，不是这里独立确认的百点终测结果。[精确源码](../solvers/search-dynamics/Axis.cpp) · [复核包](../evidence/search-dynamics/path-selection.tar.gz)。

## 证明、反例、实现怎么核对？ / Provenance and independent checks

- **正式证明 / formal verification：** [各声明与依赖的历史清单](../proofs/source-certification-inventory.tsv) → [Lean 工程及构建说明](../proofs/lean-cf2291a/README.md)；原生实验、纸证与 Lean 声明不是同一种证据。
- **合法性与数值边界 / feasibility, rounding, hard budget：** [旧评分审计](score-audit.md) → [60311 整程序见证](../evidence/validation/cold-fallback/current-60311-process-audit.tar.gz) → [其对求解器的实际影响](engineering-lineage.md)。一个反例足以否定“始终合法”，不能据此估计线上失效率。
- **代码及实交身份 / solver lineage, receipt, source fingerprint：** [从谱系辨查实现](engineering-lineage.md) → [源码目录与对应回执](../solvers/README.md)。待交、编译失败、初测正分与终测成绩分别记录。
- **引用 / citation：** 保留作者、仓库、commit、路径、节标题；归档内材料再写成员名，引用外部论文则指向原作者/DOI。[逐源索引](../evidence/receipt-audit/literature-source-index.tsv)区分论文、历史文献线索与仓内工作。转发数据、图片或打包代码前先看[许可例外](../LICENSE.md)。

## 无依赖的本地检索 / Local search

[逐节索引 / Section catalog](sections.tsv)覆盖专题正文的小节，包含可直接定位的文件与行号、中英文检索词、正文提到的证据类别及原件路径。证据标签标记本节**提及**了什么，不代表每个结论都已证明或形式化。英文词条见[主题词表](subjects.tsv)。用 `python tools/build-section-catalog.py --check` 核对索引；仅在专题正文改变时重新生成即可。

在仓库根目录运行（Python 3.8+）；默认检索本页和主题正文，只输出定位，不执行归档或实验。

```sh
python -X utf8 tools/find-research.py "order polytope"
python -X utf8 tools/find-research.py "同步步幅" --json
python -X utf8 tools/find-research.py "60311" --evidence --limit 12
python -X utf8 tools/find-research.py "FIVE-PROCESSES.tsv" --archive-names --limit 8
```

英文同义词先指向本页的相应节，顺着节内链接到中文原证。原证有时封存在压缩包内；`--archive-names` 按成员名定位顶层归档的直接成员，不解包、不检索成员正文，也不会递归进入内层归档。分卷（如 `.tar.gz.part00`）、单独的 zlib 载荷及历史提交不在这个成员检索范围内；按专题原说明重组和核对后再用。
