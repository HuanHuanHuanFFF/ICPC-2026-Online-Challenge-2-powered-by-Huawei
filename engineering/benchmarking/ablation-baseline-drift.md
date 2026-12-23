# 消融里的零并非总是基线 / Baseline drift in ablation studies

**问题。** 一次整程序对照同时涉及路径保留规则、位移刻度和扫描成本。能否把总差归给其中一项？

**失败的对照。** 两个诊断程序原本把参数 0 当作“关闭待测改动”。实际分支还关闭了路径长度选择，因此 0 号臂不是“其他条件不变”。另一轮的 6 号臂还触发了特殊长度上限。不论一次局部对照的数值多漂亮，这两个程序都不能单独识别想测的因果量。把已知问题的行保留为负证据，别把它们并入干净的基线。

**修正与边界。** 不传参数可以保留长度奖励；在同一程序的 32 张图上，两个诊断臂相对这个对照的均差分别为 −0.00052 和 −0.00263。这个再测消除了已发现的一个基线差异，不证明所有其他因素已解耦。整稿的独立留出结果和该单项消融必须分别报告。不同家族和不同核心上的差值也不能直接相减，当作某项改动的独立贡献。

[原始对照、失效原因与留出定义](../../archive/competition/knowledge/engineering-lineage.md#最后冲刺的路径选择与预算修复) · [数据与重放包](../../archive/competition/evidence/search-dynamics/path-selection.tar.gz)

Keywords: ablation, confounding, baseline drift, experimental design, paired holdout, process-level comparison.
