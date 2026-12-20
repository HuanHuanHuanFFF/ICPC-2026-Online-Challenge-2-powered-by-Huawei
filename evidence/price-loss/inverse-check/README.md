# 正价遗漏的逆推，风险格和费险比例都能定数

复核 [INVERSE.md](../INVERSE.md) 的三维分离、非负余量恒等式、离散风险、费用归一化与增益取整，未发现推导错误。[独立有理复算](planes.json)重获原稿的全部数值门槛。原来的 98 个风险格是有效上限。直接把实际风险放进两个倾斜平面，可以再去掉一个。

比较域为同一[题面输入](https://codeforces.com/contest/2291/problem/A)中的任意非空给定合法菜单，可以直接取全部合法排列。记 \(P\) 为最高原分，\(V\) 为所有正线性价赢家中最好的原分，并列者全部保留。以下必要条件也适用于任意一份原分超过 \(V+8.213927\) 的非冠军词。

## 结论

若 \(P-V>8.213927\)，真冠军的读数满足

\[
\begin{aligned}
&n=500,\qquad 171.419\le R\le171.515,\\
&1.86065735\cdot10^{-6}< C/B-R/499 <1.99029721\cdot10^{-6},\\
&-0.001505775<G-\widehat G<0.001319030 .
\end{aligned}
\]

这里 \(Q\) 是全部任务的基础质量总和，\(U=Q+49900\)，\(r=R/499\)，\(\rho=10120013/3408509470013\)，\(\widehat G=U[r+(1-r)\exp(-1.998+\rho)]-Q\)。按[双质量格排除](PLANES.md)还有

\[
\boxed{P-V<8.21392740942.}
\]

上界也约束完整合法域。给定菜单口径下，已知例达到 [8.213927408815950811…](risk-results.tsv)。完整域的成立下界另见[无锚尾段](../TAIL.md)，不能把任意子菜单的实测直接当作完整域的可达值。

|毫风险 \(1000R\)|种数|给定 \(Q,R\) 时可能增益的千分格数上限|
|---|---:|---:|
|171419–171427 或 171506–171515|19|1|
|171428–171440 或 171493–171505|26|2|
|171441–171492|52|3|

[逐格精确余量表](windows.tsv)还给出每一格各自可用的更窄费用、增益区间。fee_low、fee_high 是 \(C/B-r\) 的两端，gain_low、gain_high 是 \(G-\widehat G\) 的两端。采用 \(U<57729\) 外包，给定 \(Q\) 后可进一步乘 \(U/57729\) 缩小增益区间。

**两个数字都有反向证据。** [明确菜单](MENUS.md)逐项实现了 97 个风险值。另有同一张图、相同四份背景词，在 \(Q=7787.129,\ R=171.467\) 下分别达到 \(G=17170.084,17170.085,17170.086\)。这些例子证明给定子菜单的统一格数不能再减，未证明原图所有合法词上也逐格可达。

**两族和三族。** 对每个预先指定的 \(\omega>0\)，保留全部 \(h-\lambda(\omega C/B+R/500)\) 的赢家，其中 \(h=(Q+G)/U,\lambda>0\)。仅要求风险格数时，0.99 与 1.01 已够，任意单族都可能失败。另要费用率界或三格增益上限时，1、3/8、8/3 这三族都够，任取两族均可能失败。见[充分性与最少数量](PENCILS.md)。这里每个比例都观察所有正的整体价格，不能理解成只问两个或三个具体权重向量。

## 阅读顺序与证据

- [PLANES.md](PLANES.md) 给出从赢家传递到所有词的两平面、风险位置和逐风险损失预算、低端和冠军两重质量取整。[planes.py](planes.py) 同时独立核验原稿的数值界。[double_ticks.py](double_ticks.py) 与 [4767 个算术组合的压缩证据](double_ticks.json) 排除更高遗漏。
- [MENUS.md](MENUS.md) 给出收益三格、风险 97 格的全部构造与量词。[three_ticks.py](three_ticks.py) 读回同图三菜单。[risk_menus.py](risk_menus.py) 使用 [97 行固定标量参数](risks.tsv)，逐图在内存重建 500 个任务、两块完整矩阵和明示的三份排列。未规定其他输入。
- [PENCILS.md](PENCILS.md) 证明最少比值数。[two_rays.py](two_rays.py) 检查不使用普通比值时的封顶余差。[pencils.py](pencils.py) 直接核对 [9 份显式输入与任务词](pencil-inputs/)，每个半轴的线性差、原分和费用读数见 [pencils.json](pencils.json)。
- [enclosure.py](enclosure.py) 使用正项指数级数至 45 项，再以第 46 项除 \(1-|x|/47\) 控制余项。负指数取倒数，分数形式向外取整至 \(10^{-50}\)。均值、阈值和插值权重用整数或有理数核算。输入先用[题面格式检查](../../given-routes/native_input.py)，再按[后缀计费](../../given-routes/given_routes.py)读实际任务词。97 格和三格另核逐位 token 原式。没有对不可见的其他排列作收敛或分数推断。
- [samples.py](samples.py) 另用[已有逐位计分器](../../structural-discovery/scripts/judge.py)读回单独留存的全部 12 个压缩输入、43 份实词。以 75 位十进制核对证书数值，另从真实整数重新计算三个菜单凸组合和九个比值例的方向差。
- 预言记录分为[首轮推算](PLAN.md)、[三格](MENU-PLAN.md)、[风险](RISK-PLAN.md)、[价比](PENCILS-PLAN.md)和[质量取整](GRID-PLAN.md)。主稿内容和部分手算参数事先已知。标量试算只用于形成有限见证，结论依靠演绎证明和明示读数，无通用求解器、等时提分或实交结论。

## 回放

在仓库根目录执行。Python 3.14 标准库，单进程。保留断言。全部脚本逐字节或按解压原文对比冻结证书，不改写证据。独立回读时在本目录创建临时子目录，退出时自动清理。

~~~powershell
$dir = 'evidence/price-loss/inverse-check'
foreach ($file in 'planes','double_ticks','two_rays','three_ticks','risk_menus','pencils','samples') {
    python -B "$dir/$file.py"
    if ($LASTEXITCODE -ne 0) { throw "$file failed" }
}
foreach ($line in Get-Content -LiteralPath "$dir/SHA256SUMS") {
    $digest,$file = $line -split '  ',2
    if ((Get-FileHash -LiteralPath $file -Algorithm SHA256).Hash -ne $digest) {
        throw "$file checksum mismatch"
    }
}
~~~
