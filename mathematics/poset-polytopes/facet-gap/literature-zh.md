# 文献、依赖与优先权：order polytope / chain polytope 的 facet gap

检索与版本核对日期：**2026-12-26**。本页说明能以什么证据评价本项目，与[英文论文](paper.pdf)和[中文证明导读](research-zh.md)配套。有关他人工作的 DOI 均不指代我们的独立研究说明。

## 原主张、版本及勘误

- B. Bhandari、D. Cunningham、G. Morrell、S. Oh、P. Smith，[arXiv:2405.17646](https://arxiv.org/abs/2405.17646)，2024-05-27；提交历史只列 v1。[§2 文本](https://arxiv.org/html/2405.17646v1#S2) 的 Definition 7、Theorem 10 及其之前的计数将任何 inclusion-maximal antichain 当成可以计数全部极大链的横截集；上界证明将 U 改写成 c−|A|。这正是反例的目标，不只是以“maximal”或“maximum”的译名之争。
- 正式版 [*Gap Between the Number of Facets of the Two Poset Polytopes*, Annals of Combinatorics, DOI 10.1007/s00026-025-00776-9](https://doi.org/10.1007/s00026-025-00776-9)。出版社检索内容确认正式版 Theorem 10 仍为上述两侧界。记录为 2025-03-12 投稿、07-13 接收、08-01 在线发表；[Crossmark](https://crossmark.crossref.org/dialog/?doi=10.1007%2Fs00026-025-00776-9) 此次检查显示条目当前且未列更正。部分直连工具未获得完整的正式版正文；证明逐段核查以公开预印本为依据，核对出版社可检索的对应段落，不将其说成全文版本逐字比对。
- [Texas State University 的学生成果记录](https://www.math.txst.edu/programs-degrees/phd/math-ed-phd/student-publications.html)、[Oh 的机构成果页](https://faculty.txst.edu/profile/1922575/activity/scholarly-creative)和[Cunningham 的机构成果页](https://faculty.txst.edu/profile/2472025/activity/scholarly-creative)可溯源到本篇文章；并未发现其中公告同一勘误。没有询问原作者，不能判断私下是否已经知悉。

## 先行文献与依赖关系

| 原始来源 | 本次核实到的关系 |
|---|---|
| R. Stanley, [*Two poset polytopes*](https://math.mit.edu/~rstan/pubs/pubfiles/66.pdf), 1986 | 两种多面体的定义与不可约面约束，给出本文 facet 计数的经典基础。 |
| T. Hibi、N. Li, [arXiv:1208.4029](https://arxiv.org/abs/1208.4029), [Math. Scand. 118 (2016)](https://doi.org/10.7146/math.scand.a-23291) | Lemma 1.1 给 facet 数，Corollary 1.2 给 Δ≥0；Theorems 1.3、2.1 刻画零差及整仿射等价。固定反链上的上界不是他们的主张。 |
| X. Fang、G. Fourier, [arXiv:1508.02232v2](https://arxiv.org/abs/1508.02232v2), [*European J. Combin.* (2016)](https://doi.org/10.1016/j.ejc.2016.06.007) | Marked chain-order polytopes 的 Proposition 4.5、Corollary 4.6 是后续全局局部公式的直接先行结果。 |
| G. Fourier, [arXiv:2608.19989v1](https://arxiv.org/abs/2608.19989v1), 2026-08-20 | Theorem 2.1 的精确公式按全偏序各顶点的下行途径数和增广上覆盖数计权；Remark 2.2 给出对偶形式。Corollary 3.1 包括 gap=2 的星元素类型。该文明确衔接此前三个问题，并追溯 Fang–Fourier。八点见证当然也能由该公式算出 Δ；不意味着论文已针对这个**标记反链**给出反例、最小性或分类。 |
| G. Fourier, [arXiv:2609.23629v2](https://arxiv.org/abs/2609.23629v2), v1 2026-09-20、v2 10-29 | 研究 Hibi–Li 的面数比较及其推广，引用了 Bhandari 等人；在检查的文本中未定位到对 Theorem 10 这条反链右界的直接更正。 |
| D. Goel, [arXiv:2610.40703v4](https://arxiv.org/abs/2610.40703v4), 2026-10-28 初版、11-17 第四版 | 对面数提出另一方向的结果；Table 1 仍将 Bhandari Theorem 10 列为既有 facet bounds。不是针对漏链的最小反例或修正。上述三份 2026 工作均以核实到的预印本版本引用，未由 arXiv 编号推断期刊接受或评审状态。 |
| S. Földes、R. Woodroofe, [arXiv:1109.5705](https://arxiv.org/abs/1109.5705)，[期刊 DOI](https://doi.org/10.1007/s11083-012-9248-2) | antichain cutset（每条极大链恰交一点）是已知概念。其强连通偏序条件下的层集刻画不能套用到所有纯偏序。 |
| I. Ahmad、G. Fourier、M. Joswig, [arXiv:2309.01626v2](https://arxiv.org/abs/2309.01626v2) | §5 的面数计算及特殊 maximal ranked posets，不是全体普通有限偏序的反链右界普查。 |
| J. W. Moon、L. Moser, [*On cliques in graphs*](https://doi.org/10.1007/BF02760024), 1965 | 极大团数上界给任意 n 点偏序极大链数 ≤ 3^(n/3)，故给缺陷增长的上限；本研究用序和构造在纯、宽度三和最大见证的限制下匹配其量级。 |
| G. Brinkmann、B. D. McKay, [*Posets on up to 16 points*](https://doi.org/10.1023/A:1016543307592)，[McKay 的 Hasse 数据库](https://users.cecs.anu.edu.au/~bdm/data/digraphs.html) | 非同构偏序是既有数据；本研究只主张对该不等式的独立判定、见证交叉对照与特定分类。另行证明并检验了逐层完备性，不把数据库总数当成唯一依据。 |

## 查询与判读口径

检索精确题名、DOI、五位作者姓名和机构条目，并结合 “Theorem 10 / crossing number / counterexample / correction / erratum / missed maximal chains / maximal antichain / antichain cutset / maximal chain transversal / maximal cutset / facet gap / marked poset / order and chain polytopes” 等词；查原论文、作者公开研究记录、相关论文的引用与参考文献，以及 arXiv 版本历史和 Crossmark。另检索含 Bhandari、Theorem 10 的数学论坛、arXiv、出版社与一般网页；命中同一项目的公开页面不计独立先行成果。核实 *any maximal antichain* 的量词、定理编号以及预印本/出版社的匹配；核查后续论文的文本，而非只据标题相似性推断。

这不是系统综述或所有数据库的完整引文分析。未穷尽无法全文检索的出版物、未公开纠错、其他语言和不同表述的研究；未从订阅数据库取得独立完整检索导出。公开索引可能滞后，因此写作中只说“在上述范围内截至此日未找到”，不写“世界首次”。

## 哪些是新贡献，哪些不是？

1. **已有结果：** facet 通式、Δ 非负/零差分类、精确局部公式、gap=2 的星结构分类、cutset 概念和极大团上界。
2. **直接推论／独立重算：** 从 Stanley 计数得到 Δ=c−K；比较图极大团上界给出增长阶的上半。八点反例及 U+M 的初步修正已在[项目先前档案](../../../notes/poset-facet-gap.md)中，不是本轮新发现。多模型先前报告的枚举数，对本轮而言是**独立复核**。
3. **有证据支持、未确认优先权的新增贡献：** 旁路加性损失和双侧修正；不依赖普查的八点与七边下限；所有最小反例的五族形态及逐型同构证书；固定 U=1 的锋利规模公式、宽二局部信息不可能性、宽三纯例的指数级缺陷；诱导非遗传与 105 个九点诱导极小例。其他理论可能提供替代证明；未声称它们与广义 marked poset 文献中任何表述都独立。
4. **依赖性：** 对原论文 Remark 11、Theorems 12、14 与 Questions 15–17 的检查不支持“后半篇全部失效”。本研究并非对所有后续文章的独立正确性审计。

## 是否值得投稿？

这不再只是对一句话的文字修订：有一个已发表断言可手验的反例、一个不靠普查的最小性证明，以及可独立复算的分类和极值结论。作为带公开证据的预印本或研究说明有实质内容；作为数学期刊短文，有理由考虑，但不能预测录用或将其称为原期刊勘误。若只作勘误沟通，首选前四节和一幅图，将九点数据与完整模板放到补充材料。

建议下一步先让一位未参与的偏序/多面体研究者审读切割公式、全模板穷尽与 U=1 的下界，并请作者核实有无未公开修正；在此之前不宜强调首创。之后可按本人意愿将固定源版和复现包做 Zenodo 快照（适合保存证据，不等于同行评议），或在核对目标平台署名/AI披露及提交要求后准备 arXiv 短文。这里仅做适用性判断：**没有联系作者、没有留言或投稿、没有注册 DOI、没有向 Zenodo 或 arXiv 上传**。原论文的 DOI 不得作为本作品的 DOI。
