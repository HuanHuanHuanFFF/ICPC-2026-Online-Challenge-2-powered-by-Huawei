# CF2291A：预算控制独立分叉（离线，2026-12-13）

**建议：在 V5 上只接 V6 的门控、动态定价和切硬恢复，先不接 forest。** 生成器 `build.py E` 产出 `build/cf2291/budget13/b13_E.cpp` 和 `b13_E.diff`。改动用 `softBudget=B/λ` 统一三处热循环的费用分母，超额部分也除以它，故激活时 `penalty=0.35`。费用上限检查和真实评分仍只读整数 `budget`。V5 可行性搜索前先把 `softBudget` 设为真实预算，激活时每批才更新。成本是一条批级控制逻辑和几个标量，内层不多乘一次 λ，不引入重组或额外分配。浮点运算顺序与原 V6 略异，不能保证和它逐提案相同。

**原时限复测：12 个紧预算开发输入，V5 279.894755 → 移植版 288.368461，合计 +8.473706，10 胜 2 负。** 各输入各跑一次，随机打散输入、轮换先后，用 `score.exe` 评分。0.2% / 1% / 3% 分别为 +7.519 / +0.608 / +0.348；最大增益 `bind3-risk-20` +2.989，最大损失 `bind2-cluster-100` −0.114。进程墙钟最大 V5 4.228 s、移植版 4.226 s。日志 `build/cf2291/budget13/timed/wall.csv`。余量最小一档贡献约 89%，不能外推官方收益，也不能据此判断普通输入上的墙钟差异。

## 主要证据

`replay` 固定 6144×256 提案，每档四张底图，两个种子先平均；下表为**收尾后的总分差**，行内后者减前者。`D→E@D` 和 `E@D→E` 的末位舍入可能不严格相加。

| 对照 | 0.2% | 1% | 3% |
|---|---:|---:|---:|
| A→B 只恢复 | +7.509 | +0.193 | +0.001 |
| B→C 只延长软段 | −2.360 | +1.652 | +0.007 |
| C→D 静态余量价 | +3.602 | −2.913 | −2.693 |
| D→E 动态对静态 | +2.442 | +3.571 | +3.352 |
| D→E@D 保持 D 的温度 | +2.524 | +3.841 | +3.354 |
| E@D→E 温度反馈差 | −0.081 | −0.271 | −0.001 |
| B→V 同软硬长度换动态价 | +3.641 | +2.213 | +0.622 |
| V→E 已调价再延长软段 | +0.043 | +0.096 | +0.044 |
| **A→E** | **+11.193** | **+2.502** | **+0.667** |
| A→E@A 保持 A 的温度 | +11.418 | +2.223 | +0.639 |
| E→F 额外完整重组 | 0 | 0 | +0.010 |

1. **硬冻结是实测的机制。** A 在 0.2% 上 16/16 次硬化都已超支，14,894/14,894 个硬批全程超支且零移动，A→B 8/8 涨；1% 则是 12/16 次超支、其中 9 次整段不动，A→B 仅 2/8 涨；3% 是 5/16 次超支但都能自行恢复，仅 10/14,894 个硬批末仍超支。不能只看切换时的超支与否。
2. **动态定价收益经温控回放仍在。** D 的初值 12/12 都被截到 128；D→E@D 在三档合计 24/24 涨。D 太保守，故另看 B→V 或 A→E@A。A→E 收尾后 20 胜 4 负，最差 −0.043；1% 总收益受单个 +4.028 影响，不能把它当稳定常数。A→B@A 的 0.2% 收益为 +8.454，高于 B 的 +7.509。移动率反馈会影响归因，但不足以解释大头。
3. **保留反馈，去掉额外重组。** `pilot` 关闭反馈时，0.2% 的 A→E 仍有 +9.818（开启 +9.797），但 H 开反馈比关高 +1.361；不能由此主张全局关反馈。F 给额外 6 次调用，实测各档平均约 287/304/299 ms，前两档 16 对全部同分。X/Y/Z 在 0.2% 同样有效，但 3% 仅 +0.180/+0.080/+0.044，晚触发较 E 弱。
4. **早期校价比全程反馈更关键。** 在 `isolate` 中复用 `native` 的输入、起点、种子与提案数，另跑 R、T 两种反事实。若在 25% 处固定此前 [15%,25%) 估得的几何均价，P 比 T 只多 +0.032/+0.117/+0.029；若保留动态定价、去掉硬化恢复，R 在 1% 仍有一条轨迹整个硬段卡死，但收尾后 P 比 R 只多 0/0/+0.031。故 `A→B` 的大收益**以原价过低为条件**，并非 V6 中恢复单独值这么多；对比 D 的大收益也不等于持续反馈本身值这么多。保留全程动态定价和硬化恢复，原因是它们实现简单、几乎不占额外预算。这里是单种子路径对照。

## V5 移植及中断恢复

- 组合时可以先从本目录的 `build.py` 调 `solver("E", src)`，参数为 V5 派生的源码字符串；若三处退火核或 `prepare` 入口已有改动，请按 `b13_E.diff` 人工合入。`active` 与 `pressure` 是单输入专用的静态状态，多输入同进程应手工重置。不要把 `softBudget` 用到 `record`、硬预算比较、初始最低费用求解或收尾评分。
- `native` 使用 V5 三处退火核的分母写法。A 为原策略，P 为门控后 E；每例 12,288×256 提案（较 `replay` 翻倍）、种子 3，收尾 400/600。普通开发集 12/12 未激活，固定提案下输出排列逐字节相同。三个预算档分别 +11.324/+0.457/+0.042，未舍入合计 +11.822，10 胜 2 负，最大单例回撤约 −0.111。此处比较的是逻辑，不能由固定工作量同分推断墙钟速度相同。
- 04:04 重启，`replay` 的 24 个输入×种子组合中已完整落盘 23 个，以原二进制 `--built --resume` 仅补最后的 `bind1-sparse-300` 种子 2。`audit.py` 已验证 `pilot` 144、`replay` 336、`native` 48 条日志与排列文件一一对应，独立按输入重算合法性、费用、总质量、风险、得分，并核对各批次的初始状态哈希。各目录 `audit.sha256` 为日志和输出清单。`pilot`、`native` 另有 `score.exe` 逐条核验。实验目录名对应每次输出，重跑请改 tag 防止覆盖。
- `isolate` 24 和 `timed` 24 也均完成 `score.exe` 核验、独立复算与落盘清单。共 576 份输出，240 份有官方本地评分器成绩。`b13_A.cpp`、`b13_E.cpp` 与最终生成器输出已比对一致。

## 审计口径

- 离线未找到完整公开题面缓存。先读本地公开题面摘录（`research/CF2291A_REVIEW.md` §1）和官方 `build/cf2291/files/local_scorer.cpp`，再读 V5、V6 及 §12。分数按 `100*(Q+G)/(Q+100(n-1))*exp(-C/B-.002 E)`，整数 `C<=B`。实验内 `Q` 列指已放大 1000 倍的 `Q+G`，`R` 列指放大 1000 倍的 `E`。
- V5：`exchangeBlocks` 拒绝 `newCost > budget` 的硬提案，`sample` 与 `relocate` 硬时也先过滤超支的候选。`pivot::run` 硬化前没有先把 `cur` 拉回预算内。若所有可达单步节省都小于超支额，当前硬段必然原地；负反馈升温也绕不过硬检查。若超支额小，能一步修复，直接重置反而可能丢掉有用轨迹。第二次硬化横跨 phase 1 末及 phase 2，只有两次软→硬切换。
- V6：三处的费用项共同改为 `−λ ΔC/B − 0.35 λ Δ(C−B)⁺/B`，软阶段 `λ` 每四批调一次。非费用项沿用 V5：块交换用真实对数增量，`sample/relocate` 的联合采样用质量切线。`cheapest.cost` 只是目前见过的最低费用，是最小费用的**上界**；`B−cheapest.cost` 常远小于实际可用余量，所以静态对照 D 不能代表所有静态定价。
- V5 的 `moved` 是实际执行的块交换次数，分母是外层提案数；一个 pivot 的许多候选合计只算一个提案。硬筛除、结构限制、温度、不动选项都能降低移动率。`moved` 不是结构可行率。

## 可复现设置

从仓库根运行（PowerShell）；`-B` 避免写入 Python 缓存。一次一个进程串行计算。`lab.py` 只枚举开发集 `bind[0-3]-*.in` 和 `bench0-*.in`，目录 `build/cf2291/budget13/<tag>/` 含 `options.txt`、逐次 `log.csv` 和每条最终排列。使用 GCC 13.1、`-O3 -std=c++23 -DNDEBUG`。`score.exe` 真正调用时才填 `verified`，所有固定工作量结果另外在 C++ 重算费用、质量、风险、DAG、窗口。

```powershell
python -B research/experiments/budget13/lab.py pilot --verify all --modes A,B,C,D,E,H,A0,B0,C0,D0,E0,H0
python -B research/experiments/budget13/lab.py replay --exe replay --rounds 6144 --circuits 200 --relink 300 --seeds 1,2 --modes 'A,B,C,D,E,F,E@A,E@D,V,K,X,Y,Z,B@A'
python -B research/experiments/budget13/diagnose.py replay
python -B research/experiments/budget13/report.py pilot --modes A,B,C,D,E,H
python -B research/experiments/budget13/report.py replay --pair A,E
python -B research/experiments/budget13/lab.py native --native --exe native --group dev --seeds 3 --rounds 12288 --circuits 400 --relink 600 --modes A,P --verify all
python -B research/experiments/budget13/lab.py isolate --native --built --exe native --seeds 3 --rounds 12288 --circuits 400 --relink 600 --modes R,T --verify all
python -B research/experiments/budget13/diagnose.py isolate --reference native
python -B research/experiments/budget13/audit.py pilot replay native isolate
python -B research/experiments/budget13/report.py native --modes A,P
python -B research/experiments/budget13/wall.py timed E --group bind
python -B research/experiments/budget13/diagnose.py timed --wall
python -B research/experiments/budget13/audit.py timed --wall bind
```

每个输入先统一 V5/V6 的十个构造、必要时确定性修复（最多 16 次固定提案额度）、`priceArcs`、完整正逆宽 76 束搜。各分叉恢复相同 `best`、`cheapest`、RNG、移动计数及温控初值；日志记录起始两排列的哈希。同一输入随机轮换运行顺序。提案批 256 次、每 48 批更新一次移动率；阶段按 V5 的 `open` 比例换算成整数批，保留两次带宽 5 的 DP（不损耗批数），收尾 `circuits/relink` 各从公共独立随机种子运行指定区域数。固定的是外层提案数及区域数，内部候选数、拒绝率和实际 CPU 工作并不相等，故另记分段耗时。`pilot` 是 4096 批 + 400/600 个区域，`replay` 是 6144 批 + 200/300 个区域。F 是刻意给额外工作量的重组上界探测（并非解质量上界）。

| 代号 | 相对改动 |
|---|---|
| A | V5 逻辑 |
| B | A 硬化时若超支则 `cur=best; refresh(1,n)` |
| C | B 改为前 84% 软（phase 0 罚 8，其余罚 20）、后 16% 硬 |
| D | C，软段固定 V6 初始 λ 和 `0.35λ` 额外罚 |
| E | D，启用 V6 λ 更新，不做重组（压力组均触发 V6 门控） |
| P | 门控通过时 E；不通过时完整保留 A |
| F | E 后额外跑完 V6 的 6 次 `forest::combine`，不挤占后续收尾 |
| H | 从第 1 批就硬预算 |
| V | 软段动态定价，但保留 V5 的软硬时长；硬时 λ 归 1，第二软段继承第一段末 λ |
| X/Y/Z | 前 80% 软段首次连续 12 批观测到超支，才从价格 8 开始控制，并改为 84%/16%；硬化恢复同 B。X 用 V6 调价；Y 仅看当前超支与否，每四批乘 1.12/0.90 限在 [1,512]；Z 同 Y，但只改 V5 的超支罚，预算内价格恒 1 |
| K | 从开始就调超支罚（超支乘 1.12、否则乘 .97，限 [8,1024]，保持至少 C 的基础罚） |
| R / T | E 分别取消硬化恢复 / 在 25% 后固定为 [15%,25%) 期间 λ 几何均值 |
| 后缀 `0` | 基础温度曲线相同，关闭移动率反馈，始终 offset=0 |
| 后缀 `@A`、`@D` | 强制逐批回放 A 或 D 实际温度偏移序列。`E−D=(E@D−D)+(E−E@D)` 前项冻结温度，后项允许反馈变化；这是依赖所选基准的路径分解，不能当作唯一归因 |

`log.csv`：`hardStuck` 为批末仍超支的硬批数，`hardStill` 为没有实际移动的硬批数；`at/len/first/excess` 是各硬段的起批、持续批数、首次移动前空批数（-1 表示整段未动）、恢复前的有符号超额。`sa` 是退火止点的合法最优得分，`P` 是包含收尾的最终得分。分差不逐点舍入，先按种子取平均，再在同预算档四张底图上求和。各档复用同一组底图，不作 12 个独立样本，更不能外推官方命中率。
