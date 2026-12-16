# 公开资料与可检验预测

以下只用公开信息作检索和方法对照。没有复用第三方求解源码。

|资料|本题差别、决定及可核验预测|
|---|---|
|[官方题面](https://codeforces.com/contest/2291/problem/A)、[比赛公告](https://codeforces.com/contest/2291)、[公开榜单](https://codeforces.com/api/contest.standings?contestId=2291)|三项乘积、硬预算、DAG 和窗口同时存在。独立验排列、分解 log 差，单列归零。初测总分不作终测预报|
|[SOP-3-exchange 原文](https://iridia.ulb.ac.be/~mdorigo/Published_papers/All_Dorigo_papers/GamDor2000informs.pdf)、[公开 LKH3 工程](https://github.com/c4v4/LKH3)|顺序约束下的路径重排、增量判罚可作高吞吐基线。这里总费用取决于整个顺序。仅按有向弧质量删边应漏掉有用的费用改进，检查成对分解|
|[有先后约束的旅行商 DP](https://www.sciencedirect.com/science/article/abs/pii/S0377221718305265)、[小规模配送题解](https://atcoder.jp/contests/awc0149/editorial/24333)|固定已访问集合时本题下一步输入长度确定，但同集合、同末点的质量、风险、费用仍需多标签。仅在变化前沿小或有额外支配时考虑精确拼合，先测同槽前缀差集宽度|
|[IJCAI 2005，利用 TSP 共识边引导局部搜索](https://ijcai.org/proceedings/2005/182)|本题的强制关系也造成共识，故不把高频边视为必选。统计新种子长跑的存活率及长跑中从未在五次短跑出现的弧|
|[Correa 与 Schulz 的单机先后约束调度](https://web.mit.edu/schulz/www/epapers/cs-mor-2005.pdf)、[Sidney 分解](https://pubsonline.informs.org/doi/10.1287/opre.23.2.283)|费用等价于加权完成时间加常数，原题还计方向相邻项和窗口。保序流只能单独解释费用。预期高约束图和稀疏图的费用成因不同|
|[Shapley 原文](https://www.degruyterbrill.com/document/doi/10.1515/9781400881970-018/html)、[Sequencing games](https://www.sciencedirect.com/science/article/abs/pii/037722178990427X)|采用随机加入次序的边际平均。这里的参与者为已选路径上可锁的有向接缝，价值是放松下界的上升量。检验效率恒等式与删边预测；不能把价值解释成删一边就有的真实收益|
|[Székely 与 Rizzo 的一维能量距离](https://www.sciencedirect.com/science/article/pii/S0378375813000633)|在密度轴比较原任务和锁定块的加权离散分布。累计分布之差平方应解释一次线性收费漏掉的交互，单条正价相加不保证安全|

北京时间 14:44 另读当时第 1、5、20 名的公开成绩元数据，分别来自[轨迹 1](https://codeforces.com/api/contest.status?contestId=2291&handle=mahiro_zcy&from=1&count=3000)、[轨迹 5](https://codeforces.com/api/contest.status?contestId=2291&handle=ywwuyi&from=1&count=3000)、[轨迹 20](https://codeforces.com/api/contest.status?contestId=2291&handle=Sakuya_maid&from=1&count=3000)。达到 910 以上的提交有 974、408、435 条，对应中位耗时 4906、4718、4843 ms。首次过 910 后的纪录更新次数 32、31、20，最大单跳 0.783、0.898、0.791。此截面按名次选样，无法推断算法类型或改动收益。保留正式时限下做渐进改进的可能，同时考察长时间是否还有足够的上升空间。
