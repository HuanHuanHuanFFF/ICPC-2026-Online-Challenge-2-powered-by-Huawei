# 排列模型与记号 / A constrained permutation model

设有限标签集合有 n 个任务。一个候选是一份排列。若有有向无环图，每条弧限制先后；每个标签也可指定整数位置窗。与此独立，模型还可给出一个整数预算。**有共同端点不代表中间状态都满足这些条件**。

在使用成对费用的文章中，常数项为 C₀；标签 i 在 j 前时贡献 Oᵢpⱼ，故总费用 C=C₀+∑Oᵢpⱼ，要求 C≤B。相邻的有向边分别贡献质量和风险，总和为 G 和 R；Q 是固定的基础质量。在定义域为正时，文章中常用的比较量是 log(Q+G)−C/B−0.002R。单实例归一化系数、范围与舍入见[历史模型](../archive/competition/problem/MODEL.md)及被引用的具体文章。无窗口、无预算、均匀全排列等都是单独的数学域，不是默认假设。

“父本”是两个给定排列之一；“开关”是在特定表示中同步选择一组标签或位置，不等于移动一个任务。“原分”是一个特定输入上的数值目标，并非本资料库的统一单位。派生的曲线、偏序、矩阵或群作用只继承构造中明确保留的对象；不需要引入排程费用。

Common search terms: linear extension, position window, pairwise ordering cost, directed adjacency, feasibility, reconfiguration, scalarization.
