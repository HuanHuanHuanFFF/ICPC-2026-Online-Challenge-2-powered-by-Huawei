# 完整窗口内的低谷复核

单一结论入口是[数学稿](../../../knowledge/full-domain-barriers.md)。此处使用自造小例和既存的 433 对自有答卷。[题面](https://codeforces.com/contest/2291/problem/A)只验最终排列，文中另加的步幅与沿途合法性用来研究指定两端之间的地形。全程没有运行参赛求解器、做隐藏测试或线上提交。没有等时提分结论。

## 预测与修订

1. [完整域与单缝](PREDICTIONS.md)、[观测位数](PROJECTION-PREDICTIONS.md)。先给交替链的手算预测，再做小域核验。[chains.py](chains.py)按实际邻接与整词差检验，\(k=2,\ldots,6\)，各一组等权和变权。对严格高于谷底的词投影，逐个枚举所有不超过三位的混合观测及不超过四位的奖励边观测，核对最小证书的完整集合。[记录](chains.json)保留计数。
2. [附加行列条件](MARGINS-PREDICTIONS.md)。[margins.py](margins.py)枚举 \(n\le5\) 的 153 种重标端点。两开关以上的 22 份中，10 份有额外中间排列。对其新增可读取边，逐格核对行列约束是否已确定该格。[记录](margins.json)也保留 5、6、8、10 任务各组真实矩阵与每个变动格的实际出现次数。十任务案例同链边的额外出现使“频率也相同”的猜想失败。加入固定槽才修复了这一条件。
3. [完整原分多重集](HISTOGRAM-PREDICTIONS.md)。[histogram.py](histogram.py)对八任务全部 \(8!\) 个排列检查共同先后与窗。四个 \(\lambda\) 值分别取 \(0.001,10,50,99.999\)。比较各维度直方图、配对恒等式、二和三任务的步幅。[逐词增益](histogram.json)使用整数毫单位，原分用高精度十进制重算。
4. [整块费用族](PRICE-PREDICTIONS.md)及[乘积阈值修正](PROJECTION-PREDICTIONS.md)。[prices.py](prices.py)对 \(m=1,2,3\) 逐词读取原始 token，在从 \(a>0\) 跨到 \(b>0\) 的每一对排列上比较两种步幅，逐个 \(t\) 核查阈值。\(m=125\) 只验证 9 个 \(t\) 的显式跳跃，两种步幅各一份。[原始结果](prices.json)中的 \(m=2,t=3\) 否证简单四倍预测。
5. [费用峰修订](PIVOT-PREDICTIONS.md)记录最初的 \(3/2\) 反例。精确上界是在识别反例后推得。脚本以有理数检查连续最低余量、离散最小点、端点和中间费用，另核 \(n=2,\ldots,5\) 的有限极端取值组合。输入单价取 1 或 10000，输出取 0 或 50000，其他单价与初始长度固定 1。共检查 34,720 份保序穿插的粗界，28,320 份位于选定路径上的中间排列核精确界。证明还经另一研究员逐式复核。未作 Lean 形式化。
6. [历史复核预言](HISTORY-PREDICTIONS.md)。[history.py](history.py)只读[既有数据接口](../../given-routes/README.md)中的原始任务词与[单缝证据](../../interpolation/certificates.tsv)。按每对两个 SHA 对齐、独立重建交替分量，逐个核对任务数、环数、分量数及所有原槽角可以读取的边并集。取固定 dip_mask 或 tight_mask，不另择最佳缝。原始输入的非零矩阵对角不影响这一只读统计，本次不查矩阵、预算或新分数。[记录](history.json)含逐对物理缝可选任务对数、域大小下界和输入摘要。独立小域 \(n\le7\) 直接在完整域枚举验证 5,913 对中的 40,319 个槽与 1,884 处跨分量物理缝。未把未过预算门的可行词误称为题面最终解。
7. [纯 DAG 识别维数](../../../knowledge/route-gauge.md)的独立复核在[gauge_check.py](gauge_check.py)。对 \(n=2,\ldots,5\) 的 406 个自然标号传递闭偏序、共 6,388 个线性扩张，按整行消元检查邻边秩、总秩、两类恒等式和隐藏基的独立性，核对闭式维数。逐项读数检查共 13,142 次。[分项记录](gauge_check.json)只涵盖该文纯 DAG 这一部分。

## 可单独检查的题面输入

[native.py](native.py)重建并逐字节比对 17 份[输入](inputs/)，使用仓库既有 [native_bytes](../../given-routes/native_input.py) 校验字段、矩阵对角、边和两份端点，再用另一份 [judge.py](../../structural-discovery/scripts/judge.py) 对窗口允许的完整排列逐个计分。按分层加入合法词并合并相差一次对调的连通分量，核对谷底。[逐份结果](native.json)含原始输入 SHA、完整域计数、十位原分和谷底整数读数。

- [profile_1_0.in](inputs/profile_1_0.in) 与 [profile_1_1.in](inputs/profile_1_1.in) 对应八任务 \(\lambda=0.001\)，两个端点为 12345678、42615387。文件名中 1 表示一毫单位。profile_50000 对应 \(\lambda=50\)。
- [pivot.in](inputs/pivot.in) 的两份端点为 123、231，唯一中间词为 213。数学差值 23.4202686402 与分别记十位再相减相差末位。
- 其余输入的矩阵、第二份端点与完整域分数可查 [margins.json](margins.json) 和 [native.json](native.json)。全部输入均以任务编号升序为第一个端点。编号超过一位时按独立整数读取。

## 复现

在仓库根目录执行，Python 3.14.0，标准库、单进程。不要关闭断言。脚本在内存重建，直接与冻结材料比对。history 需已有的自有探针包，默认路径为 E:/Download/CF2291A-probes.zip，也可设环境变量 CF2291A_PROBES 指向同一份原字节。缺该包时，其余六个脚本仍可独立运行。

~~~powershell
$dir = 'evidence/window-rigidity/extended'
foreach ($file in 'margins','histogram','chains','prices','native','gauge_check','history') {
    python -B "$dir/$file.py"
    if ($LASTEXITCODE -ne 0) { throw "$file failed" }
}
foreach ($line in Get-Content -LiteralPath "$dir/SHA256SUMS") {
    $digest,$file = $line -split '  ',2
    if ((Get-FileHash -LiteralPath $file -Algorithm SHA256).Hash -ne $digest) {
        throw "$file checksum mismatch"
    }
}
~~~
