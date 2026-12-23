# 到达最迟观测宽度所需的开关数

固定 \(b=r-2\ge3\)，令 d 趋向无穷。对于所有角硬合法、质量与罚项仿射、统一原分门槛的模型，记 \(K_b(d)\) 为允许 \(r=b+2,\ w=k-d-1\) 同时达到的最小 k。这里按[小步幅界](../small/bound.md)取 \(d\ge b+1\)，所以这是对给定 d、r 要达到最迟联合观测宽度的要求。允许使用任意实数参数。

**定理。** 记 \(\ell_b=b-1-\sqrt{b-1}\)。对每个
\[
 C>\sqrt{b(b+1)\ell_b}
\]
及充分大的 d，都有
\[
\boxed{\quad 2d+b\le K_b(d)\le2d+2+\lceil C\sqrt d\rceil .\quad}
\]
因此一阶系数恰为 2。左侧是[一般步幅界](../../../../../knowledge/visibility.md)。没有证明右侧余项的阶最佳。下文直接以互补两端和原分为例。有限题面、500 项限制不在此渐近量词内。

## 1. 新增一类可与 I 互换的位

在[四群族](../small/attain.md)中，Y 通过倒数第二档观测，是因为每一个外位 O 均可单独把它抬到门槛。现在把外位拆成两类。新类 M 中每一位都可替换一个 I 位。这是从额外一位的局部见证推广来的。取长度和一数如下。

| 群 | A | B | I | M | O |
|---|---:|---:|---:|---:|---:|
| 长度 | 1 | b | d | \(t=d+1-b\) | \(n=\lceil C\sqrt d\rceil\) |
| 一数 | x | y | z | m | e |

总数 \(k=2d+2+n\)。取常数
\[
 0<a<1,\quad \ell_b<\lambda<b-1,\quad b<\gamma<c,\qquad
 aC^2>\lambda(bc+\gamma).
\]
这是可行的，因为可以让 \(a\to1,\ \lambda\to\ell_b,\ c,\gamma\to b\)。以下取
\[
 \nu=\frac a d,\qquad \eta=\frac{\lambda}{n},\qquad
 \varepsilon=c\eta,\quad \sigma=1-2\gamma\eta,\quad
 \tau=b\eta^2,\quad \rho=\eta^2+\eta\nu .
\]
有 \(\nu=O(\eta^2)\)。设
\[
\begin{aligned}
 u&=d+b(1-x)-y-z-m,\\
 g&=\varepsilon(y-b(1-x))+(1-x)\nu+\nu m+\eta e,\qquad h=g-u,\\
 L&=\sigma u+\tau(y-b(1-x))+2\nu^2m+\rho e+
 (1-x)\nu^2-x\nu^2/2,\qquad f=L-h^2.
\end{aligned}
\]
这里 \(u,g,h,L\) 均仿射。先按 \(f\ge0\) 判好角。第一端 \(V=(0,b,d,0,0)\) 恰有 \(f=0\)，另一端 \(X=(1,0,0,t,n)\) 与其互补。除 V 外关键的四种见证如下。

| 名称 | 计数 | f |
|---|---|---:|
| \(Y\) | \((1,0,d,0,0)\) | \(-\nu^2/2\) |
| \(W\) | \((1,0,d,0,1)\) | \(\eta\nu-\nu^2/2\) |
| \(Z\) | \((1,0,d-1,1,0)\) | \(\nu^2/2\) |
| \(U\) | \((1,1,d-2,0,0)\) | \(2(c-\gamma)\eta+O(\eta^2)\) |

## 2. V 的距离小于 r 的整层都低

当 \(x=1\) 且离 V 至多 \(b+1\) 位时，\(y+z\ge d+m+e\)，所以 \(u\le-2m-e\)。若 \(u<0\)，则 \(L<0\)。若 \(u=0\)，则 \(m=e=0,\ y+z=d\)，有 \(f=(by-c^2y^2)\eta^2-\nu^2/2<0\)。更一般地，指定 A、一个 B 和 \(d-1\) 个 I 位为一，不论 e 和 m 都低。这时 \(u\le-m,\ y\ge1,\ h\ge\varepsilon y+\eta e\)。直接用
\[
 f\le(2\nu^2-\sigma)m+(b-c^2)y\eta^2+(\rho-2c\eta^2)e-\nu^2/2<0 .
\]
所以自由观测宽度至多 d。

当 \(x=0\)，令 \(p=b-y\)。距离条件化为 \(u+2m+e\le b+1\)，且 \(p\le u+m\)，整个近邻内 \(p,m,e,|u|\) 均有常数上界。若 \(u\notin\{0,1\}\)，则 \(f=u-u^2+o(1)<0\)。若 \(u=1\)，则
\[
 f=2(e-cp-\gamma)\eta+O(\eta^2)<0
\]
因为 \(e\le b\)。最后 \(u=0\) 时若 \(p\ge1\)，则 \(m\ge1,\ e\le b-1\)，故 \(L=(e-bp)\eta^2+O(\eta^3)<0\)。若 \(p=0\) 则精确地有
\[
 f=-\nu^2m^2+\eta^2 e(1-e)-\eta\nu e(1+2m).
\]
仅当 \(m=e=0\) 才不为负，此时就是 V。另一方面 U 离 V 恰为 \(b+2\)。

## 3. 每个 d 位模式都能扩展

以下大小估计对全部部分模式一致。记 B、I、M、O 的指定零数分别 \(b_0,i_0,m_0,o_0\)，指定一数分别 \(b_1,i_1,m_1,o_1\)。

若 A 被指定为一，取 \(x=1,y=b_1\)。否则取 \(x=0,y=b-b_0\)。令 \(w_0=d+b(1-x)-y\)。对 \(u=w_0-z-m\) 的可行区间有
\[
 u_{\min}=w_0-d+i_0-t+m_0,\qquad u_{\max}=w_0-i_1-m_1 .
\]
若 \(u_{\max}=0\)，唯一可能是 \(x=0,\ b_0=0,\ i_1+m_1=d\)。此时另关一个未指定的 B 位，将 \(w_0\) 增加一并重算上下界。由总指定数不超过 d 得
\[
 u_{\min}\le b-1-o_0-o_1,\qquad
 u_{\max}\ge\max(1,o_0+o_1).
\]
取
\[
 u=\max(1,u_{\min},\lceil\eta o_1\rceil),\quad
 m=\min(t-m_0,w_0-u-i_1),\quad z=w_0-u-m.
\]
这保证 \(1\le u\le b-1\)，且 m、z 符合全部指定。这里把尽可能多的位置给了 M。因为 \(m_0+o_0\le d\)，有 \(t-m_0\ge o_0+1-b\)。又 \(w_0-i_1\ge o_0\)，故
\[
 m\ge o_0+1-b. \tag{1}
\]

只剩整数 \(o_1\le e\le n-o_0\) 可以选择。记 g 的对应两端为 \(g_-,g_+\)。遍历 e 时 g 依步长 \(\eta\) 增加。总有
\[
 g_-\le a+u+O(\eta),\qquad L\ge(1-2\gamma\eta)u-O(\eta^2).
\]
首式用了 \(\nu m\le a,\ \eta o_1\le u\)，第二式扔掉了非负的 O、M 两项。

* **\(u=1\)。** 由 (1) 及 \(\nu<\eta\)，
  \[
  g_+\ge \nu(n+1-b)-bc\eta,\qquad
  \frac{\nu n}{\eta}\longrightarrow \frac{aC^2}{\lambda}>bc+\gamma .
  \]
  因而存在固定 \(\alpha>0\) 使 \(g_+\ge(\gamma+\alpha)\eta\)。若 \(g_+\le1\)，取 e 的上端即可使 \((g-1)^2<L\)。若 \(g_->1\)，取下端并用 \(a<1\)。其余可将 g 取到距 1 至多 \(\eta\) 处，也严格达标。
* **\(u\ge2\)。** 若 \(u=\lceil\eta o_1\rceil\)，则 \(g_+\ge u-1-O(\eta)\)。否则 \(u=u_{\min}\)，故 \(o_0\le b-1-u\)，于是 \(g_+\ge\lambda-O(\eta)\)。因为 \(2\le u\le b-1\)，函数 \(u-\sqrt u\) 在这段递增且 \(\lambda>\ell_b\)，两种情况下 \(g_+>u-\sqrt u\) 都有固定的严格余量。又 \(g_-<u+\sqrt u\) 也有固定的严格余量。取 g 最接近 u 的一个可行值，就有 \((g-u)^2<L\)。

这就证明了全部 d 位模式，且所用扩展都严格高于门槛。

## 4. 两端如何相接

在每一群内恒取前若干位为一，可以实现计数的 \(\ell_1\) 距离。先从 X 逐对把 M 的一换到 I，即 \(z+m=t,\ e=n\) 不变。此时 \(u=b-1\)，且
\[
 \lambda\le g\le\lambda+a,\qquad
 L\ge b-1-O(\eta).
\]
由 \(\ell_b<\lambda<b-1,\ a<1\)，全程 \(|g-u|<\sqrt{b-1}\) 有固定严格余量。这也核验了 X。

当 \(m=0\) 后，从 \(u=d-z=b-1\) 降到 1。每次先逐个关 O，直到 \(e=\min(n,\lfloor(u-1)/\eta\rfloor)\)，然后开启一个 I。调整前 \(e=\min(n,\lfloor u/\eta\rfloor)\)。在调整及前后两端，g 与 u 的偏差绝对值均小于 \(\sqrt u\) 且有固定余量。具体地，调整 O 时 \(u\ge2\)，下端偏差不超过 \(\max(1+\eta,u-\lambda)\)，上端 \(g\le u\)。增加 I 后，按新 u 的下端偏差不超过 \(\max(\eta,u-\lambda)\)，即使新 u 是 1 也成立。因此全程好。

最后用一次两位交换使 \(y=1,z=d-2\)，再把 O 逐一关完，直至 U。此段 \(u=1,\ c\eta\le g\le1+c\eta\)，有 \(L\ge1-2\gamma\eta-O(\eta^2)\)，由 \(c>\gamma\) 仍严格达标。因此到 U 至多用步幅 2，最后至 V 用 \(b+2\)，真实步幅恰 r。

**还原观测。** Y 自身为低角，却在 \(F_{k-d-2}\) 内。每次有 \(d+2\) 个未观测位。

1. 若有未观测 O，翻它即可得到 W。
2. 若未观测 M、I 各至少一位，翻这两位即可得到 Z。
3. 若 O、I 全被观测，则所有未观测位恰是 A、B、M，可用 V。
4. 若 O、M 全被观测，则 A、B、I 中至少有一个自由 B 和两个自由 I，可用 U。

于是 X 经 U、Y 连接 V 的步幅降到至多 \(b+1\)，而[小步幅上界](../small/bound.md)给出 \(w\le k-d-1\)，故取等。用质量 \(1+\xi h\)，罚项 \(\xi h-\xi^2 L/2\) 加常数，除以 \(\xi^2/2\) 的对数分收敛到 f。固定 d 后，涉及的真高、真低判断除 V 外均有严格不等式。取足够小的正 \(\xi\)，并用 V 的原分作为门槛，即可保持全部结论。
