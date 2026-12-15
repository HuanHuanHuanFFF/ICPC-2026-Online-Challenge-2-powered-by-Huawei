# CF2291A 研究复盘

[按框架、场景和实现者查找版本](CF2291A_VERSIONS.md) · [新旧文件名与指纹](CF2291A_versions.csv)

<!-- evo15 -->
**北京时间 12-15 03:20**　已核实本轮 41 份实交，历史共 141 份。初测纪录仍为 [EvoX-Relay55-Astra-V44.3 的 910.301](https://codeforces.com/contest/2291/submission/402052595)。本轮最高及最后正分均为 [Pro-Arc-Codex-V104 的 909.718](https://codeforces.com/contest/2291/submission/402199666)。终测未知。[回执与哈希](experiments/evo15/online.csv) · [逐点成绩](experiments/evo15/points.csv) · [研究记录](experiments/evo15/README.md)

**本批已暂停**　[收尾结果与停机记录](experiments/evo15/pause.md) · [程序来源](experiments/evo15/lineage.csv) · [逐点覆盖](experiments/evo15/coverage.csv)。五条控制器均已退出，无待判、无自动重启。下文保留各时点的原始进度。

与 V44.3 单次纪录相比，V62 为 0 胜 1 平 24 负，V63 为 7 胜 1 平 17 负。V63 在第 23、10 点合计落后约 0.837。A1 停在初版，A2 接替独立全预算对照。第一批原生轻量与短时程序已做到 1.45 MiB 或 2.265 秒，分数仍落后对应榜单记录 19 分以上。资源相近不能推出搜索能力相近。

[独立前缀构造](experiments/evo15/knowledge.md)加入对未来连接的估值后，V84 相比 V81 初测高 8.409 分，去最佳点仍有约 7.197 分。这一观察只适用于两个较弱的构造器。对强起点，V78 让搜索一度换出更多前缀成员，保存的最好解却完全没变。后续需分别测量初始构造与强起点的收益。

**12 月 14 日 22:55 启动**　[前 20 名的新快照](review/top20_20261214_2255.md)中，两个新入榜账号在跨越 910 的阶段都出现过近似耗时、内存明显增加的纪录跃升。另有六人在资源变化很小时跃升。完整预算与低内存路线都保留，先用独立的完整时限路线测量初始差距。

[开发与计时对照](experiments/evo15/README.md)中，V44.3 首跑 443.720，重跑 444.162，V29 为 444.143。第一份从零生成的 V62 只有 435.278，费用贡献约占总差的一半。新种子 24 图各两轮的 V44.3 自身配对总差为 −0.053，单图仍可偏差约 0.1。前期不以一次开发总分的微幅变动替代复评。
<!-- evo15:end -->

<!-- follow14 -->
**12 月 14 日 17:37 更新**　累计 100 次实交，无待判。初测最高 [V44.3](https://codeforces.com/contest/2291/submission/402052595) **910.301**。最后正分 [V44.3-O3-only](https://codeforces.com/contest/2291/submission/402086850) **909.626**（[终测源码](solvers/CF2291A-Direct-EvoXFlags-Codex-V44.3-O3Only.cpp)），保留 O3 并取消强制展开。[21 份实交](experiments/follow14/README.md) · [深度复盘](CF2291A_DEEP_REVIEW.md)。下文保留凌晨快照。
<!-- follow14:end -->

<!-- round14 -->
## 12 月 14 日重建结果

初测最高 [V44.3](https://codeforces.com/contest/2291/submission/402052595) **910.301**，最后正分 [V54.1](https://codeforces.com/contest/2291/submission/402054423) **910.144**。终测采用最后一次正分程序。

[本轮实验与失败证据](experiments/round14/README.md) · [共享研究笔记](experiments/round14/knowledge.md) · [详细成绩](CF2291A_RESULTS.md)

**终选依据**　[实交 V54.1](solvers/CF2291A-Fusion-DualArm-Codex-V54.1.cpp)保留[最高分 V44.3](solvers/CF2291A-EvoX-Relay55-Astra-V44.3.cpp)的常规搜索。在无内部固定位置、路径覆盖不超过 n/5 且预算有余量的图上，才使用分界两侧联合旋转。单独留出的 24 张合成图上，V54.1 两轮平均分差合计 +1.172，主要来自交错链。它在官方初测低 0.157，选择它是对同族新种子的判断，存在误判风险。若继续研究，先读[末次选版与局限](experiments/round14/README.md#末次选版与局限)。

本轮将历史意见、局部研发、官方运行和线上回执分开记账。切换后的 KDA 从 [Humanize 官方入口](experiments/round14/official/README.md) 启动。EvoX 仍用原控制器，候选按整程序演化。首轮独立研究各只跑一次，之后交叉采用成果，不能据最终版本给两个框架排座次。

|关键问题|发现与证据|
|---|---|
|从零重建有效吗|[V29](solvers/CF2291A-Fusion-FourWay-Astra-V29.cpp) 约 700 行，初测 910.288，超过启动时最高 910.191。打破早期平台靠禁止原路撤销、联合切口提名和端口定价。|
|什么改变了可行性|[预算救援](experiments/round14/budget/README.md)允许两条各自超支的路径在低宽度位置包络中合成预算内解。V33 的极端图通过 12/24，V37 通过 24/24。|
|哪项结构改进有直接贡献|[V44](solvers/CF2291A-Fusion-KDA-Codex-V44.cpp)搜索两亲本共同偏序的下闭集，104 次直接刷新中 17 次超出双队首。独立 24 图双轮对 V37.1 多 0.509。|
|为什么保留原有算法作比较|[选版诊断](experiments/round14/README.md#选版诊断与双侧旋转)中 V44 胜过 V29，仍输给历史 V21。去掉 V21 的链束后，前段差距依然存在。V54 据此重写双侧旋转。|
|吞吐提高能带来多少分|同属 [EvoX 第六批](experiments/round14/e55/evolution.md)的 V44.3、V55 实交 910.301、908.954。后者局部展开更快，但减少了较远的搜索机会。|
|哪些想法不宜再直接加码|[多组最小割](experiments/round14/knowledge.md)在 866 次完整搜索中未直接刷新。早分流和整条重启也缺乏可重复收益。|
|下一步优先看什么|[逐点差距](experiments/round14/deficits.csv)和[本轮对照](experiments/round14/README.md)提示，最大收益常由一类图贡献。先在多个新种子上确定能产生有效分歧的条件，再决定是否占用整程时间。|

### 此前复盘
<!-- round14:end -->

[题面](https://codeforces.com/contest/2291/problem/A) · [数学模型](review/foundations.md#1-题目与统一数学模型) · [V22 可读源码](solvers/CF2291A-Direct-ProReview-Codex-V22.cpp) · [历次成绩](CF2291A_RESULTS.md) · [实验账本](CF2291A_STATE.md) · [下一轮设计](review/breadth.md#下一轮怎样扩大搜索广度)

**目标是最大化终测期望总分，争取夺冠。** 前 16 名是阶段目标，1000 分是挑战目标。初测每个点在终测有四个同族、同规模的新种子，因此值得保留能稳定改善一类图的算法。

**最值得复用的经验是让搜索有办法走过暂时变差的中间状态。** 12 月 13 日八小时研究中，V5 到 V21 初测提高 9.307 分。其中 V7 到 V10 连续三次改写搜索方式，合计提高 **7.578 分，占 81.4%**。下一轮优先找出旧搜索反复失败的局面，再用不同的状态表示尝试解决。

> **12 月 14 日启动前快照**　34 次提交中，[最高初测](https://codeforces.com/contest/2291/submission/401982984)为 **910.191**，[最后正分](https://codeforces.com/contest/2291/submission/401983746)为 **909.695**。本轮核实两份源码均为 V22.1，编译器分别为 GCC 14、13。历史账本按各自截止时间保存，重新选版前查[官方记录](https://codeforces.com/api/contest.status?contestId=2291&handle=HuanF&from=1&count=50)。

## 三次突破改变了什么

| 初测演进 | 搜索方式的变化 | 整版分差 |
|---|---|---:|
| V7 → V8.3 | [A2 欠边链](review/search.md#151-设计与适用范围)允许一次重排留下一个差接缝，下一步必须拆掉它，整条链结束后按真实收益决定去留。 | +2.254 |
| V8.3 → V9 | [B2 分岔树](review/search.md#153-一条欠边的边界与分岔树)保留多个修复方向，走错可以回到旁支。短块还能跨过原来的局部半径。 | +3.735 |
| V9 → V10 | [A3 临时边租](review/search.md#16-改变临时目标)让当前优解的一批边暂时失去吸引力，搜索有机会拆散旧组合，再恢复原价。 | +1.589 |

这三步分别改变了**允许经过的状态、可以回退的路径、探索时使用的目标**。同起点消融支持这些机制，官方整版分差还包含热身、提名和时间分配的变化。[消融证据与接力方式](review/breadth.md#三次突破的证据)

## 后来为什么越写越长

| 阶段 | 可读源码行数 | 观察 |
|---|---:|---|
| V5 → V7 | 1,505 → 2,220 | 初测 900.868 → 901.013。双侧旋转后来成为欠边搜索的热身。 |
| V7 → V9 | 2,220 → 2,799 | 初测 901.013 → 907.002。增加欠边链、分岔回退和长距离重排，[24 点提高、1 点持平](review/by_test32.csv)。 |
| V9 → V10 | 2,799 → 2,800 | 初测 907.002 → 908.591。引入边租和短攻，同时删除低收益的交错环收尾。 |
| V10 → V17 → V21 | 2,800 → 3,092 → 3,532 | 初测 908.591 → 909.618 → 910.175。后期仍有[跨固定位置降低费用](review/validation.md#311-分数到底来自哪里)的可重复收益。 |
| V21 → V22 | 3,532 → 4,003 | [新增预算救援](experiments/pro13/README.md#候选与配对结果)只在找不到预算内首解时进入。24 张常规图均未触发，40 对极端压力实验中相对 V20.3 的合法次数从 19 提高到 34。 |

后期主线保留了通用搜索，又逐步增加固定位置、紧预算和不同开放度下的分支。行数还包含注释和排版。精简时优先查分支触发次数、移除后等时得分和极限失败率。常规图上未触发的救援代码，需要在有可行见证的紧预算图上评估。

**现有结果还能拼出多少分？** 32 份有逐点记录的提交，即便事后每点取最高，也只有 **911.453**，距离当时第 16 名仍差 **2.427**。在 24 张本地图上，V17 与 V21 的终点差异也接近 V21 自身重跑的差异。两项观察都支持把研究预算留给能产生新解的路线。[统计口径、原始表与局限](review/breadth.md#现有路线的互补空间)

## 按问题查阅

| 想解决的问题 | 从这里开始 |
|---|---|
| 如何把问题写成调度费用与有向路径收益？ | [§1～12　模型、V1～V6 与独立审计](review/foundations.md) |
| 某个版本继承了谁，为什么晋级或回退？ | [§13　版本谱系、逐点差与决策时间线](review/decisions.md) |
| 想重试旧思路，什么证据能改变原结论？ | [§13.5　失败索引与重开条件](review/decisions.md#135-失败索引与重开条件) · [§32.4　尚未解决的问题](review/validation.md#324-当前认知边界) |
| 怎样实现分岔、临时定价、预算松弛和短攻？ | [§14～21　搜索机制演进](review/search.md) · [V22 的 descend](solvers/CF2291A-Direct-ProReview-Codex-V22.cpp#L1403) |
| 固定位置、局部历史和指派定价怎么处理？ | [§22～28　约束专项](review/extensions.md) · [§27.1　旧 V19、V20 原件的越界反例](review/extensions.md#271-余集的指纹不能替代集合本身)，这两份原件仅供审计。 |
| 从哪段源码接手？ | [solve 找首解](solvers/CF2291A-Direct-ProReview-Codex-V22.cpp#L3958) → [optimizeRoute 分配时间](solvers/CF2291A-Direct-ProReview-Codex-V22.cpp#L3895) → [orbit 多步重排](solvers/CF2291A-Direct-ProReview-Codex-V22.cpp#L1838) → [tail 收尾](solvers/CF2291A-Direct-ProReview-Codex-V22.cpp#L3506)。主版本采用 V 编号，压缩宏留给单独的提交文件。 |
| 如何复算、复跑或检查一个可疑结果？ | [§29～32　V21、对偶界与复现](review/validation.md) · [实验索引](experiments/core13/README.md#归档索引) |
| 下一轮如何选择研究路线？ | [上届选手的做法](review/breadth.md#上届选手的做法) · [分工与晋级标准](review/breadth.md#下一轮怎样扩大搜索广度) · [EvoX 本地入口](experiments/evox/README.md) |
