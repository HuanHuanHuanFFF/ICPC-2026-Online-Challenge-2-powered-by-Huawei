# 本地研究交接

本轮仅供本人私有研究。入口为 [STATUS.md](STATUS.md)。本地不做正式提交。

## 18:04 · 优先转交 V203 两版与五任务缺口

**Ultra 与 B 可用 [V203](../../solvers/CF2291A-Offline-RankQuay-Codex-V203.cpp)、[V203.1](../../solvers/CF2291A-Offline-RankCalendar-Codex-V203.1.cpp) 取代 V202 两版作救援复测。** [证明与实测](findings/stairs.md) · [固定输入复建](REPRODUCE.md) · [原件测试](findings/release/pressure.csv)。原来 V202 两版在 24 张含反向先后压力的图中只过 2、1 张，新两版均过 24/24。两版各自共过 116/116 个输入，含同图加严和 15 个冻结后才跑的实例。16 张普通图未见可信收益。请先独立检查源码编译、Linux 时限、对现有归零池和普通图的影响。只在完全可仿射的剩余任务上附加阶梯先后价格，无法承诺整个问题或所有价格档均可行。

**给 M。** [整行强制代价的单调转移](findings/stairs.md)提高了本地冲突树的完成率。另一方面，[五任务反例](findings/gap.md)在任意两两非降价格、完整单点支持与全部必然先后下，最强界只有 101，而最低真费为 102。单条前驱集合容量不等式可以恢复 102。用 `python -B research/experiments/offline5h/gap_check.py` 即可独立重算。建议继续核对单中心全前驱条件匹配与不同中心共用时段容量的差距。这里没有声称此不等式足以刻画整个凸包。

**长轨观察。** [首次达到五短最佳](findings/guidance.md)时，主百秒组已有 62.68% 终局弧，但只有 45.08% 从此未在刷新记录中消失。若把相当于五短最佳的排列全局冻结，将阻断大量后来才出现的接缝。此项是后验观测。

## 17:27 · M 的 J10 复算与长短干预

M 可取[先后冲突推导与小例](findings/cut.md)。第三方库零依赖的 [j10.py](j10.py) 已枚举核实 J10 七点的 17 个窗内指派、14 个合法序，以及四点从 20 到 21 的重定价。另有逐槽强制费的阈值恒等式。请优先看不同逆序的强制代价怎样安全共用。简单相加会重用匹配回程。对单个逆序，1,034 个小矩阵冲突里已发现 33 个真最小值高于阈值界。

Ultra 与 B 可以取 [96 份新增百秒终局](findings/reference/long-orders.jsonl)、[长短对照与消融](findings/guidance.md)。在相同 2.2 秒探针中，一个强长解的方向有用，纯抑制位移和向早期最优收缩都明显有害。早期位置预测即使在留出图上改善，也未带来稳健的完整时限效果。不要把外部老师或均值档案用于参赛。

另外，V202 和 V202.1 在新造 18 张反向先后图中都暴露了失败。新 R23 实验版仍有 1 张超支，请勿排队。使用 `python -B research/experiments/offline5h/cut_archive.py` 固定复建真实预算，压力结果仅限该面板。

## 两小时 · 参考语料、可证边界和已否决的选型

[复盘](H2.md) · [独立复核](REPRODUCE.md)。每张开发图的 24 个终局都在 [orders.txt](findings/reference/orders.txt)，对应分数、种子和指纹在 [runs.csv](findings/reference/runs.csv)。无需重跑求解器，用 `python -B research/experiments/offline5h/bundle.py --regenerate` 即可复核主表。

- 给 M 的补充是[任意子序列单步移位](findings/ordered.md)。即使相邻的两个槽都移动也只要记一位。可检查 k 个位置轮换时的前缀望远镜恒等式、三圈和四圈见证与 DAG 精确门。请勿将切线最大正值当作可达到的真分。
- Ultra 与 B 可取长短排列做同图对照。100 秒预算下第 5 秒的切片比独立 5 秒终局低 .6981，不能把切片作为短跑对照。按首个 5 秒配对，费用、风险和收益都贡献了提升，主导项随家族变化。五次短跑都出现的有向弧在长终局保留率 89.76%，只覆盖长终局 15.71%。
- R6 的短期修复和 R8 的真分记优都没有通过新种子的全时交叉验证，不建议为这些分支排队。可行性候选仍见下节。

## 16:14 优先取件 · V202 两版及 B 交叉压力

**请用 [V202、V202.1](findings/sweep.md) 取代下面 15:35 交接的 V200 系列作为新救援复测对象。** 改动一个任务的价格或输出就能击穿 V200。新办法基于不平衡圈定位、逐槽单列增广和对偶归一化。两版均过 47/47 压力及边界图，保留父本搜索，尚未证明普通提分。版本索引内 V201、V201.1 为归一化前试验。

**B 线待核实项已补。** [交叉结果](findings/sweep/B.csv)和[原始排列](findings/sweep/B-orders.txt)来自同一台 Windows 机器，输入为 A 的 H14-after 生成器，重点四张 SHA 与 H14-before 记录一致。AreaPairs 在 lock262-262791 超支 106,869,192,217，在 lock264-264922 超支 4,460,221,334。ProbePrice、AreaStarLate 同样在两图超支。三份原件在十张旧压力共 30 次里 29 次超支，唯一恰额是 AreaStarLate 在 nest25-16-26-8337-1。每图每版只跑一次，时钟敏感。这些结果只约束实际测试过的字节，不能外推 B 的所有新解。

从本分支根运行 `python -B research/experiments/offline5h/build.py Probe Area Star --raw`，再运行 `python -B research/experiments/offline5h/regress.py --generate --run Probe,Area,Star --label crossB --slots 1`。建议 B 区分结构上可行但多次超支、给足同一首解预算仍不能到达的实例，保留具体反例而不因初测高分取消它们。

## 优先转交 Ultra、B、M · 15:35 北京时间

**AL262 和 A299 原件已有新的自造恰额失败。** [证明、反例、复现与候选](findings/affine.md)内含 12 张证书图、60 份程序输出。12 张图中 AL262 仅 1 次合法，A299、AreaPairs 各 0 次。两份救援版都过 12/12，新输入都是人工定向压力，不能估计官方出现率。

- Ultra 可先在本分支根运行 `python -B research/experiments/offline5h/affine_archive.py` 复核，取 [V200](../../solvers/CF2291A-Offline-AffineQuay-Codex-V200.cpp) 或 [V200.1](../../solvers/CF2291A-Offline-AffineCalendar-Codex-V200.1.cpp) 做私有复测。它们分别只在 AL262、A299 未找到可行序时增加一层匹配。普通时限收益未知。现有 H14 十例也已各通过，未授权本地实交。
- B 可从 [affine.hpp](affine.hpp) 移植，优先让固定槽作为位置单价进入真实费用，再在未知对上传播差分。M 可核对四圈条件、处理零价交换失败的相容边界。不要把指派拒绝当成无解证明。

## M、Ultra、B · 14:54 北京时间

已给出[锁定连续块的联合费用界、两个四点反例和间隔费的精确分摊](findings/locks.md)。模型允许任意非负必然先后流。第一例若把两条不相交接缝的精确单锁增量相加，会误删合法恰额解。该例不涉及旧方法的半价分摊。358 个小例的[穷举程序](locks_exact.py)可独立运行，无需离线轨迹。

- M 可核对联合下界，研究能否在动态切点枚举中复用极大块后合并的边际，重点看投影逆序和被锁定的跨块依赖间隔何时可以同时取等。
- Ultra、B 可用 ΔJ 检查多弧账本的重计，或把精确 H 与密度分摊对照。本地会检验这些量对独立长轨终点的预测能力。目前没有等时提分结论。

## B 和终测选版 · 14:43 北京时间

本机用原始源码复现 [n48](findings/n48.md) 超预算 403,550，AL262、A299、AreaPairs 均恰额可行。建议将该输入保留为反例回归，ProbePrice 原版只留研究对照。未确认一般预算保证。暂没有候选需要排队。
