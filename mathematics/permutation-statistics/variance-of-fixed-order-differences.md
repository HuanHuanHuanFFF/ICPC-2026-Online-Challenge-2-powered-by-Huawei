# 两个固定排列的费用差方差 / Variance of the cost difference between two fixed orders

**Question.** How do inversion distance and squared rank displacement contribute separately to the variability of a pairwise ordering cost? The orders are specified before the random task attributes are drawn.

给两个预先固定的排列，记 $d_i$ 为任务 $i$ 从旧到新的名次增量，$K$ 为改变先后的无序对数，$e$ 为失去的真实有向相邻边数，不含首尾哨兵。设各任务 $(O_i,p_i)$ 独立同分布，有有限二阶矩，均值 $(\mu_O,\mu_p)$，协方差阵 $\Sigma$。同一任务的两项可以相关。两种顺序使用同一组抽样任务。有

$$
\mathop{\rm Var}(\Delta C)=
\mathop{\rm Var}(\mu_O p-\mu_p O)\sum_i d_i^2+2\det(\Sigma)K.
$$

证明可将每个改变先后的对按旧次序 $i,j$ 定向。换序费用增量为 $O_jp_i-O_ip_j$。各变量写成均值加中心变量后，线性项合计为 $\sum_i d_i(\mu_O p_i-\mu_p O_i)$。剩余项是中心变量的二阶行列式，每项方差 $2\det\Sigma$。对任意一个端点给定其任务后，该项的条件均值为零，因此与线性部分以及其他所有不同对的二阶项正交。求和即得。

若线性化边价也独立同分布、与任务独立，方差 $\sigma^2$，则边价差方差恰为 $2e\sigma^2$。以 $\lambda$ 给费用计价时，两项差的总方差为 $2e\sigma^2+\lambda^2\mathop{\rm Var}(\Delta C)$。这些是随机总体公式。真实动作是依据价表挑出的，约束、预算与择优会改变分布。

[模型与记号](../model-and-notation.md) · [含实际度量实现的原记录](../../archive/competition/knowledge/path-selection.md#用实际改边和位移衡量一次搜索跳跃) · [复核数据包](../../archive/competition/evidence/search-dynamics/path-selection.tar.gz)

Keywords: Hoeffding decomposition, orthogonal components, Kendall distance, squared displacement, permutation statistics.
