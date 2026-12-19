# 三次协同能存在，但普通强根不欠这笔收益

**结论：不将此轮转精修放进五秒工程线。** “一次改动同时收两笔返利”在弱根和特构都真实存在，不是数学上不可能。在原生强根，兼容的两笔返利也很多，却不足以覆盖核心改动的代价。另一个允许三个名字循环转手的菜单在较早的真实轨迹有短暂窗口；在新种子同功续搜中，它没有打过简单的最强单/双交换，完整枚举比原程序自己越过这点局部增益更慢。

## 分开能表示、能盲找、能否活过续搜

**固定铰链。** 三个互不占同席的单任务换位 x,y,z。每个、每两者都通过真窗和 DAG，且把费用权重保留、暂略中间硬预算筛选时，每件和每对的整数原分切线 T≤0。x 为核，y,z 分别只接一条旧物理缝；两翼不共缝且费用弦不交，所以交互 0。只有当 Txy−Tx 与 Txz−Tx 都大于 0 时才称“双返利”。于是 Txyz=Txy+Txz−Tx，费用/收益/风险也用相同容斥。原序全对费和原席位缝至多二次，既不是三体近似，也不要求将真实 log 拆开。超 2,000,000 正包络对须明说截断，本面板未触顶。

| 同十二图的不同起点 | 真能同时收两笔的不同核心：分居两端 | 真利润三换：分居两端 | 真利润三换：同端双缝 | 三个同宽词轮转：合法 / 正收益 |
|---|---:|---:|---:|---:|
| 原生整轮强稿 | 6,549 | 0 | 0 | 28,353,840 / 0 |
| 历史中段强根 | 6,550 | 0 | 0 | 28,683,849 / 1 |
| 只读原图的弱启动 | ≥37,761 | 64（9图）| 32（8图） | 27,792,743 / 1,429（12图） |

中段/强根按每边前32核对是否可拼，余部没有留下计数歧义。弱根还有 4 个“有两翼但前32×32未确诊”的核心，因此只声称下界，不影响已核验利润数。强根有89,964个正翼边际；即使先不管两翼能否共存而分别取最大，最好双返利也只还掉核心债的24.81%～55.55%（分图）。再把同端两缝及两端合计至多四笔各自取最大，兼容约束仍忽略，所有强根仍≤74.43%，中段≤61.52%。因此在这两组根，任何分开几何合法、占不同单缝且翼间交互非正的多翼星也不能胜。没有枚举四换，不覆盖翼间正交互、DAG只在合并后满足、非单缝或不同载体。

**三个词互相转手。** 原序为 A M B N C（三词同宽 w∈{1,2,3,4}、可相邻），全部席位固定，只置换三词为 B M C N A 或 C M A N B；不同于两次互不占同席的换位。令 u(U) 为该词所有外部出边的最早原席，d(U) 为外部入边最晚原席；先聚合每个成员的平移后位置窗。对第一种左轮转，原词 A 右移至 c,B 左移至 a,C 左移至 b：除各词原生窗外，精确要求 c≤u(A)−w，a≥d(B)+1，b≥d(C)−w+1。末项的 w−1 是可被换走的原 B 词；普通“每个词独自移过去都合法”会错杀。右轮转镜像：b≤u(A)，c≤u(B)−w，a≥d(C)+1。无边用超出原席的哨兵。同词内部顺序不动，所有原图边按其物理区段分类即可；整数全对费由三词及真间隙的 (ΣO,Σp) 手算，至多六条不同旧缝逐一重计，真预算/分始终用原图。零宽、不同宽、互相重叠均不在此模型中。[源程序](cyclic3.cpp)、[单任务整图 DAG 的 Lean 核验](ReciprocalCalendar.lean)、[公理输出](reciprocal-lean-check.txt)。

人工设计的 n=500 铰链，6个自由名全域只有8个原生可行词，所有单/双都亏而三者合起涨 +0.030154；三轮转独立特构3个自由名的6个原生次序，也只有轮转能赢。随机小图逐个原始排列核对：175张分居铰链、150张同端铰链、210张轮转（106,020候选，2,498实际正收益）。这些是程序/机制证据，不算普通收益。普通中段唯一轮转 +0.005441，两个对应换位 −0.06477、−0.11627，第三个不合法。弱根正铰链虽多，在每张有利润的图上均未击败不受同投影限制的最优单/双交换。

## 真实时间窗与反事实

1. 固定同一原生轨迹0/25k/100k/500k/1.5M/3M提案，12图，共72张快照。分居的真双返利三换可用图数9/3/0/0/0/0，轮转12/12/9/2/2/3，真最强0/1/2个单席换位12/12/6/3/2/1。100k时轮转即时平均 +0.008169 vs 强交换 +0.005806；此处只据此冻结下项的时机，不当予测验证。
2. 另两条新原生轨迹种子（题图仍同12个），全24个100k检查点。P 保留、C 真分最优且为正才收轮转、S 取真分最好的保留/单换/两个不相交单换。三者在同一个付出线下生成费用的控制设计上重新启动，取相同2.9M个提案及同一续跑种子。C在18/24接管，S在13/24接管；不接管也留在总体。55个去重子路全部双跑，带/不带记录终态字节和真实计数相同、全部独立合法。
3. 相对 P 的 C 原分均值分别是入口 **+0.008574**、续跑500k **−0.014451**、终局 **+0.025067**（分图7胜1平4负，两种子的均值同正）。但相对 S 是入口 **+0.000071**、500k **−0.015695**、终局 **−0.002838**（8胜0平4负；两种子 −0.014476、+0.008801；删一图范围 −0.010293～+0.006804）。初入75条新增有向弧仅17条在本臂终解。重启不等于延续整套搜索状态：P 的重启终局比同一原生种子不停跑3M平均低0.043152，而非免费等价。
4. 18个真接管，原生不停搜在额外 +1k/+5k/+25k/+50k 四个检查点首次观察到至少相同入口分的数量为7/8/2/1；不能由此断言精确首次越线时刻。另做同原图同一 CPU 核的开发组件诊断，轮转建表、几何扫描、完整最优词复核与格式化的 CPU 时间，分别和原生从100k到上述实际采样点的 CPU 比，三次取各自中位数，**18/18更慢，倍率1.40～10,533.62，中位48.20**。不含共用的文本读题；没有把两套不同计数强行视作同量工作，不是官方或整题五秒计时，也不否定极强近似筛选将来能更便宜。

[预注册菜单](TRIPLE-PROTOCOL.md) · [两新轨迹设计](WINDOW-TRIAL.md) · [强/中/弱逐组汇总](triple-summary.json) · [检查点与因果原始记录](window-final.jsonl.gz) · [三臂逐图/删一图报告](window-summary.json) · [独立组件复测逐次微秒](window-cost.json)。设计闸门失败，未推荐、未提交，不把别处的线上结果归到本研究。

## 复核入口
先据主目录 README 重建 DEV 原输入、历史固定工作源和精确二进制；盲启动可用相邻 input-native-calendar/frozen_blind.py 逐图重建，CF_BLIND_DIR 指向十二份校验通过的 .out。下面从本目录运行，输出写 /tmp，避免覆盖原始证据：

```sh
for f in bands hinge3 hinge_same cyclic3; do g++ -std=c++23 -O2 "$f.cpp" -o "/tmp/fee-$f"; done
python -B hinge_check.py /tmp/fee-hinge3 /tmp/fee-h-small.json
python -B same_audit.py /tmp/fee-hinge_same /tmp/fee-s-small.json
python -B cycle_audit.py /tmp/fee-cyclic3 /tmp/fee-c-small.json
for group in native mid blind; do
 python -B hinge_panel.py /tmp/fee-hinge3 /tmp/fee-bands "$DEV" "/tmp/fee-h-$group.gz" "$group"
 python -B same_panel.py /tmp/fee-hinge_same "$DEV" "$group" "/tmp/fee-s-$group.gz"
 python -B cycle_panel.py /tmp/fee-cyclic3 "$DEV" "$group" "/tmp/fee-c-$group.gz"
done
lean ReciprocalCalendar.lean
python -B build_stage_trace.py "$REPLAY_CPP" /tmp/fee-stage.cpp
g++ -std=c++23 -O2 /tmp/fee-stage.cpp -o /tmp/fee-stage
python -B stage_observe.py /tmp/fee-stage "$DEV" /tmp/fee-stage.gz
python -B stage_profile.py /tmp/fee-hinge3 /tmp/fee-cyclic3 /tmp/fee-bands "$DEV" /tmp/fee-stage.gz /tmp/fee-profiles.gz
python -B window_trace_build.py "$REPLAY_CPP" /tmp/fee-observer.cpp
g++ -std=c++23 -O2 /tmp/fee-observer.cpp -o /tmp/fee-observer
python -B window_prepare.py /tmp/fee-observer /tmp/fee-cyclic3 /tmp/fee-bands "$DEV" /tmp/fee-frozen.gz
python -B window_continue.py "$EXACT_REPLAY" /tmp/fee-observer "$DEV" /tmp/fee-frozen.gz /tmp/fee-final.gz
python -B window_summary.py /tmp/fee-frozen.gz /tmp/fee-final.gz /tmp/fee-summary.json
python -B window_cost_build.py "$REPLAY_CPP" /tmp/fee-time-native.cpp /tmp/fee-time-cycle.cpp
g++ -std=c++23 -O2 /tmp/fee-time-native.cpp -o /tmp/fee-time-native
g++ -std=c++23 -O2 -I"$PWD" /tmp/fee-time-cycle.cpp -o /tmp/fee-time-cycle
python -B window_cost.py /tmp/fee-time-native /tmp/fee-time-cycle "$DEV" /tmp/fee-frozen.gz /tmp/fee-cost.json
```
