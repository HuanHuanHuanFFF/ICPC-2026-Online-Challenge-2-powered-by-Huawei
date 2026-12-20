# 两排列搬运量核验

[证明与解释](../../knowledge/prefix-transport.md)以[公开题面](https://codeforces.com/contest/2291/problem/A)为准。未检索外部论文，不声称文献优先权。

在仓库根目录使用 Python 3.10 以上版本和标准库，禁止关闭断言。

```powershell
python -B evidence/prefix-transport/verify.py
```

该入口先检查 [SHA256SUMS](SHA256SUMS)，再重算到临时目录并逐字节比较四份 JSON，保留原件。目录内单个实验脚本直接运行会写同名记录，建议只调用上面的复核入口。

## 预测与数据

| 核验对象 | 先验记录 | 源码和原始表 |
|---|---|---|
| 加权前缀、面积分解、三色、无四链和反例 | [初始](PREDICTIONS.md)、[第二轮](PREDICTIONS-2.md) | [check.py](check.py)、[small.json](small.json) |
| 固定 A 极值和最少断边 | [第三轮](PREDICTIONS-3.md)、[第四轮](PREDICTIONS-4.md) | [envelope.py](envelope.py)、[envelope.json](envelope.json) |
| 同时固定 A、K 的精确极值与错误简化 | [第五轮](PREDICTIONS-5.md) | [joint.py](joint.py)、[joint.json](joint.json) |
| H6 冻结的全部 7 份输入和每份同目录的全部输出 | [第二轮](PREDICTIONS-2.md) | [archive.py](archive.py)、[archive.json](archive.json) |

每轮会使用前一轮的发现修正预测。第五轮前已看过 $n\le7$ 的弱式小表，各轮都属于数学核验，不是独立留出抽样。

## 覆盖与复算

- 旧序重标为 1 到 n。$n\le7$ 共 5913 个相对排列按集合逐前缀复核。$n\le5$ 另有每项权重 1、2、3 的 31287 组整数展开，核对两个面积余项、压缩前后和直接计费。$n\le5$ 枚举全部 129444 组输出长度、输入价角点，$n=6$ 枚举 46080 组价格角点，和顺弧三色核对。
- 第二条独立途径直接从两个后缀价格和决定每个输出长度。$n\le7$ 全部 695482 组价格角点，不依赖逆序图着色。按 $A,b$ 和 $A,K$ 分别记录最大值。表中所有 maximum、R、best 均已除以 50000，costs 和 dC 保留实际整数。
- 显式取等构造按题面逐任务计费，统一设置在[证明首段](../../knowledge/prefix-transport.md)。$A$ 单独固定时核对 14752 个构造，覆盖 $n\le36$ 全部 A，后续 n 至 500 取分段边界及固定探针。$A,K$ 同时固定时核对 34436 个构造，覆盖 $n\le22$ 的全部可取二元组，另用随机种子 20261220 取 90 个较大规模及各自至多三个 K。带基准位移的引理枚举 $n\le8$ 全排列和全部基准量。首个漏项例单独限制在五五换半之后，1830 个词对、1873920 组价格角点全部核对。
- [H6 原始 ZIP](../controlled-reconnection/landing-mechanisms/REPLAY-PACK.zip)只读。archive.json 为解压后每个输入、每份输出记录 SHA-256。normalized_sha256 对两矩阵对角统一改为整数 0、其余 token 不变、单空格分隔、末尾一个 LF 的字节串取值。先检查每个字段范围，再按题面复算排列、先后、窗与硬预算，存在一个合法输出同时见证 DAG 无环。逐对按原计费差、直接逆序差与前缀净位移交叉复算。分数为本地浮点诊断，原始 Q/G/E 保留千分整数。未重新运行任何求解器或正式评测。

本目录不产生求解器提案，不涉及等时得分对照。数值基线是题面直接计费和固定对的全部角点，未拿合成极值替代真实终局改进。
