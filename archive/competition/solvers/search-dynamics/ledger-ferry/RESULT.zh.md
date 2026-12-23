# 两张纸，一次只涂一位
在ColorFerry完整真机上将每步红/蓝反事实两张单子改成带符号增量。一条是“未决人全红”，另一条是“未决人全蓝”。确定第i个原名以后只需翻其中一张的一位。红尾先后照P、蓝尾照实际已付D。翻一人是原物理词里挪一次，人跨过所有红色原序后继与蓝色供体前驱；成本Δ=O带 p人−p带 O人，三旧三新邻接取真G/R。坐标的4位小表拼64位金量，费用×乘保64位。D/窗口可能在同一张临时账失败，此时仍给切面价，只在晋级为真实最好词时复核；生产真写入还要原D/窗/费重算。几何、定价、束、原生时间窗均沿ColorFerry，非从头重写。单翻原核独立验证见evidence/validation/closed-loop-panel/color_incremental_two_ledgers.cpp。
   
180个微原图，生产人工入口用实际P/D与字面穷举：180张均逐分同离核参照，177张达到有限着色空间的原分最高，112张越过P。既定69场真实已选U/D，每个都跑固定.400秒上限（全不截）原扫描对增量扫描：69/69同原词、同市场数和询价数；本机所耗内核CPU中位比2.8674x。用相同.012秒两机各自定时：截断65比0，3胜66平0负，原分均差+.00009895。只是同一批来源的交易局部时间收益，绝非全程快2.87倍或榜上能涨；无独立锁整赛结果时不引申。276条条件原单在conditional，完整无参6普通/6真见证费+1在complete-ship，12/12，作者本机CPU4.52146–4.53832s，峰51836KiB。发布源3ac6b9d5…为65136 LF/65501 CRLF，GCC14.2.0 -std=c++23 -static -s -O2，ELF 18f7cdf5…。
   
重建：python transfer.py；python build.py /tmp/sub.cpp ship；g++-14 -std=c++23 -static -s -O2 /tmp/sub.cpp -o /tmp/sub；python complete.py /tmp/sub ship 0、1。微核另以本目录build.py manual与evidence/controlled-reconnection/counterfactual-color-market/market.cpp 编译后给production_tiny.py。timed_twins.py固定69物理来价，先生成两种生产manual仅插clock，随机交错、同核。保留实际完整stdout与双收费复算。
