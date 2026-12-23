# 用 h 种群内质量达到下界

本节完成[定理 (1)](lower.md)的上界。固定 \(b\ge4\)，设
\(1\le h=\min(L,\lfloor\ln d\rfloor)\)。记
\[
 R=d^{1/(h+1)},\qquad n=\lceil K h R\rceil .
\]
常数 K 仅依赖 b，以下会选得充分大。\(R\ge2\) 对充分大 d 成立，且 \(n\to\infty,\ n=o(d)\) 对 h 一致。只需在[调和权重的证明](../../../visibility-counter/harmonic/README.md)中把缓慢下降的权重换成 h 档。这一步不能直接把第一档长度取常数，靠近开头的模式仍要积累足够的修正。

## 1. h 档公用一张量表

沿用调和证明的参数和式子，明确取
\[
 0<\xi<1/10,\quad b-1-\sqrt{b-1}<\lambda<b-1,\qquad
 b+2\xi<\gamma<c.
\]
再取 \(A_0>8(bc+\gamma+1)\)，\(K>\max(4,4A_0\lambda)\)。置
\[
 \eta=\lambda/n,\quad \delta=\xi\eta,\quad \varepsilon=c\eta,\quad
 \sigma=1-2\gamma\eta,\quad \tau=(2b+1)\eta^2,\quad
 \rho=(1+\xi)\eta^2.
\]
给 I 与 M 使用相同的表，第 i 位查第 i 行，各群按自身长度截断。对 \(1\le i\le d\) 定义
\[
 a(i)=\min\{a\in\{1,\dots,h\}:i\le \lfloor nR^a\rfloor\},
 \qquad v_i=\frac{A_0\eta}{nR^{a(i)-1}}.
\]
由于 \(nR^h\ge d\)，每个位置都有表值。两群各自至多 h 种取值。取 \(\kappa=\delta v_d/2\)。三条重要性质为

1. \(v_i\) 单调不增，且 \(v_i/\eta\le A_0/n=o(1)\)，故对充分大 d 有 \(v_i\le\xi\eta/(10b)\)。
2. 每档至多 \(nR^a\) 项，所以
   \[
    2\sum_{i=1}^d v_i \le 2 A_0 h R\eta\le 2A_0\lambda/K<1/2 .
   \]
3. 任取 \(j\ge0\) 与 \(q\ge j+n-C_b\)，其中 \(C_b\) 是与 d、h 无关的常数，且 \(j+q\le d\)。对充分大 d 有
   \[
    \sum_{i=j+1}^{j+q}v_i\ge A_0\eta/4.           \tag{2}
   \]
   若 \(j+q\) 在第一档，则 \(q\ge n/2\) 即足够。若在第 a 档、\(a\ge2\)，则 \(j+q>nR^{a-1}\)，又 \(q\ge j\)，故 \(q>nR^{a-1}/2\)。用该段最小值 \(v_{j+q}\) 即得。两种情形实已给出 \(A_0\eta/2\)。

## 2. 代入五群结构

仍记 \(x,y,z,m,e\) 为各群一数。把关闭的 I 位和打开的 M 位合计为 R'，写
\[
\begin{aligned}
 s&=\sum_{i\in R'}v_i,\qquad H=\sum_{i\in R'}(v_i^2+\delta v_i),\\
 u&=d+b(1-x)-y-z-m,\\
 g&=\varepsilon(y-b(1-x))+(1-x)\delta+s+\eta e,\qquad h_0=g-u,\\
 L_0&=\sigma u+\tau(y-b(1-x))+H+\rho e+(1-x)\delta^2-x\kappa,\quad
 f=L_0-h_0^2.
\end{aligned}
\]
使用 \(h_0,L_0\) 作仿射读数。I 的质量增量是 \(1-v_i\)，M 的质量增量是 \(1+v_i\)。[原证明](../../../visibility-counter/harmonic/README.md)只在第 3 节 \(u=1\) 分支，用过对 \(v_i\) 的调和求和。其他部分只用到第一、二条性质、最小值 \(v_d\) 及 \(\eta\to0\)。

具体地，原证明给出 V 的近邻全低、任意 Y 加一 O 或换一 I 至任一 M 都高、X 可以用不超过 2 的步幅连至距离 V 为 \(b+2\) 的 U、一个 \(d+1\) 位禁图以及 Y 的 \(k-d-2\) 位延拓。剩下只要逐个证明 d 位指定都有好扩展。在 \(u=1\) 时若可开的 O 少于 \(bc+\gamma+1\)，必有 \(o_0\ge n-(bc+\gamma+1)\)。该证明中任选一个成立的分支。

* \(m=t-m_0\) 时，取 \(j=i_1\)。I 除规定零之外要再关 \(q\ge j+o_0+2-2b\) 位。
* \(m=w_0-1-i_1\) 时，取 \(j=m_0\)。M 除规定一之外要再开 \(q\ge j+o_0-b-1\) 位。

这里 \(w_0=d+b(1-x)-y\)，\(i_1,m_0,o_0\) 为相应指定位数。取自由位中修正最大的 q 项，连同已经指定进入 R' 的项，就至少得到 (2) 的下界。因此 g 的上端满足
\[
 g_+\ge -bc\eta+A_0\eta/4>(\gamma+1)\eta .
\]
若可开的 O 已不少于 \(bc+\gamma+1\)，不用 (2) 也成立非严格的同一界。于是该分支可行。其余分支按原证明。所有余量都对 \(1\le h\le\lfloor\ln d\rfloor\) 一致。

最后按同一方式将质量换为 \(1+\zeta h_0\)，罚项换为 \(\zeta h_0-\zeta^2 L_0/2\) 加常数，使用 V 的真实分数为门槛。每个 d 固定后将 \(\zeta>0\) 取得足够小，全部严格比较同时保持，量表的种数也不变。此时质量差 \(P(V)-P(Y)=\zeta\delta\)，I 的最小增量为 \(\zeta(1-v_1)\)，符合[下界的第三个条件](lower.md)。由此证明了匹配的实数模型上界。
