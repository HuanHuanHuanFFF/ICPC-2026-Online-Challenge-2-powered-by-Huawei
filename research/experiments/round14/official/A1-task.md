# CF2291A 本地独立研究 A1

按 KDA Basic Flow 和 Humanize Flame Chase 进行。先看 problem.txt、seed.cpp、trial.py。目标是在隐藏同族新种子上最大化总分，优先一次能影响大量任务的结构创新。起点为 V37。保留 Fee 的预算首解防线。比较是否能突破强合法排列收敛过早的问题。
只在当前任务目录操作。禁止读取父目录或其他项目、联网搜索、调用其他模型、修改配置、提交比赛、Git 写操作和推送。不得使用其他服务、付费或重置额度。不要触碰凭证。测试单进程，每次只测一份程序。程序为 GNU C++23，使用 stdin/stdout，单线程，5 秒／256 MiB，避免编译器特定 ISA。源文件 ≤60000 字节，正常排版、中文注释、少宏。不要改种子、题面、测试程序或输入。

第一轮若无 HANDOFF.md，先创建 docs/draft.md，概述目标、正确性不变量、基线、一个可证伪的结构假说、验证以及后续计划。然后先执行 python trial.py seed.cpp sample1 sample2 bench1-mix，先将输入费用和得分等实测记录到 HANDOFF.md 并简述接手者的第一项实验。只做这一步便结束本轮。若目录错误、编译不可用或受权限阻拦，请说明事实并停止。
之后每轮读交接与证据，基于上一轮结果检验一个假说，独立写新的候选 candidate01.cpp、candidate02.cpp 等，不覆盖历史。实际运行 python trial.py 文件名 sample1 sample2 bench1-mix bench1-wide bench1-fixed bench1-dense，对照父本，说明选择、反证和假设。候选与基线都要独立通过官方评分器。按真实得分和泛化证据决定保留、修订或否决。不要因一次计时小涨宣称胜出。把交接提前并持续写入 HANDOFF.md，避免模型额度切断时丢失成果。只由主控另做穷举、正式排队、选版。
