# 秩分层上的环绕类 / Linking classes on rank strata

The objects are the explicitly specified pencils and direction or metric spaces. Statements about their complements, maps and obstructions retain the hypotheses of the reproduced argument.

[对象与记号 / notation](../model-and-notation.md) · [保留原件 / source](../../archive/competition/evidence/given-routes/net-through-strata-linking.zh.md) · [证据所在目录 / artifacts](../../archive/competition/evidence/given-routes/)

这是 `fixed-two-nets-uniform-metric-spectrum.tar.gz` （29,235 B，SHA-256 `698eed56746a2abf8a53c190a53b1375b2d7317cbfeea30dd48707b9786f08b8`）的纯拓扑附记，不需要任何新的数值输入。

固定原01或03三型网的一支**特定的**实过点笔 $P=\langle F,M\rangle$，设 $\mathcal P=\mathrm{SPD}(V)\cong\mathbb R^m$，$m=124750$。沿用前件：$K=\ker F$ 维497，$M|K$ 的根一维，$\ker M$ 不在 $K$；对 $G\in\mathcal P$，被动空间 $E_G$ 是 $K$ 中最大的 $G^{-1}M$ 不变子空间，亦即包含 $\operatorname{im}(G^{-1}F)$ 的最小 $G^{-1}M$ 不变空间的 $G$ 正交补，$\dim E_G$ 是 $0,2,\ldots,496$ 之一。

**结论。** 对每个 $1\le k\le248$，令 $D_{\ge k}=\{G:\dim E_G\ge2k\}$。$\mathcal P\setminus D_{\ge k}$ 在 $4k-2$ 次及以下均联通，且
$$\pi_{4k-1}(\mathcal P\setminus D_{\ge k})\simeq H_{4k-1}(\mathcal P\setminus D_{\ge k};\mathbb Z)\simeq\mathbb Z.$$
所以单支过点笔的全转动度量空间首次在 **3次** 出现非零同伦群，恰一个整数；单支避点笔的首次却在 **124247次**（后者的整个好空间曾证同伦一个球）。两个“几乎每一度量都满”的结论隐藏了完全不同的拓扑。此附记**不**把相同的3次结论套给所有过点笔的不可数交。

**证明。** 前件给 $D_{\ge k}$ 精确余维 $4k$。它在正锥内是闭半代数集：可在紧 $\operatorname{Gr}(2k,K)$ 上取一个被动还原面并投影；极限 $G$ 正定时 $G^{-1}M$ 在 $K$ 内的不变零方向不可能出现，故相应限制仍非退化。

其顶层 $D_{=k}$ 上 $E=E_G$ 唯一且在常秩条件下光滑可取（有限个 $C^j\operatorname{im}(G^{-1}F)$ 的张成在常秩图上光滑，$C=G^{-1}M$）。$E$ 为 $M|_K$ 的辛 $2k$ 面，而 $U=E^{\perp_M}$ 固定，$G$ 正是 $G_E\oplus G_U$；其中 $G_E$ 任意正定，$G_U$ 必让 $U$ 上的限制笔无被动块，即生成全部转动代数。反之这些数据逐项给 $D_{=k}$，无额外配对条件。

写 $K=H\oplus r$，$r$ 为 $M|_K$ 的根，$H$ 为496维辛空间。辛 $E\subset K$ 必将同构地投到 $H$ 中的辛面 $E_H$，$E$ 恰是 $E_H\to r$ 的一张图。所以这些 $E$ 的底为向量束 $\operatorname{Hom}(E_H,r)$，盖在辛齐性空间 $\mathrm{Sp}(H)/(\mathrm{Sp}(E_H)\times\mathrm{Sp}(E_H^{\perp}))$ 上。作用群和稳定子均连通，底连通可定向；$E_H$ 固有辛定向也使该向量纤维可定向（$r$ 固定且可任择一次定向）。在底上，上述度量纤维是非空、连通开集 $\mathrm{SPD}(E)\times\mathrm{Good}(U)$：$U$ 的限制仍是同一三维移动块加若干偶辛块型，局部取辛标架即局部平凡；对这支小笔固定坏集余维至少4，故好集路径连通，最末 $\dim U=3$ 时全好。$E$ 的辛定向及从固定 $V$ 得到的 $U$ 定向保证对称平方的两层度量纤维一致可定向。因此 $D_{=k}$ 为连通可定向光滑 $(m-4k)$ 维流形。

其余 $D_{\ge k+1}$ 维数至多 $m-4k-4$，末层时是空集。紧支整上同调的开闭长正合因此给
$$H_c^{m-4k}(D_{\ge k};\mathbb Z)\cong H_c^{m-4k}(D_{=k};\mathbb Z)=\mathbb Z.$$
一点紧化的 Alexander 对偶给补空间 $H_{4k-1}=\mathbb Z$。闭半代数集分层后的一般位置迫所有 $i\le4k-2$ 的球映射在补内填盘，故 Hurewicz 同构给所称首个同伦群。证明只涉及固定原笔与正度量锥。

---

原文中的文件名、复算命令和未改写的代码片段，以链接所指的原件目录及归档根为准。结论按正文给出的对象与假设解读。
