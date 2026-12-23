# 固定排列对的证据与复现

[数学结论、证明与反例](../../knowledge/route-stability.md) · [事前预测及后续追加范围](PROTOCOL.md) · [题面](https://codeforces.com/contest/2291/problem/A) · [文件指纹](MANIFEST.sha256)

## 一键核验

在仓库根目录使用 Python 3.10 及以上版本的标准库。首次留档环境为 Windows、CPython 3.14.0。核验依赖断言，请保留默认运行模式。

```powershell
python -B evidence/route-stability/replay.py
```

[replay.py](replay.py) 先查 SHA-256，把自有 Python 文件和 H6 的输入、排列复制到本目录下新建的临时目录，依次生成结果、独立核验、逐文件复比，最后再查原件 SHA。JSON 要求逐字节一致，压缩件比较解压后的内容以避开不同 Python 版本的 gzip 头部差异。无联网、编译、计时对战或路由程序。只核验固定输入和给定排列，控制组和实验组逐对使用相同费用半径、图及原题判分。

## 输入和文件

| 来源 | 生成与计算 | 原始结果及独立检查 |
|---|---|---|
| 小规模、500 点构造 | [casebook.py](casebook.py) 和 [profiles.py](profiles.py) | [输入目录](fixtures)、[排列和活动字段](fixtures.json)、[每个最坏角](fixed.json) |
| H6 留存图 | [原始目录](../controlled-reconnection/landing-mechanisms/helm/evidence)、[profiles.py](profiles.py)、[radii.py](radii.py) | [字段、排列、基准原分、对照和临界截面](history.json)、[合法费用半径、见证、联合阈值](radii.json) |
| 独立历史和构造核验 | [audit.py](audit.py) 单独解析原始字节，不导入上述生成或计分文件 | [核验计数](audit.json) |
| 全相对顺序小例 | [small.py](small.py)，随机部分固定种子 8410971 | [格点、角点及掩码计数](small.json) |
| 同图五段构造 | [spectrum.py](spectrum.py)、[输入](fixtures/spectrum500.in.gz)、[排列](fixtures/spectrum500.words.gz) | [明文 SHA](spectrum.json)、[独立重评](spectrum_check.py)、[边界对原分](spectrum-audit.json) |
| 交换已有参数 | [四角输入、构造和独立复核](exchange/README.md) | [逐规模结果与关键规模输入 SHA](exchange/exchange-audit.json) |

五段排列解压后每两行依次是同图的 A 和 B，按 M 从 12 到 6721 递增。核验器只读给定排列并直接计算任务位移、独占边集合、跨越数、合法性、费用和原分，不读五段的拆分代码。其余构造均按 [fixtures.json](fixtures.json) 中的名字取对应的 `.in.gz`。

## 历史复核口径

纳入完整的 H6 helm/evidence 目录下所有 `case.in.gz` 及同层 `*.out`。原输入字节的解压 SHA 是 [history.json](history.json) 和 [radii.json](radii.json) 的共同主键，输出原件 SHA 在 `files`。历史原件的部分矩阵对角元非零，复核用副本只将非零对角元改成单个 ASCII 数字 0，保留其他字节。规范化 SHA 存在 `normalized_sha256`，两矩阵修改数存在 `corrected_diagonals`。合法的任务全排列不会读取这些对角元。每图至少有一个合法见证，逐条序约束均得到满足也独立证明该图无环。各图内按排列而非文件名去重，选择按文件名排序后的第一个标签，超预算的输出仍记入清单。

- `same`、`split`、`S`、`R` 分别为同图质量风险、放松成两张图、仅收益、仅风险。每项 `strict` 表示最小严格翻转格，`null` 表示取尽允许范围仍不能。每项临界检查包含前一格和翻转格，或全范围末格。分数按题面记录十位小数，胜负按舍入前的数学值判定。
- 费用坐标均按任务编号 1 至 n 排列。`directions` 第一行是产出，第二行是输入价，正负对应截断后的上下端，0 对应原值。`ceiling` 是整盒全高点的两条费用，`C` 是最大差角的两条费用。`box_safe` 与 `witness_safe` 分开记录。
- `linear_radius` 为一阶预测，`algebraic` 暂不管预算，`strict` 只承认双方都合法的见证。遇到最大角超预算，`witness` 给出绝对坐标的合法整点。若预算真的推迟了临界点，`budget_certificate` 给出前一格的上界。搜索剩余角点的一侧超过 12 个自由坐标时主计算返回未证，归档检查会停止，不把未证计为安全。
- `joint.strict` 使用五类字段在各自单位内的同一个格数。`reuse_fee` 为真时复用本行已保存的费用证书。独立复核用该格对应的费用和质量、风险原始端点再打分。

判分主程序按后缀累计输入价，用有理数夹住对数比。独立复核按题面前缀累计输入长度，并用 75 位十进制指数重评。小规模对所有活跃的一侧角点逐一求另一侧线性极值，另有 2 至 5 点的相对顺序和正负号全遍历。保留 Q/S/R 原预测被否定的结果，历史见证不作独立抽样或线上训练集。

[对四组等长互换的独立复核](braid-review/README.md)另有自己的核验范围与清单，未并入本页的复现脚本。
