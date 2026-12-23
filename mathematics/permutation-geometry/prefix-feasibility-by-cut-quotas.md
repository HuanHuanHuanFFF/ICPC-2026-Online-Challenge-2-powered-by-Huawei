# 两组日期配额刻画给定切口的前缀可行性 / Prefix feasibility from two sets of date quotas

Fix the endpoint permutations and their stated precedence and position constraints. A certificate in this domain does not automatically add a budget or other objectives.

[对象与记号 / notation](../model-and-notation.md) · [保留原件 / source](../../archive/competition/evidence/geometry/parent-cut-quotas/CUT-QUOTAS.zh.md) · [证据所在目录 / artifacts](../../archive/competition/evidence/geometry/parent-cut-quotas/)

设A,T为原D/原窗几何合法的两个日历。对每名i定义 e_i=min(pos_A,pos_T), d_i=max(pos_A,pos_T)，共同顺序是两亲一致的所有姓名对。目标是判断指定集合S能否是某一条双距离通路上的日期t前缀；等价于能否在日期夹及共同顺序中把S排前t名。不涉及全局硬费B或相邻奖励。记F=A_t∩T_t,O=全集−(A_t∪T_t), M=A_t△T_t。
**充要条件**：
1. |S|=t，F⊆S、O∩S=∅。在两亲共同先后偏序内S下闭（M中两类红蓝之间无共同先后，实际只查两份二维实名偏序）。
2. 左端每h≤t： #{i∈S : e_i≥h} ≤ t−h+1。
3. 右端每k>t： #{i∉S : d_i≤k} ≤ k−t。
证明：左部所有提前的跨岸名有原末期>t，被区间裁出统一末期t。Hall区间[a,b]若b<t，只含原F中本就被夹在[a,b]的名，A自身有匹配，故自动合法；若b=t恰条件2。右部镜像。两区间匹配拼得不一定尊重D的日历。对倒置的两亲共同先后u≺v，将u,v的实际位置交换：因e_u≤e_v, d_u≤d_v且两者在同一侧，裁剪后的日期仍合法。越序对若跨侧则与S下闭矛盾。每笔交换严格减少相较A总序的逆序数，必终止并符合全部共同顺序（故原D）。由 dual-distance-gallery 定理，其恰落某条从A到T的真双距离通路。未用任何已知改善词。n=4反序亲本1234/4321，t=2，拟S={2,3}没破任何共同先后，但两个名字都最早2日，左配额违；不能省略配额。核验原费用时要用实体整词。
**推论**：在每一真实切口，所有可达实名状态是两条按最早/最晚日排序的嵌套容量列，与两个单色二维理想的交；仅以两色理想+高度筛会报伪可行。每个合格S都在一条由A_t连续单红出+单蓝进到T_t的合法前缀链上。可选局部交换时以两侧配额余量精确剪枝：若收名y退名x，左e_y>e_x只收紧h∈(e_x,e_y]；右d_x<d_y只收紧k∈[d_x,d_y)，各检查区间最小余量≥1。分别以移出名是当前理想极大、移入名是外部极小（同时换时可放宽一个彼此前驱）确保下闭。整条时钟另外必须真实只增一名，不把独立许多行的可行性误作可拼。

**关键推广，不再继承父母巧合。** 若研究目标从两亲的双等号路线改为**真实原D**+逐名同一日期带，充要条件仍完全相同，唯下闭改为**原D**下闭。因为A,T均真尊重每条原箭，原箭两端e、d仍同向。按A总序逆序数做上文两名交换即可恢复D；并不恢复、也不用遵守非D的两亲巧合次序。真实单切口上红蓝异色之间不可能有原D箭，只剩单色上的原D诱导子图。条件1可比共同先后弱得多。所有可付强解能否用此吃到廉价新词是独立实验。

---

原文中的文件名、复算命令和未改写的代码片段，以链接所指的原件目录及归档根为准。结论按正文给出的对象与假设解读。
