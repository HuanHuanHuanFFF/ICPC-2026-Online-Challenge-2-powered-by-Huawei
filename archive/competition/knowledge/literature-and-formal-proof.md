# 哪些结论来自论文，哪些真的进了 Lean

**两件最容易说大的事。** 仓库有一个能手算、能从旧数据重放的例子，推翻了 2025 年一篇论文定理 10 的**右半式**；不是在宣布整篇论文作废。仓库也有一套固定版本的 Mathlib 工程：它登记了 **36 项声明**，不是把整个比赛、全部数学笔记或提交的 C++ 程序形式化了。

复盘基线：`35e610152b5eba99b04094a976f1a09455f84a55`。下文的“仓内证明”指在这份存档里能找到论证，不表示全球首次或经过同行评议。[逐源证据表](../proofs/source-certification-inventory.tsv)按这个快照编制；里面的 Git 内容指纹也能辨认改名与重复存放。查论文名、DOI、arXiv 或它在旧档出现的位置，直接看[文献与外部理论冻结索引](../evidence/receipt-audit/literature-source-index.tsv)。

## 1. 论文反例：八个名字为什么足够

[Bhandari、Cunningham、Morrell、Oh、Smith，2025 年正式出版版 §2、定理 10 及原证](https://link.springer.com/article/10.1007/s00026-025-00776-9)考察了同一偏序的链多面体比序多面体多几个余维一面，记差为 Δ。论文对**任意包含极大反链** A，给出了左右两个界。问题在右边：经过 A 中每个点的极大链数可以相加而不重数，但不一定数全。原文定理前一段把这个和视为全部极大链数；右界的归纳证明又把右端换成“全部极大链数减 |A|”。漏链时，这是两个不同的数。

[八名见证、原 426 名边表、纸证和两段整数核验](../evidence/given-routes/precedence-order-chain-426.md)可以独立阅读。先把原 835 条先后边做传递闭包，再限制到八名，不能先删点。以下九个覆盖关系就是整个八名例：144 和 8 都低于 1；1 低于 11、110、86；另有 144 < 3 < 110 与 8 < 7 < 86。

| 按同一个八名偏序核算 | 结果 |
|---|---|
| 余维一面 | 8 条极大链、8 个点，链多面体有 16 个；2 个极小元、3 个极大元、9 个覆盖，序多面体有 14 个；**Δ = 2**。这是用[Stanley 的面描述](https://math.mit.edu/~rstan/pubs/pubfiles/66.pdf)，不是新公式。 |
| 刊出右界 | A = {3,7,11} 为最大基数反链。三名分别遇到 1、1、2 条极大链，所以右边是 (1−1)+(1−1)+(2−1)=**1**；另外 4 条链全部漏掉。即使要求分层、所有极大链等长、A 基数最大，仍有 **2 > 1**。 |
| “小”的意思 | 254 个非空真诱导子序共 728 条包含极大反链，无一违反；八名全体的 8 条中恰这一条违反。**只证明这八名不可再删，不证明所有偏序的最小点数是八。** |
| 放回 426 名 | 全图有 13,028 条极大链，原次序贪取得到的 91 名反链是包含极大，未声称最大基数。它漏 4,768 条；右端 **8,169**，实际差 **12,557**。本次逐字节回放原有两段核验，重得上述数与 728 / 8 / 1 的计数。没有生成比赛答案。 |

**纠正的范围。** 仓内 §2 的修正是把漏掉的极大链数加回右边。保证每条极大链都遇到 A 是原上界成立的充分条件，不是必要条件。左边用另一份纸面论证保住，甚至适用于任意反链；不由此给论文后面所有论证背书，也不据此否定其他定理。[Crossmark 版本记录](https://crossmark.crossref.org/dialog/?doi=10.1007/s00026-025-00776-9)在本次查询时仍显示出版记录有效、未列更新。**数学反例成立**与**期刊已经勘误**是两件事；后者未核实，未联系作者。

**哪些早已发表。** [Fourier 预印本，定理 2.1、注 2.2、推论 3.1(iii)](https://arxiv.org/pdf/2608.19989)给出了精确局部公式、对偶与 Δ=2 的分类，还指出公式可从 Fang–Fourier 2016 的结果读出。其正向公式用“下方极大半链数”和“直接上覆盖数”，后者**不是** 2025 年文章中的“上方极大半链数”。Fourier 回答的是原文问题 15–17，并未公布这个反例或把文章当作定理 10 的勘误。[Hibi–Li](https://arxiv.org/pdf/1208.4029) 的五名禁形和 [Hibi–Li–Sahara–Shikama](https://arxiv.org/pdf/1508.00187) 的相关边数结果也不属于本仓；44,283,415 是旧 426 名里此类五名投影的**出现次数**。本仓可认领的是这份实名见证、漏项诊断、局部修补及核验，不是这些通式或全球优先权。

## 2. 同一批 120 个标签，换一个量词就换一个答案

[Knudsen–Weinberger 期刊版](https://doi.org/10.2140/agt.2026.26.1585)与[作者全文 §3–4](https://arxiv.org/pdf/2411.14958)研究有限群的 analog category。令循环群 C₁₂₀ 正则地置换标签，Kₘ 表示最多用 m 个标签的骨架。论文命题 4.3 给下界：8 阶 Sylow 子群非自正规化，所以通常不变量 acat + 1 ≥ 16。推论 3.10 及定理 1.2 的**证明**给了一个有限维可缩的源映入 K₂₄。于是论文在这里给的区间是 **16 至 24**，并没有给出等号。

| 问哪个源能等变地映入 Kₘ？ | 原仓结论及根据 |
|---|---|
| 标准无限维自由可缩源 EG | [首阈 16](../evidence/given-routes/fixed-window120-homotopy-fixed-threshold.zh.md)，即 acat(C₁₂₀)=15。仓内用早先 v5 的普通零伦自映射先处理各有限骨架，再用有限群上同调和有限的 Postnikov 截面集合补上相容性；不是“每层各有图，所以自动能粘合”。**16 的上界属于仓内纸证**。 |
| 至少存在一个有限维、普通意义可缩的源，允许无穷多个胞 | [首阈 24](../evidence/given-routes/fixed-window120-finite-dimensional-source-boundary.zh.md)。上界来自论文，仓内下界依赖固定子空间的模 2 无环性和树上不动点。有限维假设不能删。 |
| 要求可缩源的总胞数有限 | 同一[有限维边界记录](../evidence/given-routes/fixed-window120-finite-dimensional-source-boundary.zh.md)：Lefschetz 不动点迫使全群固定点；原有 m≤112 的层全部不行，添加全单形时首阈才是 120。 |

[原 16 个循环子群的三种阈值](../evidence/given-routes/fixed-window120-subgroup-thresholds.zh.md)还写出了其中三个 3-special 例 C₁₂、C₁₅、C₂₄ 的通常 acat = 7、9、15。它既不是推翻那篇论文，也没有解决所有 3-special 群；这组结论不是 Lean 认证，不是排程或分数证明。

## 3. 其他文献：原结论与仓内转用的分界

| 主题与原证入口 | 可以用到哪一步；还缺什么 |
|---|---|
| [历史研究账](https://github.com/HuanHuanHuanFFF/ICPC-2026-Online-Challenge-2-powered-by-Huawei/blob/13952a25aa9d5c284e3cb578506b81bcdb2252ad/research/CF2291A_STATE.md)；[SOP 搜索](https://arxiv.org/abs/1911.12427)、[Balas–Simonetti](https://doi.org/10.1287/ijoc.13.1.56.9748)、[Gravel–Elser](https://doi.org/10.1103/PhysRevE.78.036706)、[Cuturi](https://marcocuturi.net/SI.html) | SOP 的成本与本题的全对费用、硬预算和有向邻接收益不同；相对次序的窗口不是每个任务的日期窗。共识投影、熵正则运输属于构造灵感，不保证解码后合法、最优或有分。历史记录区分“读上游实现”“自写并运行”；不能据论文名反推实际用过其软件。 |
| [维数与可辨认性](route-gauge.md)；[Balas–Fischetti–Pulleyblank](https://link.springer.com/article/10.1007/BF01585767) | 旧文研究带先后约束的非对称巡回多面体。仓内只据其公开摘要指明背景，固定哨兵的纯 DAG 维数在仓内另证；不能把摘要当成“加日期与预算后仍是同一维数”的依据。 |
| [价格可见性](finite-prices.md)、[价格损失](price-loss.md)；[Bazgan 等](https://link.springer.com/article/10.1007/s00224-021-10066-5)、[Tominaga](https://www.kurims.kyoto-u.ac.jp/~kyodo/kokyuroku/contents/pdf/1570-15.pdf) | 正权和只能选到受支持的点、两值均值的 Specht 比是已有知识。仓内另加真目标、单位、价格范围或固定菜单条件。档案覆盖率、绝对分损和线上收益不能从这些通式读出。 |
| [两链交织](interleaving-law.md)；[Dousse–Kim 定理 2.2](https://arxiv.org/pdf/1701.07915)、[Melczer–Panova–Pemantle](https://arxiv.org/abs/1805.08375) | 带标记矩形分拆的多项式已有；指定固定面积时的分拆渐近也有既有结果。仓内的接缝、面积上限和指标残差有另外的论证。固定面积、均匀普通分拆及有硬费用的 DAG 路径不是同一种采样。 |
| [峰数](peak-count.md)、[嵌套障碍](nested-barriers.md)；[两部 Sperner](https://www.renyi.hu/~elp/Other/AydElp-ENDM11.pdf)、[Fomin–Thilikos](https://doi.org/10.1016/j.jda.2005.06.004) | 反链上界或树的线宽属于既有定理。仓内须先建立相应集合或单比特、全标记的特殊模型；树上 Glauber 动力学只是参照，不替代任意比赛轨迹的概率证明。 |
| [二亲环](parent-circles.md)、[轨道统计](orbit-statistics.md)、[路径矩](route-moments.md)、[路径谱](route-spectrum.md)；[Cohn–Lempel](https://www.sciencedirect.com/science/article/pii/0097316572900106)、[Boccara](https://www.sciencedirect.com/science/article/pii/0012365X80900011)、[Bayer–Diaconis](https://www.stat.berkeley.edu/users/aldous/157/Papers/bayer_diaconis.pdf)、[Dieker–Saliola](https://arxiv.org/abs/1509.08580) | 环数公式不带预算或窗；均匀长环、指定洗牌核的概率/谱，不能直接作为经过选择的强解之间的分布。原生约束与原存档频次要另验。 |
| [旧 03 的森林偏序](../evidence/given-routes/native-rank-replay/frozen-03-forest-dimension.zh.md)、[四链覆盖](../evidence/given-routes/fixed-four-chain-coverage/FOUR-FORCED-CHAINS.zh.md)；[Trotter–Moore，推论 6](https://trotter.math.gatech.edu/papers/12.pdf)、[Greene，定理 3.1](https://www.sciencedirect.com/science/article/pii/0001870874900310) | 森林盖图维数至多三是文献；恰三需旧图的下界见证。Greene 给定**一对**词的四条递增子列覆盖等式；它只能约束多份旧词的共同偏序，不能替代其全域最优值。 |
| [图上有向矩](../evidence/given-routes/fixed-native-signed-chamber-moments.md)、[四链欧氏角](../evidence/given-routes/fixed-four-chain-euclidean-angles.md)；[Celano–Sieger–Spiro](https://arxiv.org/abs/2309.07240)、[Kabluchko–Zaporozhets](https://doi.org/10.1017/apr.2020.7) | 图的 Eulerian 统计、以标准高斯定义立体角均有出处。旧图的矩差或定量角度分离有自己的证书；角度、格点计数和在预算内输出优质排列是三种不同结论。 |

早期资料应回到[当时的几类选择及其去留](https://github.com/HuanHuanHuanFFF/ICPC-2026-Online-Challenge-2-powered-by-Huawei/blob/13952a25aa9d5c284e3cb578506b81bcdb2252ad/research/review/decisions.md)，而不是把引用篇数当成果数。一个有落点的例子：[历史专项及 §28 的书目说明](https://github.com/HuanHuanHuanFFF/ICPC-2026-Online-Challenge-2-powered-by-Huawei/blob/13952a25aa9d5c284e3cb578506b81bcdb2252ad/research/review/extensions.md)记有 `closure1` 的自写原型，借 [Picard](https://doi.org/10.1287/mnsc.22.11.1268) 的最大权闭合模型处理选中记录的先修关系。其 12 张热身终点、0.85 秒本地对照不是官方提交，也不是该定理保证的提分。相反，关于[Volgenant 的指派敏感性补遗](https://dare.uva.nl/id/c2a123c1-4dd8-4853-bc6f-bc6ad31f2cfc)，历史记录只核了书目信息，不能据此报作完整引入。另一例是 [Cabo 等的批处理调度](https://researchportal.port.ac.uk/en/publications/split-merge-using-exponential-neighborhood-search-for-scheduling-/)：其子问题保留给定顺序、以最大延迟为目标，不是这里的硬费用和非线性真分。旧 H48 的 `M48S_PAPERS_01–05` 是[内部固定结果和原件账](https://github.com/HuanHuanHuanFFF/ICPC-2026-Online-Challenge-2-powered-by-Huawei/blob/13952a25aa9d5c284e3cb578506b81bcdb2252ad/research/experiments/dot-48h/M/H48-final/H48_SOURCE_AND_TRANSFER_LEDGER.md)，不是五篇外部同行评议论文。上表按影响选例，不是对所有领域做文献穷尽检索。

**三条已经被仓库主动撤回的“原创”表述。** [H35 原文对照账](https://github.com/HuanHuanHuanFFF/ICPC-2026-Online-Challenge-2-powered-by-Huawei/blob/13952a25aa9d5c284e3cb578506b81bcdb2252ad/research/experiments/dot-48h/M/H35-after/H35_SOURCES.md)不是泛称“受论文启发”：① T505 的抽象四路矩形判据就是 [Çela 等 §3 命题 1、定理 1](https://link.springer.com/article/10.1007/s10107-024-02086-z) 的结论，T502 是特化；本仓留下的是具体双链、真评分与风险收益拆分的见证。② T509 在**预算固定**时的二维代表覆盖已有 [Cao 等 ICDT 2017](https://drops.dagstuhl.de/entities/document/10.4230/LIPIcs.ICDT.2017.11)。③ T510 中小误差下代表数的 O(1/√ε) 上界已有 [Agarwal 等 SEA 2017](https://drops.dagstuhl.de/entities/document/10.4230/LIPIcs.SEA.2017.7)；特定常数、收益区间与实有前缀才属于仓内推导。两篇二维结果均不覆盖后缀会改变硬预算门的情况。

另一个辨别“反例”的好办法是看样本空间。[固定 500 名的地标记录](../evidence/global-models/dual-observation-ledger/two-landmark-poset-law.md)有六个间隔不满足 [Kahn–Saks](https://doi.org/10.1007/BF00565647) 的不等式。它排除的是“这批经过日期窗与预算筛选的分布等于某个裸偏序的均匀线性扩张分布”，不是反驳 Kahn–Saks；这与 §1 的真正出版定理反例不同。也要分清证法和首创：H42 一条旧链接标签写“Borchardt 恒等式原论文”，[出版页](https://www.combinatorics.org/ojs/index.php/eljc/article/view/v11i1r48)对应的是 Dan Singer 在 2004 年给的双射证明，不是 Borchardt 本人的原刊。

### 查全量出处：不要把一条链接当成一次通读

[文献与外部理论冻结索引（TSV）](../evidence/receipt-audit/literature-source-index.tsv)有 **250 项具名文献或资料，另列 41 项经典理论工具**。前者含论文、专著、讲义、摘要、方法页，不是“读完了 250 篇论文”；后者不当成具体论文再计一次。索引按主题给 DOI、arXiv（同一编号各版本合并）、原链接及仓内行号。原作者 PDF、期刊、DOI 或预印本能核对是同一作品时合并，只有 arXiv 的 *related DOI* 而未单核同版时另列。未找到可靠标识就留空，保留原题录或 URL，而非补猜 DOI。示例：Pesch–Glover 的两条驱逐链引文是同一篇；Montemanni 的教学幻灯则**不是** Gambardella–Dorigo 的期刊论文。

- **查了哪里。** `B:` 是本次基线。扫描了直接入树的 1,519 个 Markdown 路径（1,517 种文件内容，含原 43 个知识页）。`H:` 是[历史提交 `13952a2`](https://github.com/HuanHuanHuanFFF/ICPC-2026-Online-Challenge-2-powered-by-Huawei/tree/13952a25aa9d5c284e3cb578506b81bcdb2252ad)中的 56 份具名书目、证据索引、原研究状态与复盘，包括[5 小时来源表](https://github.com/HuanHuanHuanFFF/ICPC-2026-Online-Challenge-2-powered-by-Huawei/blob/13952a25aa9d5c284e3cb578506b81bcdb2252ad/research/experiments/offline5h/SOURCES.md)、[10 小时来源表](https://github.com/HuanHuanHuanFFF/ICPC-2026-Online-Challenge-2-powered-by-Huawei/blob/13952a25aa9d5c284e3cb578506b81bcdb2252ad/research/experiments/offline10h/SOURCES.md)和 M 线各阶段依据。在这个口径下，250 项有 67 项仅在 B 命中、179 仅在 H、4 两侧都命中；不是所有历史分支或所有封包内文本的绝对全集。代码库、题解和比赛页面不作学术文献；没有沿论文参考书目递归扩张，也没有为了增加篇数另找新方向。
- **历史有没有真的读。** `R2`（57 项）表示有具体条款、页码、公式的出处或已记录的逐项比对，不一律等于整篇通读；`R1`（186）只有书目、背景或方法借鉴的记录，不能据此宣称全文实读；`R0`（7）把能落实的阅读边界标为“摘要”或“出版／书目页”。例如 Karp 只记出版页，Downey–Fellows 只记摘要。理论工具 `T` 给出代表性应用行，两篇论文同引同名定理也不算两次创新。
- **本次复核到哪。** `A2`（11 项）核了正文中与结论有关的条文或原证；`A1`（180）只保证已对到外部题名、首页或书目信息，不对全文作保证；`A0`（59）只按仓内行定位，不冒称复盘时另读过原文。`AT` 只定位具名理论的仓内使用处。有些原记录比本次复核深入，反之也可能；因此保留两列。来源分级不是数学正确性、首创性、Lean 认证或在线成绩的替身。

## 4. 机器到底核了哪些命题

**主工程。** [入口](../proofs/lean-cf2291a/README.md)、[固定依赖](../proofs/lean-cf2291a/lake-manifest.json)、[登记名](../proofs/lean-cf2291a/certified.txt)、[原始构建及公理输出](../proofs/lean-cf2291a/VERIFICATION.txt)、[验证脚本](../proofs/lean-cf2291a/verify.py)。Lean 4.19.0，Mathlib `c44e0c8ee63ca166450922a373c7409c5d26b00b`。本次按 [SOURCES.sha256](../proofs/lean-cf2291a/SOURCES.sha256)复算 22/22 项；逐项对上 36 个声明及历史成功日志。脚本运行 `lake build`、禁止 `sorry/admit`，对登记对象检查公理闭包；记录只出现标准 `propext`、`Classical.choice`、`Quot.sound` 的子集。**这是核对固定源码和历史编译结果，不是本次重新编译。** 36 项有 35 个 `theorem`、1 个返回见证的 `def all_short_starts`；辅助引理和其他工程不混入此数。

| 主工程分组 | 核到了什么 | 没有核到什么 |
|---|---|---|
| Shore 16（含曲率 3） | 双岸固定字的物理日期、最小位移／费用及四词的非一元交互。`physical_pivot_is_native_min` 明列 `OptionalSmith`、`CrossSigns` 和所选枢轴的 `PhysicalOK`。 | 这些顺序／交叉条件不会自动在任意输入成立；几何合法不等于可付。四词的曲率界不是全部目标的误差界。 |
| Projection 10 | `word_site_iff` 等确定特定接收词、宽度、名字多重集及槽位映射下的像与原像。 | 不是任意输出词的 DAG、日期、费用的联合正确性。 |
| FeeDebt 10 | 整数账单的拼接、交换和欠账恒等式。`budget_forces_repayment_or_escape` 以非负分项及已可付的完整账本为前提。 | 不是保证程序总能找到可付词，也没有证明得分、时限或最终选择。 |

**另两个最值得分开的例子。** [Visibility 的说明、源码与公理表](../evidence/interpolation/visibility-general/formal/README.md)是 Lean 4.33.1 **Std** 的另 8 条，不在主工程 36 条中。`reachability` 显式假设 Exchange；`visible_bill` 在其整数仿射及稳定判据下推出交换，`dyadic_connectivity` 对整数版本闭合，`sharp` 是抽象取等。实指数阈值与整数编码的极限等价、真实任务嵌入、输出舍入仍归纸证。另一条线的[抽象时钟定理](../evidence/global-models/clock-basis-scope-audit/ClockVisibility.lean)起初保留纤维连通假设；[后续原生连接证明及重编日志](../evidence/global-models/clock-basis-kernel-audit/README.md)对真正 DAG＋位置窗的 `Good` 词及给定观测补上，并特化到账单与预算指示。它没有证明**任意两个可付词**也能沿一串始终可付的词相连。不可把旧版的“有条件”永远贴在新版上，也不能把新版说成保证了预算子集连通。

**其他证据强弱。** 固定树有 75 个独立路径的 `.lean` 文件，主工程 14（含入口），散见 61；有两对文件内容重复，所以独立路径合为 73 种内容。61 个散件按能否对上相应打印名区分：53 个有树内原始输出；1 个 `RepresentativeCut` 可在封包找到字节相同源码和原始输出；7 个保留源码与叙述／复现命令，未核到相应的独立输出。这七个不是编译失败。完整 tar.gz / tgz / zip 共 522 份，另有 51 个 tar.gz 分片合成 14 份，检查其具名内包；除了重复，还找到 17 种只在封包内的 Lean 源（6 种在完整包、11 种在分卷）。这 17 种里，7 种有同包逐名输出；另 10 种只核到源码和说明、命令或指纹。因此本口径下共 **90 种源码内容**，绝非 90 个定理或 90 份独立构建证明；[逐源表](../proofs/source-certification-inventory.tsv)共 94 行证据记录（不计表头），保留了同物异处。`source_git_blob_fingerprint` 是按 Git blob 规则计算的源码字节指纹，不表示封包成员本身在 Git 里有独立路径。分卷按首、末分片名顺序拼接；`matched_raw_declaration_count=0` 表示未据这项记录对上独立输出，不表示源码不成立。

要判断一条宣传语，请把它与最近一层的**声明名**比对。例如[重建记录](../evidence/global-models/whiteboard-lab/fee-stencil-spectrum/reconstructed/README.zh.md)明说重写的两个源码与旧丢失源码不能互认字节；[原生预算墙](../evidence/global-models/whiteboard-lab/fee-stencil-spectrum/ring-law/HARD-WALL-FULL-DOMAIN.zh.md)明说 Lean 只核局部费用关系，后续一般结论靠纸证与小证书；[三词极值与面板证据](../evidence/validation/relay-verification-20261220/original-math/README.zh.md)中的局部代数核也不是整段实分析的机器证明。上文两条论文对照均没有对应的完整 Lean 定理。先找形式声明，再找同名回执，最后查纸面连接是否丢了真实前提；线上效应仍须另看提交回执。
