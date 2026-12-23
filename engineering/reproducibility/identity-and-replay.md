# 身份核对、确定性重算与重建 / Identity is not reproducibility

一份源文件的 Git blob 或 SHA-256 可以回答“是不是同一份字节”；它不能回答“编译选项是否相同”“这条分支是否执行”或“同一输入下还能得到相同结论”。一次提交号绑定的是整份程序，不是其中某个机制的因果贡献。

历史归档里有三种恢复状态：[旧包与重建边界](../../archive/competition/knowledge/recovery-fixed-structure-and-consensus.md)区分**原字节仍在**、**可从原观测重新计算**、**只余文字记载**。第二种应记录恢复脚本、输入指纹与差异；不能因为得到相同的汇总量就回填旧包的身份。第三种可以引用为当时的报告，但不标成独立复现。

[Lean 工程](../../mathematics/formal/lean/README.md)的认证清单体现了同一原则：某条声明的假设和传递公理闭包通过检查，不等于引用这条声明的整篇笔记或 C++ 程序也通过形式验证。对实测、纸证、形式化和未复现报告分别署明来源。

Keywords: provenance, content hash, reproducibility, certified declarations, evidence levels, deterministic replay.
