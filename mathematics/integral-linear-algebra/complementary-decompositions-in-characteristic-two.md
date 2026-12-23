# 特征二中的互补不变直和分解 / Complementary decompositions in characteristic two

The object is the pair of integer matrices reconstructed from the fixed graph of twelve labelled words. Subspaces, complementary decompositions and compatible integral lifts have different moduli problems.

[对象与记号 / notation](../model-and-notation.md) · [保留原件 / source](../../archive/competition/evidence/given-routes/fixed-twelve-matrix-mod-two.md) · [证据所在目录 / artifacts](../../archive/competition/evidence/given-routes/)

## 1. 14参数不是从6个特征空间逐个约化得来

以下所有线性代数在二元域作。将12个原坐标按名对 \(AF,BE,CD\) 分三组，各组再按两原层排布。对每对名字用“\(s=e_1+e_2,\ t=e_1\)”作名基，两层的标准基不改。设
\[
 K=\begin{pmatrix}0&1\\1&0\end{pmatrix},\quad
 T=\begin{pmatrix}K&0\\0&K\end{pmatrix},\quad
 P=\begin{pmatrix}0&I\\0&0\end{pmatrix},\quad E=\langle I,K\rangle.
\]
这里 \(P\) 是二名间的全一相连，层仍实名不变；\(T\) 是原图同名跨层。对任意2阶矩阵 \(h\)，写 \(\delta h=Kh+hK\)，则 \(\ker\delta=\operatorname{im}\delta=E\)，\(\delta^2=0\)。\(E\) 与对偶数代数 \(\mathbb F_2[\epsilon]/(\epsilon^2)\) 同构。

按三组读原邻接、度矩阵：
\[
 A=\begin{pmatrix}T&I&0\\ I&T&P\\0&P&T\end{pmatrix},\qquad D=\operatorname{diag}(0,0,I).
\]
所以对换矩阵只能形如
\[
 S=\begin{pmatrix}X&Y&0\\Z&W&0\\0&0&V\end{pmatrix}.
\]
令 \(\partial h=Th+hT\)，它在每个子块上逐个作用为 \(\delta\)。余下的共同对换方程完全等价于
\[
 Z=Y+\partial X,\quad W=X+\partial Y,\quad
 YP=PZ=0,\quad WP=PV,\quad PW=VP,\quad \partial V=0 .
\]
例如左上2×2组的另两式跟随前两式和 \(\partial^2=0\)。由 \(YP=0\) 得 \(Y_{11}=Y_{21}=0\)；其余式按块给 \(X_{21}=V_{21}=0,\ V_{11}=X_{22},\ V_{22}=X_{11},\ Y_{22}=\delta X_{22}=0\)，末步因 \(V\) 对换 \(T\)。故把参数写成 \(x,z,Q\in E,\ N,J\in M_2(\mathbb F_2)\)，有且仅有
\[
 X=\begin{pmatrix}x&N\\0&z\end{pmatrix},\quad
 Y=\begin{pmatrix}0&J\\0&0\end{pmatrix},\quad
 Z=\begin{pmatrix}0&J+\delta N\\0&0\end{pmatrix},\quad
 W=\begin{pmatrix}x&N+\delta J\\0&z\end{pmatrix},\quad
 V=\begin{pmatrix}z&Q\\0&x\end{pmatrix}.
\]
合计14个参数。此处给出正反两向，不把“肉眼看出的对称性”当成所有解。

## 2. 全部非平凡直和如何同时计数

投影到 \((x,z)\) 是到 \(E\times E\) 的满代数同态，其核 \(N_0\) 由 \(N,J,Q\) 张成，维10、平方为零：其中每个块的非零部分都只从名基的次项到首项。由于 \(E\) 的幂等元只有0、\(I\)，\(S^2=S\) 的对角对只能是 \((0,0),(I,I),(I,0),(0,I)\)。前二情形的 \(S\) 只有0或恒等。令 \(e\) 为对角对 \((I,0)\) 且其他参数为零的投影，\(f=I-e\)。对任意 \(\nu\in N_0\)，\(e\nu+\nu e=\nu\)，对 \(f\) 同样；所以 \(e+\nu,\ f+\nu\) 全是幂等元。两类各 \(2^{10}\) 个，一共有2048个非平凡投影。

设 \(U=e\mathbb F_2^{12},\ W=f\mathbb F_2^{12}\)。各自在前二组取名首或次、在末组反过来，因此皆为6维。以 \(B_1\) 记上述整个对换代数，则
\[
 eB_1e\simeq E,\quad fB_1f\simeq E,\quad
 \dim eB_1f=8,\quad\dim fB_1e=2 .
\]
前二组的 \(N,J\) 给从 \(W\) 到 \(U\) 的8维方向，最后一组的 \(Q\) 给反方向2维。任何相反方向映射的复合为零。因两个自同态代数均为局部对偶数环，\(U,W\) 都不可继续拆成直和；二者亦不同构，不然两个反向映射可复合出恒等而非零。有理六个简单块的模二退化不能逐块照搬。

具体地，写 \(\nu=p+q,\ p\in eB_1f,\ q\in fB_1e\)，故 \(pq=qp=0\)。在 \(U\oplus W\) 的坐标，\(e+\nu\) 的像是 \(q:U\to W\) 的图像，核是 \(p:W\to U\) 的图像。因此有四个第一类子空间、256个第二类，交叉取任意一对子空间均互补；两类内部不会互为补。彼此不同的直和项子空间恰260个，非平凡无序拆法恰 \(4\cdot256=1024\)。投影与其补各记一回的计数 \(2048/2\) 给同一结论。

**全部不正交。** 原图的名/层标准点积在 \((s,t)\) 基中的名Gram为 \(\left(\begin{smallmatrix}0&1\\1&1\end{smallmatrix}\right)\)，两层仍取单位阵。相应伴随在对角对 \((x,z)\) 上作用为交换两项并分别转置；\(E\) 内转置为恒等。因此每个非平凡幂等元与其伴随不同。原点积非退化，若一个共同直和的两项正交，其沿两项的投影必自伴，矛盾。作为额外的逐项原坐标证书，1024种分解在两6维原点积限制秩（不记次序）上为 \((1,2):256,\ (2,2):256,\ (2,4):512\)，并不是两个全迷向空间。`modular.py` 同时直接解144变量的交换方程、独立对换14参数模型、检查2048个投影及其全部像；不枚举任何任务词。

## 3. 一层都不能提升

整数一次对换子 \(B\) 是 \(\mathbb Z[\Gamma]\) 的像，见主文。它在二元域的实际矩阵像是非零交换局部环：群代数 \(\mathbb F_2[C_2^3]\) 的增广理想由三个平方零的生成元组成，是幂零极大理想；非零商仍局部。故 \(B\bmod2\) 只有0、\(I\) 两个幂等元。主文交换方程的Smith元只有1和2，给出任意 \(k\ge2\) 时，\(\mathbb Z/2^k\) 的所有共同对换矩阵约化到模2，恰只有 \(B\bmod2\)；**非平凡模二投影连作为普通对换矩阵也不能提升到模四**。模 \(2^k\) 上一个幂等矩阵若模2归零，重复取平方迫使全部系数被任意二次幂整除，所以它就是零；若模2为恒等则用补投影。在2进整数环上用分离性，同一证明成立；整数情况由自然嵌入跟随。由此模二的1024种分解都消失，并非整格过去另有一个这里未数到的分解。

---

原文中的文件名、复算命令和未改写的代码片段，以链接所指的原件目录及归档根为准。结论按正文给出的对象与假设解读。
