# 复现完整颜色条件的计数与区间

从仓库根运行，Python 3.14 标准库，保留断言。所有命令只读。默认约数秒，核对输入与文件、主式、小域、符号参照、分组和逐对表。第二条还从旧压缩数据重算精确分项、有限区间与遮蔽检验，约一分钟。第三条重算全部整数余项表和未经合并的抽查，约两分钟。后二者可以在同一次运行加上两个参数。

    python -B evidence/orbit-statistics/limits/replay.py
    python -B evidence/orbit-statistics/limits/replay.py --deep
    python -B evidence/orbit-statistics/limits/replay.py --coefficients

[深回放输出](replay.txt)和[完整余项抽查](audit_table.json)分别保留。整数和有理数端点必须完全一致，展示用的浮点统计量容许 1e-12 的相对或绝对误差。[本目录指纹](SHA256SUMS)及[上游数据指纹](INPUTS.sha256)均相对仓库根。

## 输入与计分边界

[压缩双亲](../orders.json)给每对提供完整的旧压缩后继、相对环长、实际中点环长和两端词的 SHA。每个相对环占据一段连续标号，局部正向循环即已给相对置换。0 起始索引沿用原文件顺序，前 145 行为 REC，其后逐阶段各一条 H 和 P。原词与输入的核验见[上游复现](../README.md)和[冻结观察器](../../receipt-audit/circle-review/README.md)。有些原图的矩阵对角不为零。清零不影响原给定词账目或这里的排列计数。统计不要求重贴标签后的中间圆序满足任务窗、先后或硬预算。

这里的新增结论都在已知旧样本和既有模拟汇总之后提出。对照使用同一组固定对象，非盲测。未运行求解器，也未生成待提交的路线。模拟回执仅用于逐项对照，没有代入有理数包络或调整端点。

## 证据顺序

1. [最初预测](PLAN.md)与[至多两边界分解](pieces.json)。[pieces.py](pieces.py) 固定外部已知可行实现，独立压缩每个小割，保留原标号。小割独立性的三边界最小反例见[精确公式页](exact.md)。
2. [标记子式计划](MARKS-PLAN.md)、[多边界计划](CAPS-PLAN.md)。[markers.py](markers.py) 直接构造两张有向子式表，[response.py](response.py) 计算转置形式和标记间距。各色组的短环计数按 [ports.py](ports.py) 和 [contract.py](contract.py) 合成。最初未设限的结构预扫在多层五端口分支增长时中止，未把截断的分量当成精确。固定上限后才保留下列结果。
3. [首轮精确表](evaluate.json) 将每个待核分量限制为至多 350 个已缓存下游状态、每步至多 5 条出边、单色至多 71 点，精确 307 对。[追加表](atlas.json) 对色长至多 30 的窄分量按 [higher.py](higher.py) 的带符号子集和增加到 325 对，包括全部 P。按[扩大范围计划](REFINE-PLAN.md)，[第二次追加](extended.json) 将有限状态检查放宽至 6,000，另覆盖色长至多 71 的两色六出口项，精确 332 对。三张表依次覆盖同一行的完整字段。上限只是选择哪些分量完整核对的实验参数，不影响未展开分量的证明。
4. [有限包络计划](BOUNDS-PLAN.md)与[原始系数范围](table.jsonl)。[envelope.py](envelope.py) 和 [stencil.py](stencil.py) 分别处理剩余圈的整数界和等价幂次归并。原始直接取各项绝对值在长色时很宽，保留公共项消去和奇偶对称后才取得有效界。[table.py](table.py) 仅生成首轮未决的色长与固定点上限组合。后续扩大精确域只去掉部分未决项。
5. [邻色计划](HOST-PLAN.md)与[逐步收紧证明](finite.md)。[bounds.py](bounds.py) 先按单色算区间，[host.py](host.py) 保留一个邻色，最后 [joint.py](joint.py) 再核三端口和二色联合。最早的逐组上界与低边界结果均已留存，使用 [joint.json](joint.json) 的有理数作为最后结论。每行第三个数为候选记录数，不是概率。
6. [符号修正计划](PARITY-PLAN.md)、[极限与修正证明](asymptotic.md)、[符号计数](parity.json)。[parity.py](parity.py) 在 279 个小颜色圆序中直接检查 196,337 份同符号局部置换，44,217 份合格，含不允许双端的颜色词。外部原型的数值预测未被当作这里的证明。
7. [验证结果](verify.json)、[遮蔽结果](shadow.json)、[系数核验](audit_table.json)。[verify.py](verify.py) 穷举底置换与有限标记，先排除不满足任何指定事件的贴标，再直接计算物理圈数。25,935,016 是全部底置换与贴标笛卡尔积的大小，不是逐个执行的圈数检查次数。[shadow.py](shadow.py) 对全部可隐藏的精确行重新按局部界核验。[audit_table.py](audit_table.py) 重新生成整个表，用固定种子 20261220 另取标记位置，比较合并前后的整数响应和具体剩余形状。
8. [逐对读数](rows.tsv)及[分组结果](scope.json)。区间端点在 TSV 中向外取八位小数，exact=1 表示未舍入端点严格相等。panel 与 member 均取原记录字段，REC 需按 panel 判断。actual 为实际轴的短环数，dual 为只固定相对置换与两端单圈的均值。free_axes、pinned 分别为全部标签重贴、保留哨兵重贴的均值。prior_sample 是[此前的颜色参照结果](../colors.json)，其中一部分也是穷举。unresolved_lengths 列出没有完整展开的颜色大小。

绝对误差区间对给定预测 $v$ 和证明端点 $[l,h]$ 使用 $\max(0,l-v,v-h)$ 与 $\max(|l-v|,|h-v|)$，逐对求和。对 332 个完整通过率已知的记录，百分比误差以精确通过率作分母。相差超过两倍指两者之比大于 2 或小于 1/2。符号参照和渐近首项的有限表现不外推到未计数分量。
