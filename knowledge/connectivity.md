# 连通性、骨架与协同重连

**对象。** 解是任务的单条合法排列。把首尾临时接到同一个哨兵后，可以用后继置换表示；保入度、出度的换边只保证得到环覆盖，不保证仍为单路，更不保证 DAG、窗或硬预算。区分已知目标的表示、给有限线索后的解码、无目标的发现。

**现有证据。** 对已固定的一组两尾交换，若交换端口互斥、效用可逐边相加、方向锁定已知，那么先各选最有利方向，再用物理环上的最小生成树支付连通损失，可得到此单层域的最优单路。冻结的 145 对已知刷新仅 1 对能由旧根的一层互斥交换表示；两层可以逐元素复原 145 对，其中 134 对暂时多环。这是表示证据，不是发现能力。二层交替坐标优化有三任务反例：停在 27，联合可得 28。单路最优也可能费用 41、预算仅 27。

M 的 T657 证明多组开关的所有合法真子集可在费用、质量、风险上同时严格输，合开却赢；T641 从一份真实自造图旧根独立盲找回已冻结目标，不能外推为多图终点提分。T678 则说明按两个分散宏观察到的低谷，不排除另一种细粒度走法可单调上升。H6 TrioScoutBondSwift 修复构造域内的拥挤：4 个指定目标由只能到 1 个变为全到；12 个自然暖父结果无变化。R 的 T105 只给定分箱及相对块序后重建；T105b 是离线举证，不是五秒构造器。

**下一关。** 先从输入和过往轨迹、不读已知目标地生成端口；按付费规则比较不修、单层、两层和较强续搜。分别记录首次连成单路、硬合法、与父本不同的结构、等时终分。覆盖了已知目标不等于找到了同分布新目标。

**原证据。** [M 的主证据与复核入口](https://github.com/HuanHuanHuanFFF/ICPC-2026-Online-Challenge-2-powered-by-Huawei/blob/bd50002a472e8e93138e5696ad90a6b0fa5dbbd4/research/experiments/dot-48h/M/H48-final/READ_THIS_FIRST_H48.md)；[R 的 T105 复现命令](https://github.com/HuanHuanHuanFFF/ICPC-2026-Online-Challenge-2-powered-by-Huawei/blob/94683efdfeceb691d8fd57fd8fc773ce3975f344/research/experiments/offline10h/REPRODUCE.md)。本仓证据定位：evidence/structural-discovery 内的 notes/PORT_MST.md、notes/TWO_LAYER_DUAL.md 和 raw/minimal-counterexamples.json；evidence/controlled-reconnection/landing-mechanisms 内的 fusion-gen/notes/FINAL-SUPPLEMENT.md。
