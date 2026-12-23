# 模二的幂时不变子空间的提升与相容 / Lifting invariant subspaces modulo powers of two

The object is the pair of integer matrices reconstructed from the fixed graph of twelve labelled words. Subspaces, complementary decompositions and compatible integral lifts have different moduli problems.

同一对整数矩阵的共同稳定秩六平面，模 2 有 803 个点，其中能升模 4 的有 7 个，能升模 8 的只剩 5 个。从 k≥3 起，模 2ᵏ 的平面总数一直是 2,560。这个稳定计数不是“每个点都可继续提升”：按文中层级，能与无穷提升相容的是整平面的约化。不要把遗忘稳定补后的单平面与带补直和分解混为同一个对象。

[对象与记号 / notation](../model-and-notation.md) · [保留原件 / source](../../archive/competition/evidence/given-routes/fixed-twelve-grassmann-all-levels.md) · [证据所在目录 / artifacts](../../archive/competition/evidence/given-routes/)

这不是把观测过的2560外推到后续模数。下述整切向Smith式和二次余项给出**全部** \(k\) 的严格结论。对象仍为固定12名图的 \(A,D\) 共同稳定的单个秩6直和子格（不要求稳定补），记 \(G_k=\mathcal G(\mathbb Z/2^k)\)。

\[
 |G_1|=803,\quad |G_2|=1200,\quad
 \boxed{|G_k|=2560\text{ 对所有 }k\ge3.}
\]
每个 \(k\ge4\)，由 \(G_{k+1}\) 在 \(G_k\) 中覆盖的点只有26个；由 \(G_{k+2}\) 覆盖的点更只有**十个**，它们全恰好来自真正的整数平面。因此 \(\varprojlim G_k\) 恰十个元素。常数项数不等于约化映射已成双射。

## 固定原图给了五对原点，每对的图方程没有更高项

据全局证书，能活到模8的二元子空间只来自五个原无不动点自同构 \(g=ab,c,ac,bc,abc\)。按原 \(g\) 的六个二元轨道各取一端，另一端在同一顺序下排列；这仅是给12维图矩阵记基。各坐标的原度在本对内相等，且 \(g\) 与实对称邻接对换，所以有整数块
\[
 A=\begin{pmatrix}X&Y\\Y&X\end{pmatrix},\qquad
 D=\begin{pmatrix}d&0\\0&d\end{pmatrix}.
\]
任意底层为该二元点的提升仍在同一个Grassmann图表，以6×6映射 \(R\) 表示。条件恰为
\[
 F(R)=(Y+XR-RX-RYR,\ dR-Rd)=0 .
\]
两张真正整数平面在此图恰为 \(R=\sigma I,\ \sigma=\pm1\)。展开 \(R=\sigma I+W\) 只余整线性项
\[
 T_\sigma W=((X-\sigma Y)W-W(X+\sigma Y),\ [d,W])
\]
与二次项 \((-WYW,0)\)。在全部36个未知原图坐标上，`tubes.py` 直接对 \(72\times36\) 整矩阵做幺模Smith消元；两号给同一表（转置也解释两号的秩因素）。

|原 \(g\)|非平凡整Smith因子（余数全为1）|每张真正平面的高层加法差集 \(K_g\)|
|---|---|---|
|\(ab\)|10个2|\((\mathbb Z/2)^{10}\)|
|\(c,ac\)|4个2、1个4|\((\mathbb Z/2)^4\oplus\mathbb Z/4\)|
|\(bc,abc\)|2个2、2个4|\((\mathbb Z/2)^2\oplus(\mathbb Z/4)^2\)|

## 从有限核验到任意阶：整线性项严格快于误差

令 \(v_2(W)\) 是全部矩阵元的最小二进赋值。若最大Smith因子是 \(2^e\)（此处 \(e\le2\)），由全列秩Smith正规形对非零整矩阵有
\[
 v_2(T_\sigma W)\le v_2(W)+e.
\]
计算仅用于下列有限起点：对五个原点，把原精确图方程逐层消元到模32，全部解都已与两个符号中**唯一一个**相同模8；在模16也已与唯一一个符号相同模4。各层每点的所有提升由一次二元线性方程给全，逐项表及与最近整点的同余精度列于 `tubes.json`。其余二元点已在全局证书中由模8排尽。

任取 \(k\ge5\) 的实际解，故可写 \(R=\sigma I+W\)，\(t=v_2(W)\ge3\)。若 \(t<k-e\)，上述界给 \(v_2(T_\sigma W)\le t+e<\min(k,2t)\)，而二次项每一元都被 \(2^{2t}\) 整除，原方程不可能模 \(2^k\) 为零。故 \(t\ge k-e\)，二次项便全被 \(2^k\) 整除。反向，任一 \(W\in\ker(T_\sigma\bmod2^k)\) 也因Smith界有 \(v_2(W)\ge k-e\)，所以确为原图的解。对 \(k=4\) 不必用上述严格不等式：已知每个解的 \(t\ge2\)，二次项直接消失；反向同理。由此从模16起，两个符号的集合互斥，且在每个符号附近有**严格相等**而不只是同阶近似：
\[
 \{R\text{ 为这一符号附近的解}\}
   =\sigma I+\ker(T_\sigma\bmod2^k).
\]

右侧加法核分别同构于表中的 \(K_g\)，因为每个因子 \(2^j\) 的坐标恰为 \(2^{k-j}s,\ s\bmod2^j\)。故各层总数
\[
 2\cdot1024+2\cdot2\cdot64+2\cdot2\cdot64=2560 .
\]
模8本身由全局有限证书也是2560；不需假设该层也有相同的互斥线性分块。

从 \(k+1\) 约化到 \(k\)，同一整Smith坐标中的 \(s\) 变成 \(2s\bmod 2^j\)，因为原系数是 \(2^{k+1-j}s\)。故一层之像的总大小为 \(2\cdot1+4\cdot2+4\cdot4=26\)；两层之像因每个因子至多4，恰为十个线性核原点，即十个真整平面。对每一 \(k\ge4\)，2560点中恰有320个与最近符号只同余到 \(2^{k-2}\)、2230个同余到 \(2^{k-1}\) 但模 \(2^k\) 不同、十个模 \(2^k\) 就是真整平面。这里“同余精度”指图坐标在原Grassmann图表中的同余，并非任务近似量。

原件仍为 `fixed-native-score-move-transport.tar.gz`（SHA-256 `587ac4bb123d9a33960411b85d2ed82affd12959205085c228816d8f2c4fa297`），只读取12标签与18边。`python tubes.py 原包路径` 的完整JSON可逐字复算；`smith_fast.py` 只作整数初等动作。此前的全803点独立穷核与本篇五个真实纤维的有界入口证互补；对所有后续 \(k\) 的结论靠上述赋值证明，不靠外推。未生成比赛输入、答案、路径或评分。

---

原文中的文件名、复算命令和未改写的代码片段，以链接所指的原件目录及归档根为准。结论按正文给出的对象与假设解读。
