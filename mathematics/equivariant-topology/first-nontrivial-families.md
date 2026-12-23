# 同伦不动点的首个非平凡高阶族 / First nontrivial families of homotopy fixed points

The group action, the target skeleton and the quantifier on the source space are part of the statement. A finite complex, a finite-dimensional complex and the standard free contractible source are not interchangeable.

[对象与记号 / notation](../model-and-notation.md) · [保留原件 / source](../../archive/competition/evidence/given-routes/fixed-window120-homotopy-fixed-first-family.zh.md) · [证据所在目录 / artifacts](../../archive/competition/evidence/given-routes/)

前件已解决 $G=C_{120}$ 作用下普通 $EG$ 映射存在的首阈16。下面不再以“有没有一张图”为终点，改问所有图构成的空间
$$ T_m=\operatorname{Map}_G(EG,K_m)$$
是否连通、最早在哪一阶出现非平凡的带基连续族。仅讨论原 $24\le m\le112$；$\mathbb Z_p$ 表示**完整的 $p$ 进整数加法群**，而非有限域或 $\mathbb Z/p$。

**结论。** 这些 $T_m$ 全连通且单连通，因此每一层 $EG$ 到原骨架只有一个等变同伦类。但没有一层的映射空间可缩。令 $k=\lfloor m/8\rfloor$。除 $k=13$，首个非零群为 $\pi_{k-1}(T_m)\cong\mathbb Z_2^{a_k}$：
$$
\begin{array}{c|rrrrrrrrrrrr}
k&3&4&5&6&7&8&9&10&11&12&13&14\\
a_k&24&67&134&201&228&201&134&67&24&7&0&1.
\end{array}
$$
唯一例外8层范围，**最早变化改由5进而非2进**：
$$
\begin{array}{c|c|c}
m & \text{首个非零阶} & \text{该阶群}\\\hline
104&19&\mathbb Z_5^{75}\\
105,106,107,108,109&20&\mathbb Z_5^{10}\\
110,111&21&\mathbb Z_5 .
\end{array}
$$
所以原窗支撑阈111至112时，映射存在性虽不变、两侧依旧都只有一个等变同伦类，首个非平凡族却从 $\pi_{21}=\mathbb Z_5$ 跳回 $\pi_{13}=\mathbb Z_2$。这不是对两个映射空间任何未标记的全同伦分类。

**(1) 先把真正的整映射空间分解到足够低次。** 记 $X=K_m$。它是有限 $(m-2)$ 连通复形，标准 [Sullivan 算术方块，Sullivan 的 *Geometric Topology*](https://people.math.rochester.edu/faculty/doug/otherpapers/sullivan-gtop.pdf) 给
$$
     X\simeq X_{\mathbb Q}\times^h_{(\prod_p X_p^\wedge)_{\mathbb Q}}\prod_p X_p^\wedge .
$$
取函子模型后可保留 $G$ 作用。自由 $EG$ 的派生等变映射空间保持同伦拉回及乘积，也只需底层弱等价。两个有理角原均 $(m-2)$ 连通，取 $hG$ 后在这段仍连通到同一阶：逐级Postnikov，系数均为有理向量空间，有限群的正次上同调由平均归零。更明确地，若单连通靶的各同伦模都可逆乘群阶，则各等变截断的提升障碍、非零自由项的高群上同调均为0，空间连通，$\pi_i$ 只剩各原 $\pi_i$ 的不变元；截断后 $i$ 固定时这些群终将不再变化，逆塔无额外 $\lim^1$。在整拉回中因下一阶也要读到底，有
$$
 \pi_i(T_m)\cong\prod_p\pi_i\bigl((X_p^\wedge)^{hG}\bigr)
 \qquad(1\le i\le m-3);
$$
若各素处局部角连通，整角也连通。这里不能把有理角误当永久可缩，只是在所读范围中消失。

**(2) 局部角确实是真几何固定集再取余群。** 在 $p$ 处取满Sylow $P$ 和剩余 $Q=G/P$，$p\nmid|Q|$。依据 [Knudsen–Weinberger 期刊正文 §4，引 Carlsson 与 Dwyer–Miller–Neisendorfer 的广义Sullivan定理并检验正规化群自然性](https://msp.org/agt/2026/26-4/agt-v26-n4-p12-s.pdf)，
$$
 (X_p^\wedge)^{hG}\simeq\bigl((X^P)_p^\wedge\bigr)^{hQ}.
$$
取 $s=|P|$。原 $X^P$ 是 $120/s$ 个正则余轨名上支撑至多 $k_p=\lfloor m/s\rfloor$ 的骨架。因为 $m\ge24$，各 $X^P$ 非空且单连通（包含 $s=1$ 的其余素数）。有限单连通空间的幂等完备此处在每阶同伦群正是张量 $\mathbb Z_p$；有限 $Q$ 阶在这些群上可逆。由前述逐级Postnikov的平均，局部角连通、单连通，且各阶群恰为
$$           (\pi_i(X^P)\otimes\mathbb Z_p)^Q. $$
无需在16…23层的非单连通图上假设任何完备公式。

**(3) 最低维直接整字符。** $k'$ 骨架（最大支撑数）在 $d'$ 个正则名上只有 $k'-1$ 维顶同调，作为余循环群模为 $\Lambda^{k'} I_{d'}$，$I$ 为增广格；这由顶增广单纯形外幂边界直接得到。Hurewicz等变地识别其首同伦群。因 $|Q|$ 是 $p$ 单位，平均投影给该无挠格的满整 $p$ 进直和项，不变秩等于有理平均。按阶 $o$ 的循环元，$t^{k'}$ 迹系数来自
$$
     { (1-(-t)^o)^{d'/o}\over 1+t} ,
$$
再对 $d'$ 个元取均值。对于 $p=2$，$d'=15$ 给页首 $a_k$。例如24层在 $k=3$，阶1,3,5,15的迹依次为 $364,4,-1,-1$，故秩 $(364+2\cdot4-4-8)/15=24$。其他所有素数的固定层维数此时严格更晚；一般 $24\le m\le112$ 中 $\lfloor m/5\rfloor>\lfloor m/8\rfloor$。故只要 $a_k\ne0$，首群就是页首整 $2$ 进格。尤其 $T_{24}$ 只有一个等变同伦类，但 $\pi_2(T_{24})=\mathbb Z_2^{24}$，不能把唯一类说成整个映射空间可缩。

**(4) 为什么 $a_{13}=0$ 后不能立即改读下一阶。** 这个 $X^{C_8}$ 是 $14$ 个 $12$ 球的楔，$L=H_{12}=\Lambda^{13}I_{15}\cong I_{15}^*$，因为15轮行列式正，且 $I_{15}$ 秩14。$L$ 的平均算子（分母15可在2进处除）本身为0，不只是它的有理迹为0。Freudenthal到 $i\le22$ 是稳定同构，单一维度的稳定球楔中，在该段作用是 $L\otimes\pi^S_{i-12}$，与 $L$ 上的整数矩阵自然相容。故包括可能的2挠在内，满2局部角在 $i\le22$ 真全零。5处 $d'=24$，各支撑数20、21、22上首维不变秩按同一字符式分别为75、10、1。3处及有理角维数更晚，因而例外组的上述首群确实完整。没有由“有理第一层为零”擅推所有稳定挠都零。

数学席独立核了算术方块和截断收敛、原字符两张秩表，并审过稳定范围至22的2挠排除；广义Sullivan输入直接按期刊原文核对。

---

原文中的文件名、复算命令和未改写的代码片段，以链接所指的原件目录及归档根为准。结论按正文给出的对象与假设解读。
