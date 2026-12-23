# 全价上界的独立核验，三个预设费险比与一个严格临界值

[原题](https://codeforces.com/contest/2291/problem/A)同图任意非空合法答卷集称为菜单，可以是全部合法排列。记 \(P\) 为本菜单最高原分。预设若干归一化费险比 \(\omega>0\)，每个比值观察整族
\[
 \frac{Q+G}{Q+100(n-1)}-\lambda(\omega C/B+R/500),\qquad\lambda>0.
\]
保留第一名及全部并列者，取其中最好原分 \(V\)。全体正比值对应所有独立严格正价。这里只比较单图未舍入原分。

**核验结论。** [原全价上界](../../chords/rigidity/upper.md)通过独立复核。无须预设赢家数目，无须用两端在三维中支配真冠军。按[独立的八顶点检验和整数证明](RAYS.md)，只观察
\[
 \boxed{\quad 3/8,\quad 1,\quad
 \omega_*=\frac{3408073460273}{1260285812500}
 =2.704206796958606562\ldots\quad}
\]
已足以保证同一精确上界。每个比值包括所有正整体价格，不能理解为三组具体权重。

**给定菜单的准确分界。** 在所有题面输入的任意非空合法菜单上取最大值，令第三个比值为 \(\omega_+\)，另两种仍为 \(3/8,1\)。

|允许比值|最大 \(P-V\) 的小数展开|给定菜单达界|
|---|---:|---|
|全部正比值|\(8.21392740925238021186335303223527826\ldots\)|[四份词](four.txt)|
|\(\omega_*\le\omega_+\le2.713\) 的三族|同上|同上|
|\(8/3\le\omega_+<\omega_*\) 的三族|\(8.21392740925277459313258349936043686\ldots\)|[三份词](three.txt)|

两个精确表达式见[上界第七节](RAYS.md)。临界值处三词同时并列第一。任取**两种预设比值**，都有[明示菜单反例](MENUS.md)使遗漏至少达到表中较大的数，所以恢复全价最大值所需的预设比值数恰为 **3**。这条必要性只在给定菜单口径下证明。表中上界都约束完整合法域。全价及表中第二行在完整域上的达界，还可由[原作者的整图下界](../../chords/rigidity/attain.md)和观察集单调性推出。自己的四词核验仅承担给定菜单的下界。

## 与初始预言的差异

- [攻错清单](PLAN.md)的三个疑点均已核查。直接对全部已观察赢家证明同一平面，再以正线性支持传给全体词。只在盒顶点判别参数类型，回到原始整数坐标逐项控制。末轮不用对数或移动预算，按最近的 10000 倍数重算中间词费用。另核得全价取等的前两个热任务物理位置只可能为 \((9,90),(7,177),(5,264)\)。
- [沿用旧三种比值的预言](RAYS-PLAN.md)为假。只用旧三种比值后，第一轮毫格检查一度多出两行，实际都是基础质量为负。补回该条件仍为 46 组，仍只剩原证的两组质量读数。真正分叉在最后一轮，一组额外费用使高端多 6、中间多 2，配出大约 \(3.94\cdot10^{-13}\) 的严格增量。增量只在预算恰等于高端费用时成立。
- [分叉后的三词预言](FORK-PLAN.md)和[最少比值数预言](COUNT-PLAN.md)通过。[明示输入与价格反例](MENUS.md)逐一列出所有断言的比较域。试算中使用浮点近似发现标量候选，正式不等式全用有理数或整数。

## 复核

在仓库根目录以 Python 3.14 单进程运行，保留断言。脚本不改写封存数据。目录内直接文件归[本清单](SHA256SUMS)，下层子目录独立管理。[上游初次指纹](UPSTREAM.before)中的旧输入后来保留为 initial.in.gz，正式四词核验使用[审结时指纹](UPSTREAM.after)中的 attain.in.gz，解压 SHA-256 为 a0b71b869b77e5ad712f6698cb825a0ba71688458189ffcabde095c43f7465e2。上游清单记录阅读时的版本。

~~~powershell
$dir = 'evidence/price-loss/inverse-check/universal'
foreach ($name in 'verify','integer','witness','minimal') {
    python -B "$dir/$name.py"
    if ($LASTEXITCODE -ne 0) { throw "$name failed" }
}
foreach ($row in Get-Content -LiteralPath "$dir/SHA256SUMS") {
    $digest,$file = $row -split '  ',2
    if ((Get-FileHash -LiteralPath $file -Algorithm SHA256).Hash -ne $digest) {
        throw "$file checksum mismatch"
    }
}
~~~

[解析和毫格](verify.json)、[整数费用](integer.json)、[三词和四词读回](witness.json)、[任意两种比值的三类反例](minimal.json)分别由同名脚本重放。指数使用[正项级数](../enclosure.py)向外舍入。原生输入另经[格式和合法性](../../../given-routes/native_input.py)、[后缀计费](../../../given-routes/given_routes.py)及脚本内前缀计费核对。没有开发求解器，未作提分、实交或等时有效性判断。
