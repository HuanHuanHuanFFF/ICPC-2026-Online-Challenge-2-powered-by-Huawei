# 缩短第二群后达到 \(w=k-d-1\)

延续[四群大步幅族](../../../visibility-counter/next/README.md)的计数 \(x,y,z,e\)，分属 \(A,B,I,O\) 四群。这里把 B 的长度 b 降到不超过 \(d-1\)，再改用较大的外群质量和重新选出的罚项。适用参数为
\[
d\ge4,\qquad 3\le b\le d-1,\qquad r=b+2.
\]
于是 \(5\le r\le d+1\)。目标是达到[统一上界](bound.md)的第二行。

## 1. 参数及关键角

令
\[
j=\left\lceil\max\left(\frac{(b+1)^2}{2},(b+1)(1+\sqrt b)\right)\right\rceil,\quad
m=jd,\quad k=1+b+d+m.
\]
四群长度依次为 \(1,b,d,m\)。记
\[
\eta=1/j,\quad \varepsilon=(b+1)\eta,\quad
\delta=\eta/2,\quad \sigma=(1-\varepsilon)^2+\eta^2.
\]
有 \(j\ge11,\ \varepsilon\le2/(b+1),\ \varepsilon\le1/(1+\sqrt b)<0.4\)，从而 \(b\varepsilon^2\le(1-\varepsilon)^2\)。取
\[
\begin{aligned}
 h&=(b(1+\varepsilon)-\delta)(x-1)+(1+\varepsilon)y+z+\eta e-d,\\
 L&=\sigma(d+b(1-x)-y-z)+\tfrac32\eta^2 e+\tfrac14\eta^2(1-2x),\\
 f&=L-h^2.
\end{aligned}
\]
两笔量 \(h,L\) 均仿射。按 \(f\ge0\) 判定好角。端点为互补的 \(X,V\)，另有三个见证。

| 名称 | 计数 | f |
|---|---|---:|
| \(X\) | \((1,0,0,m)\) | \(>0\) |
| \(V\) | \((0,b,d,0)\) | \(0\) |
| \(U\) | \((1,1,d-2,0)\) | \(3\eta^2/4\) |
| \(W\) | \((1,0,d,1)\) | \(\eta^2/4\) |
| \(Y\) | \((1,0,d,0)\) | \(-\eta^2/4\) |

## 2. 任意 d 位都能扩展

记 B、I、O 的指定零数为 \(b_0,i_0,o_0\)，指定一数为 \(b_1,i_1,o_1\)。

若指定了 \(x=1\)，令
\[
y=b_1,\quad p=\max(1+o_1,i_0-y),\quad z=d-p-y.
\]
由总指定数至多 d，得到 \(i_1\le z\le d-i_0\) 以及 \(1+o_1\le p\le d-o_0\)。若 \(y=0\) 则取 \(e=jp\)，否则取 \(e=j(p-1)\)。两者都满足 \(o_1\le e\le m-o_0\)。前者 \(h=0\)，后者 \(h=\varepsilon y-1\)，有 \(|h|\le1-\varepsilon\)。故
\[
 f\ge\sigma-\eta^2/4-(1-\varepsilon)^2>0.
\]

若 x 未指定或指定为零，取 \(x=0\)，令
\[
p=b_0,\quad l=\max(p+i_0,o_1),\quad y=b-p,\quad z=d-l+p,\quad e=jl.
\]
此时 \(l\le d-o_0,\ i_1\le z\le d-i_0\)，故符合指定。若 \(l=0\)，就得到 V。否则 \(h=\delta-\varepsilon p\)，于是
\[
 f\ge\sigma l+\delta^2-(\delta-\varepsilon p)^2
 \ge l(\sigma-b\varepsilon^2)>0.
\]
这里用到 \(p\le l,\ p\le b\)。

另一方面，指定 \(x=1\)、一个 B 位和 \(d-1\) 个 I 位为一，共 \(d+1\) 位，则 \(h\ge\varepsilon+\eta e\)，而 \(L\le 3\eta^2e/2-\eta^2/4\)。于是 \(f<0\)。故自由宽度正好是 d。

## 3. 真实步幅与联合观测

**V 周围。** 对 \(x=0\)，记 \(p=b-y,\ l=p+d-z\)。若距 V 至多 \(b+1\)，则 \(l+e\le b+1\)。当 \(l=0,\ e>0\) 时，\(f=\eta^2 e(1/2-e)<0\)。当 \(l\ge1\) 时 \(e\le b\)，有
\[
 |h|=l+\varepsilon p-\delta-\eta e\ge l-\varepsilon+\eta/2.
\]
于是
\[
 f\le \sigma l+\delta^2+\tfrac32 b\eta^2-(l-\varepsilon+\eta/2)^2<0.
\]
右边在 \(l\ge1\) 递减，在 \(l=1\) 等于 \(\eta((1+3b/2)\eta-(1-\varepsilon))\)，严格为负是由于 \((1+3b/2)\eta<3\varepsilon/2<1-\varepsilon\)。

若 \(x=1\) 且距 V 至多 \(b+1\)，必有 \(y+z\ge d+e\)。于是 \(L\le-(\sigma-3\eta^2/2)e-\eta^2/4<0\)。故 V 到其他好角至少要变 \(b+2\) 位。U 就在这层。

**X 到 U。** 群内始终取前若干位为一即可实现计数的 \(\ell_1\) 距离。先保持 \(x=1,y=0\)，从 \(p=d-z=d,\ e=jp\) 出发。每次在 \(p\ge2\) 时逐一关掉 O 位，直到 \(e=j(p-1)+\lfloor j/2\rfloor\)，增加一个 I 位，再逐一关掉 O 位到 \(e=j(p-1)\)。这使 p 减一，每一步
\[
 |h|\le \lceil j/2\rceil/j\le 6/11<1-\varepsilon ,
\]
所以始终严格达标。到 \(p=1,e=j\) 时，翻一个 B 和一个 I，得到 \((1,1,d-2,j)\)。再把 O 逐一关完。后段 h 从 \(\varepsilon\) 降到 \(\varepsilon-1\)，也始终严格达标。故从 X 到 U 只需步幅 2，最后从 U 到 V 需 \(r=b+2\)。

**少看一位时。** \(Y\in F_{m+b-1}\)。每种观测有 \(d+2\) 个自由位。若含 O，打开一个自由 O 就得到 W。否则在 A、B、I 中合计只固定了 \(b-1\) 位，必有一个自由 B 和至少两个自由 I，翻这三位可得 U。因此 X 到 U 后可以经 Y 到 V，最后两步各需 3 位和 \(b+1\) 位。由[统一上界](bound.md)，
\[
\boxed{w=m+b=k-d-1.}
\]

**换成对数评分。** 令质量 \(1+\lambda h\)，罚项 \(\lambda h-\lambda^2L/2\) 加常数。归一化对数分
\[
 \frac{2}{\lambda^2}(\log(1+\lambda h)-\lambda h+\lambda^2 L/2)
 \ \longrightarrow\ f
\]
在每个固定的有限角域上是一致收敛。除 V 自身外，上文所用的全部见证和排除都有严格余量。因此取充分小的 \(\lambda>0\)，并用 V 的真实分数为门槛，所有结论仍成立。
