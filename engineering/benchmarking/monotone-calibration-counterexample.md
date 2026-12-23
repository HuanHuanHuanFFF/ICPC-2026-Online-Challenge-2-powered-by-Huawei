# 正权重与单调校准的反例 / When a finite benchmark cannot be recalibrated

**对象。** 同一批 21 份实现，各自有六个开发输入的读数和一个独立记录的汇总读数。六维读数在同一坐标上可比较，越高越好。问题不是哪一个程序更强，而是能否存在共用的逐坐标非减函数 F，恢复该账本所有严格排序。

**一对观测就足够否定。** 若 y(A)>y(B)，但六个坐标 x(A) 都不超过 x(B)，则 F(x(A))≤F(x(B))，与目标矛盾。在冻结矩阵里，有一对在六个坐标上全部反向，最接近反转的坐标仍差约 0.011005 原单位。因此换非负权重、换共用的单调非线性映射，都不能令这对严格排序成立。也不能把观察到的这六项差值换算成另一评价域的改进幅度。

**更强的可验证结论。** 在外部总隔差至少 0.50 的 41 对中，原证给出一个非负整数组合，在六个开发坐标上全部反号；独立的十进制验证不依赖最优化程序的收敛。程序、家族、单次时钟噪声和择样在这份固定矩阵中没有分离。结论是“这张表不支持该类校准”，不是“开发测试没用”。

**复核。** 在仓库根目录运行 `python3 engineering/benchmarking/verify-fixed-panel.py`。它从[126 行原矩阵](../../archive/competition/evidence/validation/closed-loop-panel/archive-first-family/balanced-126.csv)和[证书](../../archive/competition/evidence/validation/family-mixture-consistency/result.json)检查域和数值，代码与[原验证器](../../archive/competition/evidence/validation/family-mixture-consistency/verify.py)仅数据位置不同。再读[单调映射的完整反例](../../archive/competition/evidence/validation/family-mixture-consistency/nonlinear-monotone-rank-audit/REPORT.zh.md)。

Keywords: benchmark transfer, distribution shift, isotonic ranking, Pareto dominance, rank reversal, calibration, fixed panel.
