# 工程谱系：哪些版本改变了结果，哪些只是改变了实现

## 最后冲刺的路径选择与预算修复

2026 年 12 月 22 日北京时间 05:01，[官方榜单](https://codeforces.com/contest/2291/standings)上 HuanF 为 912.256，暂列 517，榜首 915.362。新最高与当时的最后正分均为 Axis。历史分 912.247 的 [CaravanQuayGale](../solvers/search-dynamics/caravan-quay/CaravanQuayGale.cpp) 是下表的 G。这里都是初测分，终测使用新种子。

|单文件与官方回执|初测总分|时间|该稿留出对 G 原分均差|胜 / 平 / 负|
|---|---:|---:|---:|---:|
|[Trellis](../solvers/search-dynamics/Trellis.cpp) [#403113978](https://codeforces.com/contest/2291/submission/403113978)|911.690|4453 ms|+0.01314|19 / 0 / 13|
|[Helix](../solvers/search-dynamics/Helix.cpp) [#403115815](https://codeforces.com/contest/2291/submission/403115815)|911.986|4531 ms|+0.03658|22 / 1 / 9|
|[Meridian](../solvers/search-dynamics/Meridian.cpp) [#403116211](https://codeforces.com/contest/2291/submission/403116211)|911.703|4484 ms|+0.03994|34 / 0 / 14|
|[Axis](../solvers/search-dynamics/Axis.cpp) [#403117608](https://codeforces.com/contest/2291/submission/403117608)|**912.256**|4546 ms|**+0.05631**|34 / 0 / 14|

四份均为 25/25。每行用此前未看的独立自造输入和各自的真实去记录整稿，按图配对、族等权。前两行各 16 族 32 图，后两行各 24 族 48 图。不同批、不同核心上的均差不能相减归因。Axis 的这 24 族若整族有放回重抽，95% 分位范围约为 [+0.0281,+0.0880]。它描述选定合成族的波动，不能预测官方分布或终测名次。另 48 张图上 [Crest](../solvers/search-dynamics/Crest.cpp) 相对 Axis 只高 0.00423，整族重抽范围 [−0.00462,+0.01341]，25 胜 1 平 22 负，未实交。

**起作用的搜索改动。** 旧主搜索从一条差边出发，连续转动、交换并修补多条接缝，保留途中最佳真分。新稿把“把哪一步留给下一次搜索”和“哪一步有资格当最终答案”拆开。前者容许接近当前分数的长路径留下来。Trellis 用长度奖励和近期禁忌，Helix 加入随深度增加的接受尺度。Meridian 改用[真实改边数与名次平方位移](path-selection.md#用实际改边和位移衡量一次搜索跳跃)。Axis 根据这两项调整容忍损失的尺度，正收益按本来的大小评估，随时间降低对长跳的偏好。四稿保留合法真分纪录。还删去了原来付费的部分拼接模块，调整了候选筛选和控制参数。

**归因限制。** 在早期两组实验中，向诊断程序 Space 和 Front 传入数字 0 会一并关闭路径长度选择。不能用这两组的 0 号臂证明位移尺度或扫描加速带来提分。补做同程序不传参的对照后，32 图上的 Space 2、5 相对开着长度奖励的原对照分别为 −0.00052、−0.00263。另有 6 号臂会触发特殊长度上限。正交设计 Radius 的 6 号组合也受这个上限影响。Axis 选自 16 号组合，实际发布稿无命令行开关。可复核的是整稿效果，位移项的独立增益仍未证实。冷启动补洞在普通图上往往没有触发。

**预算。** 四份提交把自有 RefitSupportLedger 的 Sweep、Lattice 移到 G 的冷分支，复用单件位置支持，检查真实先后与费用，保留原 i1、iY。各稿均通过 23 个 H10 紧预算压力输入。旧 G 与只缩窗口的版本在其中 7 个同域测试上均未付清。另一个兼容方案 [GaleCenter](../solvers/constraints/GaleCenter.cpp) 在构造超支时加入[中点指派](path-selection.md#用左右前缀的中点做位置指派)，12 张原始恰额图从 G 的 0 张合法提高到 9 张。三张失败与其他负结果一起保留，这两类修复都没有全域保证。

**直接构造。** 两链、任意分段旋转、两翼联动、交替切口、指派回投及递归区间树的可解域和穷举见[构造与交织](path-selection.md#从交织到整序列的三种搜索)。在保留共同后程的 32 张五秒开发图上，递归构造替掉预退火为 −0.04662，先花 0.103 / 0.24 秒递归构造再退火为 −0.01892 / −0.02311。分段旋转再退火 +0.00651，17 胜 15 负，整族重抽范围 [−0.01854,+0.03169]。当前不宜用这些原型取代主搜索入口。

**终稿取舍。** 最后的 24 张新开发图上，12 个挑战方案中最好的两个比 Axis 分别高 0.0044、0.0023。另取 42 个族、185 到 500 个任务，每族重新生成一张图，差值为 +0.00198 和 −0.00291，Crest 为 +0.00340。这组没有支持更换最后正分稿的证据。Axis 相对 G 在这组平均高 0.02814。没有继续提交去覆盖已是个人最高的 #403117608。

**核验。** [精简证据包](../evidence/search-dynamics/path-selection.tar.gz)中先读 `README.md`。含程序与原始输出指纹、正式回执、开发筛查账、超时和失败项、留出排列、输入生成器、双重验分、微例、数学检查、源码重建和统计脚本。完整输入矩阵、可执行文件与临时编译产物不入仓。

## 12 月 22 日 · AL262 首轮早期参考解

[单文件原型 AL262FluxEarlyGuide](../solvers/search-dynamics/AL262FluxEarlyGuide.cpp) 与[精简复核包](../evidence/validation/closed-loop-panel/al262-flux-early-guide.tar.gz)内的 `Early.cpp` 逐字相同。只在第一次 Flux 搜索用预退火前的合法最佳解替换原参考，之后立即恢复。去记录稿仅编译，实测为同一带记录程序 `PE.cpp` 的两个分支。实交状态以官方回执为准。

八族 48 张新图，每图两轮。早期参考对同程序旧参考的每图终值均差为 −0.001625，族内按图重抽的 95% 区间为 [−0.011202, +0.007639]。对原 AL262HeaderBoundary 为 −0.000089。另有 24 组固定前史诊断，14 组最终排列相同。**不支持首轮无条件更换参考解**。两套验分覆盖 384 次主运行及 72 次诊断，均合法。环境为本机 Windows、MinGW GCC 13.1。包内先读 `RESULT.md`、`PROTOCOL.md` 和 `README.md`，运行 `python -B verify.py` 可重建 48 份输入并核对全部输出。原始大矩阵只在本地冻结，包内保留原档指纹。

## 最终冲刺第三阶段合法性与候选

21:00 官方接口已核 29 个受理、28 正分、1 CE。新增实交 [真实回执](../evidence/validation/closed-loop-panel/own-submission-receipts.json)：[AL262FluxPaidTail](../solvers/search-dynamics/AL262FluxPaidTail.cpp) #403057446 911.574，4468ms；[RefitChainLedger](../solvers/search-dynamics/RefitChainLedger.cpp) #403058970 911.183，4468ms/59508KB。最高仍 RefitScope 912.081，历史912.247。20:10后浏览器控制失败：可读新标签曾短暂恢复，渲染崩溃，现报告会话清理/结束；研究正常，尚无更新正式受理号。全局验证码授权已经确认，本次不是重复授权阻塞。

**独立工程。** [D184HarborLedger](../solvers/search-dynamics/D184HarborLedger.cpp) [原始11条整程复验证据](../evidence/validation/closed-loop-panel/D184-harbor-first3.tar.gz) 严格60311 原D超676315，新版4.439141CPU付B−1；另一张500点逆跨箭08-r仍达该固定全集峰34.258747628；普通图合法。 [RefitSplitEscrowInc](../solvers/search-dynamics/RefitSplitEscrowInc.cpp) [整稿15条真记录](../evidence/validation/closed-loop-panel/refit-split-escrow-first3.tar.gz) 旧R+原B在08-r超283281792，新版4.527247CPU刚好付B；严格60311付B−1，普通图合法。皆原模块受限移植，并非通用可付证明。[四线36张固定双箭](../evidence/validation/closed-loop-panel/four-lineage-fixed-rungs-checkpoint-2120.tar.gz) 和 [独立复验补件](../evidence/validation/closed-loop-panel/rungs-2120-verification-addendum.tar.gz) 领先原图的可付性不代表更宽域分数更好，旧C反例为单箭零分、双箭合法，而单箭已有合法词34.2832246593高于双箭全域峰34.0384114893。

**普通真实 AL 双父证据。** [同一次自然运行的真实备份父](../evidence/validation/closed-loop-panel/al262-flux-real-pair-cuts.tar.gz) 三图同一原stage差分别0/−.0014495431/+.0004626294；末两组真付终词集合完全不交但全过另一臂硬距离门，[末菜单原账](../evidence/validation/closed-loop-panel/al262-flux-ordinary-terminal-menus.tar.gz) 证不是最终选错。[跨程原生已归档父](../evidence/validation/closed-loop-panel/al262-flux-archived-pointwise.tar.gz) 较当时真实根低的另一整程父取用后固定stage+.00849571，10/10付末词必须逐日切换参考（单距峰17/14，逐日min10）；此父当时本次进程未见，不能作现实可用的单次整稿增益。压力图同状态实际备用父+2.123232至固定域全局峰28.30976，不保证普通图。[FrameSupportGrid自然运行](../evidence/validation/closed-loop-panel/al262-frame-support-grid-native.tar.gz) 8/8合法、CPU与墙均<5，固定压力状态/边数减约32×，普通整体涨幅尚未证实。

**7份待交，完整源均已同步 main：**
- [RefitQuotientHaven](../solvers/search-dynamics/RefitQuotientHaven.cpp)：原有 B Xs/Qg 修复特定新跨箭例，仍有反例；
- [D184HarborLedger](../solvers/search-dynamics/D184HarborLedger.cpp)、[RefitSplitEscrowInc](../solvers/search-dynamics/RefitSplitEscrowInc.cpp)；
- [AL262FluxForcedTail](../solvers/search-dynamics/AL262FluxForcedTail.cpp)、[AL262FluxShelfGuard](../solvers/search-dynamics/AL262FluxShelfGuard.cpp)：原既存终态付费遮蔽，分别固定双末状态及固定长尾；
- [CaravanDTBaseReference](../solvers/search-dynamics/caravan-quay/CaravanDTBaseReference.cpp)：既有冷/学价格引用消融，固定16组符号不统一；
- [AL262FrameSupportGrid](../solvers/search-dynamics/AL262FrameSupportGrid.cpp)：既有Frame精确位支持复用，普通时钟无已证稳定加速。
不是已提交，不能把本地分或自造峰写进官方成绩。

## 最终冲刺第二阶段独立谱系和预算风险

- [GaleHarborLedger 源](../solvers/search-dynamics/caravan-quay/GaleHarborLedger.cpp) #403055822 911.773（4500ms/56940KB）；[双原救援保留与48,891帧11字段原时钟等价证](../evidence/validation/closed-loop-panel/gale-full-retention-checkpoint-1920.tar.gz)，普通真五秒、严格60311、H10和D184实付。不宣称全图合法或已超原 GaleBarge 911.967。
- [BQuotientPrecision 源](../solvers/search-dynamics/BQuotientPrecision.cpp) #403055877 911.040（4421ms/25556KB），[独立旧B有界提前模块与精确同分子比较](../evidence/validation/closed-loop-panel/b-quotient-precision-checkpoint-1920.tar.gz)。三个约500物理任务固定高分域已证峰毫秒达到，旧B也可能到；旧BPriceJournal 911.003、BPriceHaven 910.902。真实线上非冠军提升；[固定大图认证](../evidence/validation/closed-loop-panel/b-late-global-lifted-certificate.tar.gz) 显示 RScope 在两个34分n495/n500正常退出超费，而旧B的受限证书能覆盖前者。R跨谱系复用原型首次使n495从0到已证唯一34.248849513，仍未完成源限和普通验证，n500仍超费。不能替换全域合法性证明。
- [AL262LateParityScope](../evidence/validation/closed-loop-panel/al262-late-parity-scope-official.tar.gz) #403054263 911.415；两严图 C=B−1，原5秒/边界和编译对照有证；A335 两实交905.930/905.936，不归因于单模块。新[AL原末态硬约束遮蔽](../evidence/validation/closed-loop-panel/al262-terminal-hard-core.tar.gz) 原C++ Loom不同末名、Flux同一末名两个既存h，原代理最高C=B+30000覆盖真付C=B−10000；固定证据已在自然初始至末态复现，新的FluxPaidTail仍待生产整稿编译与合法验证。不是新的通用求解器。
- [RangeSeal 八完整普通钟](../evidence/validation/closed-loop-panel/existing-native-range-seal-eight-all-query-readbacks.tar.gz) 16187038次原非零查询、逐扫25357043条关联边，各1,325,508核对字段及终词一致；线上911.503，不报涨分。
- 截至北京时间19:28 [官方受理清单](../evidence/validation/closed-loop-panel/own-submission-receipts.json)为27号，26个正分、1编译超时，最高912.081未超过912.247；最新两次均正常完成评测。

## 最终冲刺首阶段工程与合法性

- R 旧 V213Header 上线编译超时，调整既有编译 scope（未改变原业务 token）后的 [RefitScope 原证](../evidence/validation/closed-loop-panel/refit-scope-proof-final.tar.gz) #403039526 912.081，本轮暂最高；精确原 60311 等以固定域实证修复，并未证明通用可付。
- [严格同域合法性反例及原件](../evidence/validation/closed-loop-panel/pinned-domain-checkpoint-1721.tar.gz)：旧 H10 原 p8 同连续定日区间向右放宽窗口而保持末日固定，倒推强制原日占满，所有合法词与原费用、目标完全不变；原 C441、Scope 均可失付。已实交 [RefitPinnedLedger](../solvers/search-dynamics/RefitPinnedLedger.cpp) #403042168 911.918，修复左右一日扩窗但嵌套同域反例仍能归零。全支持位集沿用原 Frame 传入早期 Sweep 的 RefitSupportLedger #403043977 已实交，左右嵌套均付到精确 B，仍无通用保证。RefitDock 已确认相较原 C441 在自有 mini184-24-6913 上新增 981,794,825 超支（原 i1 可付，接枝移除）；撤出待交。其源保留作负证。
- AL262 独立旧谱系 [HeaderBoundary](../evidence/validation/closed-loop-panel/al262-header-boundary-receipts.tar.gz) #403038685 912.038；旧头文件前 pragma 范围导致静态比较调用，边界移动保持三个固定时钟轨迹，真实链控制扫描数 +37.5%。[FeeFirst 与其他阴性](../evidence/validation/closed-loop-panel/al262-stage-equivalence-and-cold.tar.gz) #403040702 911.707：紧费固定控制确实避免 232,692,778 次源级 W 读取，真实紧图扫描 +4.6%，但线上较低；PackedBoundary、SwapShift、FeeDet 只证等价、未证稳定提速。AL 与 A335 的 60311/60317 仍失付，原 Fray 六臂完成后亦失付；不能把它归结成时间切断或算术错。
- [TerminalGuard](../evidence/validation/closed-loop-panel/existing-native-terminal-guard-evidence.tar.gz) #403042799 911.646（4390ms、57736KB）；同一严格真分门先于纯合法检查，实际可写词仍完整验证。固定时钟 336→6 次检查，三自然控制全合法，两个整盘观测未证提速。CardIncident #403040099 911.934：实际删边后的旧访问数 204,782，新 7,401；旧原图 m 的 231,727 不是实际访问，行为逐字段核对仍等同。
- [当前官方回执](../evidence/validation/closed-loop-panel/own-submission-receipts.json) 与源码指纹才是分数事实；旧 14:00 段保持原样。首阶段没有刷新 912.247。
- [RefitDock 的相对回归证明](../evidence/validation/closed-loop-panel/refit-dock-relative-risk-checkpoint-1725.tar.gz) 双重实跑；[CardIncident 删后计数勘误](../evidence/validation/closed-loop-panel/existing-native-card-incidence-post-reduction-ERRATUM.tar.gz) 实付 2,961,169→123,482–123,668，旧原图计数只作原始证据。[AL Fray 固定前缀丢失](../evidence/validation/closed-loop-panel/al262-fray-prefix-loss.tar.gz)：两图十二个容量/方向对照都因价格宽度丢失已知可付词的必要剩余集，不是门限或截止；不否定其它可付词。

**结论。** 冻结至北京时间 2026-12-21 14:00。本人可核实交初测最高仍是 **CaravanQuayGale 912.247**；本轮最高 **AnchorPrice 912.016**，最后已核正分是 **PacketQuota 911.121**。三个不同源码、三个不同问题。912.247 能绑定到整稿，不能归给六块搬运；912.016 能绑定到一次报价复用实现，不能归给吞吐。没有终测分或 920 的证据。[当前八稿与待交原表](../evidence/validation/official-submissions/dec21-sprint-handoff.json)｜[六块因果复核](receipt-audit.md)

## 先选对证据

- 找旧版：`H`＝迁移前的不可变提交 `13952a25aa9d5c284e3cb578506b81bcdb2252ad`。[版本索引][versions]、[源码 SHA 表][hashes]、[STATE][state]、[RESULTS][results]、[首轮 REVIEW][initial]、[早期 DEEP_REVIEW][deep]。旧路径 `research/…` 应在 H 下读，不要在当前 main 搜不到就判丢失。V、D、A/B/R/M、Combo 的编号彼此独立。
- 找现行版：`C`＝`35e610152b5eba99b04094a976f1a09455f84a55`。[代码入口](../solvers/README.md) 留有 9 份历史整稿，其中 6 份与 H 的命名版本逐字相同；更多实交在主题目录或 `evidence/`。下文的 C441 是 [CaravanQuayGale 原件](../solvers/search-dynamics/caravan-quay/CaravanQuayGale.cpp) 的 **SHA-256 前缀**，不是版本序号。
- [模型与口径](../problem/MODEL.md)：硬预算约束整对先后费用，相邻质量／风险只看邻边。在同一非退化输入上用 log 目标比较真解；提案用的价格、松弛上界、固定原分和官方 25 点总分不能互换。
- 先问一句：是**已知答案能表示**、**真实运行触发并改变了终点**、**同预算配对**、还是**有官方 ID 的整稿总分**？四者不能代换。能证明的负结果也必须带上输入、状态与候选域。

## 从开赛到 C441：沿真正的转折读

|阶段／证据|真正进过什么程序|这个结果排除了什么、还没说明什么|
|---|---|---|
|[V1–V6][foundations]|从合法起点与退火，到 V3 有向指派／前缀构造、V4 联合选择重连、V4.1 单条长轨、V5 链上调度。883.184→885.838→895.471→898.892→900.868。|V1 原码重跑 884.676；V4 分数有记录，版本与线上展示源码未逐字绑定。V6 加紧预算引导反得 899.206。并非五个独立、单改动的效应。|
|[V7–V22.1][search]、[专项复核][extensions]|固定接缝两翼联合旋转 → 欠一条边后继续修 → 分岔后撤回 → 临时边租。按[实交旧表的源名／SHA][earlyonline]对[定名表][hashes]：**V7.1** #401923165 901.013；**V8.3** #401925644 903.267；**V9.1** #401927045 907.002；**V10.1** #401927890 908.591。再到 **V17.1** #401936172 909.618、**V21.1** #401938423 910.175、V22.1 #401982984 910.191。|能穿过中途的损失，不等于能穿过硬预算。V19/V20 的余集指纹错误允许父项与容量判定不相符；135 项旧例实际请求超出预定容量的索引，写前拦停，不是观测到内存破坏。V21 增加完整余集复核。V22.1 同一源换编译器又得 909.695。|
|[Round14][deep]、[Evo15][evo15]|[V29](../solvers/historical/CF2291A-Fusion-FourWay-Astra-V29.cpp) 四路融合，24,913 B、910.288；V37 把一组极紧压力从 12/24 提到 24/24；V44 双亲共同偏序重组，[V44.3](../solvers/historical/CF2291A-EvoX-Relay55-Astra-V44.3.cpp) 48,569 B、910.301。|V52 的 15,394 次局部最小割校验正确，866 次整搜没有直接刷新。V81→V84 的构造器 874.818→883.227，改善的是弱起点；V78 增大前缀换员，面对 V65 的 12 图×两轮总差 −0.515234。不能据此把某个扩域尺度当终值。|
|[R16：53 稿][r16]、[R17：44 稿][r17]|[V131](../solvers/historical/CF2291A-EvoX-Counterfactual-AstraE-V131.cpp) 携带非连续依赖跨链，#402211404 为 910.620；V166 让分支估值计入后续修复，#402246421 为 910.740。[V166.2](../solvers/historical/CF2291A-Fusion-SharedBounds-Codex-V166.2.cpp) 做边界复用，V166.3 再加冷启动保护，收尾 910.608。|跨链在三张多链图的 180 对中 113 胜；9,681 个批次有 615 个修后刷新，只有 133 个保留目标弧。V131 自身没有新历史单点最高。另加末端的 15,089 对：可行终局 150 好／80 差，但仅 7 次胜过更新后纪录，解码约多 18.5%；不是一切多标签的否证。V166.2 的 24 对固定工作量同轨，几何均值 1.041、仅 14 对更快；不代表普遍等价或赛时收益。V166.1/.2 的已知费用见证未消失；.3 过了指定的 11 例。|
|[D + 参数 Max][dot]|D3→D69 是独立重建。D74 采用共同偏序重组；D175 的位移压力 #402360214 = 911.306。D184 #402361051 = 910.905 从 **D109 而非 D175** 派生，修好两者失手的三张压力图。|同名参数不能代替有效代码：D74 的 `outerFeedback` 声明和赋值存在，但源中无消费者；实际接受率控制仍在。[参数审阅][max]逐项区分。D29 旧噪声表尾不足，D29safe 扩尾；编译超时的 D157 不是一次线上运行超时。|
|[A][a14]、[B][b48]、[M → A][m48]|A 的 AL262 #402412795 = 911.834，用条件名次费用下界调端口价格，**不是每条弧分别扣一次钱**。B 的 ProbePrice #402397191 = 911.497 用指派价格；AreaPairs #402403024 = 911.422 带成对修复。M 的 T489 经 A339→A341 实装，A341 #402592984 = 911.298；M 无单独实交。|AL262 对 AL255 两组 6+6 的本地总差 −0.21142，线上整稿差 +1.275。H14 的十个样本不能证明安全，[H21][a21]明确撤回判断：另一组锁预算只 1/12。B 的 n=48 反例超支 403,550；AreaPairs 在六张专项压力 6/6，对照 0/6。三种数字不是同一套图。A 的 202 个 ID 可按下方三期原账独立重建。|
|[R 离线 5h][off5]／[10h][off10]|V206 在指定 164 份压力和边界全合法；V209 在另 12 张恰额压力 0/12，[V213](../solvers/historical/CF2291A-Offline-RefitCurrent-Codex-V213.cpp) 为 12/12。V213/.1/214/215 各有 197 条压力回执，去重之后每稿 191 个输入。|该 R 线未实交。给定旧根或已知切口的秒级解码不含发现它们的代价；T77 在留出图上预测长时解的边更准，但 19 种收费干预无一胜过关闭。M 的 8 图 56 旧词扩到 231,880,421,743,943 条受限合法词，只见 7 个旧冠军及 T641：[既有池的边界](search-history.md)，不是全域上界。|
|[Combo10h][combo] → [六小时落地](../evidence/controlled-reconnection/landing-mechanisms/DECISION.md)|Combo 有 85 个逐一对上原码的 25/25 回执。SeamBlocks 911.917、CycleWeirFlex 911.916。随后 GaleBarge #402677798 = 911.967；两／三方补偿的实际程序和本地报价日志均有。|CycleWeirFlex 的同名撤回稿不是实交原件。24 个匹配现场×每处 4 臂，共 96 次合法运行；Flex 在这些现场无接管，相对旧筛的 5 胜／11 平／8 负只计这 24 个现场，不能把线上 +0.082 归给它。四父融合 48 图有 36 个真异源起点，入口 +0.06667，付同样 12M 工作后 −0.00330。独立 SHA 数、可编数、严格核验数、受理数分别计。|
|[12/19 C441](../solvers/search-dynamics/caravan-quay/RESULT.zh.md)|继承 GaleBarge，在原生刷新点提名最多六个互不重叠、内部保向的异长块，复核真实窗、先后、整数费用和真目标后才写回。#402832037 = **912.247/25**，4484 ms。|140 个微图中 139 个达到**受限**非线性最优。普通六图共 13 次写回，10 次能由当次提名的一块重现，占即时原分增量 79.28%。固定提名的构造例六块缺一不可；允许重提名且可买原地块则五块。不能把这个见证当普通成功率或整稿提分的原因。详见[单独反事实与原证据](receipt-audit.md)。|

## 从 C441 派生的实装，不是 31 个新搜索

[12/20 冻结回执目录](../evidence/validation/official-receipts) 有 9 个 ID；其中 3 个另有补判 JSON，不加算。该段最高 FXScoreReuse #402911708 为 911.942。SparseSync #402940586 为 911.481、4484 ms、站面内存 58,032 KB；对应[恢复后的正式回执](../evidence/validation/official-receipts/402940586.json)。**SparseGauge 是 12/21 的未交稿，不是这次实交。**

[12/21 正式汇总](../evidence/validation/official-submissions/dec21-sprint-handoff.json)里，按 ID 顺序为 ArenaRelease 911.032、PhaseOverlay 911.381、PacketSnapshot 911.166、LiveBounds 911.815、AnchorBounds 911.596、AnchorPrice **912.016**、LiveQuota **911.882**、PacketQuota **911.121**。[第一笔回执](../evidence/validation/official-submissions/dec21-402975171.json)及[第二笔回执](../evidence/validation/official-submissions/dec21-402975715.json)明确为 25/25；[后六笔](../evidence/validation/official-submissions/dec21-resumed-aggregate.json)仅有总分、时间和内存，没有 passed 字段，未独立核逐点。8 个受理与 23 个 `ready` 均能按 Git blob 逐份定位到[完整源码](../solvers/search-dynamics/caravan-quay)。这里的末次已核正分不是当轮最好；冻结的官方查看时间为北京 12/21 05:45:59。本复盘没有实时查询网站。来源、单位或口径不明时，不从一次分数或站面 ms 估算 CPU 或隐藏数据。

|过去已做、可复核的工程变化|证据边界|
|---|---|
|[PhaseOverlay](../evidence/validation/measured-resources/CaravanPhaseOverlay-evidence.tar.gz)，用不重叠的工作区生命周期复用地址；ELF 的 `.bss` 从 55,897,600 降至 47,574,528 B，恰少 **8,323,072 B**。|普通进程和固定工作诊断的 peak RSS 差方向相反。静态体积下降为真，常驻内存或线上增分未由它证明。|
|[AnchorPrice](../evidence/validation/measured-resources/c441-anchor-price-equivalence.tar.gz)，同一现有扫描组内复用原始价格格。固定 ordinary01 的 26,790,018 次原始值均与重新读取相同；[LiveBounds](../evidence/validation/measured-resources/c441-live-bounds-equivalence.tar.gz) 固定 269,304,776 次边界查询一致。|一个是组内原始格，一个是对当前前后件位置的实时极值。 [LiveBounds/AnchorBounds 联审](../evidence/validation/measured-resources/C441-LiveBounds-AnchorBounds-joint-audit.zh.md) 有六任务例推翻跨扫描复用见证；两份单稿回放不是组合回放。|
|[PacketQuota](../evidence/validation/measured-resources/CaravanPacketQuota-evidence.tar.gz) 一份 n=500 已存普通史，498,750 个事件的 21 个决策字段，另有 49,436 个时钟返回；[FolioPacket](../evidence/validation/measured-resources/CaravanFolioPacket-evidence.tar.gz) 只组合原有两份实现合同，未受理。|同一个外部时钟序列、同一确定执行下的复用合同，不等于自然计时同轨。一次 C441 [同一 ELF 复跑](../evidence/validation/measured-resources/same-elf-control-drift.tar.gz) 在 chain02 的原分差 +0.211580307，够让TerminalPay 与 TrueSave 相对基线的差各自改号；只有两张图，不是噪声上界。|
|[实际资源账](../evidence/validation/measured-resources/confirmed-process-cpu-part1.tar.gz) 分别有 85 个确定的运行/控制子进程 132.116468 CPU 秒、4 次编译 35.804661 CPU 秒。|167.921129 CPU 秒只是该证据包的去重下限，不是全队算力、自然时长或 token；[旧基线复用](../evidence/receipt-audit/equal-work/README.md) 有 12 个 0.401–1.222 毫秒的缓存命中，不是 12 次新的 4.2 秒整跑。|

## 该保留的负结果与真正没闭环的风险

1. **预算归零已有整稿反例，不只是怀疑。** [原进程收据](../evidence/validation/cold-fallback/current-60311-process-audit.tar.gz) 中，C441 原件在自造 60311（n=500、m=62）无参、正常退出、未触外限；排列／窗／DAG 可行，费用 **271,233,854 > 269,670,443，超 1,563,411**。CPU 4.524544 s、墙 4.557295 s；输出与历史 GaleBarge 同图逐字相等，双方不是同 ELF。历史 Gale 四图失败不能扩写为当前稿四图失败。两份已存在的 `C=B−1` 词证明有解，不证明程序曾保存任一词。[SP 范围证](../evidence/validation/cold-fallback/60311-sp-coverage-proof.zh.md)及 [i1 身份覆盖](../evidence/validation/cold-fallback/60311-i1-tie-coverage.zh.md)只排除了明确路径。当前源码末尾 `res=ak?bq::dz(ah):am` 的保底，不应被称为通用合法后备。未知是否曾产生但未交接的可付临时状态；若有，也未知它停在哪一层。普通图发生率、其他源码在该例的表现均未证。
2. **缓存并非只要终解相同即可。** [BoundRows 拒绝证据](../evidence/validation/measured-resources/boundrows-stale-snapshot-counterexample.tar.gz) 的四次固定工作复播终解和计数看似一致，实际 ordinary01 首次边界询问，旧快照仍含名 333，真实邻表已删除它。证实的是“同一邻表”断言为假；该次返回的整数是否不同没有证据。这份失败原型未实交，不是 LiveBounds 的同义词。
3. **固定族的封口可阻止重复工作。** 对相同 12 张普通图各两份成熟 Gale 根，[单一缺席前缀](../evidence/global-models/single-missing-prefix/RESULT.zh.md) 的 382,444,243 个完整报价、[双延迟日历](../evidence/global-models/two-deferred-calendar/RESULT.zh.md) 的 479,070,766 个，均以额外复核使 24/24 **该族**无合法严格改善；两族在 12 个较早根都各有 8 个改善。[双岸重定价](../evidence/global-models/shore-context-repricing/RESULTS.zh.md)在 103 个成熟域有 54 个非正上界；其余不是已证不行。[保护旧边的割](../evidence/controlled-reconnection/protected-bond-cut/RESULTS.zh.md) 有 2,289 个互异合法词，12 个成熟根无一超过原根。群体、成熟度和域一变，旧结论不能照搬。
4. **覆盖结果 ≠ 冷启动完整引擎。** [结构发现冻结页](../evidence/structural-discovery/handoff/STATUS.md)记录：两层能表示 145/145 个已知转变，一层仅 1/145；当时的 ForestBridge 原型未编译，不是可提交的改进。[肩债交接](../evidence/search-dynamics/shoulder-credit/FINAL-HINGE-AND-DEBT-MARKETS.zh.md)：CrossbillSpanSafe 只有一次普通图和一次 n=10 定向冷启动，不能把其他家族的局部或插桩复播改写成普通 5 s 整机结论。[两父预测](../evidence/search-dynamics/consensus-forecast/RESULTS.zh.md)的 36 个轮换只来自 12 张图，不是 36 项独立泛化证据。
5. **两个 Folio 问题要分开。** [不可变尾行](../evidence/validation/folio-cutoff/immutable-terminal-rows.tar.gz)的软钟能少读最多三行；五任务指定截断可错过 +1.528575 原分。[23 次自然截断补核](../evidence/validation/folio-cutoff/active-23-revalidated.tar.gz)没有证实正收益尾行及其当时可用 CPU；[17/18 个时钟的反查](../evidence/validation/folio-cutoff/clock-17-18-revalidated.tar.gz)中更优标签在先前合并已丢，不是尾行截断所致。未执行的 observer-plan 不是运行证据。

## 覆盖、重复与重查入口

[字节普查及回执集合指纹](../evidence/receipt-audit/solver-census-20261221.json)记录了两棵不可变树的**全部独立文件 `.cpp`／`.rs`**：C 为 538（`solvers/` 357，`evidence/` 181）；H 为 827（`research/solvers/` 288 个 C++、1 个 Rust，其他 538 个）。共 1,365 条路径、1,286 种不同源码字节。旧 289 稿逐项吻合版本 SHA 表。源码字节、树对象与长度普查全覆盖；机制语义审阅以本页指到的代表源码、档案与负例为界，**不是**逐行证明每个分支，更没拆尽全部压缩包、头文件或脚本。本次无新增求解器、候选、运行实验或竞赛提交。

- [冻结 catalog](../solvers/catalog.tsv) 的 **234** 行与路径、SHA 全吻合，未录 **123** 份当前 solver CPP；[同批回执](../solvers/official-receipts.tsv)是 **26 数据行加表头**，21 正分、3 编译超时、2 在该快照仍待判。`solvers/submitted/` 的 35 个 CPP 只覆盖这 26 行及 12/20 的 9 个；12/19 的 33 个源码中 10 个在 `evidence/`；12/21 的 8 个在主题目录。catalog 里也有 25 项明确标过其他硬失败，205 项空白不代表“无失败”。历史 25/25 不给已知反例免责。
- 为去重复，**只**统一 LF 并删整行 `#pragma GCC optimize/target`，不动其余文本：当前 357 个不同原件归成 309 种文本，41 个复数组共有 89 份源码。Chalk 家族五份仅差这些行，其中 ChalkTutor 编译超时，ChalkSwift 得 911.618；旧 V44.3 三个 pragma 版本初测 910.301／909.137／909.626。这里统计的是源码投影，不是二进制、运行路径或成绩等价。23 待交稿的 LF 均在 65,536 B 内；假设均改 CRLF，有 10 个超 19–332 B，而已受理的 PhaseOverlay、PacketQuota 在同一假设下也会超，所以不能把模拟字节数写成平台拒收。
- 机器表只声明 **13 个互不重叠的官方记录来源集合**：早期 6 表 226 号，D/Max 29、Combo10h 85、晚期四组 26/33/9/8，共 **416 个不同本人 ID → 415 种独立源 SHA**。其中 409 次有正分、5 次编译超时、2 次状态只到旧快照的待判。唯一重复源是两种编译器的 V22.1。**这不是全账号实交数**：A/B 等另有各自账，旧 V1–V4 还存在源码身份强度不同的记录；准备、受理、完测永不混数。这个索引不复制第二份逐稿看板。另按 [A/H35][a35ledger]、[H42 首冻][a42before]与[补列][a42after]、[H48 新号][a48ledger]得 **161+15+26 = 202 个 A 号**；AB321 的 906.112 是 H48 对旧号补判，不是第 203 份。202 个申报源码 SHA 中 **50** 个在 C/H 两棵树的松散 CPP/RS 中逐字匹配（16+8+26），其余 152 个不能据此判作丢失。[B/H28 清单][bledger]的 47 个数字 ID 中 46 个有分，ClosureSparse #402400979 在该表分栏为空；该表不含源 SHA。A、B 与上面 416 的 ID 不相交，故这组更宽的**档案 ID 清点至少 665**，不是 665 个独立源字节绑定，也不是全赛最终数。
- 另一处重复不是改名：[A/H42][a42after]明确 AB317 的单欠成员几何与 M/T227 独立重叠，AB317 另有多锚条件，不能当两次全新发现，也不应当成同一整稿。Rebuild 脚本、部件或历史收据未在目前主题页铺开时，先查 [旧证据包的寻址代码](../evidence/receipt-audit/archive.py)，不能由未展开断言已遗失。

[versions]: https://github.com/HuanHuanHuanFFF/ICPC-2026-Online-Challenge-2-powered-by-Huawei/blob/13952a25aa9d5c284e3cb578506b81bcdb2252ad/research/CF2291A_VERSIONS.md
[hashes]: https://github.com/HuanHuanHuanFFF/ICPC-2026-Online-Challenge-2-powered-by-Huawei/blob/13952a25aa9d5c284e3cb578506b81bcdb2252ad/research/CF2291A_versions.csv
[state]: https://github.com/HuanHuanHuanFFF/ICPC-2026-Online-Challenge-2-powered-by-Huawei/blob/13952a25aa9d5c284e3cb578506b81bcdb2252ad/research/CF2291A_STATE.md
[results]: https://github.com/HuanHuanHuanFFF/ICPC-2026-Online-Challenge-2-powered-by-Huawei/blob/13952a25aa9d5c284e3cb578506b81bcdb2252ad/research/CF2291A_RESULTS.md
[initial]: https://github.com/HuanHuanHuanFFF/ICPC-2026-Online-Challenge-2-powered-by-Huawei/blob/13952a25aa9d5c284e3cb578506b81bcdb2252ad/research/CF2291A_REVIEW.md
[deep]: https://github.com/HuanHuanHuanFFF/ICPC-2026-Online-Challenge-2-powered-by-Huawei/blob/13952a25aa9d5c284e3cb578506b81bcdb2252ad/research/CF2291A_DEEP_REVIEW.md
[foundations]: https://github.com/HuanHuanHuanFFF/ICPC-2026-Online-Challenge-2-powered-by-Huawei/blob/13952a25aa9d5c284e3cb578506b81bcdb2252ad/research/review/foundations.md
[search]: https://github.com/HuanHuanHuanFFF/ICPC-2026-Online-Challenge-2-powered-by-Huawei/blob/13952a25aa9d5c284e3cb578506b81bcdb2252ad/research/review/search.md
[extensions]: https://github.com/HuanHuanHuanFFF/ICPC-2026-Online-Challenge-2-powered-by-Huawei/blob/13952a25aa9d5c284e3cb578506b81bcdb2252ad/research/review/extensions.md
[evo15]: https://github.com/HuanHuanHuanFFF/ICPC-2026-Online-Challenge-2-powered-by-Huawei/blob/13952a25aa9d5c284e3cb578506b81bcdb2252ad/research/experiments/evo15/README.md
[r16]: https://github.com/HuanHuanHuanFFF/ICPC-2026-Online-Challenge-2-powered-by-Huawei/blob/13952a25aa9d5c284e3cb578506b81bcdb2252ad/research/experiments/r16/FINAL.md
[r17]: https://github.com/HuanHuanHuanFFF/ICPC-2026-Online-Challenge-2-powered-by-Huawei/blob/13952a25aa9d5c284e3cb578506b81bcdb2252ad/research/experiments/r17/FINAL.md
[dot]: https://github.com/HuanHuanHuanFFF/ICPC-2026-Online-Challenge-2-powered-by-Huawei/blob/13952a25aa9d5c284e3cb578506b81bcdb2252ad/research/experiments/dot-r01/persistent/CF2291A-Dot-6h-Review.md
[max]: https://github.com/HuanHuanHuanFFF/ICPC-2026-Online-Challenge-2-powered-by-Huawei/blob/13952a25aa9d5c284e3cb578506b81bcdb2252ad/research/experiments/dot-r01/max/STATUS.md
[a14]: https://github.com/HuanHuanHuanFFF/ICPC-2026-Online-Challenge-2-powered-by-Huawei/blob/13952a25aa9d5c284e3cb578506b81bcdb2252ad/research/experiments/dot-48h/A/H14-after/A-lead/reports/H14-review.md
[a21]: https://github.com/HuanHuanHuanFFF/ICPC-2026-Online-Challenge-2-powered-by-Huawei/blob/13952a25aa9d5c284e3cb578506b81bcdb2252ad/research/experiments/dot-48h/A/H21-after/A-lead/reports/H21-review.md
[a48]: https://github.com/HuanHuanHuanFFF/ICPC-2026-Online-Challenge-2-powered-by-Huawei/blob/13952a25aa9d5c284e3cb578506b81bcdb2252ad/research/experiments/dot-48h/A/H48-after/REVIEW-H48.md
[b48]: https://github.com/HuanHuanHuanFFF/ICPC-2026-Online-Challenge-2-powered-by-Huawei/blob/13952a25aa9d5c284e3cb578506b81bcdb2252ad/research/experiments/dot-48h/B/H48-after/H48_REVIEW.md
[m48]: https://github.com/HuanHuanHuanFFF/ICPC-2026-Online-Challenge-2-powered-by-Huawei/blob/13952a25aa9d5c284e3cb578506b81bcdb2252ad/research/experiments/dot-48h/M/H48-final/H48_SOURCE_AND_TRANSFER_LEDGER.md
[off5]: https://github.com/HuanHuanHuanFFF/ICPC-2026-Online-Challenge-2-powered-by-Huawei/blob/13952a25aa9d5c284e3cb578506b81bcdb2252ad/research/experiments/offline5h/H5.md
[off10]: https://github.com/HuanHuanHuanFFF/ICPC-2026-Online-Challenge-2-powered-by-Huawei/blob/13952a25aa9d5c284e3cb578506b81bcdb2252ad/research/experiments/offline10h/H10.md
[combo]: https://github.com/HuanHuanHuanFFF/ICPC-2026-Online-Challenge-2-powered-by-Huawei/blob/13952a25aa9d5c284e3cb578506b81bcdb2252ad/research/experiments/dot-48h/Combo10h/H10-final/README.md
[a35ledger]: https://github.com/HuanHuanHuanFFF/ICPC-2026-Online-Challenge-2-powered-by-Huawei/blob/13952a25aa9d5c284e3cb578506b81bcdb2252ad/research/experiments/dot-48h/A/H35-after/A-lead/candidates.csv
[a42before]: https://github.com/HuanHuanHuanFFF/ICPC-2026-Online-Challenge-2-powered-by-Huawei/blob/13952a25aa9d5c284e3cb578506b81bcdb2252ad/research/experiments/dot-48h/A/H42-before/A-lead/SOURCE-H42.md
[a42after]: https://github.com/HuanHuanHuanFFF/ICPC-2026-Online-Challenge-2-powered-by-Huawei/blob/13952a25aa9d5c284e3cb578506b81bcdb2252ad/research/experiments/dot-48h/A/H42-after/A-lead/REVIEW-H42.md
[a48ledger]: https://github.com/HuanHuanHuanFFF/ICPC-2026-Online-Challenge-2-powered-by-Huawei/blob/13952a25aa9d5c284e3cb578506b81bcdb2252ad/research/experiments/dot-48h/A/H48-after/H42-H48-RECEIPTS.md
[bledger]: https://github.com/HuanHuanHuanFFF/ICPC-2026-Online-Challenge-2-powered-by-Huawei/blob/13952a25aa9d5c284e3cb578506b81bcdb2252ad/research/experiments/dot-48h/B/H28-before/research/experiments/dot-b48/CANDIDATES.tsv
[earlyonline]: https://github.com/HuanHuanHuanFFF/ICPC-2026-Online-Challenge-2-powered-by-Huawei/blob/13952a25aa9d5c284e3cb578506b81bcdb2252ad/research/CF2291A_online.csv
