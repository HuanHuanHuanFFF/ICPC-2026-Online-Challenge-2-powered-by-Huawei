# 离线实验复现

以下命令在私人仓库根目录执行，依赖 Python 3.11+、NumPy、MinGW GCC 13.1 或兼容的 C++23 编译器。时间敏感的求解器在不同调度与机器上会输出不同排列。精确数学检查只需 Python 标准库。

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
