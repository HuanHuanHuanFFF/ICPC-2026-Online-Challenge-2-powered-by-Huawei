# 全局位置定价与对偶

**对象。** 排序费用为固定项加 Σ_{i≺j} O_i p_j，邻接收益与风险只计相邻有向边；全局位置价格是生成候选或给出界的工具，不替代完整真分。定价须区分边际价值、可用位置、竞争端口、必须搬动的人及硬预算机会成本。

**已有接口。** B 的 ProbePrice 使用匈牙利对偶价格处理竞争邻接提议，整稿 #402397191 = 911.497；这个回执不是该机制的单因果实验。B 的 interval_dual175_math.md 和 edge_time_dual175_math.md 是位置/时间松弛的起点。固定分离块时应对 (ΣO,Σp) 而非代表点计算跨块费。固定交换任务的次序费用完全可逐槽拆解，需要受限域的仿射共线条件；任意非共线集不能沿用这一等价式。

M 的两链证明给定全部先后边际 x 后，格路径的入出流确定，每格转向只有一维自由，用 O(ab+a+b) 检查相邻边际下限。在两链覆盖域条件下有完备判据；投影到一般 DAG 只提供必要条件，且期望费用不蕴含每条候选满足 B。H10 的三任务反例说明只枚举线性价格支持的标签会漏掉真实 log 最优；遇不到证书应说未证，不把无接管当作最优。

**下一关。** 让双边价格给出可验证的松弛界或可复现实物候选。预先锁定强制提案对照、随机/静态邻边价、位置价、真实成本重评；留出普通图验证它能否产生价格支持集之外、经过足额续搜仍有收益的新结构，并量化理论失配是否真的消耗预算。

**原证据。** 私有主线不可变提交 e42e341629603173dc30d27f668513c542669748 下：research/experiments/dot-48h/B/H00-handoff/research/experiments/dot-b48/candidates/B48-D175ProbePrice-Compact.cpp；同一 B 树 H28-before/.../interval_dual175_math.md、H35-before/.../edge_time_dual175_math.md；research/experiments/dot-48h/M/H00-r-handoff/proofs/51_twochains.md；Combo10h/H10-final/src/true_score_comparison_oracle.py。
