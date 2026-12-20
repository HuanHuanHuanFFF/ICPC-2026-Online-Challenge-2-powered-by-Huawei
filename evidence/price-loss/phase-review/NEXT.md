# 首项低估的量级

固定 $0<t\le2$，沿用[主文](../../../knowledge/finite-prices.md)的全部记号。把右端的收缩率写作 $\beta=1/s$，以便和左端的 $r$ 对称。令

$$
H=C\left(\frac1{1-r}+\frac1{s-1}\right),\qquad
\kappa=\frac{\beta'(t)}{\beta(t)g'(t)},\qquad
S_{n,m}=A r^n+B\beta^m,\quad M_K=\min_{n+m=K+1} S_{n,m}.
$$

下文所有最小值均取正整数 $n,m$。由[相位复核第二节](README.md)，$\beta=w/y$ 有严格正导数，故 $\kappa>0$。有

$$
\boxed{
D_K-d_0=
\min_{n+m=K+1}\left(
\frac{S_{n,m}}H+\frac{\kappa\,mB\beta^m S_{n,m}}{H^2}
\right)+O_t(M_K^2).
}\tag{1}
$$

特别地，

$$
D_K-d_0-\frac{M_K}H=\Theta_t(K M_K^2)>0
$$

对所有充分大的 K 成立。保留修正后的整数最小值可避开近乎并列时的整数取舍。没有假设首项与次项由同一对整数达到。

## 1. 两个延长的区间族

设 $d=d_0+\epsilon$，$\epsilon>0$ 很小。令 $\tau=d/d_0$，取 $t'>t$ 使 $g(t')=d$。因 $g'(t)>0$，局部唯一，且 $t'-t=\epsilon/g'(t)+O_t(\epsilon^2)$。若 $t=2$，这里只在辅助公式中把 $g$ 延长到 2 右侧一个小邻域。正导数和严格的两侧伸缩关系由连续性保留，真实输入域没有变动。

省略上标 0，记 $P_n(t), Q_m(t)$ 为误差正好等于 $g(t)$ 时的左右边界。区分在原 t 上、误差为 d 的实际边界 $P_n^\epsilon,Q_m^\epsilon$。定义

$$
P_n^*=\tau P_n(t),\qquad Q_m^*=Q_m(t').
$$

下面证明一对方向相反的条件。常数与步数无关。

$$
\begin{aligned}
&\exists n+m=K+1:\quad P_n^*\ge Q_m^*
&&\Longrightarrow\ \text{实际可覆盖},\\
&\text{实际可覆盖}
&&\Longrightarrow\ \exists n+m=K+1:\quad P_n^*\ge Q_m^*-O_t(\epsilon^2).
\end{aligned}\tag{2}
$$

### 左支只需整体缩放

把左端公式中的 $L=t,\ \kappa_{\rm end}=v e^t$ 延到任意 $v\ge0$，暂不加质量上界。对输入价 $q\ge0$，固定 $0<x<t$ 并令下端点 $l=q$，消去 $v$ 得

$$
\mathcal F_d(q)=\min_{0<x<t}\left[
\frac{d(e^t-1)}{x(e^{t-x}-1)}
+q\frac{(t-x)(1-e^{-x})}{x(e^{t-x}-1)}\right].
$$

$d>0$ 保证两端发散，最小值在内部。$q$ 的系数为
$[(t-x)/(e^{t-x}-1)][(1-e^{-x})/x]$，在闭区间补上极限后始终小于 1，记其最大值为 $\eta<1$。因此该函数不降且是 $\eta$-Lipschitz 的。直接有

$$
\mathcal F_d(q)=\tau\,\mathcal F_{d_0}(q/\tau).
$$

延长跨度使区间下端点 $l$ 变大或不变。具体地，对固定 $v,h,x$，若把 $L>x$ 延长，函数 $[v e^L-h]/(L-x)$ 的导数非负，因为 $h\ge v e^x$ 且 $1-e^{x-L}\le L-x$。上端点 $R$ 不变。故实际映射 $F_\epsilon(q)\ge\min(1,\mathcal F_d(q))$。

当 $d=d_0$ 且 $q<p$ 时，二者恰相等。实际 $F_0(q)<p$，而 $v\ge V=e^{-t}$ 时 $R\ge p$，所以延长支的最小点必在 $v<V$。此时 $l=q\ge0$ 自动保证 $h\le v e^t<1$，稍增 $v$ 即得到严格 $l>q$ 的逼近。初值也有 $P_1^\epsilon=\tau P_1(t)$，因为取 $v=0,x=\min(t,1)$ 时有严格质量余量。因此从第一步起，实际边界始终满足 $P_n^\epsilon\ge P_n^*$；对足够小的 $\epsilon$，所有 $P_n^*\le\tau p<1$。

### 右支只需改变跨度

把 t 改为 $t'$，保持同一个 d。参数域只会扩大，每个原区间的 $l$ 只会升高，$R$ 不变。故实际右映射 $G_\epsilon$ 不超过辅助问题在 $t'$ 的临界右映射。初值同向，从而 $Q_m^\epsilon\le Q_m^*$。这两条单侧关系已经给出 (2) 的充分性。

## 2. 中间一步的方向

令

$$
p_- = p-d_l\epsilon,\qquad p_+=p+d_R\epsilon.
$$

它们是主文的唯一零宽见证 $(V,a)$ 在 d 下的两个端点。任何覆盖必击中 $[p_-,p_+]$。取有序价列中**首个至少为 $p_-$** 的价 $q_n$，右数第 $m$ 个，故 $n+m=K+1$。此前的输入价只在左边，此后价格都不小于 $p_-$。

### 从左给 $q_n$ 的上界

对 $0\le q\le p_-$，有

$$
F_\epsilon(q)\le\mathcal F_d(q)+O_t(\epsilon^2).
$$

若延长支的最小点在 $v<V$，理由同上一节，甚至严格等于。否则因 $R_v>0$，延长支最小值至少为
$\min_{0<x\le t}R(V,x,d)=p_++O_t(\epsilon^2)$。
最后的估计来自 $d=d_0$ 时 $x=a$ 的唯一非退化极小点，$x=0$ 附近发散。另一方面 $F_\epsilon(q)\le p_+$，只需在 $(V,a)$ 固定 $x$ 并把 $v$ 向右移任意小量。此时 $l_v=b_++O(\epsilon)>0$，质量仍未满。两种情形的误差常数相同地可取为与 $q$ 无关的数。

实际价格满足 $q_{i+1}\le F_\epsilon(q_i)$，直到第 $n$ 个价为止。用 $\mathcal F_d$ 的收缩率 $\eta$ 累加每步误差，得

$$
q_n\le P_n^*+O_t(\epsilon^2)/(1-\eta).
$$

这里没有把 $q_n$ 再作为左侧的过渡输入。

### 从右给 $q_n$ 的下界

右延长只在 $v<V$ 才增加选择或改变 $l$。存在固定 $C_*>0$，使所有新增或改变的区间满足

$$
l\le p_-+C_*\epsilon^2.
$$

证明分两段。若 $v\le V'=e^{-t'}$，则临界族在左半段有 $l\le p(t')$。下文会算得 $p(t')=p_--C\epsilon/(s-1)+O_t(\epsilon^2)$。若 $V'\le v\le V$，则使用右支光滑公式

$$
l(v,x,d)=\frac{1-(v+d)e^x}{-\log v-x}.
$$

在 $v=V,d=d_0$，对 $x$ 的唯一最大点为 $a$，二阶导严格负。对 $v$ 的导数在此为 $b_+>0$。所以在这条宽度 $O_t(\epsilon)$ 的带内，最大值随 $v$ 增加，至多为 $l(V,a,d)+O_t(\epsilon^2)=p_-+O_t(\epsilon^2)$。局部估计足以覆盖全域，因为在 $v=V,d=d_0$，离开 $a$ 的任何固定邻域都有严格余量；当 $L-x$ 过小时分子为负。

凡 $Q_j^*>p_-+C_*\epsilon^2$，该步的上确界只能由没有改变的区间逼近。因临界右边界从右单调下降，从初值起直到此步，实际右边界与辅助右边界完全一样。故若 $Q_m^*$ 仍高于阈值，有 $q_n\ge Q_m^*$。否则直接用选价时的 $q_n\ge p_-$，也得到 $q_n\ge Q_m^*-C_*\epsilon^2$。这是必要性的关键。把右递推跨过中央后继续按右斜率推，不能保证不等式方向。合并两边即得 (2)。

## 3. 前段只需 Lipschitz，尾段才用光滑性

对 $\theta$ 在 t 的小邻域，记临界上确界映射为 $G^\theta$。每个固定 $j$，$Q_j(\theta)$ 对 $\theta$ 局部 Lipschitz。为避免假设有限步的全局最优点唯一，取 $Q_j(t)>p(t)$ 的一半严格余量。能逼近此上确界的区间都在 $v>e^{-t}$ 一侧，且远离分界线。否则紧性会给 $v\le e^{-t}$ 且 $l>p(t)$。当 $l$ 有正下界，$v$ 有正下界，$L-x$ 也有正下界，因为 $v e^x\le1-d$。除第一步以外，还要求 $R$ 有上界，这使 $x$ 远离 0。

因此这些区间的 $l,R$ 对 $v,d$ 的偏导统一有界，且 $R_v=(e^x-1)/x\ge1$。参数和输入价变化 $O(\xi)$ 后，只要把 $v$ 降低一个足够大的常数乘 $\xi$，实际约束 $R<q$ 就保持，$l$ 至多损失 $O(\xi)$。质量上界有严格余量，第一步不需要 $R<q$ 的限制。对反向扰动同样作此操作。其余区间因与峰值有严格差不能改变结论，故逐步归纳可得固定步数的估计。这里不要求任何前段切换点可微。

临界右侧的局部映射有光滑延拓。设

$$
f_\theta(z)=G^\theta(p(\theta)+z)-p(\theta),\qquad z>0 .
$$

趋近 $z=0$ 时，极值见证必趋于唯一零宽点。因两端点对 $v$ 的导数都正，先以 $R=p(\theta)+z$ 消去 $v$。在临界位置 $v_x=0$，所余关于 $x$ 的 $l$ 二阶导为
$l_{xx}-l_v R_{xx}/R_v<0$。由隐函数定理，使用右支公式的局部极大点解析，且沿 $z$ 的 $v$ 导数在零点为 $1/c>0$，因此对小正 $z$ 真在右支。取 $R$ 略小的极限即得严格不等号下的同一上确界。于是

$$
f_\theta(z)=\beta(\theta)z+O_t(z^2)
$$

在 $\theta,z$ 上局部一致。取一个足够迟的固定步 $j_0$，可用共同收缩率 $q_*<1$。写 $w_j(\theta)=Q_j(\theta)-p(\theta)$。由前段 Lipschitz 和 $\partial_\theta f_\theta(z)=O_t(z)$，

$$
w_j=O_t(q_*^{j-j_0}),\qquad
|w_j(\theta)-w_j(t)|=O_t((1+j)q_*^{j-j_0}|\theta-t|).
$$

对 $\log(f_\theta(z)/(\beta(\theta)z))$ 求和。这个函数在 $z=0$ 为零，关于 z 的导数有界，关于 $\theta$ 的导数为 $O_t(z)$。上式保证差分级数可求和，所得 $B(\theta)$ 局部 Lipschitz，且统一正、有界。由无穷乘积先得 $w_j=O_t(\beta(\theta)^j)$，再把尚未计入的尾和估作 $O_t(\beta(\theta)^j)$，得到

$$
Q_m(\theta)=p(\theta)+B(\theta)\beta(\theta)^m+
O_t(\beta(\theta)^{2m}).
$$

左边只需固定 t 的估计。主文局部展开或同样的尾和证明给出
$P_n(t)=p-Ar^n+O_t(r^{2n})$。

## 4. 展开与整数取舍

先核系数。对左支延长公式沿
$(v,x,d)=(\tau V,a,\tau d_0)$
求 $\epsilon$ 导数，两个价格端点都等于 $\tau p$，故

$$
p/d_0=(d_R+r d_l)/(1-r).
$$

沿右侧临界点 $(e^{-t'},a(t'),g(t'))$ 求导，此时两端都等于 $p(t')$，且 $x$ 的一阶项消失。由

$$
p'(t)/g'(t)=-b_+ V/g'(t)-d_l=-cV/g'(t)+d_R
$$

可得 $-p'(t)/g'(t)=d_l+C/(s-1)$。因此
$\tau p-p(t')=H\epsilon+O_t(\epsilon^2)$，也是第 2 节所需的严格偏移。

当 $\epsilon=O_t(M_K)$ 且 $S_{n,m}=O_t(M_K)$ 时，

$$
\begin{aligned}
P_n^*-Q_m^*
&=(H-\kappa\,mB\beta^m)\epsilon-S_{n,m}+O_t(M_K^2).
\end{aligned}\tag{4}
$$

因为 $\log\beta(t')-\log\beta(t)=\kappa\epsilon+O_t(\epsilon^2)$，指数展开的余项乘 $\beta^m$ 后至多 $O_t(K^2M_K^3)=o_t(M_K^2)$。$B(t')-B(t)$ 只需 $O_t(\epsilon)$ 的估计。左边整体缩放不会产生同量级的步数因子。

把 (1) 中最小式记作 $E_K$。代入首项的最小点即知 $M_K/H\le E_K\le M_K/H+O_t(KM_K^2)$，所以达到 $E_K$ 的整数满足 $S_{n,m}=O_t(M_K)$。取 $\epsilon=E_K+C_0 M_K^2$，$C_0$ 充分大，由 (4) 和 (2) 得可覆盖。

反向只需考察 $\epsilon=O_t(M_K)$ 的覆盖。由 (2)，相应两个边界到各自固定点的距离之和为 $O_t(M_K)$。上节的正极限及有限前段连续性给这些距离统一下界，分别为正常数乘 $r^n,\beta(t')^m$。因 $\beta(t')\ge\beta(t)$，可知 $S_{n,m}=O_t(M_K)$。代入 (4)，将分母 $H-\kappa mB\beta^m$ 的倒数展开到一次，得到 $\epsilon\ge E_K-O_t(M_K^2)$。证明了 (1)。

最后，$S_{n,m}=O_t(M_K)$ 的整数点距连续最小位置只差 $O_t(1)$，所以 $m$ 与 K 同阶，$B\beta^m$ 与 $M_K$ 同阶。因 $\kappa>0$，修正项在所有竞争最小点都为严格正的 $K M_K^2$ 量级，不会被最后的 $O_t(M_K^2)$ 抹掉。
