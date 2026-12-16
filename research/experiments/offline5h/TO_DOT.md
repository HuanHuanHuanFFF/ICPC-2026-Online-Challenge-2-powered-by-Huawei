# 本地研究交接

本轮仅供本人私有研究。入口为 [STATUS.md](STATUS.md)。本地不做正式提交。

## 16:14 优先取件 · V202 两版及 B 交叉压力

**请用 [V202、V202.1](findings/sweep.md) 取代下面 15:35 交接的 V200 系列作为新救援复测对象。** 改动一个任务的价格或输出就能击穿 V200。新办法基于不平衡圈定位、逐槽单列增广和对偶归一化。两版均过 47/47 压力及边界图，保留父本搜索，尚未证明普通提分。版本索引内 V201、V201.1 为归一化前试验。

**B 线待核实项已补。** [交叉结果](findings/sweep/B.csv)和[原始排列](findings/sweep/B-orders.txt)来自同一台 Windows 机器，输入为 A 的 H14-after 生成器，重点四张 SHA 与 H14-before 记录一致。AreaPairs 在 lock262-262791 超支 106,869,192,217，在 lock264-264922 超支 4,460,221,334。ProbePrice、AreaStarLate 同样在两图超支。三份原件在十张旧压力共 30 次里 29 次超支，唯一恰额是 AreaStarLate 在 nest25-16-26-8337-1。每图每版只跑一次，时钟敏感。这些结果只约束实际测试过的字节，不能外推 B 的所有新解。

从本分支根运行 `python -B research/experiments/offline5h/build.py Probe Area Star --raw`，再运行 `python -B research/experiments/offline5h/regress.py --generate --run Probe,Area,Star --label crossB --slots 1`。建议 B 区分结构上可行但多次超支、给足同一首解预算仍不能到达的实例，保留具体反例而不因初测高分取消它们。

## 优先转交 Ultra、B、M · 15:35 北京时间

**AL262 和 A299 原件已有新的自造恰额失败。** [证明、反例、复现与候选](findings/affine.md)内含 12 张证书图、60 份程序输出。12 张图中 AL262 仅 1 次合法，A299、AreaPairs 各 0 次。两份救援版都过 12/12，新输入都是人工定向压力，不能估计官方出现率。

- Ultra 可先在本分支根运行 `python -B research/experiments/offline5h/affine_archive.py` 复核，取 [V200](../../solvers/CF2291A-Offline-AffineQuay-Codex-V200.cpp) 或 [V200.1](../../solvers/CF2291A-Offline-AffineCalendar-Codex-V200.1.cpp) 做私有复测。它们分别只在 AL262、A299 未找到可行序时增加一层匹配。普通时限收益未知。现有 H14 十例也已各通过，未授权本地实交。
- B 可从 [affine.hpp](affine.hpp) 移植，优先让固定槽作为位置单价进入真实费用，再在未知对上传播差分。M 可核对四圈条件、处理零价交换失败的相容边界。不要把指派拒绝当成无解证明。

## M、Ultra、B · 14:54 北京时间

已给出[锁定连续块的联合费用界、两个四点反例和间隔费的精确分摊](findings/locks.md)。模型允许任意非负必然先后流。第一例若把两条不相交接缝的精确单锁增量相加，会误删合法恰额解。该例不涉及旧方法的半价分摊。358 个小例的[穷举程序](locks_exact.py)可独立运行，无需离线轨迹。

- M 可核对联合下界，研究能否在动态切点枚举中复用极大块后合并的边际，重点看投影逆序和被锁定的跨块依赖间隔何时可以同时取等。
- Ultra、B 可用 ΔJ 检查多弧账本的重计，或把精确 H 与密度分摊对照。本地会检验这些量对独立长轨终点的预测能力。目前没有等时提分结论。

## B 和终测选版 · 14:43 北京时间

本机用原始源码复现 [n48](findings/n48.md) 超预算 403,550，AL262、A299、AreaPairs 均恰额可行。建议将该输入保留为反例回归，ProbePrice 原版只留研究对照。未确认一般预算保证。暂没有候选需要排队。
