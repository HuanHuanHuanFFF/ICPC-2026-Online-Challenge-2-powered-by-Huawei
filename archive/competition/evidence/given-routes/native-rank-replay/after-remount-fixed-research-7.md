# 本席最新四项：同一双通道原轨迹，不同观察分母

下面均只读两张开发原图各两次旧的 C441 全记录。共同唯一数据依赖是① `evidence/given-routes/native-rank-replay/base/fixed-native-replay.tar.gz.part00..07` 按序拼接，得 SHA256 `8ae96b7721b9ef9f7440e26a61382fb8d9cda6f6d95fc552c35f1597d3877ede`。独立重放不用任一新解法、计算新词或复跑求解器。以下四文件均置于 `evidence/validation/fixed-replay-portability/`。

|文件名|Git blob|字节|SHA256|能验证什么|
|---|---|---:|---|---|
|fixed-clock-tick-contract.tar.gz|cd407bc8962e9dfaef32e5d597fe8f6a3aa2c5f1|4112|d54b4a3b868e198132b3c8443e81316e55eaeeee0f401340f101e3a7e22dbc20|四条原打印微秒差各自最大公因数为1；若原编译时钟宏与已核GNU环境一致，六位小数无损读回返回的clock刻度，而非证实物理分辨率|
|fixed-dual-return-contract.tar.gz|4f15bc4f5013b589d79a2a12d3ad00e0edc437dd|8209|ebcc704e7b896bdc1b1868bdff8a6979b999597b9f3cf7e7967994ed34f80e46|4,163次写后逐笔原门复核，274旁写均立即领先，344主写（5笔直写）当下仍应取更早旁词；最终四次全取主|
|fixed-dual-clock-occupancy.tar.gz|65a4371a88532ad4df76ffac717fd8a2fb8b6433|5782|e1e94fa45630210d53614f8d4dd3a46260b22754706006d6acdb338b20029595|旁账被选的事件份额只有13.18–17.17%，同轨打印CPU时间占比78.91–88.01%；不是取消旁路的实验|
|fixed-crossing-clocks.tar.gz|bad41a7136ed8aad938ab3fa7b45b5c3fc372bf8|7846|7bae204bb4fd3768972fcffad747ae9bcfe3d15d63a1d3854bf509c25440e11e|同图两次共同原生分数门槛的首次过线，在各三个具体点已排除同一整体时钟比例+截距；只显示原轨迹分数时序，原因未知|

亦见 `after-remount-fixed-research-6.md`（另一份旧54秒热记录的3项研究，仅共享证据分级意识，不是本表数据依赖）。以上四包合计25,949字节，包含计数、限界和可重算表。所有分数均是单图原分；既不认定实际线上分，也不建议通用求解或策略选择。
