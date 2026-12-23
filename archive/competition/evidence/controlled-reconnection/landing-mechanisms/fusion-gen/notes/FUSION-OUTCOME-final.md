# 融合子线：先看这里
2026-12-18 11:35:23 UTC。这是实物清单；空白、未完成及负结果均保留。不从本地结果推算榜分。

## 如何重做
用 Python 标准库读取压缩包里的原图与原排列：
`python3 replay_proof_zip.py LateFusionProof-final.zip --ledger results/quarry-swift-cause.jsonl --case spread-31 --arm Q --build-judge --verify-manifest`
三父入场将参数换成 `--ledger results/triolay-actual.jsonl --case spread-28 --stage X`。指定已编好的独立裁判可用 `--judge-exe`；另加 `--rerun-source TrioCircuitSwift` 可在Linux重编原样程序并真实受5/256限额运行，时钟终词不必逐字相同。计分核对 C、总质量、相邻G、相邻R、位置窗、DAG、预算及完整排列；本来合法的真0分和失败不同。

## 交过、未交过与可直接用
本子线没有访问题站或代交。仅主控转告：历史Seam 911.917，ChalkHot 911.629，PocketCut 911.833；另一条GaleBarge 911.967不计入本子线成果。其余此表所列不能由本地检测推断线上成绩，另见 notes/OFFICIAL-RELAY.md。
|完整入口|准确SHA256|本次命名/与相邻版本的区别|本地压测通过/有原始记录（可能重复）|
|---|---|---|---:|
|QuarrySpliceSwift|`a53dc33695be58b198167b27648cca6b21d0e6792b2c202382b36c77eca5ec21`|原暖段中/末载体，保留低入口；`fastbuild/src/QuarrySpliceSwift-submit.cpp`|3/3|
|PocketCutSwift|`51bc0c137881b11dac6a172262015b74d91aa90003ab3f6249a88bf83ce6fdb2`|双亲真前缀的交/并及稳定两轨；`artifacts/PocketCutSwift-submit.cpp`|3/3|
|PocketSealSwift|`92418be099fdea0f0ac353d2de1a2d1ed533ec86b42fef023860500445203d89`|同Pocket根暂锁完整一处前缀；`artifacts/PocketSealSwift-submit.cpp`|3/3|
|PocketPinsSwift|`cbae44d8313a57b35f8a3dbcaa0b91aa374f4327ca44d28121a14ec7cbf5f14c`|同Pocket根暂锁真实少量换侧任务；`artifacts/PocketPinsSwift-submit.cpp`|3/3|
|PocketReachSwift|`4a6ca10d50902df4a3eda1d561a262f40882e59f98e7c6a1e4a3229c60efadd4`|早父、按最远许可前缀筛选；`artifacts/PocketReachSwift-submit.cpp`|3/3|
|PocketInlaySwift|`2c07e179f48cf9ba6822dd40b97b015d91244eb260b8d4cb479c53f0f43cabc2`|前缀原位挖洞，不换侧者原槽不动；`artifacts/PocketInlaySwift-submit.cpp`|3/3|
|TrioMedianSwift|`1e5f3eb1ea77b208492a4bb5740ea89106a7ebfc21a71cdf0a698777a4a690e4`|三实暖中位前缀、九轨，优先三方不可约集合；`artifacts/TrioMedianSwift-submit.cpp`|3/3|
|TrioBraidSwift|`181d35f03566d1fb39676f2652c30a3f204e0d39589a2efe5f8824eb56a84e7e`|两处嵌套新集合、三段分别选父；`artifacts/TrioBraidSwift-submit.cpp`|7/7|
|TrioInlaySwift|`23686e7382868b0d5b444084c426188ec880f944dbf0b313aefa1b25b591f431`|同中位集合既收九轨又收稀疏精确槽；`artifacts/TrioInlaySwift-submit.cpp`|7/7|
|TrioCircuitSwift|`a43af769a63ae1b11ea04f48155a6e714b46b13850e52bf37dca619082651487`|3–7个真实父槽组成的异色闭环，非中位切；`artifacts/TrioCircuitSwift-submit.cpp`|7/7|
|TrioAbstainRelaySwift|`641c20c3caf9ab6575fe8f7acc77f64decd0d225f26f16b7e26b18c23f9a77ff`|只在三票加孔位无根时，再试同一截止前最多40个异色实槽闭环；`artifacts/TrioAbstainRelaySwift-submit.cpp`|7/7|
|TrioDagBondSwift|`12b4062adf212e43c4f52e24cf6e467d313aab8068d0b5d5ed11b48c69285c1e`|至少一圈单独违反DAG，被另一实暖小圈移动对方端点而救回；`artifacts/TrioDagBondSwift-submit.cpp`|7/7|

旧四小时初版、编译失败原码、轻编下近重和反例不能从上表抹去：见 `notes/PARENT-SYNC-0929.md`、`notes/SOURCE-RELEASE-CATALOG.md` 及 `notes/PRESTAGE-STDOUT-INCIDENT.md`。实际编辑祖先与可交参照逐个拆分在 `notes/FAMILY-PROVENANCE.md`；图例、模块、所有控制的准确路径及SHA完整表在 `notes/LATE-FUSION-final.json`。

## 同价、同状态与真限时怎样分开读
1. 物理暖状态 + 真调用：实际 A/E/M、接受的X及终词Y，直接哈希复查；在一条实际暖段内取父，不绕一遍额外整机。
2. 固定后继：把实测新根、旧根、打乱、同槽反向或删一个结各送进同一原后继，锁持续工作量与随机状态，A真跑两次。样本内零提升或偶然胜利不许推广。
3. 整机：原样单文件独立在 Linux CPU(5,5) + 256 MiB 下收终词，每图将同一个已编译旧程序实际运行两次。Linux和Windows不能混同；时钟噪声见两旧参考之差。

## 完整真程序的成对结果
|面板 / 候选|本地异图数|相对旧两次中心均值；胜/平/负|旧两次差值绝对均值|
|---|---:|---:|---:|
|quarry-swift-cause / QuarrySpliceSwift|12|-0.008028；4/3/5|0.037757|
|quarry-swift-cause / QPayHold|12|-0.005687；5/3/4|0.037757|
|quarry-swift-cause / QSameOrder|12|+0.011200；6/3/3|0.037757|
|quarry-swift-cause / QGate|12|+0.018557；5/3/4|0.037757|
|pocket-inlay-whole / PocketInlaySwift|12|+0.011783；5/3/4|0.027614|
|pocket-inlay-whole / InlayNoPriceSwift|12|+0.009038；5/3/4|0.027614|
|pocket-inlay-whole / InlayPaidHoldSwift|12|-0.019390；3/3/6|0.027614|
|trio-whole / TrioMedianSwift|12|+0.007516；4/3/5|0.024253|
|trio-whole / TrioNoTierSwift|12|+0.012545；6/3/3|0.024253|
|trio-whole / TrioShamSwift|12|-0.004470；4/3/5|0.024253|
|trio-whole / TrioPaidHoldSwift|12|-0.006452；5/3/4|0.024253|
|newfamily-confirm / QuarrySpliceSwift|12|-0.034727；2/2/8|0.041810|
|newfamily-confirm / PocketInlaySwift|12|-0.003093；5/2/5|0.041810|
|newfamily-confirm / TrioMedianSwift|12|-0.018540；5/2/5|0.041810|
|newfamily-confirm / PocketReachSwift|12|-0.021510；4/2/6|0.041810|
|circuit-whole / TrioCircuitSwift|12|-0.029581；3/3/6|0.046244|
|circuit-whole / TrioCircuitReverseSwift|12|-0.003275；5/3/4|0.046244|
|circuit-whole / TrioCircuitMonoSwift|12|-0.021558；4/3/5|0.046244|
|triolay-whole / TrioInlaySwift|12|+0.020441；5/3/4|0.041036|
|triolay-whole / TrioInlayHolesSwift|12|-0.015049；2/3/7|0.041036|
|braid-confirm-sidecar|12|-0.033322；2/2/8|+0.041810|
|triolay-confirm-sidecar|12|-0.009879；5/2/5|+0.041810|
|circuit-confirm-sidecar|12|-0.022703；4/2/6|+0.041810|
|abstain-confirm-sidecar（后续探索）|12|-0.000837；6/2/4|0.041810|
|bond-confirm-sidecar（后续探索，有真付费不接对照）|12|-0.024498；2/2/8|0.041810|

两批不相交而源完全相同的24图汇总 QuarrySpliceSwift：相对两旧中心 -0.021378，两参考平均实际差 0.039783。不同祖先不合并。

两批不相交而源完全相同的24图汇总 TrioMedianSwift：相对两旧中心 -0.005512，两参考平均实际差 0.033032。不同祖先不合并。

## 几条最有辨别力的事实
- Quarry 12实暖中10次接弱根；原样完整72行里与旧中心−.008028，比付费不采用−.002341，远小于旧源对自身绝对差.037757。
- 双亲PocketReach确有11/12接入，最远比两父同深至少换14个任务，但两档直续都差于更近同源根；不要因“更远”许诺提升。
- 三票集合存在真实两父单交/并表达不了的根。`notes/TRIO-PROPERTY.md`含5任务见证，意义只限已给三个父本的这类有限表达。
- 同一双结位置对的实际比较：Braid自己12实暖中44对双/单都合法，双结入场44/44低于较好单结；另一实际轨迹同图54/54低。相同工作下结论可变，见各返程面板。
- 同一孔位与三票组合的合法支持不同（实际12图有88个仅孔位、71个仅旧轨的目标，最终选孔位5次）；只在相同优先级且实际完整菜单中才有增候选不会降低入场值的保证。
- TrioCircuit的真暖12图：11次须真红+真蓝来源各至少一条（3–7个实际暖槽），其中53个搬移目的槽终局精确保留1；385圈中292原题合法。此类正向真目标自动保一元窗、不自动保DAG及硬B，见 `notes/TRIO-CIRCUIT-API.md` 的正反例。
- bond-actual：rows=12, valid=12, reallyClosed=4, onlySingle=7, bothSinglesInitiallyIllegal=0。
- circuit-crossrepair-physical：graphs=12, genuineNaturalGraphs=3, individualDagInvalid=93, disjointWithSomeDagFailure=3778, surviveReciprocalNecessary=19, jointLegal=10。
- circuit-crossrepair-alt：graphs=12, genuineNaturalGraphs=3, jointLegal=31。
- circuit-pairs：rows=12, pairedCasesEvaluated=1357, jointLegal=829, bothWeakButJointAboveA=0, graphsTwoWeakBeatA=0。
- late-extra-pressure：rows=16, valid=16, legalZeroScores=8。
- late-module-contract：distinctInputs=111, functionBoundariesChecked=7992, returnedLegalAndDualScored=425。
- 四个实际DAG双环根共新前缀/三父全无邻边/搬移槽位 170/65/47；原完整终盘精确保留 0/0/2。部分换侧倾向须另查同状态对照。
- 四次实际使用的DagBond弱根原样继续：4.75M在原父RNG相对最佳同菜单单环 +.016931、仅2胜2负；独立新RNG下 −.003443、同样2胜2负。说明低根可恢复，不足以宣称稳定压过单环。另见 `notes/LOCAL-RECEIVER-STATUS.md`。
- 固定500槽、两真DAG冲突的小圈仍然存在；仅令原本没有评分或约束作用的82个其它槽格产生合法供体圈，120圈上限把可得的目标邻边从选中4/4压到1/4。83个可能目标格中原指定两个小圈同时在首120内的只有13个。这是实物构造的容量上限，不是自然频率。
- 补充真实提交源 artifacts/TrioScoutBondSwift-submit.cpp，SHA dc0fe649a2a1f7cb4bfa23390875ba7bd89faf86432f77fdc9f0aad363c8b6f6；只把有原DAG槽域重叠风险的两个邻步以内起点优先，固定120/7上限未扩大。相同四个拥挤暖状态命中独有优邻 4/4；12个已有普通物理暖状态有12个输出与旧同词。原样压力3/3；无整机得分因果面板，不归因为普通图上分。
- TrioInlay 对精确父 TrioMedian，原样两个不同图组（两臂在两个组连二进制SHA均一样），直接对第一个有名T合计24图：均值+0.015925，10胜6平8负，中位数0；删任一图均值仍正，删整个同族两图可变负（-0.002488）。第一批有独立T2、第二批未做T2；第一批改用两次票的中心后总体+0.014551。这是回顾性本地比较，不宣称稳定增益。原始 results/triolay-tworuns.json。
- 两种完全独立实现从原图/原词重算：472 个完整程序原返回行均核对约束、C/Q/G/R、原源码SHA与当时(5,5)/256 MiB；28张不同图、353个不同(图,词)。不得把行数作独立图数。

逐个弱根的三个真整数坐标：(省费用，多得邻收益，省风险)。完整实暖中 TrioBraid 8个弱根有5个被旧A严格支配，Circuit 11个中仅3个；另8个虽然总分都低，却至少实际买到一个坐标。Relay自身两次备用接入均是真多维取舍，不是即时多维劣化。同量归宿按表另看，不能由入场推断，见 `notes/COORDINATE-TRADEOFFS-final.md`。

所有确切单词、真费用/G/R/终盘合规在原始 `.jsonl`。`results/output-basin-final.json` 把终盘几何距离与两个实体参照之间的正常距离相比；`results/trio-carry-final.json` 则比较同一入场任务在同随机且同功后继中，真实处理、旧A、结构安慰剂的归宿。两者不是同一件事。

## 尚未完成/尚待正式独立时钟
以下未完成面板不作为全组阴/阳性。保留原始已收行，不按支持程度排序。
- quarry-full-hard: 84 个已返回原样程序行。
- pocket-full: 0 个已返回原样程序行。
- pocket-seal-whole: 0 个已返回原样程序行。
- pocket-reach-whole: 0 个已返回原样程序行。
- braid-whole: 0 个已返回原样程序行。

所有压限原始显示、失败或外层未返回仍保留；看 `notes/COMPILER-LANE-WATCHDOG.md`。从最接近旧胎复现必须选择同字节来源，不能以共用一个算子的其它整套代码代替。
