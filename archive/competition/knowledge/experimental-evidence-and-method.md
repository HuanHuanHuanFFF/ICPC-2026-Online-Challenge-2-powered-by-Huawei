# 实验与分数：什么真的涨了，什么还不能归因

**最高是 912.247，最后一次已核正分是 911.121，两者不是同一份代码。** 截至 12 月 21 日 14:00 北京封仓，没有刷新历史纪录，也没有 920 或终测成绩。[冲刺交接](../evidence/validation/official-submissions/dec21-sprint-handoff.json)最后一次核对站点是当天 **05:45:59 北京**；14:00 是封存时间，不是重新查分时间。本页只用本人的归档及自造材料，不分析官方测试点，也不估计排名或未来得分。

|问题|有回执的答案|
|---|---|
|整个归档中最高的初测整稿？|CaravanQuayGale **#402832037，912.247**。12 月 19 日 15:22:14 UTC 受理，原始源码 SHA-256 以 `c441cbc2` 开头。[33 份整稿的原始登记](../evidence/validation/official-receipts/submissions-dec19-final-0200.json)|
|12 月 21 日这一轮最高？|CaravanAnchorPrice **#402995367，912.016**，低于历史最高 0.231。|
|最后核到的正分？|CaravanPacketQuota **#402996565，911.121**，4468 ms。前一份 CaravanLiveQuota **#402995989，911.882**。不能将两个名称或分数互换。[六份聚合回执](../evidence/validation/official-submissions/dec21-resumed-aggregate.json)|
|拿到多少新提交号？|该轮 **8 个**，不是“8 个封存号 + 6 个聚合号 + 2 个单独回执”。另有 23 个待交候选没有受理号，包括 SparseGauge。上一轮实际交的 [SparseSync #402940586](../evidence/validation/official-receipts/402940586.json) 是 911.481、4484 ms、58032 KB，不能移给近名程序。|

## 从本人记录找到任一次实交

[按受理号查 678 条记录](../evidence/receipt-audit/own-pretest-index.tsv)；[用来源键找 33 份原件](../evidence/receipt-audit/own-pretest-sources.tsv)。**一行是一个受理号，不是一个版本名、一个测试点或一个结果快照。** 共 669 个有分数台账的 ID（365 条记分、304 条标为 `PARTIAL`，均为正分），1 个只有旧交接转述的数字，5 个编译失败或编译超时，2 个在所引快照中只见排队，1 个有号未记分。不把未交、待评或无分写成零分，也不把这 678 行等同于平台账户的完整历史。

- **版本固定。** F = `35e610152b5eba99b04094a976f1a09455f84a55`，递归树 7,247 个文件条目，其中 `evidence/` 6,785 个；H = `13952a25aa9d5c284e3cb578506b81bcdb2252ad`，6,249 个文件条目，其中 `research/experiments/` 5,920、`research/solvers/` 289、`research/review/` 13。检查的是两棵完整未截断树；**不是逐个重跑了这么多实验**。已迁出 F 的文件从 H 的固定路径读取，不从同名新文件猜测旧内容。
- **查哪段。** H1–H8 收早期到 R17 的 238 个 ID；H9–10 是 R01 的 29 个；H11–14b 是 48h 的 A 线 202 个；H15 是 B 线 47 个；H16 是 Combo 85 个；F1–3 是后续 60 个，F4 是 12 月 20 日的 9 个，F5–7 交叉登记了最后冲刺 8 个。旧 [版本索引](https://github.com/HuanHuanHuanFFF/ICPC-2026-Online-Challenge-2-powered-by-Huawei/blob/13952a25aa9d5c284e3cb578506b81bcdb2252ad/research/CF2291A_VERSIONS.md)中 232 个不同的提交链接均可在新表找到。F3 的 33 个已包含更早快照的 27 个，不能再加。`@row` 是文件行，`@submissions[…]` 等标志指原 JSON 项；每个来源另列最后一次路径提交的 SHA 和 UTC 时间。
- **日期与绑定分开。** `record_time` 只抄来源记下的创建、提交或观测时间，类型在 `time_kind`；只有分钟/区间的保留原精度，86 条没有事件时刻，不能用文件提交日期冒充。`SHA256_BYTES` 466 条：原始源码字节的 SHA-256 与表内声明相符；`GIT_BLOB_BYTES` 6 条：回执指向具体 Git blob，另重算 Git ID 和 SHA-256，后者不是站点提供的值；`DECLARED_SHA256` 152 条：有旧指纹，本轮未匹配到所选原件，不等于源码全仓遗失；`ID_ONLY` 53 条在所引台账内只绑分数/状态与 ID，不否认别处有候选原件；`HANDOFF_ONLY` 1 条是 SprayLive #402711035 的 912.021，不拿同名源码补证。所有 33 个来源文件均按原始字节核过 Git ID 与 SHA-256。源码绑定回答“交了什么”，不证明编译等价或分数可重复。
- **没有原件的范围可以再缩小。** 152 个只留声明指纹的 ID 中，151 个还留有文件长度。以长度在 F、H 两棵树的全部 13,129 种不同 Git blob（不限扩展名）中筛，142 个 ID 没有同长对象，另 9 个各只有一个同长对象，逐个取原始字节重算均不符。余下 A4p #402546126 没有受理原件长度。这个排除仅针对两棵树中直接存放的单文件，不排除分卷内、别的提交或本机另存。
- **实际回查一笔。** V44.3 #402052595 → `H4@row 36`。在有历史对象的仓库执行 `git show 13952a25aa9d5c284e3cb578506b81bcdb2252ad:research/experiments/round14/submissions.csv | sed -n '36p'` 得 910.301 与原始 SHA-256；`git cat-file blob 28d992c130879b0a7326d55e625f748e182aacd3 | sha256sum` 可核到同一源码。无需运行该程序。
- **这不是单调曲线。** 选几个作为检索点：V1a 883.184 → V5 900.868 → V21.1 #401938423 得 910.175（H2 旧表简称 V21），V44.3 910.301，V131 910.620，V166 910.740；R17 最后一份 V166.3 实为 910.608。往后 D175 911.306、AL262 911.834、Combo 的 SeamBlocks 911.917、GaleBarge 911.967，再到 CaravanQuayGale 912.247。每个数字对应一份完整程序的初测；没有把不同稿、不同点或历史样本拼作一份新成绩。

## 成功与失败，各自能说明到哪一步

|历史问题|留下的对照或见证|允许的结论|
|---|---|---|
|自测更高，为什么有时线上更差？|[12 月 15 日转移审计](https://github.com/HuanHuanHuanFFF/ICPC-2026-Online-Challenge-2-powered-by-Huawei/blob/13952a25aa9d5c284e3cb578506b81bcdb2252ad/research/review/CF2291A_transfer_20261215.md)及[逐报告 CSV](https://github.com/HuanHuanHuanFFF/ICPC-2026-Online-Challenge-2-powered-by-Huawei/blob/13952a25aa9d5c284e3cb578506b81bcdb2252ad/research/review/local_cf_20261215.csv)：R14 的 46 份强基线配对报告有 30 份本地升，其中 26 份 CF 反降。按有序版本对去重，37 对里有 21 对每份本地报告都升，其中 19 对线上降。反向例：V44.3 对 V44 本地约 −0.013，CF 为 910.301 对 910.242。|不能用单个自造面板做硬淘汰。R15 直接父子组 13 个本地正向者没有线上倒退，但这 13 个父本仅 885.266–897.569。既有强基线或弱父代、是否实交、事后复评都改变样本；26/30 不是未来错判率。|
|已有修复、变快，为什么不能直接换算分数？|[R17 复盘及原日志索引](https://github.com/HuanHuanHuanFFF/ICPC-2026-Online-Challenge-2-powered-by-Huawei/blob/13952a25aa9d5c284e3cb578506b81bcdb2252ad/research/experiments/r17/FINAL.md)：24 个固定工作配对轨迹、随机状态与终词一致，吞吐比几何均值 1.041，仅 14 对更快。另一次消融，短预算 24 对总差 +1.274，完整预算另一批 12 对 −0.500。V166.3 令 11 个既有见证合法，整稿却比 V166 低 0.132。|固定工作能核见过的状态；样本与时限一起换了，不能单独归罪于时限。初测下降亦不是“防超支成本 0.132”。|
|数学结果有无独立落地？|[M 线交接账](https://github.com/HuanHuanHuanFFF/ICPC-2026-Online-Challenge-2-powered-by-Huawei/blob/13952a25aa9d5c284e3cb578506b81bcdb2252ad/research/experiments/dot-48h/M/H48-final/H48_SOURCE_AND_TRANSFER_LEDGER.md)：T641 的一张自造图，工程方预锁 5 档，完整档比较 2,948,090 对、找到唯一正词，输出指纹吻合。T489 相关 A339/A340/A341 整稿 910.880/911.067/911.298，均低于强父 AL262 的 911.834；三稿还改了子源和续搜。|前者是**一张预定夹具**的独立重现；后者有真实线上整稿，却无单部件归因。不能把相邻三稿上涨或几百万候选当作独立多图证据。|
|长离线实验、入口优势能转成终局吗？|[离线 10h 交接](https://github.com/HuanHuanHuanFFF/ICPC-2026-Online-Challenge-2-powered-by-Huawei/blob/13952a25aa9d5c284e3cb578506b81bcdb2252ad/research/experiments/offline10h/TO_DOT.md)：V213 对 AL262，三个批次共 180 个输入原分均差 +0.02050，主 96 图 +0.01325；本轮没有 CF 实交。[H6 四父融合](search-history.md)：48 张新图中 36 个真混合起点，入口均差 +0.06667，同一 12M 工作续搜后 −0.00330。|同一机制可以在入口起作用而终点未保留；离线单图原分、固定工作终点、5 秒整稿初测是三个问题。|
|历史最高是否证明六块联合搬运带来 +0.280？|[旧 21 个正分对新 33 个正分及六图对照](receipt-audit.md)：批最高差 +0.280，均值差 −0.000874，中位数差 −0.015。插桩写回 13 次，其中 10 次固定当时报名只需一块可重现，占即时原分增量 79.28%。六图写回减付费弃用（D−P）均差 +0.002014，2 胜 4 负；弃用减跳过（P−N）也有 +0.034984。|最高属于精确整稿；13 次是已出现的事件，不是删掉其余代码的反事实。六图使用一次初始顺序再轮换，在所述条件随机化下 D/P 只可能整板互换，不是 6 个独立抛币。旧六图首跑比该稿实交晚约 29 分 32 秒，不能追认为提交前筛选。|
|初测过关能否证明合法或终测安全？|B 线 [H48 总结](https://github.com/HuanHuanHuanFFF/ICPC-2026-Online-Challenge-2-powered-by-Huawei/blob/13952a25aa9d5c284e3cb578506b81bcdb2252ad/research/experiments/dot-48h/B/H48-after/H48_REVIEW.md)：ProbePrice #402397191 初测 911.497，另有提交原件的 n=48 超预算 403,550 见证。[现行 Caravan 的 60311 原收据](../evidence/validation/cold-fallback/current-60311-process-audit.tar.gz)：同一自有图上一次实跑 4.524544 CPU 秒，输出与历史 Gale 逐字相同，DAG/窗过、进程正常退出，费用 271,233,854 大于预算 269,670,443。|合法性需要独立硬费检查；一个真反例已能否定无条件安全，但不能给出故障频率。另有合法排列不证明运行时曾保存它。|

## 三种会把结论翻号的记账方式

1. **改参照，不改成绩。** [六图逐稿表](../evidence/receipt-audit/panels.csv)从 F3 的 33 稿中只找到 20 稿符合条件的完整配对板，其中 18 稿有原输出。候选减各自双 Gale 均分与官方总分的秩相关，合并这 20 稿是 +0.260，仅用实交前已跑完的 14 稿是 −0.231，限同一套六图的 17 稿是 +0.020。单独固定这 14 稿，改用绝对候选均分、减第一基线、减第二基线得到 +0.019780、+0.059341、−0.371429。[参照敏感性](../evidence/receipt-audit/reference-sensitivity/REPORT.zh.md)另标 14 稿中仅 12 有原输出；[单位复核包](../evidence/receipt-audit/reference-sensitivity/fixed-score-unit-check.tar.gz)还发现逐图优劣不变，换分数尺度后 14 个六图均差中 2 个换号、91 个版本对中 10 个换序。不能把单图原分当 CF 总分，或用一次负相关断言永不泛化。
2. **改分母，或换一只钟。** [断档与补齐审计](../evidence/validation/closed-loop-panel/fixed-recovery/censoring-aggregation-audit/REPORT.zh.md)：旧 gzip 留 232 行；203 个后续物理记录含 3 个重合键，合为 432 个唯一“图×种子×臂”，即 12×12×3。臂 4−1 在旧各臂各自平均时 −0.000596，仅比同键 77 对变 +0.000702。臂 4−6 在 77 对 +0.000689，补全 144 对后 −0.000745，虽为 70 胜 10 平 64 负。缺失图组不是新运行变坏。[时钟复核](../evidence/validation/closed-loop-panel/fixed-recovery/censoring-aggregation-audit/CLOCK-COMMENSURABILITY.zh.md)在相同 67 对上，外壳 CPU 均差 +0.482 ms、墙时 −0.261 ms，甚至每个单对方向一致。旧 232 行缺进程时钟，不能拿程序钟或工作量伪钟回填。
3. **把源码、可执行文件和运行当成同一单位。** [125 个已冻 ID 的核查](../evidence/receipt-audit/reference-sensitivity/fixed-official-source-repeatability.tar.gz)在自己范围内是 125 份不同源码、118 个有分；并非全历史无重复源码。H4 直接记录了 V22.1 同一原始 64,800 字节：#401982984（GCC14/C++23）910.191，#401983746（GCC13/C++20）909.695。618 个具有旧源码 SHA-256 声明的 ID 中，只有这一组不同 ID 共用声明值；编译器/语言一并变了，这 0.496 **不是**同二进制重复方差。[同一 ELF 对照](../evidence/validation/measured-resources/same-elf-control-drift.tar.gz)与[ABBA 漂移界](../evidence/given-routes/endpoint-recurrence/fixed-abba-trend-identification.tar.gz)说明另一方向的问题：ParentRows 四个按序 CPU 读数在“单调漂移 + 常数代码效应”模型内至少有 159.1205 ms 残差；是该模型下界，不是机器噪声上界。

## 复核入口、缺件与下一次归档

- [`verify-research.py`](../tools/verify-research.py)查 `solvers/catalog.tsv` 的 234 个源码字节指纹、一个回放 ZIP 的完整性和一个固定反例；F 的 `solvers/` 实有 357 个 C++ 文件。[`verify-mathematics.py`](../tools/verify-mathematics.py)的证据递归范围仅 21 个目录（其下共 3,871 个文件条目），按规定名称验清单、JSON/压缩数据、链接与若干语法标记；另扫 `knowledge/` 顶层文档链接，并核 12/19 的 33 个提交原件及 943 个冻结端点记录；既不是全仓证明、Lean 编译，也不是最后 8 份回执检查。[回执审计脚本](../evidence/receipt-audit/audit.py)与[分卷读取器](../evidence/receipt-audit/archive.py)读六套、20 个分卷；12,623 是归档成员数，不是独立实验数。本次复盘未编译或运行求解器。
- **能读回不等于原环境可一键重跑。** 早期 [core13 账本程序](https://github.com/HuanHuanHuanFFF/ICPC-2026-Online-Challenge-2-powered-by-Huawei/blob/13952a25aa9d5c284e3cb578506b81bcdb2252ad/research/experiments/core13/ledger.py)在 `research/` 下查 20 个旧名字；冻结 H 中这 20 份均位于 `research/solvers/`。读旧账时按原字节/输出验证，勿把迁移后的路径错误解释成假成绩。[22 张旧图](../evidence/README.md)的合规副本清零未读取的对角；已测耗时仍属于原字节。[12/19 恢复记录](../evidence/CLOUD-RECOVERY.md)区分原件、重建和后验复核，列有未找回的原逐行记录、部分 Lean 工程。[12/20 恢复记录](../evidence/recovery/2026-12-20-cloud-workspace-incident.md)保住远端 `f2c920d`，后续 SparseSync 恢复到同一原件并取得受理号，不等于旧整包原收据均恢复。[当时 CPU 账](../evidence/recovery/confirmed-compute-reconstruction.md)的实物下界 195.131541 秒与含回滚前观察的 212.151671、233.938338 秒逐层包含，不能相加，更不是整赛期算力、token 或费用。
- **后续只需把三道审计门分开。** ① 每个提交号留受理/核分时间、状态、原始字节 Git/SHA256、行尾、编译器与二进制身份，缺什么留空；阶段最高和最后有效分单列。② 每项效果主张先写对照、单位、入组时点和缺失规则；“定向见证/入口/等工作终点/等时终点/官方整稿”分栏，同图同种子配对，不把启动次数、多个候选或同源版本当独立图。③ 每次交接在远端读回不可变清单，区分原输出、仅摘要及灾后重建；把重现对象、已知反例和下一步确实缺的证据写在同一行。缺原件的结论降级，不因一个小面板“差零点几”作硬否决。

两张 TSV 是本次冻结快照，不是抓取平台或持续维护的流水线。
