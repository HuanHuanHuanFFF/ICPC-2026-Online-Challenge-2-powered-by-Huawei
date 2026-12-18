# 公开依据与适用范围

- [官方题面](https://codeforces.com/contest/2291/problem/A)、[公告入口](https://codeforces.com/contest/2291)、[榜单](https://codeforces.com/api/contest.standings?contestId=2291)、[本人公开回执](https://codeforces.com/api/contest.status?contestId=2291&handle=HuanF&from=1&count=3000)。单点用原始分，初测 25 题与终测 100 题分开。失效为零。题面三项均重要，分开估计增分来源，用存档本地评分器核查。
- [Falkner 等的神经修复](https://arxiv.org/abs/2205.00772)、[学习局部搜索的开源工程](https://github.com/rlopt/l2i)、[AHC059 重构题解](https://atcoder.jp/contests/ahc059/editorial/15052)。本题全序费用、DAG 和绝对窗同时限制动作。T01 检查真正有收益的修复是单次还是多次采纳组成，再决定用短端点或较长续跑当标签。不能把其他题的加速倍数直接套用。

- [Smart Predict, then Optimize](https://arxiv.org/abs/1710.08005)、[决策树研究](https://proceedings.mlr.press/v119/elmachtoub20a.html)。T03 直接比较换选后实现的平均收益，有限政策集用整数网格精确评估。这里标签只是有限步采样，且原轨迹随政策改变，无法直接引用其统计保证。预测短步代理的最优权重会与整图净收益分离。03:12:30 [公开回执](https://codeforces.com/api/contest.status?contestId=2291&handle=HuanF&from=1&count=3000) 428 份，初测峰值仍为 911.834，最新正分 [910.856](https://codeforces.com/contest/2291/submission/402507558)。[Wi1l_](https://codeforces.com/api/contest.status?contestId=2291&handle=Wi1l_&from=1&count=3000) 915.033，4937 ms；[mahiro_zcy](https://codeforces.com/api/contest.status?contestId=2291&handle=mahiro_zcy&from=1&count=3000) 915.028，4906 ms。资源记录无法反推出程序机制。


- [Correa–Schulz 的先后单机调度](https://web.mit.edu/schulz/www/epapers/cs-mor-2005.pdf)、[分解与流](https://ideas.repec.org/a/inm/oropre/v51y2003i6p981-992.html)。T05 只对正长度和加权完成时间项做重新定价和分解，不把调度近似比迁移到有总预算、位置窗、邻接的乘法分数上。预期剩余的弱端点损失在约束度不同的图上可兑现性不同。


- [MTZ 类模型与旅行商表述](https://www-dimat.unipv.it/~gualandi/famo2conti/papers/tsp_formulations.pdf)、[费用循环流的势函数](https://publications.csail.mit.edu/lcs/pubs/pdf/rss-27.pdf)、[时间相关路线的 DP](https://optimization-online.org/wp-content/uploads/2020/01/7558.pdf)。T10 脱离全异标签，用固定指派最少总缺口、正环单位容量与带权费用轴；T11 以平滑距离在指派与位置之间交替。本题有硬预算与乘法评分，局部解不等于全局最优。预测一致的端口分组有机会比静态单点名次更有效。


- [熵正则输运与 Schrödinger 桥](https://arxiv.org/abs/1911.06850)、[OT4ML 缩放推导](https://www.gpeyre.com/ot4ml/myst/_build/html/sinkhorn/)、[顺序约束旅行商 DP](https://www.sciencedirect.com/science/article/pii/S0377221718305265)。T12 约束的是所有时刻访问量之和，每个顶点的期望一次不能保证每条样本路径恰好一次。有限轮斜率更新单独测量，不沿用指定边际投影的收敛保证。预测仅当长路径分布的重复被压低，接缝流才可能优于静态单点先验。

- [依存句法的有向树边际](https://people.csail.mit.edu/maestro/papers/koothesis-4up.pdf)、[Asadpour 等的 ATSP 生成树研究](https://pages.stern.nyu.edu/~aasadpou/publications/atsp.pdf)。T13 以定向权和单个起点的精确树和代替有重复点的时序模型，用来预测相邻端口。任意有向奖励可能不满足三角不等式，额外有 DAG、位置窗和预算，不应用度量 TSP 逼近比。预测在短环显著的图上树和独立指派的边际差别明显。


- [Gouveia 等的流模型](https://mario.ruthmair.at/wp-content/papercite-data/pdf/gouveia2018a.pdf)、[树间一致与线性规划](https://arxiv.org/abs/cs/0508070)、[边际推理对偶分解](https://people.cs.umass.edu/~domke/papers/2011aaai.pdf)。T15 只以实际的定向先后差和相邻两端切口作重新定价。随迭代增强第三者一致性，预计自由图与稠密图的松弛缺口原因不同。平滑迭代只找价格，不把软值当作上界。


- [Eremeev 与 Kovalenko 的 ATSP 最优重组](https://arxiv.org/abs/1706.06920)、[两亲本重组复杂度](https://ofim.oscsbras.ru/~eremeev/PAPERS.MAT/tsp_recomb.pdf)、[公开比赛轨迹](https://codeforces.com/contest/2291/status)。T22 旧边支撑参考有向重组，增加任意一条新边以及整序费用、DAG、位置窗与硬预算。预测保留旧边多的对可先压缩共同链，降低专门的定价计算量。不能从选手公开耗时推出其用了某个算法。
- [Christie 的块交换距离](https://doi.org/10.1016/S0020-0190(96)00155-X)、[Biane 的非交叉分割](https://doi.org/10.1016/S0012-365X(96)00139-2)、[Fukuda 与 Śniady 图解](https://arxiv.org/pdf/1211.1525#page=4)、[Moraglio 与 Poli 的几何交叉](https://eden.dei.uc.pt/~moraglio/ia2010.pdf)。T27 先把序列转成带 0 的有向后继置换，按换位距离取两端之间的区间，再要求最终实际输出只有一条链且符合所有限制。距离只对无约束操作序列有直接意义，两端合法也可能不存在一条中途合法的最短路。预测与单看共同弧相比能找到含多条新邻接的真实改善。另查[排列的约束满足表达](https://link.springer.com/article/10.1007/s00453-021-00812-z)。该文的局部图依赖不直接包括本题的跨段费用，故暂不搬用复杂度结论。


- [Balas–Simonetti 的限制旅行商邻域](https://doi.org/10.1287/ijoc.13.1.56.9748)、[动态规划的大邻域](https://dspace.mit.edu/entities/publication/2172dbac-df89-4a4d-b330-99b26bc3b737)。T29 将保护对象改成旧切口以外的邻接，移动块长、跨度与相对顺序不限。对真实长停滞先量化小切口占比，再检验历史转移能否自动恢复切口。该域与限制远距任务先后不等价。


- [时变旅行商与窗口](https://www.sciencedirect.com/science/article/pii/S0377221723004289)、[位置相关的旅行商模型](https://link.springer.com/article/10.1007/s10479-025-06641-5)。T32 将位置依赖限制为每条接缝在任务序号上的仿射函数。仅用作搜索偏好，路径真实长度仍逐任务加一，硬窗和 DAG 不能随偏好改变。可检验的预测是位置中不属于端点的交互项能否补足静态均值。


- [排列图路径宽度](https://epubs.siam.org/doi/10.1137/S089548019223992X)、[最小区间补全](https://www.univ-orleans.fr/lifo/Members/todinca/PS/MICOrd.pdf)。T33 的费用函数是区间序上理想集或带末标签数，区别于只求最大宽度或填边数。保护两个父本作为线性扩张；其共同顺序中不属于区间序的部分允许翻转。预测在有一件远移、许多件顺次推挤时，比按相同时刻对齐能显著减小开销。

- [区间调度与整流](https://algorithm.tamnd.com/k-machine-interval-scheduling/)、[加权区间选择讲义](https://people.csail.mit.edu/ghaffari/MPA19/Notes/MPA.pdf#page=86)。T34 把一件任务在旧锚点左右的伸展独立计价，并为每一侧加一个容量一的结点。网络只优化离线提名覆盖，不宣称最优提名等于最优得分。

- 北京时间 06:02:17 只读[官方榜](https://codeforces.com/contest/2291/standings)及 [HuanF 公开记录](https://codeforces.com/api/contest.status?contestId=2291&handle=HuanF&from=1&count=3000)。仍为 CODING，HuanF 444 条记录、峰值 [911.834](https://codeforces.com/contest/2291/submission/402412795)，最新正分 [909.989](https://codeforces.com/contest/2291/submission/402518226)。[Wi1l_ 915.056](https://codeforces.com/contest/2291/submission/402511394) 与 [mahiro_zcy 915.028](https://codeforces.com/contest/2291/submission/402467497) 的公开耗时与内存差异不能裁定哪种数学方法得分。未执行正式提交。

- [Karapetyan–Gutin 的广义旅行商邻域](https://arxiv.org/abs/1005.5525)、[Merlet 的最大加法矩阵乘积](https://arxiv.org/abs/math/0405452)、[在线 Viterbi 的汇合点](https://www.compbio.fmph.uniba.sk/papers/07sramekth.pdf)。T36 把可随接缝变化的小排列连到切口三角形，要求相邻两个局部改动之间存在固定任务；不采用独立同分布随机矩阵的一般收敛结论。预测若能消除原始转动的部分先后障碍，同时做三处局部修复会得到单步和单处都找不到的改进。


- [分数信念传播与永久式](https://www.jmlr.org/papers/v14/chertkov13a.html)、[永久式的二次时间迭代](https://arxiv.org/abs/0908.1769)。T38 在端口指派上再引入真实时刻的局部一致性。普通永久式的 Bethe 误差界不能直接套到同时带时刻和路径图的模型。可检验的预测是，在相似的额外开销下，机会价与两端时刻是否相容应一起估计。T16 的单次修正并不是收敛后的精确边际。
- [Filar 与 Krass 的 Hamilton 路与马尔可夫链](https://doi.org/10.1287/moor.19.1.223)、[Litvak 与 Ejov 的基本矩阵](https://ris.utwente.nl/ws/files/6784435/2009-XLitvakEjov.pdf)、[行列式与最长圈](https://doi.org/10.1137/070693898)。T39 采用无外加跳转、带首尾虚点的双随机矩阵，除了访问量方差，研究首次返回时间恰为 n+1 的概率能强制多少次序信息，以及如何加入题目非线性真分。已有随机矩阵判圈工作不等于本题新评分或可行性实验。
- [区间交换和反对称反转矩阵](https://annals.math.princeton.edu/wp-content/uploads/annals-v176-n3-p05-p.pdf#page=13)，结合前面 Christie 的块交换距离。T40 要检查的联系是费用的反转交互秩等于后继换位长度，以及改变顺序费的跳跃面积。有关基数与秩的数学背景已有先例，不预设首创。任一先后顺序的结论都必须单独过 DAG、位置和原预算。


- [Vieira 与 Budroni 的时间序列问题](https://arxiv.org/abs/2104.02467)、[Lawler 与 Limic 的环擦除背景](https://www.math.uchicago.edu/~lawler/srwbook.pdf)。T41 从齐次有限链的重复任务污染推导单次吸收精确时长的阈值。外部资料用于识别相邻数学问题，论文中更一般的任意输出串猜想没有被本项目证明。下面只对一个指定返回时长和受限的评分函数给出直接推导。


- [非对称行列式点过程](https://proceedings.neurips.cc/paper_files/paper/2019/file/cae82d4350cc23aca7fc9ae38dab38ab-Paper.pdf)。T40 的单圈选择权使用非负主子式。某个非根尾点下一头取决于两个活动端点与其间全部关闭的标签，不能把单开关边际直接当作接缝概率。[逆阵与间隙推导](successor.md)另用共同内部区间做两端增量消元。


- [反馈弧排序与平衡三圈的可线性化条件](https://www.opt.math.tugraz.at/~cela/papers/linqapRevised.pdf)。如[上一轮仿射说明](../offline5h/findings/affine.md)，这里有已知部分先后，必须在未定向图上的所有圈检查方向差。T42 只改变独立列费表的表示和寻找冲突核的次序，不把三圈条件用于不完全图。


- [有向欧拉图的转向代价](https://unige.iris.cineca.it/retrieve/e268c4cb-c777-a6b7-e053-3a05fe0adea1/PaperTurns.pdf#page=11)与[欧拉游走背景](https://iuuk.mff.cuni.cz/~andrew/VKKI.pdf)。T44 每个二进制选择是固定的两条弧交换后继，所有开关端口互异。现实多项切口的邻接代价不一定按开关可加，故将连通性精确优化与圈内的有向接缝报价拆开，检验两者的上界和可行解能否闭合。


- [Congram 等在单机调度中的组合动态搜索](https://www.imada.sdu.dk/~marco/Teaching/Fall2007/DM87/Files/Congram2002.pdf)。T46 仅在已证可线性化的普通任务核心中考虑互不重叠的相邻换位，允许异常任务出现在这两件之间并与普通任务共同重新排位。需要通过原先后和原费用复核。


- T47–48 把 k 切换序和旧路径前缀向量放在一起。[de Berg 等](https://arxiv.org/abs/1607.02725)按切口的交互图加速普通 TSP 的 k-opt，[Bonnet 等](https://drops.dagstuhl.de/entities/document/10.4230/LIPIcs.ESA.2019.23)研究有界度图，[LKH-AMZ 的公开实现](https://www.math.uwaterloo.ca/tsp/amz/code.html)处理分区和先后要求。这里有稠密有向分值，还有按换序产生的费用耦合及硬预算。先验证哪一类任意维度的多切费用可按后继弧直接相加，再对 5 切剩余形态做区间上界。[非交叉划分与零亏格置换的背景](https://www.kurims.kyoto-u.ac.jp/EMIS/journals/JACO/Volume8_2/w4n9075222r235v1.fulltext.pdf#page=5)中的圈在自然顺序上前进一位，本轮先从星臂逆阵推导对前缀面积恒等的充要条件。

- [Fokkink、Lidbetter 与 Végh 的次模搜索](https://arxiv.org/abs/1607.07598)、[Kumar 与 Bach 的图全变差](https://jmlr.org/papers/v18/17-101.html)、[单机调度完成时间多面体](https://web.mit.edu/schulz/www/epapers/queyranne-schulz.pdf)、[公开的单调参数割实现](https://github.com/jonas-sauer/MonotoneParametricMinCut)。T49 用本题任务总质量的中心坐标，把顺序费与稀疏弧接近度联合投影到有先后的前缀族上。用前缀两端值的梯形面积证明，真实带窗邻接奖仍另算。检验图割的联动能否按同一时限胜过原密度和只估单点。代码沿用 AL262 自带的稀疏 Dinic。

- [Margot、Queyranne、Wang 的流和调度分解](https://doi.org/10.1287/opre.51.6.981.24912)与 [Correa、Schulz 的先后调度分析](https://web.mit.edu/schulz/www/epapers/cs-mor-2005.pdf)给出 Sidney 分解和参数割背景。T50 在这个下界上另做相邻任务收缩的批量敏感性分析，看全部任务对能否共享有限条截断前缀曲线。希望捕捉 DAG 内的连带代价，使用时需要立即在未定价对照里测试。

- [Voudouris 与 Tsang 的引导式局部搜索](https://www.sciencedirect.com/science/article/pii/S037722179800099X)按路线特征对搜索加罚。T54–55 只在选本轮修复从哪里出发时，参考最近试过的有向初始接缝。保持链内打分、退火采纳、真实成绩、合法条件不变。T01 的强相关可能来自刚引入的边更差和当前工作态更活跃，不等同于值得主动挑选。

- [Dilworth 对偶与可比图着色](https://page.math.tu-berlin.de/~felsner/Lehre/DSI25/Skript-v2025.pdf#page=110)、[Balas–Simonetti 与插入式动态邻域](https://www.sciencedirect.com/science/article/pii/S1572528605000733)，以及仓内 [hex13 的双父序](../hex13/README.md)。T59 所问是从给定旧根最少要标出哪些例外成员，就能让后继落在原序号差受限的普通流与例外流的交织中。旧父序公共先后和共同块不作为输入，后继只在离线选提示时可见。

- [完美匹配的强迫数与交替圈](https://match.pmf.kg.ac.rs/electronic_versions/Match69/n3/match69n3_721-732.pdf#page=3)和[逆优化](https://doi.org/10.1287/opre.49.5.771.10607)。T62 固定一个允许的有向接缝指派图与整数权，研究额外指定多少条目标边才让原匹配成为唯一最优。标准无权强迫数要排除全部交替圈，这里只需排除非负增益圈。加入整段窗与压缩先后后仍是松弛，得到的强迫下界只限该解码器。

- 08:59 北京时间，使用本页开头的 CF 公共 API 复核。阶段 CODING，HuanF 315，461 份公开条目，最高 [911.834](https://codeforces.com/contest/2291/submission/402412795)，最近正分 [911.083](https://codeforces.com/contest/2291/submission/402524461)。前三仍为 [Wi1l_ 915.056](https://codeforces.com/contest/2291/submission/402511394)、[mahiro_zcy 915.028](https://codeforces.com/contest/2291/submission/402467497)、sZoom 914.977。峰值用时分别为 4,937 ms 和 4,906 ms 的前二名内存差距很大，不能从公开消耗推断算法。未发起任何远端评测。

- T67 以 [M 的 T197–199](https://github.com/HuanHuanHuanFFF/ICPC-2026-Online-Challenge-2-powered-by-Huawei/blob/ea6504e8e11c3bcb416be62c101efd172d0e9d26/research/experiments/dot-48h/M/H21-before/topics/T196_moments.md)、[T214–216 的全阶子式均值封闭](https://github.com/HuanHuanHuanFFF/ICPC-2026-Online-Challenge-2-powered-by-Huawei/blob/ea6504e8e11c3bcb416be62c101efd172d0e9d26/research/experiments/dot-48h/M/H21-before/topics/T214_shuffle.md)及本线 [T40](successor.md)为基础。[配对连通矩阵的秩](https://arxiv.org/abs/1709.02311)、[Pfaffian 子式求和](https://www.math.okayama-u.ac.jp/~mi/pdf/2648-8966-1-PB.pdf#page=3)说明不能默认任意边界信息都可由行列式恢复。要验证的是费用方差与三圈的关系、二次换头的闭式及四标记反例。
- [Kalpazidou 的加权圈分解](https://www.cambridge.org/core/journals/journal-of-applied-probability/article/abs/asymptotic-behaviour-of-sample-weighted-circuits-representing-recurrent-markov-chains/25316A6A1AA832D6680D6C46FEEA48CF)、[环擦除、生成树与 Hamilton 圈](https://projecteuclid.org/journals/electronic-communications-in-probability/volume-5/issue-none/Loop-Erased-Random-Walks-Spanning-Trees-and-Hamiltonian-Cycles/10.1214/ECP.v5-1016.pdf)。计划把同一求解过程内的边频数看作守恒流，检验整圈分组与相同用量的独立打散有无差异。原链方向为一次任务的出边到另一次任务占用的头，圈在此图上闭合仍可能使真实任务序断成多圈。

- T73 使用[逆最优输运](https://arxiv.org/abs/1612.09585)的已观测匹配训练视角，以及 [Fenchel–Young 损失](https://www.jmlr.org/papers/v21/19-021.html)的凸共轭梯度。所有标签是当前图另一次计算的强解或同轨道以后得到的解。真实赛时看不到答案，推断要从当前解、先后和可算边特征出发。双随机矩阵只表示边际，不保证能重成单圈或满足窗口。

- T67、T75 的假设在相邻文献中也叫[保行列式的随机矩阵](https://www.stat.berkeley.edu/~mmahoney/pubs/NeurIPS-2020-double-descent.pdf#page=7)。[Marcus 等的随机换位](https://www.cs.yale.edu/homes/spielman/PAPERS/IF4.pdf#page=9)和[截尾链的随机补矩阵](https://pure.rug.nl/ws/portalfiles/portal/66609296/1.4804191.pdf#page=4)分别提供分布生成与消去外部状态的背景。此处关心的是随机置换给定每个分量含有指定标记后，跳过未标点的精确条件分布、可行区间与保持的矩，而非仅求转移链稳态。

- T78 参考 [SOP-3-exchange](https://people.idsia.ch/~roberto/SOP.pdf#page=30)、[带先后关系的 ACS](https://arxiv.org/abs/1705.01076)、[按 setup 时间限制局搜](https://arxiv.org/abs/1501.05882)和 [Gibbs 条件更新](https://wrap.warwick.ac.uk/id/eprint/187183/1/WRAP-Solidarity-Gibbs-samplers-the-spectral-gap-24.pdf#page=11)。这里不假设固定的 setup 上界能筛掉本题的有用动作，也不由一般谱隙结论声称快速混合。真实任务的费用依赖全部前驱。选定一对后，对其它件固定相对顺序的条件分布尝试一次扫描计算。先与完整穷举对拍，再检验知道这些条件概率能否改善未来决策。

- T80 对照 [k-opt 的路径与最坏情形](https://arxiv.org/abs/2402.07061)、[dynasearch](https://www.sciencedirect.com/science/article/abs/pii/S0167637705001008) 与本地 [T48](pentagon.md)。六条有向切口、总费与全部位置约束都在本题内处理。此次允许两个动作在原序上有交叠影响，目标是用一个非零行列式就恢复互相影响的精确代价。文献的指数步数界不限制一个已知根的小邻域的实际扫描速度。


- T82 [先后约束顺序的动态规划](https://pubsonline.informs.org/doi/10.1287/opre.26.3.444)、[分组顺序问题](https://www.sciencedirect.com/science/article/pii/S0305054820301805)，以及 [R16 D05](../r16/RLAR-D/conflict05.md) 与 [T59](thread.md)。从输入的先后关系选择一组需联动任务，要求该组和其余任务分别保持原序，用两条链的前缀作为状态。求的是切线最优，窗和先后结构逐次判断，真实预算与原分单独复算。

- [有 LIFO 缓冲的重排](https://arxiv.org/abs/2106.15901)、[圆图独立集实现](https://doi.org/10.1145/1412228.1455265)和[带交货期约束的重排](https://link.springer.com/article/10.1007/s10951-022-00751-9)。T86 不预设移动对象或同向入栈，选择圆上不互相交错的三切旋转。两组之间的相互作用由父内段平移传给窗，保留真实邻接增量、传播费和 DAG 约束。先用小规模直接追踪所有旋转后的原序来检验。另对照本线 [S10](structure/ROUTES.md) 的可变间隙流和旧 [F1](../round14/global/README.md) 的嵌套分组。


- T87 对照[按转位分析断点图](https://acgt.cs.tau.ac.il/wp-content/uploads/2017/02/transpositions-IC06.pdf#page=6)、[重排和换块](https://link.springer.com/article/10.1186/1471-2105-10-398)与 [T47 的本题充要条件](weave.md)。相交图用于合并不能分拆的圈。此处不求基因序列距离，检验的是带位置窗口、任意有向邻接和二元传播费的一步精确最优域，另检验整条转移落在这些子类中的比例。


- T88 的[凸二部匹配与区间约束](https://www.ps.uni-saarland.de/Publications/documents/thiel2004efficient.pdf#page=55)、[单位任务与多个区间](https://pubsonline.informs.org/doi/10.1287/opre.32.1.80)，以及 [A 的 WICKET](../dot-48h/A/H00-r-handoff/A-lead/WICKET.md)。本题每个任务只有一个整数区间，已有一个结构合法的根，强化后的前驱释放和截止均单调。研究在一张表中计算每个旧段任意内部重排后能保留的最远整体平移，不能将同样推断用于不连续的槽集。


- T89 [带约束的列生成定价](https://www.sciencedirect.com/science/article/pii/S0377221714004123)。这里只在已有根上分离单个可直接定价的奇圈，没有把一般有资源约束的基本路当成可多项式求解。对全部嵌套圈的结论需用 T47 的费用与先后分解另证。


- [静态区间最值的线性建表](https://codeforces.com/blog/entry/78931)、[笛卡尔树与常时询问](https://cp-algorithms.com/graph/lca_farachcoltonbender.html)。T91 的新问题是删除相向搬移里两个落点的联合限制，可分后所用区间最值是标准原语。验证代码优先用重叠稀疏表，按实际预处理和单次扫描记录总成本。


- T93 联系[置换的亏格与循环数](https://dept-info.labri.u-bordeaux.fr/~cori/Publications/coriHetyeiSubmission.pdf#page=3)、[主子式单模的反对称矩阵](https://www.math.uwaterloo.ca/~jfgeelen/Publications/pumatrices2.pdf#page=5)和[圆图与单模性](https://www.sciencedirect.com/science/article/pii/0012365X87901324)。本轮从题目真实全对费减掉旧根接缝价格直接推导整数像、亏秩与删边。邻近文献提示结构可能已有不同表述，没有作首创认定。


- 11:24 北京时间，[公开榜](https://codeforces.com/api/contest.standings?contestId=2291)仍为 CODING。HuanF 322，476 条，峰值 [911.834](https://codeforces.com/contest/2291/submission/402412795)，最近正分 [910.895](https://codeforces.com/contest/2291/submission/402530127)。榜首与次席仍为 915.056、915.028。本人未作新提交。
- 11:50 抓取 A H35-before 提交 e361bfc76f84596e538d7cddd7384d7d0bce1a4f，四个 STAGE-H35.md 均注明无新增实测。除[主线](https://github.com/HuanHuanHuanFFF/ICPC-2026-Online-Challenge-2-powered-by-Huawei/blob/e361bfc76f84596e538d7cddd7384d7d0bce1a4f/research/experiments/dot-48h/A/H35-before/A-lead/STAGE-H35.md)外，重点核 [R1440](gangway.md) 的纯费下降和逆命题。A-blank 的强制相邻最小费与 A-lead 的推荐项要和 T47 的局部受限域区分；A-incumbent 和 A-lead 讨论的父本端口宽度与这里的 T93 费用误差秩不是同一个矩阵。


- 北京时间 12:00:16，再核 [CF 榜](https://codeforces.com/api/contest.standings?contestId=2291) 与[本账号状态](https://codeforces.com/api/contest.status?contestId=2291&handle=HuanF&from=1&count=1000)。CODING，HuanF 排名 324，共 480 份，最高 [911.834](https://codeforces.com/contest/2291/submission/402412795)，最近正分 [909.980](https://codeforces.com/contest/2291/submission/402532084)。前三 [Wi1l_ 915.056](https://codeforces.com/contest/2291/submission/402511394)、[mahiro_zcy 915.028](https://codeforces.com/contest/2291/submission/402467497)、sZoom 914.977。没有据此推断具体算法，也没有由本线送测。

- T100 用[推断的对偶分解](https://people.csail.mit.edu/dsontag/papers/SonGloJaa_optbook.pdf#page=1)、[部分最优保证](https://proceedings.mlr.press/v89/bauer19b/bauer19b.pdf)作为小域因子约束拆分的参考。当前先按换头圈求分数上界，对旧序的相邻倒置作精确二分，对窗与祖先另作检查。不给对偶算法的未实现性质背书。真正非线性分数必须重建后复算。


- 12:30 重读 [A H35-after](https://github.com/HuanHuanHuanFFF/ICPC-2026-Online-Challenge-2-powered-by-Huawei/blob/2cc40244b04f96ffa6e957c181e9b28c9ed6cbee/research/experiments/dot-48h/A/H35-after/A-lead/reports/H35-review.md)。A 对照中 AL192 历史回执 [911.692](https://codeforces.com/contest/2291/submission/402522065) 仍低于 AL262。局表能分别扩张不保证共同可扩张，所以 T100–102 都要求整体重建和真实检查；报告没有新的已验证可执行原件。B H35-before 同时给出[共用位置费用](https://github.com/HuanHuanHuanFFF/ICPC-2026-Online-Challenge-2-powered-by-Huawei/blob/cd5d9ef9aad40c4e4b89819062ee4e1328ffd6a5/research/experiments/dot-48h/B/H35-before/research/experiments/dot-b48/edge_slack_flow175_math.md)和[时序对偶](https://github.com/HuanHuanHuanFFF/ICPC-2026-Online-Challenge-2-powered-by-Huawei/blob/cd5d9ef9aad40c4e4b89819062ee4e1328ffd6a5/research/experiments/dot-48h/B/H35-before/research/experiments/dot-b48/edge_time_dual175_math.md)。这些可对真费用给单向界，T101 处理给定块形状上的二次误差，假设不同。

- T103 采用有向欧拉回路的 [BEST 定理](https://www.cip.ifi.lmu.de/~grinberg/t/22s/lec16.pdf#page=11) 与[概述](https://mathworld.wolfram.com/BESTTheorem.html)。所有边均带不同标号，指定首边，平行运输边最后按阶乘扣除。活动缝必须真的换头，因此不能直接把无禁止条件的欧拉回路数当答案。关键验证是同桶不动点容斥和树数行列式的交互。


- 12:46 获得 B 的 [H35-after](https://github.com/HuanHuanHuanFFF/ICPC-2026-Online-Challenge-2-powered-by-Huawei/blob/b65e8ed134cdbd9700d006d22bc86df925140c31/research/experiments/dot-48h/B/H35-after/research/experiments/dot-b48/H35_REVIEW.md)。其新费用松弛没有新增编译、测试或可交候选。B 保留 AreaPairs 作配对类对照，不能由 ProbePrice 的初测峰值忽略已知超支。当前分支不合并这些只读材料。

- 北京时间 13:02:28，[CF 官方榜](https://codeforces.com/api/contest.standings?contestId=2291)仍在 CODING。本账号 482 条公开提交、排名 325，初测峰值 [AL262 911.834](https://codeforces.com/contest/2291/submission/402412795)，最近正分 [910.710](https://codeforces.com/contest/2291/submission/402533375)。前两名仍为 [Wi1l_ 915.056](https://codeforces.com/contest/2291/submission/402511394) 和 [mahiro_zcy 915.028](https://codeforces.com/contest/2291/submission/402467497)。这些记录与本地候选无关，未作正式提交。


- 收尾 13:05:21 再查[官方榜](https://codeforces.com/api/contest.standings?contestId=2291)与[账号回执](https://codeforces.com/api/contest.status?contestId=2291&handle=HuanF&from=1&count=1000)，阶段 CODING，HuanF 排名 326、482 条，峰值 911.834、最近正分 910.710、前三分数和 13:02 核对相同。
