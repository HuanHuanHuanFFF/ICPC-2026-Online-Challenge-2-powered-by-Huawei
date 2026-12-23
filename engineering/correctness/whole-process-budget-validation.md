# 局部合法不等于整稿合法 / Whole-process feasibility under hard budgets

对有预算的排列输出，应独立检查三件事：是不是完整且无重复的排列、每一条先后弧与位置窗是否成立、按整数定义重算的完整费用是否不超过限额。程序记录“候选已修复”，不等于最终写出的就是那个候选。

[60311 的原进程审计](../../archive/competition/evidence/validation/cold-fallback/current-60311-process-audit.tar.gz)保留了输入、进程出口和独立核验之间的关系：旧实现能正常退出却输出超预算结果。因此“始终合法”的无条件保证为假。这个反例没有测量线上失败率，也没有证明当时的后台分支曾保留可付输出。另一方面，后来在若干恰额家族修复成功，也不能替代普遍性证明。

重用这种测试方式时，保留被测源文件指纹、编译设置、原输入、原输出和独立检查结果。数学命题若需要所有中间状态合法，另行验证；与“最终输出合法”不是同一个判据。[历史审计及其后续纠正](../../archive/competition/knowledge/score-audit.md) · [冷分支的有限适用域与失败样例](../../archive/competition/knowledge/engineering-lineage.md)。

Keywords: feasibility oracle, independent checker, hard constraints, end-to-end validation, integer arithmetic, counterexample.
