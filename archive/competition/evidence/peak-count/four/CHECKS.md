# 原始输入和整数复验

结论见[四组有限证明](README.md)、[有界组比例和奇偶过渡](BLOCKS.md)、[仙人掌的峰率与方向](CACTUS.md)和[近满时的分数分布](SCORES.md)。本目录下 CPython 3.14.0 执行 `python -B replay.py`，先读 [SHA256SUMS](SHA256SUMS) 核对源文件、输入、证书和原始输出，再依次执行下表。复验只用标准库，既不重写证书也不调用数值规划。哈希按原始字节，行尾差异会导致校验不符。

| 复验源码 | 原始输出 | 独立检查内容 |
|---|---|---|
| [ranks.py](ranks.py) | [ranks.txt](ranks.txt) | 四组九类的相邻层整数运送、缺态与四点链分片 |
| [check.py](check.py) | [check.txt](check.txt) | 按[行定义](moment_rows.py)展开两份升质反向条件证书 |
| [independent.py](independent.py) | [independent.txt](independent.txt) | 不导入行定义。独立从 4,096 个三角状态组合和实际单翻恢复轨道权、可达性和全部整数乘子。[两正两负编号](labels2.json)、[全正编号](labels4.json)只给变量次序 |
| [scaled_check.py](scaled_check.py) | [scaled.txt](scaled.txt) | 38 个幅度锥和七个比值分支的互斥比较、权重与整数上限 |
| [native24.py](native24.py) | [native24.txt](native24.txt) | 两个原生输入的全部 8,192 条词，所有单翻、精确预算和十位比较 |
| [cross.py](cross.py) | [cross.txt](cross.txt) | 只配中央失配角的反例 |
| [blocks.py](blocks.py) | [blocks.txt](blocks.txt) | 三角、三叶星、四点路径的小系数网格，另有五圈、四叶星各 8,000 份定种样本，并补 12 份靠近主方向的微扰。对小捆所有辅助端态逐个检查流量和散度 |
| [parity.py](parity.py) | [parity.txt](parity.txt) | 45 组星形系数的整数容斥、严格方向与最近十位的有理包络 |
| [physical.py](physical.py) | [physical.txt](physical.txt) | 星形真实输入的逐位置计费、窗口、收益风险、十位样本和压缩输入展开哈希 |
| [cactus.py](cactus.py) | [cactus.txt](cactus.txt) | 210 个袋分隔对照，5,010 份小图系数，全角重算 2 到 13 叶星的峰与中央层比值 |
| [sharp.py](sharp.py) | [sharp.txt](sharp.txt) | [496 任务](sharp496.in.gz)两侧分数锐例，读取全矩阵，按 31,125 个总量格作 61,504 个有理指数比较。小版 24 任务全枚举 |
| [width.py](width.py) | [width.txt](width.txt) | [498 任务](width498.in.gz)峰内方差锐例，读回每个可达总量的全部邻接比较，另在 22 任务枚举 2,048 角 |

### 预言与修正

先有[四组预案](PREDICTIONS.md)，再有[按质量加权的比较](MOMENT-PREDICTIONS.md)、[中央失配配对](CROSS-PREDICTIONS.md)、[有界分量](BLOCK-PREDICTIONS.md)、[奇偶过渡](PARITY-PREDICTIONS.md)、[等质幅度](SCALE-PREDICTIONS.md)和[原生精度](PHYSICAL-PREDICTIONS.md)。各预检只覆盖相应时间之后的测试。三组 171 和四组同一构造的 876 是出发点，四组上界初值为 1212。

* 一开始想把两正两负中层的 96 个正向失配角与 96 个负向失配角一一排斥。按组幅度取 1、1、1、3 时，负向失配中恰有一半在这种特定配对下完全没有互斥邻居，最多只能连 48 对。这个负例不排除其他非中央限制。
* 不引入实际质量时，两个正组和两个负组的层宽 1206 确能作为抽象反链取到。用量值逆序后，第一份浮点对偶的有理化残差曾出现一个标量列为 −1，不能当作证明。现在给四个目标不等式各增一份正整数倍，重新展开后所有列都非负。两个独立脚本逐列检查。
* 后续[标记最大局部跨度的试验](leader.py)只作诊断。两正两负的数值松弛约 1190.075。没有将其取整写作上界。[早期普通小表](probe.py)和[中心三角的试表](balanced.py)用于交叉观察，并非正式界。普通短边比值表初版把 $D,E$ 的异态同名义值误作实际相同，独立检查拒绝。已补上它们之间 $0.5w$ 的误差再生成并核对证书。
* 24 任务最先考虑的费用差是 $(-375,-375,+1)$。调整至 $(-500,-500,+1)$ 后，将危险中央角的共同费用跨度从 2250 压至 1501。两份正式输入只改变总费用的共同部分。未舍入和十位峰数分别列示，未做实交。
* 星形小系数核验中，早期脚本在零系数时将整数当浮点除法，已改用十进制。小捆测试的辅助状态早期把一对元组当作平坦数组，已按真实二元组取值并重跑。统计样本用于校验推导，不作为一般证明。
* [仙人掌预案](CACTUS-PREDICTIONS.md)先写分隔、错向点、高度数星和 496 任务的预言，再补写 498 任务预言。另把星的诊断从偶数叶扩展至奇数叶。496 任务小版的独立十进制复算最初用了 60 位，窄于其数值精度的泰勒上下界无法由它区分。改成 110 位后上下界与十位汇总都通过。正式比较只用有理数。

### 可选的来源复核

正式复验不需要这一节。相邻层运送由 NetworkX 3.6.1 的标准网络流在固定的层间表上取得。数值候选乘子由本机已有缓存的 CPython 3.12.13、SciPy 1.18.1 的单线程线性规划接口产生。安装与运行这些可选工具不属于证书核验要求。生成代码为 [dual.py](dual.py)、[scale_test.py](scale_test.py)、[scale_dual.py](scale_dual.py)、[robust_dual.py](robust_dual.py)，分别对应 `dual.py 2 1192`、`dual.py 4 1176`、`scale_dual.py` 和 `robust_dual.py`。生成会写本地同名证书，只在另取副本探索时使用。不同数值库版本可能返回不同的乘子。输入域始终是本文四组的明确数学对象。
