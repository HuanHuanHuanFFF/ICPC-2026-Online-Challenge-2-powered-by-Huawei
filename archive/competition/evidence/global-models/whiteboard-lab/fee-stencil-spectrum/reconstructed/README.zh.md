# CF2291A 白纸线：12 月 19 日云盘替换后的恢复包

**本包回答两个问题：哪些东西真救回来了，哪些只剩可信的结果摘要。** 不含官方提交、对手代码或隐藏输入。工作区不是也不仿造原 checkout。本文与下列中文证明是替换云机上重写的；没有把无法回读的旧原始数据说成现存数据。

## A. 已实际恢复，能对故障前的 SHA 核实
- [signed_volume.hpp](signed_volume.hpp)、[signed_census.cpp](signed_census.cpp)、[original-signed-census-driver.py](original-signed-census-driver.py)：分别逐字匹配旧 SHA。**旧 Python 驱动的路径/截止时间早已过期，仅存档，不要直接运行。**
- [signed-census-n500.csv.gz](signed-census-n500.csv.gz)：旧磁盘未能挂回。经唯一授权的一次单核重算，实际 6.4905 s，完整 gzip 1,121,439 字节与旧 SHA **ebca16299284edaf3240018da38b3b7c5a0ec58dcc1150616152d04c8d8f395c** 一致。含 124,750 个上三角原整数计数，借镜像覆盖 249,001 个有序 (u,v)。[重建记录](census-replay-evidence.json)、[一次性驱动](replay_census_once.py)。现存 signed_census.rebuilt 是新编二进制，**不称旧二进制同字节**。读现存 CSV 即可复算下表，不必重复跑 census。
- [native-contact-31.in.gz](native-contact-31.in.gz)：解压后的**输入原文**逐字匹配旧指纹 f4dc28008f990e5a88855b813d9fffce14d36f0526479a9b4b832f6fc060a66f；两个完整输出词也分别逐字匹配。未保存旧 gzip 容器 SHA，不能就压缩器字节作相同声明。[新独立穷举器](recover_contact31.py)、[核对记录](native-contact-recovery.json)。
- 原宿主自有 GaleBarge 的旧 SHA 1f530676f841925e1b7d2f4e32ca1070b8981ae4b12101cf8dc2fe3106e30de3 已在父恢复区 from-main/solvers/submitted/402677798-GaleBarge.cpp 现存原文核对。它**不是**旧插桩后的源文件。

## B. 新机上重新推导、运行，保全了完整语义或数学证据
1. **有符号两位移体积。** [证明](SIGNED-GEOMETRY.zh.md)＋[独立小校验](recheck_geometry.py)＋[实测](rechecked-geometry.json)。任意正负幅度下每个非平凡环恰长 (u+v)/gcd，可用标记行列式精确取总词量、各环数、单元/二元边缘及窗内真费用期望。任一个 chart 至多 F_(n+1)；不同幅度的图统一小于 1.617^n；全部不同物理词渐近为 (2+φ)F_(n+1)，均匀抽其中词的每任务平均绝对位移趋于恰 2。对 n=500，从现存 CSV 重新汇总的总数 / F501 = 3.6180339887974547765，不等幅词占 3.8876856998×10⁻²²。该分布不是高分解分布。
2. **原生顺序费用的滞后谱。** [证明](LAG-SPECTRUM.zh.md)＋[有理数与直接物理穷举](recheck_lag_spectrum.py)。以所有排列均匀、仅限反对称 lag 定价时，n=500 单 lag 最坏参数解释率：h=166 为 46.74298%，邻接 h=1 只有 1.19521%。从原价剖面两类核正交直接推导，有界 p 约束达到极值。不能解释为真实提分。
3. **滞后账本与丢边。** [普通数学完整证明](LAG-ERASURE.zh.md)＋[实际词小穷举](recheck_lag_erasure.py)。k≥2 个连续 lag 有精确擦除界 k，两个 lag 的恰两擦除歧义只有“首移末/末移首”。n500 可保 665/667 条而少付 249,500,000,000，原题分 +63.21003590。[EndpointWitness.lean](EndpointWitness.lean) 新机从真实完整词折叠原生费用，机核其置换、实际位置、每条正 lag 的保留条件、665/667 和两边的确切费用；**它不证明通用二擦除分类**。旧 TwoErasure500.genuine_shell 的源码/日志未逐字恢复；它与这个新例模块不是同一个定理。
4. **原生 DAG 和真目标。** [证明与范围](FRONTIER-AND-CONTACT.zh.md)；[SignedEdges.lean](SignedEdges.lean) 和 [日志](SignedEdges.lean.log)：对所有两位移任务的整张原生 DAG，两个正负蕴含与一条互斥是精确充要条件；等幅时对应四种间隔责任。两个新 Lean 模块均在 4.19.0 运行成功，未用 sorry/native_decide/自设公理。它们不认证搜索器、谱极限或一般 CF 最优。
5. **两个不同身份的 31 环见证。** 接触控制输入输出已逐字核对：指定 +15,−16 图中只有根/A/B 三词，A 在单任务分拆下 −100 对 B +100 被错杀，实际上 A 真优 +4.00728527、B +3.36976262。另一份[间隔环重建](recover_spaced31.py)：31 任务跨481槽、指定 +30,−32 原根外一词，+0.11293260196178778 与旧观测一致；**旧输入指纹不详**，文件名带 rebuilt。
6. **五排 200 开关**是故障前仅设计、恢复后首次实测的[明确新对照](check_domino_control.py)。在 {0,±100} 固定图内，2²⁰⁰ 个窗内词，却仅两个通过原 DAG。非根的 200 次交换缺一不可，涉及 400 任务，+30.73789361；不是强根实证，也不是旧 61 环控制的替代品。[独立文本解析器](audit_native.py) 从 3 份 n=500 原文重算全部 7 条输出词的 DAG/窗/计分，两个不同方向的原生费用整数和吻合，详见 [输出](parsed-native-fixtures.json)。
7. 文件 SHA 覆盖见 SHA256SUMS；所有新文章和核验器（明确列为字节相同者以外）**不是旧源码的逐字复原**。

## C. 已完成的旧研究，只保住当时的结果及指纹，不能冒称原始运行日志现存
[故障前断点凭据](pre-reset-receipts.json)保存旧命令输出所见数目与 SHA。尤其：
- [旧完整付费五臂](PAID-FIVE-ARMS.zh.md)：12 图 ×5 臂=60/60 真合法，4.52s 单核，free−两个原版均值 +0.04213，但 free−等成本 sham −0.00760，**free 0/48、literal 0/48 采用**。不支持真实因果提分；没有重跑 60 局，也没有重造不可重复的计时轨迹当作原件。五臂宿主钩、展开源和原 60 词日志目前只有旧指纹。
- 指定长间隔单环族：37 个冻结原根、382,573,994,444 几何可能、10,301 非空锚安全切线上界均≤0；是**这一族**的完整无改善结论。短单环整批、亲本形状回放、61 环压力、333 个多环真目标小图证书及 2 环预算反例等原始多图文件未回读；旧数字逐项在 receipts，详见 FRONTIER-AND-CONTACT。
- 旧 Lean 来源：LagLedger、LagErasure、TwoDisplacements、TwoErasureBridge、TwoErasure500、ThreeSigns 等旧文件并未逐字恢复；不会用新模块冒名顶替。除当前列出的两份日志，旧机“已机核”的陈述仅沿用当时直接记录。

## D. 故障时明确未完成，不能借构造例外推
37 根的 g=1 接触环、37 根的窗内精确矩、37 根原 DAG 多环 frontiers、普通根的全 d 多米诺 panel 均没有可恢复的完整实测。不能把半批记录变成整批阴性或阳性。没有任何正式提交、推送、隐藏测试或对手代码访问；本恢复无新的长基准。

## 验证
轻量复核（不启动全量 census、不写输出）：
    bash quickcheck.sh
其中 Python 仅标准库；Lean 路径优先取环境变量 LEAN_BIN，再取父目录恢复好的 Lean 4.19.0。只核对文件：
    sha256sum -c SHA256SUMS
不要把全新生成的时间轨迹与旧 paid 记录等同。要重新做正式时钟实验，仍须任务方另外授权和共享互斥锁。
