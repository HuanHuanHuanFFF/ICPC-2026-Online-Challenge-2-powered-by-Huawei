# 两个临界大步幅的开关数上界

[半整数模型](half.md)中的 O 计数还可以缩小。固定 \(d\ge3\) 和 \(r\in\{2d,2d+1\}\)，求在实数加性模型中取 \(w=k-r+1\) 所需的 k。对这两个 r，此宽度正是[普遍上界](../../visibility-cohorts/ext/small/bound.md)。以下给出充分大 d 的构造
\[
 \boxed{k=1+b+i+4Ti+T=O(d^{5/4})},\qquad
 b=r-2,\quad i=2d-2,\quad T=\lceil i^{1/4}\rceil .
\]
这里只给充分条件，不主张 \(5/4\) 是最优指数，也未把无界 d 的实数结论用于题面上限。

## 1. 调整单位

保留半整数模型里的四群 \(A,B,I,O\)、置一数 \(x,y,z,e\) 以及两端 V、X。群长依次取 \(1,b,i,m\)，其中
\[
 s=i/T,\quad \epsilon=1/s,\quad
 J=4T+\epsilon,\quad m=Ji=4Ti+T,\qquad
 a=\epsilon^2/2,\quad \kappa=a/2,\quad \lambda=9/8.
\]
代入[前页式 (1)、(2)](half.md)。前面的两条质量与罚项仍为仿射式。下面所有关于 d 的估计都只用 \(T\to\infty,\ s=o(d),\ T^2\ge\sqrt i\)。

当 \(x=0\) 时，记 \(p=b-y,\ q=i-z,\ g=2p+q\)，有
\[
 f=a(p+q)-(e-Jg)^2 .
\]
先看距 V 至多 \(b+1\) 的角。若 \(g=0\)，仅 V 达标。若 \(0<g<s/2\)，则 \(Jg\) 到整数的距离恰为 \(g\epsilon\)，因为 \(4Tg\) 已是整数。其平方严格大于 \(a(p+q)\)。若 \(g\ge s/2\)，则 \(Jg\ge2i\)，而 \(e\le b+1\le i+2\)，仍有 \(f<0\)。这一步分别利用小亏空时的取整误差和大亏空时的位数限制。

当 \(x=1\) 时，记 \(g=i-2y-z,\ v=e-Jg\)，有
\[
 f=a(i-y-z)+v(\lambda-v)-\kappa .
\]
距 V 至多 \(b+1\) 时 \(i-y-z\le-e\)，于是 v 要么为零，要么至少为 \(J>\lambda\)，皆低。好角 \(U=(1,1,i-2,0)\) 有 \(v=0,\ f=a/2\)，恰距 V 为 \(b+2\)。

## 2. 任意 d 位的指定

记三群指定为零的数目为 \(b_0,i_0,o_0\)，一数同理。若 A 指定零，或者 A 未定且 \(b_0+i_0\le d-2\)，取 \(x=0\)。令
\[
 p=b_0,\qquad g_0=2p+i_0.
\]
只要把 \(g_0\) 增加至多 \(s+1\)，就能用额外关闭 I 实现，因为 I 中至少有 \(i-d=d-2\) 个自由位。以下分两段选 g 与 e。

**靠近整数。** 对 \(j=1,\ldots,T\)，把 \(js\) 舍到最近整数 \(g_j\)，半整数任选一侧。取最小的使 \(g_j\ge g_0\) 的 j，它存在，因为 \(g_T=i\ge g_0\)。若 \(j<T\)，令 \(g=g_j,\ e=4Tg+j\)。有
\[
 0\le g-g_0\le s+1,\qquad |e-Jg|\le \epsilon/2 .
\]
并且 \(e,m-e\ge4T(s-1/2)\ge d\)，满足所有 O 的指定。因 \(p+q\ge1\)，所以 \(f>0\)。

**靠近上边界。** 若 \(j=T\)，则 \(g_0>i-s-1/2\)。这时同样把 g 补到 i 可能会用尽 O，违反所指定的零。改取
\[
 L=\left\lceil\frac{o_0}{4T}\right\rceil,\qquad
 g=i-L,\qquad e=m-4TL.
\]
A 指定零时 \(i-g_0\ge2o_0\)。A 未定时 \(i-g_0\ge\max(2,2o_0-2)\)。两者均给 \(i-g_0\ge o_0\)。所以 \(g\ge g_0,\ g-g_0\le s+1\)，且
\[
 L\le\frac{s}{4T}+2\le\frac{\sqrt i}{4}+2,\qquad
 |e-Jg|=\epsilon L.
\]
因此 \(m-e\ge o_0,\ e\ge d\)，且
\(L^2<g/4\le(p+q)/2\)
对充分大 d 成立。代入得 \(f>0\)。此处把一个允许误差写成 \(\epsilon\sqrt{p+q}\)，才有 \(T\) 可以降到 \(i^{1/4}\) 的余量。

**其余指定。** 令 \(x=1,\ y=\max(b_1,\lceil s/2\rceil),\ z=i_1\)。这可行，因为 \(b-b_0\ge b-d\ge\lceil s/2\rceil\) 对充分大 d 成立。此处 \(b_1+i_1+o_1\le d-1\)。若 A 未指定，至少已有 \(d-1\) 个 B、I 零。于是 \(g=i-2y-z\le i-s\)。当 \(y=b_1\) 时 \(g\ge2o_1\)；若另增加了 y，则 \(g\ge d-1-s-2\)，仍有 \(Jg\ge d\)。

故可取 \(e=\lceil Jg\rceil\)，O 低端约束已满足，高端则有 \(m-e\ge Js-1\ge d\)。现在 \(0\le v<1,\ i-y-z\ge1\)，所以 \(f>0\)。

反向指定 A 零和 d 个 B 零就会失败。此时 \(g\ge i+2\)。若 \(i+2\le g\le 2i\)，则 \(a(p+q)\le 2ai=T^2/i\to0\)，而 \(|e-Jg|\ge2J\)。若 \(g>2i\)，则 \(|e-Jg|\ge Jg/2\)，两种情况都低。故恰有 d 位全模式。

## 3. 路径与观察宽度

从 \(X=(1,0,0,m)\) 开始，取 \(y=0,\ z=0,1,\ldots,i-1,\ e=\lceil J(i-z)\rceil\)。此段 \(0\le v<1\)，故严格达标。随后跳到 U。每一步至多 \(2+\lceil J\rceil<b+2\)，U 到 V 才用 \(r=b+2\) 位。

角 \(Y=(1,0,i,0)\) 仍低。若添一个 O，得到 \(v=1\) 的高角。对任意未观察的 \(b+2\) 位，要么含 O，要么同时含一 B 和两 I，要么含 A 与全部 B。对应可用添一 O 的角、U、V 见证 Y。因此 \(w>k-r\)。由[最宽档的必要条件](../../visibility-cohorts/ext/sharp.md)，\(r<2d+2\) 给出 \(w\le k-r+1\)，故恰取等。转回质量对数的理由与前页相同，每个固定 d 所需的各处比较都有严格余量。
