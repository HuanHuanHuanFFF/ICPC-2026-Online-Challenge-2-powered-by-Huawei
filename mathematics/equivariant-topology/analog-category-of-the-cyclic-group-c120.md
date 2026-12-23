# 循环群 C120 的模拟范畴与同伦不动点阈值 / Analog category of the cyclic group C120

The group action, the target skeleton and the quantifier on the source space are part of the statement. A finite complex, a finite-dimensional complex and the standard free contractible source are not interchangeable.

C₁₂₀ 正则作用于 120 个标签；目标骨架允许最多 m 个标签。问“首次有等变映射”必须先说从什么空间映到骨架。这里是标准自由可缩源 EG，最小 m 为 16，即所用约定下 acat(C₁₂₀)=15。如果要求存在一个有限维可缩源，门槛是 24；如果再要求胞总数有限，只有全单形 m=120 可行。有限骨架上各有映射，并不会自动给出相容的极限映射；下文说明相容性如何处理。这是仓内纸证，不作 Lean 或同行认证声明。

[Proof dependencies and review status](../../notes/analog-category-c120.md) · [Integral Tate argument](../../notes/c120-integral-tate.zh.md)

[对象与记号 / notation](../model-and-notation.md) · [保留原件 / source](../../archive/competition/evidence/given-routes/fixed-window120-homotopy-fixed-threshold.zh.md) · [证据所在目录 / artifacts](../../archive/competition/evidence/given-routes/)

上一篇证了：原 $K_m$ 接受某一**有限维可缩** $C_{120}$-CW源的首阈是24；另一方面每一个给定有限维自由源均能映入 $K_{16}$。后一事实不等于相容地给出一个 $EG$ 的映射。本页补上所缺、且与Smith下界不同的一步：**有限群的截断截面集合逐阶有限**。两种首阈因此真能区分。

**结论。** $G=C_{120}$ 正则作用于原120窗标号，
$$
       \min\{m:\operatorname{Map}_G(EG,K_m)\ne\varnothing\}=16.
$$
采用 [Knudsen–Weinberger, *On the analog category of finite groups*, AGT 26 (2026), Prop. 2.1 的记号](https://doi.org/10.2140/agt.2026.26.1585)，这即 $\mathrm{acat}(C_{120})=15$。他们的 Prop. 4.3 给这个下界：$C_8$ 是阶8且非自正规化的真子群，整个循环群都正规化它，故 $m\ge16$。原文的通用上界为24；本页对本固定作用的16上界不是原文结论。

**截断引理。** 设有限群 $G$ 作用于单连通有限型空间 $Y$，其各普通 $\pi_t(Y)$ 有限生成。若 $EG$ 的每个有限维骨架都存在各自的 $G$ 映射到 $Y$，则 $EG$ 本身存在真 $G$ 映射到 $Y$。不假设先给的各骨架映射彼此相容。

在普通空间上取函子性的Postnikov截断 $Y[t]$，故有 $G$ 作用。设
$$
   S_t=\pi_0\operatorname{Map}_G(EG,Y[t]).
$$
第一，每个 $S_t$ 非空：在 $EG^{(t+1)}$ 上取所给映射再截断；所有待附胞皆为自由轨，其边界球维数至少 $t+1$，而 $Y[t]$ 在这些维数的同伦群全零。逐轨延拓到整个 $EG$，只是这个固定阶数 $t$ 的延拓。

第二，每个 $S_t$ **有限**。$S_1$ 是单点。把上一步任一同伦截面选为 $EG\times_G Y[t-1]\to BG$ 上的截面，$t$ 阶提升的障碍在 $H^{t+1}(G;\pi_t Y)$。若有提升，固定基截面的纤维同伦提升类由 $H^t(G;\pi_t Y)$ 自由传递作用；忘掉基截面的选定同伦至多再取此有限集的商。系数是原 $G$ 作用的有限生成整模，因为 $Y$ 单连通，无其他基本群扭曲。对有限群及有限生成整模，每个正次数的群上同调有限：整bar分辨逐度有限生成，且上同调由 $|G|$ 消灭。因此 $S_t\to S_{t-1}$ 的每一纤维有限，归纳成立。这一步不限于骨架里已有的截面。

第三，虽不保证各 $S_t\to S_{t-1}$ 满，**非空有限集合的序列逆塔仍有相容元素**：把每个较高极点连到全部前驱，有限分叉的无限树含一条无限支。选择各层的代表及相邻层间的同伦，便给映射空间塔同伦逆极限中的一个点（这是序列塔，无需事先给所有高维兼容同伦）。$EG$ 是自由 $G$-CW，导出等变映射空间保同伦逆极限，且由自由胞看只需靶的底层弱等价。普通Postnikov塔收敛，$Y\to\operatorname{holim}_tY[t]$ 为底层弱等价。故此同伦逆极限恰给 $\operatorname{Map}_G(EG,Y)$ 的点。亦可将Borel截面塔换成纤维化塔后逐层调整代表。证毕。

现在 $Y=K_{16}$ 是有限的单连通原骨架、同伦型有限个15球之楔，普通各同伦群有限生成。v5在 $j=17$ 的整Tate证明提供一个普通零伦的 $G$ 自映 $Y\to Y$，故可逐个自由骨架后合它再填面，得到各 $EG^{(a)}\to Y$，每一有限维都成立。截断引理将这些**不同的存在性**转成一次真正的无限维 $EG\to Y$，得首阈16。没有将各原先指定的骨架箭强行粘合，也没有把非幂零的15顶固定图擅自当作良好的完备空间。

对比：标准 $EG$ 确是可缩的，但其自由 $C_{120}$-CW模型不可能有限维；此前在16…23的树上不动点证明有不可去掉的有限维假设。因此“无限维自由 $EG$ 首阈16”“单一有限维可缩源首阈24”“有限胞可缩源在原112层全无”三句同时成立。

数学席独立审过截断引理的有限群上同调、有限分量逆塔、相邻路径和自由源的同伦逆极限；原文下界由本席在期刊原件核过。

---

原文中的文件名、复算命令和未改写的代码片段，以链接所指的原件目录及归档根为准。结论按正文给出的对象与假设解读。
