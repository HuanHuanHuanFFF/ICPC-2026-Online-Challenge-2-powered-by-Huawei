# 两个线性系的极小值为何不相容 / Incompatible minima of a pair of pencils

The objects are the explicitly specified pencils and direction or metric spaces. Statements about their complements, maps and obstructions retain the hypotheses of the reproduced argument.

[对象与记号 / notation](../model-and-notation.md) · [保留原件 / source](../../archive/competition/evidence/given-routes/net-mixed-minima-impossible.zh.md) · [证据所在目录 / artifacts](../../archive/competition/evidence/given-routes/)

沿用 `fixed-two-nets-uniform-metric-spectrum.tar.gz`（SHA-256 `698eed56746a2abf8a53c190a53b1375b2d7317cbfeea30dd48707b9786f08b8`）及双笔充要准则 `net-two-minima-crossratio.zh.md`（内容 Git `1fc232f6b41e64b1f1b15629bc8457699f2227cf`）。只用原01、03零和空间内的实形式、原支点除子与正内积。

**异型互斥。** 若正度量 $G$ 让某一支避 $[F]$ 的笔取到其个别最小 Lie 维数3，就不可能再让**任何一支**经过 $[F]$ 的笔取到其个别最小4。由已证全谱，此种度量下所有过点笔的 Lie 维数至少11；这里不声称11一定可达。反过来，只要某一过点笔达到4，其余全部避点笔就必满124251。这不是关于同时极小化全部笔的弱否定，而是对每一对异型笔都排除同达极小。

**证明。** 反设同时达到。以 $G$ 辨认交替型和反对称算子。令 $P$ 是3维代数对应的那支二维实笔，$X$ 是其与所给过点笔共有的非零算子。因 $P$ 避 $F$，$X$ 秩498。主包已证 $P$ 的 Lie 代数 $\mathfrak h\cong\mathfrak{so}(3)$ 按499维实自旋249作用。取 $Y\in P$ 垂直 $X$，再取 $Z\in\mathfrak h$ 垂直整个 $P$；这里用共轭不变的正迹内积。令 $R_Z$ 为绕 $Z$ 的半周转：其伴随在 $P$ 全取负，在 $V$ 上是一个正交对合（自旋为整数）。所以 $R_Z$ 逐条保 $P$ 中所有算子的核线。实参数射影线连通；不同特征号的两座实射影子空间不交，故所有核线统一落在 $R_Z$ 的某个 $\varepsilon$ 本征空间。

若 $\langle F,X\rangle$ 维数4，含 $\operatorname{im}(G^{-1}F)$ 的活动空间 $H$ 恰三维。$X$ 在全空间的谱为 $i\omega\{-249,\ldots,249\}$，其核线必在活动空间；余下只能是一张实二旋平面 $E_j$，$1\le j\le249$，速度 $j\omega$。于是 $H=\ker X\oplus E_j$，$H^\perp\subset K=\ker F$。$R_Z$ 把 $X$ 共轭到 $-X$，故保每个 $X^2$ 本征空间；在二维 $E_j$ 上它反对易非零转动，只能是反射，$\varepsilon$ 本征线恰一维。$R_Z$ 在 $\ker X$ 上则为已定的 $\varepsilon$。所以全部原核线向 $H$ 的正交投影，只能落在同一二维空间
$$L=\ker X\oplus E_j^{\varepsilon}.$$

原内蕴映射 $\phi$ 正是从参数轴取核线、投到 $V/K$。取 $P$ 为避点截面不会改变此映射。由于 $H^\perp\subset K$，它现经过 $L$；$\phi$ 非常值（实际度249），所以 $L\to V/K$ 为同构。再取绕 $X$ 的半周转 $R_X=\exp(\pi X/\omega)$。它在 $L$ 的两条线上分别为 $1,(-1)^j$，并保投影到 $H$ 的分解；另一方面在源笔上固定 $X$、令 $Y\mapsto-Y$，这在射影源轴是真正非恒同的反射。故 $R_X$ 使 $\phi$ 的这个非恒同源反射，搭配 $L\simeq V/K$ 上的某射影靶变换，形成 $\phi$ 的左右对称。此结论**不需要**误设 $R_X$ 作为空间变换本身保持 $F$。原 `SYMMETRIES.zh.md` 已从496个源分歧点的三个非退化协变量证明，其射影点集根本没有非恒同源射影对称。矛盾。

**同型的反差，还有一维可测。** 对两支过点笔，先前双笔准则在允许的每一对方向 $p,q$ 上还给完整极小度量族。$S=K^{\perp_G}$ 由唯一的两个实数 $c_p,c_q$ 决定，$G_S$ 任取三维正锥。余 $K$ 上两协向量在 $\langle v_p,v_q\rangle$ 正定定值后，余下495维的共同核正度量完全自由，维 $495\cdot496/2=122760$。两处正则的允许情形里两个行尺度受一条非退化等式，只余一个正尺度，故整族维数 **122766**，等于在正锥内余维1984。两相异临界点配对时两交叉值均零，两个正尺度真正独立，维数提高为 **122767**，余维1983。以上参数均唯一读回，495维共同核随 $(c_p,c_q)$ 成光滑向量束；底为可缩的 $\mathbb R^2$，故两个非空族实际上分别微分同胚相应维数的欧氏空间。它们没有给物理输入或建议度量；这里只比较冻结数学对象上共用度量的存在与自由度。

---

原文中的文件名、复算命令和未改写的代码片段，以链接所指的原件目录及归档根为准。结论按正文给出的对象与假设解读。
