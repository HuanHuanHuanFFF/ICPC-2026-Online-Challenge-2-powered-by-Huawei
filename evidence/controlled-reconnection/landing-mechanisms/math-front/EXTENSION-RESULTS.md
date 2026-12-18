# 后续两小时：机制、编译与独立核对

同名文件的 SHA 唯一确定可交字节。下表只列完成实物核验的源。竞赛链路由主线统一提交，所有本机数据均不是 CF 回执。

## 单机制真实入口

|名称|SHA256（完整）|LF/CRLF|CPU及墙<5、恰额|
|---|---|---:|---|
|CF2291A-DuoRivetLiteFull.cpp|`ec9d60f863e013e372cfcb9d14ad722eafd333af33733dd406fa62ce3730ba4a`|62917/63214|6/6 CPU、6/6 墙、4/4 等额|
|CF2291A-GapQuiltLiteFull.cpp|`05a0e4113f9977ad56a58cbf75dcda6e305cd383424f7a4ba1ffcde2e4ab83ba`|63717/64019|6/6 CPU、6/6 墙、4/4 等额|
|CF2291A-OrphanQuayLiteFull.cpp|`a972efbee3c4ebfe500ed5d8139b351e5bf6be49ad3357766503e8636a633242`|61759/62050|6/6 CPU、6/6 墙、4/4 等额|
|CF2291A-PriceBerthLiteFull.cpp|`e0ae02a322efe70cdfa29bfea88f050a315ad3d87c593f146aa0f3110a101faa`|64019/64452|6/6 CPU、6/6 墙、4/4 等额|
|CF2291A-RivetQuiltLiteFull.cpp|`d606e9de8492dc03a3b64dc466a57eeeccd82940908bd92ab60fb507a93c9fed`|61520/61809|6/6 CPU、6/6 墙、4/4 等额|
|CF2291A-ShelfHoldLiteFull.cpp|`0ab8579555bf2bd0b6549819974a6d3e40ec9c4d315fb7d02e544bfa9015bc2a`|62034/62328|6/6 CPU、6/6 墙、4/4 等额|
|CF2291A-ShelfLiftLiteFull.cpp|`d8115af9dc7be0f2eadc2f1e2198f5ac63e81e0a214d73c67eb17417293e57a3`|62114/62409|6/6 CPU、6/6 墙、4/4 等额|
|CF2291A-SideSponsorLiteFull.cpp|`3d0e9184996bb36b3e6dcc5a5ab5c5e0feec1fecab56305566affb371020aa15`|62367/62664|6/6 CPU、6/6 墙、4/4 等额|
|CF2291A-TwoBerthLiteFull.cpp|`842396e9f1e0a511fe3a5eca5cf4a39e5b1ae4b4ff10b0fd3c79efcefdf5d1b2`|63752/64059|6/6 CPU、6/6 墙、4/4 等额|

这八份会改变行为的新版不是八个独立算法：两份测试旧保管词的用法，另六份是相关的单切缺口修复线。只改编译/时钟的版本另标。ShelfLiftLite 写回最佳但不重置正在走的词；SideSponsorLite 只把真实保险词借给原有两构造，并逐词复核子代。ShelfHoldLite 是同编译/双钟、同失败保底的纯保险对照，不是另一种新算法。GapQuiltLite 仅含自有的单切口一/二缺口填补，不含主线的同差集双切组件。

- [policy-lite/ordinary](evidence/policy-lite/ordinary/summary.json)：cases=8, physical_outputs=48, all_valid=True, under_wall5=48, max_cpu=4.313486, max_wall=4.585312983996118, maxRSS=48868
- [policy-lite/trace](evidence/policy-lite/trace/summary.json)：cases=8, physical_outputs=32, all_valid=True, under_wall5=32, max_cpu=4.091959, max_wall=4.575651786013623, maxRSS=51444
- [gap-quilt-trace](evidence/gap-quilt-trace/summary.json)：physical=16, graphs=8, all_valid=True, under_wall_5=16, maxcpu=4.134333, maxwall=4.570465864002472, maxrss=48696, terminal=1, saves=162, all_offers=216, mean_paid_stored=0.018119856875
- [gap-quilt-ordinary](evidence/gap-quilt-ordinary/summary.json)：physical=48, graphs=8, all_valid=True, under_wall_5=48, maxcpu=4.04316, maxwall=4.562629025997012, maxrss=48608
- [rivet-live-ordinary](evidence/rivet-live-ordinary/summary.json)：physical=48, graphs=8, all_valid=True, under_wall5=48, maxcpu=4.090674, maxwall=4.56807186298829, maxrss=50700
- [rivet-live-trace](evidence/rivet-live-trace/summary.json)：physical=16, graphs=8, all_valid=True, under_wall5=16, maxcpu=4.094437, maxwall=4.541766180002014, maxrss=48708, terminal=1, saves=24, tracks_positive_save=13, tested=24204, distinct_retained=5850, mean_paid=0.025395260625
- [duo-rivet-live-trace](evidence/duo-rivet-live-trace/summary.json)：physical=16, graphs=8, all_valid=True, under_wall5=16, maxcpu=4.0673129999999995, maxwall=4.542366656998638, maxrss=49708, terminal=2, saves=31, tracks_positive_save=15, tested=83972, distinct_retained=9691, mean_paid=0.024432566875
- [duo-rivet-live-ordinary](evidence/duo-rivet-live-ordinary/summary.json)：physical=48, graphs=8, all_valid=True, under_wall5=48, maxcpu=4.072038, maxwall=4.649841334001394, maxrss=49880
- [orphan-quay-live-trace](evidence/orphan-quay-live-trace/summary.json)：physical=16, graphs=8, all_valid=True, under_wall5=16, maxcpu=4.0625350000000005, maxwall=4.549875900003826, maxrss=49420, terminal=2, saves=35, tracks_positive_save=10, tested=225756, distinct_retained=12317, mean_paid=0.02608227
- [orphan-quay-live-ordinary](evidence/orphan-quay-live-ordinary/summary.json)：physical=48, graphs=8, all_valid=True, under_wall5=48, maxcpu=4.502108, maxwall=4.598901126999408, maxrss=49212
- [two-berth-live-trace](evidence/two-berth-live-trace/summary.json)：physical=16, graphs=8, all_valid=True, under_wall5=16, maxcpu=4.077133, maxwall=4.559351955002057, maxrss=51304, terminal=1, saves=11, tracks_positive_save=7, tested=1961944, distinct_retained=11391, mean_paid=0.0246346875
- [two-berth-live-ordinary](evidence/two-berth-live-ordinary/summary.json)：physical=48, graphs=8, all_valid=True, under_wall5=48, maxcpu=4.470666, maxwall=4.5839916830009315, maxrss=51340
- [price-berth-live-trace](evidence/price-berth-live-trace/summary.json)：physical=16, graphs=8, all_valid=True, under_wall5=16, maxcpu=4.039277, maxwall=4.540775519009912, maxrss=47036, terminal=0, saves=8, tracks_positive_save=5, tested=1404600, distinct_retained=10648, mean_paid=0.025458878125
- [price-berth-live-ordinary](evidence/price-berth-live-ordinary/summary.json)：physical=48, graphs=8, all_valid=True, under_wall5=48, maxcpu=4.456627, maxwall=4.565154884010553, maxrss=49092
- [orphan-shadow](evidence/orphan-shadow/summary.json)：real_runs=16, independent_cohorts=2, new_R=8, historical_family_L_new_trajectory=8, all_valid_and_CPU5=True, under_wall5=16, ordinary_domain_labels_can_overlap_by_word=True
- [compile-fixed-broad](evidence/compile-fixed-broad/summary.json)：complete_fixed_sets=32, independent_input_hashes=8, physical_runs=192, all_five_integer_outputs_native_work_and_deposit_streams_equal=True, stage_fresh=16, stage_mature=16, work_units_in_completed_all_arms=1388269458
- [compile-coverage-base](evidence/compile-coverage-base/summary.json)：complete_graphs=8, measured_full_outputs=48, repeat_per_arm=2, all_legal=True, max_CPU=4.529685000000001, max_wall=6.642120695993071
- [compile-selective-fixed](evidence/compile-selective-fixed/summary.json)：physical=48, graph_count=8, all_archived_words_hashes_native_work_and_events_equal=True
- [compile-policy-c20](evidence/compile-policy-c20/summary.json)：runs=12, all_valid=True, all_wall5=True, all_cpu5=True
- [compile-cpu-normal-contrast](evidence/compile-cpu-normal-contrast/summary.json)：physical=96, generator_inputs=8, under_wall5=95, under_CPU5=96, all_valid=True, largest_CPU=4.554463999999999, largest_wall=5.085442272000364
- [compile-ports-preprocessor](evidence/compile-ports-preprocessor/summary.json)：
- [compile-coverage-scopes](evidence/compile-coverage-scopes/summary.json)：complete_graphs=8, measured_full_outputs=80, repeat_per_arm=2, all_legal=True, max_CPU=4.5343659999999995, max_wall=5.343889332012623
- [dual-clock/control](evidence/dual-clock/control/summary.json)：graphs=4, runs=20, all_physical_valid=True
- [dual-clock/strict5](evidence/dual-clock/strict5/summary.json)：all_retained_including_failure=True
- [gap-native-a pilot-summary.json](evidence/gap-native-a/pilot-summary.json)
- [gap-native-a summary.json](evidence/gap-native-a/summary.json)
- [rivet-a pilot-summary.json](evidence/rivet-a/pilot-summary.json)
- [double-rivet-a pilot-summary.json](evidence/double-rivet-a/pilot-summary.json)
- [orphan-native-a pilot-summary.json](evidence/orphan-native-a/pilot-summary.json)
- [berth-native-a pilot-summary.json](evidence/berth-native-a/pilot-summary.json)
- [gap-native-d pilot-summary.json](evidence/gap-native-d/pilot-summary.json)
- [gap-native-d summary.json](evidence/gap-native-d/summary.json)
- [rivet-d pilot-summary.json](evidence/rivet-d/pilot-summary.json)
- [double-rivet-d pilot-summary.json](evidence/double-rivet-d/pilot-summary.json)
- [orphan-native-d pilot-summary.json](evidence/orphan-native-d/pilot-summary.json)
- [berth-native-d pilot-summary.json](evidence/berth-native-d/pilot-summary.json)

可复核原始表、图哈希、源码来源和边界见 `EXTENSION-INDEX.json`；普通分、同轨净收益、弱点验证与单例反证分别记录，勿相加。

## 实际五秒入口与同轨归因

**GapQuilt**：1/16 个实际被计费入口改变同轨的最终输出。1:1 +0.0072707 原始逐次现象：evidence/gap-quilt-trace/rows.jsonl。
累计保留 162 次；这个数字不是独立终局胜数。
同预算完整源（普通图，非同轨反事实）：GapQuilt_minus_GapNoop -0.0057941 [-0.0298290, +0.0133352], GapQuilt_minus_ShelfHold -0.0191152 [-0.0591386, +0.0175877]；48 次。

**RivetQuilt**：1/16 个实际被计费入口改变同轨的最终输出。3:0 +0.0013256 原始逐次现象：evidence/rivet-live-trace/rows.jsonl。
累计保留 24 次；这个数字不是独立终局胜数。
有保存的完整父母词、物理中间词、生成结果和最终原词已独立重构。
同预算完整源（普通图，非同轨反事实）：Rivet_minus_GapNoop -0.0263799 [-0.0522431, -0.0036574], Rivet_minus_GapQuilt -0.0240347 [-0.0412749, -0.0083531]；48 次。

**DuoRivet**：2/16 个实际被计费入口改变同轨的最终输出。1:1 +0.0034405；3:1 +0.0058592 原始逐次现象：evidence/duo-rivet-live-trace/rows.jsonl。
累计保留 31 次；这个数字不是独立终局胜数。
有保存的完整父母词、物理中间词、生成结果和最终原词已独立重构。
同预算完整源（普通图，非同轨反事实）：Duo_minus_RivetQuilt -0.0219555 [-0.0641960, +0.0118640], Duo_minus_GapQuilt -0.0166028 [-0.0662300, +0.0262686]；48 次。

**OrphanQuay**：2/16 个实际被计费入口改变同轨的最终输出。3:1 +0.0025380；5:1 +0.0005619 原始逐次现象：evidence/orphan-quay-live-trace/rows.jsonl。
累计保留 35 次；这个数字不是独立终局胜数。
有保存的完整父母词、物理中间词、生成结果和最终原词已独立重构。
同预算完整源（普通图，非同轨反事实）：Orphan_minus_RivetQuilt -0.0004424 [-0.0329689, +0.0375012], Orphan_minus_GapNoop -0.0176334 [-0.0456495, +0.0137062]；48 次。

**TwoBerth**：1/16 个实际被计费入口改变同轨的最终输出。4:1 +0.0000106 原始逐次现象：evidence/two-berth-live-trace/rows.jsonl。
累计保留 11 次；这个数字不是独立终局胜数。
有保存的完整父母词、物理中间词、生成结果和最终原词已独立重构。
同预算完整源（普通图，非同轨反事实）：TwoBerth_minus_OrphanQuay +0.0293441 [+0.0073929, +0.0514690], TwoBerth_minus_DuoRivet +0.0055846 [-0.0244991, +0.0421318]；48 次。

**PriceBerth**：0/16 个实际被计费入口改变同轨的最终输出。没有观察到终局接管。 原始逐次现象：evidence/price-berth-live-trace/rows.jsonl。
累计保留 8 次；这个数字不是独立终局胜数。
有保存的完整父母词、物理中间词、生成结果和最终原词已独立重构。
同预算完整源（普通图，非同轨反事实）：PriceBerth_minus_TwoBerth +0.0098107 [-0.0359694, +0.0583180], PriceBerth_minus_OrphanQuay +0.0173149 [-0.0190321, +0.0622285]；48 次。

d=1传统槽几何非法，a：real_tracks=4, real_pairs=144, positive_vs_physical_direct=7, above_old_raw_d2_matched_ppx_grafts_and_island=1, also_above_unlimited_legal_base_d1_landings=1, also_above_all_such_physically_legal_canonical_PPX_base_landings=0, above_the_later_native_ending=0。
d=1传统槽几何非法，d：real_tracks=4, real_pairs=144, positive_vs_physical_direct=30, above_old_raw_d2_matched_ppx_grafts_and_island=0, also_above_unlimited_legal_base_d1_landings=0, also_above_all_such_physically_legal_canonical_PPX_base_landings=0, above_the_later_native_ending=0。
d=2的两种旧落位均非法，a：real_tracks=4, real_pairs=144, strict_over_both_parents=11, above_prior_full_d1_legal_or_not_plus_both_grafts_and_island=0, also_above_every_scanned_fixed_earlier_or_later_gap=0, above_actual_later_native=0。
d=2的两种旧落位均非法，d：real_tracks=4, real_pairs=144, strict_over_both_parents=30, above_prior_full_d1_legal_or_not_plus_both_grafts_and_island=0, also_above_every_scanned_fixed_earlier_or_later_gap=0, above_actual_later_native=0。
d=2合法小根+旧邻边，a：tracks=4, graphs=4, real_paid_parent_pairs=144, retained_corrected_bases=2242, local_over_raw_gap_matched_anchors_existing_island_and_standard_ppx=2, also_over_all_legal_single_insert_both_parents=1, strong_also_over_true_terminal=0, all_insert_sweeps=2, matched_legal_moves=15716, brute_legal_moves=67954。
d=2合法小根+旧邻边，d：tracks=4, graphs=4, real_paid_parent_pairs=144, retained_corrected_bases=2220, local_over_raw_gap_matched_anchors_existing_island_and_standard_ppx=0, also_over_all_legal_single_insert_both_parents=0, strong_also_over_true_terminal=0, all_insert_sweeps=1, matched_legal_moves=14583, brute_legal_moves=33485。
rivet：逐轨最后一份真实保管词共13，其中10个属于两亲的任意正反向PPX，3个高于全部合法PPX；实际终胜 1 个，其中高于该PPX上限 0。
double-rivet：逐轨最后一份真实保管词共15，其中11个属于两亲的任意正反向PPX，4个高于全部合法PPX；实际终胜 2 个，其中高于该PPX上限 1。
orphan-quay：逐轨最后一份真实保管词共10，其中9个属于两亲的任意正反向PPX，0个高于全部合法PPX；实际终胜 2 个，其中高于该PPX上限 0。
two-berth：逐轨最后一份真实保管词共7，其中6个属于两亲的任意正反向PPX，1个高于全部合法PPX；实际终胜 1 个，其中高于该PPX上限 0。
price-berth：逐轨最后一份真实保管词共5，其中5个属于两亲的任意正反向PPX，0个高于全部合法PPX；实际终胜 0 个，其中高于该PPX上限 0。
TwoBerth最后真实保管词：在其原双缺口骨架上，不裁剪地穷尽两种次序的所有可行位置，7/7已与现有产出同优秀；这只是已入库骨架，不能外推未采样。
两缺口精确定价的实际同母回放：12个真实报价骨架；每骨架双根定价/单选或双order共4视图（不相当于4个独立实例）。相对于旧截断{'0': 48}；48/48与完整穷举同目标。
六种有限局部构造在各自8图×2真实轨迹的最后入库引证：各阶段曝光 [96, 96, 31, 96]，有保管词的轨迹按最后入库阶段 [19, 29, 0, 18]，真正最终接管按同口径 [0, 0, 0, 7]。这是回顾已观察到的末次出价，不证明删除中段计算无损。见 portable/fullclock/escrow-stages.json。
在以上实物中，两个都实际有资金且分数不同的完整端点标签对 308 个，轻量整数证书无法比较 0 个；66 份尾部保险对原生终点，未能领取的真实优势 0。这个核验没有看到全部被提前过滤的提案。
两件空位到旧定向PPX的无约束单件移动距离上限：纯屏蔽2，混合屏蔽3；上界的PPX或中间词未必可行。实际两版最后保管的共12个完整词，到任一真实父亲的所有方向全部切口PPX的最小距离分布 {'1': 1, '0': 11}，只保留可行PPX则 {'1': 1, '0': 11}。另有实际C++精确出词的最远小例见 portable/two-berth/ppx-distance.json。
专门压硬窗的构造没有把“离可能非法的PPX很近”误写为“离合法PPX很近”：每个规模取事先规定的小样本中最远一例，(n,最近任意PPX,最近合法PPX,原内核给固定父亲是否真选中)=[(20, 1, 7, True), (32, 1, 12, True), (48, 1, 18, True), (500, 1, 221, True)]；全实例恰额。生成器被有意设计为卡窗口，不代表普通分布。
同一n=500硬窗图从空状态跑两份真实完整程序（均未向程序喂上述父亲），4次；实际取到已知唯一全局词次数 4，原始分/实物和失败均保留在 evidence/orphan-distance-full/rows.jsonl。
同一500窗/父词/恰额只换收益：在目标的正向远跳中加入满分诱饵。所有满分弧严格按目标递增，故所知最优仍唯一。原始8次（两家族、两个真实完整源各两次）的漏满分弧数和从零词见 evidence/orphan-decoy-500/{summary.json,rows.jsonl}；不能把固定父亲内核同真实盲起点等同。
对同一付费孤件流额外记录两个互不回写的保险箱（原生不改）：16次真实入口；传统定向PPX槽与非传统槽终胜计数分别 0 与 0；全量胜传统单臂 0。生成身份分臂，并不是词的定义域完全不交。见 [逐次原始对照](evidence/orphan-shadow/rows.jsonl)。

## 解包后的最短复算

- 所有完整候选与独立算法/编译档/时钟档/纯对照的区别在 `SHIPPING-EVIDENCE.tsv`；该表有同一真源的 LF/CRLF、完整 SHA 和适用的硬限数据。
- 候选完整源：`submissions/CF2291A-<名称>Full.cpp`；主包另保留原诊断源码、输入重建办法和全部行哈希。上传评判由主线统一执行。
- 同一份完整 C++ 重新静态编译、真500件恰额和真500件普通图，各跑一遍 `(CPU 5,5)/256MiB`：`python3 -B portable/fullclock/exact_ship_gate.py --candidate PriceBerthLite --cohort p --index 1 --out replay-price`。需要 Linux、g++ 和标准 Python，本地计时不是官方计时。
- 真实报价阶段与安全比较复查：`python3 -B portable/fullclock/escrow_stages.py`、`python3 -B portable/fullclock/cert_real.py`。跨开发家族、每输入两次原样交付版统计：`python3 -B portable/fullclock/ordinary_families.py`。
- 单缺件非法PPX的物理间隔：`python3 -B portable/orphan-quay/legal_distance.py`；双缺件三步上界及完整源最小见证：`python3 -B portable/two-berth/ppx_radius.py`；常规图端点并不因此远离旧词。

## 务必一起保留的反例

- Rivet 实际 J3 终胜仍是原两父亲旧8种完整岛拼法之一，不能说独占那个最终排列。A7 的较强局部新词则超过两父本每一个连续旋转、所有2048整岛、所有一级原始单插/PPX/裸d≤2，最后输给后来的原生词。两句话指不同实物。
- 两个有符号矩（总和与平方和）本身不能判断任意前缀差完全相等。仅在每侧大小≤2时，分别维护两侧(k,sum,sum²)并恢复ID为精确，另有独立异或位桶与显式集逐条核对。
- 单孤件回放属于定向PPX再移动该件一次的上界；然而完整中间词可能物理非法。双孤件的可行域为两标量区间交i≤j；较大的矩形会截取价位候选，不是精确最优化。较前阶段的同轨终点赢、普通完全程序均值、合成最强机制分离均不是同一分母。
- CPU/steady联合截止只是在本机受到暂停/占核时保留墙时缓冲；不能解释官方机器按哪种时钟。默认O2使原生扫描增加，不保证原始分。
- 本线不提交，无他人代码/未公开数据；任何官方分应只引用主线官方回执。
