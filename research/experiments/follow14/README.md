# CF2291A 补交状态

已核实 21/21 份，逐点记录 525 条。历史基准为 79 次提交，新一批包括 19 份原有命名候选和单独指定的 V44.3-O2。

17:32 以原编译器尝试恢复 [V44.3](https://codeforces.com/contest/2291/submission/402052595)，站点拒绝完全相同的源码，没有生成提交号，不计入实交。第 21 份按追加指令保留 O3，取消强制循环展开，单列为终测候选。

最后正分 [V44.3-O3-only](https://codeforces.com/contest/2291/submission/402086850) **909.626**，提交号 402086850。

[逐点成绩](points.csv) · [源文件与哈希](queue.csv) · [深度复盘](../../CF2291A_DEEP_REVIEW.md) · [补测记录](checks.csv) · [前轮精确版本检查](../round14/checks.csv)

此次按 research 根目录下有版本名的独立参赛源码盘点。早期 V7 至 V22 的阅读版和打包版按同一算法归并。V19、V20 原件及其 .1 已知有越界问题，修复后的 .3 都有正式成绩，不再发送旧件。没有将实验目录下的诊断程序、任意拼接草稿、相同源码的不同编译参数和私有工作目录中的每个中间子代当作新版本。

每份正式成绩以 Codeforces 的 API 为准。页面展示的空行会变成一个空格，比较前统一换行并去掉至多一个终止换行。检查完整展示指纹与每份原始文件哈希，记录不因一次总分略低就删除。

[补交与原轮五份基准的逐点比较](paired.csv) · [V35 极紧预算复测](extreme35.txt)

|序|版本|时间（北京时间）|提交号|分数|通过|最高 ms|
|---:|---|---|---|---:|---:|---:|
|1|[V24](../../solvers/CF2291A-EvoX-BlankB2-Astra-V24.cpp)|15:48:55|[402077427](https://codeforces.com/contest/2291/submission/402077427)|883.181|25|4546|
|2|[V37.1](../../solvers/CF2291A-Direct-Prune-Codex-V37.1.cpp)|15:49:24|[402077468](https://codeforces.com/contest/2291/submission/402077468)|909.762|25|4437|
|3|[V44.3-O2](../../solvers/CF2291A-Direct-EvoXFlags-Codex-V44.3-O2.cpp)|15:59:09|[402078271](https://codeforces.com/contest/2291/submission/402078271)|909.137|25|4500|
|4|[V41](../../solvers/CF2291A-Direct-Prefix-Codex-V41.cpp)|16:00:15|[402078372](https://codeforces.com/contest/2291/submission/402078372)|909.703|25|4390|
|5|[V27](../../solvers/CF2291A-Relay-BlankA2-Astra-V27.cpp)|16:09:24|[402079202](https://codeforces.com/contest/2291/submission/402079202)|898.815|25|4515|
|6|[V32.1](../../solvers/CF2291A-EvoX-Relay29-Astra-V32.1.cpp)|16:11:22|[402079385](https://codeforces.com/contest/2291/submission/402079385)|909.975|25|4484|
|7|[V29.1](../../solvers/CF2291A-Direct-Geometry-Codex-V29.1.cpp)|16:21:11|[402080287](https://codeforces.com/contest/2291/submission/402080287)|910.003|25|4437|
|8|[V33.1](../../solvers/CF2291A-EvoX-Relay33-Astra-V33.1.cpp)|16:21:34|[402080333](https://codeforces.com/contest/2291/submission/402080333)|909.392|25|4453|
|9|[V29.2](../../solvers/CF2291A-Direct-Budget-Codex-V29.2.cpp)|16:31:18|[402081231](https://codeforces.com/contest/2291/submission/402081231)|909.304|25|4421|
|10|[V35](../../solvers/CF2291A-Direct-Arc-Codex-V35.cpp)|16:31:39|[402081261](https://codeforces.com/contest/2291/submission/402081261)|910.237|25|4375|
|11|[V29.3](../../solvers/CF2291A-Direct-Budget-Codex-V29.3.cpp)|16:41:25|[402082107](https://codeforces.com/contest/2291/submission/402082107)|910.001|25|4500|
|12|[V33.3](../../solvers/CF2291A-Direct-Budget-Codex-V33.3.cpp)|16:41:48|[402082141](https://codeforces.com/contest/2291/submission/402082141)|909.617|25|4421|
|13|[V36](../../solvers/CF2291A-Direct-Prefix-Codex-V36.cpp)|16:51:38|[402082986](https://codeforces.com/contest/2291/submission/402082986)|909.765|25|4343|
|14|[V33.4](../../solvers/CF2291A-Direct-Budget-Codex-V33.4.cpp)|16:52:01|[402083018](https://codeforces.com/contest/2291/submission/402083018)|909.807|25|4328|
|15|[V36.1](../../solvers/CF2291A-Direct-Prefix-Codex-V36.1.cpp)|17:01:48|[402083943](https://codeforces.com/contest/2291/submission/402083943)|909.749|25|4437|
|16|[V44.1](../../solvers/CF2291A-Fusion-KDA-Codex-V44.1.cpp)|17:02:11|[402083976](https://codeforces.com/contest/2291/submission/402083976)|909.530|25|4406|
|17|[V21-perfcost](../../solvers/CF2291A-Direct-Perf-Codex-V21-PerfCost.cpp)|17:11:58|[402084815](https://codeforces.com/contest/2291/submission/402084815)|910.062|25|4578|
|18|[V51](../../solvers/CF2291A-Direct-Order-Codex-V51.cpp)|17:12:20|[402084846](https://codeforces.com/contest/2291/submission/402084846)|909.414|25|4468|
|19|[V44.2](../../solvers/CF2291A-EvoX-Relay44-Astra-V44.2.cpp)|17:22:05|[402085742](https://codeforces.com/contest/2291/submission/402085742)|910.192|25|4468|
|20|[V53.1](../../solvers/CF2291A-Direct-Order-Codex-V53.1.cpp)|17:22:26|[402085778](https://codeforces.com/contest/2291/submission/402085778)|909.817|25|4500|
|21|[V44.3-O3-only](../../solvers/CF2291A-Direct-EvoXFlags-Codex-V44.3-O3Only.cpp)|17:34:24|[402086850](https://codeforces.com/contest/2291/submission/402086850)|909.626|25|4468|
