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

北京时间 14:44 另读当时第 1、5、20 名的公开成绩元数据，分别来自[轨迹 1](https://codeforces.com/api/contest.status?contestId=2291&handle=mahiro_zcy&from=1&count=3000)、[轨迹 5](https://codeforces.com/api/contest.status?contestId=2291&handle=ywwuyi&from=1&count=3000)、[轨迹 20](https://codeforces.com/api/contest.status?contestId=2291&handle=Sakuya_maid&from=1&count=3000)。达到 910 以上的提交有 974、408、435 条，对应中位耗时 4906、4718、4843 ms。首次过 910 后的纪录更新次数 32、31、20，最大单跳 0.783、0.898、0.791。此截面按名次选样，无法推断算法类型或改动收益。保留正式时限下做渐进改进的可能，同时考察长时间是否还有足够的上升空间。
