# 公开资料与可检验预测

以下只用公开信息作检索和方法对照。没有复用第三方求解源码。

|资料|本题差别、决定及可核验预测|
|---|---|
|[官方题面](https://codeforces.com/contest/2291/problem/A)、[比赛公告](https://codeforces.com/contest/2291)、[公开榜单](https://codeforces.com/api/contest.standings?contestId=2291)|三项乘积、硬预算、DAG 和窗口同时存在。独立验排列、分解 log 差，单列归零。初测总分不作终测预报|
|[SOP-3-exchange 原文](https://iridia.ulb.ac.be/~mdorigo/Published_papers/All_Dorigo_papers/GamDor2000informs.pdf)、[公开 LKH3 工程](https://github.com/c4v4/LKH3)|顺序约束下的路径重排、增量判罚可作高吞吐基线。这里总费用取决于整个顺序。仅按有向弧质量删边应漏掉有用的费用改进，检查成对分解|
|[有先后约束的旅行商 DP](https://www.sciencedirect.com/science/article/abs/pii/S0377221718305265)、[小规模配送题解](https://atcoder.jp/contests/awc0149/editorial/24333)|固定已访问集合时本题下一步输入长度确定，但同集合、同末点的质量、风险、费用仍需多标签。仅在变化前沿小或有额外支配时考虑精确拼合，先测同槽前缀差集宽度|
|[IJCAI 2005，利用 TSP 共识边引导局部搜索](https://ijcai.org/proceedings/2005/182)|本题的强制关系也造成共识，故不把高频边视为必选。统计新种子长跑的存活率及长跑中从未在五次短跑出现的弧|
|[Voudouris 与 Tsang，GLS](https://www.sciencedirect.com/science/article/pii/S037722179800099X)|对重复属性加罚可能带来多样性，与保护共识的预测相反。R2 用同一时间表反转频数项检验；本题只改提案启发式，保留真分判断|
|[Glover 的 TSP 驱逐链](https://leeds-faculty.colorado.edu/glover/275%20-%20TSP%20Ejection%20Chains.pdf)、[3-opt 候选搜索](https://www.mdpi.com/1999-4893/13/11/306)、[Gumbel top-k](https://proceedings.mlr.press/v97/kool19a.html)|三切可分解，临时欠边能改变候选排序。这里存在硬预算、回退、估计债和离散噪声。预期强烈筛选后的候选噪声不再均值相同，先用原时钟重放定量检查。不能把独立连续噪声的精确采样结论直接用于有限精度及筛选后的程序|
|[Correa 与 Schulz 的单机先后约束调度](https://web.mit.edu/schulz/www/epapers/cs-mor-2005.pdf)、[Sidney 分解](https://pubsonline.informs.org/doi/10.1287/opre.23.2.283)|费用等价于加权完成时间加常数，原题还计方向相邻项和窗口。保序流只能单独解释费用。预期高约束图和稀疏图的费用成因不同|
|[Shapley 原文](https://www.degruyterbrill.com/document/doi/10.1515/9781400881970-018/html)、[Sequencing games](https://www.sciencedirect.com/science/article/abs/pii/037722178990427X)|采用随机加入次序的边际平均。这里的参与者为已选路径上可锁的有向接缝，价值是放松下界的上升量。检验效率恒等式与删边预测；不能把价值解释成删一边就有的真实收益|
|[Székely 与 Rizzo 的一维能量距离](https://www.sciencedirect.com/science/article/pii/S0378375813000633)|在密度轴比较原任务和锁定块的加权离散分布。累计分布之差平方应解释一次线性收费漏掉的交互，单条正价相加不保证安全|
|[Linearizable special cases of the QAP](https://pure.tue.nl/ws/portalfiles/portal/3935106/727226370771232.pdf)、[一般线性化判定](https://optimization-online.org/wp-content/uploads/2011/11/3255.pdf)|全排列带权反馈弧集的平衡三圈已有必要充分条件。原题部分任务不能换向，固定槽单独作用。R5 改查未定对图的环和及可行指派，预期不共线的受限序仍有精确费用证书。见[实测](findings/affine.md)|
|[VSR-LKH 论文](https://arxiv.org/abs/2012.04461)及[开源工程](https://github.com/JHL-HUST/VSR-LKH)、[NeuroLKH](https://arxiv.org/abs/2110.07983)|学习近邻优先级和节点势是可能的，标准 TSP 的边长与本题欠边、费用和时窗不同。R6 在本人同一条轨迹作双向干预，以另一组图实际修复的收益为检验。完整推理开销和接受控制另计|
|[Dynamic Hungarian](https://www.cs.cmu.edu/~gertrude/dyn_assign_techreport.pdf)、[单处改权的原对偶更新](https://www.sciencedirect.com/science/article/pii/S0020019023000753)、[不可比图](https://mathworld.wolfram.com/CocomparabilityGraph.html)|R7 的特殊点位置移动会改变很多真实费用，压缩成活动秩后却只替换一列。预期至多一次增广即可恢复完美指派。这里另需处理不可行槽、固定任务和先后冲突，单列更新不解决通用 DAG|
|[聚类旅行商问题](https://pmc.ncbi.nlm.nih.gov/articles/PMC9202618/)、[Breakout local search](https://leria-info.univ-angers.fr/~jinkao.hao/papers/ZouetalESWA2023.pdf)|本题没有给定簇或连续访问要求，DAG 和窗口可能反复强迫离开同类。先对已知人工类别检验匹配数与类内替换的分数贡献，再考虑结构性扰动|
|[成对取送 TSP 的指数邻域](https://arxiv.org/abs/2107.05189)、[调度中的 Dynasearch](https://www.imada.sdu.dk/~marco/Teaching/Fall2007/DM87/Files/Congram2002.pdf)|变换间的可分离性支持动态规划。本题仍有跨端口费用影响，R12 在单步循环子序列上利用前缀变化望远镜相消，测试同一组图从热身到冷根何时失去改善|
|[Aldous 与 Percus 对近优结构的扰动研究](https://scholar.cgu.edu/allon-percus/wp-content/uploads/sites/11/2013/08/pnas.pdf)、[本仓库的平方位置引导](../round14/chains/README.md)|前者研究随机优化模型中的扰动与距离，不能把其指数移植到本题。后者的单例没有分离目标质量与引导作用。R15 以不同总预算的独立解作目标，估计相邻奖励和平方位移引导能否转化为真分|
|[熵正则化及 Sinkhorn](https://www.gpeyre.com/ot4ml/myst/_build/html/sinkhorn/)、[Softassign 的收敛研究](https://proceedings.neurips.cc/paper/1996/file/c8ba76c279269b1c6bc8a07e38e78fa4-Paper.pdf)|R16 借用等式约束的交替缩放，测试时段内邻接流与位置边际能否彼此校准。未将离散排列的最优性或连续收敛保证带到固定轮数、带窗口的近似实现|
|[自适应退火研究](https://www.mdpi.com/2076-3417/11/21/9828)、[Record-to-Record Travel](https://www.sciencedirect.com/science/article/pii/S0021999183710107)|本题每次转移已选择一组变深候选中的最好前缀，不是对称单项提案。R20 检查条件采纳率和相对纪录的偏移是否比原采纳计数更适合控温；不引用通用最佳采纳率常数|
|[Hudson 等的 TSP 逐弧后悔值](https://mlanthology.org/iclr/2022/hudson2022iclr-graph/)、[多目标时窗 TSP 变邻域](https://www.sciencedirect.com/science/article/pii/S0166218X23004754)|这里没有已知最优标签，也没有旅行时间，窗口是排列名次。R22 只用当前输入估计相邻三条边在同一组时刻的相容程度。检验接触时间的边际与两端同时相容是否有不同的搜索收益。私有基线参见 Ultra 的 H14-before/A-blank/CALENDAR.md，A297 只在冻结末段测了相关边价。|
|[Potts 的带先后单机调度分支定界](https://pubsonline.informs.org/doi/10.1287/mnsc.31.10.1300)|费用是带常数的加权完成时间，但有额外槽窗及固定槽。R23 在精确可仿射的剩余子问题上处理先后，利用两个被反置行的逐槽强制代价做阈值选择。检验一条至数条反序时能否复用其余指派，在有限时间内给出完整证书。|
|[Focacci 等用优化下界过滤变量域](https://www.dcs.gla.ac.uk/~pat/cpM/jchoco/knapsack/papers/focacci99.pdf)|R23 的强制单槽代价可用残量路径精确求取。R25 先将多个先后条件写为非负乘子，拟把累计间隔开销与约化价合用。只有在同一份对偶下才能累计，不能加独立单锁的界。测试多条反向约束时的非零松弛差和实际救援。|
|[子问题间的消息传递](https://proceedings.mlr.press/v28/wang13b.html)、[一一对应及最小边际](https://ics.uci.edu/~fowlkes/papers/yfi-cvpr10.pdf)|R26 的子问题是全指派，额外条件是有向先后而非图像定位。利用全序阈值的单调性分别从两端移动槽价。预测用强制整行的真代价比只用约化价提高更多下界。不能据此断言全局 LP 最优或更快搜索。|
|[低维随机 MAP 扰动](https://arxiv.org/abs/1309.7598)、[路线选择中的相关误差](https://www.sciencedirect.com/science/article/pii/S0191261506000762)|R27 的三切与交换可多次提出同一待修复接缝。用最大稳定分布把部分扰动共享给该接缝，改变具有很多近似备选的接缝的优势。实际有截止、借记和离散伪随机数，不能把理想独立分布的结果用作程序概率保证。|
|[学习重启策略](https://ijcai.org/proceedings/2007/127)、[重启策略的连续时间研究](https://link.springer.com/article/10.1007/s00224-021-10041-0)|本题是定时择优，终点不同于首次命中给定阈值，且共享当前记录和在线估价。R28 做同总预算分段检验，不把首次成功的重启最优性直接用于末值。|
|[基于位置的单机链调度多面体](https://link.springer.com/article/10.1007/s10479-019-03180-8)、[时标调度有效不等式](https://www.sciencedirect.com/science/article/pii/S0167637715000309)|本轮 R26 五点例有两个任务共享同一个后继，不是互不相交的链。核对逐对位置阈值是否允许对同一前缀容量作冲突承诺，并用前驱集合的容量计数分离。没有对文献中的所有更强不等式声称新颖性或反例。|
|[Helsgaun 的 α 邻近度](https://www2.seas.gwu.edu/~simhaweb/champalg/tsp/papers/Helsgaun2.pdf)、本仓库的 [sprawl13](../sprawl13/README.md) 与 [infeas13](../infeas13/README.md)|R30 用有向指派取代对称最小 1 树，检验闭环额外费用能否帮主搜索选接缝。早期仓库已有指派对偶，以及等长不接触块的中点分支和单行再增广。R23–R26 的差异在全仿射费用域、按强制代价选阈值、逐秩传价和间隔余量，不将阈值二分本身当作新结论。|
|[SATzilla 逐实例选算法](https://mlanthology.org/jair/2008/xu2008jair-satzilla/)、[虚拟最优与最佳单算法](https://www.eecs.uwyo.edu/~larsko/papers/kashgarani_is_2021.pdf)|本题是同一时限下的期望分，家族信息只在自造图里已知。R31 用来估算可选程序的互补程度，再交叉交换初始顺序以区分热身与续跑。事后选择上限不能当作一个真实算法的成绩。|
|[Sontag 与 Jaakkola 的边际多面体外界](https://people.csail.mit.edu/dsontag/papers/sontag_nips2007.pdf)、[避开分数顶点的精确 MAP 推断](https://proceedings.mlr.press/v70/lindgren17a/lindgren17a.pdf)|半整、奇偶冲突与环不等式有已知二元图模型背景。R32 把任务—位置半整数边投影成交替圈变量，再把冲突抬回原变量。此处要求保持给定的所有位置边际，不能用一份合法序存在替代。|
|[多试探 Metropolis 与局部优化](https://www.tandfonline.com/doi/abs/10.1080/01621459.2000.10473908)、[变深驱逐链](https://www.sciencedirect.com/science/article/pii/S0166218X96001230)|R29 的多个状态来自同一修复链，既没有对称提案也没有重建反向集合，因而只保留给定链的过阈值事件。假设纯选最佳前缀可能浪费越过障碍的机会，验证时只看实钟终局。|

北京时间 14:44 另读当时第 1、5、20 名的公开成绩元数据，分别来自[轨迹 1](https://codeforces.com/api/contest.status?contestId=2291&handle=mahiro_zcy&from=1&count=3000)、[轨迹 5](https://codeforces.com/api/contest.status?contestId=2291&handle=ywwuyi&from=1&count=3000)、[轨迹 20](https://codeforces.com/api/contest.status?contestId=2291&handle=Sakuya_maid&from=1&count=3000)。达到 910 以上的提交有 974、408、435 条，对应中位耗时 4906、4718、4843 ms。首次过 910 后的纪录更新次数 32、31、20，最大单跳 0.783、0.898、0.791。此截面按名次选样，无法推断算法类型或改动收益。保留正式时限下做渐进改进的可能，同时考察长时间是否还有足够的上升空间。
