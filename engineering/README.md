# 工程成果 / Engineering results

从你要判断的事情入手。这里只放可复用的方法、失败案例和验证程序；候选排行榜、参赛码演化与调参时间线归入[历史快照](../archive/README.md)。

| 问题 | 可引用的产物 |
|---|---|
| 本地开发分经过调权后，就能代表另一个评价域吗？ | [有限面板的不可校准证书](benchmarking/monotone-calibration-counterexample.md) · [标准库复核程序](benchmarking/verify-fixed-panel.py) |
| 某个改动提分了，为什么还不能说是该项机制的功劳？ | [消融对照与基线漂移](benchmarking/ablation-baseline-drift.md) |
| 轨迹中偶尔出现好解，是否说明实际程序变好了？ | [已知答案、在线发现与全预算终值](benchmarking/discovery-versus-endpoint.md) |
| 日志打印相同的浮点数，能否推出两个表达式相等？ | [舍入单元的精确证书](numerical-reliability/rounding-cell-certificates.md) · [可运行的两词见证](numerical-reliability/fixed-binary64-witness.py) |
| 局部改动正确，为什么整个程序仍可能违反硬预算？ | [完整进程的可行性核验](correctness/whole-process-budget-validation.md) |
| 原件恢复后，怎么区分同一实现、复算结果和事后重建？ | [基于源码与数据指纹的证据分级](reproducibility/identity-and-replay.md) |

These are bounded case studies, not performance promises. The raw data, unsuccessful controls, and source fingerprints are linked from each article.

实现与性能：[缓存失效与复用边界](implementation-contracts/snapshot-validity-and-scope.md) · [静态工作区与峰值常驻内存](performance-engineering/static-footprint-versus-peak-rss.md) · [回放时钟与自然截止时间](performance-engineering/replay-clock-versus-wall-clock.md)。三者分别给出可反驳的合同、实测字节数及配对记录，不把局部等价或对象码缩小写成整体提速。
