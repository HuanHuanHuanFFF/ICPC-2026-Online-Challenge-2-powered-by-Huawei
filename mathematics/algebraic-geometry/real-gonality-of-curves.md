# 无实点曲线的实映射次数 / Real gonality of curves without real points

The evidence is about curves and integral operators derived from the two explicit rooted trees. The data defining these objects are retained; numerical scheduling attributes discarded by the construction are not conclusions about this geometry.

[对象与记号 / notation](../model-and-notation.md) · [保留原件 / source](../../archive/competition/evidence/given-routes/fixed-comb-real-gonality.md) · [证据所在目录 / artifacts](../../archive/competition/evidence/given-routes/)

本页只补 `REAL-FORMS.zh.md` 中一个必要区别：“复数上唯一的最小笔”不必成为到**实射影直线**的同次数映射。无实点本身也不能判定最小实次数。

设三条ζ曲线及其全部实形式如前。对于33树的8个实形式，\(\beta(t)=-1/t\) 的两种均无实点，且到 \(\mathbb R\mathbb P^1\) 的最小实代数映射次数**恰12**；其余六种，不论有无实点，最小实次数都为6。41树的四种实形式、直积的四种实形式则均保留2178、6534。这里“到实射影直线”指在 \(\mathbb R\) 上定义的 \(X\to\mathbb P^1_{\mathbb R}\)，不是只在实点集合间给连续函数。

原六次复笔的基轴实结构是 \(t\mapsto\beta(\bar t)\)。它在 \(\beta=1,1/t,-t\) 各情形有实点，故对应的光滑实圆锥是分裂的、与 \(\mathbb P^1_\mathbb R\) 同构。原复笔就能在实数上用同一次数实现，唯一性也跟随。41树和直积允许的两个 \(\beta\) 皆属此类。反之 \(\beta=-1/t\) 的圆锥 \(Q\) 没有实点，与 \(\mathbb P^1_\mathbb R\) 不同构；纵使给源的 \(y\) 再加奇/偶两种扭转，基轴的这件事不变。

在33树上，`NO-MAPS.zh.md` 的中间域亏格界给：若一个复直线函数不是 \(t\) 的有理函数，度数至少 \(\frac14\min(6\cdot2^{17},\,2\cdot3^{16})=196\,608\)，远大于12。故任一至多12次的实映射若存在，都须先经上述实圆锥 \(Q\) 下降（复因子分解唯一，实共轭因此保持因子）。到分裂实轴不能再取一次：这将给 \(Q\simeq\mathbb P^1_\mathbb R\)。但任何光滑实圆锥都可嵌为实射影平面中的二次曲线；从任一实平面点作投射，对这里的无实点圆锥总是一个无基点2次实映射。合成正好给12次。两个无实点扭曲遂都达到这一严格翻倍。

更精确，模去实靶Möbius变换，**每个**这类12次实笔的参数空间是整个 \(\mathbb R\mathbb P^2\)，不只已知若干例。因为 \(Q_\mathbb C\cong\mathbb P^1_\mathbb C\)，其任一度2实线丛都与平面截线丛 \(\mathcal O_Q(1)\) 同构：二者的商在复数上平凡，复的一维平凡化空间有非零实截面（实下降），故实上也平凡。\(\mathcal O_Q(1)\) 的所有全局截面就是三个平面线性形式。一个无基点的实二维子空间于是恰为过一实中心的直线束；中心可取全部实平面点，因为 \(Q\) 没有实点。不同中心给不同的原实笔。这里未按源的有限自同构再商一次。

因此同一条复曲线中，既有**无实点却仍具唯一六次实笔**的扭曲，也有**无实点、六次实笔消失且十二次实笔成整个实射影平面**的扭曲。结论来自原格的ζ曲线及其唯一基轴，不涉及新物理实例。

---

原文中的文件名、复算命令和未改写的代码片段，以链接所指的原件目录及归档根为准。结论按正文给出的对象与假设解读。
