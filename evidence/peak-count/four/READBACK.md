# 三角开关与仙人掌结论的复核顺序

本目录运行 `python -B replay_all.py`。保持断言打开。只需 CPython 标准库，已在 CPython 3.14 上核验。此命令只读已有输入、整数证书和预期输出，既不生成证书也不调用数值规划。字节哈希包含行尾。

## 选读

| 需要核查的对象 | 主证明 | 依赖或适用边界 |
|---|---|---|
| 四个不交三角的当前一般范围 | [两行和之差](mixed/DELTA.md) | [原始方向表与真实输入](README.md)、[全同向](MATCH.md)、[两个含普通组的方向](ordinary/TRANSFER.md)、[反向一组](ordinary/REVERSALS.md)、[两正两负列和](mixed/PAIR.md) |
| 充分大组数的精确极值与全部等号形状 | [满链中央窗口](eventual/README.md) | 依赖[全组质量回归](../odd-cycle-review/README.md)。未指定起始组数 |
| 不用渐近阈值的有限判断 | [缺态](eventual/MISSING.md)、[两单极端](eventual/TWO.md)、[三单极端](eventual/THREE.md) | 两、三组有限判断指的是单极端组数。全部三角形总组数可任意大 |
| 固定、稀少、正比例三种方向数尺度 | [三种尺度的衔接](eventual/TRANSITION.md) | [取整窗口](quantized/WINDOW.md)和[中心能量](quantized/TWO.md)给固定组数的更精细项 |
| 排除达到第一档的全部方向类后 | [方向类的下一档](eventual/SECOND.md) | 计数不处理保留最佳方向后只微调参数的情形 |
| 更一般的开关作用图 | [有界分量](BLOCKS.md)、[仙人掌](CACTUS.md)、[原分分布](SCORES.md) | 原分分布部分要求最大度为开关总数的低阶量 |

## 证书范围

[总清单](ALL-SHA256SUMS)固定 14 份各自独立的原始字节清单，以及本复核说明和[执行入口](replay_all.py)。同一主题后续收紧的证明另存一份小清单，既有原始记录保留。复核会顺序执行[首份证书的十二项核验](CHECKS.md)、[取整部分自带的独立检查](quantized/replay.py)，再逐个核对其他十六份输出。取整部分由它自己的 [SHA256SUMS](quantized/SHA256SUMS) 验证，不纳入总清单的 14 份。

这些证书只核对有限计算和构造。链的连通性、极限、条件方差和每个数学命题的量词仍应对照正文审阅。这里没有采用线上成绩或在一般输入上开发求解器。
