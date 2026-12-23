# 图骨架与非交换基本群 / Graph skeleta and nonabelian fundamental groups

The group action, the target skeleton and the quantifier on the source space are part of the statement. A finite complex, a finite-dimensional complex and the standard free contractible source are not interchangeable.

[对象与记号 / notation](../model-and-notation.md) · [保留原件 / source](../../archive/competition/evidence/given-routes/fixed-window120-homotopy-fixed-graph-levels.zh.md) · [证据所在目录 / artifacts](../../archive/competition/evidence/given-routes/)

续《24至112层的首个非零族》。对于 $G=C_{120}$ 的原目标，从 $EG$ 到 $K_m$ 的等变同伦类在 $m<16$ 全无、在 **每个 $16\le m\le112$ 均恰一个**。此前24层以上已经证明；本页补16至23。其映射空间 $T_m$ 一旦刚有图便有非平凡的一阶族；到24层基本群才消失而转为二阶。以下不给不曾计算的确切自由秩。

所有 $16\le m\le23$ 的 $\pi_1 T_m$ 是同一抽象群。明确写法如下：用原15个满二Sylow轨重心组成的完全图 $\Gamma$，$Q=C_{15}$ 正则置换它，令
$$
 1\to F_{91}\to F_7=\pi_1(\Gamma/Q)\to C_{15}\to1 .
$$
将核作自由pro-2完备得到 $1\to U=\widehat F_{91,2}\to D\to Q\to1$。在 $D$ 中任选一个补群 $Q'\cong Q$，则
$$                  \pi_1 T_m\cong C_U(Q'). $$
不同补群给在 $U$ 中共轭的同型子群。这是非交换的闭自由pro-2群，且有 $(\mathbb F_2)^7$ 的商；说的是底层抽象群上的同构，同时右边具备自然pro-2结构。不宣布秩恰7或有限。

**1. 为什么可用图的完备，却不能称它良好。** 2处的真固定集 $K_m^{C_8}$ 恰为 $\Gamma$。图有15顶、105边，$Q$ 在图上自由（奇数阶不能翻转固定一条边）；商是一顶七环。Bousfield–Kan 对有限秩自由群有特定的公式
$$ (K(F,1))_2^\wedge\simeq K(\widehat F_2,1). $$
参见 [Bousfield–Kan, *Homotopy Limits, Completions and Localizations*, IV, §5.3](https://link.springer.com/book/10.1007/978-3-540-38117-4)，亦见 [Ivanov–Mikhailov, *A finite ℚ-bad space*, Geometry & Topology 23 (2019), p. 1238 引用同一公式（包括模素数）](https://msp.org/gt/2019/23-3/gt-v23-n3-p03-p.pdf)。这是说**完备后仍为此群的K(π,1)**，不等于 $\Gamma$ 的模2同调在取完备后不变；不能把此非交换自由群图当作2-good空间。

**2. 从标号真覆叠认出正确扩张。** 由于有自然 $Q$ 箭 $\Gamma\to \Gamma_2^\wedge$，Borel构造给两条基本群扩张的比较，右端为 $Q$ 恒等，左端为 $F_{91}\to U$。目标Borel空间没有更高同伦群，因为底 $BQ$、纤维 $K(U,1)$ 均无。为免将外作用与真正的扩张混同，在 $F_7$ 中选 $Q$ 的一套集合代表 $s(q)$。原核上的 $s(q)$ 共轭可连续延拓至 $U$；原乘法因子 $s(q)s(q')s(qq')^{-1}$ 在新核的像不变。对目标Borel扩张中的同一组代表，其在 $U$ 上的作用也正是这个连续延拓：完备后对原图闭路诱导的是自然的pro-2完备群同态（基点变更仅以内自同构修正）。因此两条乘法式相同，所得抽象扩张正是 $D$。亦可取 $F_{91}$ 的特征有限2指数正规子群序列（有限生成，足以与全部开子群共终），直接取有限扩张 $F_7/N$ 的逆极限，得到紧的 $D$ 与同一乘法。

**3. 真正的同伦不动分量。** $K(U,1)$ 的 $Q$-同伦不动点是 $BD\to BQ$ 的同伦截面。其分量按 $D\to Q$ 的群截面模 $U$ 共轭分类，选定截面的基本群是像在 $U$ 中的中心化子，高于一阶的群全为0；这是带指定基投影的分类空间映射的通常群与自然变换描述。在 $D$ 的各有限商中，核是2群、商是奇数群 $Q$。Schur–Zassenhaus给补且所有补可由核共轭；对有限非空截面集取逆塔得到真正的补，对给定两截面的有限非空共轭元素集取逆塔得 $U$ 内的真正共轭。故局部同伦不动空间只有一个分量、基本群如式。反之所有普通群截面的定义域为有限离散 $Q$，也未漏掉所谓不连续的截面。

令 $\Phi(U)$ 为闭Frattini子群。自然投影
$$ C_U(Q')\longrightarrow (U/\Phi(U))^{Q} $$
满：任取固定余类的代表 $a$，$a^{-1}Q'a$ 与 $Q'$ 都在 $\Phi(U)\rtimes Q'$ 内为补。以 $\Phi(U)$ 中的共轭元修正 $a$，可使其在 $U$ 中正规化 $Q'$；它在商 $Q$ 上的共轭为恒等，故其实逐点中心化 $Q'$。右端为 $H_1(\Gamma;\mathbb F_2)^Q\cong H_1(\Gamma/Q;\mathbb F_2)\cong(\mathbb F_2)^7$，因有限奇阶自由覆叠的转移可取平均。中心化子闭，自由pro-2群的闭子群仍自由pro-2；此商排除平凡、单生成或交换自由pro-2情形。

**4. 回到整原件。** 以24层页所述正式的广义Sullivan和算术方块处理 $T_m$。对 $p=3,5$ 或 $p\nmid120$，真Sylow固定层均单连通（在 $m=16$ 时 $\lfloor16/5\rfloor=3$ 已足），$p'$ 余群平均给局部同伦固定空间连通且单连通。两个有理角至少14连通且取有限群同伦不动在低度不变，故整 $T_m$ 的分量及基本群恰由上面的2角保留；不将2角的“高同伦零”误说成整 $T_m$ 的高同伦全零。

所有八层因而共用一个唯一的映射同伦类及上述实际非交换基本群。原满八阶群的真几何固定图没有剩余十五阶群的固定点，不能接住有限维可缩源；它的2完备Borel扩张却含一个补群。这两点恰可同时成立，而不是把几何不动点、同伦不动点和首次非平凡族混为一谈。

---

原文中的文件名、复算命令和未改写的代码片段，以链接所指的原件目录及归档根为准。结论按正文给出的对象与假设解读。
