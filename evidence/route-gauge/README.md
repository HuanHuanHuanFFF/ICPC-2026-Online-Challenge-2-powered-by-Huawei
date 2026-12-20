# 全排列读数的独立核验

数学判据与证明见[全排列读数能确定哪些输入](../../knowledge/route-gauge.md)。仅用[公开题面](https://codeforces.com/contest/2291/problem/A)和自造数据。每个实验在相同排列上与直接定义比较，不涉及求解器、隐藏数据、正式分数或限时性能。全部脚本单线程，仅用 Python 标准库。

从仓库根执行 `python -B evidence/route-gauge/verify.py`。本地用 Python 3.14。脚本在内存中逐项重放，与原始输出按文本比较，再按 [SHA256SUMS](SHA256SUMS) 核对原文件逐字节指纹。没有写回步骤。

| 预测和范围 | 检查 | 保留材料 |
| --- | --- | --- |
| [全排列秩、零质量、质量比网格](predictions.md)与[三标记形状](followup.md) | [check_spaces.py](check_spaces.py) 用整数消元，抽样种子为 2291 加任务数。对每个单标记，比较缩点方程、逐排列方程及二者并集的秩。单标记行空间相等可对任意标记集求和。另以图维数和三边同构类作交叉核验 | [spaces.txt](spaces.txt) |
| [相等、成比例、保序、合法性](followup.md) | [check_cases.py](check_cases.py) 对每个排列直接累计输入长度、费用、增益和风险，与平均费用及反对称部分分解比对。原分大小用有理数泰勒和及几何尾界判定。十位显示用 80 位十进制作诊断 | [cases.txt](cases.txt) 与 [inputs.jsonl](inputs.jsonl) |
| [最坏误差](stability-prediction.md) | [check_stability.py](check_stability.py) 在小规模枚举全部排列，另对每个题面规模核对参数和预算上界。大规模用距离与端点数的公式，未枚举大规模排列 | [stability.txt](stability.txt) |
| [实际费用实现](realization-prediction.md) | [check_realization.py](check_realization.py) 直接重算每个四任务标记集的秩，找出按包含极大的缺秩集，再与七组构造的重标号、反向闭包核对。各代表及反向均逐任务计费 | [realization.txt](realization.txt) |
| [合法观测域](legal-prediction.md)与[纯 DAG 补充](dag-prediction.md) | [check_legal.py](check_legal.py) 枚举所有自然标号闭偏序，按同构去重后对每类全部线性扩张消元，同时按三角形证书重构可见行，逐项检查隐藏基的邻边表达。还检查连续分块与全部缝插入的方程行空间 | [legal.txt](legal.txt) |
| [单位置窗](window-prediction.md) | [check_windows.py](check_windows.py) 各位置先独立生成原始费用符号、邻接指示列的行基，各窗再合并消元。七任务例按原始计费核对 | [windows.txt](windows.txt) |

输入 JSON 每行包含一对实例 `x,y`。字段 `Q,S,R` 是千分整数，`L` 是原始输入长度，`p,q` 是输入、输出单价。任务按数组顺序标号，先后约束为空，位置窗均为全长。复现实验内用零起始下标，主文公式用一起始下标。

`cases.txt` 的 `valid_y` 是第二个实例的合法排列数，第一个实例均全合法。`pos` 统计扩展分为正的排列，`dT` 统计两份输入惩罚不同的排列，`equal` 和 `rounded` 对所有排列分别比较数学扩展分和十位显示。`budget` 专门保留一条超支路径。只有数学原式、整数范围与有理数断言作为证明，十位记录没有调用线上判分程序。

第一次录入第四组的第七个有向向量时把末项 1 重复了一次，严格长度检查报错。按 12 条非对角边重新核对并删去重复项后重跑，未调整预测或测试边集。

## 受约束总体的证据口径

`legal.txt` 中 `natural` 是所有先后方向与标号一致的严格闭偏序个数。`classes`、`words` 是同构类数及每类选一个代表后的全部线性扩张总数。逐个代表枚举其所有线性扩张，按扩张中的位置重标号，便得到所有自然标号副本；检查这些副本不重且覆盖全部自然标号图。重标只排列邻边列，对先后符号列至多附加符号改变。总计 5230 个自然标号偏序，404 个代表，12759 条代表路径。

`witnesses` 为按三角形和高点构造的八条排列组数，每组都检查它们确属相应偏序并核对全部邻边和顺序系数。`hidden` 为候选隐藏基个数，检查每组恒等式及线性独立性。到五任务还逐基代入真实整数费用和风险。六任务对照止于函数空间。原先“四元反链已经解释全部”的猜想失败，`free4_misses` 统计每个规模上该猜想漏掉方向的自然标号图数，最小反例为四任务一条先后约束。

另有[独立实现](../window-rigidity/extended/gauge_check.py)及其[逐规模结果](../window-rigidity/extended/gauge_check.json)，对 2..5 任务所有自然标号偏序不按同构去重，直接检查 6388 个线性扩张。

全部插入的补充核对枚举旧任务数 1..3 的每个非空排列族；4、5 任务加固定首尾及种子 3291 加旧任务数的样本。单任务窗口覆盖任务数 2..7 的全部区间，八任务补充第 4、5 个单点和相邻双点区间。

关于仅相邻边的维数，按一般术语检索了 [Balas、Fischetti、Pulleyblank 的 PCATS 论文摘要](https://link.springer.com/article/10.1007/BF01585767)。摘要说明论文建立了这类多面体的维数，未据此断言正文的公式或假设。主文的归纳证明、与顺序读数的交集及各项可反驳预测均可独立核对。

## 自有历史端点

源数据和读取方式见[已有排列说明](../given-routes/README.md)。本组只读已恢复的 `build/given-routes/native/` 零对角副本、已给 dev 数据和自有 probes ZIP，完全沿用其输入哈希和路径哈希。若缺副本须先按该页的方法恢复。原图的非零对角无法通过题面格式，所用副本只改对角，不改变排列读数。输入表和读取脚本的固定指纹见 [panel-input-sha.tsv](panel-input-sha.tsv)。仓库根执行 `python -B evidence/route-gauge/verify.py --panel` 可在已有缓存上只读回放全部实验证据。缺省命令只重算前面七项并核验所有归档文件的 SHA。

| 预测 | 自足核对步骤 | 输出 |
| --- | --- | --- |
| [共同偏序与配对](panel-prediction.md) | [check_panel.py](check_panel.py) 检查 22 张图原始数字、587 个已给端点的哈希、两种费用算法、题面 DAG、窗和整数预算。按两个给定排列求闭偏序，逐对按固定规则给出证书，不增加搜索。原分比较采用有理数界 | [每对](panel.tsv)、[证书](certificates.tsv)、[摘要](panel.txt) |
| [保序](ordinal-prediction.md)与[联合误差](joint-prediction.md) | [check_ordinal.py](check_ordinal.py) 从承载端点和四个标号独立重建八词并核对指纹。重算真分及其秩，重复的端点另作去重验证 | [首轮](ordinal.tsv)、[首轮摘要](ordinal.txt)、[去重和同时取等](joint.tsv)、[摘要](joint.txt)、[超过端点分差的每个读数](local-witness.tsv) |
| [跨环境保序](shared-price-prediction.md) | [check_shared.py](check_shared.py) 逐图合并相同增删边的比较。同一方向的相同路径对只取一次。加入证书时只在每组内部取比较，未做任意两组间的全配对 | [逐图](shared.tsv)、[摘要](shared.txt)、[四词证书](opposites.tsv) |
| [作用范围](range-prediction.md) | [check_ranges.py](check_ranges.py) 独立恢复四组相反符号，核对改动位置、前后关系、每条变化边和最短距离。另直接计费 11928 条奇偶词，以有理数核对其余全排列的共同界 | [原始输出](ranges.txt) |

### 字段

- `case,k,arm` 沿用已有配对表。A 为旧端点，B 为新端点。相同种子的两个开发臂共享旧端点。位置、任务号从 1 起，`x,u,v,w` 是任务号。每对的 `gap` 是两端对数分差绝对值。`cover` 是共同偏序覆盖数，`q` 是逆序对数，`tri` 是 321 个数，`tri_edges` 数其去重后的逆序对。`low` 是参与三角的二度点数，`extra` 为新增秩。`four` 数参与四元反链的逆序对。`rows` 是高点三角对比条数，`zero_rows` 数它们在该整数费用核上恰为零的条数。
- 按 A 的先后给每条逆序对定向。原始费用系数 K 按通常系数内积投影到隐藏基的正交补，记为 V。`S2` 为 K 的平方和，`V2_36` 为 6V 的平方和。`old_minus_new` 为两端原始费用差，等于 K 的和。`visible6` 为 6V 的和。它们是实际输入的代数拆分，未把 V 当作另一份原生输入。
- `certificates.tsv` 固定 `mode` 为 lex 或 max，`host` 指用哪一端安排片段外部。`w_left` 决定 w 在三任务左侧或右侧，`start` 为四槽起点。四个插入缝依次为 0..3，各先排 u 再排 v，然后反向，合计八条。`path8_sha` 是八个路径 SHA 的小写十六进制串按此序直接拼接后的 SHA。`window,budget,tight` 分别检查八条是否全部满足原窗、整数预算或两端最小共同窗。原 DAG 与共同先后逐组核对。`legal` 同时要求原窗和预算。非法组的数值只作未截断代数读数。
- `contrast` 为八条费用按整数符号权加总。`fee_bound,log_bound` 是纯费用和完整对数分的误差下界，`fee_gt,log_gt` 表示是否超过同对强弱端点分差。`near` 要求最差距强端点不超过 0.01，`abs_near` 进一步核对绝对距离；两者在样本上相同。摘要按同一配对、同一证书规则的两个承载环境取“至少一个满足全部条件”。不能把不同环境的通过项拼接。
- `ordinal10` 的 unknown 保留初次未去重的判断。后续 `joint.tsv` 中 `distinct` 为去重词数，`rank` 为邻边加常数的秩。`order_exists` 解释全组去重后的保序性。`best_fee_order,best_log_order` 分别检验只拟合费用或拟合整个对数分时，钉住两端并取得最小最大误差能否同时保序。`local-witness.tsv` 编号 0..7 为证书，8、9 为两端。`H,C,R` 依次为千分位总质量、整数费用、千分位风险总和。
- `opposites.tsv` 的来源按 `k/arm/mode/host/编号` 定位。`exact_lo,exact_hi` 为真实对数分差的有理上下界。所有 log 比值通过有理数 atanh 展开到 23 次，余项上界为 $2z^{25}/(25(1-z^2))$，其中 $z=|a-b|/(a+b)$。若界不足以判断则检查失败，不凭浮点符号断言。

本组使用固定自造图，不是外部测试数据。所有证书只回答给定词族上的数值和序关系。某个分解在系数坐标上占比高，不能由此推出端点价格必需采用它、某条搜索路线上必遇到这些局部词，或已给出更强求解器。
