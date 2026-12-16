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
