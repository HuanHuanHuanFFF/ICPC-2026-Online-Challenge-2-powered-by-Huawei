# 12月19日北京 09:25 批次的稳定顶层

本目录的顶层源、证明、合成复核收据都列在同级 MANIFEST.sha256。新探索暂不再修改这些顶层文件。后续文件如有，在另一个子目录独立编号与校验。下列内容不是额外提交、也没有线上成绩。

- 读研究入口 README.md。最新一条的数学边界与来源见 PARENT-CYCLES.md、MOVING-CACTUS.md、TYPE-CACTUS.md、TYPED-SKELETON.md。
- 两组“普通”的自有生成器旧抽查只有 OWNED-PANEL-PLAN/RESULT 的 wide-dag-0 与 narrow-zip-0；其它扩展的 n=500 数据均为明确的自造机制例，不能外推普通强根表现。
- 在当前 moving_cactus.py 加入有限局部语言和可选强支配后，已把先前 new-moving-check.json 的全部数学字段实际重跑逐项比较（只剔除 CPU 计时值），一致。在当前版本上 two_parent_check.py 的 132 张小图逐费用/跨费用两模式和 n=500 独立有效前沿也已跑通。
- 同环境的官方 Lean 4.19.0 已再次读入 TypedCactusCertificate.lean 与 MovingDebt.lean，输出和保存的两份回执逐字一致。没有把数学归纳以外的完整 parser、Hall 匹配或全部新定理都称为 Lean 完证。
- 原始外来大文件、旧编译产物、临时日志、缓存与私有自有图的本地生成副本不在校验表。自造生成输入和整数见证在可复运行的脚本或相应 JSON 中。
