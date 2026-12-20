# 给定开关的峰数核验

[主定理与证明](../../knowledge/peak-count.md) · [预测](PLAN.md)

从仓库根目录运行 `python -B evidence/peak-count/realize.py`。仅使用 Python 标准库和仓内 given-routes 的原生格式读取、完整计费。程序写回本目录四个输入例和 peak.json。小图中每个掩码都按实际有向边取值。(k=2…6) 对每种强制图、每种不同的等号峰集读一张图，7、8 各图只读普通匹配代表。500 任务两图仅抽查明确列出的 376 次输入词，峰数由全角证明给出，使用真分和十位读数两种口径。

[三自由位独立全检查](odd-check/README.md)含 OR 矛盾、四任务块与五连片的非匹配反例。零星的四维现象继承云端封存稿，未重复计为新发现。近极稳定另见[方向与集合的分离](stability/README.md)，硬预算截断的混合序与取等见[两部切片](budget-check/slice-proof.md)。各子目录分别封存。

输入例文件名的 k 为开关数、edges 为两位混合差非零的边数。两个压缩大图在 [peak.json](peak.json) 中采用解压后原始 SHA；本目录清单对实际压缩件再核一次。
