# 12 月 13 日主控实验

目标和线上进展以 [账本](../../CF2291A_STATE.md) 和 [复盘](../../CF2291A_REVIEW.md) 为准。实验存档在未跟踪的 `build/cf2291/core13/`，运行下列命令时使用尚不存在的新报告名。所有测试数据均为自造。

## 版本

从仓库根运行，`-B` 用来避免在模块目录中写 Python 缓存。已冻结的文件用新标签生成。

```powershell
python -B research/experiments/core13/assemble.py demo7 --twin .79 --gate --compete
python -B research/experiments/core13/relaybuild.py demo8 --compete
python -B research/experiments/core13/relaybuild.py demo82 --compete --hybrid --longer
python -B research/experiments/core13/pack.py demo82 demo83
```

- [assemble.py](assemble.py)：V5 加上 `budget13`、`rescue13`、`slot13`，`--plain` 用于去掉这些改动的消融。`--twin` 指定双臂阶段的基本时间份额。`--gate` 开启内部固定位置分流。`--compete` 写到 `research/CF2291A_<标签>.cpp`，否则写实验目录。
- [relaybuild.py](relaybuild.py)：接收 Flame A2 冻结件 `build/cf2291/relay13/candidateA2.cpp`，先核 SHA-256。A2 本身由工作区 `base.cpp`、B 阶段和新欠边实现构成，整程序版本已直接归档，无须生成器即可重交。[V8](../../solvers/CF2291A-Relay-Search-Astra-V8.cpp) 保留 A2 时间分界，加高压力和稀疏分支。[V8.2](../../solvers/CF2291A-Relay-Search-Astra-V8.2.cpp) 把高温阶段替成双臂，延长欠边时间。
- [pack.py](pack.py)：仅适用于本题这一批代码，非通用 C++ 压缩器。简化后必须编译并对照本地 GCC 13.1 `-O2 -DNDEBUG` 汇编的内容；若结果不一致会中止。Codeforces 实测 65535 字符限制，另为换行转码留空间。提交版 `v7_1`、`v8_1`、`v8_3` 分别对应 `v7`、`v8`、`v8_2` 阅读版。

## 评估

`duel.py` 的数据是新跑，不复用输出。`promote.py` 顺序比较两个固定对手。`--legacy` 指定此前没有使用的 test_v4 生成器种子。留出数据只在版本及门控冻结以后使用。

```powershell
python -B research/experiments/core13/promote.py v8_3 v7_1 NEW_TAG 123456 --also --legacy 1234
python -B research/experiments/core13/stats.py NEW_TAGvsv7_1 NEW_TAGvsv5
```

`stats.py` 的区间是对底图有放回抽样的描述，不能校正自造生成族偏离官方分布的问题。同一 `bind` 底图的不同预算先平均。`shapes.py` 改变同一底图的矩阵尺度，它的多个案例也不能作为独立样本。

## 机制与反证

- `probe.py`：`tiles.hpp` 切口分块 DP，断言每一步的切线增量和真实可行性。`tail.py`：通用同起点实验，要求已在 `build/cf2291/core13/` 保留同名 `*.base.out` 的 V5 强解。`fan_test.cpp`、`orbittest.cpp` 为相应入口。外加时间只用于检验潜在空间。
- `checkproject.cpp`：在删除固定位置后的时间轴上做双臂转移，对照原排列重算。`benchtri.py`：根切口三角定价，比较固定种子零温动作、真实费用和时间。`debtprobe.py` 与 `testdebt.py` 生成的本地多输出程序要交给 `tail.py` 并传绝对路径 `--src`，前者 `--modes 1023`，后者 `--modes 63`。
- `online.py`：读取专窗 `result.ps1` 保存的 25 点原始文件，先核实官方三位小数总和再写到 [逐点续表](../../CF2291A_online.csv)。它不提供网络和提交功能。
- `treebuild.py v9 --compete`：V8.2 接入独立 B2 冻结件，删去仅供消融的算法；`pack.py v9 v9_1` 缩短代码并对照汇编。`treetail.py tprobe` 从独立 `v9` 提取测试器，配 `tail.py --modes 255`。模式 0 是正常树，1 关闭长薄，2 截断两步，3～7 按不同频率与宽度补充按端口排序的三切口。`chordbuild.py` 基于 V8.2 而非 V9，四切口使用 `chords.hpp`。

## V9 之后的对照

- `lens.py NAME --modes 051234 --extra 32` 默认开发集 bench0，按输入交替正反顺序，保存六个阶段的排列并用原评分器复核。`scope_stats.py NAME` 列出阶段分与费用变化。0 = V9；1、2、3、4 将热身分界分别改为剩余时长的 .08、.77、.35、.17，同时把主搜索结束推迟至 .982；5 延时。不能把几种分界当作单一因子的消融。
- `tail.py NAME --src grovetest.cpp --modes 511 --duration .46` 比较路径森林（`GROVE_CHECK` 开启局部断言）。`--modes 32257` 比较禁止恢复原有边的选项。对照是 V9 末段搜索的 `campaign` 内核。相同 `tail.py` 协议可用 `doubletest.cpp` 或 `unshuffletest.cpp`，分别定义 `DOUBLE_CHECK` 与 `UNSHUFFLE_CHECK` 打开断言，均用 `--modes 255`。`checkgaps.cpp` 直接编译运行，枚举构造并检查无预算压力时的双块重插最优值。
- `fronttest.py`、`cmargin.py` 生成活动边队列和局部定价探针，生成源码取绝对路径传给 `tail.py --modes 255`。`portbuild.py` 在高自由度区域启用 `arcpair.hpp`。
- `leasebuild.py`：V9 接入 Flame A3，去掉独立的交错环精修，`--port` 只对足够宽的偏序加入双向端口提名。`lesstest.py` 从同样的冻结源码构造等时租金消融。`tail.py` 的 `--source-dir build/cf2291/core13/scope9 --route-suffix .0.2.out` 用于选择 V9 原始热身结束时的排列。分支 0 为原树，1/2 连续搜索有/无租，3/4 从最好解多次短攻有/无租，5 原树加短攻，6/7 连续加短攻有/无租，8 增加短攻占比。
- `flowtest.py`：额外记录每个租期末相对起点净换边数，可用反馈调节租金和热度，实验性给少数新边补贴。`landscape.py NAME SEED` 生成第三类独立底图，`checkpoints.py LOG NAME` 记录 V10 阶段分。`spokeprobe.py TAG` 的输出用 `tail.py --modes 127 --source-dir build/cf2291/core13/LOG --route-suffix .1.out --input-dir build/cf2291/core13/NAME`。`checkspokes.cpp` 验证某一根切口端点排前六的固定优势弧的全部合法旋转。
- `phase.py BANK` 生成四长链相位反转试验。`tail.py` 配 `--modes 15 --src reflecttest.cpp --source-dir build/cf2291/core13/BANK --input-dir build/cf2291/core13/BANK` 比较交替投影、反射、低初始权重反射、正常分岔树。路径代理门槛只供引导，输出仍需严格满足真实约束。
- `rate.py NAME 'bench0-*.in'` 和 `efficiency.py NAME`：对 V10 分阶段记录不同邻域开销和即时提升，不能作因果归因。`transmit.py` 生成有向后继匹配交叉实验，`tail.py --modes 183` 从相同热身终点测试有无交叉与反馈。
- `widen.py` 的 `pivot` 只让根多考虑几条优先弧，`joint` 在宽反链时整树引入优先弧、限制原长薄块。`portorder.py TAG --wide`、不带 `--wide` 时分别作各层、只在根的弧筛选实验，使用 `tail.py --modes 511`。
- `tail.py --src suffixtest.cpp --modes 511`：带参考后缀的前缀束，迭代完成的部分按真实新增弧记账，未完成的尾部按打开的切口打折；分支 7、8 为既有短攻、补全束。`certify.py NAME` 对已保存的四类强排列计算不相交旋转族的一次最优切线增量。放松硬预算只会扩大邻域，故这是当前解到该邻域任一可行解真实对数分差的数值上界。
- `tail.py --src inverttest.cpp --modes 63` 测任意多块整块反序；各例先逐排列检查积分项与窗口，再从共同起点计时。`branch11.py v11 --compete` 将高开度且宽反链处的提案改为动态选择一条弧并扫描整条线，其余保持原树。`pack.py` 新增必要时才生成的标记别名，仍强制对照完整汇编。
- `radialbuild.py TAG --skip`：独立 B3 接入 V10；`--skip` 让高开度、极低费用压力时直接做分格欠边树。`radialtest.py` 对应局部开度分组，用 `tail.py --modes 1023`。`tdlearn.py` 对未修复弧的估价做事后备份，分支 0～8 配一般树，9～17 配租金树。
- `temporal.py TAG 3` 仅在启用临时边租时按混合备份修改欠边估值。`spare.py TAG` 尝试把 `spokes` 的第三切口限制到两端或由好接边选中的位置，合法性延后核实。`ablation11.py TAG skip` 是只在较宽松时跳过预热的单因素对照。
- `sparsebuild.py NAME 6` 开发候选，`branch12.py v12 --compete` 移除其他筛选方案。V12 依赖独立 B3 冻结件生成，但存档版可独立编译。`gate11.py` 用输入和哈希复算 V11 与 V12 的宽反链分流；未命中样本的正负是等时复跑波动与微小程序开销的对照。
- `tail.py NAME --src loomtest.cpp --modes 31 --duration .32 --source-dir build/cf2291/core13/scope9 --route-suffix .0.3.out`：独立 B13 的缺口前沿（普通、加桶、加宽）、固定槽投影、双轨精修，均从 V9 分岔后的同一起点出发。
- `tail.py NAME --src drtest.cpp --modes 231 --duration .43`：固定出根的有向双根驱逐链。0 原树，1 单步，2 桥头、退化宏，5 放宽到任一步，6、7 邻接优先的截断，只在 7 用混合后悔值。`-DDR_CHECK` 验证每个闭合和积分项；`drtrap.py BANK` 产生高阶环和双桥结构，9 用于高阶环正确种子验证。列为分支、链数、展开数、试闭合、合法闭合（可超支）、其中预算内相对根改变至少 10 条边的试闭合数、已选宏、接受跃迁数、其中至少 10 条、全程最大选中续链净变化。
- `debtbudget.py NAME dual` 在紧预算组放开暂态超支，动态定价；可设 `hard` 比较硬约束。`pathprobe.py NAME` 生成逐链状态统计和搜索顺序消融，`water.py NAME` 在同组参照上探索纪录水位、滞后阈值等接受规则，两个探针将生成的单文件传入 `tail.py`。从相同热身终点筛选，不复用终局来晋级。
- `islands.py BANK SEED`：原本全开但有固定槽的自造图。`wall12.py NAME --compete`：集成版 V12.2，精简后为实交 V12.3。`horizon.py LOG v12 'core13/ridgeDev/*.in' --seconds 4.2 44 4.2 4.2`：保持构造常规时间，另给搜索一轮较长时间，`stability.py LOG` 查看跨解共边。
- `five.py NAME 32`：枚举受限跨度全三、四、五切；`parsecert.py NAME 17`：区间内递归分裂及选择先后顺序的对数切线数值上界。独立编译 `checkparse.cpp`，用禁型 `2413`、`3142` 的全排列穷举作正确性核验。
- `harvest.py`、`twostar.py`、`springs.py`、`memory.py` 接生成名，用 `tail.py` 作分叉。依次是同轨迹上局部纪录合并、双臂既可闭合也可继续欠边分岔、临时位置力、已走过的宏动作在未来路线上的重放。`macrostat.py LOG` 按净换边数统计匹配/合法/翻号/纪录。`liftwarm.py`、`hotmix.py` 只测热身，接 `tail.py` 时选择双向束之后的共同起点。`warmbuild.py NAME 48` 将追踪弱接缝的热身移入 V12.2。
- `braidbuild.py NAME --mode 5` 将热身时每 128 次的 8 棵欠边树直接嵌入 V12.2。`mixprobe.py TAG` 从同一双向束终点分叉，各支用同样时长完成热身、分岔、短攻。`hotstats.py LOG` 读取阶段指标，层间差用 `expm1` 转回分数。`slick.py TAG` 比较删去重复校验、先筛选再随机扰动；`-DSLICK_CHECK` 逐步验证跳过的前提。
- `consensus.py NAME 16` 对 `far12`、`scope9` 中延时求出的可行路线估计全局上界。每个任务对的先后符号出现在两个任务的入弧和出弧中，共四次；可行解上四者必须一致。给不同副本不同价格，每次求一次最小费用指派，沿对偶次梯度更新；任一轮给出的界都有效。复杂度 `O(轮数·n³)`，仅用于离线观察。
- `consensus.py NAME chain` 用双向链投影计算每个任务插入另一条链各个空位的最低损失。相邻两任务对任意第三条链的空位必须相同。`alignlab.py` 从独立构造开始测指派定价的效果，`alignbuild.py` 生成正式流程对照。`gate13.py` 在核验报告输入 SHA 后重算 V13 热身的必要条件。
- `avalanche.cpp`、`umbrellatest.cpp` 是 `tail.py` 的入口，建议 `--modes 1023`、`--modes 8191`，从已确认的同一主搜索终点开始。前者禁复原已经拆掉的原接缝，后者反馈控制与短攻起点的后继差异数，再无偏地修补。`avabuild.py`、`shellbuild.py` 分别生成候选。`softgate.py` 试移掉一条先后关系或放开一个位置窗，暂态要付额外价格，记优仍须真实合法。
- `flowmeter.py LOG 'bench0-*.in' 'core13/ridgeDev/*.in'` 后用 `flowreport.py LOG` 查看 V13 各阶段动态统计。短攻每轮的时钟独立，只看累计贡献，不能用不同短攻的第一、最后一帧估计因果。
- `shellbuild.py NAME --early --compete`：V14。允许交替热身时，热身后直接从纪录解开始受控距离短攻；其他非紧预算分支先保留完整分岔搜索。`pack.py v14 v14_1` 独立检查原文件与精简文件的汇编。
- `coarse.py TAG` 在固定的一组切口尾任务坐标上搜索。生成的绝对路径传入 `tail.py`，`--modes 2047`，用 `ridgeStage13b` 的 `.2.out`。`dwelltest.cpp` 测滚动频率惩罚，`--modes 8191`。`rays.py TAG` 将付费两条弧连成定向三角形再试闭合，替换部分单欠边搜索；生成的文件同样用 `tail.py`，`--modes 1023`。后二者使用 `--source-dir build/cf2291/core13/ridgeStage13b --route-suffix .1.out --input-dir build/cf2291/core13/ridgeDev`。
- 在同一组 `.1.out` 上，`basintest.cpp`（2047）用多支保留代表，`vactest.cpp`（4095）允许一个待修复空位持续在路线内传递。`shadow.py TAG` 生成 Q9 的双臂响应估值器（255）；模式 0 是一般分岔搜索，1/3/5 增加响应计算但不改变队列，2/4/6 成对使用新估值和新欠边决策，7 仅改根的估值。指标为树、展开、响应组数、候选数、响应优于原始数、响应新纪录数、事后换首选能改进数、且超过根响应数、留有新欠边数、换首选最大增量之和及同时超过根响应的增量之和。
- `reactor.py NAME SEED` 新增潜在角色、成组奖励、稀有强弧、极端价格的自造压力图。`checkpoints.py LOG NAME --version v14` 记录阶段。`necktest.cpp` 测顶层边权断层的前缀搜索，`weldtest.cpp`（15）比较行列最少选择优先的收缩法。`microheat.py TAG`（1023）测使用残差尺度重标温度、价格和信用，输入可用上述热身终点。
- `carry.py NAME 18`：整段跨步携带的精确切线上界，分别在 `scope9`、`ridgeStage13b`、`poolStage14` 的若干阶段做检查；`checkcarry.cpp` 从头完整重算每条可能块长序列，包括每步真实窗口和先后检查，用于核验。
- `clockduel.py LOG v14 v12_2 --time .33 .60`：按比例缩短两套原始源码的整个搜索预算，仍以原 `duel.py` 官方评分核对。处理器差异会影响迭代数量；没有从初测获取原始输入或处理器速度。
- `explore.py`、`remap.py`、`liquid.py` 各接一个输出名，生成的程序配合 `tail.py --modes 1023`。分别检验「已选有向弧的访问次数和正闭合回报」「按三条旧弧的尾或头记忆的两位搭档」「近期路线上计入位置变化的熵正则匹配价格」。`fields.py` 配 `--modes 16383` 测临时改变费用和风险方向、修改起始接缝的统一价格。全部对照为 V14 受控短攻。
- `longring.py NAME`：固定强解，使用所有切口，要求五或七切的单个交替环里除一条外所有新弧均按某种指标入围。原图有向边的二维前缀和用来检查移动后相对顺序反转的区段之间是否有依赖。搜索仅是稀疏子集，不是全五切上界。
- `flight.py TAG` 接入 `build/cf2291/relay13/candidateA5.cpp` 中的 `compass` 与 `wing`，先检查 SHA，再做共享热身起点的分时消融，`tail.py --modes 3583 --duration 2.34`。`wingbuild.py TAG` 将改动放在非宽反链且预算压力较低的 V12.2 分支上，另可用 `--base v14`。
- `wingbuild.py v15 --compete` 后 `pack.py v15 v15_1` 冻结。`gate15.py hold15vsv12_3 ridgeDuel15` 核输入哈希后重放前处理，`checkwing.py NAME` 对照前四名并重算实际移动。`--base v14 --joint --ratio .78` 用于交替热身与受控短攻的开发变体。
- `closelog.py TAG` 以最大流选可同时保留的动作（`tail.py --modes 2047`）；`surfprobe.py TAG`、`idealclock.py TAG` 在位置链上对历史切面定价（65535、61423）。前者在模式 1–3 记录相邻交换的三种展开顺序，4 记录整步，5–7 从起止路线产生可约化到终点的排序网络；加 8 为持续收租。后者把共享边界从相同事件数放宽为相同前缀集合，再允许没有记录过但相差一个任务的相邻前缀集衔接。`checksurface.cpp` 逐子集核实事件数条件和 DP 值；`checkslice.cpp` 比较端点归约的紧凑实现和显式表。
- `waves.py TAG` 探索连续经过多个局部区域后取一致切面，`--modes 65535`；`shield.py TAG` 在同一短攻内多次取纪录与当前状态的切面，`--modes 728815`；`slicebuild.py TAG --base v15` 集成紧凑版，`--base vector` 对照独立 `vector13` 的内核。
- `tail.py --src endtest.cpp --modes 4095` 双端点条件独立的固定缺口；`portable.py TAG`（511）允许一般图的欠边链以两块等长交换继续，`cascade.py TAG`（1023）为同一动作的另一个欠边或中段位置单独保留展开机会。均用 `ridgeStage13b` `.1.out` 开发起点。
- `slicebuild.py v16 --base vector --where both --compete` 接 `pack.py v16 v16_1`。`gate16.py` 接一组无重复底图的 `duel.py` 报告名，复算 V16 的预算、钉子、宽图、链和其他分流。数据哈希必须一致。`rejectclock.py TAG` 展开未接受的来回移动，`aperture.py TAG` 用乘积约束替换原三切枚举半径（`tail.py --modes 2047`）；`dropbuild.py TAG` 迁移 `liquid.py` 模式 5。
- `tail.py LOG --src shuttletest.cpp --modes 1023 --duration .63 --source-dir build/cf2291/core13/ridgeStage13b --route-suffix .1.out --input-dir build/cf2291/core13/ridgeDev`。0 为 V16 短攻；1～7 手持一段，串长上限、步数或扰动强度不同；8～9 和原分岔树混合。`-DSHUTTLE_CHECK` 对每次胜过当前门槛且未超预算的接回验算，诊断列为分支、根、层、入围接回、接受、真分上升、其中非首层、接受步数和、续步、接受正增量总和与接受净增量总和（后两者按对数分差除单弧尺度）。
- `fusebuild.py TAG --mode 1`：仅在反链宽度中等、费用不紧的无内部固定位置分支恢复连续分岔，限制半径并缩短热身。`disorder.py TAG`（4095）对一组好弧附加固定随机价格，同一次短攻前段保持，到冷却时撤回。`selfavoid.py TAG`（4095）按整条排列的有向边异或值排除同次短攻最近访问过的闭合，分支 1 只计数，`-DCHECK_HASH` 检查增量表。
- `externale.py LOG --length .9 --bank liquidDev16 --series base`：取开发 `duel.py` 的新起点作共用输入，编译 `blankE13/main.cpp` 与 V16 的原短攻入口，按底图交错运行次序，输出相对起点增分和二者之差。这是附加时间上限检验，与全时限的晋级评估分开。
- `dropbuild.py v17 --compete` 与 `pack.py v17 v17_1`：将 `liquid.py` 模式 5 的十轮端口归一用于 V16 短攻。`turnbuild.py TAG --turn 16` 使用有向边标签乘积和的增量哈希约束重复闭合。`--gibbs` 则换双臂采样。
- `concert.py TAG`（`tail.py --modes 255`）在相同的 `.0.out` 上运行双层联合采样与后续主树、短攻。2 是同温度双层采样，3～5 让两层温度不同，6～7 减少内层随机性。`strain.py TAG`（4095）把保序投影的差额拆分出来，仅在热身阶段改变顺序费用与拉长依赖的相对价格。用 `hotstats.py LOG` 看热身和完整终点，注意这两项的末五个统计依次是采样次数、左右至少一臂活动次数、同时活动次数、热身累计增分与主树累计增分。
- `carrier.py TAG`（4095）给当前有方向的某个任务施加持续价格，遇阻时推动相邻任务，`.1.out` 起点分叉。`cash.py TAG --cases mix cluster sparse chains --modes 0 1 2 3 5 6 8 9 10 11` 只比较极限预算命中，无正常分数优化阶段。0 为原始救援，1–6 在第一次未果后换纯费用双臂，8～11 加确定性 `smith.hpp`，其中 8、10 仍用原始费用退火。直接编译 `checksmith.cpp` 穷举小例验证扫描是否遗漏可降费旋转。
- `forest.py NAME SEED` 生成 12 张独立自造底图，用角色间偏好、任务特征和可选的局部依赖、单链或定点来作跨分布检查。种子和输入哈希存档。`gate16.py` 也能按同一分支条件统计 V17 普通非极限成本场景。
- `crossbuild.py TAG` 把翼计价和 V15 分时移回非开阔分支；`tributary.py TAG` 再把连续段换成 Flame A6 的滚动占用与局部出价。`crosscheck.py LOG` 从零恢复 38 张开发图的起点，对比两种枚举的首个闭合和四个最优延续，同时检查价格表清空。
- `openshift.py TAG` 只移入宽图组的实测接受率反馈。`ripple.py TAG` 则直接从 V17 给非紧、非宽、无需桥的连续段换上 A6，`--warm` 合并宽图组；`ripple.py v18 --warm --compete` + `pack.py v18 v18_1` 可冻结。`gate18.py` 重新执行前处理，输出各报告中两个分支估计命中的图，受限时束搜噪声影响。宽图版实际反馈只看接受次数。
- `portalbuild.py TAG`：F 的单稀疏核替换重连尾段。`finale.py TAG`（7）用于 `.3.out` 三路分叉。`pinshare.py TAG --base v17` 将内核特化到公共数据和记录器，限于存在内部固定位置的图，留出最末 45ms 给已有稀疏保护。`checkpins.py LOG` 比较指定正反向趟数上的逐排列结果。`headlands.py NAME SEED` 产生 12 图定向评估的输入清单（使用标准输出或 `selection.json`，不能直接传整个目录）。
- `duet.py TAG`（4095）按三条新边中的第二或最小信用决定续接罚价；`livearc.py TAG`（4095）在树内再次拆掉刚刚付费的边时征收临时价格。`latch.py TAG` 和 `livebuild.py TAG` 分别将开发选项接入整程对照。`frost.py LOG mix cluster sparse` 在首次救援失败后尝试其他连续降温节奏，使用 `rescue13` 的自造极限预算。
- `evidence.py` 接 `duel.py` 报告名，核对源码、输入和评分器哈希、运行次序、每次差值和各底图统计，`--rescore` 从头核对每一个保留排列，`--out FILENAME` 在 `research/` 新建便于携带的底图级证据。`ledger.py` 核对官方逐点、相邻版本和 V5 基线差及每份源码哈希，`--write` 生成[成绩表](../../CF2291A_RESULTS.md)。
- `directions.py NAME --base v19` 是 Flame B6 格点提名的历史整程消融；`estuary.py NAME migration SEED` 或 `interaction` 用三套生成器构造两种预定分层。`externale.py` 也支持 `--module blankF13`、`--module blankG13`。这些独立模块从同一条已完成路线起跑，测的是额外时间内的剩余收益。
- **历史 V19/V20 仅用于复核实验，不提交。** `pinlimit.py LOG` 核验余集容量与同指纹不同状态的回归例；用 `checkpins.py LOG --anchors` 在实际命中门控的 10 图各走 3/5 趟，比较独立对象和精简特化版。修正 `blankF13/portals.hpp` 后，`pinshare.py v21 --base v18 --compete` 接 `pack.py v21 v21_1`。`headlands.py` 传给 `islands.py` 的种子另与间隔拼接，4 个间隔使用不同底图。
- `jointprice.py NAME 600` 复现 Q15 两条付费弧的联合附加费：先小规模穷举对照，然后对 `seedEdge17` 中 12 个 `.1.out` 运行原树的受控短程采样。`jointstats.py NAME` 使用 NumPy，留一底图交叉评估根内二选一；单弧与双弧敏感度不进入真实求解器。
- `decoy.py LOG` 枚举 43 个任务、3 组自由槽的同起点反例；`afford.py LOG` 加一条针对回到参考前缀时刻的费用判断。`arrears.py LOG mix cluster sparse chains` 在极限预算开发集上测试先求可行：0 保持原流程，1 至 4 在每轮原救援未果后加入以降费为目标的余集搜索。
- `gate21.py REPORT...` 检查 V21 开局、连续、固定位置三类分支，有交叠时单列。`junction.py NAME SEED` 取四种非宽图并在生成过程中以 1.8% 概率固定位置。`quiet.py 21 SEED` 是冻结后的单工作线程 6 图×4，对 V17，附带记录每次程序执行和评分器验收期间的系统负载，保存在 `holdQuiet21/load.csv`。`finalaudit.py` 合并统计七组 V21 报告，`--merge` 还核对分批重评分表和输入独立性，可针对已合并的文件重新验证。
- `quiet.py 21L 1967939` 是主批结束后的较低负载复查。`prism.py NAME SEED` 为最后的交接 A7 构造六张高收益弧稀少的开阔图、两张均匀弧对照图。A7 的独立源码及消融报告在 `build/cf2291/relay13/`，不作为可直接提交版本。
- `crossdual.py NAME` 使用 `crossdual.cpp`，每次投影 DP 只比原来多一位状态，用交叉任务相邻的必要条件在指派和投影之间传递非负价格。80 个小输入与全排列最优对照，再检查 `bufferDev17` 的 24 个开发终点。`tolltest.py NAME` 用 `seedEdge17` 热身后起点，给各分支相同 .61s，尝试只给欠边信用额外加价，不包括求解松弛的开销。
- `tolltest.py NAME --charge` 对照时把非零模式的预处理计入原短攻预算，原 `mild` / `high` 列分别改为 7 轮、24 轮，两者使用同一强系数。`endpoints.py NEW_FILE.csv` 以原始输入与保存的每对输出独立复算约束并按对数平均分解终点质量、费用、风险差。`ledger.py` 另读旧档 `CF2291A_scores.csv`，交叉核实 V5/V6 两处重叠数据。
- `dominance.py` 枚举 80 个八任务小例，为下一轮多标签前缀搜索验证不依赖切线的支配规则，含不同末任务的比较。详见复盘第 31.4 节。

## 归档索引

各 CSV 一行表示一份报告内的一个输入，`d1` 至 `d4` 是实际配对分差。不同报告中的同底图或预算变体不能当作多张独立图。`trial` 与 `base` 用的是该次实际编译的独立文件。`duel.py` 的角色是重新运行；`evidence.py` 只复核，不将答案交还给求解器。

|归档|报告数|配对数|官方本地评分器验收后再逐份重核|
|---|---:|---:|---|
|[V7 至 V16](../../CF2291A_pairs.csv)|35|1640|是|
|[V17](../../CF2291A_pairs17.csv)|5|224|是|
|[V18](../../CF2291A_pairs18.csv)|5|224|是|
|[V19](../../CF2291A_pairs19.csv) 和 [V20](../../CF2291A_pairs20.csv)|8|376|只核报告、源码、哈希、顺序和统计；两候选已淘汰|
|[V21](../../CF2291A_pairs21.csv) 和 [较低负载复查](../../CF2291A_pairs21L.csv)|8|290|是|

61 份报告共 745 行、661 个不同输入哈希、2754 对。2378 对在 `duel.py` 后又独立调用了本地官方评分器核实 4756 份输出。这里仅覆盖上表中的完整对照，不与机制开发用的短程日志合并。
