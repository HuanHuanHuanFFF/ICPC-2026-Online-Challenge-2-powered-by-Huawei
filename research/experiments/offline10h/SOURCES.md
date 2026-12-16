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
