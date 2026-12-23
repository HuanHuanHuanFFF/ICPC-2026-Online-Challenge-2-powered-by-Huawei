# 工作区生命周期与峰值内存 / Workspace lifetime, ELF BSS and peak RSS

**Problem.** Reusing storage across nonoverlapping phases makes the static workspace smaller. Does that measurement alone show the process will use less resident memory?

## 字节数确实减少；RSS 的结论不同

两阶段的大工作区不会同时存活，因此原实现让它们复用同一地址。ELF 的 `.bss` 从 55,897,600 字节降到 47,574,528 字节，差 **8,323,072 字节**。这是构建产物的静态大小变化。普通进程与固定工作量诊断的峰值常驻集（peak RSS）却给出了方向相反的差值。因此该记录能支持前一项，不能支持“实际进程稳定节省相同内存”，也不能从 BSS 推出性能提升。

## 如何将证据迁移到其他程序

分别保留工作区活跃期或状态转换的约束、二进制段大小，以及进程级内存读数及其采样协议。运行比较要标明输入和是否插桩；如果不同协议的 RSS 方向相反，保留这个差异，不取其中一组作为普遍规律。

[原实现、二进制段记录与过程对照](../../archive/competition/evidence/validation/measured-resources/CaravanPhaseOverlay-evidence.tar.gz)
