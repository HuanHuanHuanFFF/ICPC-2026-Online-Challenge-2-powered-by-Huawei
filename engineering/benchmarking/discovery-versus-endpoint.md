# 可以事后重建，不等于可以在线发现 / Replay, discovery and equal-budget endpoints

给定已有高质量答案后能解释它，说明某种表示没有排除该答案。只给输入和截至当前的历史仍能独立找到目标，才说明信号在运行时可得。即便找到，付清构造、修复、排序、失败尝试的成本后，最后保留的有效答案也未必提高。这是三个分开的实验单位。

一个实例来自[给定父本的插值观察](../../archive/competition/knowledge/slot-barriers.md)：在指定的 433 对结果中，删掉所定义的跨开关交互会让 212 对低谷中的 210 对消失。它强力支持“这组已知端点的低谷对接缝敏感”，没有证明不看端点的程序会自主提出正确的联合变化。另一个实例来自[终程选择与失败对照](../../archive/competition/knowledge/engineering-lineage.md#最后冲刺的路径选择与预算修复)：即使某个中间构造合法，也会挤占同一预算下后程搜索的时间。

用于其他项目时，分别保存**给定信息、第一次在真实分支触发的时刻、同预算的最终输出**。如果只有回放证书，就按回放证书引用；如果只有固定历史输入上的一次成功，则保留这项发现，不把它写成跨实例增益。[原始观察口径](../../archive/competition/knowledge/search-history.md)。

Keywords: hindsight bias, target leakage, opportunity cost, end-to-end budget, replays, causal attribution.
