# 六张原图的实际任务数（全包通用勘误）

六份旧 owner dev01 普通图的原输入首行实际为：chain-braid 500、fee-front 500、directed-affinity 426、risk-coupled 478、wide-mesh 448、window-pins 384 个任务。此前报告中将它们统称为“500任务的原词/500图”是描述错误，应为“384–500 个任务的全长物理词/六份dev01图”。并不使用补零、截断或统一到500：所有检查器都从指定原输入/母词实际长度读 n，逐原词重新求全对费用、相邻收益/风险并检查 permutation/DAG/windows。所有原 SHA 和计数不改。

- risk-coupled 母词曲率平行四边形的四个原词均为478项。
- 16张原终态输U及两张 latent +8 胜表中的 fee-front 词为500项。另一张 wide-mesh 新词为448项。
- 原报价 sid32 将主卡向右移50位的 directed-affinity 词为426项。
- CardIncident/RepeatSeal 的全程序普通01 **chain-braid** 固定时钟仍确为500任务，这份图并非六图同源身份假设。自然三图 chain-braid/fee-front/risk-coupled 的真实大小是500/500/478。
- 原生报价总上界 `2 Σ_{l=1}^n min(5,n−l+1)≤4980` 使用 n≤500，是对全部六图都成立的合法上界，不因本勘误改变。

不会因此改写已经发布的证据 tar（摘要保持不变）。后续重用以各自 input SHA 加该输入首行 n 为准。
