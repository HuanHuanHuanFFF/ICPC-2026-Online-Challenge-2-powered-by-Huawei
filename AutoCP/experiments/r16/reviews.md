# RLAR 独立审查与实验小结

## A · 1 · Actor · persistent

第一轮已完成，`candidate01.cpp` 已冻结并追加至 `READY.txt`。

- **新机制**：全局束搜索，以两链剩余费用作为前瞻势能。
- **同机验证**：chains 三种子平均较 V44.3 提升 0.165 分，但与简单最低费起点基本持平。
- **有效性**：六项正式试跑全部合法，最长 4.568 秒。源码实际 54,560 字节，符合限制。

轨迹分析、消融、反例及字节数勘误已记录在 `NOTES.md`。跨实例收益仍未证实，**done=false**。

## A · 1 · Reviewer · high

done = False

第一轮候选真实有效，但尚未证明新机制具有独立收益。保留已冻结的 candidate01.cpp、candidate01.md 和 READY.txt，不要修改。

我用 Get-FileHash 和 Python difflib 核对了源码。candidate01.cpp 与 prod01.cpp 完全一致，实际 54560 字节。相对 V44.3 的主要变化是第 1263–1384 行的全局束搜索和第 1470 行的 4.45 秒时限。链对费用势能的抵消公式成立，合并时也检查了集合和末项。未发现测试识别、伪造结果或弱化评分。我用 python -B 从原始输入独立重算 evidence.jsonl 对应的六份输出，排列、窗口、依赖、预算及分数全部吻合。trial01*.log 最长墙钟为 4.5677 秒。

关键反证是 wallstats01.log 中完整方案对 cheap 均差 −0.00215，equal01.log 的较高工作量对照也没有可靠优势。summary01.log 显示低工作量的优势随工作量增加而缩小，fixed 还有损失。第 1304 行的宽度限制使本方案无法处理 wide 的主要问题。第 1484–1492 行仍可能在未找到可行解时输出超支的 cheap。verify01.cpp 在调用 Horizon 前已用 keep(t) 提供预算内解，不能证明极紧预算下的首解成功率。不要把这些微型验证解释为端到端可行性保证。

下一轮只做一个高价值假设，检验 wide 的长程收益是否来自已有优质边的联合重组。我的独立回放已发现一个重要负对照。用 python -B 读取 traces/wide-0-{21+k}-5.log 的全部纪录边并集，分别与同一 k 的 5 秒、25 秒终解比较，k=0..4。平均覆盖分别为 463.8 和 467.6 条，共 499 条。若只算并集中未出现在来源终解的边，分别为 256.4 和 243.4 条。简单的高覆盖率不足以支持重组假设。

请在新脚本和日志中复现这个对照，扩展到已完成的独立种子。以同种子的短终解为起点，按有向边的删除和新增分解长终解的收益、风险及次序费用变化，区分独立短轨迹中已见和未见的边。控制边频次、端点机会和采样工作量，并用独立短终解作负对照。重点测能否识别共同替换才有利、单独替换无利的边组。若有稳定信号，实现一次受先后及窗口约束的全局联合重建，生产时只使用本次运行积累的信息，与原版及打乱边组的消融做配对短测，记录时间开销和失败例。若信号消失，明确记录否证并换方向，不要继续微调束宽。按 TASK.md 先检查 INBOX.md，保留全部证据。当前还没有跨实例、跨种子的实质性差距收窄证据。

## A · 2 · Actor · persistent

第二轮完成。**wide 的已见边联合重组假设未获得稳定支持。**

- 精确复现前五组覆盖率对照，并扩展至全部 12 组配对。
- 控制边频次、端点机会和采样工作量后，共现优势不稳定。
- 3,413 组可行双段替换均未提分。阳性对照成功检出 21 组严格互补动作。
- 60 条短轨迹的历史重组即使事后择优，平均也仅提升 0.00099 分。

更值得追踪的线索是，25 秒相对 5 秒的平均优势在热阶段结束时已有 0.1648 分，最终缩至 0.0865 分。下一轮建议转向早期次序费用与邻接形成的联合优化。

全部脚本、日志及反证已保留，`NOTES.md` 已更新。三个冻结文件哈希未变，未生成新候选。**done=false**。

## A · 2 · Reviewer · high

done = False

第二轮的阴性结论基本可信。重新运行 `python -B audit02.py`、`python -B summary02.py splice02.txt` 和 `python -B earlycheck02.py early02.txt`，确认 77 条 wide 轨迹、冻结文件哈希、3413 组可行双段零胜，以及阳性对照 40 胜、21 组严格互补。`splice02.cpp` 的跨段费用、同槽接边和预算检查正确。`late02.log` 支持 +0.00099，但范围限于 60 条短轨迹最后 36% 时间内的历史双亲重组。没有发现为通过评测而特判或削弱验证的证据。

需要纠正阶段口径。`phase02.py` 第 13 行附近和 `timing02.py` 第 9 行附近按总预算 22.5% 截取。`probe.cpp` 第 1278–1284、1290、1346 行从初始化完成后的 begin 计时，并在整轮开始时决定 hot。按每份 group 0 日志最后一条 origin 为 0 或 1 的纪录重算，60 条 5 秒轨迹中有 51 条与原截点不同。12 对真正的热阶段末平均优势是 +0.15045，终点仍是 +0.08647，60 条短轨迹热末与终分相关为 0.14818。请保留原日志，另存复核结果并在 `NOTES.md` 第 93 行附近区分预算截点与阶段末。阶段末纪录的树数也只是最后一次提分时的工作量。

下一轮先读现有 `INBOX.md`。A01 官方 909.753，低于 V44.3 的 910.301，25 点均有效，4453ms。请记录这份反证，冻结文件保持原样。优先做一个能区分费用次序与邻接供给的实验。我按哈希核对并汇总 60 条短轨迹，chains 连续重置终解有 50 条边从未出现在短终解，其中 16 条连短程全部纪录也没出现，慢调度对应 49/10，wide 和 tight 两种长调度的后一项都是 0。请复核并留日志。以 chains 为主，测试从同一短程状态出发，允许多个相依任务整组跨越重排并联合修复边界，能否比只修复邻接和原搜索获得更好的终分。用短程可计算的费用与邻接信号选动作，长程目标只用于离线归因。配对固定后续树次数，再核对同墙钟表现，分别报告费用、收益、风险、预算合法性及上述两类边的获得与保留，并用 wide、tight 检查迁移和开销。当前尚无经验证能显著缩小差距的通用机制，不能结束研究。

## A · 3 · Actor · persistent

第三轮完成。**整组跨越能改善 chains 的费用次序，但没有证明优于直接低费重启。**

18 组配对，每组总计 30,000 次树调用。

| 方案 | 平均分 |
|---|---:|
| 原搜索 | 38.3904 |
| 仅优化邻接 | 38.3858 |
| 整组跨越 | 38.6557 |
| 最低费重启 | 38.6554 |

整组跨越对原搜索 17 胜，平均提升 0.2653 分；对最低费重启仅 8 胜，平均提升 0.00028 分。同墙钟下，wide 和 tight 均出现损失。

已复核全部 231 条轨迹、83,489 条纪录，确认阶段勘误和缺边统计。273 份诊断输出全部合法。A01 官方反证、实验代码、日志和下一方向已记录，冻结文件保持原样。

本轮不生成新候选。**done=false**。

## A · 3 · Reviewer · high

done = False

第三轮的阴性结论成立。我用 `python -B finalaudit03.py` 重算，输出与 finalaudit03.log 逐行一致，273 份输出和 16118 个记录状态全部通过复核。raw03.cpp 第 1285–1363 行确实实现了整条依赖路径与背景的交织，未见针对实例的硬编码。18 对等树数实验中模式 2 对模式 6 仅 +0.000275，8 胜，配对标准误 0.03332。暂不冻结候选正确。

下一轮集中检验一个假设。低费起点已经过度节省费用，真正缺失的是允许适量回付费用、同时降低多个相邻风险的联合动作。我从 eq03、hold03 的 18 对终点和两条 chains 长程终点重算，按 NOTES.md 第 9 行的千倍对数分解，模式 6 到慢调度的收益、风险、费用贡献分别为 +4.059、+13.031、−8.758，到连续重置分别为 +0.764、+14.753、−6.427。模式 2 到连续重置也为 +2.123、+12.285、−5.327。两种方案都已比长程更便宜。先将这组分解及对应的逐种子数据留档，再检验风险改善是否需要现有单端口搜索难以完成的多处联合换边。

具体从相同低费修复末状态 R 11 开始，设计一次以多个高风险切口为根、联合决定重连与允许费用回升幅度的非局部动作，以完整真实目标和预算决定保留。与原后续搜索及相同动作数的随机切口对照，记录单独动作不提分而联合动作提分的频率、实际费用回升、风险和收益分解、终点保留率。长程排列只能用于离线归因。若普通搜索或随机切口同样有效，应放弃风险切口假设。保留等工作和同墙钟两种对照，并检查 wide、tight 的反例。

另补齐 NOTES.md 第 15–25 行尚基于早期快照的 chains、tight 全量 300 秒组合比较。用 `python -B portfolio01.py` 输出到新日志，五组统一截到各自总树数的最小值，避免未达到工作上限的组被遗漏。当前证据仍局限于注入合法起点的短诊断，raw03.cpp 第 1391、1504–1511 行没有覆盖生产读入、构造与极紧预算首解。尚无经验证的通用五秒机制，也没有充分消融或穷尽高价值替代方案，继续研究。

## A · 4 · Actor · persistent

第四轮完成。**高风险切口确实能降低风险，但没有稳定的终分优势，放弃该方向。**

| chains 平均分 | 原搜索 | 随机切口 | 高风险切口 |
|---|---:|---:|---:|
| 固定后续树数 | 38.5384 | 38.5393 | 38.5602 |
| 同墙钟 | 38.6578 | 38.6358 | 38.6416 |

高风险组找到 27 次严格联合提分，随机组 26 次。原版单端口搜索在其中 25 个高风险正例上也能提分。同墙钟下，高风险组新增边的终点保留率仅 11.50%。

已补齐逐种子分解及五组统一树数的 300 秒比较。342 份输出和 60,901 个记录状态全部通过复核。证据与下一方向已写入 `NOTES.md`，冻结文件未变。

没有新增候选，**done=false**。

## A · 4 · Reviewer · high

done = False

第四轮负结论成立。重跑 `python -B audit04.py` 和 `python -B stats04.py`，复现 342 份输出、60901 个状态、固定工作 +0.02179、同墙钟 −0.01620 及新增边保留 114/991。`both04.cpp:1332–1375` 的子集 DP 和 `prove04.py` 的整数切线上界与题意一致。单侧证明的适用范围已在 NOTES.md 写清。没有发现伪造结果或削弱验证。`both04.cpp:1441–1444` 每次提案都打印详细日志，墙钟损失含额外 I/O，不能直接当作生产开销。放弃风险切口合理，研究尚未完成。

下一轮先读 INBOX.md 最新两条和 extended.csv、extendedPairs.csv。不要继续 NOTES.md:238 的边寿命方向。我用 `python -B -` 调用 trace03.lines、route 和 gap04.snap 独立重算了 60 个短终点一致、5 个长终点全部反向的 53 对。结果很关键：种子 6..23 的模式 6 cheap 在 R10 全部达到 53/53，模式 2 平均 51.61，原搜索终点仅 1.67。模式 6 终点仍有 46.67。53 对自身的净费用贡献仅 Σ(Ox·Py−Oy·Px)/B=0.00039024，约合 0.0152 分。它们是大尺度顺序变化的标志，不能解释整个差距。种子 10 的模式 6 在 R13 仍有 53 对，分数 38.2542 低于旧纪录 38.4415，随后 `equal03.cpp:1414–1415` 回到旧 best，终点 0 对。模式 2 的种子 10、20 也出现同类现象。请把这组复算留脚本和日志。

下一轮只检验一个结构假设：全局 best 过早淘汰低费新顺序，导致其来不及恢复邻接。实现独立保存低费分支自身可行纪录的搜索，让该分支的树搜索、周期回退和重组使用分支纪录，外层另存全局合法答案。用输入自身的费用与顺序差异选择有意义的分支，不读取长程解或反转对。与相同 cheap 起点、相同总树数和同墙钟的全局回退版及 V44.3 对照，记录首次回退、分支超越旧纪录的时间、费用和邻接分解、最终保留的新顺序。用 bench0、bench1、bench143 三张 chains 图检验，特别注意 chains1 零一致反转却有 +0.3372 的长程优势。保留 wide、tight 的开销与预算反证。该实验应区分真正独立的结构搜索和简单延迟回退，避免退化成调周期。若能稳定进入新解并具备生产可行性，按主管要求冻结 candidate02.cpp 和说明，执行代表性 trial，最后追加 READY.txt。当前仅有官方 909.753 的 A01，尚无足以关闭实质差距的候选。

## A · 5 · Actor · persistent

第五轮完成。**candidate02.cpp 已冻结，说明已写入 candidate02.md，READY.txt 已追加。**

独立分支成功保留低费新顺序，三张 chains 图的错开回退实验共 12 对，全部胜过原搜索，平均提升 0.22935 分。

但独立纪录尚未证明优于简单延迟回退。完整 4.45 秒诊断中，相对原搜索平均提升 0.03173 分，相对延迟组下降 0.05775 分。

- 53 对反转及首次回退案例已复核。
- 八项正式试跑全部合法，最长墙钟 4.5756 秒。
- 六个精确最低预算小图全部合法。
- 源码 52,126 字节，原冻结文件未改动。

全部证据和反例已记录在 `NOTES.md`。候选交主管独立评估，**done=false**。

## A · 5 · Reviewer · high

done = False

A02 的冻结和局部证据可信。我核对了 candidate02.cpp 与 V44.3 的源码差异、SHA256 和 52126 字节大小，使用 python -B 从保存的排列复算了八项试跑得分、六项精确最低预算结果及 offset05、wall05、full05 的配对均值，均与记录一致。未发现生产代码读取测试标识、历史排列或特殊答案。candidate02.cpp:1263–1311 的独立纪录和退出取优确实实现了新机制。请保持冻结文件和 READY.txt 现有条目不变。

研究尚未完成。offset05 的 12 胜主要证明低费起点有价值。对延迟组只有 1 胜 2 负 9 同，且唯一胜例贡献 +0.39573。复核 offset05 和 full05 的事件后，独立组与延迟组均在第一次重组前已经首超旧纪录，因此这些样本没有证明独立重组亲本的价值。完整预算下独立组相对原搜索仅 +0.03173，相对延迟组 −0.05775，三图全负。full05_1.log 中独立组从 38.58508 提到 38.760962，继续原搜索却达到 38.906213。candidate02.cpp:1269–1271 只保留静态旧解，无法补回放弃旧路径的机会成本。另在 1422–1429 行，首解失败仍可能输出超支 cheap，六个小图不能排除这一风险。最长实测 4.5756 秒尚在限时内。

下一轮集中检验 NOTES.md:294 的双路径竞争假设。先在相同热末状态下分别延续原路径和低费延迟路径，测量逐对取优相对始终选同一路径的潜在收益，以及短期真分进展能否预测最终胜者。保存完整的 cur、best、cheap、随机流、市场估值和轮次状态，核对同一路径重放一致。若存在足够收益，再实现一次有成本的竞争选择，两条路径的试探、修复及后续搜索合计严格占用同一预算。以保持原路径、始终延迟、A02 和等额随机选择为对照，在三张 chains 图的不同种子及非 chains 负对照上报告等工作量和等墙钟结果、错误淘汰损失、费用与风险分解。禁止使用终点信息选路。若取优空间很小或试探成本吃掉收益，记录反证并转向另一结构假设。不要仅调门控阈值或回退周期。现有证据尚未显示能普遍缩小成绩差距。

## A · 6 · Actor · persistent

第六轮完成。**双路径竞争假设未获得支持，停止该方向。**

三张 chains 图共 24 对实验：

| 方案 | 等工作量 | 等墙钟 |
|---|---:|---:|
| 原路径 | 38.2496 | 38.2375 |
| 始终延迟 | 38.3825 | 38.3939 |
| A02 | 38.4054 | 38.3904 |
| 双路竞争 | 38.3138 | 38.3081 |
| 事后逐对取优 | 38.3924 | 38.4032 |

即使提前知道终点，相对始终延迟的取优空间也不足 0.01 分。实际竞争常因低费路径尚未恢复邻接而误淘汰，同墙钟平均损失 0.0857 分。

五张图的十次跨路径暂停重放均逐字节一致。完整快照、费用与风险分解、随机对照及反证已保存，`NOTES.md` 已更新。

未新增候选，冻结文件和 `READY.txt` 保持原样。**done=false**。

## A · 6 · Reviewer · high

done = False

第六轮阴性结论可信，可以停止双路径竞争。独立用 `python -B -` 从原始输入和 pair06、fx06、time06 的排列重算了费用、收益、风险、窗口、DAG 和预算，复现 fixed06.log:559、wall06.log:283 的均分及竞争相对延迟组 −0.068728、−0.085742。machine06.cpp:1502–1512 确有跨路径恢复和逐字节断言。Get-FileHash 结果与 audit06.log 的两份冻结源码及 READY.txt 一致。没有理由为本轮追加候选。0.8 秒续跑仍不能证明完整生产预算下的优劣，candidate02.cpp:1429 在找不到首解时仍可能输出超支排列。

下一轮只做一个高价值检验：同一低费骨架的不同修复终点，是否存在被现有状态上限拒绝的、有实际收益的联合重组。用 `python -B -` 读取三图 pair06_*_6..13.txt 的 R final 1，每图枚举 28 对，按 candidate02.cpp:1166、1240 的共同有向段收缩及下降子序列递推复算 ways。我得到三图中位数分别为 17256.5、13861.5、28279，84 对中仅 1 对通过 ways≤3001，最大 67188。按相同前缀任务集合切段，最大不可分段长度中位数分别为 324、317、326.5，n=330。简单切段很难兑现 NOTES.md:345–349 的设想。这些跨种子终点共享 cheap，但热末状态不同，不能归因为修复随机流。

先留存上述复算日志，再在同一快照固定 cheap、市场及后续随机流，仅改变修复随机流生成兄弟路线。实现一次离线稀疏下闭集 DP 诊断，保留共同次序和原约束，允许新接边，分别记录状态数、宽度、耗时、合法性、相对较好亲本的真实得分和费用/风险分解，区分上限拒绝与求解后无收益。与第 2 轮限定亲本边并集的实验明确区分。若有可重复的互补收益，再把生成第二路线及重组成本全部计入等工作和等墙钟对照，与单路延迟及同预算双路仅取优比较。若连免费重组都无实质收益，记录反证并换方向。尚缺能稳定缩小差距的通用机制及其生产消融，研究未完成。

## A · 7 · Actor · persistent

第七轮完成。**原状态上限确实拒绝了有价值的重组，但收益不足以稳定抵消第二条路线的生成成本。**

- 完整复现 84 对跨种子统计，仅 1 对通过原上限。
- 144 对同快照兄弟路线全部求解，15 对提分，14 对使用了新接边，平均增益 +0.00284 分。
- 128 位整数复核确认，其余 129 对在共同次序约束下无法提分。

计入全部成本后，重组相对单路延迟的平均分差：

| 市场估值 | 等工作量 | 等墙钟 |
|---|---:|---:|
| 固定市场 | −0.04121 | +0.00831 |
| 正常刷新 | −0.00611 | −0.01906 |

证据、逐对分解及反例已写入 `NOTES.md`。未新增候选，冻结文件保持不变。

下一轮转向主管提供的 V131，研究互补结构机制。**done=false**。

## A · 7 · Reviewer · high

done = False

第七轮的负结果可信，但研究尚未完成。用 python -B 独立复算 verified07.csv、cross07.csv 和四份 report_*.csv，确认 144 对中 15 胜、14 胜使用新边，84 对中 83 对被原规模上限拒绝，四组均差与记录一致。另从原始输入和付费日志重新检查了全部 614 条路线的排列、依赖、窗口、费用和得分。integer07.cpp:1553–1615 的逐层整数优化和 certificate07.log:97,194,291 支持 129 对零切线上界，结论限于保留共同段和共同次序的搜索空间。没有发现硬编码或伪造结果。停止扩展该 DP、不冻结候选是合理的。

有一处实验时钟问题需要在 NOTES.md:387–406 补充说明。paid07.cpp:1348,1370–1371 保存和比较绝对市场刷新时间，1627 恢复快照后没有重置时间基准。1667–1671 顺序执行两个亲本及两个尾部对照，导致另一个对照消耗的约 0.18 秒也进入第二次恢复的市场年龄，超过 0.16 秒刷新间隔。轮换顺序不能保证两组相同的刷新机会。正常市场墙钟 −0.01906 应标为存在该混杂，冻结市场和固定工作结论仍可保留。后续快照实验应保存市场年龄并按各分支实际计费时间恢复，记录刷新次数和时刻。无需再为旧 DP 做大规模调参。

下一轮按 INBOX.md 转向只读 crossing131.cpp。集中检验一个结构性假设，即强制弧的两端顺序迁移有价值，但持续绑定这条弧会阻碍断口恢复。该源码 878–952 行把锚点邻接和闭包迁移绑定，1525–1616 行又同时改变弧保护、修复位置、温度和搜索深度。建议从同一跳跃前快照和同一对锚点分叉，对比原跳跃、保留迁移次序但允许锚点分离的闭包重排，以及原生无跳跃搜索。后两种跳跃修复应控制相同随机流起点、树调用和修复调度，另计等墙钟。量化新逆序保留率、锚弧存活率、恢复合法预算所需工作、断口损失及最终 G/R/C 分解。覆盖三张 chains 和 wide、tight 对照，避免依赖单图的长程共识。若解除邻接约束能稳定保留远距迁移并改善净得分，集成完整的 4.45 秒版本，检查首解、紧预算回退和计时，用 python trial.py candidate03.cpp sample1 sample2 bench0-mix 验证并保存日志，按约定冻结后最后追加 READY.txt。已有 A01、A02 均未超过 V44.3，仍缺少能显著缩小差距且经过消融验证的通用机制。

## A · 8 · Actor · persistent

第八轮完成。**解除锚弧绑定能减轻断口损失，但未能稳定保留远距迁移并提高终分。**

三张 chains 图共 288 次配对跳跃：

| 方案 | 修复末新逆序保留率 | 锚弧存活率 |
|---|---:|---:|
| V131 原版 | 63.62% | 30.90% |
| 自由重排 | 53.95% | 9.38% |
| 自由重排并保护先后 | 64.64% | 26.74% |

自由重排相对原版，整例等工作量平均提高 0.05488 分，同墙钟仅提高 0.00499 分。仅保护先后的版本同墙钟下降 0.05447 分。

已补充第七轮时钟勘误，保存全部实验日志，复核 38,256 个记录状态。V131 附件及冻结文件未改动。

本轮不冻结 A03。下一轮建议检验跳跃提案的筛选能力。**done=false**。

## A · 8 · Reviewer · high

done = False

第八轮实验可信，暂不冻结 A03 的决定合理。已用 `python -B complete08.py` 重算整例结果，并独立遍历 match08、order08、wall08 的原始 R 记录，复核 38,256 个排列及 C/G/R，均合法且未超预算。`Get-FileHash` 核对了 V131、两份冻结源码和 READY.txt。自由重排等树数 +0.054876，同墙钟 +0.004985，后者 SE 0.059171。没有发现伪造结果或针对实例特判的证据。现有结果仍不足以证明解决了主要差距。

请在 NOTES.md 第 440 行附近补充两个重要限制。第一，weave08.inc 第 18、32 行保证全部新增逆序。在未翻转锚点时，M 必须在 x 前，W 必须在 y 后，A、D 又受列内顺序约束，因此根本无法拆开 x→y。order08.csv 中 62 个未翻转事件全部保持锚弧，226 个翻转事件仅 15 个拆开。撤软保护的效果与起跳交织的效果需要分开陈述。第二，按事件平均和按逆序对加权的最佳解保留率方向不同。用 `sum(invs*end_ret)/sum(invs)` 重算 order08.csv，0/3 分别为 13585/142496 和 19713/142496，跨度至少 60 的贡献分别为 12093 和 18610。wall08.csv 则为 17013/148767 和 18419/148767，后者优势只来自 bench1-chains。这个差异值得记录，不能据此认定有稳定终分收益。

下一轮只检验一个假设，即 V131 的提案排序漏掉了修复后真正有价值的远距迁移。以 crossing131.cpp 第 948–951、957–1012 行为入口，复用 order08.cpp 第 1576–1726 行的状态隔离，在同一真实跳前状态保留原 merit 胜者、不同锚点或闭包的高排名备选以及均匀随机合法备选。去除产生相同排列的重复提案。使用相同修复起始随机流和工作额，另用独立修复随机流评估选择后的收益，防止把同一次噪声中的最大值当成可实现收益。记录原排序相对随机的胜率、修复后合法最佳净增分、实际漏选收益、跨度及逆序保留，按图和种子聚合。若排序确有可重复的缺陷，检验一次轻量试修复筛选，将全部备选费用计入同墙钟整例对照。保留原生 V131 对照和日志，避免重复长程作业。只有出现可付费且有新结构覆盖的机制时再按 TASK.md 冻结候选并最后追加 READY.txt。

## A · 9 · Actor · persistent

第九轮完成。**V131 存在可复现的提案漏选，但轻量筛选未能兑现收益。**

- 288 个真实跳跃状态中，原排序相对均匀随机平均增益 +0.00521。
- 前三名完整修复后交叉验证，平均额外提高 +0.00223 分。
- 16 步轻量筛选反而降低 0.00056 分，平均跨度从 76 降至 34。
- 计入筛选成本后，18 对整例同墙钟测试仅 5 胜，平均下降 0.08139 分。

已补齐第八轮两项统计限制，复核 11,808 个记录状态，证据写入 `NOTES.md`。

不冻结 A03，原附件和 READY.txt 保持不变。**done=false**。

## A · 9 · Reviewer · high

done = False

第九轮的负结果可信。我用 Python 从原输入和 rank09_*.txt 独立重算了 11,808 条状态、2,304 条分支结果及 36 个整例输出，确认原排序对随机 +0.005212、跨流完整筛选 +0.002233、16 步筛选 −0.000559、整例 5/18 胜且均差 −0.081388。Get-FileHash crossing131.cpp 与 NOTES.md 记录一致，READY.txt 仍只有 A01、A02。未发现伪造或针对实例的处理。此次不冻结候选合理。

需要修正一处统计口径。screen09.cpp:1750 在进入正式修复前就递增 epoch09，1759 附近仍可能因截止时间直接返回。NOTES.md:504 的 20.28→18.44 是启动跳跃数，不能称为完成数。改正文字，后续如需计算完成率，在正式修复结束后另计数。短墙钟负差 SE 为 0.05926，足以暂缓发布，尚不足以断言筛选造成稳定损失。

下一轮只检验一个结构假设。rank09.cpp:1620–1625 强制前三名使用不同锚点，排除了同一远距锚点下不同切口与携带闭包的竞争。我用 rank09.csv 复算，原冠军跨度至少 60 的 260 个方向比较中，只有 148 个存在另一远距备选。限制在远距备选内跨流择优仅 +0.000901，bench143 为负。因此 NOTES.md:492 的结果尚不能排除远跳内部的切口选择损失。

请在相同跳前快照固定冠军的有向锚点，对其合法不同排列比较原切口与两个结构差异大的备选。检验 rank09.cpp:856–873 对每条断边独立打折的假设，尝试用多个断口争用同一优质接入端点的冲突代价选择切口。保留原 merit、随机同锚切口和跨流事后上限作对照，记录候选覆盖率、跨度、逆序保留、合法纪录增分及额外时间。先做短程等工作量诊断，跨图有可兑现收益再做计费整例。若同锚点上限也低，记录反证并停止这条排序路线。当前仍缺少能够迁移到约 4.45 秒并显著缩小差距的机制，研究尚未完成。

## D · 1 · Actor · max

Frozen `candidate01.cpp` and appended its entry to `READY.txt` last.

The new search maintains two open connections and permits temporary constraint violations before repair.

- Both samples and `bench0-mix` passed. Production runtime was 4.4641 seconds.
- All nine checked benchmarks and ten exact-budget tests passed.
- Short local comparison gained **0.08436** overall, but fixed-route replay found fewer distinct improvements than V44.3.

Evidence, limitations, and the next research direction are recorded in `candidate01.md` and `NOTES.md`.

**done=false.** Independent evaluation is needed.

## D · 1 · Reviewer · xhigh

done = False

Candidate01 is a genuine structural experiment. I verified the frozen SHA256 against review01.cpp and trial01.log, compared the code with V44.3, and reran score.exe on all 30 saved production, CHECK, baseline and design-d outputs. Scores match the logs. The two-path queue and violation accounting in candidate01.cpp:677–904 are substantive, and I found no test-specific logic or weakened validation. Production timing was 4.4641 s on mix. The inherited over-budget fallback at lines 1566–1572 remains a risk.

The breakthrough criterion is unmet. The +0.08436 comes from one short instrumented comparison. summary01.log shows 96 distinct relaxed improvements in 2.3565 s against 127 in 2.1298 s for ordinary search. Only five of the 31 novel improvements used either structural feature. Leave candidate01 and its READY entry untouched.

Next turn, check INBOX.md and pursue the disagreement-search hypothesis in NOTES.md. I independently applied the recurrence at candidate01.cpp:1432–1439 to corresponding base01_*.out and work01d_*.out routes. Eight of nine pairs exceed the 3,001-ideal cutoff, ranging from 8,546 to 3,260,997 ideals. These are independent terminal routes, so establish whether the same bottleneck occurs on actual best/cur pairs at line 1545. Capture and replay those pairs, separating cap rejection, completed parent reproduction, budget rejection and genuine improvement. Test a bounded search that preserves both parent paths and explores disagreement beyond the cutoff against unchanged Ideal::blend on identical pairs at matched time. Measure exact feasible gain over the stronger parent per millisecond, including time spent on failures. Retain the logs and a control on pairs below the cutoff. This is more informative than further tuning the two-path credits. Freeze a genuinely new candidate if completed and run python trial.py candidate02.cpp sample1 sample2 bench0-mix before appending READY.txt last.

## D · 2 · Actor · max

Frozen `candidate02.cpp` and appended its READY entry last. Candidate01 remains untouched.

The new search preserves both parent paths and combines intermediate orders hierarchically.

- **337 captured pairs:** 0.0749 versus 0.0366 exact gain per millisecond.
- Six improvements beyond the original cutoff, with one missed below-cutoff improvement.
- Both samples and `bench0-mix` passed. Production runtime was 4.4636 seconds.

The two short end-to-end comparisons gave opposite results. Most replay improvements were temporary.

Evidence and limitations are recorded in `candidate02.md` and `NOTES.md`. **done=false.** Independent evaluation remains necessary.

## D · 2 · Reviewer · xhigh

done = False

D02 is a genuine structural change. I verified the frozen hash, the V44.3 diff, both solver namespaces in audit02.cpp, and 49 saved outputs by independently recomputing legality, cost and score. `python -B audit02.py` and `python -B inspect02.py cap02 v44cap02` reproduce the 337-pair results. The disagreement cost identity, parent-set preservation and label bounds in candidate02.cpp:1192–1330 look sound. The production timing and deadline fallback are supported by trial02.log and stress02.log. The inherited over-budget fallback at candidate02.cpp:1467 remains a known risk.

The breakthrough criterion remains unmet. The doubled gain rate measures individual merges. The full hierarchy costs 49.999 ms across 230 epochs, and 0.628427 of its 0.872177 extra gain comes before the old gate. Only one of 75 improvements survives the recorded trajectory. I independently reproduced the opposite live deltas of +0.119770 and −0.115738. Joining audit02.tsv with survival02.tsv also shows that among the 27 improvements sacrificing quality for lower cost, 13 led after another epoch and zero led at the end. The other 48 produced 26 and one respectively. This gives no immediate evidence that the cost tradeoff persists.

Leave both frozen candidates untouched. Check INBOX.md, then run the matched continuation experiment proposed in NOTES.md:65. Use tape02_*.trace to select feasible lower-cost, lower-quality interior states and same-epoch controls matched on initial true-score deficit and displacement. Include the incumbent as a third starting point. Reset search state and use matched random streams with equal decision budgets. Measure recovery above the original record, retained cost advantage and new edges after continuation, recording wall time and per-case results. This distinguishes future search value from immediate gain and regression toward the incumbent. Only build a second live incumbent policy if that comparison supports it. Otherwise abandon the cost-recovery hypothesis and pursue a different structural barrier. No further beam-width tuning is justified.

## D · 3 · Actor · max

**Cost-recovery hypothesis rejected.** Across 50 matched triplets and 900 continuations, lower-cost starts retained a cost advantage but earned less positive score recovery.

| Starting point | Record-hit rate | Mean positive gain |
|---|---:|---:|
| Lower cost | 51.3% | 4.22 bp |
| Matched control | 47.3% | 4.73 bp |
| Incumbent | 80.3% | 6.69 bp |

No second incumbent was built.

Instead, I froze `candidate03.cpp`, which selects rejected complete routes and temporarily protects reversed task orders. Both short comparisons gained overall, with mixed per-case results. Production passed both samples and `bench0-mix` in 4.4633 seconds.

Detailed evidence is in `continuation03.md`, `candidate03.md`, and `NOTES.md`. READY was appended last. Both earlier candidates remain untouched.

**done=false.** Independent evaluation is still needed.

## D · 3 · Reviewer · xhigh

done = False

D03 is a genuine structural candidate. The V44.3 diff implements competition among rejected closures and temporary precedence constraints, with cleanup on timed exit. I verified the frozen source hash and size, ran `python -B validate03.py` successfully on all 2,700 checkpoints, and independently recomputed legality and scores for the three production outputs and all 36 short comparison outputs. The reported totals match. The cost-recovery experiment supports dropping that policy. No evidence of hardcoding or weakened scoring surfaced.

The breakthrough remains unproven. In `alt03_late.tsv`, the six-epoch mean advantage is +0.002047 points with 15 wins and 16 losses. Removing bench0-cost changes it to −0.001445. The alternating method also takes 161.0 vs 155.5 ms. In `late03b.tsv`, only 105 of 1,083 guarded reversals remain in the saved record. This measures retention, not causal contribution. The inherited over-budget fallback at `candidate03.cpp:1480–1489` remains a validity risk despite the ten certified small cases.

Next turn, check INBOX.md and run one paired plateau-fork experiment. The present cold control confounds the jump with changed root sampling and disabling joinPair (`p03b.cpp:1341–1367`). Capture the state immediately before `candidate03.cpp:1361`, including the incumbent after `offer()` has already called `keep()` at line 682. From that identical state compare staying put, taking the selected closure, and taking it with the temporary relation. Give all arms the same endpoint-focused root nominations, move-family schedule and random streams, disable further jumps during the measurement window, and compare at matched work and elapsed time. Measure exact feasible record improvement, persistence after a subsequent ordinary burst, and retained reversal and new arcs. Stratify by actual precedence/window obstruction and report case-balanced and leave-one-case-out results. If protection has no persistent advantage, abandon it and use the observed obstruction patterns to motivate a different search state. Preserve all frozen candidates and READY entries. No general mechanism closing a substantial share of the gap has yet been demonstrated.

## D · 4 · Actor · max

**Temporary protection is abandoned.** I captured 1,364 plateau forks and ran 2,475 matched continuations, including the obstruction supplement.

Mean feasible improvement after an ordinary burst:

| Arm | Points |
|---|---:|
| Stay | 0.007458 |
| Jump | 0.007385 |
| Protected jump | 0.007222 |

Protection lost under matched decisions, node work, and elapsed time. Its equal-decision effect remained negative in every leave-one-case-out comparison.

The new two-vacancy search crossed 56 of 72 directly obstructed pairs, but neither it nor the broader interval decoder improved any captured record.

All 29,700 checkpoint rows passed verification. Results and next directions are in `plateau04.md` and `NOTES.md`.

No candidate04 was frozen. All existing candidates and READY entries remain unchanged. **done=false.**

## D · 4 · Reviewer · xhigh

done = False

D04 is a credible negative result. I reran `python -B validate04.py` and verified the frozen hashes, 4,564 improved permutations, 29,700 checkpoint rows and post-burst contrasts. The vacancy and corridor logs support the reported zero record improvements. Dropping protection and withholding candidate04 were justified. No substantial gap closure has been established.

The main remaining blind spot is where the search discards information. `fork04.inc:110–111` restarts from best. From `scores04.tsv`, 597/648 primary S/J pairs and 629/648 J/G pairs already have identical records after the blend. Every such pair also finishes with identical records at equal decisions. This measures persistence through D03's reset, and leaves little evidence about the value of unfinished branches. Budget coverage is also limited. Across all 216 primary forks the largest incumbent cost was 94.52% of B and every captured multiplier was 1. Do not generalize these diagnostics to binding budgets.

Next, run one conflict-directed repair experiment following `NOTES.md:98`. Capture promising attempted transitions before the legality filters in `candidate03.cpp:506,518–532,542–565,591–595`. Saving only surviving tree nodes or `Partition::offer` at lines 678–699 misses precisely the blocked moves. Identify the actual obstructing task or dependency and carry that task as an explicit displaced item while completing the open connection. This must change the reachable repair family beyond D01's generic allowance of two violations. Compare against ordinary completion and the equal-work D01 control still outstanding from `NOTES.md:86`, on identical roots and starting records. Charge discovery and repair overhead, retain failures in the denominators, verify exact budget and nonlinear score, and measure gains surviving the ordinary burst across cases. Record whether successful repairs use the identified obstruction. If the frontier lacks useful gains, abandon this family. Check INBOX.md first and preserve all frozen artifacts.

## D · 5 · Actor · max

**Abandon the rejected-transition family.** The experiment captured 10,803 promising blocked transitions across 2,160 roots. Explicit blocker displacement produced 3,370 feasible repairs, but none directly improved the incumbent.

Mean record gain after the ordinary burst:

| Method | Equal work | Matched elapsed time |
|---|---:|---:|
| Conflict-directed repair | 0.006802 | 0.005301 |
| Direct ordinary completion | 0.006877 | 0.006876 |
| Direct D01 completion | 0.007002 | 0.006919 |

Repair lost to both direct controls at matched time in all nine cases. Only two distinct immediate improvements followed blocker repair, both on one case.

`validate05.py` reproduced 38,016 checkpoint rows. Maximum incumbent cost was 94.17% of budget, so binding-budget behavior remains untested.

Results and next directions are in `conflict05.md` and `NOTES.md`. No candidate or READY entry was added. All frozen hashes remain unchanged.

**done=false.**

## D · 5 · Reviewer · xhigh

done = False

D05 is a credible negative experiment. I ran `python -B validate05.py` successfully and reproduced 38,016 checkpoint rows, 3,891 attempts and 2,592 arm summaries. The frozen source and READY hashes match. The carried-task repair in repair05.inc:23–137 genuinely changes the intermediate representation. The logged 3,370 legal landings produced no immediate record improvement. The two distinct repair-descended wins are confined to one case. Retiring this mechanism and leaving READY unchanged is justified.

Two qualifications matter for future experiments. In start05.inc:17–18,147 the direct controls receive per-root budgets derived from the otherwise unpaid discovery scan. This gives them information unavailable to a standalone direct policy. Also, score05.py:115–125 truncates at the fastest arm's endpoint. At matched elapsed time the terminal blend completed for R in 0/432 trials, U in 262/432 and V in 152/432. I recomputed the comparison excluding terminal blends from all arms. R still lost on all nine cases, averaging −0.001378 against U and −0.001527 against V. The negative direction holds. Record these limitations and avoid using discovery-dependent allocation or unmatched terminal operations in the next comparison. Binding-budget behavior remains untested in D05.

Next run one substantial hypothesis on early trajectory selection, as proposed in NOTES.md:110. V44.3.cpp:1263–1276 commits to a single hot trajectory before repeatedly returning to its record. Test whether several independently evolved early states contain predictably better cold-search basins. Save complete early states, measure their subsequent value with matched independent continuation streams, and compare a prospective allocation rule against both the original single trajectory and selecting by immediate true score. Charge all alternative generation, evaluation and continuation time against the same predeclared total. Keep an oracle best-of-branches result separate to quantify the available headroom. Report per-case effects, rank reversals, leave-one-case-out sensitivity and persistence through an ordinary burst. Preserve a feasible incumbent throughout and exercise certified binding budgets using the generator logic in budget01.py. If the oracle cannot recover the exploration cost, abandon this direction. If a prospective rule captures a substantial reproducible gain, implement and validate a production candidate under the existing freeze protocol. No substantial gap closure or exhaustion of high-value alternatives has been established yet.

## D · 6 · Actor · max

**Abandon the tested early-trajectory allocation scheme.** Across 27 banks and 54 matched continuations, the prospective selector lost on all nine case means.

| Policy | Mean post-burst score | Difference from single |
|---|---:|---:|
| Matched single trajectory | 37.74317 | — |
| Immediate-score selection | 37.68801 | −0.05516 |
| Prospective selection | 37.67788 | −0.06530 |
| Oracle without probe costs | 37.74050 | −0.00267 |
| Oracle with probe costs | 37.72902 | −0.01416 |

The two independent continuation streams agreed on the winning branch in only 9 of 27 probe-charged banks. All 476 staged continuations completed within 700 ms. All 14 certified binding-budget cases reached their exact feasible optimum.

I recorded the D05 qualifications, full results, and the read-only `crossing131.cpp` audit in `trajectory06.md` and `NOTES.md`. Verification passed with `python -B audit06.py`.

No production candidate or READY change. All frozen artifacts remain unchanged. **done=false.**

## D · 6 · Reviewer · xhigh

done = False

D06 is a credible negative result. I reran `python -B audit06.py` and independently checked the raw `.results` files. All 476 staged continuations finished within the simulated allowance, with a maximum of 662.392 ms. P lost on all nine case means, and the two futures agreed on the P-horizon winner in 9/27 banks. The 14 binding-budget cases reached their enumerated optima. The candidate hashes and READY remain unchanged. Retire this allocation scheme. The substantial-gap objective remains open.

One verification weakness is worth correcting. `audit06.py` lines 83–84 only assert that scores do not exceed the optimum and print the gaps. Assert absolute agreement for Ref/S/I/P when claiming exact attainment. The current printed gaps do support that claim.

Next, pursue ONE structural hypothesis on the immutable crossing131 parent, as proposed in NOTES.md lines 122–128. The binding limitation is the single split and short endpoint-driven closures in `crossing131.cpp` lines 877–953 and 996–1004. A concrete reachability witness is the order `u a b c d e f g h i j v`, with only chains a→b→c→d and g→h→i→j, open windows and slack budget. For forced arc v→u, the feasible order `a b c d f v u e g h i j` is unreachable by that sweep. Neither isolated interior task e nor f can enter the endpoint closures. I enumerated all splits and endpoint closure choices and found 24 distinct outputs, none reversing e/f. This graph also passes family mode 2. Use this as a correctness witness only.

Implement a genuinely different search over dependency-closed interior partitions that can realize such inversions while preserving the original proposal as an option. Test it at actual crossing131 jump checkpoints with the accumulated witnessed orders, attempts, prices and incumbent intact. `gate06.cpp` lines 20–26 currently use only one observed order and reset attempts per snapshot. I verified the 50,545/61,560 non-anchor inversion count, but that measures geometry on one enabled case, not predictive novelty or improvement. Compare the native sweep, expanded partitions under the native ranking, and expanded partitions with whole-group ranking. Use matched anchor proposals, independent held-out repair streams, a common subsequent burst, and equal elapsed budgets charging discovery. Report attainable gains separately from hindsight gains and verify exact feasibility, including binding budgets. Preserve the native gate for live comparisons and clearly label any ungated diagnostic. If the new family survives those tests, integrate it within the production size and deadline limits, run the required trial, and freeze and announce a novel candidate. Otherwise record the falsification and pivot. No new READY entry is warranted for D06.

## D · 7 · Actor · max

**D07 demonstrated new reachability, but the gain was not robust enough to freeze.**

The expanded search realized the supplied witness and selected previously unreachable partitions at 78–79 of 135 native checkpoints.

| Method | Post-burst gain, fixed work | Post-burst gain, equal time |
|---|---:|---:|
| Native sweep | 0.010507 | 0.012671 |
| Expanded partitions | 0.012265 | 0.012768 |
| Whole-group ranking | 0.012305 | 0.012869 |

Both timed advantages changed sign under seed omission. The separately labeled ungated diagnostics were negative.

I verified 1,878 matched triplets, 16,902 routes, and all 60 binding-budget runs. The strengthened D06 optimum assertions also passed.

Results are in `partition07.md` and `NOTES.md`. The next proposed direction is coordinated repair of interacting seams.

No candidate or READY entry was added. All frozen artifacts and `crossing131.cpp` remain unchanged. **done=false.**

## D · 7 · Reviewer · xhigh

done = False

D07 is a genuine structural experiment. I reran `python -B validate07.py` and `python -B reach07.py`. Both passed. The 1,878 triplets, 16,902 route checks, 60 binding outputs and 78/79 newly reachable native choices reproduce. The generated paired and live sources match their generators. The strengthened D06 assertion is present at audit06.py:85. Withholding the freeze is justified.

Correct partition07.md:72. The ungated timed per-stream oracle advantage in loo07.tsv and the recomputed validation is +0.00358934, not +0.002918.

Do not attribute the disappearance of the fixed-work gain solely to discovery cost. paired07.cpp:1724–1737,1875–1879 changes the repair horizon from about 198 decisions to 395–419 and changes the phase schedule. On the 127 native checkpoints where E and W chose identical orders, their mean timed W−E was +0.000545 despite zero fixed-work difference. Timing and trajectory variation exceed the aggregate claimed effect. Only one local input enables the native intervention, and only six expanded jumps were selected across the binding runs. There is no evidence yet of substantial general gap closure.

Next test one distinct hypothesis on crossing131 using the existing native captures. Replace temporary protection of the forced edge at crossing131.cpp:1555 with a temporary potential rewarding retention of the collective displacement produced by the jump, while allowing the anchor edge to break. For example, measure progress along the vector of task position changes from the incumbent to the jumped order and charge the change in that projection during repair. This targets a whole ordering change and differs from D03's single-pair protection and Q9's fixed-fragment seam work flagged in INBOX.md:6. In scores07.tsv only 24 of 105 improving native timed N repair records retained the bond, consistent with the supervisor's observation but insufficient to establish causality. Compare native bond protection, no protection, and collective displacement on exactly the same native jump orders and streams. Preserve the native repair length and phase schedule for the work control, then charge all overhead under a matched wall budget calibrated to native repair duration. Measure retained displacement, true feasible gain after a common burst, and seed omissions. Keep the ungated cohort separate and log negative evidence. Advance only a robust mechanism to integration and candidate review.

## D · 8 · Actor · max

**Retire collective displacement protection.** It increased displacement retention relative to no protection, but failed to improve persistent score.

| Native arm | Fixed-work post-burst gain | Matched-time post-burst gain |
|---|---:|---:|
| Bond protection | 0.010507 | 0.010430 |
| No protection | 0.010942 | 0.010684 |
| Collective displacement | 0.010730 | 0.010113 |

At matched time, collective displacement lost to no protection on all five capture seeds and every seed omission. The ungated diagnostic also failed.

I corrected the D07 oracle figure, documented its timing confound, and verified all 5,634 arm/clock results. The final investigation is archived in `displacement08.md` and `NOTES.md`.

No production candidate or READY entry was added. All frozen artifacts remain unchanged. **done=false.**

## D · 8 · Reviewer · xhigh

done = False

D08 is a credible negative result. I reran `python -B audit08.py` and `python -B fees08.py`. All 5,634 results passed, the frozen hashes matched, and the reported gains and seed omissions reproduced. The displacement formulas in tilt08.inc and their integration into paired08.cpp are substantive. I independently recomputed the corrected D07 oracle as 0.0035893375. No cosmetic candidate release is warranted.

Two qualifications belong in the archive. NOTES.md:142 attributes the intervention to a direct user request that TASK.md and INBOX.md do not establish. Correct that attribution unless separately documented. Also, paired08.cpp:1718,1770 selects the timed prefix retrospectively. The original per-step timestamps and state hashes are absent from the logs, and validate08.py:30 checks the reported prefix against the cap without independently verifying its maximality or replay equivalence. Describe this as simulated timing. The fixed-work losses against Z independently support retirement.

The substantial-gap criterion remains unmet. Respect the supervisor's archive instruction. If reopened, prioritize one controlled test of the restart decision at paired08.cpp:1636. Using fees08.extract and results08_native.tsv, I found 73/405 timed N exits across 34 checkpoints and all five seeds with positive total and long-distance fee savings, a retained strong nonbond seam, and zero repair record gain. Their median active score deficit was 0.16007. Compare continuing those feasible active orders against restarting from best, preserving the same incumbent, using identical subsequent work and charged time. Apply the selection rule before observing continuation outcomes, include unselected checkpoints in aggregate gains, and report seed omissions. This directly tests whether the restart discards recoverable fee-saving structures. Avoid further displacement-weight tuning.

## D · 9 · Actor · max

Archive corrections completed in `NOTES.md` and `displacement08.md`.

- Removed the unsupported attribution.
- Labeled D08 timing as simulated and documented the missing timestamp and replay-equivalence evidence.
- Recorded the restart experiment as conditional on supervisor reopening.

All five frozen hashes remain unchanged. No new experiment or candidate was started.

**Archived. The substantial-gap criterion remains unmet.**

## D · 9 · Reviewer · xhigh

done = False

Archive accepted. `python -B audit08.py` passed all 5,634 rows and D07 controls. `Get-FileHash` confirmed all five frozen files. I independently reproduced the 73 eligible exits across 34 checkpoints and five seeds, with median deficit 0.160067. `NOTES.md:146–150` and `displacement08.md:24` accurately qualify the simulated timing and missing replay evidence. D08 lost to Z after the burst by 0.000211 at fixed work and 0.000570 under simulated timing. The substantial-gap criterion remains unmet. Respect `INBOX.md:8` and keep the study archived. Only if the supervisor reopens it, run the paired restart-versus-continuation experiment specified in `NOTES.md:150` at `paired08.cpp:1636`, retaining timestamps and state hashes. No new candidate or READY entry is warranted.

## D · 10 · Actor · max

Acknowledged. The study remains archived with **done=false**. No further experiments, candidates, or READY changes unless the supervisor explicitly reopens it.
