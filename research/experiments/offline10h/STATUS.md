# 10 小时本地研究

本轮在私有分支 `local/cf2291a-offline-research`。北京时间 2026-12-17 03:08:18–13:08:18，连续墙钟含复盘、验证、交接。H3 06:08:18、H6 09:08:18、H9 12:08:18 各做前后两次同步，H10 交付。只向该研究分支同步，不在本机正式提交。原始数据在 `build/cf2291/offline10h`，旧轨迹见[上轮复盘](../offline5h/H5.md)。

- [决策与试验](ROUTES.md)含对照、失败界与下一步。[公开资料及差异](SOURCES.md)。
- 固定父 AL262-Quay 见[原件](../dot-48h/A/H14-before/A-lead/scripts/circuit/AL262-Quay.cpp)，由[上轮提取器](../offline5h/build.py)核对源字节。历史初测 [911.834](https://codeforces.com/contest/2291/submission/402412795)。目标冲击 930，实际线上收益未知。单线程 CPU、每输入 5 秒、256 MiB。独立输出接受本地评分器核查。
- 本轮开工已核私仓，改名时本地、上游和 main 同指 bcce0febcaced9774874e912d5b00f2408693d85，A/B/M 最新远端均已在祖先图中。原工作区无待提交改动。主批次存有 1536 份压缩刷新轨迹，未保存全部修复链，先补合适的重放证据。
- 初始资源 i7-12650H，10 核 16 线程，内存约 15.7 GiB 可用 6.05 GiB，D 盘可用 19.5 GiB。RTX 4060 Laptop 8188 MiB，已用 600 MiB，50°C，驱动支持 CUDA，工具包 12.6，系统 PyTorch 为 CPU 版。
- 主线负责机制判别、同钟分岔、GPU 与集成。独立宽度和结构探索在本目录下各自子目录中进行，正式评测统一归主线。旧 dev 为开发图，另起新种子和新族留出。全部候选的路径、验证和分数要在对应冻结时点核对。

## 04:00 首份代码

[给 dot 的交接](TO_DOT.md)列出 V207、适用图和超支边界。原始开发组和压力组与完整外推计时分列。[复现](REPRODUCE.md) · [同钟重放、提示与 GPU](mechanism.md) · [连续费用分解](rent.md) · [指派缺口](defect.md)。

当前缺口是把百秒解的无序局部分组从当前输入推出来，并用数学构造取代长等待。T12 已开始。另有独立的[结构](structure/ROUTES.md)、[窄切口](corridor/PLAN.md)和[计算吞吐](throughput/README.md)工作，各自的局部计时、上界和提分信号须按实物重新核对。

## 04:24 工作检查点

早期取件提交 `163531489e8b8ec00deddbe02dca4cf2ec785e42` 已推到新分支并核实。H3 尚未到，仍要做前后同步。新候选 [V208 PortCurrent](../../solvers/CF2291A-Offline-PortCurrent-Codex-V208.cpp) 叠加 P 系等决策提速。[19 份同钟](throughput/p9.csv)、[164 份压力](evidence/pressure208-judged.csv)、[6 份越界](evidence/edge208-judged.csv)已归档。最初 164 全部合法，7–8 异常仍有 4 次超支。早期尝试的 T12 长序边际、T13 单根树和 T15 有符号价格各有不同边界。继续做 T16–17 开销实测，以及确认 T15 的整数证书。暂未进行本轮全新通用图最终确认。

## 06:02，H3 前冻结

- [52.573 秒突破来自什么](windows.md)。已经能只给旧根，在 2 ms 左右复原这一份。长期等待覆盖和末段剩余收益必须分开看。指定断口、任意换序时，在 17 个以内的 826 份准确强制断口上还逐一得到切线证书。
- [两父本一条新边](seam.md)。有 27 份给定旧解时，351.3125 核秒的离线邻域降到约 1.3 核秒。该图无新增最高分。[区间序与流](interval.md)把相同上限的未知后继达标从 819/1665 提到 997/1665，仍需真正后续分数验证。
- [端口重价](ports.md)、[干预与反例](interventions.md)、[已升档的 64 份旧图参考](evidence/front2-valid.csv)。[窄切口](corridor/READOUT.md) / [结构](structure/README.md) / [吞吐](throughput/README.md)均已交接并停算。各目录独有命题和数值，主线报告只引用。
- 单文件 [V209](../../solvers/CF2291A-Offline-PrefixCurrent-Codex-V209.cpp)和 [V210](../../solvers/CF2291A-Offline-CalendarCurrent-Codex-V210.cpp)都通过 164 份固定压力和 15 份冒烟，但 [V209](evidence/edge209-judged.csv)、[V210](evidence/edge210-judged.csv)各有 4、5 次额外边界超支，独立验证和极端安全都不可省。未做 CF 提交。
- [E1 完整顺序](evidence/e1-plan.csv)已冻结，含 AL262、A299、V208–210，60 张从未调参的完整输入、3 个共同随机种子。900 个程序序列 SHA-256 为 d7786582b40919051b2dcea45a06891be9239c9e10339a6faf09fa5d368ded10。已检查全部文件都能用实际读取器打开，未启动计分。H3 后安排连续单工人独占计时。在上轮个别图内提前给出的历史提示和免费重放，不用于该轮评分。
- [H3 以前账单](evidence/h3-process-usage.csv)主控的 35 组带仪器或原件搜索计 8,964 次，CPU 30,663.64 秒，子进程墙钟和 31,183.95 秒，存在跨组并行。采样可用内存最低 2,507 MiB。与三条独立支线和诊断、编译、评分器分开记录。并行子进程墙钟和不能解释成人在屏幕前工作的时间。

## 06:08 · [H3 深度复盘](H3.md)

复盘前已同步 `bb594d5afa4673507bae6c4de98195e88fd9a2cf`。A、B 的 H28 远端更新已读。已对照物理机资源，研究子任务全部停算，其他用户进程保持原状。主线下一步按 [E1](REPRODUCE.md) 开始计时，完成后另核判；研究阶段同时推进低负载的数学验证，避免与计时争抢 CPU、内存或 GPU。给 dot 的[交接](TO_DOT.md)以最新时段为准。
