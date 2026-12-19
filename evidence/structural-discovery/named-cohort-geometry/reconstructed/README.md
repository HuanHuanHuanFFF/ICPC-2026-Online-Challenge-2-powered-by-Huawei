# 具名短词几何：12-19 重连后的独立恢复

只涉及用户自有 CF2291A 研究。所有代码、文档均为从本线程已知结论独立重建或明确标明的新工作；这里不把新字节冒充回滚前同名原件。未实交、未推送、未读取对手代码或隐藏数据。若远端另有旧日志，应将它与下列新包分别保存。

## 可直接使用
- **PhysicalCohort.hpp**：输入原始 n 项 DAG/窗，给定具名连续词，返回其 *全部* 可行物理起点；可对一处生成整份原生带标签可行排列。O(m+n log n)/词，非预算、非得分保证。**CanonicalExterior.hpp**：规范化 c≤n 行，保留任意槽子集上日期传播后区间匹配秩；全秩等价原标签+DAG 可行。
- **PROOFS-CORE.md**：两份头的证明及边界；任意碎片空位的“每个区间需要的格数≤出现色数”充要式；真实兼容条带的两翼固定。
- **COLOR-FAN.md**：两格兼容是完全多部图，真实/只取两端的尖锐二色极值；一般扇图全部生成树的原生 C=B 家族，n=500,k=5 的 10,401,949,801 vs 496 是几何反例，不是赛题得分。
- **OBJECTIVE-AND-FAMILIES.md**：一次包交换的原始费用、邻边和风险；可同时追踪每个起点；低宽松动后的精确最低费 DP；真非线性目标的上界和热根的“整个有限域不可能提升”证书；单标记时的一元分解与可求精确真分的二分量情形。
- **recovered-check.json、recovered-colors.json**：均系本次重连之后的新运行。前者独立原排列+任意二部匹配，非复用同一算法；后者验证两色极值、扇图森林和计数。两者均为自造小数据，n=500 数值直接按已证构造式计算。
- **PRE-RESET-INDEX.md**：仅为先前已观测结果的线索，不是此目录可下载的旧原始逐行数据。读强结论请区分健全的几何定理、有限硬预算抗压、和线上分数。

## 复核
在此目录运行：`c++ -std=c++17 -O2 -Wall -Wextra -pedantic -Werror check.cpp -o check && ./check`；`python -B color_check.py`。位置均从 0 起，闭区间，代码不引入外部依赖。除了显式 C=B 合成例和在限定族内的逐次精算，一切几何支持均不能自动推出硬预算或分数。

## 本次恢复后额外研究与内核状态
- **INVERSE-CALENDAR.md、inverse_calendar.py**：二值的所有单片答案把所有可能规范表精确限制成嵌套二部图匹配；分别求“存在/所有解释可留的碎片”。`python -B inverse_check.py` 可重查 n≤6 所有 1,154 个规范表，见 new-inverse-check.json。
- **RecoveredWindow.lean、lean-4.19-check.txt**：本次官方 Lean 4.19.0 重新核过规范表的整窗充要条件、极小坏窗等价、四格碎片反例、任意真前后缀下的包费用恒等式。归一化算法、全部 Hall 结论与逆问题计数不在此次 Lean 证明之内。复核命令 `../.tools/lean-4.19.0-linux/bin/lean RecoveredWindow.lean`。
- **ORDERED-BLOCKS.md、ordered_blocks.py**：任意 DAG/窗、固定顺序的多个具名短词，全部真实起点向量恰是布尔蕴含图的闭集，可精确优化任意非凸的可分座位价格。`python -B ordered_check.py` 与 `python -B ordered_systematic.py` 检查原生全排列及 1,830 个系统四项模型；后者还构建一张 500 项/5 词/933 条 DAG 边的自造图，产生 2,422 节点/9,986 去重蕴含；单次 Python CPU 建图 .048s／价格最小割 .176s，非赛场性能。
- **PROJECTED-FEE.md、projected_fee.py**：闭包结合原始全对费用的严格下界；异质 n=500 的一个区域中 121 个几何可行的起点对皆被证超预算，另一个原始排列确满足 B。并非任意异质费用都精确。`python -B projected_fee_check.py`。
- **CIRCULAR-TARIFF.md、tariff_cut.py**：外部 O/p 共同但 p 各异时，低价块间隙层在圆周上连续即可把真费用重排写成凸间距；两具名块总满足。一般几何与异质比下给严格下界。非圆周的真实 n5 反例划清了阈值割表示的边界。`python -B tariff_check.py`。
- **OrderedCertificate.lean** 再核排序后原始 Hall 需求的 meet/join 闭性、排除矩形的阈值蕴含等价、任意标签两块全对费分账、异质示例适用的通用间距下界。先 `lean -o RecoveredWindow.olean RecoveredWindow.lean` 再 `LEAN_PATH=. lean OrderedCertificate.lean`；真实回执 `lean-ordered-check.txt`。不是完整 Hall 或最小割算法形式化。
- **GUARDED-SWAP.md** 证明何时可同时添加许多外部身份先后边，还保每个保护钟点的原预算/真实非线性最高分；含完备的合成正例，也明确预登记普通/窄窗抽查新增真分安全边为零。复核 `python -B swap_check.py`。
- **OWNED-PANEL-PLAN.md / OWNED-PANEL-RESULT.md** 是两张自有预登记输入的非调参对照。宽 DAG 无额外几何过滤，硬费未决；窄窗两词事件精确超支，但简单 Smith 已够二值拒绝。完整四钟原始整数对偶与实际排列 `new-owned-narrow-dual.json`，完全独立的原生验证器 `native_cert_replay.py`。输入由已核 Git blob 的 owned_reference_generator.py 重生，无需附几 MB 原文件。临时生成目录和编译产物不在清单。
- **LOCAL-GROUPS.md / local_groups.py**：固定有序成员集合，但块内可选任意拓扑序或有限语言；联合几何仍是闭包，可独立求所有块的原始内部最低费，同质外部时一次最小割便得真硬预算。见 `python -B group_check.py` 和 new-group-check.json。
- **TYPED-SKELETON.md / typed_skeleton.py / typed_patterns.py**：固定外部“类型词”而非实际顺序的严格几何、跨型有向禁形充要、最细共同非交叉分型，以及同型同费的硬 B 交叉。两批原生验证见 new-typed-check.json、new-pattern-check.json。
- **TYPE-CACTUS.md / type_cactus.py**：非交错类型词、固定具名词钟点时，任意异质原全对费精确按型分账，所有真邻边只经宽度二接口；精确硬费/风险/非线性分，不能外推全题。n500 的 2^214 个真实事件方案完整整数前沿由独立片段法核实，见 new-cactus-check.json。
- **MOVING-CACTUS.md / moving_cactus.py** 将非交叉类型骨架推广到多个具名词起点完全可动；原费 min-plus 差额望远镜，以 B−真最低费而非绝对 B 记账。n500 实际 4^10 个合法钟点＋2^216.219 个真实身份安排，完整原目标已独立核对。另 `TypedCactusCertificate.lean` 已经官方 Lean 4.19 重核有向禁形充要、异质嵌套原费分账、守 B 等式与四项不可分反例，未宣称整个解析器形式化。
- **PARENT-CYCLES.md / two_parent.py**：两份真实亲本自动生成精确的逐外部秩二选域；不需预先同费分型。相对偶环、O(c²) 最省整型固定、局部合并小交错分量、可动具名词、原始硬 B 和真得分共同求解。n500 两父没有任何非平凡相同标签前缀，2^241 个外部组合；有限合成域真实最优与独立原片段的整张 1,204 条跨费用有效前沿相等，非普通或线上提分。源码、500 标签见证、父母/最优原费质量风险见 new-two-parent-check.json。
- **MovingDebt.lean / lean-moving-check.txt**：恢复后官方 Lean 4.19.0 核过任意有限解析树的真实差额望远镜、子树不可负债越额剪枝，以及同一未来费用/风险/收入支配；不含整个解析器形式化。
