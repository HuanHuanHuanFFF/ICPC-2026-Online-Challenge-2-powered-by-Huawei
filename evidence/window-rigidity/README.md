# 给定端点的槽位拼接与完整窗口

结论、定义与证明集中在[数学稿](../../knowledge/window-rigidity.md)。本目录只含自造有限例、证明核验和[相邻换位稿](../../knowledge/braid.md)的独立复算。未读取比赛选手代码、隐藏数据或实交回执。所有单例取自[公开题面](https://codeforces.com/contest/2291/problem/A)允许的参数，抽象计数不假设存在更高分的解。

## 实验次序

1. [首轮预测](PREDICTIONS.md)区分按原槽拼接、保留共同先后、放开至整窗三种域。首轮指数下界被手算的五任务例否定。
2. [完整域计数预测](PREDICTIONS-2.md)在端点枚举前给出。乘积下界保留。要求分段连续太强，最小反例为 1234 到 4321，两个换位环嵌套。各类最早见证见 [census.json](census.json) 的 first 字段。unexpected_equal 用的是当时错误的连续分段条件。
3. [拼接极值与修正预测](PREDICTIONS-3.md)中位移 3 的普遍路径猜想被 14 任务三叉星否定，见 [independent.json](independent.json) 的 branch 字段。多亲只保留同选条件失效的反例和数量极值，未做一般关系族实验。
4. [配对环预测](PREDICTIONS-4.md)后按交替图分组计数，见 [pairs.json](pairs.json)。完整域和方向词的等号分类是在看到首轮计数后提出，再由同一小域复核，另给演绎证明。
5. [相邻换位独立复核计划](BRAID-PREDICTIONS.md)写在阅读作者手稿之后，见 [braid_check.json](braid_check.json)。

## 独立性与覆盖

- [census.py](census.py)按合法前缀计数，按环对检验蕴含。第一份排列恒等，第二份以任务对应的目标位置向量 b 记录，索引从 0 起。n 从 1 到 7 逐一枚举，没有抽样和随机种子。
- [independent.py](independent.py)另按全部候选排列逐列建立位置、先后真值表。直接求满足窗、共同边和原槽限制的交集，用槽位合并构造分量，用标签交替次数构图。5,913 对端点共 25,935,017 个候选排列，132,561 个合窗，103,369 个同时满足共同先后。逐对比对修正前后方向词集合、乘积下界、等号、321 条件、二元环界及每种环长分组的极值。不使用首个程序的转移。末次复核另逐图检查了所有相距至少最大位移的切口对，核对两侧弧共用中间槽的界。
- [pairs.py](pairs.py)在二元环中独立选择每个符号可以占据的槽集，再与互补槽集配对。对 2 至 6 对的全部 11,463 份配对，3,110 份连通。独立程序改用每个区间内两种符号的数目，要求各自不少于完整落在其中的弦数。对单个符号，这些条件足以给任意弦子集找到不同槽，因为弦窗的并分解成不相交区间，各自满足 Hall 条件。两符号分用不交槽。独立程序核验全部方向词数下界及其等号，完整排列数在 n≤7 时有独立真值表复核，n>7 未再做全排列复算。
- 边数极值在 2 至 4 对两两交替的槽上枚举全部有效先后边子集。独立程序另按原公式逐位累加 token，检查 k=2..250 的先后边不共用任务例和交替链，以及 k=4..250 的小位移构造。每份都检查任务、两端窗口、原边、边数、整数费用和导出的双向可达性。质量取每项 1、增益风险均为零，分数只作口径核查。500 任务时 B=125750，原分 0.3649597631。另验 n=3,4 的 263 组三亲和 4 组多亲矩形小例。
- [braid_check.py](braid_check.py)逐个枚举所有共同链展开传播界，每份整窗单独在无向诱导图上量距离。n≤5 的 142,787 组端点与窗中有 6,338 组阻断。首尾交换例 n=2..9 独立搜索实际距离，n=500 只核给定路径的 248,503 次相邻交换及每对出现次数。四组预算例用相同标签固定内部次序的符号词，逐位算费用，再做双向分层遍历。m=3 的余量 2 和 3 分别为 42 和 40 步。未用该小域回推普遍定理。

## 复现

在仓库根目录用 PowerShell 执行。Python 3.14.0，Lean 4.33.1 标准库。脚本重算并对比同名冻结 JSON，不改写数据。请保留 Python 默认断言。SHA 清单为相对仓库根目录的原始文件字节。

~~~powershell
foreach ($file in 'census','pairs','independent','braid_check') {
    python -B "evidence/window-rigidity/$file.py"
    if ($LASTEXITCODE -ne 0) { throw "$file failed" }
}
lean -j1 evidence/window-rigidity/SlotClosure.lean
if ($LASTEXITCODE -ne 0) { throw "Lean failed" }
foreach ($line in Get-Content -LiteralPath 'evidence/window-rigidity/SHA256SUMS') {
    $digest,$file = $line -split '  ',2
    if ((Get-FileHash -LiteralPath $file -Algorithm SHA256).Hash -ne $digest) {
        throw "$file checksum mismatch"
    }
}
~~~

[SlotClosure.lean](SlotClosure.lean) 的两个导出定理均只报告 propext、Classical.choice、Quot.sound。该核验覆盖二亲原槽全排列与共享约束的充要条件，没有形式化其余计数证明。未开发求解器、运行终分对照或推断实交收益。
