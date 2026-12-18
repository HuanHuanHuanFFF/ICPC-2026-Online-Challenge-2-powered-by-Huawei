# 已完成真程序配对复核
2026-12-18 11:35:22 UTC。正负均为合成本地原分；此表不预测官网。单线路分落在两份实体旧参考之间时，不计为“两边都赢/输”。
|组 / 方法|图数|差值均值/中位|均值两参考绝对差|分别严格压过/低于两参考的图|
|---|---:|---:|---:|---:|
|quarry-swift-cause / QuarrySpliceSwift|12|-0.008028 / +0.000000|0.037757|4 / 5|
|quarry-swift-cause / QPayHold|12|-0.005687 / +0.000000|0.037757|3 / 4|
|quarry-swift-cause / QSameOrder|12|+0.011200 / +0.000084|0.037757|5 / 2|
|quarry-swift-cause / QGate|12|+0.018557 / +0.000000|0.037757|4 / 4|
|pocket-inlay-whole / PocketInlaySwift|12|+0.011783 / +0.000000|0.027614|3 / 4|
|pocket-inlay-whole / InlayNoPriceSwift|12|+0.009038 / +0.000000|0.027614|3 / 4|
|pocket-inlay-whole / InlayPaidHoldSwift|12|-0.019390 / -0.004315|0.027614|2 / 5|
|trio-whole / TrioMedianSwift|12|+0.007516 / +0.000000|0.024253|2 / 3|
|trio-whole / TrioNoTierSwift|12|+0.012545 / +0.000604|0.024253|3 / 2|
|trio-whole / TrioShamSwift|12|-0.004470 / +0.000000|0.024253|3 / 4|
|trio-whole / TrioPaidHoldSwift|12|-0.006452 / +0.000000|0.024253|4 / 3|
|newfamily-confirm / QuarrySpliceSwift|12|-0.034727 / -0.008995|0.041810|1 / 5|
|newfamily-confirm / PocketInlaySwift|12|-0.003093 / +0.000000|0.041810|3 / 2|
|newfamily-confirm / TrioMedianSwift|12|-0.018540 / +0.000000|0.041810|4 / 4|
|newfamily-confirm / PocketReachSwift|12|-0.021510 / -0.000292|0.041810|4 / 5|
|circuit-whole / TrioCircuitSwift|12|-0.029581 / -0.000270|0.046244|1 / 3|
|circuit-whole / TrioCircuitReverseSwift|12|-0.003275 / +0.000000|0.046244|2 / 3|
|circuit-whole / TrioCircuitMonoSwift|12|-0.021558 / +0.000000|0.046244|3 / 4|
|triolay-whole / TrioInlaySwift|12|+0.020441 / +0.000000|0.041036|5 / 3|
|triolay-whole / TrioInlayHolesSwift|12|-0.015049 / -0.005254|0.041036|2 / 7|

不同祖先不合并；JSON含每族、去一族敏感性、准确费用/邻接质量/风险及两参考输出SHA，TSV为逐图可复核表。
