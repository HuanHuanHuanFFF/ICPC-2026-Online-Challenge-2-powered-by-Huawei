# H07 复核入口与证据边界

## 1. 装配资料，不改原档

私分支内的两个旧精选位于 research/experiments/dot-48h/M/ 下。先在各自目录核对 SHA256SUMS。目录和清单文件本身的 SHA256 如下；这里的提交号仅定位同一私库中的既有副本。

|精选|提交|SHA256SUMS 的 SHA256|
|---|---|---|
|H00-handoff/|401e6f587693c895eb3d191c45b962b93addefb2|594a807743368a46d0e9cd7d8429e8abb90fd355ea893c9926781703f872272c|
|H00-r-handoff/|1e2c0c3b7a9a41d6bc7052351421ab48c73eaeb0|ad593dbb9a6a6293e1577b04b1d17a338058b5b12dd6141b4deac68af4886b2b|

在另一个空目录中，依次复制两份旧精选、本次 H07-before 核心包的 proofs/、oracles/、evidence/（存在才复制），保留相对结构。本次 README.md、REPRO.md 作为导航；各份同名清单不要互相覆盖。若以后有勘误，以同一里程碑的 after 为准。若拿到的是云端完整包，以上覆盖步骤不需要。以下命令一律在组装好的副本运行，不在只读冻结目录运行。

**运行依赖。** 第一次旧精选提供 cut_distance.hpp、score_order.hpp、score_cert.py、instance.hpp、pivot_domain.hpp、quotient_radius.hpp、quotient_report.hpp、quotient_driver.cpp、profile_quotient.cpp、raw_report.py、check_spray4.py，均在 oracles/，以及 evidence/profile_quotient_spray.txt、check_spray4.txt。第二次旧精选主要补 S1 的整数真分证明和 T10 等纸面结论，不是编译依赖。H07-before 追加核对器与关键原始证据。T5 的旧稿少一条“尚未编译、运行”警示，证明和草稿不变；其状态以导航为准。

**证据打包。** 核心包将不用于命令输入的若干小日志原文收在 evidence/H07_T1_to_T4.txt 和 evidence/H07_W4.txt，后者也含 S1 与 S2。记录首行格式为

    @@ H07 原相对文件名 十进制字节数 SHA256

紧跟给定个数的原始字节，再跟单个 LF 分隔符。可直接按文件名查阅；若逐段核验，读取记录头后精确读 n 字节、验 SHA256，再消耗一个 LF。云端完整版不重复存组合件，直接有原相对路径的每条日志。部分日志记录中的 live/ 是当时的项目根，cloud/ 是可再生临时文件，不是另需下载的依赖。校验原字节时避免编辑器自行把 LF 改为 CRLF。日志中的时间、CPU、内存、负载和进程号不作逐字复现要求。

## 2. 最短核对：真实见证与两端反例

    python3 -B oracles/check_spray4.py evidence/profile_quotient_spray.txt
    python3 -B oracles/raw_report.py evidence/profile_quotient_spray.txt 0.08
    python3 -B oracles/raw_report.py evidence/profile_quotient_zip12.txt 0.08
    python3 -B oracles/negative_cases.py

第一条由固定种子独立生成 500 点图和其中一个 d=4 见证，重算逐项费用、两块颠倒矩形、DAG、窗、原分。第二三条从日志分量求有理包络，**不独立验证候选覆盖率**。spray 的最小距离 [4,4] 依赖 W4 对 d≤3 的完整排除，zip12 的 [5,?] 只证明至少五条，不证明存在正增量。最后一条枚举 S2 的三个漏解例和 W1 的 twin1、twin2，给定空白输出目录参数还可生成题面格式例子。它本身不依赖 S2 末节另列的 wall_driver。

请先看 evidence/quotient_notes.md 的“尚未判定”列，再读增量；喷洒图 d=4 并未算完。T2 的 spray、zip12、wide 只是 DAG 结构预筛，不能把它的按边百分率等同于 W4 的全域组合覆盖率。

## 3. 逐项命令

使用支持 __int128 的 GCC C++23；记录环境为 GCC 14.2。给出的是离线核对步骤和建议编译档，并非生产求解器。Windows 可将 python3 改为相应解释器、补 .exe；文本重定向使用无 BOM 的原始 ASCII 或 UTF-8。未以 Windows 编译器核验。C++ 核心按合法根 P 重编号后使用 0 基，题面入口和展示的真实任务从 1 编号。

### 按新邻边的最少断边数：T1、T2、T3、T4

    g++ -std=c++23 -O2 oracles/verify_cut.cpp -o verify_cut
    ./verify_cut 6
    g++ -std=c++23 -O2 oracles/verify_batch.cpp -o verify_batch
    ./verify_batch tiny
    ./verify_batch medium
    ./verify_batch words
    g++ -std=c++23 -O1 oracles/profile_batch.cpp -o profile_batch
    ./profile_batch 0
    ./profile_batch 1
    ./profile_batch 2
    g++ -std=c++23 -O1 oracles/verify_quota.cpp -o verify_quota
    ./verify_quota gaps
    ./verify_quota windows
    g++ -std=c++23 -O1 oracles/verify_subspace.cpp -o verify_subspace
    ./verify_subspace tiny
    ./verify_subspace six
    ./verify_subspace medium
    ./verify_subspace deep

T4 余下的 binary、zero、capped、largeprime、lower 也都是单个模式参数。T1 与全排列穷举对照；T2 和 T4 用 T1 作精确参考。T3 的 280 张合成窗图中，组合下界仍有 393 个询问低于真实结构距离。T4 在 deep 的 1,351 个 T2 模糊询问中新闭合 1,118 个，主要改善上界；未验证 500 点 T4 实时表现。各批可能共享输入和同一底层算子，不能把这些记录当成相互独立的线上样本。

### S1 的整数比较器

    g++ -std=c++23 -O1 oracles/score_probe.cpp -o score_probe
    python3 -B oracles/verify_score.py emit >score.amt
    ./score_probe <score.amt >score.sign
    python3 -B oracles/verify_score.py check <score.sign

1,705 组组合分量有 466 组进入多字整数，最深 115；与 Python 有理 exp 包络同号。这不是 1,705 对实际相邻路线。只对合法整条路径的 0<C≤B 运行，硬上限 2,048 次细化未判出时须报未知。

### W4 覆盖及原分

    g++ -std=c++23 -O1 oracles/verify_quotient.cpp -o verify_quotient
    ./verify_quotient tiny
    ./verify_quotient medium
    ./verify_quotient eight
    ./verify_quotient nine
    ./verify_quotient words
    g++ -std=c++23 -O1 oracles/verify_coverage.cpp -o verify_coverage
    ./verify_coverage
    g++ -std=c++23 -O1 oracles/profile_quotient.cpp -o profile_quotient
    ./profile_quotient zip12 >zip12.log
    ./profile_quotient spray >spray.log

最后一条因每层 2,000,000 节点上限，**预期退出码 3**，不是完整四层运行。其余小图核对器预期 PASS。tiny、medium、eight、nine 合计 116 图、1,828,368 个排列、456 个完整距离层，words 是另 6 张跨位字、只开放六任务的样本。核对器比较全排列和四档剪枝，但 C++ 与枚举裁判共用 S1 分数比较器；S1 的有理 exp 对照和喷洒图独立 Python 负责另一条算术检查。verify_coverage 单独重建全部无剪切点组，核对 139,328 个部分秩及节点截断覆盖。

**用自己的输入。** 不限节点可能极慢，先给上限和小 k。下列命令没有强制首尾固定。

    g++ -std=c++23 -O1 oracles/quotient_driver.cpp -o quotient_driver
    ./quotient_driver instance.in root.out 4 2000000 1 0 0 >probe.log
    python3 -B oracles/raw_report.py probe.log 0.08 instance.in root.out

最后四个数为每层节点帽、增强门、逐叶重算审计、固定首尾。最后一项置 1 后只能用于该子域。原分阈值是数学单图分而非对数增量，切换实例务必重算。候选见证只能证明可达；严格上界低于目标才排除，节点帽、算术保护或宽松弛都可能留下未知。

## 4. W4 所用的两个基础引理

完整 E1、W2 另在云端 21_exact_radius.md、31_pivot.md。这里补足 W4 所需部分，无需依赖两份长稿的几何优化主张。

**断点双射和费用展开。** 真实 d 个断点 z₁<…<z_d 与 0,n 把 P 切成 d+1 个非空连续块。未断的有向边使整个块在 X 内连续且保序；反之重排这些块并禁止原相邻两块又按原方向紧接，便恰断 d 条。块序和切点均可从 X 唯一恢复。令 V_s 为 P 前 s 项的 (ΣO,Σp)。每个原序在前而新序在后的块对 B,C 恰贡献降费 det(V_B,V_C)，其中 V_B 是块端点前缀差。展开后所有项都是两个切点前缀的行列式；固定除 z_t=s 之外的切点，降费必为常数加 V_s 的线性函数。相邻项只需删除原断边、加实际块间边；虚首尾既不计价也不计 d。

**最后一维合法域。** 若物理相邻两块 L,R 在 X 中仍是 L 在前、R 在后，将其分界 s 右移，L 扩张、R 缩短，二者各自相对 P 的位移恒定；夹在中间的固定块随 s 整体平移，外侧固定块不动。于是 L 的窗和逆序 DAG 限制只会越来越紧，R 的只会越来越松；夹块的允许平移量为闭区间。相交后 s 的合法值组成一个区间。若没有任何这种同向相邻块，则所有块完全倒序，每个切点必须且只需是没有 DAG 弧跨过的空隙。固定第二个右界 b，前两物理块 (0,s]、(s,b] 在终局位移分别为 n−s、n−b−s；枚举 s 预存同时合窗且无跨弧的值，允许中间有洞。其余块是否合窗另查。与 W4 部分全倒置组剪枝相交，即得到精确末维结构域。

## 5. 没放进增量包的东西

云端另保留原始猜想、E1、W1–3 的独立核对与中间画像、线性与行列式展开、其他结构推导及 T5/T6 草稿；有的材料只打包过旧精选中的一部分。未上传编译产物、自动生成的数值压力输入、运行缓存、旧历史求解器或未经许可的外部资料。T5/T6 草稿截至本快照**未编译、未运行**，T14–21、J11–16、L1–5 等新结果只按纸面证据阅读。
