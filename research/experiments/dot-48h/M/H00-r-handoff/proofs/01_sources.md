# 来源、冻结与查重边界

本线从[官方公开题意](https://codeforces.com/contest/2291/problem/A)和用户任务卡出发，按用户要求在本账号私有研究范围内完成。原始猜想 00_freeze.md 于 2026-12-16 04:08:58 UTC 在针对性查阅下列历史之前冻结，SHA256 为 d5dad4c0189ed48b097989621d066e9522b793a9776fad83ec6e350a088be604。主控此前给过赛题摘要和研究建议，故“独立推导”不意味着已经证明文献或历史里从未出现过。没有接触其他参赛者源代码或非公开测试；所有新增程序都是自写离线核对器。

## 已按需对照的自有历史

- 原研究快照 6c1e4449ef7806738a07e5ccfc35a41866f431a0。研究状态、实验说明里已有费用分摊、指派对偶、受限旋转、consensus/crossDual，单用邻弧分摊或切线不算新增结论。
- Ultra H07 后快照 4a2190c2335bc68843975c6638da77f3927cc33c。LOOM 有单长交替环反例，COMPASS 有全对顺序和窗 Hall 判据，MASS 有质量坐标、Jensen 与流余量。故不把 F 的基本流分解、一般占位积分或长环障碍认作本线独有。
- Persistent H07 后快照 8f6e4df121fada31b56014ad7991af020291d06b。有近分隔与理想集预算证书。主控另转达该线对单连接断边距离的非负带权推广；本线 T1/T2 的代码只做等权，不把对方推广作为自己的验证。
- 对照用的本地冻结副本 SHA256 见下表。分支哈希是主控给的复盘对应点，**未假定其白名单含下列每个本地文件**。

|自有材料|本地冻结副本 SHA256|
|---|---|
|CF2291A_STATE.md|f1dab88ffb061e67f98cd43c2450ee7253c6bddc1f720d090b2e3857ea2b6cec|
|experiments/README.md|4d396bfc01632278e24bb5eea94717a89d5c11f8c91083ae08008dcc85e367fa|
|LOOM.md|4455e49584617412260023baf4518a4f648c267b176a40e926663ab1baf105bd|
|COMPASS.md|f82d3114ba83429299376ab38afe5323ef593bc65f57b010065737ebe580f0d9|
|MASS.md|d4013ec8f1198a2a61d1172035abdad900ae234312f6f23234325c441350ef3f|
|REVIEW_H07.md|46d3310a6a0d5370e44ae22d5153c9d064568c9ec41552bf7490c9a3fe64f7ae|
|near_separator_next.md|714ea7fe6894ae5068b3253484330bd2414c2bc4dd961ca437eb339383b8bef4|
|parent_ideal_gap.md|b99b9ae32c6bd271fb66e8812b2397c73840a6c319bdaee2cf6d2750b95f09d5|

旧 r16 的同图终点记录存在，但在获准检索的快照内未复原三张同源输入。未凭文件名或相似生成器伪造同图计费验证。新增合成画像单列，不能把它们的增量解释成历史总分改善、线上分布或已知强版本的预期提升。

## 文献使用

调度费用可视为带先后约束的单机加权完成时间，和题中 C 只差排列无关常数。阅读学术背景时可对照 [Ambühl 等，Mathematics of Operations Research，2011](https://pubsonline.informs.org/doi/10.1287/moor.1110.0512)。本文的具体边界、原分比较和枚举证明由文内推导给出，不以引用代替条件核对，不引入第三方代码。

## 第二次交接前按需补查（2026-12-16 07:46–07:48 UTC）

- J5 锁块部分起点为主控转述的本账号 Windows R 锁块费用公式。M 未读取 R 原始目录或运行其验证器，公式在本文自足重建；不将 R 的枚举数量作为 M 的新推导已验证的证据。
- J5 第 4 节的基础模型就是 [Chudak 与 Hochbaum 的半整数排序松弛](https://doi.org/10.1016/S0167-6377%2899%2900056-5)。具体模型按 [Correa 与 Schulz 2005，式 (1)、(2) 及 §3.2](https://web.mit.edu/schulz/www/epapers/cs-mor-2005.pdf) 比对：其偏序弧 i<j 所对应的条件，用顺序互补改写正是本文的第三点蕴含。只保直接弧的双向闭包即可推出传递弧。
- J6 的单条实任务紧邻三角式与 [Sarin、Sherali、Bhootra 2005](https://doi.org/10.1016/j.orl.2004.03.007) 的加强型等价。具体式可查 [O’Neil 与 Hoffman 2018，Formulation 3 式 (22)](https://optimization-online.org/wp-content/uploads/2018/10/6838.pdf) 和 [Öncan 等 2009，式 (51) 及 §4.4](https://www-dimat.unipv.it/~gualandi/famo2conti/papers/tsp_formulations.pdf)。后二者的边变量与本文 x,y 命名不同，替换互补方向后可直接核对。不是一篇只看摘要就可以断言首次发现的约束。
- J6c 里的 F 只指本线明确给出的前后缀分数流，不能代表所有多商品模型。多种路径流如何交叉制约，可对照 [Gouveia、Pesneau、Ruthmair、Santos，§2](https://mario.ruthmair.at/wp-content/papercite-data/pdf/gouveia2018a.pdf)。本线反例不声称击穿其中所有加强。
- J7b 的基础蕴含表属于序多面体。可对照 [Stanley，Two Poset Polytopes，Corollary 1.3](https://math.mit.edu/~rstan/pubs/pubfiles/66.pdf)。本文使用相反的前后记号，并直接给阈值构造，不把一般序多面体积分性当作独有成果。
- 后续主控另转述 Windows R 的自由任务仿射费用条件。J10 复述简式并独立推导无弦圈长度、最优面修复、一般 h 的余量和手算例，不将转述中的实测当作这些推论的验证。
- 这些是有限的主题查重，不是完整的文献首创性检索。J5–J10 所有新推论与手算例仍须独立核验。各篇所写的定理来自推导，文献只在上述明确联系处作对照，没有引入第三方实现。
