# 恢复全价极大值所需的最小费险比区间

对[题面](https://codeforces.com/contest/2291/problem/A)每张输入取**全部合法排列**。观察任意非空的一组归一化比例 \(\Omega\)。每个 \(\omega\in\Omega\) 都取全部
\[
 \frac{Q+G}{Q+100(n-1)}-\lambda(\omega C/B+R/500),\qquad \lambda>0 ,
\]
保留第一名及并列者。单任务退化情形遗漏定义为零。原始价格 \(aG-bC-cR\) 的比值为 \(Bb/(500c)\)。令 \(F(\Omega)\) 为所有题面输入上“最高原分减可见最高原分”的最大值，均用单图未舍入原分。下述值及分界在改取同图任意非空合法菜单时也保持不变。

## 两个精确端点

记
\[
 \begin{aligned}
 \omega_0&=\frac{4771325132413}{11950041400000}
          =.399272686403663840\ldots,\\
 \omega_*&=\frac{3408073460273}{1260285812500}
          =2.704206796958606562\ldots .
 \end{aligned}
\]
若 \(\Omega\) 是实数区间，包括开区间、半开区间或无界区间，则
\[
 \boxed{F(\Omega)=F((0,\infty))\quad\Longleftrightarrow\quad
 [\omega_0,\omega_*]\subseteq\Omega.}
\]
所以最小的充分区间就是这个闭区间。若允许只挑几个比例，取 \(\{\omega_0,1,\omega_*\}\) 已够。一般离散集合要达到同样效果，必须至少有一项 \(\le\omega_0\) 和一项 \(\ge\omega_*\)。仅这两条件不保证充分。

临界处的闭性必不可少。[左端图](GRAPH.md)会排除所有 \(\omega>\omega_0\)，[右端图](../native/README.md)会排除所有 \(\omega<\omega_*\)。
两图都在临界处由三份词并列第一。因而无论逼近到多小的正距离，仍不能把闭端点替换为开端点。补充的[中间比值见证](../../../ratio-gap/README.md)给出任意两比值不足的完整域证据。

## 两侧一起变化的准确数值

对 \(0.369\le a\le2/5,\ 8/3\le b\le2.713\)，取任意
\(\{a,1,b\}\subseteq\Omega\subseteq[a,b]\)。即使只看三族，也和看完这个区间有相同最坏遗漏。

|条件|\(F(\Omega)\) 的小数展开|完整域取等图|
|---|---:|---|
|\(b<\omega_*\)|\(\mathcal D'=8.21392740925277459313258349936043686\ldots\)|[右侧](../native/README.md)|
|\(b\ge\omega_*,\ a>\omega_0\)|\(\mathcal D''=8.21392740925246435566993857506921906\ldots\)|[左侧](GRAPH.md)|
|\(b\ge\omega_*,\ a\le\omega_0\)|\(\mathcal D=8.21392740925238021186335303223527826\ldots\)|[全价](../../../chords/rigidity/attain.md)|

精确表达式见[全价与右侧的两式](../RAYS.md)和[左侧的公式](SCREEN.md)。这里仅比较每张图的未舍入原分。

**证明要点。** [原来的格点证明](../RAYS.md)先把所有被观察赢家的原分限制变为整个合法集上的两条支撑不等式，对被遗漏的真冠军都是严格的。将左比值放宽到 \(2/5\)，仍只剩甲乙两组毫收益和毫风险。甲的限制仅用右侧比值，仍给 \(\mathcal D'\) 或 \(\mathcal D\)。
[新整数筛](SCREEN.md)将乙组压到七类，用整除条件排除三类、秩冲突排除一类、整数预算排除两类。最后一类要求 \(B=C_H+140\)，且只能在 \(a>\omega_0\) 时进入，遗漏至多为 \(\mathcal D''\)。于是用 \(\mathcal D'>\mathcal D''>\mathcal D\) 得表中上界。三图分别给下界，第三行还用了删去可观察价格不会减少遗漏。任意区间只要包含两个临界值便必含 1，故上表直接给充分性。若一个区间不包含这段闭区间，它不可能同时有一项 \(\le\omega_0\) 和一项 \(\ge\omega_*\)，至少一张图会严格超过 \(\mathcal D\)。

## 证据和范围

- [最初预言](PLAN.md)和[固定图预言](NATIVE-PLAN.md)分别写在相应检查之前。原预言的乙组剩余数 \(l=-21\) 正确。图的最早两份热任务先尝试物理位置 2、8，最后改为 2、16。三次未能排除的宽松计数保存在[原图证明](GRAPH.md)及[整数余量](cover.json)。
- [screen.py](screen.py)核算放宽后的整数域，结果是[七类费用](screen.json)。[build.py](build.py)只重建[明示原图](left.in.gz)和[三份排列](words.txt)。[cover.py](cover.py)核验覆盖其余全体合法词的必要条件。[readback.py](readback.py)独立读取所有格式、窗口、先后、价和标记，给[有理分数外包](readback.json)。输入解压 SHA-256 为 5ac0634690880092eaf831739d615f5548eb428c31ed717657988ce588ea6d79。
- 这些结论是精确的预设比例保证。每一族允许所有正整体价格，未将其压成三个具体权重向量，也未使用求解器、提交或历史答卷。

在仓库根目录用 Python 3.14 单进程复放，保留断言。默认命令不改写证据。

~~~powershell
$dir = 'evidence/price-loss/inverse-check/universal/low-cut'
foreach ($name in 'screen','build','cover','readback') {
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
