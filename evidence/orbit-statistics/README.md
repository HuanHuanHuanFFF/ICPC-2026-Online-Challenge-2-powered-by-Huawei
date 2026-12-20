# 相对环、局部接续与压缩短环的复现

数学结论、引用与适用边界在[主题文档](../../knowledge/orbit-statistics.md)。[最初预测](PREDICTIONS.md)、[位移分项](SHIFTS.md)、[跳段计数](EXTENSION.md)、[完整颜色词](COLOR-PLAN.md)、[局部计数](LOCAL-PLAN.md)分别说明当时已经知道哪些结果。全程只对给定双亲和定义明确的参照分布计数。

## 只读复核

以下命令从仓库根运行。Python 3.14 标准库，不使用关闭断言的选项。默认从压缩数据重算精确部分与小域穷举，检查全量模拟回执中的逐对奇长单点、试验规模、分量数、种子、合计均值与标准误。

    python -B evidence/orbit-statistics/replay.py

加上本机旧样本归档，重新读取 145 对原序和四组冻结记录，复核原序与压缩数据的一致性。[回放记录](replay.txt)来自此项。

    python -B evidence/orbit-statistics/replay.py --archive E:\Download\CF2291A-probes.zip

若需重新生成全部颜色参照随机样本，在有 g++ 的环境运行以下命令。它仅编译本目录的计数器到临时目录。单线程，约数十秒。默认回放保留最初模拟的样本和、平方和，不重复抽样。

    python -B evidence/orbit-statistics/replay.py --recount

所有 JSON 内的计数和分数字符串逐项精确比较，浮点允许相对差 2e-11 或绝对差 1e-10。[本主题文件](SHA256SUMS)及[上游输入](INPUTS.sha256)的 SHA-256 路径相对仓库根目录。外部 zip 和分组原记录的指纹在 orders.json 中。原图的矩阵对角范围与回执口径见[上游说明](../receipt-audit/circle-review/README.md)。

## 文件和计数对象

* [extract.py](extract.py) 只通过同仓[冻结记录读取函数](../receipt-audit/circle-review/pairs.py)访问给定记录，核对排列，独立构造相对环、两种中点及压缩圆序。[orders.json](orders.json) 中每个条目保留来源和目标排列指纹、压缩旧后继 p、相对环长 lengths、哨兵是否活动和实测压缩环长。按原标签最小值排列各环，依次编号各环连续的局部坐标，零基。前 145 行为 REC，此后按相同目标依次 H、P。
* [null.py](null.py) 对各形状独立做整数 Beta 求和。[flows.py](flows.py) 对每对重建转移计数、位移碰撞、哨兵及实际轴要求。[分项数据](flows.json) 的 profiles 依次为双端、全轴、锚定与给定轴的有理数，列顺序见 columns。tri 专指三元同轨，unit 专指长度大于 3 的两种跳段位移，other 为剩余同轨，cross 为跨轨二点。[unit.py](unit.py) 直接在 P 和 Q 中读出两步与一步是否相同，[按规模和图汇总](unit.json)。
* [audit.py](audit.py) 在全部小形状独立枚举带标签圆序，强制若干中点环并按返回置换计数，核对[旧条件模拟](../parent-circles/conditional.json)的有限部分和模拟精度。其[原始结果](audit.json)的 moments 为环长列表、乘了环长因子的实际下降阶乘矩、对应渐近主项。旧模拟没有在这里重跑随机流。
* [colors.py](colors.py) 与 [colors.cpp](colors.cpp) 在保持完整颜色词与双端单路的条件下重新计数。[颜色回执](colors.json) 的 runs 顺序与 orders.json 一致。每列 moments 为样本和与平方和。seed 为空表示全部穷举，trials 为全词尝试次数。其他行的 trials 是各交错分量的尝试次数之和，不能用作全局独立提案数。统计量按每个接受样本对所有反射轴解析平均。
* [local.py](local.py) 用颜色的相邻二元、三元频数独立计算[移除第二端条件的结果](local.json)。[verify.py](verify.py) 对不同小颜色词直接全贴标，并核对全部 439 对原序指纹、精确期望、实际短环数与上游交叉回执。[检查数据](verify.json) 包括逐对误差、奇长有序平移块的全轴频数。MAE、RMSE 分别是逐对平均绝对误差、均方根误差，没有把阶段当作独立随机样本来给历史差异做显著性推断。
