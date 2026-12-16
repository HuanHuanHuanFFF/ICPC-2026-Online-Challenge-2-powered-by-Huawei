# 公开依据与适用范围

- [官方题面](https://codeforces.com/contest/2291/problem/A)、[公告入口](https://codeforces.com/contest/2291)、[榜单](https://codeforces.com/api/contest.standings?contestId=2291)、[本人公开回执](https://codeforces.com/api/contest.status?contestId=2291&handle=HuanF&from=1&count=3000)。单点用原始分，初测 25 题与终测 100 题分开。失效为零。题面三项均重要，分开估计增分来源，用存档本地评分器核查。
- [Falkner 等的神经修复](https://arxiv.org/abs/2205.00772)、[学习局部搜索的开源工程](https://github.com/rlopt/l2i)、[AHC059 重构题解](https://atcoder.jp/contests/ahc059/editorial/15052)。本题全序费用、DAG 和绝对窗同时限制动作。T01 检查真正有收益的修复是单次还是多次采纳组成，再决定用短端点或较长续跑当标签。不能把其他题的加速倍数直接套用。

- [Smart Predict, then Optimize](https://arxiv.org/abs/1710.08005)、[决策树研究](https://proceedings.mlr.press/v119/elmachtoub20a.html)。T03 直接比较换选后实现的平均收益，有限政策集用整数网格精确评估。这里标签只是有限步采样，且原轨迹随政策改变，无法直接引用其统计保证。预测短步代理的最优权重会与整图净收益分离。03:12:30 [公开回执](https://codeforces.com/api/contest.status?contestId=2291&handle=HuanF&from=1&count=3000) 428 份，初测峰值仍为 911.834，最新正分 [910.856](https://codeforces.com/contest/2291/submission/402507558)。[Wi1l_](https://codeforces.com/api/contest.status?contestId=2291&handle=Wi1l_&from=1&count=3000) 915.033，4937 ms；[mahiro_zcy](https://codeforces.com/api/contest.status?contestId=2291&handle=mahiro_zcy&from=1&count=3000) 915.028，4906 ms。资源记录无法反推出程序机制。


- [Correa–Schulz 的先后单机调度](https://web.mit.edu/schulz/www/epapers/cs-mor-2005.pdf)、[分解与流](https://ideas.repec.org/a/inm/oropre/v51y2003i6p981-992.html)。T05 只对正长度和加权完成时间项做重新定价和分解，不把调度近似比迁移到有总预算、位置窗、邻接的乘法分数上。预期剩余的弱端点损失在约束度不同的图上可兑现性不同。


- [MTZ 类模型与旅行商表述](https://www-dimat.unipv.it/~gualandi/famo2conti/papers/tsp_formulations.pdf)、[费用循环流的势函数](https://publications.csail.mit.edu/lcs/pubs/pdf/rss-27.pdf)、[时间相关路线的 DP](https://optimization-online.org/wp-content/uploads/2020/01/7558.pdf)。T10 脱离全异标签，用固定指派最少总缺口、正环单位容量与带权费用轴；T11 以平滑距离在指派与位置之间交替。本题有硬预算与乘法评分，局部解不等于全局最优。预测一致的端口分组有机会比静态单点名次更有效。


- [熵正则输运与 Schrödinger 桥](https://arxiv.org/abs/1911.06850)、[OT4ML 缩放推导](https://www.gpeyre.com/ot4ml/myst/_build/html/sinkhorn/)、[顺序约束旅行商 DP](https://www.sciencedirect.com/science/article/pii/S0377221718305265)。T12 约束的是所有时刻访问量之和，每个顶点的期望一次不能保证每条样本路径恰好一次。有限轮斜率更新单独测量，不沿用指定边际投影的收敛保证。预测仅当长路径分布的重复被压低，接缝流才可能优于静态单点先验。
