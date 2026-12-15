# R16 · 程序、来源和可复核结果

点击场景打开对应完整源码，点击分数查看 CF 回执，点击检查数查看本地记录。每一份源码的 SHA-256 见[冻结表](versions.csv)或[比赛回执](online.csv)。

原生 EvoX 的父代为实际选择记录，整版重写也保留父代。融合和网页项列出主要来源。Recovered 表示模型已生成完整求解器，超出传输门槛后由主控只调整缩进、复核并单独提交。A、D 为官方 RLAR，B、C、E、F 为原生 EvoX。不带外部父代的首代称为白纸。

检查列是程序合法输出的次数，包括样例、穷举小例、极紧费用压力和独立复评，不含留出复评。压力失败单独按 24 个紧预算样本计算。合法不代表最优，压力失败比例不代表终测归零概率。

|版本|来源与执行者|场景与源码|父代或参考|生成方式|CF 初测|合法检查|压力失败|
|---|---|---|---|---|---:|---:|---:|
|V93|Pro · Codex|[Beam](../../solvers/CF2291A-Pro-Beam-Codex-V93.cpp)|—|前轮补交|[882.275](https://codeforces.com/contest/2291/submission/402205937)|[18/29](check93.csv)|11|
|V103|EvoX · Astra|[Pareto](../../solvers/CF2291A-EvoX-Pareto-Astra-V103.cpp)|—|前轮补交|[902.703](https://codeforces.com/contest/2291/submission/402206188)|[27/29](check103.csv)|2|
|V107|EvoX · AstraB|[Weave](../../solvers/CF2291A-EvoX-Weave-AstraB-V107.cpp)|白纸|完整重写|[875.879](https://codeforces.com/contest/2291/submission/402206542)|[25/33](check107.csv)|8|
|V108|KDA · AstraA|[RLARHorizon](../../solvers/CF2291A-KDA-RLARHorizon-AstraA-V108.cpp)|强基线|RLAR|[909.753](https://codeforces.com/contest/2291/submission/402206811)|[33/33](check108.csv)|0|
|V109|KDA · AstraD|[RLARTwoPath](../../solvers/CF2291A-KDA-RLARTwoPath-AstraD-V109.cpp)|强基线|RLAR|[909.878](https://codeforces.com/contest/2291/submission/402207164)|[33/33](check109.csv)|0|
|V110|EvoX · AstraF|[Free](../../solvers/CF2291A-EvoX-Free-AstraF-V110.cpp)|白纸|完整重写|[889.641](https://codeforces.com/contest/2291/submission/402207763)|[30/33](check110.csv)|3|
|V111|EvoX · AstraC|[Ideal](../../solvers/CF2291A-EvoX-Ideal-AstraC-V111.cpp)|白纸|完整重写|[897.767](https://codeforces.com/contest/2291/submission/402207414)|[29/33](check111.csv)|4|
|V112|EvoX · AstraB|[TripleGraph](../../solvers/CF2291A-EvoX-TripleGraph-AstraB-V112.cpp)|V107|完整重写|[880.446](https://codeforces.com/contest/2291/submission/402208330)|[29/33](check112.csv)|4|
|V113|Pro · Codex|[Gamma](../../solvers/CF2291A-Pro-Gamma-Codex-V113.cpp)|V93|主控实施|[871.837](https://codeforces.com/contest/2291/submission/402213700)|[22/33](check113.csv)|11|
|V114|EvoX · AstraE|[PrefixPool](../../solvers/CF2291A-EvoX-PrefixPool-AstraE-V114.cpp)|V29|完整重写|[910.217](https://codeforces.com/contest/2291/submission/402208008)|[29/33](check114.csv)|4|
|V115|Pro · Codex|[Passage](../../solvers/CF2291A-Pro-Passage-Codex-V115.cpp)|V44.3|主控实施|[910.267](https://codeforces.com/contest/2291/submission/402213526)|[33/33](check115.csv)|0|
|V116|KDA · AstraD|[RLARDisagree](../../solvers/CF2291A-KDA-RLARDisagree-AstraD-V116.cpp)|强基线|RLAR|[909.781](https://codeforces.com/contest/2291/submission/402209088)|[33/33](check116.csv)|0|
|V117|EvoX · AstraC|[CutCycles](../../solvers/CF2291A-EvoX-CutCycles-AstraC-V117.cpp)|V111|完整重写|[892.001](https://codeforces.com/contest/2291/submission/402208546)|[32/33](check117.csv)|1|
|V118|EvoX · AstraF|[SlideCut](../../solvers/CF2291A-EvoX-SlideCut-AstraF-V118.cpp)|V110|完整重写|[892.568](https://codeforces.com/contest/2291/submission/402209418)|[31/33](check118.csv)|2|
|V119|EvoX · AstraE|[LatentChain](../../solvers/CF2291A-EvoX-LatentChain-AstraE-V119.cpp)|V114|文件编辑|[909.159](https://codeforces.com/contest/2291/submission/402208846)|[30/33](check119.csv)|3|
|V120|EvoX · AstraB|[ActiveSet](../../solvers/CF2291A-EvoX-ActiveSet-AstraB-V120.cpp)|V112|完整重写|[886.105](https://codeforces.com/contest/2291/submission/402209643)|[29/33](check120.csv)|4|
|V121|KDA · AstraD|[RLARRejected](../../solvers/CF2291A-KDA-RLARRejected-AstraD-V121.cpp)|强基线|RLAR|[909.565](https://codeforces.com/contest/2291/submission/402210426)|[33/33](check121.csv)|0|
|V122|Fusion · Codex|[Recover](../../solvers/CF2291A-Fusion-Recover-Codex-V122.cpp)|V114 + V44.3|主控融合|[910.154](https://codeforces.com/contest/2291/submission/402218945)|[41/41](check122.csv)|0|
|V123|EvoX · AstraC|[Transport](../../solvers/CF2291A-EvoX-Transport-AstraC-V123.cpp)|V111|完整重写|[891.269](https://codeforces.com/contest/2291/submission/402210129)|[31/33](check123.csv)|2|
|V124|EvoX · AstraE|[Partition](../../solvers/CF2291A-EvoX-Partition-AstraE-V124.cpp)|V119|完整重写|[910.120](https://codeforces.com/contest/2291/submission/402209925)|[29/33](check124.csv)|4|
|V125|Pro · GPT6Pro|[FiveArc](../../solvers/CF2291A-Pro-FiveArc-GPT6Pro-V125.cpp)|V114|网页实现|[910.289](https://codeforces.com/contest/2291/submission/402210610)|[29/33](check125.csv)|4|
|V126|EvoX · AstraF|[SplitHeat](../../solvers/CF2291A-EvoX-SplitHeat-AstraF-V126.cpp)|V110|完整重写|[894.502](https://codeforces.com/contest/2291/submission/402210900)|[30/33](check126.csv)|3|
|V127|KDA · AstraA|[RLARBranch](../../solvers/CF2291A-KDA-RLARBranch-AstraA-V127.cpp)|强基线|RLAR|[910.216](https://codeforces.com/contest/2291/submission/402211618)|[33/33](check127.csv)|0|
|V128|EvoX · AstraB|[EndPoint](../../solvers/CF2291A-EvoX-EndPoint-AstraB-V128.cpp)|V107|完整重写|[887.873](https://codeforces.com/contest/2291/submission/402211077)|[29/33](check128.csv)|4|
|V129|EvoX · AstraC|[Closure](../../solvers/CF2291A-EvoX-Closure-AstraC-V129.cpp)|V123|完整重写|[898.316](https://codeforces.com/contest/2291/submission/402211274)|[25/33](check129.csv)|8|
|V130|Fusion · Codex|[ArcRecover](../../solvers/CF2291A-Fusion-ArcRecover-Codex-V130.cpp)|V125 + V44.3|主控融合|[910.125](https://codeforces.com/contest/2291/submission/402218998)|[41/41](check130.csv)|0|
|V131|EvoX · AstraE|[Counterfactual](../../solvers/CF2291A-EvoX-Counterfactual-AstraE-V131.cpp)|V44.3|跨进程恢复编辑|[910.620](https://codeforces.com/contest/2291/submission/402211404)|[33/33](check131.csv)|0|
|V131.1|Fusion · Codex|[RescueGuard](../../solvers/CF2291A-Fusion-RescueGuard-Codex-V131.1.cpp)|V131|主控融合|已被替代|[41/41](check131_1.csv)|0|
|V131.2|Fusion · Codex|[Deadline](../../solvers/CF2291A-Fusion-Deadline-Codex-V131.2.cpp)|V131.1|主控融合|[909.841](https://codeforces.com/contest/2291/submission/402219388)|[41/41](check131_2.csv)|0|
|V132|Pro · GPT6Pro|[Forest](../../solvers/CF2291A-Pro-Forest-GPT6Pro-V132.cpp)|—|网页实现|[806.227](https://codeforces.com/contest/2291/submission/402212653)|[22/33](check132.csv)|11|
|V133|Fusion · Codex|[CostSeed](../../solvers/CF2291A-Fusion-CostSeed-Codex-V133.cpp)|V114 + V111|主控融合|[910.298](https://codeforces.com/contest/2291/submission/402211739)|[28/33](check133.csv)|5|
|V134|EvoX · AstraF|[RotationDP](../../solvers/CF2291A-EvoX-RotationDP-AstraF-V134.cpp)|V126|完整重写|[900.699](https://codeforces.com/contest/2291/submission/402212241)|[31/33](check134.csv)|2|
|V135|EvoX · AstraB|[Interval](../../solvers/CF2291A-EvoX-Interval-AstraB-V135.cpp)|V128|完整重写|[888.301](https://codeforces.com/contest/2291/submission/402212527)|[29/33](check135.csv)|4|
|V136|Fusion · Codex|[SeedJump](../../solvers/CF2291A-Fusion-SeedJump-Codex-V136.cpp)|V131.1 + V111|主控融合|[909.691](https://codeforces.com/contest/2291/submission/402212049)|[41/41](check136.csv)|0|
|V137|EvoX · AstraE|[FlipGuard](../../solvers/CF2291A-EvoX-FlipGuard-AstraE-V137.cpp)|V131|文件编辑|[909.780](https://codeforces.com/contest/2291/submission/402211920)|[33/33](check137.csv)|0|
|V138|EvoX · AstraC|[PairFlow](../../solvers/CF2291A-EvoX-PairFlow-AstraC-V138.cpp)|V117|完整重写|[899.442](https://codeforces.com/contest/2291/submission/402212374)|[28/33](check138.csv)|5|
|V139|EvoX · AstraE|[Braid](../../solvers/CF2291A-EvoX-Braid-AstraE-V139.cpp)|V44.3|文件编辑|[910.175](https://codeforces.com/contest/2291/submission/402212856)|[33/33](check139.csv)|0|
|V140|Pro · GPT6Pro|[TwoPort](../../solvers/CF2291A-Pro-TwoPort-GPT6Pro-V140.cpp)|V130|网页实现|[910.115](https://codeforces.com/contest/2291/submission/402213000)|[41/41](check140.csv)|0|
|V141|Fusion · Codex|[JointSeam](../../solvers/CF2291A-Fusion-JointSeam-Codex-V141.cpp)|V131.2 + Q9|主控融合|[910.019](https://codeforces.com/contest/2291/submission/402213154)|[41/41](check141.csv)|0|
|V142|Fusion · Codex|[DirectWitness](../../solvers/CF2291A-Fusion-DirectWitness-Codex-V142.cpp)|V141|主控融合|[909.937](https://codeforces.com/contest/2291/submission/402213264)|[41/41](check142.csv)|0|
|V143|EvoX · AstraC|[Prism](../../solvers/CF2291A-EvoX-Prism-AstraC-V143.cpp)|V117|完整重写|[900.520](https://codeforces.com/contest/2291/submission/402213427)|[30/33](check143.csv)|3|
|V144|Fusion · Codex|[OrderCuts](../../solvers/CF2291A-Fusion-OrderCuts-Codex-V144.cpp)|V131.2 + V111|主控融合|[910.153](https://codeforces.com/contest/2291/submission/402213866)|[41/41](check144.csv)|0|
|V145|EvoX · AstraF|[DualBound](../../solvers/CF2291A-EvoX-DualBound-AstraF-V145.cpp)|V134|完整重写|[903.993](https://codeforces.com/contest/2291/submission/402213979)|[31/33](check145.csv)|2|
|V146|Pro · Codex|[UnionCP](../../solvers/CF2291A-Pro-UnionCP-Codex-V146.cpp)|Q10|主控实施|[903.697](https://codeforces.com/contest/2291/submission/402214268)|[41/41](check146.csv)|0|
|V147|EvoX · AstraB|[RecoveredCircuit](../../solvers/CF2291A-EvoX-RecoveredCircuit-AstraB-V147.cpp)|V112|仅恢复传输|[886.013](https://codeforces.com/contest/2291/submission/402214365)|[28/33](check147.csv)|5|
|V148|EvoX · AstraB|[RecoveredBackbone](../../solvers/CF2291A-EvoX-RecoveredBackbone-AstraB-V148.cpp)|V112|仅恢复传输|[884.293](https://codeforces.com/contest/2291/submission/402214537)|[29/33](check148.csv)|4|
|V149|Fusion · Codex|[FeeCut](../../solvers/CF2291A-Fusion-FeeCut-Codex-V149.cpp)|V131.2 + V129|主控融合|[910.046](https://codeforces.com/contest/2291/submission/402214636)|[41/41](check149.csv)|0|
|V150|EvoX · AstraE|[RecoveredChainPath](../../solvers/CF2291A-EvoX-RecoveredChainPath-AstraE-V150.cpp)|V131|仅恢复传输|[909.949](https://codeforces.com/contest/2291/submission/402214823)|[41/41](check150.csv)|0|
|V151|EvoX · AstraE|[TwinLane](../../solvers/CF2291A-EvoX-TwinLane-AstraE-V151.cpp)|V131|文件编辑|[909.489](https://codeforces.com/contest/2291/submission/402214940)|[33/33](check151.csv)|0|
|V152|EvoX · AstraC|[TripleDual](../../solvers/CF2291A-EvoX-TripleDual-AstraC-V152.cpp)|V117|完整重写|[902.483](https://codeforces.com/contest/2291/submission/402216093)|[29/33](check152.csv)|4|
|V153|EvoX · AstraE|[RecoveredDetour](../../solvers/CF2291A-EvoX-RecoveredDetour-AstraE-V153.cpp)|V131|仅恢复传输|[910.055](https://codeforces.com/contest/2291/submission/402216363)|[41/41](check153.csv)|0|
|V154|EvoX · AstraE|[RankField](../../solvers/CF2291A-EvoX-RankField-AstraE-V154.cpp)|V131|文件编辑|[909.831](https://codeforces.com/contest/2291/submission/402216584)|[33/33](check154.csv)|0|
|V155|EvoX · AstraF|[AlternatingBound](../../solvers/CF2291A-EvoX-AlternatingBound-AstraF-V155.cpp)|V134|文件编辑|[904.132](https://codeforces.com/contest/2291/submission/402216831)|[31/33](check155.csv)|2|
|V156|EvoX · AstraE|[PathCover](../../solvers/CF2291A-EvoX-PathCover-AstraE-V156.cpp)|V44.3|文件编辑|[909.679](https://codeforces.com/contest/2291/submission/402217213)|[33/33](check156.csv)|0|
