# 缓存究竟保存了什么？ / Snapshot validity and cache scope

A cache hit is valid only for the value being reused and for the interval over which its inputs stay invariant. Matching final outputs does not establish that invariant.

## 一个终值相同但缓存已过期的实例

对象是一份会更新的邻接表和其边界查询。在四次固定工作量回放里，终局和计数看起来一致。然而在第一份普通输入的首次查询，缓存的邻表仍含标签 333，真实邻表已删除它。这一帧足以否定“查询读取相同邻表”；记录没有证明返回的整数也不同，更不能推断每次运行都会变坏。[快照失效原证据](../../archive/competition/evidence/validation/measured-resources/boundrows-stale-snapshot-counterexample.tar.gz)

## 两种通过检验的复用有不同作用域

对于同一现有扫描组的原始价格格，一次固定回放核对了 26,790,018 次读取。对于按当前前驱、后继位置实时计算的边界，另一次回放核对了 269,304,776 次查询。前者是组内常量，后者依赖当前排列。即便两次逐查询检查都通过，把它们组合、跨扫描保存仍是新命题；已有六任务反例否定这个跨扫描假设。

[组内读数证据](../../archive/competition/evidence/validation/measured-resources/c441-anchor-price-equivalence.tar.gz) · [实时极值证据](../../archive/competition/evidence/validation/measured-resources/c441-live-bounds-equivalence.tar.gz) · [六任务反例](../../archive/competition/evidence/validation/measured-resources/C441-LiveBounds-AnchorBounds-joint-audit.zh.md)

**复用方式：** 写清依赖哪些可变输入、何时失效、比较的是输入还是返回值。在没有记录中间状态时，把结论留在“这些终局相同”。
