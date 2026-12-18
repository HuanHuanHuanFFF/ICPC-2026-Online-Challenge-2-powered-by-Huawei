# CF2291A 版本索引

文件名按 **题号－框架－实验场景－实现者－版本** 排列。用 Ctrl+F 搜版本号或路线名即可跳转到源码。[新旧名及 SHA-256 对照表](CF2291A_versions.csv)保留旧名，V97 起 legacy 列仅表示旧格式的兼容写法。[线上成绩](CF2291A_RESULTS.md)按提交号记录，历史成绩中的简写沿用当时的标签。

|示例|含义|
|---|---|
|EvoX-Fast-Astra-V92|原生 EvoX 短时种群，由 Astra 生成|
|KDA-FlameChase-AstraA2-V46|官方 KDA 的 Flame Chase，A2 路 Astra 实现|
|EvoX-Relay55-Astra-V44.3|上一轮文件接力 EvoX 的 E55 批次，Astra 生成|
|Fusion-EvoX-Codex-V65|Codex 从 EvoX 提取机制，合入既有搜索|
|Pro-Beam-Codex-V93|网页 Pro 参与构思或审阅，Codex 实现前缀构造|

## 怎样看来源

- **EvoX-Compact-Astra** 表示从空种群开始、完整时限、原生控制器最多接受 14000 个源码字符的 E1 对照。Fusion-Density-Codex 表示主控将依赖密度相关的扫描规则单独移植给较短的旧版程序。

- **EvoX** 的 Full、Light、Fast、Pareto 分别为完整预算、轻量、短时和双目标。FullA 和 FullA1 为早期独立启动，Full 对应后续 A2。XHigh 和 Persistent 是独立受控对照。Port 表示在控制器外做过兼容或算法修改，不能当作模型原件。上一轮的 BlankB2、SeedB1 和 Relay 加批次号表示旧接入方式，含种子及演化产物。
- **KDA** 只标在与官方 Flame Chase 候选指纹一致的文件上。Relay 表示借鉴轮换方式的独立会话或其成果移植。Fusion 表示多路合并。Direct 标记单独实现、诊断或编译对照。Legacy 是早期留存版本。
- **实现者** 标识负责程序或最终集成的会话。Astra 是已知的 GPT‑6.3 Astra，AstraA1 和 AstraA2 进一步标出 KDA 分组。Codex 表示主控或独立开发会话，未细分模型档位。Unknown 表示缺少可核实的个人或会话记录。思路来源与最终实现可能不同。
- **版本** 保留主次编号。原文件后缀 v12_3 对应 V12.3。O2 和 O3Only 是编译对照，Perf 开头的是 V21 性能变体。早期提交用 V5b、V7 等成绩标签时，以提交记录所链的文件为准。带 Withdrawn 的四份旧文件包含已确认的错误，仅供复盘。

来源可查[早期谱系](review/decisions.md)、[四路实验](experiments/round14/README.md)、[官方轮换记录](experiments/round14/official/README.md)、[上轮复盘](CF2291A_DEEP_REVIEW.md)和[原生 EvoX 实验](experiments/evo15/README.md)。

## 维护

在仓库根目录运行 `python -B research/experiments/cf_versions.py 44_3 V92` 可查文件名。无参数时检查索引、版本号和源码摘要。新增版本按上表命名，确认已有源码无意外改动后加 `--write` 更新两张表。保留已提交程序的原始字节和换行。

<!-- versions -->

点击版本号查看源码，点击分数查看对应的 CF 提交。只按源码指纹匹配，横线表示没有可匹配的回执。

## 当前实验 · V62 起

|版本与源码|框架|场景|实现者|CF 初测|
|---|---|---|---|---:|
|[V62](solvers/CF2291A-EvoX-FullA-Astra-V62.cpp)|EvoX|FullA|Astra|[889.107](https://codeforces.com/contest/2291/submission/402162257)|
|[V63](solvers/CF2291A-Fusion-EvoX-Codex-V63.cpp)|Fusion|EvoX|Codex|[908.723](https://codeforces.com/contest/2291/submission/402162620)|
|[V64](solvers/CF2291A-EvoX-FullA1-Astra-V64.cpp)|EvoX|FullA1|Astra|[881.522](https://codeforces.com/contest/2291/submission/402167537)|
|[V65](solvers/CF2291A-Fusion-EvoX-Codex-V65.cpp)|Fusion|EvoX|Codex|[909.572](https://codeforces.com/contest/2291/submission/402167892)|
|[V65.1](solvers/CF2291A-Fusion-EvoX-Codex-V65.1.cpp)|Fusion|EvoX|Codex|[909.079](https://codeforces.com/contest/2291/submission/402189213)|
|[V65.2](solvers/CF2291A-Fusion-EvoX-Codex-V65.2.cpp)|Fusion|EvoX|Codex|—|
|[V66](solvers/CF2291A-EvoX-PortA1-Codex-V66.cpp)|EvoX|PortA1|Codex|[889.694](https://codeforces.com/contest/2291/submission/402171665)|
|[V66.1](solvers/CF2291A-EvoX-PortA1-Codex-V66.1.cpp)|EvoX|PortA1|Codex|—|
|[V67](solvers/CF2291A-EvoX-PortA1-Codex-V67.cpp)|EvoX|PortA1|Codex|[884.860](https://codeforces.com/contest/2291/submission/402175892)|
|[V68](solvers/CF2291A-Fusion-EvoX-Codex-V68.cpp)|Fusion|EvoX|Codex|[编译失败](https://codeforces.com/contest/2291/submission/402171956)|
|[V68.1](solvers/CF2291A-Fusion-EvoX-Codex-V68.1.cpp)|Fusion|EvoX|Codex|[909.094](https://codeforces.com/contest/2291/submission/402176285)|
|[V69](solvers/CF2291A-EvoX-PortA1-Codex-V69.cpp)|EvoX|PortA1|Codex|—|
|[V70](solvers/CF2291A-Fusion-EvoX-Codex-V70.cpp)|Fusion|EvoX|Codex|[909.321](https://codeforces.com/contest/2291/submission/402182532)|
|[V71](solvers/CF2291A-EvoX-PortP1-Codex-V71.cpp)|EvoX|PortP1|Codex|—|
|[V72](solvers/CF2291A-EvoX-XHigh-Astra-V72.cpp)|EvoX|XHigh|Astra|[889.226](https://codeforces.com/contest/2291/submission/402179316)|
|[V73](solvers/CF2291A-EvoX-Persistent-Astra-V73.cpp)|EvoX|Persistent|Astra|[886.826](https://codeforces.com/contest/2291/submission/402179643)|
|[V74](solvers/CF2291A-EvoX-Full-Astra-V74.cpp)|EvoX|Full|Astra|[888.732](https://codeforces.com/contest/2291/submission/402185097)|
|[V75](solvers/CF2291A-EvoX-Fast-Astra-V75.cpp)|EvoX|Fast|Astra|[882.147](https://codeforces.com/contest/2291/submission/402183656)|
|[V76](solvers/CF2291A-EvoX-Light-Astra-V76.cpp)|EvoX|Light|Astra|[888.881](https://codeforces.com/contest/2291/submission/402184065)|
|[V77](solvers/CF2291A-EvoX-XHigh-Astra-V77.cpp)|EvoX|XHigh|Astra|[888.881](https://codeforces.com/contest/2291/submission/402185496)|
|[V78](solvers/CF2291A-Pro-Prefix-Codex-V78.cpp)|Pro|Prefix|Codex|[907.981](https://codeforces.com/contest/2291/submission/402186737)|
|[V79](solvers/CF2291A-EvoX-Fast-Astra-V79.cpp)|EvoX|Fast|Astra|[885.139](https://codeforces.com/contest/2291/submission/402186387)|
|[V80](solvers/CF2291A-EvoX-Light-Astra-V80.cpp)|EvoX|Light|Astra|[891.356](https://codeforces.com/contest/2291/submission/402187579)|
|[V81](solvers/CF2291A-Pro-Beam-Codex-V81.cpp)|Pro|Beam|Codex|[874.818](https://codeforces.com/contest/2291/submission/402188784)|
|[V82](solvers/CF2291A-EvoX-Full-Astra-V82.cpp)|EvoX|Full|Astra|[894.454](https://codeforces.com/contest/2291/submission/402187971)|
|[V83](solvers/CF2291A-EvoX-Fast-Astra-V83.cpp)|EvoX|Fast|Astra|[885.266](https://codeforces.com/contest/2291/submission/402189870)|
|[V84](solvers/CF2291A-Pro-Beam-Codex-V84.cpp)|Pro|Beam|Codex|[883.227](https://codeforces.com/contest/2291/submission/402190342)|
|[V84.1](solvers/CF2291A-Pro-Beam-Codex-V84.1.cpp)|Pro|Beam|Codex|—|
|[V84.2](solvers/CF2291A-Pro-Beam-Codex-V84.2.cpp)|Pro|Beam|Codex|—|
|[V85](solvers/CF2291A-EvoX-Light-Astra-V85.cpp)|EvoX|Light|Astra|[895.126](https://codeforces.com/contest/2291/submission/402191006)|
|[V86](solvers/CF2291A-EvoX-Full-Astra-V86.cpp)|EvoX|Full|Astra|[897.777](https://codeforces.com/contest/2291/submission/402191469)|
|[V87](solvers/CF2291A-EvoX-Pareto-Astra-V87.cpp)|EvoX|Pareto|Astra|—|
|[V88](solvers/CF2291A-EvoX-Fast-Astra-V88.cpp)|EvoX|Fast|Astra|[889.367](https://codeforces.com/contest/2291/submission/402192137)|
|[V89](solvers/CF2291A-EvoX-Pareto-Astra-V89.cpp)|EvoX|Pareto|Astra|[896.891](https://codeforces.com/contest/2291/submission/402193223)|
|[V90](solvers/CF2291A-EvoX-Light-Astra-V90.cpp)|EvoX|Light|Astra|[892.733](https://codeforces.com/contest/2291/submission/402192543)|
|[V91](solvers/CF2291A-Fusion-EvoX-Codex-V91.cpp)|Fusion|EvoX|Codex|[909.446](https://codeforces.com/contest/2291/submission/402195588)|
|[V92](solvers/CF2291A-EvoX-Fast-Astra-V92.cpp)|EvoX|Fast|Astra|[890.656](https://codeforces.com/contest/2291/submission/402193760)|
|[V93](solvers/CF2291A-Pro-Beam-Codex-V93.cpp)|Pro|Beam|Codex|[882.275](https://codeforces.com/contest/2291/submission/402205937)|
|[V94](solvers/CF2291A-EvoX-Full-Astra-V94.cpp)|EvoX|Full|Astra|[898.373](https://codeforces.com/contest/2291/submission/402194395)|
|[V95](solvers/CF2291A-EvoX-Light-Astra-V95.cpp)|EvoX|Light|Astra|[897.569](https://codeforces.com/contest/2291/submission/402194934)|
|[V96](solvers/CF2291A-EvoX-Fast-Astra-V96.cpp)|EvoX|Fast|Astra|[891.991](https://codeforces.com/contest/2291/submission/402196081)|
|[V97](solvers/CF2291A-EvoX-Light-Astra-V97.cpp)|EvoX|Light|Astra|[897.575](https://codeforces.com/contest/2291/submission/402196623)|
|[V98](solvers/CF2291A-EvoX-Pareto-Astra-V98.cpp)|EvoX|Pareto|Astra|[900.644](https://codeforces.com/contest/2291/submission/402197101)|
|[V99](solvers/CF2291A-Fusion-Density-Codex-V99.cpp)|Fusion|Density|Codex|—|
|[V100](solvers/CF2291A-EvoX-Fast-Astra-V100.cpp)|EvoX|Fast|Astra|[894.790](https://codeforces.com/contest/2291/submission/402197585)|
|[V101](solvers/CF2291A-EvoX-Light-Astra-V101.cpp)|EvoX|Light|Astra|[900.044](https://codeforces.com/contest/2291/submission/402198036)|
|[V102](solvers/CF2291A-EvoX-Compact-Astra-V102.cpp)|EvoX|Compact|Astra|[888.927](https://codeforces.com/contest/2291/submission/402198509)|
|[V103](solvers/CF2291A-EvoX-Pareto-Astra-V103.cpp)|EvoX|Pareto|Astra|[902.703](https://codeforces.com/contest/2291/submission/402206188)|
|[V104](solvers/CF2291A-Pro-Arc-Codex-V104.cpp)|Pro|Arc|Codex|[909.718](https://codeforces.com/contest/2291/submission/402199666)|
|[V105](solvers/CF2291A-EvoX-Fast-Astra-V105.cpp)|EvoX|Fast|Astra|[888.612](https://codeforces.com/contest/2291/submission/402198885)|
|[V106](solvers/CF2291A-EvoX-Light-Astra-V106.cpp)|EvoX|Light|Astra|[897.733](https://codeforces.com/contest/2291/submission/402199311)|
|[V107](solvers/CF2291A-EvoX-Weave-AstraB-V107.cpp)|EvoX|Weave|AstraB|[875.879](https://codeforces.com/contest/2291/submission/402206542)|
|[V108](solvers/CF2291A-KDA-RLARHorizon-AstraA-V108.cpp)|KDA|RLARHorizon|AstraA|[909.753](https://codeforces.com/contest/2291/submission/402206811)|
|[V109](solvers/CF2291A-KDA-RLARTwoPath-AstraD-V109.cpp)|KDA|RLARTwoPath|AstraD|[909.878](https://codeforces.com/contest/2291/submission/402207164)|
|[V110](solvers/CF2291A-EvoX-Free-AstraF-V110.cpp)|EvoX|Free|AstraF|[889.641](https://codeforces.com/contest/2291/submission/402207763)|
|[V111](solvers/CF2291A-EvoX-Ideal-AstraC-V111.cpp)|EvoX|Ideal|AstraC|[897.767](https://codeforces.com/contest/2291/submission/402207414)|
|[V112](solvers/CF2291A-EvoX-TripleGraph-AstraB-V112.cpp)|EvoX|TripleGraph|AstraB|[880.446](https://codeforces.com/contest/2291/submission/402208330)|
|[V113](solvers/CF2291A-Pro-Gamma-Codex-V113.cpp)|Pro|Gamma|Codex|[871.837](https://codeforces.com/contest/2291/submission/402213700)|
|[V114](solvers/CF2291A-EvoX-PrefixPool-AstraE-V114.cpp)|EvoX|PrefixPool|AstraE|[910.217](https://codeforces.com/contest/2291/submission/402208008)|
|[V115](solvers/CF2291A-Pro-Passage-Codex-V115.cpp)|Pro|Passage|Codex|[910.267](https://codeforces.com/contest/2291/submission/402213526)|
|[V116](solvers/CF2291A-KDA-RLARDisagree-AstraD-V116.cpp)|KDA|RLARDisagree|AstraD|[909.781](https://codeforces.com/contest/2291/submission/402209088)|
|[V117](solvers/CF2291A-EvoX-CutCycles-AstraC-V117.cpp)|EvoX|CutCycles|AstraC|[892.001](https://codeforces.com/contest/2291/submission/402208546)|
|[V118](solvers/CF2291A-EvoX-SlideCut-AstraF-V118.cpp)|EvoX|SlideCut|AstraF|[892.568](https://codeforces.com/contest/2291/submission/402209418)|
|[V119](solvers/CF2291A-EvoX-LatentChain-AstraE-V119.cpp)|EvoX|LatentChain|AstraE|[909.159](https://codeforces.com/contest/2291/submission/402208846)|
|[V120](solvers/CF2291A-EvoX-ActiveSet-AstraB-V120.cpp)|EvoX|ActiveSet|AstraB|[886.105](https://codeforces.com/contest/2291/submission/402209643)|
|[V121](solvers/CF2291A-KDA-RLARRejected-AstraD-V121.cpp)|KDA|RLARRejected|AstraD|[909.565](https://codeforces.com/contest/2291/submission/402210426)|
|[V122](solvers/CF2291A-Fusion-Recover-Codex-V122.cpp)|Fusion|Recover|Codex|[910.154](https://codeforces.com/contest/2291/submission/402218945)|
|[V123](solvers/CF2291A-EvoX-Transport-AstraC-V123.cpp)|EvoX|Transport|AstraC|[891.269](https://codeforces.com/contest/2291/submission/402210129)|
|[V124](solvers/CF2291A-EvoX-Partition-AstraE-V124.cpp)|EvoX|Partition|AstraE|[910.120](https://codeforces.com/contest/2291/submission/402209925)|
|[V125](solvers/CF2291A-Pro-FiveArc-GPT6Pro-V125.cpp)|Pro|FiveArc|GPT6Pro|[910.289](https://codeforces.com/contest/2291/submission/402210610)|
|[V126](solvers/CF2291A-EvoX-SplitHeat-AstraF-V126.cpp)|EvoX|SplitHeat|AstraF|[894.502](https://codeforces.com/contest/2291/submission/402210900)|
|[V127](solvers/CF2291A-KDA-RLARBranch-AstraA-V127.cpp)|KDA|RLARBranch|AstraA|[910.216](https://codeforces.com/contest/2291/submission/402211618)|
|[V128](solvers/CF2291A-EvoX-EndPoint-AstraB-V128.cpp)|EvoX|EndPoint|AstraB|[887.873](https://codeforces.com/contest/2291/submission/402211077)|
|[V129](solvers/CF2291A-EvoX-Closure-AstraC-V129.cpp)|EvoX|Closure|AstraC|[898.316](https://codeforces.com/contest/2291/submission/402211274)|
|[V130](solvers/CF2291A-Fusion-ArcRecover-Codex-V130.cpp)|Fusion|ArcRecover|Codex|[910.125](https://codeforces.com/contest/2291/submission/402218998)|
|[V131](solvers/CF2291A-EvoX-Counterfactual-AstraE-V131.cpp)|EvoX|Counterfactual|AstraE|[910.620](https://codeforces.com/contest/2291/submission/402211404)|
|[V131.1](solvers/CF2291A-Fusion-RescueGuard-Codex-V131.1.cpp)|Fusion|RescueGuard|Codex|—|
|[V131.2](solvers/CF2291A-Fusion-Deadline-Codex-V131.2.cpp)|Fusion|Deadline|Codex|[909.841](https://codeforces.com/contest/2291/submission/402219388)|
|[V132](solvers/CF2291A-Pro-Forest-GPT6Pro-V132.cpp)|Pro|Forest|GPT6Pro|[806.227](https://codeforces.com/contest/2291/submission/402212653)|
|[V133](solvers/CF2291A-Fusion-CostSeed-Codex-V133.cpp)|Fusion|CostSeed|Codex|[910.298](https://codeforces.com/contest/2291/submission/402211739)|
|[V134](solvers/CF2291A-EvoX-RotationDP-AstraF-V134.cpp)|EvoX|RotationDP|AstraF|[900.699](https://codeforces.com/contest/2291/submission/402212241)|
|[V135](solvers/CF2291A-EvoX-Interval-AstraB-V135.cpp)|EvoX|Interval|AstraB|[888.301](https://codeforces.com/contest/2291/submission/402212527)|
|[V136](solvers/CF2291A-Fusion-SeedJump-Codex-V136.cpp)|Fusion|SeedJump|Codex|[909.691](https://codeforces.com/contest/2291/submission/402212049)|
|[V137](solvers/CF2291A-EvoX-FlipGuard-AstraE-V137.cpp)|EvoX|FlipGuard|AstraE|[909.780](https://codeforces.com/contest/2291/submission/402211920)|
|[V138](solvers/CF2291A-EvoX-PairFlow-AstraC-V138.cpp)|EvoX|PairFlow|AstraC|[899.442](https://codeforces.com/contest/2291/submission/402212374)|
|[V139](solvers/CF2291A-EvoX-Braid-AstraE-V139.cpp)|EvoX|Braid|AstraE|[910.175](https://codeforces.com/contest/2291/submission/402212856)|
|[V140](solvers/CF2291A-Pro-TwoPort-GPT6Pro-V140.cpp)|Pro|TwoPort|GPT6Pro|[910.115](https://codeforces.com/contest/2291/submission/402213000)|
|[V141](solvers/CF2291A-Fusion-JointSeam-Codex-V141.cpp)|Fusion|JointSeam|Codex|[910.019](https://codeforces.com/contest/2291/submission/402213154)|
|[V142](solvers/CF2291A-Fusion-DirectWitness-Codex-V142.cpp)|Fusion|DirectWitness|Codex|[909.937](https://codeforces.com/contest/2291/submission/402213264)|
|[V143](solvers/CF2291A-EvoX-Prism-AstraC-V143.cpp)|EvoX|Prism|AstraC|[900.520](https://codeforces.com/contest/2291/submission/402213427)|
|[V144](solvers/CF2291A-Fusion-OrderCuts-Codex-V144.cpp)|Fusion|OrderCuts|Codex|[910.153](https://codeforces.com/contest/2291/submission/402213866)|
|[V145](solvers/CF2291A-EvoX-DualBound-AstraF-V145.cpp)|EvoX|DualBound|AstraF|[903.993](https://codeforces.com/contest/2291/submission/402213979)|
|[V146](solvers/CF2291A-Pro-UnionCP-Codex-V146.cpp)|Pro|UnionCP|Codex|[903.697](https://codeforces.com/contest/2291/submission/402214268)|
|[V147](solvers/CF2291A-EvoX-RecoveredCircuit-AstraB-V147.cpp)|EvoX|RecoveredCircuit|AstraB|[886.013](https://codeforces.com/contest/2291/submission/402214365)|
|[V148](solvers/CF2291A-EvoX-RecoveredBackbone-AstraB-V148.cpp)|EvoX|RecoveredBackbone|AstraB|[884.293](https://codeforces.com/contest/2291/submission/402214537)|
|[V149](solvers/CF2291A-Fusion-FeeCut-Codex-V149.cpp)|Fusion|FeeCut|Codex|[910.046](https://codeforces.com/contest/2291/submission/402214636)|
|[V150](solvers/CF2291A-EvoX-RecoveredChainPath-AstraE-V150.cpp)|EvoX|RecoveredChainPath|AstraE|[909.949](https://codeforces.com/contest/2291/submission/402214823)|
|[V151](solvers/CF2291A-EvoX-TwinLane-AstraE-V151.cpp)|EvoX|TwinLane|AstraE|[909.489](https://codeforces.com/contest/2291/submission/402214940)|
|[V152](solvers/CF2291A-EvoX-TripleDual-AstraC-V152.cpp)|EvoX|TripleDual|AstraC|[902.483](https://codeforces.com/contest/2291/submission/402216093)|
|[V153](solvers/CF2291A-EvoX-RecoveredDetour-AstraE-V153.cpp)|EvoX|RecoveredDetour|AstraE|[910.055](https://codeforces.com/contest/2291/submission/402216363)|
|[V154](solvers/CF2291A-EvoX-RankField-AstraE-V154.cpp)|EvoX|RankField|AstraE|[909.831](https://codeforces.com/contest/2291/submission/402216584)|
|[V155](solvers/CF2291A-EvoX-AlternatingBound-AstraF-V155.cpp)|EvoX|AlternatingBound|AstraF|[904.132](https://codeforces.com/contest/2291/submission/402216831)|
|[V156](solvers/CF2291A-EvoX-PathCover-AstraE-V156.cpp)|EvoX|PathCover|AstraE|[909.679](https://codeforces.com/contest/2291/submission/402217213)|
|[V157](solvers/CF2291A-KDA-FlamePressure-AstraC-V157.cpp)|KDA|FlamePressure|AstraC|[910.038](https://codeforces.com/contest/2291/submission/402241482)|
|[V158](solvers/CF2291A-KDA-RLARTileDP-AstraB-V158.cpp)|KDA|RLARTileDP|AstraB|[888.655](https://codeforces.com/contest/2291/submission/402241860)|
|[V159](solvers/CF2291A-KDA-RLARStrand-AstraA-V159.cpp)|KDA|RLARStrand|AstraA|[909.988](https://codeforces.com/contest/2291/submission/402242529)|
|[V160](solvers/CF2291A-KDA-FlameTwoDonors-AstraC-V160.cpp)|KDA|FlameTwoDonors|AstraC|[909.817](https://codeforces.com/contest/2291/submission/402243208)|
|[V161](solvers/CF2291A-KDA-RLARTripleTile-AstraB-V161.cpp)|KDA|RLARTripleTile|AstraB|[890.102](https://codeforces.com/contest/2291/submission/402243644)|
|[V162](solvers/CF2291A-EvoX-SegmentJump-AstraE-V162.cpp)|EvoX|SegmentJump|AstraE|[910.152](https://codeforces.com/contest/2291/submission/402244238)|
|[V163](solvers/CF2291A-EvoX-Envelope-AstraG-V163.cpp)|EvoX|Envelope|AstraG|[909.965](https://codeforces.com/contest/2291/submission/402244629)|
|[V164](solvers/CF2291A-KDA-FlameRotationWalk-AstraC-V164.cpp)|KDA|FlameRotationWalk|AstraC|[909.931](https://codeforces.com/contest/2291/submission/402245245)|
|[V165](solvers/CF2291A-EvoX-BiPartition-AstraE-V165.cpp)|EvoX|BiPartition|AstraE|[909.916](https://codeforces.com/contest/2291/submission/402246045)|
|[V166](solvers/CF2291A-KDA-FlameRepairValue-AstraC-V166.cpp)|KDA|FlameRepairValue|AstraC|[910.740](https://codeforces.com/contest/2291/submission/402246421)|
|[V166.1](solvers/CF2291A-Fusion-BudgetReserve-Codex-V166.1.cpp)|Fusion|BudgetReserve|Codex|—|
|[V166.2](solvers/CF2291A-Fusion-SharedBounds-Codex-V166.2.cpp)|Fusion|SharedBounds|Codex|—|
|[V166.3](solvers/CF2291A-Fusion-FanIn-Codex-V166.3.cpp)|Fusion|FanIn|Codex|[910.608](https://codeforces.com/contest/2291/submission/402281833)|
|[V167](solvers/CF2291A-EvoX-UnionBridge-AstraG-V167.cpp)|EvoX|UnionBridge|AstraG|[910.235](https://codeforces.com/contest/2291/submission/402247363)|
|[V168](solvers/CF2291A-KDA-FlameJointCuts-AstraC-V168.cpp)|KDA|FlameJointCuts|AstraC|[910.101](https://codeforces.com/contest/2291/submission/402248123)|
|[V169](solvers/CF2291A-EvoX-TwinBridge-AstraE-V169.cpp)|EvoX|TwinBridge|AstraE|[909.912](https://codeforces.com/contest/2291/submission/402248524)|
|[V170](solvers/CF2291A-KDA-RLARFourBlock-AstraB-V170.cpp)|KDA|RLARFourBlock|AstraB|[888.602](https://codeforces.com/contest/2291/submission/402249278)|
|[V171](solvers/CF2291A-EvoX-WeavePool-AstraG-V171.cpp)|EvoX|WeavePool|AstraG|[909.864](https://codeforces.com/contest/2291/submission/402249486)|
|[V172](solvers/CF2291A-KDA-FlamePeakInherit-AstraC-V172.cpp)|KDA|FlamePeakInherit|AstraC|[909.787](https://codeforces.com/contest/2291/submission/402250242)|
|[V173](solvers/CF2291A-KDA-RLARStrips-AstraD-V173.cpp)|KDA|RLARStrips|AstraD|[909.546](https://codeforces.com/contest/2291/submission/402250414)|
|[V174](solvers/CF2291A-KDA-FlameDeferredRepair-AstraC-V174.cpp)|KDA|FlameDeferredRepair|AstraC|[910.416](https://codeforces.com/contest/2291/submission/402251176)|
|[V175](solvers/CF2291A-EvoX-RepairTransfer-AstraE-V175.cpp)|EvoX|RepairTransfer|AstraE|[909.983](https://codeforces.com/contest/2291/submission/402251409)|
|[V176](solvers/CF2291A-EvoX-ChunkSupport-AstraG-V176.cpp)|EvoX|ChunkSupport|AstraG|[910.103](https://codeforces.com/contest/2291/submission/402252243)|
|[V177](solvers/CF2291A-KDA-FlameRejectionMap-AstraC-V177.cpp)|KDA|FlameRejectionMap|AstraC|[910.315](https://codeforces.com/contest/2291/submission/402252514)|
|[V178](solvers/CF2291A-EvoX-IntervalPricing-AstraE-V178.cpp)|EvoX|IntervalPricing|AstraE|[909.606](https://codeforces.com/contest/2291/submission/402253419)|
|[V179](solvers/CF2291A-KDA-RLARDistinctSlots-AstraA-V179.cpp)|KDA|RLARDistinctSlots|AstraA|[909.848](https://codeforces.com/contest/2291/submission/402253739)|
|[V180](solvers/CF2291A-KDA-FlameEarlyFuse-AstraC-V180.cpp)|KDA|FlameEarlyFuse|AstraC|[910.531](https://codeforces.com/contest/2291/submission/402254751)|
|[V181](solvers/CF2291A-EvoX-ProbeGlue-AstraG-V181.cpp)|EvoX|ProbeGlue|AstraG|[910.363](https://codeforces.com/contest/2291/submission/402255006)|
|[V182](solvers/CF2291A-EvoX-ProbePath-AstraE-V182.cpp)|EvoX|ProbePath|AstraE|[909.628](https://codeforces.com/contest/2291/submission/402256308)|
|[V183](solvers/CF2291A-KDA-FlameLinkCondition-AstraC-V183.cpp)|KDA|FlameLinkCondition|AstraC|[910.137](https://codeforces.com/contest/2291/submission/402257476)|
|[V184](solvers/CF2291A-EvoX-ProbeRepair-AstraE-V184.cpp)|EvoX|ProbeRepair|AstraE|[909.403](https://codeforces.com/contest/2291/submission/402257632)|
|[V185](solvers/CF2291A-EvoX-AdaptiveTiles-AstraG-V185.cpp)|EvoX|AdaptiveTiles|AstraG|[909.556](https://codeforces.com/contest/2291/submission/402256078)|
|[V186](solvers/CF2291A-KDA-FlameSelectiveKeep-AstraC-V186.cpp)|KDA|FlameSelectiveKeep|AstraC|[909.842](https://codeforces.com/contest/2291/submission/402258902)|
|[V187](solvers/CF2291A-EvoX-ProbeChain-AstraG-V187.cpp)|EvoX|ProbeChain|AstraG|[910.198](https://codeforces.com/contest/2291/submission/402260297)|
|[V188](solvers/CF2291A-EvoX-ProbeRendezvous-AstraE-V188.cpp)|EvoX|ProbeRendezvous|AstraE|[909.533](https://codeforces.com/contest/2291/submission/402262153)|
|[V189](solvers/CF2291A-EvoX-PilotMerge-AstraE-V189.cpp)|EvoX|PilotMerge|AstraE|[909.176](https://codeforces.com/contest/2291/submission/402258726)|
|[V190](solvers/CF2291A-EvoX-ProbeSeams-AstraG-V190.cpp)|EvoX|ProbeSeams|AstraG|[909.587](https://codeforces.com/contest/2291/submission/402264274)|
|[V191](solvers/CF2291A-EvoX-AnchorGrid-AstraG-V191.cpp)|EvoX|AnchorGrid|AstraG|[910.027](https://codeforces.com/contest/2291/submission/402260050)|
|[V192](solvers/CF2291A-EvoX-ProbeCutoff-AstraE-V192.cpp)|EvoX|ProbeCutoff|AstraE|[910.086](https://codeforces.com/contest/2291/submission/402278658)|
|[V193](solvers/CF2291A-EvoX-BraidGate-AstraE-V193.cpp)|EvoX|BraidGate|AstraE|[909.885](https://codeforces.com/contest/2291/submission/402262032)|
|[V194](solvers/CF2291A-EvoX-ProbeClosure-AstraG-V194.cpp)|EvoX|ProbeClosure|AstraG|[909.803](https://codeforces.com/contest/2291/submission/402280028)|
|[V195](solvers/CF2291A-EvoX-BlockPool-AstraG-V195.cpp)|EvoX|BlockPool|AstraG|[909.382](https://codeforces.com/contest/2291/submission/402263542)|
|[V196](solvers/CF2291A-EvoX-TripleBraid-AstraE-V196.cpp)|EvoX|TripleBraid|AstraE|[909.333](https://codeforces.com/contest/2291/submission/402271093)|
|[V197](solvers/CF2291A-EvoX-BorrowBlock-AstraG-V197.cpp)|EvoX|BorrowBlock|AstraG|[909.578](https://codeforces.com/contest/2291/submission/402277993)|
|[V198](solvers/CF2291A-EvoX-ProbeTournament-AstraE-V198.cpp)|EvoX|ProbeTournament|AstraE|[910.586](https://codeforces.com/contest/2291/submission/402279426)|
|[V199](solvers/CF2291A-EvoX-UnionLabels-AstraG-V199.cpp)|EvoX|UnionLabels|AstraG|[909.939](https://codeforces.com/contest/2291/submission/402280955)|
|[V200](solvers/CF2291A-Offline-AffineQuay-Codex-V200.cpp)|Offline|AffineQuay|Codex|—|
|[V200.1](solvers/CF2291A-Offline-AffineCalendar-Codex-V200.1.cpp)|Offline|AffineCalendar|Codex|—|
|[V201](solvers/CF2291A-Offline-MovingQuay-Codex-V201.cpp)|Offline|MovingQuay|Codex|—|
|[V201.1](solvers/CF2291A-Offline-MovingCalendar-Codex-V201.1.cpp)|Offline|MovingCalendar|Codex|—|
|[V202](solvers/CF2291A-Offline-MovingQuay-Codex-V202.cpp)|Offline|MovingQuay|Codex|—|
|[V202.1](solvers/CF2291A-Offline-MovingCalendar-Codex-V202.1.cpp)|Offline|MovingCalendar|Codex|—|
|[V203](solvers/CF2291A-Offline-RankQuay-Codex-V203.cpp)|Offline|RankQuay|Codex|—|
|[V203.1](solvers/CF2291A-Offline-RankCalendar-Codex-V203.1.cpp)|Offline|RankCalendar|Codex|—|
|[V204](solvers/CF2291A-Offline-ThresholdQuay-Codex-V204.cpp)|Offline|ThresholdQuay|Codex|—|
|[V205](solvers/CF2291A-Offline-TwinQuay-Codex-V205.cpp)|Offline|TwinQuay|Codex|—|
|[V206](solvers/CF2291A-Offline-LatticeQuay-Codex-V206.cpp)|Offline|LatticeQuay|Codex|—|
|[V207](solvers/CF2291A-Offline-HallQuay-Codex-V207.cpp)|Offline|HallQuay|Codex|—|
|[V208](solvers/CF2291A-Offline-PortCurrent-Codex-V208.cpp)|Offline|PortCurrent|Codex|—|
|[V209](solvers/CF2291A-Offline-PrefixCurrent-Codex-V209.cpp)|Offline|PrefixCurrent|Codex|—|
|[V210](solvers/CF2291A-Offline-CalendarCurrent-Codex-V210.cpp)|Offline|CalendarCurrent|Codex|—|
|[V211](solvers/CF2291A-Offline-FactorCurrent-Codex-V211.cpp)|Offline|FactorCurrent|Codex|—|
|[V213](solvers/CF2291A-Offline-RefitCurrent-Codex-V213.cpp)|Offline|RefitCurrent|Codex|—|
|[V213.1](solvers/CF2291A-Offline-RefitClock-Codex-V213.1.cpp)|Offline|RefitClock|Codex|—|
|[V214](solvers/CF2291A-Offline-LinkCurrent-Codex-V214.cpp)|Offline|LinkCurrent|Codex|—|
|[V215](solvers/CF2291A-Offline-LatchCurrent-Codex-V215.cpp)|Offline|LatchCurrent|Codex|—|

## 四路研究 · V23 至 V61

|版本与源码|框架|场景|实现者|CF 初测|
|---|---|---|---|---:|
|[V23](solvers/CF2291A-Relay-BlankA2-Astra-V23.cpp)|Relay|BlankA2|Astra|[890.271](https://codeforces.com/contest/2291/submission/402046776)|
|[V24](solvers/CF2291A-EvoX-BlankB2-Astra-V24.cpp)|EvoX|BlankB2|Astra|[883.181](https://codeforces.com/contest/2291/submission/402077427)|
|[V25](solvers/CF2291A-Relay-SeedA1-Astra-V25.cpp)|Relay|SeedA1|Astra|[898.428](https://codeforces.com/contest/2291/submission/402046804)|
|[V25.1](solvers/CF2291A-Relay-SeedA1-Astra-V25.1.cpp)|Relay|SeedA1|Astra|[904.682](https://codeforces.com/contest/2291/submission/402047248)|
|[V26](solvers/CF2291A-EvoX-SeedB1-Astra-V26.cpp)|EvoX|SeedB1|Astra|[905.577](https://codeforces.com/contest/2291/submission/402047265)|
|[V26.1](solvers/CF2291A-EvoX-SeedB1-Astra-V26.1.cpp)|EvoX|SeedB1|Astra|[907.274](https://codeforces.com/contest/2291/submission/402048471)|
|[V27](solvers/CF2291A-Relay-BlankA2-Astra-V27.cpp)|Relay|BlankA2|Astra|[898.815](https://codeforces.com/contest/2291/submission/402079202)|
|[V28](solvers/CF2291A-EvoX-BlankB2-Astra-V28.cpp)|EvoX|BlankB2|Astra|[896.904](https://codeforces.com/contest/2291/submission/402047673)|
|[V29](solvers/CF2291A-Fusion-FourWay-Astra-V29.cpp)|Fusion|FourWay|Astra|[910.288](https://codeforces.com/contest/2291/submission/402047690)|
|[V29.1](solvers/CF2291A-Direct-Geometry-Codex-V29.1.cpp)|Direct|Geometry|Codex|[910.003](https://codeforces.com/contest/2291/submission/402080287)|
|[V29.2](solvers/CF2291A-Direct-Budget-Codex-V29.2.cpp)|Direct|Budget|Codex|[909.304](https://codeforces.com/contest/2291/submission/402081231)|
|[V29.3](solvers/CF2291A-Direct-Budget-Codex-V29.3.cpp)|Direct|Budget|Codex|[910.001](https://codeforces.com/contest/2291/submission/402082107)|
|[V29.4](solvers/CF2291A-Direct-Budget-Codex-V29.4.cpp)|Direct|Budget|Codex|[909.641](https://codeforces.com/contest/2291/submission/402051021)|
|[V30](solvers/CF2291A-Direct-Chains-Astra-V30.cpp)|Direct|Chains|Astra|[909.812](https://codeforces.com/contest/2291/submission/402048088)|
|[V30.1](solvers/CF2291A-Direct-Chains-Astra-V30.1.cpp)|Direct|Chains|Astra|[909.770](https://codeforces.com/contest/2291/submission/402048478)|
|[V31](solvers/CF2291A-Direct-Chains-Astra-V31.cpp)|Direct|Chains|Astra|[909.994](https://codeforces.com/contest/2291/submission/402048099)|
|[V32](solvers/CF2291A-EvoX-Relay29-Astra-V32.cpp)|EvoX|Relay29|Astra|[909.864](https://codeforces.com/contest/2291/submission/402048823)|
|[V32.1](solvers/CF2291A-EvoX-Relay29-Astra-V32.1.cpp)|EvoX|Relay29|Astra|[909.975](https://codeforces.com/contest/2291/submission/402079385)|
|[V32.2](solvers/CF2291A-EvoX-Relay29-Astra-V32.2.cpp)|EvoX|Relay29|Astra|[910.280](https://codeforces.com/contest/2291/submission/402049222)|
|[V33](solvers/CF2291A-Direct-Pair-Codex-V33.cpp)|Direct|Pair|Codex|[910.260](https://codeforces.com/contest/2291/submission/402048831)|
|[V33.1](solvers/CF2291A-EvoX-Relay33-Astra-V33.1.cpp)|EvoX|Relay33|Astra|[909.392](https://codeforces.com/contest/2291/submission/402080333)|
|[V33.2](solvers/CF2291A-Fusion-EvoXBudget-Codex-V33.2.cpp)|Fusion|EvoXBudget|Codex|[910.010](https://codeforces.com/contest/2291/submission/402049610)|
|[V33.3](solvers/CF2291A-Direct-Budget-Codex-V33.3.cpp)|Direct|Budget|Codex|[909.617](https://codeforces.com/contest/2291/submission/402082141)|
|[V33.4](solvers/CF2291A-Direct-Budget-Codex-V33.4.cpp)|Direct|Budget|Codex|[909.807](https://codeforces.com/contest/2291/submission/402083018)|
|[V34](solvers/CF2291A-Direct-Pair-Codex-V34.cpp)|Direct|Pair|Codex|[909.748](https://codeforces.com/contest/2291/submission/402049232)|
|[V35](solvers/CF2291A-Direct-Arc-Codex-V35.cpp)|Direct|Arc|Codex|[910.237](https://codeforces.com/contest/2291/submission/402081261)|
|[V35.1](solvers/CF2291A-Direct-Arc-Codex-V35.1.cpp)|Direct|Arc|Codex|[909.886](https://codeforces.com/contest/2291/submission/402049596)|
|[V36](solvers/CF2291A-Direct-Prefix-Codex-V36.cpp)|Direct|Prefix|Codex|[909.765](https://codeforces.com/contest/2291/submission/402082986)|
|[V36.1](solvers/CF2291A-Direct-Prefix-Codex-V36.1.cpp)|Direct|Prefix|Codex|[909.749](https://codeforces.com/contest/2291/submission/402083943)|
|[V37](solvers/CF2291A-Direct-Budget-Codex-V37.cpp)|Direct|Budget|Codex|[910.083](https://codeforces.com/contest/2291/submission/402049966)|
|[V37.1](solvers/CF2291A-Direct-Prune-Codex-V37.1.cpp)|Direct|Prune|Codex|[909.762](https://codeforces.com/contest/2291/submission/402077468)|
|[V38](solvers/CF2291A-Fusion-Prefix-Codex-V38.cpp)|Fusion|Prefix|Codex|[910.151](https://codeforces.com/contest/2291/submission/402049960)|
|[V39](solvers/CF2291A-Direct-Arc-Codex-V39.cpp)|Direct|Arc|Codex|[909.680](https://codeforces.com/contest/2291/submission/402050462)|
|[V40](solvers/CF2291A-EvoX-Relay33-Astra-V40.cpp)|EvoX|Relay33|Astra|[908.556](https://codeforces.com/contest/2291/submission/402050314)|
|[V41](solvers/CF2291A-Direct-Prefix-Codex-V41.cpp)|Direct|Prefix|Codex|[909.703](https://codeforces.com/contest/2291/submission/402078372)|
|[V42](solvers/CF2291A-Fusion-Prefix-Codex-V42.cpp)|Fusion|Prefix|Codex|[910.053](https://codeforces.com/contest/2291/submission/402050891)|
|[V43](solvers/CF2291A-Direct-Price-Codex-V43.cpp)|Direct|Price|Codex|[909.244](https://codeforces.com/contest/2291/submission/402051181)|
|[V44](solvers/CF2291A-Fusion-KDA-Codex-V44.cpp)|Fusion|KDA|Codex|[910.242](https://codeforces.com/contest/2291/submission/402051288)|
|[V44.1](solvers/CF2291A-Fusion-KDA-Codex-V44.1.cpp)|Fusion|KDA|Codex|[909.530](https://codeforces.com/contest/2291/submission/402083976)|
|[V44.2](solvers/CF2291A-EvoX-Relay44-Astra-V44.2.cpp)|EvoX|Relay44|Astra|[910.192](https://codeforces.com/contest/2291/submission/402085742)|
|[V44.3](solvers/CF2291A-EvoX-Relay55-Astra-V44.3.cpp)|EvoX|Relay55|Astra|[910.301](https://codeforces.com/contest/2291/submission/402052595)|
|[V44.3-O3Only](solvers/CF2291A-Direct-EvoXFlags-Codex-V44.3-O3Only.cpp)|Direct|EvoXFlags|Codex|[909.626](https://codeforces.com/contest/2291/submission/402086850)|
|[V44.3-O2](solvers/CF2291A-Direct-EvoXFlags-Codex-V44.3-O2.cpp)|Direct|EvoXFlags|Codex|[909.137](https://codeforces.com/contest/2291/submission/402078271)|
|[V45](solvers/CF2291A-EvoX-Relay43-Astra-V45.cpp)|EvoX|Relay43|Astra|[909.509](https://codeforces.com/contest/2291/submission/402051427)|
|[V46](solvers/CF2291A-KDA-FlameChase-AstraA2-V46.cpp)|KDA|FlameChase|AstraA2|[910.098](https://codeforces.com/contest/2291/submission/402051640)|
|[V47](solvers/CF2291A-Fusion-KDA-Codex-V47.cpp)|Fusion|KDA|Codex|[909.723](https://codeforces.com/contest/2291/submission/402051707)|
|[V48](solvers/CF2291A-Direct-Order-Codex-V48.cpp)|Direct|Order|Codex|[909.576](https://codeforces.com/contest/2291/submission/402051887)|
|[V49](solvers/CF2291A-EvoX-Relay44-Astra-V49.cpp)|EvoX|Relay44|Astra|[909.927](https://codeforces.com/contest/2291/submission/402052012)|
|[V50](solvers/CF2291A-EvoX-Relay44-Astra-V50.cpp)|EvoX|Relay44|Astra|[909.212](https://codeforces.com/contest/2291/submission/402052215)|
|[V51](solvers/CF2291A-Direct-Order-Codex-V51.cpp)|Direct|Order|Codex|[909.414](https://codeforces.com/contest/2291/submission/402084846)|
|[V52](solvers/CF2291A-Direct-Order-Codex-V52.cpp)|Direct|Order|Codex|[909.884](https://codeforces.com/contest/2291/submission/402052321)|
|[V53](solvers/CF2291A-KDA-FlameChase-AstraA1-V53.cpp)|KDA|FlameChase|AstraA1|[910.246](https://codeforces.com/contest/2291/submission/402052503)|
|[V53.1](solvers/CF2291A-Direct-Order-Codex-V53.1.cpp)|Direct|Order|Codex|[909.817](https://codeforces.com/contest/2291/submission/402085778)|
|[V54](solvers/CF2291A-Fusion-DualArm-Codex-V54.cpp)|Fusion|DualArm|Codex|[909.705](https://codeforces.com/contest/2291/submission/402052894)|
|[V54.1](solvers/CF2291A-Fusion-DualArm-Codex-V54.1.cpp)|Fusion|DualArm|Codex|[910.144](https://codeforces.com/contest/2291/submission/402054423)|
|[V54.2](solvers/CF2291A-KDA-FlameChase-AstraA1-V54.2.cpp)|KDA|FlameChase|AstraA1|[909.792](https://codeforces.com/contest/2291/submission/402054072)|
|[V54.3](solvers/CF2291A-KDA-FlameChase-AstraA1-V54.3.cpp)|KDA|FlameChase|AstraA1|[909.532](https://codeforces.com/contest/2291/submission/402054301)|
|[V55](solvers/CF2291A-EvoX-Relay55-Astra-V55.cpp)|EvoX|Relay55|Astra|[908.954](https://codeforces.com/contest/2291/submission/402052791)|
|[V56](solvers/CF2291A-Fusion-KDA-Codex-V56.cpp)|Fusion|KDA|Codex|[909.820](https://codeforces.com/contest/2291/submission/402053076)|
|[V57](solvers/CF2291A-EvoX-Relay55-Astra-V57.cpp)|EvoX|Relay55|Astra|[910.129](https://codeforces.com/contest/2291/submission/402053188)|
|[V58](solvers/CF2291A-KDA-FlameChase-AstraA2-V58.cpp)|KDA|FlameChase|AstraA2|[909.878](https://codeforces.com/contest/2291/submission/402053348)|
|[V59](solvers/CF2291A-Fusion-KDA-Codex-V59.cpp)|Fusion|KDA|Codex|[909.858](https://codeforces.com/contest/2291/submission/402053447)|
|[V59.1](solvers/CF2291A-Fusion-KDA-Codex-V59.1.cpp)|Fusion|KDA|Codex|[909.647](https://codeforces.com/contest/2291/submission/402053754)|
|[V60](solvers/CF2291A-EvoX-Relay58-Astra-V60.cpp)|EvoX|Relay58|Astra|[909.508](https://codeforces.com/contest/2291/submission/402053646)|
|[V61](solvers/CF2291A-EvoX-Relay61-Astra-V61.cpp)|EvoX|Relay61|Astra|[910.057](https://codeforces.com/contest/2291/submission/402053940)|

## 早期版本 · V1 至 V22

|版本与源码|框架|场景|实现者|CF 初测|
|---|---|---|---|---:|
|[V1](solvers/CF2291A-Legacy-Start-Unknown-V1.cpp)|Legacy|Start|Unknown|—|
|[V2](solvers/CF2291A-Legacy-Start-Unknown-V2.cpp)|Legacy|Start|Unknown|—|
|[V3](solvers/CF2291A-Legacy-Start-Unknown-V3.cpp)|Legacy|Start|Unknown|—|
|[V4](solvers/CF2291A-Legacy-Start-Unknown-V4.cpp)|Legacy|Start|Unknown|—|
|[V4.1](solvers/CF2291A-Legacy-Start-Unknown-V4.1.cpp)|Legacy|Start|Unknown|—|
|[V5](solvers/CF2291A-Legacy-Start-Unknown-V5.cpp)|Legacy|Start|Unknown|[900.868](https://codeforces.com/contest/2291/submission/401907685)|
|[V5.1](solvers/CF2291A-Legacy-Start-Unknown-V5.1.cpp)|Legacy|Start|Unknown|[900.245](https://codeforces.com/contest/2291/submission/401917634)|
|[V6](solvers/CF2291A-Legacy-Start-Unknown-V6.cpp)|Legacy|Start|Unknown|[899.206](https://codeforces.com/contest/2291/submission/401909678)|
|[V7](solvers/CF2291A-Direct-Budget-Astra-V7.cpp)|Direct|Budget|Astra|—|
|[V7.1](solvers/CF2291A-Direct-Budget-Astra-V7.1.cpp)|Direct|Budget|Astra|[901.013](https://codeforces.com/contest/2291/submission/401923165)|
|[V8](solvers/CF2291A-Relay-Search-Astra-V8.cpp)|Relay|Search|Astra|—|
|[V8.1](solvers/CF2291A-Relay-Search-Astra-V8.1.cpp)|Relay|Search|Astra|[903.304](https://codeforces.com/contest/2291/submission/401958565)|
|[V8.2](solvers/CF2291A-Relay-Search-Astra-V8.2.cpp)|Relay|Search|Astra|—|
|[V8.3](solvers/CF2291A-Relay-Search-Astra-V8.3.cpp)|Relay|Search|Astra|[903.267](https://codeforces.com/contest/2291/submission/401925644)|
|[V9](solvers/CF2291A-Relay-Search-Astra-V9.cpp)|Relay|Search|Astra|—|
|[V9.1](solvers/CF2291A-Relay-Search-Astra-V9.1.cpp)|Relay|Search|Astra|[907.002](https://codeforces.com/contest/2291/submission/401927045)|
|[V10](solvers/CF2291A-Relay-Search-Astra-V10.cpp)|Relay|Search|Astra|—|
|[V10.1](solvers/CF2291A-Relay-Search-Astra-V10.1.cpp)|Relay|Search|Astra|[908.591](https://codeforces.com/contest/2291/submission/401927890)|
|[V11](solvers/CF2291A-Relay-Search-Astra-V11.cpp)|Relay|Search|Astra|—|
|[V11.1](solvers/CF2291A-Relay-Search-Astra-V11.1.cpp)|Relay|Search|Astra|[908.973](https://codeforces.com/contest/2291/submission/401929247)|
|[V12](solvers/CF2291A-Relay-Search-Astra-V12.cpp)|Relay|Search|Astra|—|
|[V12.1](solvers/CF2291A-Relay-Search-Astra-V12.1.cpp)|Relay|Search|Astra|[908.512](https://codeforces.com/contest/2291/submission/401958836)|
|[V12.2](solvers/CF2291A-Relay-Search-Astra-V12.2.cpp)|Relay|Search|Astra|—|
|[V12.3](solvers/CF2291A-Relay-Search-Astra-V12.3.cpp)|Relay|Search|Astra|[909.044](https://codeforces.com/contest/2291/submission/401930647)|
|[V13](solvers/CF2291A-Relay-Search-Astra-V13.cpp)|Relay|Search|Astra|—|
|[V13.1](solvers/CF2291A-Relay-Search-Astra-V13.1.cpp)|Relay|Search|Astra|[908.507](https://codeforces.com/contest/2291/submission/401931857)|
|[V14](solvers/CF2291A-Relay-Search-Astra-V14.cpp)|Relay|Search|Astra|—|
|[V14.1](solvers/CF2291A-Relay-Search-Astra-V14.1.cpp)|Relay|Search|Astra|[908.732](https://codeforces.com/contest/2291/submission/401932856)|
|[V15](solvers/CF2291A-Relay-Search-Astra-V15.cpp)|Relay|Search|Astra|—|
|[V15.1](solvers/CF2291A-Relay-Search-Astra-V15.1.cpp)|Relay|Search|Astra|[909.295](https://codeforces.com/contest/2291/submission/401934170)|
|[V16](solvers/CF2291A-Relay-Search-Astra-V16.cpp)|Relay|Search|Astra|—|
|[V16.1](solvers/CF2291A-Relay-Search-Astra-V16.1.cpp)|Relay|Search|Astra|[908.898](https://codeforces.com/contest/2291/submission/401934831)|
|[V17](solvers/CF2291A-Relay-Search-Astra-V17.cpp)|Relay|Search|Astra|—|
|[V17.1](solvers/CF2291A-Relay-Search-Astra-V17.1.cpp)|Relay|Search|Astra|[909.618](https://codeforces.com/contest/2291/submission/401936172)|
|[V18](solvers/CF2291A-Relay-Search-Astra-V18.cpp)|Relay|Search|Astra|—|
|[V18.1](solvers/CF2291A-Relay-Search-Astra-V18.1.cpp)|Relay|Search|Astra|[909.065](https://codeforces.com/contest/2291/submission/401959671)|
|[V19](solvers/CF2291A-Fusion-Withdrawn-Astra-V19.cpp)|Fusion|Withdrawn|Astra|—|
|[V19.1](solvers/CF2291A-Fusion-Withdrawn-Astra-V19.1.cpp)|Fusion|Withdrawn|Astra|—|
|[V19.2](solvers/CF2291A-Fusion-Slots-Astra-V19.2.cpp)|Fusion|Slots|Astra|—|
|[V19.3](solvers/CF2291A-Fusion-Slots-Astra-V19.3.cpp)|Fusion|Slots|Astra|[909.750](https://codeforces.com/contest/2291/submission/401959929)|
|[V20](solvers/CF2291A-Fusion-Withdrawn-Astra-V20.cpp)|Fusion|Withdrawn|Astra|—|
|[V20.1](solvers/CF2291A-Fusion-Withdrawn-Astra-V20.1.cpp)|Fusion|Withdrawn|Astra|—|
|[V20.2](solvers/CF2291A-Fusion-Slots-Astra-V20.2.cpp)|Fusion|Slots|Astra|—|
|[V20.3](solvers/CF2291A-Fusion-Slots-Astra-V20.3.cpp)|Fusion|Slots|Astra|[909.386](https://codeforces.com/contest/2291/submission/401960887)|
|[V21](solvers/CF2291A-Fusion-Slots-Astra-V21.cpp)|Fusion|Slots|Astra|—|
|[V21.1](solvers/CF2291A-Fusion-Slots-Astra-V21.1.cpp)|Fusion|Slots|Astra|[910.175](https://codeforces.com/contest/2291/submission/401938423)|
|[V21-Perf20](solvers/CF2291A-Direct-Perf-Codex-V21-Perf20.cpp)|Direct|Perf|Codex|[909.636](https://codeforces.com/contest/2291/submission/401979229)|
|[V21-PerfCore](solvers/CF2291A-Direct-Perf-Codex-V21-PerfCore.cpp)|Direct|Perf|Codex|[910.085](https://codeforces.com/contest/2291/submission/401981566)|
|[V21-PerfCost](solvers/CF2291A-Direct-Perf-Codex-V21-PerfCost.cpp)|Direct|Perf|Codex|[910.062](https://codeforces.com/contest/2291/submission/402084815)|
|[V21-PerfCPU](solvers/CF2291A-Direct-Perf-Codex-V21-PerfCPU.cpp)|Direct|Perf|Codex|[909.539](https://codeforces.com/contest/2291/submission/401981987)|
|[V21-PerfISA](solvers/CF2291A-Direct-Perf-Codex-V21-PerfISA.cpp)|Direct|Perf|Codex|[910.107](https://codeforces.com/contest/2291/submission/401979958)|
|[V21-PerfRS](solvers/CF2291A-Direct-Perf-Codex-V21-PerfRS.rs)|Direct|Perf|Codex|[900.565](https://codeforces.com/contest/2291/submission/401980582)|
|[V21-PerfTune](solvers/CF2291A-Direct-Perf-Codex-V21-PerfTune.cpp)|Direct|Perf|Codex|[909.752](https://codeforces.com/contest/2291/submission/401980983)|
|[V22](solvers/CF2291A-Direct-ProReview-Codex-V22.cpp)|Direct|ProReview|Codex|—|
|[V22.1](solvers/CF2291A-Direct-ProReview-Codex-V22.1.cpp)|Direct|ProReview|Codex|[910.191](https://codeforces.com/contest/2291/submission/401982984) / [909.695](https://codeforces.com/contest/2291/submission/401983746)|
