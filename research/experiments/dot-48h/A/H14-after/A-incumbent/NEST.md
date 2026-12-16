# A25: 交织窗口的分解

设已有满足先后和位置窗的排列，但预算可能不满足。按当前排列编号位置。对一个尚未分解的槽集合 S，在其保序压缩坐标内，如果原占槽 i 的任务允许占用槽 j，画 i→j。允许域是包含 i 的闭区间。外部先后约束按下文转成当前坐标内的单任务上下界；内部的前驱最早值和后继最迟值也可以传递。只要求这些界是必要条件。

1. 每种可行重排都给出从旧位置到新位置的置换，分解成有向圈以后，任务只能在自身的强连通分量内移动。
2. 若两个不同分量出现 A-B-A-B 交错，则从 A 的首点通向第二点的分量内路径必然有一条弧跨过 B 的首点。出弧邻域连续且包含源点，这条弧的源点也有边去 B 的首点。同理 B 有边去 A，矛盾。因此分量位置跨度不交或严格嵌套。内分量两个位置之间不可能夹有外分量的槽，否则也会交错。不同分量并非必然占据连续槽。
3. 对分量之间的先后边，若 A 外 B 内，A 的一个任务相对 B 中某个指定任务的先后，等同于它相对 B 整组的先后。故可要求 A 任务位于当前 B 任务位置正确的一侧，与 B 的具体指派无关。B 的内任务也可使用 A 的当前位置作限界，因当前见证已经合法，A 的位置限制不会排除任一 B 槽。如果两个分量不相交，跨边自动满足。可递归用新界求 SCC。
4. 对跨分量计费，A 相对 B 的每个任务只有全前或全后两种情况，交叉费用仅依赖 A 的指派与 B 的 O、p 总和。同理方向相反时只依赖外侧。分离时为常数。因此顺序费用是各分量单独函数之和（加常数），可独立最小化。令外部任务保持原位，槽 j 的一元费用为 P_x 乘左方外部 O 总和，加 O_x 乘右方外部 P 总和。分量内部再加已取 O 乘 P_x 即可做子集 DP。外部内分量的重新排列不会改变任何这种局部代价差。
5. 邻接收益不服从该加性：嵌套块的左右端和外侧相接，必须保留端点状态。当前只在没有预算内解的救援阶段使用，不声称处理完整非线性目标。若末端分量超过 21 个任务，或 0.85 秒分配用完，则跳过或提前退出，保留已完成且复核的改进，交还原救援流程。故仅全部处理完成时才保证费用最优，不能对所有输入承诺预算可达。

程序：Nest::run 由 nest.inc 生成，make25.py 和 compact.py 嵌入 A19-HullHeavy。独立穷检 nestcheck.cpp。nested25.py 以多层两岸槽构造可重现压力族，使用记忆化后缀枚举按剩余 P 计价求见证，再以见证费用作为预算；可选添加一批见证兼容先后边。work37 中控制使用真实单线程命令行。

补充：原始构造器按最早饱和截止期选择一个已释放、无前驱的任务。当剩余有合法排列时，任一可行排列的首任务都满足这几个条件；任意这样的选择也不会使剩余位置匹配失效。去掉当前槽后，只有新的最左前缀的容量减少；饱和点之前原先至少一单位松弛，饱和点及以后被挑任务也同时去掉。在区间二部图上 Hall 条件只需检查连续槽段。对已收紧到前驱不晚于后继的区间，任何忽略先后的匹配都可通过交换放反的可比任务修复先后，二者仍在窗内。以任一拓扑全序作逆序数势函数，可保证此修复终止。因此结构见证存在并不解决硬预算；新的 SCC 方法只针对后者。

构造补充：链并列时先按约束二分块，递增 O/P 的相邻逆序块合并，再全体稳定排序。代码只在传递约简后为不交链时尝试，并对所有窗口和原始先后边复核。此步即使未能给出预算解，也不会降低已留存的最便宜见证。

## A43-Canal：非连续槽、宽窗口与小可达层

基于 A40-Wave，在无预算首解时使用上述分解。槽集合超过 17 时不分配完整 2^k 表，而按层存储仍未排任务的位集。按压缩坐标收紧的窗在每层给出可用候选和当期必须发出的候选，后者若有两个则状态无解。用原图的传递前驱位集检查资格。固定外部槽与已排内部任务的全对费用同 A25；相同集合只保留最小已付费标签。一层内哈希仅做定位，每次合并还检查完整剩余位集，后向路径用 9 位任务号和上一层下标复原。没有用预算相关的非精确剪枝。

再加一条安全的动态交换支配。设在当前槽已有资格选 a 和 b。若 Oa≤Ob、Pa≥Pb、压缩最晚槽 ha≤hb，且 b 的每个内部直接后继 c 要么已经是 a 的严格后继，要么最早槽大于 ha，则存在一个最优解不从 b 开始。若某解先发 b 而后发 a，可交换两者。a 当前已有资格，b 最晚槽不早于 a，所有 b 的后继在交换后仍在它之后。外部约束已折成压缩窗。令 M 为两者间所有任务，含外部槽；先后费用变化为

    Oa Pb − Ob Pa + (Oa−Ob) Σ_{z∈M} Pz − (Pa−Pb) Σ_{z∈M} Oz ≤ 0。

要同时删去所有这种被压制的选择，在同费最优解中按依次出现的 (O,−P,作业号) 取字典序最小者。若 O、P 相同只许较小号支配，故任何被删选择都将产生更小序列，矛盾。此处只用于最低费，未对邻接目标作类似主张。

资源保护：每层最多 108000 个不同位集，全组件最多 7900000 条父指针。单次救援在预算不足时额外分配至多约 1.27 秒，若触达上限丢弃未完成组件，交还原算法。只有完整处理组件才有其最小费用保证，不用超时结果宣称完备。编译 build43，测试 work61。canalcheck.cpp 让所有小组件也走稀疏层，另一次编译 COLLIDE 将所有集合映射到同一哈希。spine43.py 用多层左右岸+每层长链交织的合成族，以各链已完成长度为键、向未发 P 计价的独立后缀递归设置精确预算，保存每个实例的合法见证。外部相对位置按层固定；解完外层重新排序不改变对内层的交叉费最优次序。

## 内存审计 A43（2026-12-15 UTC，本机 GCC14 64 位 C++23）

build43mem 以 -fstack-usage 重编未改动的源码，memory43.txt 保存 size 与关键栈数据，mem43.py 用 wait4 的每进程 maxrss，mem43.jsonl 留下原始值及完整 CLI 结果哈希。rss43.cpp 只作压测，额外把全部 Canal 内存写满，再保留 70 MiB 垫片进入原主程序。重新生成输入使用 work61 和 work62。

- 固定区 text/data/bss = 290211/872/48440264 B，已含 Fee::fuse 的静态 33030144 B 回溯表。不能把静态区未触达的页一律视作不计费；下列估算全部计入。
- Canal 中两条向量各一次性 reserve 108000 个 88 字节的 Cell；trace 为 7900000 个 unsigned，index 为 262144 个 unsigned。每增一项之前检查容量，轮间 clear 或交换，setup 只在首次分配，实测 capacity 正是指定数，合计 51656576 B。组件之间共用，不随嵌套层数倍增。
- Nest 用迭代队列分解。每次分裂产生至少两个非空槽集，队列中各块与当前已弹出块互斥，总槽数≤500。小 DP 三临时向量只在当前 k≤17 成立时分配，最多 13×2^17=1703936 B；旧 minimumDP 三向量只在 n≤20 且在本过程前分配，16×2^20=16777216 B，已析构。为保守即使把两者同时计入，总计上述大项约 113.37 MiB。图邻接表总长 2m≤10000，队列、拓扑、排序、临时向量均小，另有分配器、栈和标准库。
- 栈最大静态单帧为 tree 的 34640 B，Nest::run 30768 B，Canal::layer 6640 B。两遍 SCC 分别最多 k+1≤501 层，实编递归帧分别为208和128 B，互不嵌套。小图 exact 仅至多11层。没有在 SCC 递归帧嵌套组件表。
- 480/480/500 的两组精确夹层与一组并列链各一次，原 prod43 maxRSS 31756/35692/39788 KiB；刻意预填全部 Canal 并再额外保留 70 MiB 版 133572/133880/133768 KiB。全部合法且同输入终局字节哈希一致，最长 wall 4.453 s 以内。大项和实测均有显著余量，不宣称 GCC 外的容器扩容策略、分配器或平台计费完全相同。

## AI212 Banks: two occupied flanks around a fixed middle

New necessary stress (lead-supplied synthetic lock262-262791). n=482, four nested shells each 5 chains of length 22 and 42 fixed central slots. AI118/202/206/210/211 unmodified production binaries all failed: same order 2b702dcc3fa0 exceeds B by 595386238. Independent reconstructed integer charge agrees with both local scorers. Source protection is necessary even though AI118, AI202 previously scored official positives. The known failures exclude all five as terminal options as written. The mechanism below was developed independently; the lead indicated another worker also used a two-bank decomposition, no source from that worker was read.

Inside a decomposed component let p be its sorted physical slots. Admit the relaxed subproblem only when p consists of at most two contiguous runs (one missing interior interval). A transitive-before greedy chain cover uses ≤10 tracks. When a vertex has more than one mandatory predecessor chain, select one; discarded constraints are checked upon reconstruction. If the left bank has c slots, define q_i = number of jobs in chain i to be emitted on the left. Its earliest/last compressed windows bound q_i, and Σq_i=c. With no middle set c=0. For fixed q, each pair of chains must pay: the optimal mutual cost on their two prefixes + that on their two suffixes + all prefix/suffix crossings. Between i and the fixed middle M the only nonconstant cost is O_i(prefix)·P(M)+O(M)·P_i(suffix). Costs internal to the chain and external block are constants.

For every chain pair i,j make a forward table F(u,v) on two prefix lengths and backward table T(u,v) on the remaining suffixes. Their internal recurrences choose the last or first item respectively, charging only mutual fees:
  F(u,v)=min(F(u-1,v)+O_j[0,v)·p_i[u-1], F(u,v-1)+O_i[0,u)·p_j[v-1]);
  T(u,v)=min(T(u+1,v)+O_i[u]·P_j[v,end), T(u,v+1)+O_j[v]·P_i[u,end)).
Boundary (empty,empty) costs are 0, impossible terms omitted. The final pair lookup at u,v is F+T+O_i[0,u)·P_j[v,end)+O_j[0,v)·P_i[u,end). Store F and T in disjoint transposed blocks of one table, folding T into F as soon as computed. The recursion enumerating bank sizes updates its partial sum in O(d) per visited configuration, d≤10. Prune q branches that cannot sum to c, and partial nonnegative costs ≥ incumbent. Stop on a shared deadline or about two million nodes; no unconfirmed answer is applied. Precomputing pair entries takes O((k+d)²) time and space, about 2.1 MB buffered statically at the cap. The enumeration in general remains exponential in d.

**Why independent pair minima are simultaneously attainable.** For each bank separately, on each chain merge adjacent blocks whose O/P slopes are inverted, to nondecreasing order. Every prefix of an individual block has slope at least that block's slope; the invariant holds for singleton blocks and survives a merge of high A then low B (partial B contributes at no lower slope with no larger denominator than all B). Thus the lowest available block of slope α is a minimum-slope nonempty prefix of its own chain, and no other chain has a prefix of slope below α. Move this whole block to the front of an optimal schedule. Every external job y it passes has a suffix of that block remaining of P-mass w_y and slope ≤α, so the cost increase is at most w_y(αp_y−O_y). The weights w_y are nonincreasing along the sequence of passed jobs. Every partial sum of αp_y−O_y is nonpositive by the other chains' prefix bounds. Summation by parts yields no increase. Repeating proves stable global slope merge optimal, also for every two-chain projection (the projection has the same block lists and same tie order). Hence the sum of pair DPs, not just a lower bound, gives the exact relaxed minimum. Recreate one such merge for the chosen q only. Apply it ONLY after recount and full legal() on all constraints; if unachievable this tied optimum is not explored further and the original Canal fallback runs with t unchanged. Recovery is not complete for arbitrary windows or DAGs.

Build LIGHT=1 ./build212, ./build212check, ./work375. Independent reverse-fee oracle using each emitted O times total still-unemitted P compares every legal assignment of k=2..8 selected slots, with arbitrary outside jobs before, inside or after, ties, zero outputs, random windows and extra precedence. On 11,000 cases (782,271 legal assignments) direct banks succeeded on 8,547, all matching true minimum; 7,185 successful with interior gap, 3,047 successful in constrained modes, 525 equal-slope planted cases. 2,453 returned false without mutating t. Exercising the full component splitter with forced bank/canal branch solved all 11,000 exactly. ./work372 212 independently checks all four stress families. This is an attained lower-bound certificate only for the subproblem on success. No claim of global budget success on arbitrary instances.

## AI217 / AI218 exact slabs for arbitrarily many holes

Second failure family: lock264-264922, supplied synthetic n=488, four independent regions, each with 110 movable tasks and four 3-slot holes; extra precedence relations and nonuniform windows. lock264.py independently verifies the exact-budget witness, raw input hashes and both local score checks. AI212/213/214 original production all returned the same order b024f8f2cba4, cost 459847174 over B. These three are withdrawn for any further use without a replacement guard. The lead discussed a distinct pair-dual A* idea; no code from that line was read.

AI217 fallback between banks() and Canal::layer. The compressed positions p[0..k−1] may have arbitrary gaps. Match the transitive predecessor graph between left and right copies by augmenting DFS in topological order. Following each matching successor gives a partition into the minimum number of chains. All chains are mandatory orders; any ideal of scheduled tasks has a unique progress vector q, each axis a prefix of a single chain. Decline if the width exceeds 6, or the volume exceeds 17,000,000, or the last-axis slab exceeds 2,400,000 states. Keep the current and immediately previous last-axis slice in the same array: decode the remaining axes in increasing mixed-radix code, and overwrite each previous label just after its only last-axis consumer read it. Other incoming predecessors are already in the current slab. Keep only one byte per full cell, identifying which axis incremented. Above limits, DP and parent vectors need at most 36.2MB total using ordinary 8-byte ll and 1-byte char; they are not retained. Even adding the 51.66MB Canal buffer, static 56.76MB (AI218), and other smaller objects leaves margin against 256MiB.

For each job y pack the largest rank among its mandatory predecessors on each chain in a 10-bit field; use zero for absent predecessors. Each rank is at most 500. S places 1s at bit 9 of each used field. For a progress vector q encoded with those guard bits enabled, test ((q−need[y]) & S) == S. A field never borrows from another because 512−500≥0. Its high bit survives iff the needed prefix is reached. The test is made on q, not q−e_i, for a candidate last task y on chain i: y is no predecessor of itself. If y fits the compressed window at rank r=Σq−1, add the exact fee
 (u[r]+mass(q)−O_y) p_y + v[r] O_y
where u and v are respectively external preceding O and external following p in physical slots. Other terms are constant, so one integer label suffices. Recount after traceback is done by Nest::run, as for Canal.

AI218 removes almost all feasibility checks from the transition loop. Fix every chain progress except c=q_0, and let m be the sum of those fixed counts. A valid vertex in this row requires all fulfilled jobs' earliest ranks < m+c, all unfulfilled jobs' latest ranks ≥ m+c, and predecessor closure. Tighten each chain's lower endpoints strictly forward and upper endpoints strictly backward. For a fixed non-inner chain with a selected tip y and a next item z:
* its selected tip requires c ≥ l[y]+1−m and c ≥ needed_0[y]; also apply the packed check with the inner field set to 511 for all other chains;
* its next unselected item requires c ≤ h[z]−m and c no greater than the number of inner tasks strictly before the first task blocked by z.
Omit nonexistent endpoints. Only the tips need checking by transitivity and monotone tightened windows. On the inner chain itself, l[tip(c)]−c and h[next(c)]−c are nondecreasing; the former restricts c above, the latter below. Thus all prefix-admissible vertices form **one closed interval** or are empty. This is a vertex filter, not a claim every vertex lies on a complete legal path. From an admissible predecessor to an admissible successor differing by one job y, the former implies h[y]≥r, the latter l[y]≤r and every predecessor present. So after filling cells outside the interval with infinity, run an unconditional min over available predecessor axes, no repeated window or precedence tests. Clear out-of-interval cells even in previously used rows; otherwise old labels leak through the rolling slab.

Audit: the initial direct oracle erroneously compared the previous cached charge after slab() returned a changed permutation without caller recount; debug217out.txt preserves that check's first discrepancy. The production caller already invokes t.count(). Fixed the oracle to do so too; added nonuniform random multi-hole slots, independently folding outside jobs' hard constraints. ./build217check 217 and 218, ./work382 218 then 217: both methods matched 11,000/11,000 exact minima (772,555 legal sequences, 1,197 with more than one interior gap, 648 deliberately tied slopes) and the combined Nest and fallback matched as well. Timing isolation initial217clock.txt / initial218clock.txt on lock264 from a common greedy excess of 38568866815 to zero: 0.453419→0.073422 CPU s; replication in slab217clock.txt / slab218clock.txt 0.619021→0.085512. Each checked 4 separate components nominally 23^5 states (one was 6424176), no skips. Not timed proofs for all inputs.
