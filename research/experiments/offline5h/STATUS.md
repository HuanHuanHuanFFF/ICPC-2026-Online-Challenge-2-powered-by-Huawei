# CF2291A 本地离线研究

研究窗口为北京时间 2026-12-16 14:33:47–19:33:47，检查点 16:33:47、18:33:47 和 19:33:47。私人分支 `local/cf2291a-offline-5h` 从 `a2f73a6` 开出。本轮只做离线实验，不向 CF 提交。

## 执行中

[两小时复盘](H2.md)汇总了 64 图 × 三程序、1,536 份终局和原时钟重放。取[参考解](findings/reference/best.jsonl)或检查结果，先看[复现步骤](REPRODUCE.md)。[实验设计](DESIGN.md) · [路线决策](ROUTES.md) · [公开资料与预测](SOURCES.md)。原始工件留在仓库根目录的 `build/cf2291/offline5h`。没有最优性证明的结果均称为参考解。

第二阶段主攻[有序循环移位](findings/ordered.md)与早期修复，另有 32 图的独立 100 秒重复试验和官方本地评分器复算。上一阶段的常规提分改法未能稳定通过复测。

**16:14 优先交接**　[单异常费用与 V202、V202.1](findings/sweep.md) 解决了[前一批 V200](findings/affine.md)的单任务偏价反例。新候选各过 47 张定向压力及边界图，未证明普遍可行或普通提分。B 跨路线测试见[交接](TO_DOT.md)。

- dot 取件请读 [TO_DOT.md](TO_DOT.md)，回复可追加到 [FROM_DOT.md](FROM_DOT.md)。
- 上一轮入口见 [R17](../r17/FINAL.md)、[Dot R01](../dot-r01/ARCHIVE.md) 和[主账本](../../CF2291A_STATE.md)。云端私有快照的确定版本见[实验设计](DESIGN.md)。
