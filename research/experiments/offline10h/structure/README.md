# 结构线 · 哪些坏邻接可以补救

开发数据上的首选仍是 [S5 供需缺额修正](hall.hpp)，已经进入主控 [V207 与 V208](../publish.py)。它在普通数据的触发面很窄。其余分支分别检验了位置冲突、可变骨架、随机路径、整数时间价和第一步决策。所有分差都是本地合成输入上的逐图平均原分，不换算为线上分数。

| 问题 | 证据 | 解释边界 |
|---|---|---|
| 明显供需不均时能否避免高估可补救量 | [锁定门槛后的 18 图](fresh4-gate.csv) 中 9 图激活。对原版均值 +.083457，对同计算量置零组 +.079798。在全部 18 图上分别 +.053699、+.035975 | [原有 64 图](scope.csv) 的旧热身根只有 4 图触发，均为 blocky。真实启动位置受暖机时钟影响 |
| 是否单因时钟噪声或修复链变短而得分 | [相同根、种子与步数或链数](clock.csv) 分别为 +.087057、+.092353。空算和原版最终排列、随机数及计数相同 | 只在 4 张旧 blocky 上解释原因，不能扩大样本 |
| 端口可匹配时是否足以组成好路径 | [位置反例](position.md) 中 camouflage 顶点缺额只有 1，综合位置界要求至少 249 次低质连接。[孤立位置](certified.csv) 的六张大图可独立签发切线最优证书 | 未闭合不说明存在更好的排列 |
| 把任意多块分给骨架空隙能否破局 | [环流](circulation.md) 对给定的一元片段收益精确，能给暖根小幅增益。[尾段](network.csv) 单点半径 2 每图 6 次取优仅 +.000067 | 全对费有剩余项，终局多块获益罕见 |
| 把每个任务的访问质量约束为一，能否获得位置势 | [局部边熵](entropy.md) 的对偶有逐轮下降证明。[完整 4.52 秒](paid.csv) 与原版和同计算量置零比较分别 −.007009、−.007828 | 访问数期望为 1 不保证每条路径恰好访问一次 |
| 完整排列的邻接要价能否强化 | [位置与人数](lift.md) 将 64 个旧输入的平均证书余量从 3.121064 降低至 2.924034，[逐图复算](priced64.csv) 全通过 | 使用主控离线证书与切线参照，不能直接当独立求解器 |
| 最少知道多少就能改善一次决策 | [同根分叉](fork.md) 的 32,614 对第一步，预览次步无折扣的最佳直接补救，六步后续标签均值增 .08875σ，64 图均正 | 标签允许少亏，并非端到端付费分差 |

研究目的、控制与失败判据归入[路线记录](ROUTES.md)。生成与采样仅用于本地，不调用评测平台。父本是 H5 保留的 AL262，候选变换见 [compact.py](compact.py) 的 patch。作为插入段时使用 [hall.hpp](hall.hpp)，在父本 initW() 之后、Learn::init() 之前调用一次 fluxCredit()。读入原始标准输入，逻辑只依赖输入与当前计划，无随机数、GPU 或外部提示。实验脚本另加模式、时限、种子和诊断，不能直接提交。综合版需由主控另核版本、代码大小、全时净分与保护逻辑。

- [端口势与 Hall 证明](prices.md)说明为什么完整排列的估值差不变，哪些修复决策会改变。
- [位置错位反例和精确解](position.md)说明为什么基于端口的检测会看漏，以及假阳性、孤立槽的精确切线证书。
- [统计脚本](gate.py)把计价和空算按同图种子对齐，按图汇总，重采样按输入分组 10,000 次。自造输入的部分底图复用了同一组随机变量，区间只描述所见输入。

## 复验

在仓库根目录用 PowerShell，Python 3.11+ 和 NumPy，GCC 13.1。先按[上一轮复现方法](../../offline5h/REPRODUCE.md)恢复 dev 输入和 AL262 指针。profile、scope、matched_clock、network 及通过 network.states 复用暖根的分析依赖旧 ref 目录中的压缩轨迹。若缺少这些文件，重跑会得到新的时间片与哈希，不能替代原记录。结构线自行生成的输入及可执行文件保存在 build/cf2291/offline10h/structure。先在独立副本中复验，生成脚本会重新写同名表。

~~~powershell
$s = 'research/experiments/offline10h/structure'
python -B "$s/palette.py"
python -B "$s/compact.py"
python -B "$s/profile.py"
python -B "$s/panels.py"
python -B "$s/panels.py" fresh
python -B "$s/anchors.py"
python -B "$s/scope.py"
python -B "$s/anchor.py"
python -B "$s/anchor.py" replay
~~~

求解器成对试验使用多组输入，可能持续数十分钟。只在有评测预算时执行。CPU 使用按低优先级单核串行。若已存在同名结果，trials 核对源码与时限后复用。完整验证保留原失败，不剔除计时噪声。

~~~powershell
foreach ($label in 'port2','port4','flow2','hall4','anchored','fresh4') { python -B "$s/trials.py" $label }
python -B "$s/effects.py" port2 port4 flow2 hall4 anchored fresh4
python -B "$s/gate.py" hall4
python -B "$s/gate.py" fresh4
python -B "$s/regret.py"
python -B "$s/matched_clock.py"
python -B "$s/judge.py" replay
~~~

真实原版计时器使用 Windows clock() 墙钟。表中另记进程 CPU 时间和峰值工作集字节。以下各组可独立执行，唯有第二组的逐时价格需要主控 [p600](../port_model.py) 与 [priced64](../portfolio_gpu.py) 两套原始 npz，最后的 priced_probe 还需要第三组 counter 的数据。执行配对计时之前生成上面相应输入与 palette.csv。

~~~powershell
foreach ($op in 'network','coupon','entropy','nonback','edge_entropy') { python -B "$s/$op.py" }
foreach ($label in 'jump1','bright','entropy2','edge2','edge4') { python -B "$s/trials.py" $label }
python -B "$s/effects.py" jump1 bright entropy2 edge2 edge4
python -B "$s/paid.py"

foreach ($mode in 'tiny','eta','test','base','cross','stripe','pilot') { python -B "$s/lift.py" $mode }
python -B "$s/temporal_lift.py"

foreach ($op in 'counter','ahead','sparse_probe','freepeek','truncation') { python -B "$s/$op.py" }
python -B "$s/priced_probe.py"
foreach ($label in 'second2','second4') { python -B "$s/trials.py" $label }
python -B "$s/effects.py" second2 second4
python -B "$s/second_hold.py"
python -B "$s/preview.py" second2 second4
~~~

快速双预览、实际次步回退和[直接收集](salvage.md)分开核验。以下试验先运行普通 AL262，带 confirm 的试验依赖原件 V208 和生成链，入口也会核对 V208 文件 SHA。pairbench 和 flank 使用旧暖根和虚拟钟。confirm4 重新生成 16 张结构线开发图，其独立种子记录在 [输入表](confirm-input.csv)。

~~~powershell
python -B "$s/pairbench.py"
python -B "$s/trials.py" confirm4
python -B "$s/pair_confirm.py"
python -B "$s/effects.py" confirm4
python -B "$s/mixcost.py"
~~~

直接预览在相同候选上可以精确加速。[32 图 AL262](second-pay.csv) 相对原版 −.005894，[16 张独立 V208 图](confirm-pay.csv) 相对原版 +.004419，两个区间都跨零。机会口径影响判断。[根截断](truncation.csv)后，允许一次额外的零增益选择，把 S25 的 +.08875σ 压到 +.00780σ。直接越过根的机会值得单独算，不能按曝光增量推算总分。

[真实扫描的收集器](salvage.hpp)有可证明的跳过条件。仅对已经通过预算与旧缝账龄的三切和单项交换检查，64 图两处旧根计 324,468,347 次直接核对，守卫只放行 26,579 次，无遗漏。本地固定步数核验的详细口径与额外补扫见[上界与计量定义](salvage.md)。对时间与真实改进必须另作检查。

~~~powershell
python -B "$s/salvage.py"
python -B "$s/trials.py" salvage2
python -B "$s/effects.py" salvage2
python -B "$s/opportunity.py" salvage2
~~~

[单枢轴完整边界](flank.py)从同一对候选检查双路直接值、提前终止判断和实际费用。[额外补扫](omitted.py)需要刚刚生成的 salvage.csv，并核对原轨迹的 17 个计数与两份结果。用 [opportunity.py](opportunity.py) 汇总实际第二步和专项图。

~~~powershell
python -B "$s/flank.py"
python -B "$s/omitted.py"
foreach ($label in 'free2','focus4') {
  python -B "$s/trials.py" $label
  python -B "$s/effects.py" $label
  python -B "$s/opportunity.py" $label
}
python -B "$s/audit.py" --orders
~~~

[S30 直接借原回退](free2-pay.csv)的四种方案均未在短时验证提高均分。[S34 旁收](salvage2-pay.csv)被动留档相对原版 +.004166，8 胜 8 负，去最佳图转负。采用链起点阈值并允许链尾择优 −.007464。S37 补扫同一档跨度内已被两个端口门槛过滤的旋转，额外通过预算与旧缝检查约 6.59 亿次。截止时比已扫描集合上限还高的仅 1/128 个状态。[逐根原值](omitted.csv)可用于决定额外计算是否值得。该诊断允许旁收，未尝试让省略的候选进入未来链条。

本目录的 [audit.py](audit.py) 默认核对文档链接、Python 语法、冻结内核 SHA、运行存档和哈希对应关系。加 --orders 依赖本机逐轮 JSON 与原始输入，会重新计分全部归档有效解。仅有仓库表格时可独立使用 [paid.py](paid.py)、[gate.py](gate.py) 与 [opportunity.py](opportunity.py) 的统计，不会因此产生新的配对测量。

[按旧 Hall 缺额分组的 9 图复核](focus4-pay.csv)对 V208 原版 +.007030，对照做不改选 −.008658，后者仅 1 胜 8 负。故首步双预览既不作为普适机制，也不跟随 S5 一起自动启用。S34 的单次旁收仍适合轨迹分析，在上述短时数据上没有稳定净增益。S35 的 [独立编译对照入口](distilled.py) 因 S34 第三组不满足原定初筛条件而没跑计分。

### 从生成器复现独立扫描器

[双路选择](pair_release.py)与 [被动旁收](collect.py) 各自从原件 V208 展开，生成候选放在 build/cf2291/offline10h/structure 中，标准输入、单线程 CPU。两者都是机制验证件，均未进入主版本。生成时核对按 CRLF 计的大小、预处理标记与优化汇编，摘要存入本目录对应的 build 表。单次标准输入试跑只检验自给、合法和实际时间。

~~~powershell
python -B "$s/pair_release.py" 1 asm
python -B "$s/release_check.py" pair 1
python -B "$s/collect.py" 1 asm
python -B "$s/release_check.py" collect 1
~~~
