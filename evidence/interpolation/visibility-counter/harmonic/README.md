# 只需超过两倍满投影宽度对数量级的开关

[最迟判定上界](../../visibility-cohorts/ext/small/bound.md) · [五群的等权估计](../../visibility-cohorts/ext/near/bound.md) · [单次互换的原生例](../fifth/README.md)

固定整数 \(b\ge3\)，记 \(r=b+2\)。考虑所有原角硬合法、质量与罚项仿射、以两个互补端点较低原分为门槛的实数模型。d 是每个 d 位投影都能看见全部模式的最大宽度，r 是连接两端的最小同步步幅。合用全部 \(\ell\) 位模式，得到的保留集合为 \(F_\ell\)，w 是首次能由这些模式证明真实步幅的宽度。令 \(K_b(d)\) 为达到 \(w=k-d-1\) 所需的最小开关数 k。下文 d 充分大，尤其 \(d\ge b+1\)，此处的 w 已是[理论允许的最晚一档](../../visibility-cohorts/ext/small/bound.md)。

**定理。** 写 \(\ell_b=b-1-\sqrt{b-1}\)。对任意常数
\[
 K>\frac{2\ell_b\,b(b+1)}{\ln 2}
\]
都有
\[
 \boxed{2d+b\le K_b(d)\le2d+2+\lceil K\ln d\rceil}
\]
当 d 充分大。下界沿用[一般步幅定理](../../../../knowledge/visibility.md)。这里只给出上界，不主张对数余量本身最优，也没有把所需精度和规模当作 500 项以内的题面实物。

思路是把能互换的两群同时改成异质增量。I 中排在前面的位关闭时能给出较大修正，M 中排在前面的位打开时能给出较大修正。指定模式可以封住某一群的大修正，却会给另一群留下足够多的自由位。最坏时能用到的权重和仍不小于一段从 j 到大约 \(2j\) 的调和和。

## 1. 参数和关键角

先选与 d 无关的常数
\[
 0<\xi<1/10,\quad \ell_b<\lambda<b-1,\quad
 b+2\xi<\gamma<c,\quad C\ln2>bc+\gamma,\quad K>2\lambda C.
\]
可让 \(\xi\to0\)、\(c,\gamma\to b\)、\(\lambda\to\ell_b\) 验证存在性。取正整数 \(J\ge10bC/\xi\)，置
\[
 t=d+1-b,\quad n=\lceil K\ln d\rceil,\quad k=2d+2+n.
\]
五群 A、B、I、M、O 的长度依次为 \(1,b,d,t,n\)，置一数为 \(x,y,z,m,e\)。I、M 群内各从 1 开始编号。定义
\[
\begin{aligned}
 \eta&=\lambda/n,\quad \delta=\xi\eta,\quad \varepsilon=c\eta,\quad
 v_j=C\eta/(J+j),\\
 \sigma&=1-2\gamma\eta,\quad \tau=(2b+1)\eta^2,\quad
 \rho=(1+\xi)\eta^2,\quad \kappa=\delta v_d/2 .
\end{aligned}
\]
把 I 中关闭的位与 M 中打开的位合称为集合 R，编号相同的两群元素仍分开计。记
\[
s=\sum_{j\in R}v_j,\qquad H=\sum_{j\in R}(v_j^2+\delta v_j).
\]
每个 \(v_j\le\xi\eta/(10b)\)，每项 \(v_j^2+\delta v_j\le\eta^2/100\)。并且存在固定 \(a<1\)，使任一角满足
\[
 s\le2C\eta\ln(1+d/J)\le a .
\]
最后一步用 \(2C\lambda/K<1\)。取
\[
\begin{aligned}
 u&=d+b(1-x)-y-z-m,\\
 g&=\varepsilon(y-b(1-x))+(1-x)\delta+s+\eta e,\qquad h=g-u,\\
 L&=\sigma u+\tau(y-b(1-x))+H+\rho e+(1-x)\delta^2-x\kappa,\qquad
 f=L-h^2 .
\end{aligned}
\]
\(h,L\) 均为仿射式，先用 \(f\ge0\) 判好。I 的单项质量增量为 \(1-v_j\)，M 的为 \(1+v_j\)。这两群在同一计数内可能不同分，后面用的是每种具体选择都成立的不等式，或对指定模式明确选取自由位。

| 角 | \((x,y,z,m,e)\) | 判断 |
|---|---|---|
| V | \((0,b,d,0,0)\) | \(f=0\) |
| X | \((1,0,0,t,n)\) | V 的补角，第 4 节证明严格高 |
| Y | \((1,0,d,0,0)\) | \(f=-\kappa\) |
| W | \((1,0,d,0,1)\) | \(f=\xi\eta^2-\kappa>0\) |
| Z | \((1,0,d-1,1,0)\) | Y 的任意一 I 换 M 均严格升过门槛 |
| U | \((1,1,d-2,0,0)\) | \(f\ge2(c-\gamma)\eta-O(\eta^2)>0\) |

具体地，Z 使用的两项修正为 \(v,w\)，故
\[
 f(Z)=\delta(v+w)-2vw-\kappa>0.
\]
这里 \(2vw\le\max(v,w)(v+w)\)，\(\max(v,w)\le\delta/(10b)\)，且 \(v,w\ge v_d\)。在 V 上做同一互换则有 \(f=-\delta(v+w)-2vw<0\)。

## 2. 近邻与禁图

离 V 至多 \(b+1\) 位的角在 \(x=1\) 时满足 \(y+z\ge d+m+e\)，所以 \(u\le-2m-e\)。若 \(u<0\)，由于 \(b,d-z,m,e\) 均有与 d 无关的上界，\(L<0\)。若 \(u=0\)，必 \(m=e=0\)。当 \(y=0\) 正是 Y，否则 \(z\ge d+1-b\)，
\[
 f\le(2b+1+1/100-c^2)y\eta^2-\kappa<0 .
\]

若 \(x=0\)，记 \(p=b-y,\ j=d-z\)。离 V 至多 \(b+1\) 意味着 \(p+j+m+e\le b+1\)，且 \(u=p+j-m\)。若 \(u\notin\{0,1\}\)，有 \(f=u-u^2+O_b(\eta)<0\)。若 \(u=1\)，则 \(e\le b,\ |R|\le b+1\)，故
\[
 g\le(b+\xi+(b+1)\xi/(10b))\eta<(b+2\xi)\eta,\qquad
 f\le2(b+2\xi-\gamma)\eta+O_b(\eta^2)<0 .
\]
若 \(u=0,\ p\ge1\)，则 \(m\ge1,\ e\le b-1\)，
\[
 L\le[-(2b+1)+(b+1)/100+(1+\xi)(b-1)+\xi^2]\eta^2<0.
\]
最后 \(u=p=0\) 时令 \(w_1,\ldots,w_l\) 列出 R 中的修正及 e 个 \(\eta\)，有
\[
 f=-\delta\sum w_j-2\sum_{i<j}w_iw_j .
\]
只有空表即 V 本身取零。这样 V 到其他好角至少要翻 \(b+2\) 位，U 正好在这个距离。

若指定 A、一个 B 和 \(d-1\) 个 I 位为一，必 \(u\le-m,\ g\ge c\eta y+\eta e,\ |R|\le m+1\)。因此
\[
f\le(-\sigma+\eta^2/100)m+
(2b+1+1/100-c^2)y\eta^2+
(1+\xi-2c)e\eta^2-\kappa<0 .
\]
这一 \(d+1\) 位模式证明完全可见宽度至多 d。

## 3. 为什么每个 d 位模式仍可扩展

把四个非单点群 B、I、M、O 中指定的零数记为 \(b_0,i_0,m_0,o_0\)，一数记为 \(b_1,i_1,m_1,o_1\)。若 A 指定一，取 \(x=1,y=b_1\)。否则取 \(x=0,y=b-b_0\)。记 \(w_0=d+b(1-x)-y\)，则可取的 u 恰构成整数区间
\[
 u_{\min}=w_0-d+i_0-t+m_0,\qquad u_{\max}=w_0-i_1-m_1 .
\]
若 \(u_{\max}=0\)，只能是 \(x=0,\ b_0=0,\ i_1+m_1=d\)，此时另关一处 B 并重算区间。由至多 d 位指定和 \(d-b\le w_0\le d+b\)，直接代入两种 y 得
\[
 u_{\min}\le b-1-o_0-o_1,\qquad
 u_{\max}\ge\max(1,o_0+o_1).
\]
具体地，若 \(x=1\)，\(u_{\min}=i_0+m_0-t-b_1\)，且 \(1+b_1+i_1+m_1+o_0+o_1\le d\)。若 \(x=0\)，先用 \(u_{\min}=b_0+i_0+m_0-t\)；上面的换位例外改为 \(u_{\min}=1-t,\ u_{\max}=1\)。

取
\[
 u=\max(1,u_{\min},\lceil\eta o_1\rceil),\quad
 m=\min(t-m_0,w_0-u-i_1),\quad z=w_0-u-m .
\]
因为 \(\eta n=\lambda<b-1\)，故 \(1\le u\le b-1\)，m、z 均满足全部指定。I 中先关规定零，余下必须关闭的从可自由选择者按 \(v_j\) 从大到小取。M 中先开规定一，余下必须开启的也按此顺序取。

只剩 \(o_1\le e\le n-o_0\)。相应 g 从 \(g_-\) 到 \(g_+\) 以 \(\eta\) 递增，有
\[
 g_-\le u+a+O_b(\eta),\qquad L\ge(1-2\gamma\eta)u-O_b(\eta^2).
\]

**核心情形 \(u=1\)。** 以下证某个固定 \(\alpha>0\) 使 \(g_+\ge(\gamma+\alpha)\eta\)。若 \(n-o_0\ge bc+\gamma+1\)，这由 O 项直接成立。否则 \(o_0=n-O_b(1)\to\infty\)。在 m 的两个分支分别看还可以自由选择的位数。

* 若 \(m=t-m_0\)，I 中除强制零以外还要关闭
  \[
  h_I=d-z-i_0=d-w_0+1+t-m_0-i_0\ge i_1+o_0+2-2b
  \]
  位。这里用了全部指定数至多 d。即使最重的 \(i_1\) 项都指定一，已关和新关的 I 项合起来也必含未被指定一的最重 \(h_I\) 项。
* 若 \(m=w_0-1-i_1\)，M 中除强制一以外还要开启
  \[
  h_M=m-m_1\ge m_0+o_0-b-1
  \]
  位。已开和新开的 M 项合起来必含未被指定零的最重 \(h_M\) 项。

于是取 \(j=i_1\) 或 \(m_0\)，相应 \(h=h_I\) 或 \(h_M\)。总有 \(h\ge j+o_0-O_b(1)\)，且
\[
 s\ge C\eta\sum_{l=j+1}^{j+h}\frac1{J+l}
 \ge C\eta\ln\frac{J+j+h+1}{J+j+1}\ge C\eta\ln2.
\]
最后一步只要 \(o_0\) 大到超过与 b 有关的固定常数和 \(J+1\)。由 \(C\ln2>bc+\gamma\)，即得所需的严格余量。若 \(g_+\le1\)，取上端便有 \((1-g)^2<L\)。若 \(g_->1\)，取下端并用 \(a<1\)。其余情况将 g 取到距 1 至多 \(\eta\) 即可。

**其余情形 \(u\ge2\)。** 若 \(u=\lceil\eta o_1\rceil\)，则 \(g_+\ge u-1-O_b(\eta)\)。否则 \(u=u_{\min}\)，这时 \(o_0\le b-1-u\)，故 \(g_+\ge\lambda-O_b(\eta)\)。因为 \(u-\sqrt u\) 在这段递增且 \(\lambda>\ell_b\)，两种情况都使 \(g_+>u-\sqrt u\) 有固定余量。又 \(g_-<u+\sqrt u\) 有固定余量，取最近的可行 g 就有 \((g-u)^2<L\)。这完成任意 d 位的延拓证明。

## 4. 把 X 连到 U，再看联合观测

从 X 逐对将 M 的一换到 I，始终保持 \(z+m=t,e=n\)。此时 \(u=b-1,\ \lambda\le g\le\lambda+a,\ L\ge(1-2\gamma\eta)(b-1)-\kappa\)。因为 \(\ell_b<\lambda<b-1,\ a<1\)，整个过程 \(|g-u|<\sqrt{u}\) 有固定的严格余量。特别地 X 严格高于 V。

当 M 全关时，I 仅空 \(b-1\) 位，故 \(s=O_b(\eta)\)。从 \(u=b-1\) 开始，每次在 \(u\ge2\) 时逐一关 O，调整至 \(e=\min(n,\lfloor(u-1)/\eta\rfloor)\)，再开一个 I，使 u 减一。每段开始时 \(e=\min(n,\lfloor u/\eta\rfloor)\)。在每段内，g 从 \(\min(\lambda,u)+O_b(\eta)\) 变至 \(\min(\lambda,u-1)+O_b(\eta)\)，与 u 的偏差至多 \(\max(u-\lambda,1)+O_b(\eta)<\sqrt u\)，且有固定余量。增加 I 后，新 u 与 g 之差的绝对值至多 \(\max(u-\lambda,0)+O_b(\eta)\)，此处 u 取新值，故新 u 为 1 时也可行。

最后从 \(u=1,y=0,z=d-1\) 用一次两位交换变成 \(y=1,z=d-2\)，再逐个关 O 直至 U。此段 \(c\eta\le g\le1+O_b(\eta),\ L\ge1-2\gamma\eta-O_b(\eta^2)\)，因 \(c>\gamma\)，仍严格达标。因此从 X 到 U 每步至多 2，最后到 V 恰需 \(b+2\) 位，得到真实步幅 r。

Y 是低角，但在全部 \(k-d-2\) 位观测中仍会保留。每次 \(d+2\) 个未观测位可以按如下分类。

1. 若有 O，就用 W。
2. 若有 M 和 I 各一位，就用 Z。上面已经保证任意配对均可。
3. 若 O 和 I 均已全观测，未观测部分恰是 A、B、M 的全部，可用 V。
4. 若 O 和 M 均已全观测，必有至少一个未观测 B 和两个未观测 I，可用 U。

故 X 经 U、Y 至 V 可把步幅降为至多 \(b+1\)。由[小步幅上界](../../visibility-cohorts/ext/small/bound.md)，\(w=k-d-1\)。最后取正质量 \(1+\zeta h\) 与罚项 \(\zeta h-\zeta^2 L/2\) 加常数。固定 d 后归一化对数分在 \(\zeta\to0^+\) 时一致收敛到 f，所有需要比较的严格符号均保留。以 V 的真实分数为门槛即得到开头的结论。
