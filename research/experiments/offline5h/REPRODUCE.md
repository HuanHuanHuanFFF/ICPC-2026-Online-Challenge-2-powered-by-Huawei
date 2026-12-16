# 离线实验复现

以下命令在私人仓库根目录执行，依赖 Python 3.11+、NumPy、MinGW GCC 13.1 或兼容的 C++23 编译器。时间敏感的求解器在不同调度与机器上会输出不同排列。精确数学检查只需 Python 标准库。

## 最短路径

只核对参考解时，运行 `python -B research/experiments/offline5h/bundle.py --regenerate`。此命令只生成合成输入，并逐项检查已存终局，**无需跑数小时搜索**。归档包括[输入、二进制与源码身份](findings/reference/manifest.json)、[各次最终任务序列](findings/reference/orders.txt)、[运行与分数](findings/reference/runs.csv)、[每图主实验最好解](findings/reference/best.jsonl)。序列首字段为 图名__版本__内部秒__种子，其后从 1 开始编号。阶段切片和搜索计数仍依赖原始轨迹，核对终局不能证明那些时钟数据。本轮 Python 为 3.14，NumPy 为 2.4.6；输入哈希变化先复核版本和换行。

只核对归零反例时，按[指派压力](findings/affine.md)与[单异常压力](findings/sweep.md)中的步骤，普通复核无需任何云端凭据。若复建十张 Ultra 压力，还需要取得 Ultra 分支 `dad8551` 的 Git 对象。算法假设、具体比较和所有非官方数字的解释见[路线记录](ROUTES.md)。

## 数学和反例

~~~powershell
$r='research/experiments/offline5h'
$w='build/cf2291/offline5h'
python -B "$r/locks_exact.py"
~~~

核对计数、两个反例及证明见 [locks](findings/locks.md)。原版的实际超支检查见 [n48](findings/n48.md)。

## 同图多时限

[源码取件表](build.py) 在 Git 私有历史上按完整提交哈希读取，并检查文件 SHA-256。浅克隆需先取回对应分支的历史。使用 [Dot R01 生成器](../dot-r01/persistent/bench.py)，生成的输入、可行见证、元数据分开保存。程序只从标准输入读图。环境记录见 [DESIGN](DESIGN.md)。

~~~powershell
git fetch origin dot/cf2291a-ultra-48h dot/cf2291a-persistent-48h
python -B "$r/cases.py" dev smoke
python -B "$r/build.py" AL262 A299 Probe
python -B "$r/run.py" test --slots 3
python -B "$r/verify.py" test --events
python -B "$r/run.py" ref --slots 7
python -B "$r/verify.py" ref --events --full
python -B "$r/analyze.py" --out "$w/analysis"
~~~

`test` 是 2 图 × 3 程序 × 2 时限的预检，`ref` 是 64 图 × 3 程序 × 8 次。部分集用 `--count 4`，分析时去掉 `--out` 和校验的 `--full`。与 [n48](findings/n48.md) 的评分器交叉核验时，对 verify.py 加 `--scorer "$w/score.exe"`，可指定 `--limit 16`。完整归档要核对实际文件名集合、输入 SHA、输出合法性、轨迹顺序、全部快照和终点分数。

- `run.py` 以版本、图、单次时限、种子为键，完成项原子写入 `runs/<label>/*.json`，每次最佳可行解及阶段、计数、时间压缩到同名 `.trz`，由 `analyze.records` 读取。时限不同采用独立种子，同一图同一档各程序共用种子标识，生成器和求解器的种子分离。5 秒用了 [SEED](run.py) 的索引 0、1、3、4、5，25 秒为 2、6，100 秒为 7。
- A 系列的 phase 0、1、2、3、4 分别为建解与救援、预热、主修复、末段专用搜索、返回修复。ProbePrice 为 0、1、2。原版 ProbePrice 的 trials 只在调试宏下计数，本轮不启用，判断工作量用 steps 和 loops。记录只在改进时产生，某一时点取已记录的最后一份最佳排列，不能由此恢复所有曾访问的状态。
- 跑同一标签时只开一个控制器。Windows 子进程用低于正常的优先级；`--until` 接受带时区的 ISO 时间，避免新开来不及完成的试验。每 5 秒读系统繁忙比例、可用内存、D 盘空间。可向 `$w/ref.slots` 写 1 到上限的整数调低并发、0 暂停新发、−1 排空退出。恢复前移除自己设置的限流文件，再用同一命令，已有结果按原始输入、源码与二进制指纹校验后跳过。跨机器复现实验请使用新目录，勿复用旧二进制和部分结果。
- 墙秒含启动与读入，cpu 为 Windows 进程内核加用户态时长；internal 使用原求解器的 clock()，不假设等于进程 CPU 秒。记录步骤和用量可识别提前退出。离线长轨不受正式 5 秒限制。每份运行另有父进程超时；正式候选另做 5 秒外限测试。

## 诊断与实钟对照

下列命令以已有 ref 为起点。时间带和测量版只能在相应二进制与运行环境中重放。首次运行 `reach.py` 自己生成新带，不尝试还原跨机时钟。判断重放成功要求时间带读取恰好用完、搜索计数、逐链摘要、最终随机状态与输出完全一致。fork 的分支采用独立局部随机态，两次走六步以内，结束恢复父状态；保留同带验证，实际程序不会读取探针结果。不同反事实不能视为独立正式得分。

~~~powershell
python -B "$r/rank.py" --make --fit
python -B "$r/early.py" --limit 16
python -B "$r/choice.py"
python -B "$r/classes.py"
python -B "$r/reach.py" --make --run --count 16
python -B "$r/other_target.py" --run --tags short,other
python -B "$r/profile_replay.py" --make --run
python -B "$r/fork.py" --make --run
python -B "$r/fork_report.py"
python -B "$r/shadow.py" --make --run
python -B "$r/cycle.py" --make --test 260 --count 64
python -B "$r/archive.py" --diag --folder "$w/analysis"
~~~

每一项开关见 [ROUTES](ROUTES.md)，索引是 trial.py 内的 DEVSEED。额外 300 秒用 `python -B "$r/run.py" focus --slots 2`，完成后运行 `python -B "$r/archive.py" --ref --extra --folder "$w/analysis"`。逐份用官方本地评分器复核可运行 `python -B "$r/judge.py" ref focus`；它会跳过已核实且原记录 SHA 相同的条目。不可在同一标签内混用不同源文件。以下用本次开发配置。

~~~powershell
python -B "$r/trial.py" r1dev --make R1 --names R1_0,R1_1,R1_2,R1_3,R1_4
python -B "$r/trial.py" r2dev --make R2 --names R2_0,R2_1,R2_2,R2_3,R2_4,R2_5 --time 1.9 --indices 2,3
python -B "$r/trial.py" r4dev --make R4 --names R4_0,R4_1,R4_2,R4_3,R4_4,R4_5,R4_6 --time 1.8 --indices 4,5
python -B "$r/trial.py" r6dev --make R6 --names R6_0,R6_1,R6_2,R6_3,R6_4,R6_5,R6_6 --start 16 --time 2.1
python -B "$r/trial.py" r6full --names R6_0,R6_3,R6_5,R6_6 --start 32 --count 32 --indices 6,7 --time 4.52
python -B "$r/trial.py" r8dev --make R8 --names R8_0,R8_1,R8_2,R8_3,R8_4,R8_5 --start 16 --time 2.1 --indices 2,3
python -B "$r/trial.py" r9full --make R9 --names R9_0,R9_1,R9_2,R9_3 --start 32 --count 32 --indices 4,5 --time 4.52
python -B "$r/archive.py" --labels default --folder "$w/analysis"
python -B "$r/release.py" AL262 A299 V202 V202.1 --run v202ordinary --mode dev --start 48 --count 16
python -B "$r/repeat.py" --run --slots 3
~~~

## 第二阶段

以下同样在仓库根目录，沿用上文的 `$r` 和 `$w`。第一组依赖已完整生成的 ref、focus 与开发图。核心参考表仍可按最短路径复核。追加百秒组若省略 `--count 32` 会多跑一倍。

~~~powershell
python -B "$r/run.py" repeat100 --count 32 --slots 3
python -B "$r/verify.py" repeat100 --events
python -B "$r/judge.py" ref focus repeat100
python -B "$r/repeat_long.py" --save "$w/analysis/repeated.csv"
python -B "$r/crossing.py" --folder "$w/analysis"
python -B "$r/horizon.py" --run --slots 4 --save "$w/analysis/far900.csv"
~~~

R14–R22 的父本、机理与停止条件在[路线记录](ROUTES.md)，实际原始分差在[配对表](findings/stage2/trials/effects.csv)。R15、R15B、R16、R18 都有依赖其他运行结果的专用诊断，须先有 ref，不可传入单文件。R21 须先按上文建立相同时钟带。后台对外部耗时设了截止保护，复现时以本机当前时间给出的未来时间替代。推荐分别启动，避免并发抢占。

~~~powershell
$stop=(Get-Date).ToUniversalTime().AddHours(4).ToString("o")
python -B "$r/glide.py" --make --run
python -B "$r/glide_more.py" 3 $stop
python -B "$r/glide.py" --run --label r14full --names R14B_0,R14B_1,R14B_2 --time 4.52 --start 32 --count 32 --indices 4,5,6
python -B "$r/oracle_guidance.py" --make --run
python -B "$r/guide_mean.py" --make --run
python -B "$r/calibration.py" --make --count 64
python -B "$r/cal_hint.py" --make --run
python -B "$r/motion.py" --make --run
python -B "$r/moments.py"
python -B "$r/rank_transfer.py" --make --run
python -B "$r/priced.py" --make --run
python -B "$r/priced.py" --run --label r19full --time 4.52 --start 0 --count 32 --indices 4,5 --modes 0,3,5,8
python -B "$r/thermo.py" --make --run
python -B "$r/thermo.py" --run --label r20full --time 4.52 --start 16 --count 32 --indices 2,5 --modes 0,4,5
python -B "$r/perf.py" --make --run
python -B "$r/contact.py" --make --run
python -B "$r/contact.py" --run --start 0 --count 32 --indices 0,3 --time 4.52 --label r22full --modes 0,1,2,6
~~~

## V203 系列

只验证数学反例时运行 [gap_check.py](gap_check.py) 与 [j10.py](j10.py)，只需 Python 标准库。以下先重建 116 张输入和已归档排列，无须重新求解。重新生成旧十张回归图需要前文的 Ultra Git 对象和 C++ 工具链。重建 n48 需要 B 快照。每张的预算取自已存合法序，切勿用当前机器定时重跑的结果换掉硬预算。

~~~powershell
python -B "$r/gap_check.py"
python -B "$r/j10.py"
python -B "$r/cases.py" smoke
python -B "$r/affine_archive.py"
python -B "$r/sweep_archive.py"
python -B "$r/regress.py" --generate
python -B "$r/cut_archive.py"
python -B "$r/tree_cases.py"
python -B "$r/last_cut.py" strict
python -B "$r/last_cut.py" guard
python -B "$r/publish.py" --name pressure
~~~

校验压缩前后两种编译结果及实际重新运行。参数 `--mode extended` 需要上述输入，保留默认 count=2。默认从已登记字节重建，若本地原件同名且不同则停止。

~~~powershell
python -B "$r/release.py" V203 V203.1 --asm --run verifyRank --mode extended --slots 2
python -B "$r/judge.py" verifyRank
python -B "$r/release.py" V203 V203.1 V202 V202.1 AL262 A299 --run devRank --mode dev --start 48 --count 16
~~~

需要比较求界方式时，先生成诊断源码再逐步运行。R26 的长复核只跑了 R25B 生成时花费超过 .25 秒的实例，选择口径见 [stairs.py](stairs.py) 与[证书记录](findings/cut/generalization.jsonl)。最后一项三分实验读上一步的长复核结果。未使用未来时刻的外部 CF 数据。

~~~powershell
python -B "$r/conflict.py" --make --small 360
python -B "$r/long_cut.py" --seconds 40
python -B "$r/rankprice.py" --make --scan --small 500
python -B "$r/ranktree.py" --make --scan --small 700
python -B "$r/ranktree.py" --scan --sec 40
python -B "$r/stairs.py" --make --scan --small 550
python -B "$r/stairs.py" --scan --rare --styles 2 --sec 32
python -B "$r/trident.py" --make --scan --small 450
~~~

## R27–R33 与 V204

先有开发图和 ref。R31 只做诊断，读入的热身序不能传给候选。候选的同钟比较在仪器版本之间进行，正式字节的计时另算。下列命令分次执行，各自用新的输出目录或沿用同身份缓存。

~~~powershell
python -B "$r/group.py" --make --run
python -B "$r/schedule.py" --make --run
python -B "$r/schedule.py" --run --label r28full --modes 0,00,2,3 --start 0 --count 32 --time 4.52 --indices 0,5
python -B "$r/exitpick.py" --make --run
python -B "$r/exitpick.py" --run --label r29full --modes 0,1,8,10 --indices 4,7 --start 16 --count 32 --time 4.52
python -B "$r/exitpick.py" --run --label r29confirm --modes 0,1,8,10 --indices 0,2,4,6 --start 48 --count 16 --time 4.52
python -B "$r/arcprice.py" --make --run
python -B "$r/exchange.py" --make --generate --run
python -B "$r/diagnose.py" --confirm
python -B "$r/parity.py"
python -B "$r/threshold.py" --make --run
python -B "$r/release.py" V204 --asm --run test204 --mode extended --slots 2
~~~

最后一行还需按 V203 小节重建所有压力。只复核数学结论时可跳到 `parity.py`，它不读其他运行结果。半权例可用 `python -B "$r/parity_search.py" --search 600 --lo 5` 和加 `--strong` 复找。两例搜索权重按减去 7 再乘 2 化简，在 p 恒定时只改常数和尺度。

## 独立实钟验证

本机已冻结五个程序。新目录中以下先检查编译对象，再按标签跑完。中断时保留本地结果和二进制，重复运行只补缺项。若有同标签不同编译哈希则停止，此时应换新的本地研究目录做复核。首次运行请为留出输入保留足够生成时间。计分器的 `--below` 指低于正常优先级，默认更低，空闲内存不足时暂停发新进程。

~~~powershell
python -B "$r/cases.py" hold shift
python -B "$r/release.py" AL262 A299 V203 V203.1 V204
python -B "$r/panel.py" --run --save --slots 3
python -B "$r/judge.py" finalhold finalshift --below
~~~

上述运行保留首轮，额外两轮可以运行 `python -B "$r/reliability.py" --slots 3`，随后 `python -B "$r/replicates.py"`。若只核对已保存的排列，在本机已生成开发与留出图的前提下，分别运行 `python -B "$r/publish.py" --name initial`、同命令的 `pair1` 与 `pair2`。标记超时而没有排列的行只检查失败记录与零分，不能据此复原超时时的进程输出。三轮保持每张图每个程序的初始种子和生成字节不变。

## V205、V206 与整数证书

先按 V203 小节建立原 116 张压力。下列四个检查器从已存文本证书出发，独立恢复后续新图并检查每个格或每个未被剪掉的前缀，不要求重新做限时优化。新版本实际重跑时先验证预处理和汇编，再用已登记单文件。下列 `$r` 沿用文首目录变量。

~~~powershell
python -B "$r/grid_verify.py" --check
python -B "$r/grid_extra.py" --check
python -B "$r/lattice_verify.py"
python -B "$r/boundary.py"
python -B "$r/grid_release.py" --asm
python -B "$r/lattice_release.py" --asm
python -B "$r/release.py" V205 V206 --run safetyNew --mode extended --slots 2
python -B "$r/lattice_trial.py" --run manyNew --slots 2
~~~

若只检查本轮提交到私库的压力输出，生成上述输入、smoke、dev 和 hold 后执行 `python -B "$r/publish.py" --name protection` 及 `python -B "$r/publish.py" --name lattice`。前者含计时复测和早期双异常对照，后者含第七、八异常的失效例以及少量串行复测。实际从新数据做离线搜索的命令如下。不要用临时搜索结果覆盖已归档证书。

~~~powershell
python -B "$r/twins.py" --make --scan 2 --small 300
python -B "$r/lattice.py" --make --scan 24 --seconds 4 --small 200
~~~

## 最终复核

使用 [H5](H5.md) 的最终表时，先按上文重建相关输入。上界复核无需重新优化，单独执行 `check_ceiling.py`。若要复核 M 的具体见证、全部后续参考解与端点子问题，按以下顺序运行。复核既有结果可省略重新跑比赛程序的步骤。

~~~powershell
python -B "$r/long_archive.py"
python -B "$r/check_ceiling.py"
python -B "$r/stars.py" --small
python -B "$r/late_m.py"
g++ -std=gnu++23 -O2 "$r/endface.cpp" -o "$w/bin/endface.exe"
python -B "$r/face_check.py"
python -B "$r/publish.py" --name exchanges
python -B "$r/publish.py" --name afterM
~~~

追加的 44 图使用独立种子。只看归档可运行 `python -B "$r/cold.py" --generate` 与 `python -B "$r/publish.py" --name cold-results`。重新计时时须已生成 AL262、A299、V203、V203.1、V204、V205、V206 原件。之后执行 `python -B "$r/cold.py" --run --slots 2`。如果新运行也有超时，再以 `python -B "$r/serial.py" --run` 串行补测整图。入口判据单独运行 `python -B "$r/activation.py" --make`，它从上述归档表读取分组，需先有普通图、压力和 M 输入。

时间异常原记录保留，不把串行复测覆盖进原标签。原始负载和诊断记录不随源码分发。带 `--save`、`--freeze`、`--write` 的导出步骤只在有意生成新记录时使用，正常复核不需要重写已归档文件。
