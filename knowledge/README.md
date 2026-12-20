# 数学知识库

先读[题意和评分](../problem/MODEL.md)。下面区分给定两份答卷后能证明的结构、原图全部合法排列的结论、固定自造记录的测量，以及真正的同预算线上比较。后面的入口保留原始反例和复核方式。

## 为什么两个好终点之间会跌分

- [任意异质加性开关的同步步幅](visibility.md)用两个方向的投影宽度给出锐界。250 位要同时翻至少 125 位时，任意模式都可扩展的宽度至多 63。[两群的整条观测曲线](../evidence/interpolation/visibility-cohorts/two.md)和[星形舍入断裂](../evidence/interpolation/visibility-star/README.md)另有更细的条件。
- [双亲两种支撑的精确交集](dual-support.md)解释按槽位取值和按后继取边时，哪些改变必须同步。
- [单缝证据与 943 对给定端点](slot-barriers.md)给出完整账本、失配边干预、按行置换对照和跨家族失败。对照[完整域反例](full-domain-barriers.md)，注意额外中间词可以推翻槽位域的证据。
- [最小同步步幅](synchronous-moves.md)检验两位信息的极限。另有一张[463 任务原生图](../evidence/interpolation/physical/README.md)，可以严格区分四任务局部峰、四条断弧和三个外来槽。
- [嵌套对窗的精确低谷](nested-barriers.md)把改动规模、断边、可见坐标和最小损失连起来。[加入整数预算](nested-budget.md)后可以加倍，回退也可能成为必需。[三账插值](interpolation.md)给出非均匀真分下的路径保证。
- [连续块的严格峰总数](peak-count.md)刻画极值峰集，另见[不交错接缝图的取等判据](../evidence/peak-count/cactus/one-plus/README.md)。[无混缝的联合增益](mosaic.md)、[有混缝的联合增益](seam-amplitude.md)和[中间各档](../evidence/mosaic/transition/README.md)区分峰的个数和它们能差多少。
- [硬预算下逐位只翻一次](../evidence/interpolation/monotone-pressure/README.md)给出真实分和 500 任务上的常数。[恒费单对数的证明与限制](../evidence/seam-amplitude/monotone/README.md)区分真分保留与每一笔都追随插值。[梳形预算的门槛](../evidence/interpolation/nested-budget/sharp/comb-law.md)解释何时必须回退。
- [预算删角后的仙人掌峰数](../evidence/peak-count/budget-cactus/proof.md)、[峰率的渐近刚性](../evidence/peak-count/four/CACTUS.md)、[四个三角形的有限缺口](../evidence/peak-count/four/README.md)。全图渐近结论不能代替 12 位的确切答案。

## 线性价格能看见哪些冠军

- [最大原分差与近取等条件](price-loss.md)讨论扫描所有严格正权重并保留所有并列的极限。[单块与可加直积](../evidence/price-loss/independent/README.md)说明哪些额外结构能大幅压低缺口。
- [父本处的切线](parent-prices.md)给出单次比较的两种精确极值和 18187 个历史父词逐一复核。[原有答卷的价格审计](../evidence/price-loss/records/README.md)和[最小失手集](../evidence/price-loss/CHAIN.md)解释为何换一份父词、删掉一行或更改两格收益会产生不同结论。
- [只允许两个正价赢家的冠军数](../evidence/cut-law/transfer/THEOREM.md)在[原生全域](../evidence/panel-identification/transfer/general/README.md)取到 99802。[还要领先八分](../evidence/price-loss/angular/contact-edge/README.md)时，曾被所有价格遗漏的严格冠军数最多 53138。[允许零权重](../evidence/route-gauge/envelope/README.md)时注意分清指定菜单与全域。
- [事先固定有限个价格](finite-prices.md)研究连续读数表上的收敛速度、整数相位和非收敛系数。[小数目精确界](../evidence/price-loss/few/README.md)与[至 120 价的独立证书](../evidence/price-loss/WAVE.md)覆盖不同跨度。

## 几何、整数费用与可达性

- [骨架与协同重连](connectivity.md)记录旧分解的证据边界。[后继相对环与弦图](parent-circles.md)给出比较秩、费用标记和满容量隔离例。读完要配看[总秩只多 2 的绕路](../evidence/orbit-statistics/crosscheck/detour.md)。
- [位置窗与共同先后](window-rigidity.md)研究双亲槽位和放宽位置的不同计数。[相邻交换](braid.md)给出最短字充要条件及预算绕行，另见[四等块整数闭式](../evidence/braid/limits/README.md)和[独立复算](../evidence/route-stability/braid-review/DRIFT.md)。
- [交错换位](chord-inertia.md)给出二体项、惯性、全交错 59/60 阈值，[扩展](../evidence/chord-inertia/extension/README.md)区分单任务和长块、最少角和最短字。
- [前缀搬运](prefix-transport.md)研究断边、逆序和费用差的联合极值。[正反断口与旋转轨道](cut-law.md)区分先后约束、窗口和千分位风险格。[约束与可行性](feasibility.md)保留旧门槛反例。

## 分数何时能从局部信息读出

- [真实分、支配与证书](scoring-dominance.md)及[全局定价](global-pricing.md)给出原始假设。[可辨识性](route-gauge.md)给出纯 DAG 的秩、合法词中的局部证书和最短上下文反例。[抗扰动](route-stability.md)研究共同改图时的一阶盲点。
- [四块划分界不能直接外推](../evidence/cut-law/transfer/PARTITION.md)。[容许零输出时的四角盲点](../evidence/route-stability/zero-output/README.md)给出不同奇偶规模的确切最大值。
- [均匀置换的投影与费用倾斜](route-moments.md)、[扰动的记忆寿命](route-spectrum.md)、[两链有窗交织](interleaving-law.md)分别给出不同分布下的条件结论。不能直接用于接受过筛的搜索轨迹。
- [边频率与跨票概率](edge-observability.md)、[真实混合分布](../evidence/panel-identification/README.md)、[预算硬门带来的高阶歧义](../evidence/panel-identification/extension/README.md)与[更紧的误差界](../evidence/route-gauge/moments-review/README.md)区分逐词可见、汇总可辨与十位舍入。

## 如何读历史证据

- [搜索历史与受控实验](search-history.md)、[实交回执与筛选偏差](receipt-audit.md)、[评分代码逐项检查](score-audit.md)。[冻结记录读取与高精度核验](../evidence/given-routes/README.md)说明旧图非零对角项的问题和精确修复范围。
- [双端条件化后的短环统计](orbit-statistics.md)和[匹配历史时刻与来源](../evidence/receipt-audit/selection/README.md)把环长、颜色顺序和旧冠军身份分开。
- [完整颜色顺序的条件期望](../evidence/orbit-statistics/limits/README.md)区分精确值、确定区间和不要求充分混合的极限。
- [同一份基线又筛选又计分的偏移](../evidence/receipt-audit/equal-work/README.md)揭示具体基线复用的影响。[分差对照](../evidence/interpolation/selection/README.md)检查一次总率分解中的混杂。
- [上一阶段有限对象的证明](../evidence/validation/relay-verification-20261220/original-math/README.zh.md)与[续稿](../evidence/validation/relay-verification-20261220/continuation-sealed.tar.gz)保留在原处。续稿先读包内 `ultra/00-HANDOFF.zh.md`。
