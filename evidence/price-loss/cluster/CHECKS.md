# 复算范围和证据

## 输入

档案筛选由[上游说明](../records/SCOPE.md)限定。以下复算只读 130 张已给菜单的记录。主数据是 [bills.json.gz](../records/bills.json.gz)，共有 18,187 个不同排列、27,188 条记录。完整词另存八表见 [words.json.gz](../records/words.json.gz)。不调用求解器，不取隐藏图，不生成新排列，不把没有时钟的记录当成运行历史。部分老记录只有路径标签，不能用来断言算法身份或独立性。

### 有向相邻弧

原始完整弧归属表在上游改为只保留少量敏感弧。为保留原统计口径，另由 [edge_signature.py](edge_signature.py) 调用[上游只读恢复入口](../records/sample.py)，从原始自造存档重新核对所有词的排列、窗、依赖、费用、增益和分数。重建的 bills 文件解压后逐字节相同。将每张表的任务内部相邻弧按使用该弧的词集合分组，重新核对 240,243 个归属类和各图 [edge_sha](../records/patches.json.gz)。完整归属表重建后的压缩 SHA-256 与原版均为

~~~text
64077f3d9270c7178117c3c7402b9d7c8b704cfe5e70cf696c834a04633e54b8
~~~

[nearby.json.gz](nearby.json.gz) 只存必需的 82,123 对精确距离和每表完整距离阵的指纹。按指纹升序给行从零编号。存储范围为相距至多两条弧或 10% 的所有词对、5% 分量内部全部词对，以及每个词的所有最近邻并列。其余距离在程序里用超出可行范围的哨值表示，不参与数量运算。八张另有完整词的表还从词重新生成全部距离和分量。原 130 表所有既有统计在换用稀疏距离后逐表相同。

本地复核环境为 CPython 3.14.0，zlib-ng 1.3.1，仅标准库。若保留了相同原始开发目录、输出、存档和探针包，可选运行完整恢复命令。该命令会复核原归属表压缩字节，需相同压缩实现。日常复算只依赖仓库内冻结文件。

~~~text
python -B evidence/price-loss/cluster/edge_signature.py 'E:\Download\CF2291A-probes.zip'
~~~

### 真分和线性比较

令 $N$ 为任务数。按毫单位读入质量 $H=Q+G$ 与风险 $R_m$，置 $b=500000B$、$d=500000C+B R_m$。线性次序只比较整数 $bH-pd$。真分为

$$
 \frac{100H}{Q+100000(N-1)}\exp(-d/b).
$$

[menu.py](menu.py) 在 $0\le d/b\le2$ 上先用 $d/(16b)$ 的 28、29 阶交错展开夹住指数，再以 $10^{-45}$ 精度向外取整并平方四次。最终分数区间宽至多 $10^{-32}$。不同 $(H,d)$ 的区间均严格分离。同读数时按词指纹降序。单次损失用两端各自的下界之差，误差至多 $10^{-32}$。取均值后此绝对界仍有效。[65 位十进制核对](verify.json)逐一落在区间内。证书中的整数点损以 $10^{-32}$ 为单位，点损峰另作符号余量检查。

## 复算步骤

从仓库根运行，不启用 Python 的断言移除选项。默认核对 [SHA256SUMS](SHA256SUMS)、[上游输入](INPUTS.sha256)和缩小表直接穷举。加上深度参数会逐项重算下表数据，比较解压后的对象。两条命令都不改档案。

~~~text
python -B evidence/price-loss/cluster/replay.py
python -B evidence/price-loss/cluster/replay.py --deep
~~~

| 范围 | 复算源码与结果 | 独立对照或检查 |
|---|---|---|
| 130 表互斥分块 | [basis.py](basis.py)、[basis.json](basis.json) | 160,030 个不同错判身份组合。逐表核对[上游子表计数与损失区间](../subtables.json)，至多 12 行的完整表另穷举 |
| 第三个在场者、斜率和留存峰 | [shape.py](shape.py)、[shape.json](shape.json) | 全部大小的整数恒等式、有限差分和变号次数 |
| 真名次与归因 | [ranks.py](ranks.py)、[ranks.json](ranks.json)、[profiles.py](profiles.py)、[逐表](profiles.json.gz)、[汇总](profile-summary.json) | 逐分块指纹和各大小边际相同 |
| 低罚和定价两类删除 | [pivots.py](pivots.py)、[逐表](pivots.json.gz)、[汇总](pivot-summary.json) | 与[独立链图法](../chains.json)中的失手、纯二元及两侧新增计数相同 |
| 两侧替代者 | [alternates.py](alternates.py)、[逐表](alternates.json.gz)、[汇总](alternates.json) | 单人情形与各删除项相同 |
| 分量、来源与原重数 | [controls.py](controls.py)、[逐表](controls.json.gz)、[汇总](control-summary.json) | [直接穷举](verify.py)以正系数多项式和枚举分量选择复核 |
| 连续见证和反例 | [consecutive.py](consecutive.py)、[逐表](consecutive.json.gz)、[汇总](consecutive.json) | 18,187 个后缀和缩小表中逐次删头部的直接比较 |
| 匹配分布和总变差 | [matched.py](matched.py)、[逐表](matched.json.gz)、[汇总](matched.json) | 127 张至少两行的缩小表，10,722 个子表中 370 个失手，直接算条件分布 |
| 固定冠军所在分量 | [representatives.py](representatives.py)、[逐表](representatives.json.gz)、[汇总](representatives.json) | 55,220 次可行的缩小表代表选择，含不同规则下的重复检查 |
| 权重敏感性 | [weights.py](weights.py)、[weights.json](weights.json) | 直接按表、补齐到同次数的汇总两路相符 |
| 混合峰 | [mixture.py](mixture.py)、[mixture.json](mixture.json) | [另一变量的多项式核对](check_mixture.py)、[结果](check-mixture.json) |

缩小表每张最多九行，优先纳入最强失手冠军的完整后缀见证，再取最近邻、高重数行、原头尾和按指纹补足的行。130 张缩小表的所有 44,024 个非空子表直接求真分和线性次序，其中 1,131 个失手。用于核验身份、第三个命中、两侧删除、各类替代和重复选择。这个有意保留反例的抽取方式不估计原菜单错率。

## 可证伪预测

最初已看过上游六个边际点，属于解释性复核。追加问题均保留发问时所知道的结果。

* [首轮](PLAN.md)、[来源与代表](CONTROLS.md)、[原重数](REPETITIONS.md)、[真排名](RANK-PLAN.md)。
* [删除](PIVOTS.md)、[可替代性](ALTERNATES.md)、[连续极小见证](CONSECUTIVE.md)、[相邻单项的边界](PAIR-SPAN.md)。
* [条件匹配](MATCHED.md)、[统一误差](COUPLING.md)、[冠军同簇](HEAD-PLAN.md)。
* [整数双峰](PEAKS.md)、[表权](WEIGHTS.md)、[两组混合](MIXTURE-PLAN.md)、[四组混合](FOUR-GROUP-PLAN.md)。

两张整数双峰表都保留双峰的预言只中一张。细分四组后任意配重仍单峰的预言被具体有理权重推翻。部分来源的中段错率下降，点损和错率的主导菜单也不一致。结论不外推到真实在场顺序、同时间得分或隐藏测试。
