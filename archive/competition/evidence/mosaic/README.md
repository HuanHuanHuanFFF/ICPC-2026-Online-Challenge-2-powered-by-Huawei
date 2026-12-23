# 独立块全翻见证与算术复核

数学结论和适用域统一见 [knowledge/mosaic.md](../../knowledge/mosaic.md)。本目录只重建给定的输入与变换，检查按题面计分的断言。无网络、无第三方库、无实交。命令从仓库根目录运行，使用 Python 3.14.0 单线程，保留断言。

```powershell
python -B evidence/mosaic/audit.py
python -B evidence/mosaic/bounds.py
python -B evidence/mosaic/native.py
python -B evidence/mosaic/longcheck.py
```

前两条先生成原生见证表与连续上界，第三条用两张表核对整数边界。第四条单独核对长块。输出分别为 [witnesses.json](witnesses.json)、[bounds.json](bounds.json)、[native.json](native.json) 和 [long.json](long.json)。输入为自造，依据[题面](https://codeforces.com/contest/2291/problem/A)和[给定四块条件](../validation/relay-verification-20261220/original-math/lead/FOUR-ONLY-GAIN.zh.md)。[事前预测](PREDICTIONS.md) 区分首次构造与得到部分结果后的追加验证。

## 从输入字节重放

文件名必须尚不存在。下列命令只写两个选定的题面输入，默认使用相邻可加布局，带 `--pinned` 时用隔开布局。

```powershell
python -B evidence/mosaic/fixtures.py extreme 167 "$env:TEMP\mosaic-167.in" --pinned
python -B evidence/mosaic/fixtures.py extreme 250 "$env:TEMP\mosaic-250.in"
Get-FileHash -Algorithm SHA256 -LiteralPath "$env:TEMP\mosaic-167.in","$env:TEMP\mosaic-250.in"
```

输入的 SHA-256 在对应 JSON 的 `sha256` 中，按 ASCII、LF、文件末一个换行计算。压缩表示由 [fixtures.py](fixtures.py) 完整给出，不需保存密集的零矩阵。各位置窗即给定块，基角为自然序，翻转将相应块逆序。

| 参数 | 适用 k | 检查内容 |
|---|---|---|
| scale | 2 至 167 或 250 | 所有费用等于预算，全翻质量略增 |
| zero | 同上 | 全翻质量不变、末块费用降低 |
| seven | 7 | 恒费零质量和、各块两任务，分别 22 或 19 项 |
| long | 2 至 136 或 186 | 恒费零质量和、允许长块 |
| margin | 167 或 250 对应布局 | 与最强真子集相差超过一个十位记录单位 |
| extreme | 同上 | 未舍入实数原分的最大差 |
| nearest、floor | 同上 | 最近舍入、截断下各自独立的达界例 |

[audit.py](audit.py) 和 [longcheck.py](longcheck.py) 会先检查整族的稀疏矩阵和窗口，再对 18 加 8 个代表参数组按题面字节流独立读回，复算边、前缀费用、窗口与预算。最近舍入 250 阶与原分 250 阶共用一份输入。评分检查按同型块计数，每类直接重算一份排列，同时核对每处跨界的加性或方向无关性。各类二项式重数合计覆盖全部指定角，未展开指数大小的列表。角外排列仅长块会有，另由丢失共同收益的逐边界证明处理。

## 复核边界与试算失败

* 见证的指数使用 25、24 阶 Taylor 有理上下界，连续上界和离散取整用更窄的有理界。十位记录按精确实数再作给定舍入，未声称线上浮点实现逐位相同。
* 250 阶试算时，若取 `X=356282` 毫、每正块收益 535 毫、增风险 749 毫，单翻的对数增益约为正 0.00000249，故不满足严格独赢。调近全翻与少一正块的分差不能替代单翻检查。
* 167 阶 extreme 的原分最强真子集在最近舍入后与基角相同。这保留在原始核验表中。nearest 改用另一组输出量和预算，并把首项输入价设为 7。两份源输入与两种比较各自列明。
* long 的初版用固定基角质量 200，满阶的单翻在未舍入时严格输，但差值未必有一个十位单位。现对收益与基础质量同比放大，风险不动。另在相邻 158 阶碰到风险恰为 111000 毫，若把最后满额边也固定配 400 毫额外收益，会漏掉 31 毫。最后一条现按全部剩余收益配对。
* [SHA256SUMS](SHA256SUMS) 覆盖正文、脚本、预测与结果。实际比较对象是基角、所有严格受限真子集和全翻，在相同预算下核对原分。这里没有未知输入上的盲发现、求解器提分或线上分数主张。
