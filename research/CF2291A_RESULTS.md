# CF2291A 官方初测成绩与逐点核对

[按框架、场景和实现者查找版本](CF2291A_VERSIONS.md) · [新旧文件名与指纹](CF2291A_versions.csv)

<!-- r17 -->
## R17 · 六路各 150 分钟

截至 2026-12-15 第 17 轮结束，初测峰值为 [V166](solvers/CF2291A-KDA-FlameRepairValue-AstraC-V166.cpp) [实交 402246421](https://codeforces.com/contest/2291/submission/402246421)，**910.740**。最后正分为 [V166.3](solvers/CF2291A-Fusion-FanIn-Codex-V166.3.cpp) [实交 402281833](https://codeforces.com/contest/2291/submission/402281833)，**910.608**。终测尚无结果。下一轮提交前重新核对线上状态。

本轮 44 份实交，1100 条逐点记录。[复盘与选版](experiments/r17/FINAL.md) · [看板](experiments/r17/dashboard.html) · [回执](experiments/r17/online.csv) · [逐点](experiments/r17/points.csv) · [源码谱系](experiments/r17/lineage.csv)

## 较早轮次的记录

<!-- evo15 -->
**北京时间 12-15 03:20**　已核实本轮 41 份实交，历史共 141 份。初测纪录仍为 [EvoX-Relay55-Astra-V44.3 的 910.301](https://codeforces.com/contest/2291/submission/402052595)。本轮最高及最后正分均为 [Pro-Arc-Codex-V104 的 909.718](https://codeforces.com/contest/2291/submission/402199666)。终测未知。[回执与哈希](experiments/evo15/online.csv) · [逐点成绩](experiments/evo15/points.csv) · [研究记录](experiments/evo15/README.md)

**本批已暂停**　[收尾结果与停机记录](experiments/evo15/pause.md) · [程序来源](experiments/evo15/lineage.csv) · [逐点覆盖](experiments/evo15/coverage.csv)。五条控制器均已退出，无待判、无自动重启。下文保留各时点的原始进度。

**12 月 14 日 22:55:24 初测复核**　[本账号](https://codeforces.com/api/contest.status?contestId=2291&handle=HuanF&from=1&count=1000)仍为 100 份，无待判。最高 [V44.3](https://codeforces.com/contest/2291/submission/402052595) 910.301，最后正分 [V44.3-O3-only](https://codeforces.com/contest/2291/submission/402086850) 909.626。[启动榜单](review/top20_20261214_2255.md)第一 914.899，第 16 名 914.161，第 20 名 914.035。终测未知。

**23:42**　[独立 EvoX V62](https://codeforces.com/contest/2291/submission/402162257) 与[融合 V63](https://codeforces.com/contest/2291/submission/402162620) 已实交，已核验。
<!-- evo15:end -->

<!-- follow14 -->
**12 月 14 日 17:37 更新**　累计 100 次实交，无待判。初测最高 [V44.3](https://codeforces.com/contest/2291/submission/402052595) **910.301**。最后正分 [V44.3-O3-only](https://codeforces.com/contest/2291/submission/402086850) **909.626**（[终测源码](solvers/CF2291A-Direct-EvoXFlags-Codex-V44.3-O3Only.cpp)），保留 O3 并取消强制展开。[21 份实交](experiments/follow14/README.md) · [深度复盘](CF2291A_DEEP_REVIEW.md)。下文保留凌晨快照。
<!-- follow14:end -->

<!-- round14 -->
## 12 月 14 日新一轮

初测最高 [V44.3](https://codeforces.com/contest/2291/submission/402052595) **910.301**，最后正分 [V54.1](https://codeforces.com/contest/2291/submission/402054423) **910.144**。终测采用最后一次正分程序。

[提交时间、语言和精确源码哈希](experiments/round14/submissions.csv) · [25 点原始结果](experiments/round14/online.csv) · [本地核验](experiments/round14/checks.csv) · [上轮六份性能分支](experiments/silicon13/online.csv)

|版本|官方记录|初测|说明|
|---|---|---:|---|
|[V22.1](solvers/CF2291A-Direct-ProReview-Codex-V22.1.cpp)|[401982984](https://codeforces.com/contest/2291/submission/401982984)|910.191|历史对照，GCC14|
|[V22.1](solvers/CF2291A-Direct-ProReview-Codex-V22.1.cpp)|[401983746](https://codeforces.com/contest/2291/submission/401983746)|909.695|历史对照，GCC13|
|[V23](solvers/CF2291A-Relay-BlankA2-Astra-V23.cpp)|[402046776](https://codeforces.com/contest/2291/submission/402046776)|890.271|A2 混合短段退火|
|[V25](solvers/CF2291A-Relay-SeedA1-Astra-V25.cpp)|[402046804](https://codeforces.com/contest/2291/submission/402046804)|898.428|A1 双端滑移与分岔|
|[V25.1](solvers/CF2291A-Relay-SeedA1-Astra-V25.1.cpp)|[402047248](https://codeforces.com/contest/2291/submission/402047248)|904.682|A1 限制原路撤销|
|[V26](solvers/CF2291A-EvoX-SeedB1-Astra-V26.cpp)|[402047265](https://codeforces.com/contest/2291/submission/402047265)|905.577|B1 三切与四切联合|
|[V28](solvers/CF2291A-EvoX-BlankB2-Astra-V28.cpp)|[402047673](https://codeforces.com/contest/2291/submission/402047673)|896.904|B2 整程序演化第 5 代|
|[V29](solvers/CF2291A-Fusion-FourWay-Astra-V29.cpp)|[402047690](https://codeforces.com/contest/2291/submission/402047690)|910.288|A1、B1 等跨架构融合|
|[V30](solvers/CF2291A-Direct-Chains-Astra-V30.cpp)|[402048088](https://codeforces.com/contest/2291/submission/402048088)|909.812|V29 加窄偏序重排|
|[V31](solvers/CF2291A-Direct-Chains-Astra-V31.cpp)|[402048099](https://codeforces.com/contest/2291/submission/402048099)|909.994|V30 加区间重组|
|[V26.1](solvers/CF2291A-EvoX-SeedB1-Astra-V26.1.cpp)|[402048471](https://codeforces.com/contest/2291/submission/402048471)|907.274|B1 EvoX 第 2 代|
|[V30.1](solvers/CF2291A-Direct-Chains-Astra-V30.1.cpp)|[402048478](https://codeforces.com/contest/2291/submission/402048478)|909.770|链束扩展与截止日计数|
|[V32](solvers/CF2291A-EvoX-Relay29-Astra-V32.cpp)|[402048823](https://codeforces.com/contest/2291/submission/402048823)|909.864|EvoX 第二批首代，不等长双块|
|[V33](solvers/CF2291A-Direct-Pair-Codex-V33.cpp)|[402048831](https://codeforces.com/contest/2291/submission/402048831)|910.260|从两处取点并在第三处合并|
|[V32.2](solvers/CF2291A-EvoX-Relay29-Astra-V32.2.cpp)|[402049222](https://codeforces.com/contest/2291/submission/402049222)|910.280|EvoX 第 7 代，局部双链交织|
|[V34](solvers/CF2291A-Direct-Pair-Codex-V34.cpp)|[402049232](https://codeforces.com/contest/2291/submission/402049232)|909.748|单个阻挡者重定位|
|[V35.1](solvers/CF2291A-Direct-Arc-Codex-V35.1.cpp)|[402049596](https://codeforces.com/contest/2291/submission/402049596)|909.886|强制邻接与区间二分束，含隔槽修复|
|[V33.2](solvers/CF2291A-Fusion-EvoXBudget-Codex-V33.2.cpp)|[402049610](https://codeforces.com/contest/2291/submission/402049610)|910.010|EvoX 三队交织，含隔槽修复|
|[V38](solvers/CF2291A-Fusion-Prefix-Codex-V38.cpp)|[402049960](https://codeforces.com/contest/2291/submission/402049960)|910.151|多父前缀重组与预算融合|
|[V37](solvers/CF2291A-Direct-Budget-Codex-V37.cpp)|[402049966](https://codeforces.com/contest/2291/submission/402049966)|910.083|V33 评分搜索与预算融合|
|[V40](solvers/CF2291A-EvoX-Relay33-Astra-V40.cpp)|[402050314](https://codeforces.com/contest/2291/submission/402050314)|908.556|EvoX 四条常驻轨迹|
|[V39](solvers/CF2291A-Direct-Arc-Codex-V39.cpp)|[402050462](https://codeforces.com/contest/2291/submission/402050462)|909.680|强制邻边稳定切口扫描|
|[V42](solvers/CF2291A-Fusion-Prefix-Codex-V42.cpp)|[402050891](https://codeforces.com/contest/2291/submission/402050891)|910.053|前缀合成与等价定价加速|
|[V29.4](solvers/CF2291A-Direct-Budget-Codex-V29.4.cpp)|[402051021](https://codeforces.com/contest/2291/submission/402051021)|909.641|V29 加预算救援|
|[V43](solvers/CF2291A-Direct-Price-Codex-V43.cpp)|[402051181](https://codeforces.com/contest/2291/submission/402051181)|909.244|局部加价与真实分差控温|
|[V44](solvers/CF2291A-Fusion-KDA-Codex-V44.cpp)|[402051288](https://codeforces.com/contest/2291/submission/402051288)|910.242|双亲共同偏序的下闭集重组|
|[V45](solvers/CF2291A-EvoX-Relay43-Astra-V45.cpp)|[402051427](https://codeforces.com/contest/2291/submission/402051427)|909.509|EvoX 三轨迹与置换环前驱闭包|
|[V46](solvers/CF2291A-KDA-FlameChase-AstraA2-V46.cpp)|[402051640](https://codeforces.com/contest/2291/submission/402051640)|910.098|官方 Flame Chase A2 全局变长切段|
|[V47](solvers/CF2291A-Fusion-KDA-Codex-V47.cpp)|[402051707](https://codeforces.com/contest/2291/submission/402051707)|909.723|V46 全局构造与 V44 共同偏序重组|
|[V48](solvers/CF2291A-Direct-Order-Codex-V48.cpp)|[402051887](https://codeforces.com/contest/2291/submission/402051887)|909.576|超大偏序的并交混合前缀|
|[V49](solvers/CF2291A-EvoX-Relay44-Astra-V49.cpp)|[402052012](https://codeforces.com/contest/2291/submission/402052012)|909.927|EvoX 三亲共同偏序与精确次优路径|
|[V50](solvers/CF2291A-EvoX-Relay44-Astra-V50.cpp)|[402052215](https://codeforces.com/contest/2291/submission/402052215)|909.212|EvoX 解除双块与骨架间的人工次序|
|[V52](solvers/CF2291A-Direct-Order-Codex-V52.cpp)|[402052321](https://codeforces.com/contest/2291/submission/402052321)|909.884|接边目标驱动的多次最小割|
|[V53](solvers/CF2291A-KDA-FlameChase-AstraA1-V53.cpp)|[402052503](https://codeforces.com/contest/2291/submission/402052503)|910.246|官方 A1 交错双交换的变深搜索|
|[V44.3](solvers/CF2291A-EvoX-Relay55-Astra-V44.3.cpp)|[402052595](https://codeforces.com/contest/2291/submission/402052595)|910.301|EvoX 依赖密度调节搜索范围|
|[V55](solvers/CF2291A-EvoX-Relay55-Astra-V55.cpp)|[402052791](https://codeforces.com/contest/2291/submission/402052791)|908.954|EvoX 按逆序面积裁剪搜索树|
|[V54](solvers/CF2291A-Fusion-DualArm-Codex-V54.cpp)|[402052894](https://codeforces.com/contest/2291/submission/402052894)|909.705|V44.3 加双侧联动热身|
|[V56](solvers/CF2291A-Fusion-KDA-Codex-V56.cpp)|[402053076](https://codeforces.com/contest/2291/submission/402053076)|909.820|双侧联动与变深搜索交替|
|[V57](solvers/CF2291A-EvoX-Relay55-Astra-V57.cpp)|[402053188](https://codeforces.com/contest/2291/submission/402053188)|910.129|EvoX 不交区间旋转动态规划|
|[V58](solvers/CF2291A-KDA-FlameChase-AstraA2-V58.cpp)|[402053348](https://codeforces.com/contest/2291/submission/402053348)|909.878|官方 A2 两链投影联合定价|
|[V59](solvers/CF2291A-Fusion-KDA-Codex-V59.cpp)|[402053447](https://codeforces.com/contest/2291/submission/402053447)|909.858|两链束后接双侧热身|
|[V60](solvers/CF2291A-EvoX-Relay58-Astra-V60.cpp)|[402053646](https://codeforces.com/contest/2291/submission/402053646)|909.508|EvoX 多站换位双侧后缀 DP|
|[V59.1](solvers/CF2291A-Fusion-KDA-Codex-V59.1.cpp)|[402053754](https://codeforces.com/contest/2291/submission/402053754)|909.647|按路径覆盖分流两链束与双侧热身|
|[V61](solvers/CF2291A-EvoX-Relay61-Astra-V61.cpp)|[402053940](https://codeforces.com/contest/2291/submission/402053940)|910.057|EvoX 按依赖逆传费用密度构造首解|
|[V54.2](solvers/CF2291A-KDA-FlameChase-AstraA1-V54.2.cpp)|[402054072](https://codeforces.com/contest/2291/submission/402054072)|909.792|官方 A1 旋转分行批量检查|
|[V54.3](solvers/CF2291A-KDA-FlameChase-AstraA1-V54.3.cpp)|[402054301](https://codeforces.com/contest/2291/submission/402054301)|909.532|官方 A1 等长交换窗口批量过滤与噪声对齐|
|[V54.1](solvers/CF2291A-Fusion-DualArm-Codex-V54.1.cpp)|[402054423](https://codeforces.com/contest/2291/submission/402054423)|910.144|按最小路径覆盖启用双侧旋转|
<!-- round14:end -->

## 12 月 13 日早期 26 份提交

本节截至 V20.3，最高 **V21，910.175**，当时最后正分 **V20.3，909.386**。初测榜展示最高，终测按最后正分程序。来源：[初期逐点](CF2291A_scores.csv)、[V5 起原始分与源码哈希](CF2291A_online.csv)、[研究账本](CF2291A_STATE.md)。

## 初期六次提交

|版本|提交|初测|最高 ms|
|---|---|---:|---:|
|V1a|[401883063](https://codeforces.com/contest/2291/submission/401883063)|883.184|4125|
|V2|[401888809](https://codeforces.com/contest/2291/submission/401888809)|884.939|4171|
|V1b|[401888928](https://codeforces.com/contest/2291/submission/401888928)|884.676|4187|
|V3|[401893860](https://codeforces.com/contest/2291/submission/401893860)|885.838|4171|
|V4|[401899197](https://codeforces.com/contest/2291/submission/401899197)|895.471|4218|
|V4.1|[401903279](https://codeforces.com/contest/2291/submission/401903279)|898.892|4203|

## 固定基线 V5 以来的提交

|版本|提交|初测|比上次|比 V5|比上次胜/平/负|最高 ms|实交文件|
|---|---|---:|---:|---:|---:|---:|---|
|V5|[401907685](https://codeforces.com/contest/2291/submission/401907685)|900.868|0|0|—|4218|[CF2291A-Legacy-Start-Unknown-V5.cpp](solvers/CF2291A-Legacy-Start-Unknown-V5.cpp)|
|V6|[401909678](https://codeforces.com/contest/2291/submission/401909678)|899.206|-1.662|-1.662|7/2/16|4031|[CF2291A-Legacy-Start-Unknown-V6.cpp](solvers/CF2291A-Legacy-Start-Unknown-V6.cpp)|
|V5b|[401917634](https://codeforces.com/contest/2291/submission/401917634)|900.245|+1.039|-0.623|18/1/6|4171|[CF2291A-Legacy-Start-Unknown-V5.1.cpp](solvers/CF2291A-Legacy-Start-Unknown-V5.1.cpp)|
|V7|[401923165](https://codeforces.com/contest/2291/submission/401923165)|901.013|+0.768|+0.145|16/2/7|4125|[CF2291A-Direct-Budget-Astra-V7.1.cpp](solvers/CF2291A-Direct-Budget-Astra-V7.1.cpp)|
|V8.3|[401925644](https://codeforces.com/contest/2291/submission/401925644)|903.267|+2.254|+2.399|22/2/1|4140|[CF2291A-Relay-Search-Astra-V8.3.cpp](solvers/CF2291A-Relay-Search-Astra-V8.3.cpp)|
|V9|[401927045](https://codeforces.com/contest/2291/submission/401927045)|907.002|+3.735|+6.134|17/1/7|4171|[CF2291A-Relay-Search-Astra-V9.1.cpp](solvers/CF2291A-Relay-Search-Astra-V9.1.cpp)|
|V10|[401927890](https://codeforces.com/contest/2291/submission/401927890)|908.591|+1.589|+7.723|19/1/5|4093|[CF2291A-Relay-Search-Astra-V10.1.cpp](solvers/CF2291A-Relay-Search-Astra-V10.1.cpp)|
|V11|[401929247](https://codeforces.com/contest/2291/submission/401929247)|908.973|+0.382|+8.105|12/2/11|4203|[CF2291A-Relay-Search-Astra-V11.1.cpp](solvers/CF2291A-Relay-Search-Astra-V11.1.cpp)|
|V12.3|[401930647](https://codeforces.com/contest/2291/submission/401930647)|909.044|+0.071|+8.176|12/2/11|4203|[CF2291A-Relay-Search-Astra-V12.3.cpp](solvers/CF2291A-Relay-Search-Astra-V12.3.cpp)|
|V13|[401931857](https://codeforces.com/contest/2291/submission/401931857)|908.507|-0.537|+7.639|9/2/14|4171|[CF2291A-Relay-Search-Astra-V13.1.cpp](solvers/CF2291A-Relay-Search-Astra-V13.1.cpp)|
|V14|[401932856](https://codeforces.com/contest/2291/submission/401932856)|908.732|+0.225|+7.864|14/1/10|4203|[CF2291A-Relay-Search-Astra-V14.1.cpp](solvers/CF2291A-Relay-Search-Astra-V14.1.cpp)|
|V15|[401934170](https://codeforces.com/contest/2291/submission/401934170)|909.295|+0.563|+8.427|15/2/8|4234|[CF2291A-Relay-Search-Astra-V15.1.cpp](solvers/CF2291A-Relay-Search-Astra-V15.1.cpp)|
|V16|[401934831](https://codeforces.com/contest/2291/submission/401934831)|908.898|-0.397|+8.030|11/2/12|4218|[CF2291A-Relay-Search-Astra-V16.1.cpp](solvers/CF2291A-Relay-Search-Astra-V16.1.cpp)|
|V17|[401936172](https://codeforces.com/contest/2291/submission/401936172)|909.618|+0.720|+8.750|14/2/9|4234|[CF2291A-Relay-Search-Astra-V17.1.cpp](solvers/CF2291A-Relay-Search-Astra-V17.1.cpp)|
|V21|[401938423](https://codeforces.com/contest/2291/submission/401938423)|910.175|+0.557|+9.307|15/1/9|4218|[CF2291A-Fusion-Slots-Astra-V21.1.cpp](solvers/CF2291A-Fusion-Slots-Astra-V21.1.cpp)|
|V8.1|[401958565](https://codeforces.com/contest/2291/submission/401958565)|903.304|-6.871|+2.436|3/2/20|4171|[CF2291A-Relay-Search-Astra-V8.1.cpp](solvers/CF2291A-Relay-Search-Astra-V8.1.cpp)|
|V12.1|[401958836](https://codeforces.com/contest/2291/submission/401958836)|908.512|+5.208|+7.644|19/2/4|4171|[CF2291A-Relay-Search-Astra-V12.1.cpp](solvers/CF2291A-Relay-Search-Astra-V12.1.cpp)|
|V18|[401959671](https://codeforces.com/contest/2291/submission/401959671)|909.065|+0.553|+8.197|15/2/8|4109|[CF2291A-Relay-Search-Astra-V18.1.cpp](solvers/CF2291A-Relay-Search-Astra-V18.1.cpp)|
|V19.3|[401959929](https://codeforces.com/contest/2291/submission/401959929)|909.750|+0.685|+8.882|12/1/12|4187|[CF2291A-Fusion-Slots-Astra-V19.3.cpp](solvers/CF2291A-Fusion-Slots-Astra-V19.3.cpp)|
|V20.3|[401960887](https://codeforces.com/contest/2291/submission/401960887)|909.386|-0.364|+8.518|10/3/12|4156|[CF2291A-Fusion-Slots-Astra-V20.3.cpp](solvers/CF2291A-Fusion-Slots-Astra-V20.3.cpp)|

## 逐点比较

|点|V5|V12.3|V15|V17|V21|V20.3|V21 − V5|V21 − V15|V21 − V17|V20.3 − V21|
|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|
|1|47.582|48.010|47.947|48.080|48.154|48.065|+0.572|+0.207|+0.074|-0.089|
|2|43.241|43.886|43.834|43.924|43.846|43.775|+0.605|+0.012|-0.078|-0.071|
|3|34.239|34.242|34.266|34.262|34.500|34.363|+0.261|+0.234|+0.238|-0.137|
|4|32.519|32.989|33.029|33.011|33.059|32.907|+0.540|+0.030|+0.048|-0.152|
|5|29.839|30.001|30.023|30.054|29.994|29.998|+0.155|-0.029|-0.060|+0.004|
|6|37.840|38.465|38.616|38.587|38.606|38.474|+0.766|-0.010|+0.019|-0.132|
|7|32.115|32.092|32.092|32.092|32.115|32.115|0|+0.023|+0.023|0|
|8|39.674|39.809|39.867|39.815|39.861|39.815|+0.187|-0.006|+0.046|-0.046|
|9|29.222|29.276|29.360|29.385|29.337|29.316|+0.115|-0.023|-0.048|-0.021|
|10|35.993|36.979|37.193|36.959|37.024|37.210|+1.031|-0.169|+0.065|+0.186|
|11|46.519|46.992|46.957|46.925|46.902|47.005|+0.383|-0.055|-0.023|+0.103|
|12|27.459|27.552|27.543|27.583|27.516|27.579|+0.057|-0.027|-0.067|+0.063|
|13|25.383|25.440|25.458|25.457|25.461|25.462|+0.078|+0.003|+0.004|+0.001|
|14|46.160|46.854|46.828|46.862|46.878|46.744|+0.718|+0.050|+0.016|-0.134|
|15|43.727|44.507|44.506|44.484|44.605|44.531|+0.878|+0.099|+0.121|-0.074|
|16|36.036|36.008|35.905|35.994|36.079|36.089|+0.043|+0.174|+0.085|+0.010|
|17|32.776|33.310|33.393|33.399|33.410|33.334|+0.634|+0.017|+0.011|-0.076|
|18|30.021|29.969|30.076|30.075|30.105|30.112|+0.084|+0.029|+0.030|+0.007|
|19|40.076|40.365|40.379|40.406|40.501|40.377|+0.425|+0.122|+0.095|-0.124|
|20|29.281|29.281|29.281|29.281|29.281|29.281|0|0|0|0|
|21|41.044|41.212|41.202|41.222|41.209|41.208|+0.165|+0.007|-0.013|-0.001|
|22|29.577|29.834|29.863|29.825|29.872|29.821|+0.295|+0.009|+0.047|-0.051|
|23|35.140|36.284|36.024|36.264|36.233|36.173|+1.093|+0.209|-0.031|-0.060|
|24|47.698|47.874|47.821|47.821|47.795|47.821|+0.097|-0.026|-0.026|+0.026|
|25|27.707|27.813|27.832|27.851|27.832|27.811|+0.125|0|-0.019|-0.021|
|合计|900.868|909.044|909.295|909.618|910.175|909.386|+9.307|+0.880|+0.557|-0.789|

## 核对口径

- V5b 只改注释，重跑差异显示限时启发式本身有波动。两次运行不足以估计完整方差。
- V5 是固定对照。逐点差不用于识别非公开输入、选择点号或调整硬编码。
- 共 26 份不同提交。表中所有版本每点事后取最大值之和为 911.046。这是事后统计，不能作为可提交成绩或算法上界。
- `python -B research/experiments/core13/ledger.py` 验证每份 25 行、舍入、总分与两个档案的 V5/V6 重叠部分。V5 起另验相对差值和源码 SHA-256；早期六份不据分数推定源码哈希。
