# Folio 原生截止观察器：只登记，不运行

目的：在**新的一次原生 main**的自然 clip 处分开回答（1）原 terminal row 已生成几个、有哪几个词可完整回溯、硬预算和真分如何；（2）同一旧判断实际发生在 local stop 之前还是之后，以及离上层 phase 和题面 hard end 的距离。它不把任何观察词接回主链，不做恢复、不改预算、不调参。这份文件只是方案。旧日志不能补写为新运行，本轮未落地代码或运行。

## 单一安排，待主控另授

- 唯一预登记输入：用户自造 `dev-fee-front-01`，n=500, DAG246，B=7277361341344，原生路径 `/tmp/cf2291a-validation-1219/dev/dev-fee-front-01.in`，读到3237865字节，SHA `aa4126bb167c39a3a951ff242b7b3acb9d784624df3e46e00e4b6ae25e234a2e`。用原历史 active `CAR` 档案 4 stages 中5次 clip 作为选择理由，不使用旧结果来调整检测条件。无替补例、无 retry、无软件/线上参赛者或隐藏输入。
- 源只取历史 #402832037 精确 SHA `c441cbc2fc8ef93c38d7b291cf892f8c7edbce3826a7ca02626088c7ee0c2d43`，已核同体见现有 `FOLIO-CUTOFF-ARCHIVES.json`。以正常 `-std=gnu++23 -O2 -pipe -static -s -DONLINE_JUDGE` 本机 g++14.2 建只读观察构建，逐锚反演为原展开体，保留 GNU pragmas、种子和所有更新门。若后来执行只一子进程，统一 solver-benchmark.lock，5秒 CPU 256 MiB +原短 wall 安全约束及 wait4，判断整词合法，没有本地分数门。不与旧 observer 的时间做 A/B 归因。

## 插点与原决策透明性

1. 只从 `Folio::chase` 现有两个调用附近登记 `stage,solve_role,until,stop` 元数据，不做额外 `cpu()` 采样，不改变控制变量。`solve` 对 `tender` 的 chart 序可由 `case_seq` 计数在实际函数入口记一次；为避免每张 chart 新计数，最简生产观察形态只用真实 `names`snapshot（此 solve 开始已完成数）配 `solve_role`、同 stage 两个槽即可，过期 chart 的确切卡区间另记录。两次原 solve 在原截止后会被更宽的 `cpu()+.001>=stop` 外门阻断，因此每次最多1次真实 clip，4×2=8条记录；超上限仅一个 `overflow` 标志，不覆盖、不报纯负。
2. 原 `if ((s&7)==0 && cpu()+.0005>stop)` 在同一短路位置只采样一次 `cpu()`，保存为 `guard_now`，将原同一 binary64 表达式和严格 `>` 使用此值。无 f 查验之前的额外 `clock` 调用。只有原条件为真，且原 `stopped++` 的轨迹会执行时，读取快照，原 `return` 始终执行。监视器不依赖或改动 RNG、`ans`、`f`、`cur`、`ah`、`bq::a` 或 phase/local 判定，不加循环迭代。
3. 信用量强约束：固定数组小于32KiB；每个 clip 必记 `pid,stage,solve_role,k,m,s,n,guard_now,actual_stop,phase_until,old_stopped+1,old_names`。`guard_now/actual_stop/phase_until` 采用 `%a` 或现有 binary64 bitpattern，不用打印小数去猜有无余量。保存局部 ans 的整数 C/G/R（总体 G 含 Q）；若存在终格，记每个 h≥4 的 `unavailable/prev/Cell.c/Cell.v`、其唯一来源 `(all xor bit_h,m)`，以及最终判定。硬5秒同原实际 `clock_t` 口径比较并列录 wait4，不混 wall；不能把调度/仪表差当成剩余量。
4. 如果确实有在 `s` 前已完工的 `prev≥0` 行，**仅**捕获该 clip 的原根 P 任务ID和最多6对卡边界；对至多3行沿原 f 回指读出每步结尾卡 h（0=出一个背景任务），固定 byte 链，直到 (0,0)。不做 assess、真值/合法比较、不搜索、不申请堆、不在这里构造或保存一条 `ab`。f 马上由原 return 析构，不能把裸 f 指针带到之后。按整个进程最多24条×500步 + 8个根；保存完可额外采一次 `cpu` 看一次性观察开销（仅诊断）并作为单独字段。若只开 scalar 通道、未输出词，则不能回答“真分更高”。
5. 选择器绑定原 `res` 并按原 stdout 先输出；所有记录事后统一 `stderr` 发出。原 `stdout` 不加调试字段。优先失败上报、保留轨；若资源超限、缺记录或 observer 覆盖标志为真，不能用作分母。既有 `clock()` 决策式保持了同已采样值语义，不等于插桩不改变后续 CPU 时间和轨迹；压缩诊断的时间只用于解释自己的新过程，不追归旧历史。

## 离线判读，先锁定结论边界

- 对所有记录用**同一上层止点和 guard_at**统一分箱：`stop−.0005 < guard_now < stop`（最多 .5ms 的 guard 带）、`guard_now >= stop`（局部已经过线），后者再报告相对 phase/hard 的真实距离。靠精确位模式验证原条件；在真实闰差/近边缘标明 binary64 比较。把 clip 发生时的 local headroom 和仪表开销分别保存，不拿 post-hook 或阶段末晚时计算替代。即使正余量也不能证明在目标机器足够完整认证。
- 行必须先以 `(all xor bit_h)<s` 和 live `prev>=0` 交叉吻合，同一个完成行不得从输家复制。离线解析同一原生物理输入和根卡表：背景固定顺序、每张卡唯一出现、所有已接收 task IDs 无重漏，再独立重算整题 C/G/R/DAG/window，要求 `Cell.c+dR == 完词 C`，对临界分以原 double 表达式判 `candidate > ans+1e−13` 并另报高精度真分。`prev` 数据错或断链是新正确性问题应即时停；不能用补生成词修整该记录。
- 第1层结果：是否读到自然 clip 及总数，哪些截止位；第2层：成熟且完整合法的行数；第3层：真实可提升当时局部 ans 的行数及所在时箱。没有事件是没触发；只有空行是这个样本不支持；全部过线是不可用；同一条扎实正项也只是自然状态覆盖，**不是发布提分、不是安全延时方案、更不是被纳入全局最终答案**。不执行任何恢复或制作在线版本。
