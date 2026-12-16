# CF2291A 本地离线研究

研究窗口为北京时间 2026-12-16 14:33:47–19:33:47，检查点 16:33:47、18:33:47 和 19:33:47。私人分支 `local/cf2291a-offline-5h` 从 `a2f73a6` 开出。本轮只做离线实验，不向 CF 提交。

## 最终交付

**先读[五小时复盘](H5.md)。** 本轮已完成本地研究与复核，没有向 Codeforces 提交。已知最高初测 911.834，未验证 915。优先复测 [V206 的结构保护](findings/lattice.md)。[V204 的普通提分信号](findings/generalization.md)尚未跨分布成立。另有[专用端点精确模块](findings/wheel.md)、[64 份参考排列](findings/reference/frontier.jsonl)、[官方本地评分汇总](findings/release/all-judges.csv)和[复现步骤](REPRODUCE.md)。

## 历史检查点

**19:20 优先取件**　新的[V206 及整数证书](findings/lattice.md)覆盖双异常到六异常，164/164 份已测压力及边界通过，七到八异常仍有四张超支。普通提分与可行性分别看待。[全部 64 图的最终参考解](findings/horizon.md)已独立核对。[M 新交接的三张大图](findings/stars.md)和[64 份原分上界](findings/ceiling.md)也已完成。最终追加的七程序普通回归还在复核。

**四小时检查点**　先读[第二次复盘](H4.md)。[V204](findings/threshold.md)保留 V203 的保护，试验在同一达标事件下用更靠后的链状态续跑。首轮压力 114/116，另两次计时超限，留出验证仍在进行。M 可取[任意槽集合最小割、半权分解及五任务反例](findings/parity.md)。在途的长时组与受资源干扰的复跑将分别报告。

**18:04 优先取件**　[V203、V203.1](findings/stairs.md)在 V202 的完全仿射分支上补了先后冲突，登记原件各通过 116/116 份压力及边界输入，含同结构加严预算。16 张普通图尚无提分依据。[五任务反例](findings/gap.md)说明全部两两位置阈值仍不足。正式提交仍由用户另行协调。

[两小时复盘](H2.md)汇总了 64 图 × 三程序、1,536 份终局和原时钟重放。取[参考解](findings/reference/best.jsonl)或检查结果，先看[复现步骤](REPRODUCE.md)。[实验设计](DESIGN.md) · [路线决策](ROUTES.md) · [公开资料与预测](SOURCES.md)。原始工件留在仓库根目录的 `build/cf2291/offline5h`。没有最优性证明的结果均称为参考解。

**17:27 更新**　[位置提示](findings/guidance.md)给出强干预和失败消融，另完成 96 份独立百秒终局，1,650 份长短参考解均通过 CF 原始本地计分器。[先后冲突](findings/cut.md)核实 M 的两例，给出单阈值最强界和 18 图新压力。实验版 R23 救回多张过往失败图，尚未全过，未登记。正在延长到 900 秒并处理更密集的先后冲突。

**16:14 优先交接**　[单异常费用与 V202、V202.1](findings/sweep.md) 解决了[前一批 V200](findings/affine.md)的单任务偏价反例。新候选各过 47 张定向压力及边界图，未证明普遍可行或普通提分。B 跨路线测试见[交接](TO_DOT.md)。

- dot 取件请读 [TO_DOT.md](TO_DOT.md)，回复可追加到 [FROM_DOT.md](FROM_DOT.md)。
- 上一轮入口见 [R17](../r17/FINAL.md)、[Dot R01](../dot-r01/ARCHIVE.md) 和[主账本](../../CF2291A_STATE.md)。云端私有快照的确定版本见[实验设计](DESIGN.md)。
