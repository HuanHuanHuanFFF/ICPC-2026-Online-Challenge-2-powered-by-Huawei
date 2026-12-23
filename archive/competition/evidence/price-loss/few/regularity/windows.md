# 同位延长的失效区间与两端曲率

本篇连接[任意 K 的分支定理](theorem.md)和[大 K 极窄窗口](../../phase-review/quadratic/WINDOWS.md)。两篇的适用量词不同。这里先给有限 K 的精确对应，再用单缝正权重复核大 K 的两端跳跃常数。

## 1　有限 K 还要计初始区间

沿用[同位延长定义](../../phase-review/CROSSING.md)的范围。取延拓终点 $\widehat t>2$ 足够近，限于 $d=D_K(t)<g(\widehat t)$。令 $g(t')=d$，$P_i^*,Q_j^*$ 分别为延长后的左右边界，$p_i$ 为实际最优价格。若 $i+j=K+1$，则

$$
P_i^*=\frac{d}{S_i(t)}
\ \le p_i\le\
Q_j^*=(R_{j-1}^*)^{-1}(d).
\tag{1}
$$

左边只对满跨度的辅助缝取值，右边只对满质量的辅助缝及无限制末缝取值。确实，在临界误差 $g(t)$ 下，左端任意有限步都还低于 $\rho(t)$，故 $P_i(t)=g(t)/S_i(t)$，按 $d/g(t)$ 缩放即得左式。在 $t'$ 处，右端任意有限步都高于 $\rho(t')$，因此 $Q_j(t')$ 正好满足 $R_{j-1}^*(Q_j(t'))=g(t')$。这里仅用临界两侧的严格关系，向右稍延到 $\widehat t$ 时仍然成立。

固定 $p_i$ 后，实际前缀和后缀的最优损失都等于 $d$，因为它们已经等误差。各辅助问题放宽了对手表的上限，因而损失不小于 $d$。两边分别随交界价格递增、递减，即得两个不等号。左边取等恰当且仅当此前所有内缝都等于满跨度辅助值。右边取等恰当且仅当此后所有内缝都等于满质量辅助值，且 $p_K\ge e^{-t}$。必要性来自实际最优前后缀的唯一性。若辅助问题取等，其最优价格也必须是实际的最优价格。

因此[同位比较全部严格错开](../../phase-review/CROSSING.md)的集合恰为

$$
\boxed{\displaystyle
E_K=\{t:D_K(t)<g(\widehat t)\}
\ \cap\
\left((0,T_K)\ \cup\ \bigcup_{i=1}^{K-1}\mathcal C_{K,i}\right),}
\tag{2}
$$

其中 $T_K$ 是[末价等于 $e^{-t}$ 的唯一跨度](../transitions/all-k.md)，$\mathcal C_{K,i}$ 是第 $i$ 条缝的严格折角段，即两个单支辅助值都严格大于实际值。若只出现一侧等号，仍有同位相遇。$K=1$ 时内缝并集为空，仍有首段与定义域的交集。首段的长度至多 $T_K\sim 2\log(4/3)/K$。对任何固定远离零的紧区间，充分大的 K 都不会碰到它，这解释了大 K 窗口的描述。

## 2　两端曲率的独立表达

本节完全切换为[窗口稿](../../phase-review/quadratic/WINDOWS.md)的符号。特别是 $p=\rho(t),a=1-t/(e^t-1)$，$C=d_l+d_R$。取该稿中任一允许的紧区间及完整窗口。左右边界分别标记为 $i=r,s$，令

$$
\begin{aligned}
D_r&=e^t-1,& D_s&=p/V-1,\qquad V=e^{-t},\\
b_i&=(D_i-e^a+1)/(t-a),&
B_i&=a e^{-a}(D_i-e^a+1)/D_i .
\end{aligned}
$$

以下常数可在中心 $t_*$ 计算。用 $\epsilon_*=D_K(t_*)-g(t_*)$，$N_*=n\lambda'(t_*)-m\mu'(t_*)$。对窗口两端，[总定理第 6 节](theorem.md)给单缝曲率跳跃绝对值

$$
\omega_n(-F_{vv})(v_{\rm row}'-V')^2.
$$

三个因子可以分别计算。

**权重。** 前缀、后缀的末端价格写成损失的函数 $P(d),Q(d)$。单独扰动第 $n$ 条间隙时，从 $J_t(P(d),Q(d))=d$ 求导，得到

$$
\omega_n=\frac1{1-J_P P_d-J_Q Q_d}
\ \sim\ \frac1{B_i(W+iU)} .
$$

因为 $P_d\to p/g,\ Q_d\to p'/g'$，且从单缝交点导数有 $J_P\to-i B_i,\ J_Q\to B_i$。代入 $1/B_i=d_R+i d_l$ 和窗口稿的 $U=p/g+d_l,\ W=d_R-p'/g'$ 即得。

**横向曲率。** 两个价格之差渐近 $C\epsilon_*$，沿交点 $x_v\sim D_i/(C\epsilon_*)$，$x_{vv}=O(1/\epsilon_*)$。因此

$$
-F_{vv}\sim e^{-a}p\frac{D_i^2}{C^2\epsilon_*^2}.
$$

**辅助可见真值的速度。** 用窗口稿的局部变量 $Z,\delta,y$ 和尺度 $u$。在单支延拓上，$v_{\rm row}-V$ 除以 $u^2$ 连同一阶导数趋于

$$
\frac{U(WZ+C_i)/(W+iU)-L_2(y_i)}{b_i}.
$$

这来自方程 $l_i(v_{\rm row},x)=P$，其可见分方向偏导趋于 $b_i$。单支最优横坐标在此尺度趋向常数 $y_i$。在转换处 $v_{\rm row}-V=0$，又 $Z'\sim N_*/\epsilon_*$，故

$$
v_{\rm row}'-V'\sim
\frac{\epsilon_* N_*\, U W}{b_i(W+iU)} .
$$

三项相乘，曲率跳跃绝对值除以 $N_*^2$ 渐近

$$
\frac{e^{-a}p D_i^2 U^2 W^2}{C^2 B_i b_i^2(W+iU)^3}.
\tag{3}
$$

这与窗口稿的 $-\delta_0''(Z_i)$ 相同。具体地，$T_2'(y_i)=i L_2'(y_i)$，从两条二次式直接得到

$$
T_2''-i L_2''=p e^{-a}/B_i,\qquad
L_2'(y_i)=-C b_i/D_i .
$$

将其代入 $\delta_0=L_2(y)/U,\ Z=L_2(y)/U+T_2(y)/W$ 的二阶导数即可得到式 (3)。左界跳跃为负，右界为正。中间段 $\delta_0''<0$，因而 $D_K''=-\Theta_I(K^2)$ 与两端的跳跃方向相符。这里复核的是端点系数，局部展开的一致导数界和窗口宽度仍见[原证明](../../phase-review/quadratic/WINDOWS.md)。
