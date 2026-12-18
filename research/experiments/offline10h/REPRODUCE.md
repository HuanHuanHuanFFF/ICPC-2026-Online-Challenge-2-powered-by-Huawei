# 从私仓复核本轮结论

仓库根目录下用 PowerShell，Python 3.14、NumPy 2.4.6、MinGW GCC 13.1，所有正式候选为单文件、单线程、标准输入输出。本机编译示例如下。源码和上游变体在[当前状态](STATUS.md)定位。官方本地评分器从[题面](https://codeforces.com/contest/2291/problem/A)材料取得，放在 build/cf2291/files/local_scorer.cpp，核对 SHA-256 为 b667d71cbbeb894311f16f688139922a632a0dd3aace1f9dc83758a8df46cd22e。

~~~powershell
$d='research/experiments/offline10h'
$r='research/experiments/offline5h'
$w='build/cf2291/offline10h'
python -B research/experiments/cf_versions.py
python -B research/experiments/test_cf_versions.py
python -B "$d/publish.py" V207 --asm
g++ -O2 -std=gnu++23 research/solvers/CF2291A-Offline-HallQuay-Codex-V207.cpp -o "$w/Hall.exe"
~~~

V207 使用 [S5 原件](structure/hall.hpp)。生成器读取 [V206 的生成源](../offline5h/lattice_release.py)，不从压缩版手改。所有生成过的私有单文件再次生成只能同字节，程序拒绝覆盖。Windows 最终文件还检查换行扩大后的大小。独立的数学检查和开发回放如下。

~~~powershell
python -B "$d/rent_exact.py"
python -B "$d/defect.py"
python -B "$r/bundle.py" --regenerate
python -B "$d/clocks.py" --restore
python -B "$d/trace.py" --make --old --replay25
python -B "$d/episodes.py"
python -B "$d/surgery.py" --make --split 0,1
python -B "$d/surgery_report.py"
python -B "$d/rent.py" --make --old --long
python -B "$d/rent_eval.py"
~~~

`clocks.py` 无 --restore 时只读核验。时钟各行存父执行输出、全部查询数、差分的 zlib + base64 和展开后 SHA。恢复写进本轮 recovered 子目录，优先读取原始采集。如果只查一个样本，两批耗时的程序可加 --limit 1，trace.py 用 --count 1。时钟固定不等于独立测试；相同种子但实钟重跑可能不同。编译环境、标准库和数学库会影响逐次随机选择。旧参考终局和种子可从 [旧归档](../offline5h/findings/reference/orders.txt)恢复，真实历史切片另依赖本地旧 runs/ref。需要计算完整旧轨迹或压力输入时见[上轮复现](../offline5h/REPRODUCE.md)。重放单条受时间环境影响的对照应在新的忽略目录开展，严禁用新观测替换已有回执。

## 机制干预

以下为耗时工作，逐个运行。表名、父件、目标与预注册假设见[实验记录](ROUTES.md)。开发时限由各脚本固定。每批在 build/cf2291/offline10h/runs 下的新目录保存任务清单、源哈希、编译身份、全部排列、耗时和异常。复用同名批次时检查身份，已存在的不重跑。

~~~powershell
python -B "$d/hint.py" --make --run
python -B "$d/branch.py" --make --run --slots 2
python -B "$d/stages.py" --make --run
python -B "$d/pilot.py" --make --run --slots 4
python -B "$d/grouping.py" --make --run --slots 4
python -B "$d/match.py" --make --prep --run
python -B "$d/bridge.py" --make --test --prep --run
~~~

带位置估计的脚本引用上轮日历、特征缓存、weights.json，复建见 [R18 估计](../offline5h/moments.py)。T04、T08 等需要百秒或五秒参考，T06 自行支付首跑，所有模式都独立验证最后输出。T03 使用上轮 [24,167 份分岔样本](../offline5h/fork.py)的本机 zdata。CPU 与 GPU 整数对拍仅在 Windows CUDA 12.6 NVRTC 环境上执行过。原机 PyTorch 仅有 CPU 支持，已直接使用安装好的 CUDA 驱动。

~~~powershell
python -B "$d/policies.py" --make --rules 128 --full --reps 3
python -B "$d/policies.py" --label t03large --rules 262144
~~~

## 候选回归

在本地准备好上一轮合成压力输入后，先对照[170 个哈希](evidence/pressure-inputs.csv)。分别执行边界组、既有保护和初步开发组。等级分开，缺任何输入即报错。--judge 会调用原始 C++ 评分器，内部另有 Python 校验。所有真实比赛候选的这些命令均不发起线上提交。

~~~powershell
python -B "$d/check.py" --build
python -B "$d/check.py" --suite smoke --label smoke207 --judge
python -B "$d/check.py" --suite pressure --label pressure207 --judge --slots 2
python -B "$d/check.py" --suite boundary --label edge207 --judge
python -B "$d/bench10.py" pressure207 --hard
~~~

运行批次首次入库时曾因同名模块优先级与两个压力文件短名在建立清单前停止，已修正为本轮模块优先和完整文件名。合法零分样本单列，失败汇总按状态和外部限制。所有既有实测回执保留。

## H3 已冻结的单文件

[构造脚本](publish.py)从上一轮字节核对过的父本开始，V207 → V208 → V209 → V210。V210 另用 [atlas.py](atlas.py) 合并重复词法片段，仍由普通 C++ 预处理器展开。版本号与字节清单见[全库索引](../../CF2291A_VERSIONS.md)。逐个重生成并与存件比较，--asm 会比对 GCC -O2 生成的汇编；现有源码只允许同字节。最后一次主编译用 -O2 -std=gnu++23，原始文件内还有父版优化指令。

~~~powershell
foreach ($v in 'V208','V209','V210') {
    python -B "$d/publish.py" $v --asm
    python -B "$d/check.py" --versions $v --suite smoke --label ("smoke"+$v.Substring(1)) --judge
    python -B "$d/check.py" --versions $v --suite pressure --label ("pressure"+$v.Substring(1)) --judge
    python -B "$d/check.py" --versions $v --suite boundary --label ("edge"+$v.Substring(1)) --judge
}
~~~

## 独立计时 E1

输入清单、二进制源指纹和 900 个有序工作见 [输入](evidence/e1-inputs.csv)、[源码](evidence/e1-binaries.csv)、[运行顺序](evidence/e1-plan.csv)。初次在本机建立后锁定清单。GCC 重编译可能受 PE 时间戳、工具链影响而改变二进制指纹。在异机复算时，另开临时输出目录，用相同数据和脚本核对**源码**、编译参数与输入 SHA，保存该机器自己的过程指纹。原证据文件不可被新观测覆盖。先在重载退出后单独运行计时，待其完整结束再批量核查，不与计时并行。

~~~powershell
python -B "$d/formal.py" --inputs --build --plan
python -B "$d/formal.py" --run
python -B "$d/formal_report.py" e1 --judge
python -B "$d/formal.py" --report
~~~

## 合法根上的直接恢复

[52.573 秒复现](windows.md)包含最短命令。大规模重放另依赖上轮真实 runs/ref。先运行 junction.py、slope.py 与 slope_end.py，再做区间宽度、历史交叠和实装。以下行按需选择，只有 --run 或无开关的专用脚本会启动相应批次。

~~~powershell
python -B "$d/novelty.py"
python -B "$d/memory_edges.py"
python -B "$d/living.py" --make
python -B "$d/life_report.py"
python -B "$d/livegraph.py" --make
python -B "$d/geodesic.py" --test --profile
python -B "$d/async_order.py" --make --test --replay
python -B "$d/async_end.py"
python -B "$d/arms.py" --make --test --replay
python -B "$d/arm_confirm.py"
python -B "$d/arm_confirm.py" --terminal --label t34c
python -B "$d/sparse_cut.py" --make
python -B "$d/sparse_cut.py" --limit 90000 --label t35b
python -B "$d/overlap.py"
~~~

## T22 两个供体的无桥与一桥

最慢的独立无剪枝对照是 bridge_free.py 1。本机这一步约六分钟。快速版只依赖旧终局、原图和 fenchel.py 写出的逐对核验值。每一轮都把最优分与固定头完整搜索逐对比较，并在 Python 端复核实际输出。--real 可按需缩减复测次数。

~~~powershell
python -B "$d/seam.py" --make --limit 0
python -B "$d/strand.py" --make --small --mode all --label t22a
python -B "$d/strand.py" --mode front --label t22f
python -B "$d/allbridge.py"
python -B "$d/bridge_free.py" 1
python -B "$d/fenchel.py" --make --test --count 4
python -B "$d/bracket.py" --make --test --real 2
python -B "$d/bound.py" --k 8 --make --test --real 1
python -B "$d/prefix_bound_check.py"
python -B "$d/shrink.py" --make --test --real 3
~~~

## T15 整数价格

只需 CPU 时可直接运行 cert_sample.py。完整优化在本机 CUDA 12.6 环境用 NVRTC，若试图跨机器重复浮点优化，不要求价表逐比特相同。判据是所有允许边和有理方向差通过独立的整数复算。

~~~powershell
python -B "$d/cert_sample.py"
python -B "$d/port_model.py" --make --compare --limit 4 --steps 0
python -B "$d/port_layer.py" --make --limit 0
python -B "$d/portfolio_gpu.py"
python -B "$d/port_check.py" --tiny --verify priced64
~~~

## 支撑与离线参考

本机用 uv 选 Python 3.12.13，依赖只装在忽略目录。模型单工人，UNKNOWN 按未解处理。原始报价编号保留。新参考需 [C 路线](corridor/REPRODUCE.md)、[P 路线](throughput/README.md)及本轮 T22 的已验表。先用第一份聚合的 64 个根运行 slope_end.py，后再用 t30b 的增量表加入第二份聚合，避免循环。

~~~powershell
uv venv --python 3.12.13 "$w/cp"
$solverPython="$w/cp/Scripts/python.exe"
uv pip install --python $solverPython ortools==9.15.6755
& $solverPython -B "$d/support_small.py"
& $solverPython -B "$d/support.py" --improve --secs 4
& $solverPython -B "$d/support.py" --improve --secs 5 --dev 1,2,3 --limit 48 --k 2,3 --label t18b
& $solverPython -B "$d/cp_front.py"
python -B "$d/cp_verify.py"
python -B "$d/elite.py" --make --run
python -B "$d/elite.py" --run --time 25 --variants 2,3 --dev 1,2,3 --label t20b --seed 443105208211
python -B "$d/frontier.py"
python -B "$d/slope_end.py"
python -B "$d/frontier.py" --label front2 --extra c48-verified,c50-verified,near,t30b-winners
~~~

## T12–32 其他干预

~~~powershell
python -B "$d/bridge_confirm.py"
python -B "$d/woods.py" --test --dev 0,1
python -B "$d/shade.py" --make --table --run
python -B "$d/shade.py" --table --run --dev 1,2 --label t13c --variants 0,1,3,7,10
python -B "$d/odds.py" --make --run
python -B "$d/odds.py" --run --dev 0,1 --label t16b --variants 0,2,4,7,8
python -B "$d/valence.py" --make --run
python -B "$d/remember.py" --make --run
python -B "$d/pocket.py" --make --run
python -B "$d/drift.py" --make --run
python -B "$d/drift.py" --run --dev 2,3 --label t25b --seconds 4.52 --variants 0,1,6,10,13
python -B "$d/radius.py" --make --run
python -B "$d/stream.py" --make --run
python -B "$d/confirm_stream.py"
python -B "$d/contact_check.py"
python -B "$d/contact.py" --make --prep --run
python -B "$d/audit_time.py"
~~~

以上复现入口均不接触正式提交页面。固定时钟重放、外部老师、同一条路径末尾的即时抬分、异种子全程序计时四种证据分开解释。[完整干预记录](interventions.md)。

H3 收尾增加[最小宽度的复查](windows.md)与跨四个候选的验证。执行 python -B "$d/frozen.py" --asm 核对已登记的源哈希、展开标记、汇编及 15+164+6 个回执。这些开发批次和 E1 的配置不同，只有 E1 要在所有本轮重任务退出之后单工人顺序执行。

## H3 后首批

[E1](E1.md)有独立计时、官方本地评分器和独立验算三层。以下为其它研究，按可用资源分别启动。带 --run 的过程与 E1 互斥。旧根类核验需要 H3 已有的 front2、上轮完整本地轨迹和图；[定理小例](evidence/law-tests.csv)不需要这些原始轨迹。

~~~powershell
python -B "$d/law_tests.py"
python -B "$d/area_probe.py"
python -B "$d/excursion.py" --make --late --terminal
python -B "$d/triad.py" --make --test --suite front2 --dev 0 --label t36front0
python -B "$d/triad.py" --suite front2 --dev 1,2,3 --label t36front
python -B "$d/triad.py" --suite late --label t36late
python -B "$d/triad.py" --suite short5 --label t36short
python -B "$d/seam_swap.py" --make --audit --run --dev 0 --seconds .45 --label t37v --variants 0,2,3,7
python -B "$d/seam_swap.py" --make --run
python -B "$d/phase.py" --make --run
python -B "$d/phase.py" --run --dev 0,2,3 --slots 2 --seconds 4.52 --label t38b --variants 0,1,2,7,10,12
python -B "$d/rich.py" --make --run --slots 1
python -B "$d/chords.py" --make --test --suite front2 --label t45front
python -B "$d/chords.py" --suite short5 --label t45short
python -B "$d/chords.py" --suite late --label t45late
python -B "$d/chord_compare.py"
python -B "$d/woven_check.py"
python -B "$d/weave.py" --make --test --suites front2,late,short5
python -B "$d/unwindowed.py"
~~~

预算路线的 12 份新增压力按两批价格证书构造。原始表元等价核对另需旧 30 张边界输入。单文件原件已经在仓库中，发布器只比较，已有文件字节不同时会报错。

~~~powershell
python -B "$d/factored_test.py" --check --generate
python -B "$d/factored_test.py" --replay
python -B "$d/more_locks.py" --cap 160
python -B "$d/more_locks.py" --cap 160 --replay
python -B "$d/publish.py" V211 --asm
python -B "$d/refit.py"
python -B "$d/publish.py" V213 --asm
python -B "$d/check.py" --versions V211 --suite smoke --label smoke211 --judge
python -B "$d/check.py" --versions V211 --suite boundary --label edge211 --judge
python -B "$d/check.py" --versions V211 --suite pressure --label pressure211 --judge
python -B "$d/guard_test.py" --label t42guard --groups new,extra
python -B "$d/guard_test.py" --label g213 --versions V213 --groups new,extra,edge,smoke
python -B "$d/check.py" --versions V213 --suite pressure --label pressure213 --judge
python -B "$d/acceptance.py"
~~~

## 07:50–H6

[T48](pentagon.md)先有 T36、T45 等模块核验。T49–51 需要 AL262 的原始字节。若先做长跑，rich.py 只在空闲研究时执行。复现存档中的 12 份首刷见下方 thread_verify.py，无需重跑 3,840 秒。自造运行时钟变化会导致长跑轨迹变化；不应用不同的重新计时覆盖存档。

~~~powershell
python -B "$d/pentagon.py" --make --test --suite front2 --label t48front
python -B "$d/pentagon.py" --suite late --label t48late
python -B "$d/pentagon.py" --suite short5 --label t48short
python -B "$d/five_trace.py"
python -B "$d/nested_verify.py"
python -B "$d/nested.py" --make --run
python -B "$d/shoulder.py" --make --test --dev 0,1,2,3
python -B "$d/rankloss_verify.py"
python -B "$d/rankloss.py" --make --run
~~~

[T52–58](continuation.md)使用首轮[同钟材料](evidence/tapes.jsonl)。按上文 T01 重建后，原始样本保留在 build 目录。T57 要能使用 NVIDIA CUDA 的 NVRTC。CPU 组和 GPU 组分别启新进程。按日志列的输入和输出字节摘要核对。

~~~powershell
python -B "$d/recover.py" --make
python -B "$d/recover_stats.py"
python -B "$d/reclaim.py" --make --test --run --variants 0,2,8,13 --seconds .4 --dev 0 --label t53v
python -B "$d/reclaim.py" --make --run
python -B "$d/starting.py"
python -B "$d/starter.py" --make --run
python -B "$d/starter.py" --run --dev 1 --seconds 4.52 --variants 0,7,8,13 --label t55b
python -B "$d/stop.py" --make --run
python -B "$d/stop.py" --run --dev 2,3 --seconds 4.52 --variants 0,1,8,15 --label t56b
python -B "$d/earlier.py" --make --small --large --val
python -B "$d/apply_stop.py" --make --run
python -B "$d/apply_stop.py" --run --dev 2,3 --seconds 4.52 --variants 0,2,15 --label t58b
~~~

[最短任务串](thread.md)依赖顺序见下，T60 使用的 C43 时钟终局源自子线目录。若只重做 [T59 和 T62–63 的证明](force.md)，使用上轮 cases.py 生成 dev3 十六图后，单独运行 thread_verify.py；它编译两个 C++ 核，使用本仓库 t59-proof、t62-proof 和 t63-certs 存档。它另对每种证明中的指定边执行一次不给未指定真值的匹配重建。其余从 T43 读取长跑轨迹的入口在原机使用。

~~~powershell
python -B "$d/thread_hint.py" --make --test --rich --rep 3
python -B "$d/thread_hint.py" --late --label t59late
python -B "$d/thread_live.py" --late --short
python -B "$d/dilute.py" --make --run
python -B "$d/frontier.py" --label front3 --extra front2-valid,t48front-winners,t43-final
python -B "$d/frontier.py" --label front4 --extra front3-valid,t61-out
python -B "$d/force.py" --make --test --rich --late --full
python -B "$d/force_exact.py"
python -B "$d/thread_verify.py"
python -B "$d/reroute.py" --make --test --rich --late
python -B "$d/dense_only.py"
python -B "$d/conflict_price.py" --make
python -B "$d/conflict_price.py" --late --label t65late --models 1,3,4,5
python -B "$d/h6_audit.py"
~~~

E2 另使用 second_panel.py --inputs --build --plan 冻结，保留所有原件，H6 后单独以 --run 执行。结束后使用 formal_report.py e2 --judge 以及 independent_panel.py e2 --judged。原始 720 份程序次序、输入与三组编译指纹分别见 [顺序](evidence/e2-plan.csv)、[输入](evidence/e2-inputs.csv)、[原件和变体](evidence/e2-binaries.csv)。

[H6 过程](h6_audit.py)逐组汇总完整程序的进程时长、CPU、可用内存及配对差。辅助组另运行 h6_usage.py，重复的本地 pilot 单列，判断时间与运行时间不可相加解释为单个求解器的开销。两张表不含未登记的单步验证、编译时间或模型推理秒数。

## H6 后的数学检验与推断实验

[T66](m21.md) 独立检查 493 种长度。普通检查不需要网络。若指定 --compare，需已在同一私仓获取 M 的 ea6504e。此命令仅写本地被忽略的编译目录和本分支离线证据。

~~~powershell
python -B "$d/eight_repair.py" --compare
python -B "$d/field_check.py"
python -B "$d/marks.py"
python -B "$d/bundle_check.py"
~~~

[二、三圈矩公式](dispersion.md)用独立置换枚举核验。field_check.py 还运行[强制插入](insert_kernel.md)的 Python 条件换头及多二换 C++ 全表内核。[四标记多面体](four_marks.md)分开核验。上面的程序无比赛提交入口。

[历史环流](archive_flow.md)对照包含显式供体和只看本局两组。本地需已保存上轮 dev 图及 AL262 的五秒、百秒终序。T71 不可提交。T72 研究器也含诊断环境变量，只有额外生成的纯候选才是独立参赛件。

~~~powershell
python -B "$d/circulation.py" --make --run
python -B "$d/qview.py" --make --run
~~~

[特征提取和逆匹配](transport.md)使用 T70 两个时点和离线强解。提取器输入不含未来目标；等其退出后才由 Python 比较真目标。学习只用 dev0 首个时点。T74 另起进程把训练常数编进 C++ 源，T76 用 [T69](insert_kernel.md) 的二换网络直接计算。

~~~powershell
python -B "$d/prospects.py" --make --generate --report --dev 0 --label t70
python -B "$d/prospects.py" --generate --report --dev 1,2,3 --label t70h
python -B "$d/inverse_fit.py" --check --train --eval 0
python -B "$d/inverse_fit.py" --eval 1,2,3
python -B "$d/project.py" --check --make --run
python -B "$d/field_live.py" --make --run
~~~

独立计时 E2 与上述开发任务错峰。两批程序均已逐份生成计分表且按整图配对后，可运行 replicate.py 给 E1 和 E2 共有的版本增加整族抽样敏感度。

## 10:52 前后的条件搜索

T77 从 T73 训练表读取冻结系数。T78–79 的条件分布和付费对照见[两段重插](twoholes.md)。T80 原始大图驱动很慢，建议按下方只对前四根复算，直接使用 T81 处理其余图。两者 --test 都作独立全域小例检查。各脚本从本目录读取代码，完整根在前序证据或旧轨迹中。不要在串行计时组工作时同时运行。

~~~powershell
python -B "$d/contrast.py"
python -B "$d/disagree_check.py"
python -B "$d/disagree.py" --make --run
python -B "$d/twoholes.py"
python -B "$d/fees_check.py"
python -B "$d/conditional.py" --make --run
python -B "$d/double_move.py" --make --test --suite front4 --label t80front --cases dev0-chains8480,dev0-sparse500,dev0-risk410,dev0-dense480
python -B "$d/double_move.py" --fast --make --test --suite front4 --label t81front
python -B "$d/double_move.py" --fast --suite front4 --label t81wide --limit 24
python -B "$d/double_move.py" --fast --suite late --label t81late
python -B "$d/double_move.py" --fast --suite short5 --limit 2 --label t81short
python -B "$d/twin_verify.py"
python -B "$d/frontier.py" --label front5 --extra front4-valid,t81wide-winners
python -B "$d/absorb_test.py"
python -B "$d/absorb.py" --make
python -B "$d/absorb.py" --label t82front --suite front4 --count 1
python -B "$d/absorb_live.py" --make --run
python -B "$d/sample.py" --make --run
python -B "$d/qview.py" --run --dev 0,3 --label t72b --seconds 4.52 --variants 0,5,8,17
python -B "$d/project.py" --run --dev 1,3 --label t74b --seconds 4.52 --variants 0,2,6,17
python -B "$d/field_live.py" --run --dev 1,2 --label t76b --seconds 4.52 --variants 0,2,7,10
python -B "$d/field_summary.py" --labels t71 t72 t72b t74 t74b t76 t76b t77 t79 t83 t85
python -B "$d/after21.py"
~~~

### V214 与 E3

V214 源文件生成不覆盖不同版本，先复核[候选](absorption.md)依赖的父版。link_eval.py 需要 E2 完整核判结果。E3 的 V213plus 仅改变内部钟，仍与其它程序一样接受 5 秒外限。若在其它机型重跑，用独立目录或把对应的旧证据备份后使用另一个标签；重编译后工作树的二进制摘要可能与已冻结计划不同，不应声称覆盖旧回执。

~~~powershell
python -B "$d/publish.py" V214 --asm
python -B "$d/check.py" --versions V214 --suite pressure --label pressure214 --judge --slots 2
python -B "$d/guard_test.py" --versions V214 --groups edge,new,extra,smoke --label g214
python -B "$d/link_eval.py" --make
python -B "$d/third_panel.py" --inputs --build --plan
python -B "$d/third_panel.py" --run
python -B "$d/formal_report.py" e3 --judge --threads 2
python -B "$d/independent_panel.py" e3 --judged
~~~

## T86–96 及第三次复验

[T86、T87](laminar.md) 共用一个 T86 闭合表。T86 的全部三角形可以嵌套，T87 在其上再允许任意长度的外层直接奇圈及多个分开的外层动作。命令中的上限控制可用的内部位移与短段长度。这里不复用 T22 的 strand.py。 [T88](parking.md)、[T89](zero_price.md)、[T90](components.md)、[T91](opposed.md) 和 [T93–94](residue.md) 分别给出性质和限制。

~~~powershell
python -B "$d/laminar.py" --make --test --suite front4 --label t86front
python -B "$d/nested_merge.py" --make --test --suite front4 --label t87front
python -B "$d/parking.py" --make --test --run
python -B "$d/zero_price.py" --make --test --suite front4 --label t89
python -B "$d/components.py" --test --run
python -B "$d/opposed.py" --make --test --suite front4 --label t91front --limit 2
python -B "$d/opposed.py" --suite front4 --label t91wide --limit 8
node "$d/cross_audit.js"
node "$d/parking_audit.js"
python -B "$d/cross_check.py" --make --test --suites front4,late,short5
python -B "$d/residue.py" --make --test --n 8 --run
python -B "$d/residue_witness.py"
python -B "$d/arc_adaptive.py"
python -B "$d/gangway.py"
foreach ($item in @("late","short5")) {
    $suffix = if ($item -eq "late") {"late"} else {"short"}
    python -B "$d/laminar.py" --suite $item --label "t86$suffix"
    python -B "$d/nested_merge.py" --suite $item --label "t87$suffix"
    python -B "$d/opposed.py" --suite $item --label "t91$suffix" --limit 2
}
~~~

E3 运行时，CPU 只供单个正式计时子进程。以上 C++ 研究核和压力复算要与计时分开。E3 在正式核判完整前先用 after_panels.py --quick 核对每格排程与数据，核判结束后用下方命令验证两批共用版本的输入分组、编译字节、保护和重采样。

~~~powershell
python -B "$d/after_panels.py" --judged
~~~

### V215、V213plus 和 E4

E3 的 V213plus 字节可以在 third_panel.py 的 extra(0) 复原。压力程序直接使用它的原二进制。本轮 V215 未修改主时限。先核对指纹、单文件优化汇编和对局外限，避免把插桩版与比赛版混用。

~~~powershell
python -B "$d/publish.py" V215 --asm
python -B "$d/check.py" --versions V215 --suite pressure --label pressure215 --judge --slots 2
python -B "$d/guard_test.py" --versions V215 --groups edge,new,extra,smoke --label g215
python -B "$d/check.py" --versions V213plus --suite pressure --label pressure213plus --judge --slots 2
python -B "$d/clock_guard.py"
python -B "$d/fourth_panel.py" --inputs --build --plan
python -B "$d/fourth_panel.py" --run
python -B "$d/formal_report.py" e4 --judge --threads 2
python -B "$d/independent_panel.py" e4 --judged
python -B "$d/panel_health.py" e1 e2 e3 e4
~~~

### H9 后

[T98](angles.md) 从旧轨迹与相对形状恢复打孔位置。前一条命令需要旧轨迹。仅重放存档的 13 个打孔输入及对照 40 份增分解，先还原同名开发整图，再直接执行 angle_check.py。原始 V213plus 通过 197 份压力后按哈希写为 V213.1，生成器不会覆盖内容不同的文件。

~~~powershell
python -B "$d/angles.py" --test --run --all
python -B "$d/angles_best.py"
python -B "$d/angle_check.py"
python -B "$d/guard_latch.py"
python -B "$d/clock_bytes.py" --verify --register
~~~


T99 直接试一次历史变化的外推。E4 后的最后统计按整图赋权，每图先对自己的共同初始化取均值，默认原件另列。核验四张表的 240 份输入哈希和 E2–4 的 V213 跨组结果。

~~~powershell
python -B "$d/extrapolate.py"
python -B "$d/fourth_stats.py" --judged
~~~

### T100–103 及时间汇总

[T100–102](bins.md) 都是解码研究，不能做比赛原件。T100、T101 看根、箱号和块序；T102 仅看根和计数表；[T103](quota_count.md) 数单路体积。对照宽度 1 实际等于完整提示。需先保留开发图生成器、100 秒轨迹与 t59-proof.jsonl。实测大任务应在 E4 的正式计时进程退出以后运行。

~~~powershell
node "$d/gradient_audit.js"
node "$d/quota_cross.js"
python -B "$d/coarse.py" --make --test --run
python -B "$d/angle_proof.py" --make --test --run
python -B "$d/traffic.py" --make --test --run
python -B "$d/quota_count.py" --test --run
python -B "$d/wait_view.py"
node "$d/wait_view_check.js"
python -B "$d/h10_usage.py"
~~~

最后两项分开核对交互示例四个状态与已保存的子进程账。缺少原始大目录时，已随提交保存的统计表和小图重建仍可单独审阅，不能在没有原始时间记录时重造旧回执。


四批均已计时、核判并有原始输入时，可运行 delivery.py 交叉核对每一份程序哈希、标准输入哈希、外限、上游原件和完整本地评分器结论。这个入口不运行新一次求解。

~~~powershell
python -B "$d/delivery.py"
~~~


### 补充确认和归因

E5 在看到 E4 的差额后追加，程序和种子沿用原件，采用另外的完整 16 族输入。这个小组只比较三份候选，没有 AL262。T104 使用 E4 已有的 V213 整序，仅核算接力本身。请先生成 E4 全部记录，再运行这些对照。

~~~powershell
python -B "$d/latch_paired.py"
python -B "$d/angle_proof.py" --run --widths 4,8 --steps 128 --cap 128 --label t101b
python -B "$d/angle_proof.py" --run --widths 4 --steps 128 --cap 4096 --label t101c
python -B "$d/angle_proof.py" --run --widths 4 --steps 128 --cap 196608 --label t101d
python -B "$d/coarse.py" --run --widths 8,16 --steps 256 --mask 2 --label t100b
python -B "$d/fifth_panel.py" --inputs --build --plan
python -B "$d/fifth_panel.py" --run
python -B "$d/formal_report.py" e5 --judge --threads 2
python -B "$d/independent_panel.py" e5 --judged
~~~


T105 只更换证明树的剪枝与选点，继续用相同的四缝分箱与解码器。没有放开块序，未证明的根单列。

~~~powershell
python -B "$d/angle_proof.py" --tight --make --test --run --widths 4 --steps 128 --cap 6000 --label t105
~~~

重放 T105 提示时，bin_replay.py 只向内核提供根、箱号与块序，先核内核指纹。先前 4 批整图运行与追加的 16 图分开复核。确认前四组无缺失后，用以下命令汇总第五组与主程序的资源账。

~~~powershell
python -B "$d/bin_replay.py"
python -B "$d/finish_panels.py" --judged
python -B "$d/h10_usage.py"
~~~


最后用下方命令检查五批程序次序、非重叠时钟、源及二进制指纹、完整输入去重、剩余分数误差和四个候选各自的最大进程寿命。表内的 all 组不把所有版本混合成一次实验。

~~~powershell
python -B "$d/final_review.py"
~~~


最后一次补证 T105b 将结点上限扩大到 786,432，其他条件与 T105 一致。只在离线运行，样本里已有单个内核超过 18 秒。

~~~powershell
python -B "$d/angle_proof.py" --tight --run --widths 4 --steps 128 --cap 786432 --label t105b
~~~


如果只核对强根的 12 个盲重建，先按 T105 命令编译 tightShape，生成原始同名开发输入并备好本地评分器，然后直接执行 `python -B "$d/bin_replay.py" --blind-only`。这个入口只读 t105-blind.jsonl 中的允许字段，不查 t105-events.csv 或带输出的提示包。它仍有相对块序和桶号，不能直接参加比赛。
