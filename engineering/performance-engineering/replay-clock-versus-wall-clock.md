# 时钟回放、固定工作量和自然运行 / Replay clocks versus wall-clock execution

An implementation can follow exactly the same decisions when fed the same external clock values and still stop at a different point in a natural timed run. Those experiments measure different properties.

## 怎样理解逐事件相等

固定一份 500 项输入以及外部时钟序列，档案记录了 498,750 个事件的 21 个决策字段和 49,436 个时钟返回。这样的比较能核对同一确定性输入流下的决策，不包括改变执行耗时后出现的新截止点。单次摘要或源码相似度也不能取代逐字段相等。[固定时钟与事件证据](../../archive/competition/evidence/validation/measured-resources/CaravanPacketQuota-evidence.tar.gz)

## 为什么还要重跑同一二进制

一份不改动的 ELF 再跑同一输入，目标值相差 0.211580307；这足以改变两个被比较改动相对这次基线的差值符号。记录只涉及两张图，不是平台噪声上界。固定工作量对照定位“做了什么”，自然同预算对照衡量“来得及做完什么”；不能互相替代。[同一 ELF 的对照](../../archive/competition/evidence/validation/measured-resources/same-elf-control-drift.tar.gz) · [配对消融与基线漂移](../benchmarking/ablation-baseline-drift.md)
