# 已给排列的真分次序与统一价格

**结论限于给定排列。** 同图内保留全部严格原分次序，22 张自造图有 19 张可用一个正系数同时给费用比和风险折扣定价。另有 1 张分开定价可行。最后 2 张即使允许任意有符号的两个价格，也无法保留完整次序。后两张若只要求原先指定的同种子配对保序，一个正系数就够。所用排列都已存在，未执行求解器、盲发现或比赛实交。

## 数据与校验

**原始 22 张图的矩阵对角都含非零值。** [probes 图表](probes-graphs.tsv)和 [dev 图表](dev-graphs.tsv) 分列原图 SHA、仅把非零对角元改成 0 的副本 SHA 和改动数。前组改收益 4,339 格、风险 4,031 格，后组改 5,135 格和 5,183 格。没有其他字节变化。任一全排列的相邻任务互异，故改动不影响合法性或原分。历史程序若读取对角，重新运行时轨迹是否相同未知。

[格式检查](native_input.py) 按自存题面 `build/cf2291/r17/work/A/problem.txt` 的字段要求核对首行、任务、矩阵、边和窗口。该份题面 SHA256 为 `b1a088d4b71c320f97e36702f69f480f0330c2ba10a3608746098eb57fe8d214`。整数逐项查界，实数非负且至多三位小数，DAG 无重边。每图首个已给排列见证无环、位置窗及预算可行。检查全部 587 条记录的输出词法和排列，按后缀单价和重计整数费用，逐边查先后、相邻收益与风险，再在修正副本上用[另一评分器](../structural-discovery/scripts/judge.py)按累计长度重计。全部合法，整数指标逐项相同，60 位十进制评分与另一实现的双精度评分最大绝对差约 7.11×10⁻¹⁵。dev 的存档原分到小数点后 24 位也全部吻合。

* **probes** 按[原生成器](../structural-discovery/scripts/reference_generator.py)和[输入指纹](../structural-discovery/trailbank/raw/prefix_manifest.json)还原 H10 前 10 张图。自有 `CF2291A-probes.zip` 的 SHA256 为 `7dd2ec4c835e5c070c5fb05f654ebcb18672a2f6509fdf2e5f5347698bd87f6b`。只读 [20 个清单成员](../structural-discovery/raw/archive_manifest.tsv) `recdata/{0..9}.{log,out}`。按 REC 原序，文件末尾另附的不同输出也计入。共有 [155 条排列](probes-routes.tsv)和 [145 对相邻刷新](probes-pairs.tsv)，每对均严格提升。该组有主动选择刷新造成的偏差。旧 H10 三项拆账见[原分账](../global-models/whiteboard-lab/theory/observed-score-ledger.md)。
* **dev** 由[1900 分卷](../validation/recovery-kit/TRANSPORT-1900.sha256)按哈希取出开发集生成器和种子清单，完全复现 6 族各 2 张图。按[恢复计划](../validation/closed-loop-panel/fixed-recovery/plan.json)读取[原档](../validation/closed-loop-panel/raw-evidence-1700-index.md)第 2 包。旧 gzip 无尾部，只认完整的 232 行，补录 200 个缺格，3 个交叠格逐词及评分记录一致且只计一次。[432 条终点](dev-routes.tsv)每图去重后合计 317 个。按[原协议](../validation/closed-loop-panel/receipts/sync1700-20261219/frozen-meta/FIXED-PROTOCOL.md)，臂 1 付费后丢弃普通提案，臂 4 强制接第三处，臂 6 留旧根且随机游标提前 64 步。每格 15M 次原生提案，历史父本免费，三臂生成成本未必相同。它们是同图复播，不能按 432 张图解释。

## 固定配对

[检验顺序和可推翻的预测](PLAN.md)保留原先失败的阈值。记 H=Q+G 为千分单位的总质量，C 为整数费用，R 为千分单位的相邻风险和，T=C/B+R/500000。每对的对数原分差等于下列三项之和

\[
x=\left(\log(H_b/H_a),\ (C_a-C_b)/B,\ (R_a-R_b)/500000\right).
\]

表中第一个抵消数统计 \(\sum |x_i|\ge10|\sum x_i|\)。第二个抵消数按翻转的每个任务对 \(u\prec_a v,\ v\prec_b u\) 记账 \(O_vp_u-O_up_v\)，其和精确等于 \(C_b-C_a\)。只计逐笔绝对值之和为正且达到净费差绝对值 10 倍的情形。两列都以非平局为分母。

| 组 | 右胜 / 平 / 右负 | 三项抵消 | 逐笔费用抵消 | 逐对允许价格上下 5% 时可翻转 |
| --- | --- | --- | --- | --- |
| probes | 145 / 0 / 0 | 93/145 | 37/145 | 41/145 |
| [dev 1→4](dev-pairs.tsv) | 68 / 21 / 55 | 75/123 | 60/123 | 33/123 |
| dev 1→6 | 70 / 11 / 63 | 76/133 | 65/133 | 38/133 |

三项抵消过四分之一的预测成立，逐笔费用抵消过半的预测失败。dev 从臂 1 到臂 4、6 的原分均差分别为 +0.001584、+0.002328。这是给定终点汇总，未证明强制接缝带来净收益。

固定质量项，只将后两项分别乘 \(1\pm0.05\)。同一对排序可翻转当且仅当 \(|\sum x_i|<0.05(|x_2|+|x_3|)\)，因为两个区间内极值都在角点。三组逐对均超过 1/10。若全组共用同一价格，[probes](probes-corners.tsv) 与 [dev](dev-corners.tsv) 的四个角点列按费用、风险顺序计数，单一角点最多分别翻转 20、21、18 对。不能把逐对换价格的并集当成同一组价格的效果。

## 严格次序与反例

把每图不同的已给排列按原分从低到高列出。[证书核验](price_check.py)对每对相邻者用有理数界验证严格增分。取 \(z=|H_b-H_a|/(H_b+H_a)\)，展开 \(2\operatorname{atanh}(z)\) 到 15 次，余项介于 0 和 \(2z^{17}/(17(1-z^2))\) 之间，再按质量差恢复符号。该界来自逐项把剩余分母换成 17。界不足就报错。这里所有严格序及角点都已分清。

在线性式 \(H-kT\) 下保留一对严格升序就要求 \(\Delta H>k\Delta T\)。每对给出一个严格上界、严格下界或与 k 无关的恒真判断。取交集并要求 \(k>0\) 即得 [probes](probes-prices.tsv) 与 [dev](dev-prices.tsv) 的精确开区间。只检查相邻升序足够，因为严格大小具有传递性。区间下界不小于上界时，达到两界的两行比较直接证伪。区间是逐图计算的。

| 取哪些比较 | 存在共同正 k | 取该图首条 H 作 k |
| --- | --- | --- |
| probes 全次序 | 10/10 | 10/10 |
| dev 同种子 1→4 和 1→6 的非平局 | 12/12 | 11/12 |
| dev 全次序 | 9/12 | 5/12 |

dev 的首条按种子数值最小且臂为 1 定义。全次序包括跨种子比较。两组全次序分别涵盖 1,741、4,305 个不同排列对。只复核这些已给对象允许事后定价，未检验能否预先预测未知排列的次序。

### 分开给费用与风险定价

三张图全次序的 k 区间为空。改用 \(H-\beta C/B-\gamma R/500000\)，质量系数固定为正并归一化为 1。`dev-window-pins-02` 取 \(\beta=46375000,\ \gamma=92703625/2\) 可保留全次序。两张 `dev-risk-coupled` 在任意实数 \(\beta,\gamma\) 下均失败。

[整数证书](dev-certificates.json)列出每张失败图的三次严格增分和三个正整数权重。逐行加权求和后 \((\Delta H,\Delta C,\Delta R)\) 分别为 \((-831295877297376,0,0)\) 和 \((-1689326787611838,0,0)\)。若价格能使三次线性分差都为正，加权和应为正，矛盾。

最小性仅对这两张图的给定去重集合、允许价格取任意实数而言。两张图全部 5,984 和 4,960 个三元组的 \((C,R)\) 投影均不共线。任意三词可选择价格让两次线性分差都等于 1。对四词按原分递增排好，记三次投影差为 \(u,v,w\)，三次质量差为向量 \(h\)。取

\[
d=(\det(v,w),\det(w,u),\det(u,v)).
\]

三次线性分差向量 y 能取到整个平面 \(d\cdot y=d\cdot h\)，因为两列投影差线性无关，且均与 d 正交。若 d 有正有负，通过分别增大两个对应的正坐标可取到任意内积。若同号，统一翻到非负后，存在全正 y 当且仅当 \(d\cdot h>0\)。在 `-01` 的 46,376 个四元组中均可保序，而五词证书矛盾，故最少五词。`-02` 的 35,960 个四元组中恰一个失败，故最少四词。这里的最小词数不表示任务数最小。

## 复核与读取

在仓库根目录运行，Python 标准库即可。开发组不需要外部附件。刷新组需原自有 ZIP，可用 `--archive` 指定，或设 `CF2291A_PROBES`。首次运行只向已忽略的 `build/given-routes/` 写入可再生输入缓存。脚本默认对照本目录记录，`--record` 用于初次写出。最后一条使用已存账表即可独立核对价格证书。

```powershell
python -B evidence/given-routes/audit.py dev
python -B evidence/given-routes/audit.py probes --archive E:/Download/CF2291A-probes.zip
python -B evidence/given-routes/price_check.py
```

```python
import sys
sys.path.insert(0, "evidence/given-routes")
from given_routes import panels

for case in panels("dev", native=True):
    for seed, a, b in case.pairs():
        old, new = case.graph.judge(a), case.graph.judge(b)
        print(case.name, seed, old.C, new.C, new.score - old.score)
```

`native=True` 读取零对角副本。缺省保留历史输入字节，`case.native()` 返回副本及两个改动数。图上任务、位置和矩阵坐标从 1 开始，`O,p,q,quality,windows` 按任务索引，`G[u][v]` 和 `R[u][v]` 为千分单位。`case.routes` 的键为从 0 开始的记录号字符串或 `seed:arm`。`pairs()` 对 probes 给出从 1 起的刷新编号，对 dev 给出种子和臂 1、4 两个排列。`pairs(6)` 改取臂 1、6。词 SHA 统一用十进制编号、单个空格和末尾一个 LF。图 SHA 按原始字节或明确标出的零对角副本计算。
