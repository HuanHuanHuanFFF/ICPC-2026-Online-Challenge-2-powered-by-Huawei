# 有限方向族补空间的 Whitehead 模型 / A Whitehead model for finite direction complements

The objects are the explicitly specified pencils and direction or metric spaces. Statements about their complements, maps and obstructions retain the hypotheses of the reproduced argument.

[对象与记号 / notation](../model-and-notation.md) · [保留原件 / source](../../archive/competition/evidence/given-routes/net-finite-direction-whitehead-model.zh.md) · [证据所在目录 / artifacts](../../archive/competition/evidence/given-routes/)

只取已固定的01或03三型网；$T$ 是其同一原过点铅笔射影直线的任意**有限**方向子集，对象一律是所有正度量，并非输入、答卷、方向的选择方法或得分。设 $D_p$ 为在方向 $p$ 处取最小 Lie 维数4的闭度量族，$U_T=M\setminus\bigcup_{p\in T}D_p$。旧交比定理（Git `1fc232f6b41e64b1f1b15629bc8457699f2227cf`）已经给定：两方向是否能取同一极小度量；每个允许对，要么两端都正则，要么两端都临界。给允许的正则对标为红边、临界对标为蓝边。没有三交，即使三对方向**分别**都允许。

令 $n=991$。在 $(S^n)^T$ 内取每个坐标球，加所有红边的两个坐标球的整个乘积（其他坐标固定于基点），不取任何三因子胞；记作 $P_T$，空族时取一点。则
$$U_T\simeq P_T\;\vee\!\bigvee_{\text{蓝边}} S^{2n-1}.$$
因此正则相容边准确给出距底 $2n$ 的乘积胞，附着映射是两个标记球的Whitehead积；临界相容边在低一维给出自由楔入的球。特别在原名字的经线对偶基中，两个不同 $n$ 阶生成元之杯积非零恰好当两者构成红边，此时是该边的 $2n$ 阶单独整基（差取向号）。即使图含红三角，也绝不据此填入三因子胞。被排除的无限并不在结论内。

**证明。** 各 $D_p$ 是闭欧氏子流形，余维 $n+1$。前件 `c64bfe8319c2fc5b3ce7ff3155bfd441c3ea4136` 的局部坐标计算对任意正则允许对均给横截；临界允许对为余量一的干净交（Git `dfe01b730f8131ab686b96adac10bf42fb7e8ec4`）。每个交仍是整片欧氏空间。无三交使有限闭覆盖之紧支Mayer–Vietoris仅有单体、二体两列；单体列的非零阶与二体列的任一非零阶相差均超过1（两个二体阶虽相邻，却在同一列）。Alexander对偶因而给：每个方向一个 $H_n$ 整基，每个红边一个 $H_{2n}$ 整基，每个蓝边一个 $H_{2n-1}$ 整基，此外无约化同调。局部全维开球到整体的延零在每个二交的定向顶类上为单位，且无任何别的二交分量，故这些边的分量**逐个**都有原始局部代表。

对每个方向先选定一个同基点的定向经线球映射 $f_p:S^n\to U_T$。沿避开其他族的一般点可取得它。有限分层一般位置使 $U_T$ 为 $(n-1)$ 连通；Hurewicz同构从而把全部基点同伦类 $\pi_n$ 与这组具名 $H_n$ 整基对齐。

每条红边 $pq$，在一对交点附近取真正的法向球乘积映射 $S^n\times S^n\to U_T$；其顶基本类是对应红边分量的单位。给原点连一基点路并作同伦延拓，使其基点成为选定的共同基点。定向后两轴之类在 $H_n$ 分别是 $f_p,f_q$，故在 $\pi_n$ 也相等。沿余纤维包含 $S^n\vee S^n\hookrightarrow S^n\times S^n$ 把两轴的基点同伦延拓于整个产品；可使每条边的轴在公共球上**逐点等于**早已选定的 $f_p,f_q$。按边分别这样处理，便真能把所有局部产品粘成来自 $P_T$ 的一张连续映射，且不改变各顶类。蓝边则取前件局部悬挂分裂的球形顶类 $S^{2n-1}$，同样以路接到共同基点。组合映射整同调为同构：源的胞链只含所列低球、蓝球与红乘积顶胞，红顶胞的附着落在原低球楔而不经过蓝球。两边均单连通且有CW同伦型，故同调Whitehead定理证明所称等价。

这是对有限子族的一致数学描述，不把等价误作严格自然同胚，也无须不同子族间任意的局部经球选择能同时函子化。

---

原文中的文件名、复算命令和未改写的代码片段，以链接所指的原件目录及归档根为准。结论按正文给出的对象与假设解读。
