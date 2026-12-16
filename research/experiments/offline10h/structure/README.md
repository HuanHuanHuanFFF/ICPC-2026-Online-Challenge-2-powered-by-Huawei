# 结构线 · 分开计算可修复与不可避免的坏邻接

研究目的、控制与失败判据归入[路线记录](ROUTES.md)。生成与采样仅用于本地，不调用评测平台。父本是 H5 保留的 AL262，候选变换见 [compact.py](compact.py) 的 patch。作为插入段时使用 [hall.hpp](hall.hpp)，在父本 initW() 之后、Learn::init() 之前调用一次 fluxCredit()。读入原始标准输入，逻辑只依赖输入与当前计划，无随机数、GPU 或外部提示。实验脚本另加模式、时限、种子和诊断，不能直接提交。综合版需由主控另核版本、代码大小、全时净分与保护逻辑。

- [端口势与 Hall 证明](prices.md)说明为什么完整排列的估值差不变，哪些修复决策会改变。
- [位置错位反例和精确解](position.md)说明为什么基于端口的检测会看漏，以及假阳性、孤立槽的精确切线证书。
- [统计脚本](gate.py)把计价和空算按同图种子对齐，按图汇总，重采样按输入分组 10,000 次。自造输入的部分底图复用了同一组随机变量，区间只描述所见输入。

## 复验

在仓库根目录用 PowerShell，Python 3.11+ 和 NumPy，GCC 13.1。先按[上一轮复现方法](../../offline5h/REPRODUCE.md)恢复 dev 输入和 AL262 指针。profile、scope 对原时间片的审计须有机器上的原始 ref/*.trz；若缺少这些文件，重跑会得到新的时间片与哈希，不能替代原记录。其余实验不依赖轨迹。

~~~powershell
$s = 'research/experiments/offline10h/structure'
python -B "$s/palette.py"
python -B "$s/compact.py"
python -B "$s/profile.py"
python -B "$s/panels.py"
python -B "$s/scope.py"
python -B "$s/anchor.py"
python -B "$s/anchor.py" replay
~~~

求解器成对试验使用多组输入，可能持续数十分钟。只在有评测预算时执行。CPU 使用按低优先级单核串行。若已存在同名结果，trials 核对源码与时限后复用。完整验证保留原失败，不剔除计时噪声。

~~~powershell
foreach ($label in 'port2','port4','flow2','hall4') { python -B "$s/trials.py" $label }
python -B "$s/effects.py" port2 port4 flow2 hall4
python -B "$s/gate.py" hall4
python -B "$s/judge.py" replay
~~~

源码打包前请先在独立副本中复验，以上记录生成脚本会在本目录输出同名表。C++ 原版计时器为 Windows clock() 墙钟，插桩表中另记进程 CPU 时间，内存为峰值工作集。
