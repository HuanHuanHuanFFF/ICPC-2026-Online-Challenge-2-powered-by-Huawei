# 修正项能分辨每一个有理相位

沿用[二阶修正式](NEXT.md)。令

$$
\rho=\frac{\lambda}{\lambda+\mu},\qquad
\omega=1-\rho,\qquad
c_*=\frac{\kappa\rho}{H^2},\qquad
Y_K=\frac{D_K-d_0-M_K/H}{c_* K M_K^2}.
$$

则 $Y_K$ 对每个 $0<t\le2$ 都没有极限。更具体地，记

$$
z_0=\frac{\beta(1-r)}{1-\beta},\quad
z_1=\frac{1-r}{r(1-\beta)},\quad
\theta_K=\frac{\mu(K+1)+\log(Az_0/B)}{\lambda+\mu},
\quad
y(z)=\frac z{1+z}.
$$

* 若 $\omega$ 是既约分数 $i/j$，$Y_K$ 有恰好 $j$ 个极限点，极限经验分布给每个点的质量为 $1/j$。它们是 $K=1,\ldots,j$ 时的
  $y(z_0 \exp((\lambda+\mu)(\lceil\theta_K\rceil-\theta_K)))$。
* 若 $\omega$ 无理，极限点为整个闭区间
  $[y(z_0),y(z_1)]=[\beta(1-r)/(1-r\beta),(1-r)/(1-r\beta)]$。
  经验分布在该区间的极限密度为
  $1/[(\lambda+\mu)y(1-y)]$，故 $Y_K$ 的算术平均趋于 $\rho$。

这个刻度在分子内先扣掉整数最小值给出的首项，分母按同一个首项的平方归一化。若只看 $\exp(\gamma K)(D_K-d_0)$，同一高度最多可以对应两个不同相位。加入这个读数后，任何有理旋转的相位都能区分。

## 证明

记 $X=A r^n,\ Z=B\beta^m$，$m=K+1-n$，则 $S=X+Z$。$n$ 增加 1 将 $(X,Z)$ 变成 $(rX,Z/\beta)$。同时比较左邻和右邻，$S$ 最小恰好要求

$$
z_0\le z=Z/X=\frac BA\exp((\lambda+\mu)n-\mu(K+1))\le z_1.
$$

此处仅讨论足够大的 K，最优点远离两端。有两个整数并列时先取较小者，于是 $n=\lceil\theta_K\rceil$，$z=z_0\exp((\lambda+\mu)(\lceil\theta_K\rceil-\theta_K))$，取值在 $[z_0,z_1)$。对于任何候选 $S=O_t(M_K)$，都有 $m/K=\rho+O_t(1/K)$。

将[修正式](NEXT.md)整体按 $Y_K$ 的方式归一化。候选 $(n,m)$ 对应表达式为

$$
\frac{S-M_K}{Hc_*K M_K^2}+\frac m{\rho K}
\left(\frac S{M_K}\right)^2 y(z).
$$

取这些数的最小值再加 $O_t(1/K)$，即得 $Y_K$。首项最小者使第一项为零，给出有界上估。修正后最小者必有 $S=M_K+O_t(K M_K^2)$。对该最小者同时比较左右邻的原始 $S$，可知 $z\in[z_0-O_t(KM_K),z_1+O_t(KM_K)]$。于是任何极限点都在 $[y(z_0),y(z_1)]$ 内。

当 $\theta_K$ 距整数有固定正下界时，$S$ 的唯一最小值比相邻值小至少固定正常数乘 $M_K$。这种情况下修正不改变最小点，$Y_K=y(z)+O_t(1/K)$。当 $\theta_K$ 恰为整数时，候选的两项 $S$ 并列，$z_0$ 一侧的 $y(z)$ 更小。其余 $S$ 又至少多固定正常数乘 $M_K$，故最终选择较小的 $n$，$Y_K\to y(z_0)$。这两种情形已经涵盖全部有理旋转。由于 $y$ 严格递增，每个相位都给出不同值。

无理时 $\theta_K$ 模 1 等分布。直接证明可先对每个非零整数 $h$ 将 $\exp(2\pi i h\theta_K)$ 的前 N 项求几何和，除以 N 后趋零。对连续周期函数作三角多项式一致逼近，再从上下逼近区间指示函数即可。删除距整数小于 $\delta$ 的相位会删去渐近比例 $2\delta$。其余相位有固定余量，可用上一段的结论。令 $\delta\downarrow0$ 给出极限分布。变量 $\log z$ 均匀铺满长度为 $\lambda+\mu$ 的区间，换成 $y$ 得所列密度。均值为

$$
\frac{\log(1+z_1)-\log(1+z_0)}{\lambda+\mu}
=\frac{\log(1/r)}{\lambda+\mu}=\rho.
$$

每个内部开区间都有正频率，端点可由内部点逼近。即使存在无限多个极靠近并列的 K，也不能增加极限点或改变这个频率结论。
