# 两个整反射算子的等距中心化子 / Integral isometry centralizers of two reflection operators

The evidence is about curves and integral operators derived from the two explicit rooted trees. The data defining these objects are retained; numerical scheduling attributes discarded by the construction are not conclusions about this geometry.

从两张有明确包含关系的窗表取 Hasse 树，再取整数反射算子，得到的整等距中心化群分别为 C₂ × ℤ²、C₂ × ℤ³。有关稠密性的叙述针对代数环面；Zariski 稠密与在整离散群中有限指数是不同结论。原来的排程费用没有进入这些方程。

[对象与记号 / notation](../model-and-notation.md) · [保留原件 / source](../../archive/competition/evidence/given-routes/fixed-comb-integral-isometries.md) · [证据所在目录 / artifacts](../../archive/competition/evidence/given-routes/)

仍是原33、41窗包含树的格 \(V_{\mathbb Z}\)、\(G=2I-A\) 及双着色反射积 \(C\)；没有增加可调图权。此处在**已给原整格**上研究
\[
 Z_G(C)=\{H\in\mathrm{GL}(V_{\mathbb Z}):H^tGH=G,\ HC=CH\}.
\]
结论分别为
\[
 Z_G(C)\ \cong\ C_2\times\mathbb Z^2,\qquad
 Z_G(C)\ \cong\ C_2\times\mathbb Z^3.
\]
扭元都只有原坐标的 \(I,-I\)。然而在主不可约有理分量上，\(C\) 自己生成的循环群之**Zariski闭包**已经是维16、19的整座范数一环面。稠密指代数几何而非通常欧氏稠密；且只称主环面，不把41树有限相位所在的另一个圆环算进去。

## 从实几何到整群，自由秩为什么只看扩张对数

令 \(K=\mathbb Q(\lambda)\) 取主非圆分根，\(F=\mathbb Q(\lambda+\lambda^{-1})\)。主文给 \([F:\mathbb Q]=n=16,19\)，全实；\(K/F\) 二次。由各个 \(u-2\) 的位置，\(K\) 的实嵌入数 \(2r\)、复嵌入对数 \(n-r\)，其中 \(r=2,3\)。因 \(C\) 的所有有理不可约因子互异且各一次，其原自然模在每一因子上恰一维（按该数域计），故所有有理对换自同态的**代数**就是这些域的直积：\(K\)、一份 \(\mathbb Q\)、41树再一份 \(\mathbb Q(\zeta_3)\)。

原 \(G\) 的非退化性在主文由顺序主子式直接得出，\(C\) 是其等距，故 \(G\) 伴随把 \(C\) 换成 \(C^{-1}\)；对换代数每个元素都是 \(C\) 的有理多项式，伴随遂在其上就是 \(\lambda\mapsto\lambda^{-1}\) 的逐因子乘法对合。在主域中是不平凡的 \(K/F\) 共轭。要求格等距，恰把各乘子取为范数一（有理实标量上为平方等于1；可选三次根域上为复共轭范数一）。

保原格的所有乘子是这些域中一个满秩序 \(\mathcal O\) 的单位：\(\mathcal O=\{a:aV_{\mathbb Z}\subseteq V_{\mathbb Z}\}\)。它包含以无重特征式给出的 \(\mathbb Z[C]\)，是整矩阵格的交，故是满秩有限指数子格，并包含 \(m\mathcal O_{\max}\) 对某个 \(m>0\)。此处 \(\mathcal O_{\max}\) 是所有整数环的直积；每个乘子由整数矩阵特征式可知代数整，故 \(\mathcal O\subset\mathcal O_{\max}\)。所有最大序中 \(1\bmod m\mathcal O_{\max}\) 的单位及其逆都落回 \(\mathcal O\)，该子群在最大序单位中指数有限。再与范数一条件相交，**原格等距群**与最大序范数一单位群仍有公共有限指数子群。这一步保留了秩，却不能保留扭元，所以下节另验。

按Dirichlet单位定理，\(\mathcal O_K^\times\) 的自由秩 \(2r+(n-r)-1=n+r-1\)，\(\mathcal O_F^\times\) 的自由秩 \(n-1\)。范数的像包含 \(\mathcal O_F^\times\) 的所有平方（将 \(F\) 中单位原样放入 \(K\)），所以其秩恰 \(n-1\)。主范数核自由秩因而恰 \(r\)。两个小因子都不多贡献自由秩；因此得到所述2、3，而不是16、19，亦不等于矩阵的阶数。

## 为何原整格不允许独立的有限相位

因 \(K\) 至少有一个实嵌入，其中根单位只有±1。小实块也只许±1；可选三次根块则有六个 \(\pm\zeta_3^j\)。有理对换代数中的有限阶候选恰分别4与24个。不能把有理直积分解直接当成原整格的直和分解。记 \(F_s(z)\) 是主文的主因子，\(P_-\) 是 \(-1\) 的有理投影，\(P_3\) 是可有的三次根投影。因为 \(F_s(-1)=3\) 且 \(\Phi_3(-1)=1\)，
\[
 P_-=F_s(C)\Phi_3(C)/3
\]
（33树省略 \(\Phi_3\)）。对于41树，写 \(b(z)=F_s(z)(z+1)\)，求唯一的次数小于2、有理系数 \(h\) 使 \(b h\equiv1\bmod\Phi_3\)，则 \(P_3=b(C)h(C)\)，33树置零。两投影可在原坐标检查平方等于自身及其对应因子确消灭。对所有分量的有限相位逐个代入
\[
 mI+(a-m)P_-+(b'C^j-mI)P_3,\quad
 m,a,b'\in\{-1,1\},\ j=0,1,2 .
\]
33树略最后项及重复。得到原格矩阵所有条目公分母频数为
\[
 \begin{array}{c|rrrr}
 &1&3&11&33\\\hline
 33\text{树}&2&2&0&0\\
 41\text{树}&2&2&10&10
 \end{array}
\]
这是真原坐标的有理矩阵检验，非只由多项式既约因子间的结式推想某种粘合一定发生。惟二分母1就是 \(\pm I\)。等距中心化群本已交换，结合有限生成与自由秩即得开头的抽象群同构。本稿没有声称指定某两三份基单位或某根必为整格单位群的本原生成元。

## 稠密却无限指数

主域上的范数一环面为 \(\mathrm{Res}_{F/\mathbb Q}\mathrm{Res}^{1}_{K/F}\mathbb G_m\)。在实数上是 \(r\) 份 \(\mathbb R^\times\) 和 \(n-r\) 份圆群；在代数闭域分裂为 \(n\) 维乘法环面，\(C\) 的坐标正好是主文的每个互反根对各取一根。不存在非平凡整单项式为根单位的乘积关系，故任何正次幂仍乘法独立。直接证明Zariski稠密：设一个非零Laurent多项式在全部幂点上为零，把它各个不同指数读在 \(C\) 上，得到两两不同的非零值；取足够多连续幂次，就得到可逆的Vandermonde系数阵，迫每个原系数为零，矛盾。这里不借用关于任意动态模型的泛性论证。

因原整等距中心化群的自由秩2/3，循环群 \(\langle C\rangle\) 在它里面的指数却是无穷。这同时说明“无代数乘法关系”“在代数环面里稠密”和“生成全部整数等距的有限指数子群”是三个不同命题。

同源及数值证书见 `TWO-TREES.zh.md`、`verify.py` 及 `exact.json`。所得群是原窗包含几何的对称，不是任务重排或求解群。

独立等距整格纸审另核了以导子同余单位取公共有限指数群、范数像含平方、有限阶小因子和主环面稠密这四项量词；分母数字以直接原坐标证书为准。

---

原文中的文件名、复算命令和未改写的代码片段，以链接所指的原件目录及归档根为准。结论按正文给出的对象与假设解读。
