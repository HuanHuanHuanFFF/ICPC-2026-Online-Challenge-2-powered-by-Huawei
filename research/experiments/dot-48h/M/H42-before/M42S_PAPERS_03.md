# PAPERS 03 | source-preserving private CF2291A research record


## 578_three_bridge_triangle.md

<!-- EXACT_SOURCE {"name":"578_three_bridge_triangle.md","bytes":3945,"sha256":"ffbb4fa510e6f9c11b731bd8f13d2ab2e9039c44454799748b7ed7ae05feb454"} -->
# T530｜恰三桥真费用能近线性，原始真分为什么不能照抄：它精确包含三部图三角权

T529 针对已给三圈的真约束**最低费用**。现在保持同一受限域解释评分：答复“都已是三圈，为什么不能把三道邻价也各自取最优？”不试图改进任何通用图算法。以下是固定三有向圈的结构界和直接评分账，不是一般全题的困难性结论。

## 在三桥域上，每个具体候选的真分仍可精确 O(1) 核算

写原含虚点主圈的切弧 u_i→v_i；外圈 X、Y 的选定切弧分别为 x_j⁻→x_j 与 y_k⁻→y_k，其中 rot(X,j) 从 x_j 进、至 x_j⁻ 出，另一同理。固定成路次序 X 再 Y，每个有向邻接量 W（取 S 或 R）十分精确地变为

    W(原三圈所有边)
    −W[u_i,v_i]−W[x_j⁻,x_j]−W[y_k⁻,y_k]
    +W[u_i,x_j]+W[x_j⁻,y_k]+W[y_k⁻,v_i].

进出虚点统一记0；若某圈是单点，任意给自身环的值在“旧总量−断边”中恰好抵消。费用由 T529 的 K+F_X+F_Y 计，窗/先后由同稿旋转区间判，随后可对真实合法候选直接比较原 score，而无需把有向风险或 log 线性化。若两外圈次序全枚，理论候选最大 2(a+1)bc，其三项和 (a+1)+b+c=n+1，n=500 时最大恰 **2×167³=9,314,926**。这是排列规模的上界，不是运行毫秒、超时担保或“余下必须全枚”的证明。

## 任意真实邻接都能制造三角耦合，且不是在放松域里才会出现

给三个很小的有限索引集合 I,J,K（任意正大小，总任务数须≤500）。取 A 的长度 |I|+1，X 长 |J|，Y 长 |K|。按顺序给三条 DAG 边 A首→X₀、X₀→Y₀、Y₀→A末。因 X,Y 各被放成一个连续块，三条边恰限定 X先于Y 且插缝在 A 的内部 i=1,…,|I|；不约束 X、Y 的任何旋转。无其它DAG、真实窗全幅、O=0,p=q=L₀=1,B=n,Q_i=1,R=0。故每个 (i,j,k) 都是真可行，且费用完全一致。这一设置没有利用终点/哨兵邻价。

任给三张合法0…100有向整数表 F(i,j),D(j,k),H(k,i)。把它们分别写到真实不同源/宿组的三类原始奖励边

    S[u_i,x_j]=F(i,j), S[x_j⁻,y_k]=D(j,k), S[y_k⁻,v_i]=H(k,i),

其它奖励置0。三个新边分属 A→X、X→Y、Y→A，赋值无冲突；三圈内部没有奖励。因此按原题完整词评分严格单调等价于最大化 **F(i,j)+D(j,k)+H(k,i)**，即三个部各选一点的带权三角。这只是一个已给三圈、至多 O(n³) 个明确候选的受限比较，不据此声称一般图问题有新的复杂度界。三张真实表可以全不独立；将三对各自最亮的边拼起来不一定有共同的一组三个端点。

简单的读取边界：当 |I|=1，另两张表全0，D 是任意 |J|×|K| 表时，真最优值就依赖 D 的最大元素。若此前对这张任意表一点没读、也没有缓存摘要，只要还留一格没看，就不能把“全0”同“那格有100”区分开。因此完整最优值在最坏情况至少要有限域的 |J||K| 次邻价读取。**没有**推出三次下界、没有否定对缓存矩阵预处理、近似分、实图高相关性或择候选的价值。T529 的近线性指已读入图后只用 O,p、窗与 DAG 的额外处理；包括完整 CF 输入的两张稠密表解析时，光读入本来就可能 Θ(n²)。

## 七件小例

A=(1,2,3)，X=(4,5)，Y=(6,7)，I,J,K 的本地编号皆为0/1。F=100 当 i=j，D=100 当 j=k，H=100 当 k≠i，其余为0。每张表单独最高100，三者相加会报300；任何三角不可能同时满足这三句。逐条整词实际相邻边得到8个 G：200,200,0,200,200,0,200,200，正好六个200、两个0。全程 C=B=7，真单例的两档差 100×200/(7+100×6)×exp(−1)=12.1212336465。故“最低费构造合法”与“最低费中随便一条也接近最高分”在同一最小桥域里仍是两件不同事。未对 A/R 上线程序做新增运行。

<!-- END_EXACT_SOURCE -->

## 579_cut_budget_certificate.md

<!-- EXACT_SOURCE {"name":"579_cut_budget_certificate.md","bytes":7538,"sha256":"b065014649894b299914c59e8e6197c667c241f7c9a08e289395713f6fc52372"} -->
# T531 — Archived internal-conflict counters certify distances from two frozen adjacency covers

**Evidence date.** 2026-12-17 after H35, analysis on existing local A346/A347 smoke logs and original source only. Bounded graph words, no solver run, no claim about hidden instances or score. No reliance on covers (or parent permutations) being identical between A346 and A347. Relevant correction to 577/T529 and 578/T530: an exact three-seam repair is interesting only when such a repair can be structurally legal. On both of A's frozen north-quay covers it cannot.

## What is actually counted

Both versions freeze a successor permutation on all n tasks plus one shared virtual sentinel; each component is an oriented circle. A run considers only starts whose first real edge disagrees with current parent P, and only distinct real tasks, stopping at sentinel / repeat. The integer `internal` increments once for a selected word w when a later task is proved to precede an earlier task: `post[seq[i]][seq[j]]` for i>j. Static audit of `read,transitive,prepare`: post starts with actual precedence edges and is closed transitively. If r[i]<l[j] then i must precede j, even after valid tightenings l/r from ancestor/descendant count and propagating known predecessor bounds. Induction through all three preparation passes proves every such ordered pair mandatory on every genuine window+DAG schedule.

If **all** directed internal arcs of a flagged word are retained by a true schedule, that word occurs in this order as one contiguous directed stretch of the schedule. There cannot be a sentinel separating it because all its arcs are real task→task. Its inverse mandatory pair is a contradiction. Thus **at least one of its real internal cover arcs has to be cut**, independently of outside reordering, parent P, total fee, or scores. The converse is false: avoiding these conflicts does not imply feasibility. The metric here counts original **real directed edges missing** from a proposed true permutation, not just unused pieces from a particular donor choice, and not necessarily disjoint violations. The much larger `empty` counter depends on P's fixed complement order and is **not** used.

## A347: without replacement

See A347-Tideindex.cpp around 1614–1631. Each (unique start, actual length L=2..12) can occur at most once: start appears in the hot list once, cap stops at sentinel/repetition, phase cycles through all lengths, and each jobs element is examined at most once. One frozen directed arc belongs to at most L−1 words of any given length L (choose its offset); hence at most 1+…+11=66 distinct tested words. With D distinct offending words any feasible permutation must therefore break at least ceil(D/66) of the cover's true directed arcs. Complete enumeration is not necessary for this lower bound (it just happens for these two).

| genuine n=500 A347 run | circles / max n+1-circle length | total distinct actual words | D=internal | lower bound all real cuts | optional cuts on largest circle alone |
|---|---:|---:|---:|---:|---:|
| fifty-layers / width50; ck=a793f7425796cce9 | 5 / 463 | 4241 | 1977 | **30** | **24** |
| north-quay / width25; ck=8caaa56ff51ceb16 | 3 / 479 | 4842 | 2249 | **35** | **31** |
| full window/free; ck=40c502c375ab7da8 | 6 / 235 | 2891 examined, 3922 domain | 0 | no evidence | no evidence |

For the optional last column, at most 11 distinct words can start at each vertex on all other cycles together, at most 11*(501−max) in total even counting sentinel as a possible start. Thus largest-circle offending words are at least 1977−418=1559 and 2249−242=2007, and dividing each by 66 gives the bounds there. In particular the ≤115,918 minimum three-seam possibilities estimated in T530 **are all structurally impossible** on this particular A347 north-quay cover. There need be no true optimum in a small-radius reconnection of a visually promising cover. T529's bounded domain itself remains exact; the negative input-specific certificate bypasses it.

## A346: different with-replacement evidence, not a transfer of A347's bound

A346-Chaincatch.cpp around 1613−1630 chooses initial state `0xa1dc2f5b846973e7`, then with `U=uint64_t` updates `rd^=rd<<7; rd^=rd>>9` per call and returns (low32(rd)*m)>>32. Exactly three calls per attempt: `m=choose(11); L=2+choose(1+m); s=choose(nh)`, with no other calls of this private generator in the loop. Each archived graph finished 1500 attempts. With `(nh=407,444,367)` the number of repeated **requested** (start index, length) is respectively (335,313,372), matching A's independently recorded table. Actual word can be shorter, never longer, than L. A346's counted actual words need not be distinct, so dividing `internal` by 66 here is invalid.

Write N(s,d)=#requests at s with L≥d+2, d=0..10. Given a set E of h real cover arcs absent in a true schedule, at a fixed distance d an offending word can hit e=(u,cover[u]) at internal offset d only if the start equals the unique d-th predecessor of u around its cover circle. For distinct e in E those start vertices are distinct at a fixed d, as the cover is bijective. Each appears at most once in the hot-index list; starts that are absent, meet the sentinel, or repeat do not help. Let H_h(d) sum the h largest N(s,d). A union bound over d gives at most U(h)=Σ_d H_h(d) sampled requests that h cuts can explain; multi-hit samples are intentionally overcounted, never undercounted. If U(h)<D then at least h+1 real arcs must be cut. This needs no labels, no probability assumptions, no identity of A346 vs A347 covers, and no isolated guesses about the relative order of sample RNG outputs.

| A346 run | circles | distinct requested pairs | D measured | U(1) | U(3) | U(5) | U(8) | U(9) | proved real cuts |
|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|
| fifty-layers/width50 | 5 | 1165 | 389 | 57 | 153 | 238 | 357 | 394 | **≥9** |
| north-quay/width25 | 3 | 1187 | 336 | 50 | 139 | 221 | 332 | 367 | **≥9** |
| free | 6 | 1128 | 0 | 60 | 160 | 250 | 373 | 413 | no evidence |

The final h for which U(h) crosses D does **not** certify sufficiency. Both structured A346 graphs rule out the naive 'cut one edge from each cycle' repair, even granting unconstrained reconnection and ignoring fees. JS and Python integer replays agreed exactly, and duplicate counts match prior A diagnostic. This is not a new run of A/R and makes no claim on official hidden inputs.

A/B relevance: require strong precedence/window awareness in *forming* a cover, or explicitly break enough cover arcs before glue. Sparse donor arcs can still be useful even if the whole cover is very far. B noted the standard sound path inequality Σ_{e∈edges(w)}x_e≤|edges(w)|−1 for every forbidden contiguous word: use as a priced valid constraint with edge coefficients, not proof of score gain. Absolute violation count does not identify which arcs to cut; many forbidden words overlap.

Source SHA256:
- A-62-resume/A346-Chaincatch.cpp = `4de556edfd851738ce7ae2f46751866e89be2b335827e1bb28dad1db7b758c17`
- A-62-resume/A346-smoke.txt = `64b10c9414c539de839e70ef310e6356529669ef0ef0800f4ac62cae6b53d77f`
- A-62-resume/A347-Tideindex.cpp = `d9b2fed05cddebc05a87b026115b343fce3d52e13a97760fbe8a35aa0525e0ea`
- A-62-resume/A347-smoke.txt = `3329e1d55a29896792533746a50564c87681befdcf480bf297a7c25d1f5ced12`
- `verify_T531.py` only reads/verifies these static bytes, checks the frozen log fields, replays 3*1500 small integer sample indexes; no benchmarking or submission.

<!-- END_EXACT_SOURCE -->

## 580_real_fee_vs_bridges.md

<!-- EXACT_SOURCE {"name":"580_real_fee_vs_bridges.md","bytes":5761,"sha256":"127cfba34cf41cfb1dbe4ed7f04d48e46fa3ae260a25691434141688bc211168"} -->
# T532｜在 R 同一份真实离线强根上给三开关的两个“另一个整路”补上真账：皆合法，但两者即便新桥全满分仍严亏

**这不是找新解，也没有重跑 R/A 或增加求解器批测。** 只在已存的一张 R 自造图上验算两份在看分数**之前**就已经据拓扑登记的完整排列，严格区分竞技收益、真实离线见证和人工反例。两种三开关均来自原 T59 的 dev3-free400/T43_2，000 为同一名强教师，111 为两份早前 T525/T526 已指定的另一头。六个中间状态在各自固定三开关内均分裂为三个物理圈，未经拼接没有题面分。不是在大量尝试中挑两个亏损案，而是跟进早已指定的两份结构见证；二者亦并非彼此独立的两个图。

## 数据身份与真实性

* R 的 `offline5h/cases.py`（blob 99ab6dc0c01136b40c711f57ee340b8e98d231e1）给 dev3 的种子1140611；`dot-r01/persistent/bench.py`（8a245394b6b47e8c172871b83efc7c416490417e）给 free 产生器；这张图没有DAG、窗都[1,400]，硬预算 B=10,477,810,072,210。用本稿检查器独立实现 free 这一种输入、只在内存里恢复其原始分值、费用参数及节点编号。所复原**整个原始裁判格式字节**的 SHA256 `58e0176f0c7b0f20831e7f02104cdfadde94a5e0cfbf977ea34c7938f9791948`，与 R 自己 T59 的 input 字段完全相同。
* 旧/教师真实完整排列取 R 的 `offline10h/evidence/t59-proof.jsonl`（256c71a4aeb6fab19d44b5dcfa8a3ddf781166f6）。各有400项，1起真实任务名，无虚点计分。独立逐项扫描得到旧根分53.79344671684111、教师分53.806371176051，逐数吻合 R/T102 原 CSV 的 old/target。这验证了输入编号、单位和费用方向，而非仅复用 R 报出的目标分。
* T525 三对旧活动秩是 (6,7),(59,60),(73,74)；T526 的严格匹配交叉例是 (89,90),(103,104),(125,127)，都在上述已存400任务旧根上。按原 T525 构造对头置换 f 作同箱共轭，重建两个已指定的111，验证各为400项全排列，原粗宽4交通完全相同、真实活动位集合不变。与教师的**实际定向邻接**均只改12条（不数虚点，不是整图只动12个任务！）。

## 各自的真账：位置合法≠到了优质交通

以下 G 是相邻收益总和，E 是风险总和，未作千倍缩放；质量基数 Q=19,826.996。所有四个都真实满足硬预算。

| 已定排列 | C | G | E | 真单图分 | 相对教师 |
|---|---:|---:|---:|---:|---:|
| R旧根 | 5,487,763,547,600 | 36,950.076 | 22.808 | 53.7934467168 | −0.0129244592 |
| R强教师，两个000相同 | 5,493,323,834,250 | 37,029.671 | 23.123 | **53.8063711761** | 0 |
| T525的111 | 6,537,831,542,486 | 36,443.101 | 28.583 | **47.6753292168** | −6.1310419593 |
| T526的111 | 5,933,045,068,894 | 36,310.809 | 28.242 | **50.4237838501** | −3.3825873260 |

在真实的 log 目标中，以教师为基准，T525 的三个精确加项（精度随展示截断）依次为 Δlog(Q+G)=−.010370230、−ΔC/B=−.099687597、−.002ΔE=−.010920000，合计−.120977827；T526 各为−.012724015、−.041966903、−.010238000，合计−.064928918。因三项在这两份里都同号，费用项占比分别82.40%、64.64%；在其它例不能用这个比例当因果效果，分数采用乘法也不能把同样的百分比生搬到原分差。以是否超预算为唯一门，两条都过，预算还分别剩 3,939,978,529,724 与 4,544,765,003,316。

## 连把新接缝伪装得完美都救不了：针对两份已指定的卷序，有严格上界

设与教师共有的内部边保留，d条被更换；记教师被换的边收益合计 G_lose、风险 E_lose。让新 d 条接缝全部取题目允许的极端 S=100、R=0（不必真实存在）。真实新位置次序及全对费用固定，则所有邻边新益尚能贡献的 log 增量至多

    b = log(1 + (100d−G_lose)/(Q+G_teacher)) + 0.002 E_lose.

若真费增量 ΔC/B>b，即使给定完美新桥也无法赶平教师。这个代数上界来自题目原始公式和评分范围，**不是新的通用算法权利声明**；这里的产出是把它在真实 R 数据、早已指定的同粗交通替代上核到具体数值。

| | d | 旧被换桥 (G,E) | 新实桥 (G,E) | 完美桥最多容纳的额外费约 | 真额外费 | 即使桥都完美的分数上界 |
|---|---:|---:|---:|---:|---:|---:|
| T525 111 | 12 | (1119.587,.698) | (533.017,6.158) | 29,435,433,759 | 1,044,507,708,236 | **48.8382392944**，仍低4.9681318817 |
| T526 111 | 12 | (1091.256,.646) | (372.394,5.765) | 33,558,039,164 | 439,721,234,644 | **51.7605229316**，仍低2.0458482445 |

即使给所有新桥补成满收益零风险，仍比教师低的份额是原始单图的实际分差，不是线上总分。旧强教师的少量被换连接本来就很好，错误的段级先后使全对顺序费用大涨，局部修饰邻边不能抵消。这并不证明从真实输入可以知道教师、其它同箱伙伴都糟、研究应该放弃长动作或全局重排，亦不能推出其它实验 H42 的数据同样受费用主导。T525 的人工 +24.135 是另一条专门构造的合法输入，与这两个真实开发反例绝不能互相冒充。

输出排列哈希（1起、空格相连、结尾一字节 LF，SHA256）：旧根34f23d60af30663b44aeb5e6a2c436f15428af01a5d2e844961f3235e2fb9547，教师30780a8ac984af92a251d10d7fa92de8d0d251972da7b9ab9ea82ccf2bde9d3a；两个111依次0788eed56827e38d674d6caadb42052d1e6f6fef9ca200ef4a45876572350f07、6e86f733846ae00fa329346466a48a91d1d1a01ae1be63f4579cb715716e4e5d。`verify_T532_free400.py` 只读指定 T59 归档，重建原输入一次用于核 SHA、按四份固定词算原账；未启动任何求解器或其它 agent。

<!-- END_EXACT_SOURCE -->

## 581_certificate_two_partitions.md

<!-- EXACT_SOURCE {"name":"581_certificate_two_partitions.md","bytes":10187,"sha256":"208d2eb732945bc4e605c72f70c9e1f1774d3372f61fcbf7c75f248bd471f2f3"} -->
# T533｜R 的真实 free400：两种「固定13段，其他任意拼」的 13! 邻域都有严格原分最优证书，而且原教师是唯一解

**结论。** 对 R 真实开发记录 `dev3-free400/T43_2` 的同一条教师排列，在 T525、T526 两套事先按拓扑定义的分块下，各有13个不重复、定向、完整的原任务段。把这13段任意排序、保持各段内任务相邻且同向，一共有 **13!=6,227,020,800** 条不同完整排列。两套域中，**教师53.806371176051都是严格唯一原分最高**。不取隐藏数据，不是声称全部400!排列最优，也不同于 R/T105 预知段序再移动细切口；没有正式 CF 提交、没有重跑 R，也没有在62亿个候选上逐个运行求解器。由原图的真实窗/先后（此图全空）、硬费与非线性原分界共同核实；证明实际上即使不检查硬预算仍成立。

用来控制分数的证书完全是整数/分数；下面显示的小数只是帮助阅读。输入字节 SHA256 `58e0176f0c7b0f20831e7f02104cdfadde94a5e0cfbf977ea34c7938f9791948`，来自 R 私有 T59 归档。愿意复核只需同目录 `T533_private_certificate.json`、`verify_T533_certificate.py`、`verify_T532_free400.py`（NumPy 用于重建并核输入 SHA；验不等式不依赖 SciPy 或其他优化器）。运行 `OPENBLAS_NUM_THREADS=1 python3 -B verify_T533_certificate.py`。证书附原400任务旧根与教师，二者均与 T59 原始字节记录和分数对齐；只给原题本人私有分支。

## 1. 为什么这两次真整路并不是「改12条桥所以只差一点」
以下价钱以真正会受改变的**任务对**独立分帐。若旧序中 i 在 j 前且新序恰反之，真实费增量就是 Oⱼpᵢ−Oᵢpⱼ。用全部反序任务对正、负部分分别相加，得：

| 固定对照 | 改变真实有向邻边 | 颠倒任务对（增费/省费） | 增费合计 | 省费合计 | 净增费/绝对变动总额 |
|---|---:|---:|---:|---:|---:|
| R旧根→教师，真分+0.0129244592 | 174 | 7413（3693/3720） | 135,278,625,571 | 129,718,338,921 | **2.098%** |
| 教师→T525的111，真分−6.1310419593 | 12 | 12186（10354/1832） | 1,096,459,341,933 | 51,951,633,697 | **90.952%** |
| 教师→T526的111，真分−3.3825873260 | 12 | 5717（4930/787） | 463,497,972,945 | 23,776,738,301 | **90.241%** |

最后一条翻的任务对比真实有益步还少，却严重失分。区别在改动的全对顺序费是否互抵，不只是切口或颠倒对数量。对整张自由图只最小化真费，按 O/p 升序的老结论给 Cmin=5,261,304,675,206，倒序 Cmax=14,785,197,661,595。教师的费用在此跨度中仅2.436%，原根2.378%；两个人工同箱反事实分别13.403%、7.053%。皆是单图的确定机制，不是其它图都如此。

**冻结界面。** 教师与各个111共享的最大连续词段分别长
* T525: [9,3,20,1,23,88,2,8,31,8,1,32,174]；
* T526: [135,1,1,92,3,2,16,15,13,26,7,20,69]。

不需要以111的段序作为判分信息；能在只给原图、这组预先选定边界和已知教师本身/分的条件下独立验最优。分块本身当然来自两份既存拓扑对照；不是声称有方法只靠粗交通猜出该切哪12处。即使这两套分块都不改进，也不能证明容许拆块、翻转段内任务或换选边界时没有改进。175个更细的旧根/教师共同块，绝不能借此冒称无改进。

## 2. 固定真实块时，如何给一个可认证的方向
块 X 的总 O、总 p 写为 O_X、P_X。给定段序，实际全对费是常数 K（基费和所有段内费）加所有异段的 O_早 P_晚。忽略窗、DAG 和邻接的最低费由 O_X/P_X 升序实现，直接交换相邻两块可证。这是经典排序，不声称为新定理。

若便宜方向是 a 在 b 前而要它们反向，**只强制 b 在 a 前、其余11段全任意**时，真最低费仍可确切取到。把 b,a 合并成顺序不能颠倒的一块，按合计 O、P 与其它段一起排序。证明：某候选 b Z a 中若 Z 非空，若 r_b≥r_Z，把 Z 整体挪到 b 前不贵；否则 r_Z>r_b≥r_a，把 Z 整体挪到 a 后不贵（r=O/P，所有 P>0）。结果 b,a 相邻，包含任何最优候选的同等或更低费用见证；随后合块间排序即给全域最低。证明同时覆盖 Z 由多块组成；这不将块内未知次序当自由。两组各78个块对恰都非同斜率。若反向的最低费用已超任何追平教师能承受的账单，这一对在所有潜在追平者中都是**必要先后**。

最粗先给12个新桥全部满收益/零风险的上界，用 T532 的公式可锁定32/25个块对；相应合法拓扑排序总数上界仅652,080/3,432,000，而非13!。稍弱的「只收违序这一对的楔积、暂时忽略它与其它块连带代价」只锁24/22对。满桥账单对数由有理区间 x−x²/2≤log(1+x)≤x 夹逼确认，未有指标挨着阈值。这不是最终证书；后两节用 B 已有的邻接指派思想再收紧。

## 3. 真实边价＋真费：在整数指派上给每个可能追平者定上限 
把给定段缩成13个点加一个共享哨兵。每个整段排列给这14点一组完美出入匹配且正好成一个物理圈；准许多个圈只是放宽。虚供/汇两条桥的收益风险均0。实边 i→j 的权取原图段 i 的末任务到段 j 的首任务。设 T=Q_m+G_教师,m=56,856,667（所有收益、风险以千分整数保存）。取 D=500,000T、边整数价

    u(i,j) = 500,000·S_m(i,j) − T·R_m(i,j)。

设某段序的桥价和为 U，新费为 C；教师为 U_P,C_P，B为原硬预算。所有段内邻价不变，log在教师质量处的切线上界给

    log(新真实分 / 教师真实分) ≤ (U−U_P)/D − (C−C_P)/B。

真费超过 B 的候选原题分为0，分析它的放松原始公式只扩大可疑集合。令 W 为当前允许的14×14匹配的最高桥价，则任何能追平者必须满足 (C−C_P)D ≤ B(W−U_P)。这是**单个整数比较**。以第二节的反向精确费用测试78对得必要先后。对于已认证 a 在 b 前，b→a 不可能是实桥；若有 a<t<b，a→b 也不可能；有必需后继的块不可能直接接尾哨兵，有必需前驱的块不可能由哨兵起头。用这些真因果删边重算放松，只约束潜在追平者，无权声称所有差分排列也服从这些先后。

每轮最大匹配同时给合法行列价格 α,β，逐条验证 α_i+β_j≥u_ij 及在给定完美匹配上全等，即为独立静态上下界证，无须信任找到它的程序。生成这些证人时用标准 SciPy 指派和差分价格；核文件只用有界整数和检查，无须 SciPy。另用十三块的8192个子集对每份一条临界反向做不同实现的真最低费核验。

| 来源与阶段 | 允许度弧数（14×13最多182） | W−U_P | 必要先后数 / 78 | 剩余拓扑顺序上界 |
|---|---:|---:|---:|---:|
| T525 桥价无先后 |182|0|65|440|
| T525 用65条先后核后 |46|0|65|440|
| T526 桥价无先后 |182|3,784,486,626|69|120|
| T526 用69条先后核后 |37|0|73|16|
| T526 用73条先后核后 |27|0|73|16|

在 T525 教师12条真实桥已把整张匹配放松的整数价拿满，T526 在第一次合规删边后亦拿满。这里说的是**切线桥价**，不是所有放松状态都已成路，也不单凭此就称真分最优。计数“16”是原有真实方向下的16个拓扑排列，不是只剩16条匹配、更不是公布了16个线上版本。

## 4. 怎样从「不再有更贵的桥」走到「没有另一份真等分解」
最终匹配的整数对偶也在教师出边列 h(i) 上紧。把行 i 抢用教师行 j 的列 h(j) 看成有向弧 i→j，代价 δ=α_i+β_{h(j)}−u_{i,h(j)}≥0。不同完美匹配至少有一个长度≥2的交替圈；每个这样的圈也可单独替换教师产生一份匹配。所以最好的**不同于教师**匹配相对教师的价差恰是最短非平凡有向圈的非负代价。检查器在仅14点的已有价图上用整数逐对路径距离取此数。它仍然允许不成整路的放松匹配，故只会把对手估高。

* T525：最高不同匹配少 `18,983,863,379` 整数桥价。13块真最低费5,490,497,876,438，教师5,493,323,834,250，即使同时白送二者之差，最终允许分支的 log 比仍至多 −0.00039807085556。
* T526：少 `64,470,263,549` 整数桥价；13块真最低费5,492,930,279,412，最终允许分支的 log 比至多 −0.00223025640408。

任何此前被删的真实排列，在它**首次违反**一轮新必要先后时，仍受上一轮 W 限制，因此也有自己严格为负的 log 上界：(W−U_P)/D+(C_P−该反向之最低费)/B。取所有首次被删层及最后竞争分支的最大上界，即为以下**覆盖整个13!域**、不冒充真实亚军值的数：

| | 任意不同整段排列的 log 分比严格上限（有理数） | 换算原单图分至多（近似） |
|---|---:|---:|
| T525 | −295,173,167 / 10,477,810,072,210 | 53.80485540385 |
| T526 | −101,417,369 / 10,477,810,072,210 | 53.80585037313 |

二者都严格小于教师53.806371176051。全域范围的这两条上界比只看最终分支的上界宽得多；不可误报0.000398/0.002230为全域的真实间隔。无须把原分取整来比较严格性。

**结果怎么用。** 这提供了对真正教师的两个“给定界面后已经没有涨分空间”的数学证书：继续将同样的13段反复重排不能刷新它，若要突破就得改变这组锁住的内部邻边，或用另一个根/另一个界面。诊断的正面价值是有证据地区分“形状猜错了”和“此固定界面根本没有更好形状”。它不否定 R 的176个活动位对应的大规模 T105 现象，不是一般 n=500 图的优解器或全局证书；未将这种固定界面排除法并入正式提交，亦未由此获得线上涨分。

已复验校验：`T533_private_certificate.json` 8a7a09370ff8d438d0c84ede52a856b033b03ee8a1c6359bf7aa7a6c00a4a00c；`verify_T533_certificate.py` 2e0c388ec4f34eda7c34f0d89af86b14dfc4acdd6764201d3c9e5ce74b2adff1；依赖同目录 T532 检查器 b2bf187670e31235a1add32f72a775131ccc7251827375bac743f2e67db2f683。

<!-- END_EXACT_SOURCE -->

## 582_two_unequal_neighborhoods.md

<!-- EXACT_SOURCE {"name":"582_two_unequal_neighborhoods.md","bytes":2541,"sha256":"84706d8323fdeb52b733fb2176c84375dd228c7fabd2c24f601e18d829f70c56"} -->
# T534｜两种“固定结构”在同一个真实根互不包含，不可把 T533 冒充 R/T105 的重复证书，也不能把两者合成整图证明

给 R/dev3-free400/T43_2 的同一对旧根与教师（见 580、581）。R/T105 的界面保持旧根的活动切口所在宽4箱、每箱数量、**相对段顺序**，只准真正的细切位置在各箱变化；R 原始 176 个活动缝产生 177 个原有序段。M/T533 的两套界面则各自冻结**13个真实任务词及其内部邻接**，允许13个词任意换序，不要求守旧切口粗箱或旧177段顺序。以下两边都用已发生的同一份400任务数据给出实际反例。

* 不包含方向一：T525 的111属于第一个13段域，T526的111属于第二个。二者**真正改变的176个旧任务含虚点后继的物理位置**与教师逐项完全相同（准确同箱交通也相同），但头置换经三组同箱共轭确实改变了。既然改变过的176处必须全切，而 T105 仅提供176个切口，以别的切口集也无法重现同一条路；用这一套真切口却又必须换177段的次序，故不是 T105 域中的词。两者已核实际可行分47.6753292168、50.4237838501。
* 不包含方向二：读原 T105 盲包的第1、2、3个真实细切分别为0、1、6（位置0起）；只把第二个从1移到2，在同一宽4旧箱且严格不碰邻切。保持原177段的次序逐段抄出。结果与教师仅差三条真实有向弧：去掉359→211、211→297、138→74，加359→297、138→211、211→74。即把真实任务211由教师第13位挪到新序第18位。这是 R/T105 允许的同形状同箱细切调整，而去掉的后两条属于第一种13段的内部弧，三条都属于第二种13段的内部弧。故两种 M 域都不包含这条路径（任务名均为原图1起）。独立逐项核算新词 C=5,493,331,499,677≤B=10,477,810,072,210，Q_m+G_m=56,735,472，R_m=24,735，真实分 **53.51881576732478**。新词 SHA256（空格分隔末尾LF）9a3d243188ffd824b32f2ea9ab4017278ab7420ef6a67d74aa6399dbb0f1a1c9。
* 来源：R/t59-proof.jsonl blob 256c71a4aeb6fab19d44b5dcfa8a3ddf781166f6，R/t105-blind.jsonl b1e0356f17aa79f0a0bdb19ca935c16e97910720，t105-events.csv 7446ed2704e33269deaae8f7d75314a37069116f；t43-final.csv bc608acaf970f35923a55493f46266d0842ba636 再次确认120秒 T43_2 的旧/终分和原输入哈希58e0176f…。T533 已核证，不由 T105 的107/110汇总推出。两种真域互不包含，仍可能有可观重叠，绝不推出其并覆盖所有排列。

<!-- END_EXACT_SOURCE -->
