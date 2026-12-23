# 数学知识库 / Research index

如果你不是为这道比赛题而来，先按[你自己的问题或术语](topics.md)进入：包括正线性定价、组合重构、序多面体、整数提升及实验归因。下面保留原有的详细索引；分数、待交项和计划均按原记录日期理解。找最终归档的程序与初测回执用[求解器目录](../solvers/README.md)。页末是历史冲刺入口，不是当前任务。

## 接续入口：先定事实与证据，再选研究问题

截至 [12 月 21 日 14:00 冻结基线](https://github.com/HuanHuanHuanFFF/ICPC-2026-Online-Challenge-2-powered-by-Huawei/tree/35e610152b5eba99b04094a976f1a09455f84a55)，本仓已核历史最高 912.247、本轮最高 912.016；末次已核正分与最高不同，详见[封存记录](../evidence/validation/official-submissions/dec21-sprint-handoff.json)。这是历史快照，不是实时榜单或终测判断。

|开始前想回答的问题|唯一主题入口|
|---|---|
|为什么从 883 到 912、当前资源用在哪、哪些归因失效？|[研究决策与证据](research-evidence-decisions.md)|
|哪些数学结论直接约束赛题、已入码、尚未兑现？|[竞赛数学的证据边界](contest-mathematics-evidence.md)|
|已有源码如何演化、哪份是真实提交、已知实现风险在哪里？|[工程路线与谱系](engineering-lineage.md)|
|历史实验与线上回执的可信度、测量偏差和复现边界？|[实验方法与证据审计](experimental-evidence-and-method.md)|
|固定几何、代数、拓扑对象的完整研究链和证书？|[固定对象几何与代数](fixed-object-geometry.md)|
|论文结论、反例、Lean 认证依赖与复现范围？|[文献与形式化证明](literature-and-formal-proof.md)|

接续优先顺序：① 核清真实末次提交、完整合法性与源码身份（冻结证据已有整稿超预算反例）；② 把直接关联赛题的已证结论、实际触发以及整程收益分层，未建立桥接的定理不当作提分证据；③ 优先审阅仍未解释的已有异常与明确数学缺口，避免重复已否证的研究；④ 固定对象的深入结构定理单独维护，不因学术深度推定评测收益。具体证据和未解边界在上表各页，不用重复建立看板。

注意：[历史评分审计](score-audit.md)中的「没有整稿可达反例」是受 SHA 清单保护的旧快照。后续 [60311 整稿原进程审计](../evidence/validation/cold-fallback/current-60311-process-audit.tar.gz)已证实该源码能在自有图上正常退出并输出超预算词，否定无条件合法保证；未证明进程曾保留可付词，也未估计线上发生率。旧原证保持不变，后续解释以[竞赛数学证据](contest-mathematics-evidence.md)和[工程谱系](engineering-lineage.md)为准。

原始历史留在不可变 [13952a2](https://github.com/HuanHuanHuanFFF/ICPC-2026-Online-Challenge-2-powered-by-Huawei/tree/13952a25aa9d5c284e3cb578506b81bcdb2252ad) 与当前原证路径，早期任务书只作历史材料。旧资料没有移到当前树就从锚点读取；不要按旧授权执行。各主题链接均是入口，不代表已经独立重证每个归档。

## 后续补充主题（原证仍按其所在主题维护）

- [预算背景稳定性](budget-background-stability.md)、[固定票据交叉核对](fixed-ledger-crosschecks.md)、[固定菜单胜关系](fixed-menu-win-relations.md)。
- [固定双亲四角精确距离](four-corner-sharp-distance.md)与[四角和终层原生证据](fixed-four-corner-and-native-leaf.md)来自同源证明链，不重复计作独立结果。
- [固定槽位和 incumbent 证据](fixed-slot-and-incumbent-evidence.md)、[回滚后固定结构和共识](recovery-fixed-structure-and-consensus.md)。

## 为什么两个好终点之间会跌分

- [任意异质加性开关的同步步幅](visibility.md)用两个方向的投影宽度给出锐界。250 位要同时翻至少 125 位时，任意模式都可扩展的宽度至多 63。[两群的整条观测曲线](../evidence/interpolation/visibility-cohorts/two.md)和[星形舍入断裂](../evidence/interpolation/visibility-star/README.md)另有更细的条件。
- [Lean 认证的范围](../evidence/interpolation/visibility-general/formal/README.md)列出路径、交换引理和取等模型的依赖。[混缝](visibility-seams.md)给出新锐界，250 位、任意 64 位都能扩展时，无缝、一缝、三角形分别最多需 124、125、126 位同步。[独立核验](../evidence/interpolation/visibility-seams/review/README.md)包括最小分差。
- [两条不交的混缝](../evidence/interpolation/visibility-matching/README.md)在 $k=2d-1,2d$ 已有精确界，另见[删除小增量](../evidence/interpolation/visibility-matching/tail/README.md)和[两个高角族的最近距离](../evidence/interpolation/visibility-bridge/README.md)。一般异质情况仍有缺口。
- [一个真实预算截面](../evidence/interpolation/visibility-cost/README.md)足以破坏无缝界。[三分之二阈值](../evidence/interpolation/visibility-cost/subsidy.md)和[单孔引理](../evidence/interpolation/visibility-cost/puncture.md)说明何时能恢复单翻或小步连通。
- [合看多少位才能判定步幅](../evidence/interpolation/visibility-cohorts/ext/small/bound.md)在实模型有四档锐界，依靠[三群反例](../evidence/interpolation/visibility-counter/README.md)、[四群取等](../evidence/interpolation/visibility-counter/next/README.md)和[最宽一档的必要条件](../evidence/interpolation/visibility-cohorts/ext/sharp.md)。原题另见[小步幅的 101 组核验](../evidence/interpolation/visibility-cohorts/ext/small/native.md)、[54 个边界实例](../evidence/interpolation/visibility-counter/range/README.md)及[五群](../evidence/interpolation/visibility-counter/fifth/README.md)。
- [500 项实例](../evidence/interpolation/visibility-cohorts/ext/near/actual.md)有 250 位，任意 119 位的模式全能延拓，联合 129 位仍低估真实步幅 5。[步幅 5 的实参数界](../evidence/interpolation/visibility-cohorts/ext/near/five.md)与[一般调和权重构造](../evidence/interpolation/visibility-counter/harmonic/README.md)说明所需位数可以多接近下限。
- [五群族的下界](../evidence/interpolation/visibility-cohorts/ext/rates/README.md)与[限定子族的常数取等](../evidence/interpolation/visibility-cohorts/ext/nine/proof.md)解释哪些条件会卡住规模。[大步幅的线性构造](../evidence/interpolation/visibility-counter/linear/extension/README.md)与[更多原生图](../evidence/interpolation/visibility-counter/larger/README.md)分别核对渐近式和整数可达性。
- [双亲两种支撑的精确交集](dual-support.md)解释按槽位取值和按后继取边时，哪些改变必须同步。
- [单缝证据与 943 对给定端点](slot-barriers.md)给出完整账本、失配边干预、按行置换对照和跨家族失败。对照[完整域反例](full-domain-barriers.md)，注意额外中间词可以推翻槽位域的证据。
- [最小同步步幅](synchronous-moves.md)检验两位信息的极限。另有一张[463 任务原生图](../evidence/interpolation/physical/README.md)，可以严格区分四任务局部峰、四条断弧和三个外来槽。
- 只准问完整合法答卷的读数时，[两端各两步后最坏还需四问](../evidence/seam-amplitude/mixed/README.md)。若只读一步，[真实预算](../evidence/seam-amplitude/paid/README.md)下任意补问的最坏次数在 303 至 372 之间。这个限制只针对上述观测模型，原题直接给矩阵。
- [嵌套对窗的精确低谷](nested-barriers.md)把改动规模、断边、可见坐标和最小损失连起来。[加入整数预算](nested-budget.md)后可以加倍，回退也可能成为必需。[三账插值](interpolation.md)给出非均匀真分下的路径保证。
- [连续块的严格峰总数](peak-count.md)刻画极值峰集，另见[不交错接缝图的取等判据](../evidence/peak-count/cactus/one-plus/README.md)。[无混缝的联合增益](mosaic.md)、[有混缝的联合增益](seam-amplitude.md)和[中间各档](../evidence/mosaic/transition/README.md)区分峰的个数和它们能差多少。
- [硬预算下逐位只翻一次](../evidence/interpolation/monotone-pressure/README.md)给出真实分和 500 任务上的常数。[恒费单对数的证明与限制](../evidence/seam-amplitude/monotone/README.md)区分真分保留与每一笔都追随插值。[梳形预算的门槛](../evidence/interpolation/nested-budget/sharp/comb-law.md)解释何时必须回退。
- [预算删角后的仙人掌峰数](../evidence/peak-count/budget-cactus/proof.md)、[峰率的渐近刚性](../evidence/peak-count/four/CACTUS.md)、[四个三角形的有限缺口](../evidence/peak-count/four/README.md)。全图渐近结论不能代替 12 位的确切答案。
- [充分多组不交三角形的精确峰数与取等分类](../evidence/peak-count/four/eventual/README.md)不指定生效组数。[四组的有限上界](../evidence/peak-count/four/mixed/NO-EQUALITY-1146.md)已压到 1145，仍与 1120 相隔。另见[恰有两个单极端组](../evidence/peak-count/four/eventual/TWO.md)从第四组起的严格界。
- [缺少局部状态](../evidence/peak-count/four/eventual/MISSING.md)、[三个单极端组](../evidence/peak-count/four/eventual/THREE.md)有额外的有限规模界。
- [三角形计数独立复算入口](../evidence/peak-count/four/READBACK.md)及[方向分类第三档](../evidence/peak-count/four/eventual/THIRD.md)区分有限缺口与充分大时的分类结论。

## 线性价格能看见哪些冠军

- [最大原分差与近取等条件](price-loss.md)讨论扫描所有严格正权重并保留所有并列的极限。[单块与可加直积](../evidence/price-loss/independent/README.md)说明哪些额外结构能大幅压低缺口。
- 极值的[通用上界](../evidence/price-loss/chords/rigidity/upper.md)、[三位赢家取等](../evidence/price-loss/chords/rigidity/attain.md)、[位置恰三种](../evidence/price-loss/chords/positions/README.md)和[两位赢家的较小极值](../evidence/price-loss/transfer/two-support/README.md)分开证明。另见[整数第二档](../evidence/price-loss/chords/price-rank/README.md)与[一格千分改动使损失从零跳到全域最大](../evidence/price-loss/ratio-gap/ATTAIN.md)。
- [三个费险比的必要性](../evidence/price-loss/ratio-gap/README.md)、[最小连续区间](../evidence/price-loss/inverse-check/universal/low-cut/README.md)、[有限个具体有理价格](../evidence/price-loss/discrete-net/README.md)分别回答取多少方向、取多宽、还需多少个不同权重。
- 给定菜单需要[至少 76 个具体价](../evidence/price-loss/few/native/README.md)，[98 个已足够](../evidence/price-loss/discrete-net/endpoints/four/README.md)。[一个窗口端点收紧一格](../evidence/price-loss/discrete-net/window/README.md)能让整段价格的返回值不动、全价遗漏从最大变成零。背后有[恰好 357 份决定性的答卷](../evidence/price-loss/discrete-net/window/alternates/README.md)、[全部收益格扰动判据](../evidence/price-loss/discrete-net/window/perturbation/README.md)与[52 种价格三角形](../evidence/price-loss/discrete-net/window/cone/README.md)。
- [定点误差与观察精度](../evidence/price-loss/discrete-net/window/cone/precision/README.md)把存在格点、直接舍入和任意半格扰动分开。[同一精确价格在三种运算顺序下分别胜、平、负](../evidence/price-loss/discrete-net/window/cone/precision/readback/README.md)有独立 C++ 复读。
- [一格变动](../evidence/price-loss/chords/fan/README.md)可使全部正价的赢家从 $2^{106}+2$ 份缩到 3 份，超过 $2^{144}$ 份真冠军保持原样。允许零系数时的[极端端点](../evidence/price-loss/transfer/two-support/axes/EXTREMES.md)也可用完整图实现。
- [父本处的切线](parent-prices.md)给出单次比较的两种精确极值和 18187 个历史父词逐一复核。[原有答卷的价格审计](../evidence/price-loss/records/README.md)和[最小失手集](../evidence/price-loss/CHAIN.md)解释为何换一份父词、删掉一行或更改两格收益会产生不同结论。
- [失手随表大小先升后降](../evidence/price-loss/cluster/README.md)给出固定历史表上的精确计数。[逐项归因](../evidence/price-loss/cluster/ATTRIBUTION.md)分清删掉原冠军和抬价人加入。
- [只允许两个正价赢家的冠军数](../evidence/cut-law/transfer/THEOREM.md)在[原生全域](../evidence/panel-identification/transfer/general/README.md)取到 99802。[还要领先八分](../evidence/price-loss/angular/contact-edge/README.md)时，曾被所有价格遗漏的严格冠军数最多 53138。[允许零权重](../evidence/route-gauge/envelope/README.md)时注意分清指定菜单与全域。
- [事先固定有限个价格](finite-prices.md)研究连续读数表上的收敛速度、整数相位和非收敛系数。[小数目精确界](../evidence/price-loss/few/README.md)与[至 120 价的独立证书](../evidence/price-loss/WAVE.md)覆盖不同跨度。
- 连续价还有[分支与二阶跳跃](../evidence/price-loss/few/regularity/README.md)、[首个折角区间](../evidence/price-loss/few/first-window/README.md)、[二次项独验](../evidence/price-loss/phase-review/quadratic/README.md)和[满质量转换的最慢速度](../evidence/price-loss/few/regularity-review/speed/sharp.md)。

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

---

# 按记录日期保留的冲刺入口（历史）

## 12 月 22 日最后冲刺

[Axis 的整稿结果与四次回执](engineering-lineage.md#最后冲刺的路径选择与预算修复) · [邻边与位移的二阶矩、费用中点指派](path-selection.md#用实际改边和位移衡量一次搜索跳跃) · [交替切口、分段与递归构造的精确范围](path-selection.md#从交织到整序列的三种搜索) · [精简复核包](../evidence/search-dynamics/path-selection.tar.gz)

下文按原时点保留，旧最高和旧队列只描述对应快照。

## 最终冲刺 21:30 同步入口

六席原任务继续至 00:30。21:00 官方公开回执核验：29 份正式受理，28 正分、1 CE；本轮最高 RefitScope 912.081，历史最高 CaravanQuayGale 912.247，最新正分 RefitChainLedger #403058970 911.183（25 点）。自 20:10 浏览器控制故障阻塞正式提交，重试未恢复；已有七份完整候选源码同步，未实交。数学原分与官方总分不可互换。

- [固定数学与真实因果](contest-mathematics-evidence.md#最终冲刺第三阶段固定结构与原生因果)：完整原图上界、联合预算、三母必要性、真实价门和多图覆盖。
- [工程与候选队列](engineering-lineage.md#最终冲刺第三阶段合法性与候选)：跨谱系历史救援、AL 真实双父、预算反例和实交记录。
- [研究决策](research-evidence-decisions.md#最终冲刺第三阶段决策)：后见结构、原生生成、整稿结局分别评价；不停研、不设僵硬本地分门槛。

## 最终冲刺 19:30 同步入口

六席原任务持续，27 个正式受理号（26 正分、1 编译超时）；本轮最高 RefitScope 912.081、历史最高 CaravanQuayGale 912.247，19:28 已核末次正分 BQuotientPrecision 911.040。详见[实际官方回执](../evidence/validation/closed-loop-panel/own-submission-receipts.json)，不是终测成绩。

- [固定对象数学进展](contest-mathematics-evidence.md#最终冲刺第二阶段固定数学与实际轨迹)：八母共识域的精确极值、真实拼接的有向评分障碍、旧原核及双寄存器实证。
- [工程与合法性](engineering-lineage.md#最终冲刺第二阶段独立谱系和预算风险)：Gale/B 独立实交、R 跨谱系固定合法性补洞、AL 原终态预算遮蔽。
- [研究决策](research-evidence-decisions.md#最终冲刺第二阶段决策)：已解释的选择/表示边界与真实生成、成本和整程因果的区别；继续投入而不提前收尾。

## 12 月 21 日最终冲刺：首两小时证据入口（17:29 北京）

本轮与下方 14:00 冻结基线不同；历史最高仍为 912.247，本轮已核最高 912.081，16 个受理号，其中 14 正分、1 编译超时、1 评测中。实时状态只以新[官方回执](../evidence/validation/closed-loop-panel/own-submission-receipts.json)为准。

- [竞赛数学证据](contest-mathematics-evidence.md#最终冲刺首阶段固定对象证据)：有限域上界、跨钉室运输、旧局部操作的真实非局部限制。
- [工程谱系](engineering-lineage.md#最终冲刺首阶段工程与合法性)：独立 R、AL 路线，实际修复、反例、终测风险及编译边界。
- [研究决策](research-evidence-decisions.md#最终冲刺首阶段决策)：下一阶段优先区分活工作父本、完整实际开销、合法性，避免把后见可表示性当成生成机制。


先读[题意和评分](../problem/MODEL.md)。下面区分给定两份答卷后能证明的结构、原图全部合法排列的结论、固定自造记录的测量，以及真正的同预算线上比较。后面的入口保留原始反例和复核方式。
