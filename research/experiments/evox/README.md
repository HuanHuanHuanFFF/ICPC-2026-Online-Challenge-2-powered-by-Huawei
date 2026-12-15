# CF2291A 的 EvoX 实验

## 官方控制器与 Codex SDK

12 月 15 日增加 `--max-source-chars`，默认 60000。数值同时进入原生控制器的 `max_solution_length`、题目要求和本次 `run.json`。超长回复由上游重试，保留失败记录。E1 用 `--profile full --cf-feedback --iterations 5 --switch 10 --max-source-chars 14000` 进行独立短代码实验。字符数与 UTF-8 字节数分别检查，程序不靠压缩排版过关。来源与真实回执见[版本索引](../../CF2291A_VERSIONS.md)。

2026-12-14 新增 [native.py](native.py)。以 [SkyDiscover Optimize 的 EvoX](https://github.com/skydiscover-ai/skydiscover/blob/0d932b690670a7e544388ad362e9876c8bd256a0/skydiscover/optimize/search/evox/README.md) 为控制器，从空种群开始。首轮使用 [题意与计分规则](problem.txt)，不传历史源码。保留上游选父代、自动生成变异指导、三类摘要、停滞检测、策略验证、迁移和复评。每次返回整份 C++23 源码。通过 `init_client` 接入 [Codex SDK](https://github.com/openai/codex/blob/main/sdk/python/docs/getting-started.md)，主搜索、元搜索和指导请求共用后端。

### 环境和检查

在仓库根目录使用 PowerShell。先按下文的复现环境准备固定版本的上游、g++ 和官方 `build/cf2291/score.exe`。若重新执行上游的 `uv sync`，之后也要重新安装 SDK。

```powershell
$py = 'build/cf2291/sky14/upstream/.venv/Scripts/python.exe'
$ev = 'research/experiments/evox'
uv pip install --python $py -r "$ev/requirements-sdk.txt"
& $py -X utf8 -B -m unittest discover -s $ev -p test_native.py -v
& $py -X utf8 -B "$ev/native.py" --probe
```

离线测试用固定回复验证实际控制器、编译和评分。最后的 `--probe` 单独向模型发一次短请求，消耗 Codex 额度，不启动进化。默认模型为 `gpt-6.3-astra`，推理档为 `xhigh`。可用 `--model` 和 `--effort` 指定，要求 SDK 识别 ChatGPT 登录，不自动切换到其他模型或 API 密钥。SDK 绑定自己配套的 CLI，版本可能和 PATH 中的 CLI 不同。

### Persistent 与跨代上下文

可以用下列命令仅测试 [GPT-6.3 Astra Persistent](https://learn.chatgpt.com/docs/whats-new/gpt-63-astra) 的模型连接。

```powershell
& $py -X utf8 -B "$ev/native.py" --probe --effort persistent --model-timeout 120
```

正式实验也接受 `--effort persistent`。它改变单次请求的推理方式，保持每次请求新建临时线程。EvoX 在同一次运行中保存候选、成绩和采样策略，决定向新线程提供哪些父代和参考程序。当前所有模型请求共用所选档位，包括变异指导、摘要和策略生成。Persistent 可能显著增加用量。默认仍为 `xhigh`。

`--model-timeout` 是每次 SDK 请求的本地超时秒数，默认 900。它不改变代数、C++ 程序的评测时限或模型工具权限。运行时模型不能自行编译测试，评分反馈在下一次请求由 EvoX 提供。

### 启动一次独立实验

**执行边界**　`--run` 会消耗订阅额度，并在本机编译、运行生成的 C++，由上游加载生成的 Python 采样策略。只在适合执行生成代码的隔离环境中运行。[SDK 适配器](codex_backend.py)每次使用新的临时只读会话和空目录，关闭记忆、插件、浏览及命令工具等。该设置仅约束模型端，无法隔离评测进程或上游加载的 Python。需要逐份人工审阅时使用下方文件接力。两个入口均不会提交 Codeforces。

```powershell
# 全时限单目标对照。默认 100 代，开发集为本地 bench0-*.in
& $py -X utf8 -B -u "$ev/native.py" --run --profile full

# 指定输入，独立跑一次双目标实验
& $py -X utf8 -B -u "$ev/native.py" --run --profile pareto --iterations 100 --repeat 2 build/cf2291/bench0-wide.in build/cf2291/bench0-mix.in build/cf2291/bench0-tight.in
```

默认不覆盖改进阈值和切换窗口。固定上游按 `max(1, int(代数 × 0.1))` 计算停滞窗口，100 代为 10。需要做消融时可指定 `--switch`。代数不等于模型请求数，变异指导、摘要、策略生成和重试也消耗额度。真实运行先做一次连通性检查，两个模型池复用本次成功结果。SDK 调用失败后停止发送后续生成请求。

| `--profile` | 内部 SEARCH_MS | 单次外部时限 | 峰值工作集 | 选择指标 |
|---|---:|---:|---:|---|
| full | 4500 | 5 秒 | 256 MiB | 完整时限总分 |
| light | 4500 | 5 秒 | 8 MiB | 轻量条件下的总分 |
| fast | 2250 | 2.5 秒 | 48 MiB | 短时总分 |
| pareto | 4500 和 1800 | 5 秒和 2 秒 | 256 MiB | 同时最大化 full、short，以 full 选代表程序 |

[评分器](native_score.py)按每档预算分别编译，读取官方单点成绩，每张图先对重复运行求均值再相加，无须初始程序或配对基线。各图独立计分，违规、崩溃、超时和内存超标的点记零。编译失败和主时限全无效的程序记为无效。Windows 峰值工作集在运行后判定，不会强制限制进程分配内存。开发集、编译条件和预算相同才适合比较总分。帕累托前沿用于上游初始采样，后续演化的策略可以改变采样方式。

默认在 `build/cf2291/evox-native-*/run` 新建结果目录。可通过 `--output` 指定不存在的目录，`--problem` 可替换题目文件。查看 `task.txt`、`run.json`、`requests.jsonl`（生成调用的时间与 SDK 报告的令牌数，不含启动探测）、`scores.jsonl` 和 `eval*/report.json`。上游日志和检查点在 `sky/` 中。末次开发集复评与提名源码一致才写出 `nominee.cpp` 和 `result.json`。复评仍用开发集，正式选版还需核对各点失败数并另跑独立留出集。

## 使用已核验的 CF 初测总分

12 月 15 日新增可选参数 `--cf-feedback`，用于 `--run` 的 full、light 或 fast 单目标路线。继续对相同的开发图运行本地评分器，结果放在 `full` 或 `short`。通过编译和本地基本运行后，评估器将候选写入独立运行目录，等待主控核验的官方分数，`combined_score` 使用 CF 初测总分。程序本身不会登录、上传或提交。单份回执等候上限两小时，未收到时记录错误，不能用开发分代填。新建路线的提示词包括编译器与篇幅要求。篇幅目标是引导，硬限制仍按实际字节数等检查。

1. 读取 `awaiting.json` 的任务号和 SHA-256，核对同一目录下 `evalNNNN/candidate.cpp` 的文件内容，检查合法性与资源边界。独立原件与外部修订分开计。
2. 已授权的主控用本人账号在 Edge 专用分组核对提交频率、文件和编译器，取得官方编号并等到终判。把详情页显示源码哈希及逐点回执记入 [receipts.txt](../evo15/receipts.txt)，在 [online15.py](../evo15/online15.py) 复核通过后再反馈。
3. 执行 `release15.py 运行目录 提交号`。它检查来源、待判源码和已核实的实交记录，用原子重命名放入对应的 `receipts/源码哈希.json`。用 `official.jsonl` 检查实际送回控制器的分数。控制器最后在本地复跑同一哈希时复用官方判定，避免重复实交。

首批对照保存在 [evo15](../evo15/README.md)。运行时先在独立副本上接入，仓库入口以可选开关保留相同逻辑。普通开发模式和双目标模式沿用原评分。

## 12 月 14 日凌晨的整程序文件接力

两路新研究均使用 [whole.py](whole.py)，[实测记录](../round14/README.md)独立保存。旧版模块入口仅用于历史复现。新入口要求每路单独目录，包含独立 seed.cpp、problem.txt 和列出的合成输入。运行时冻结本路种子，前后拼接均为空。启动后核对每个新生成请求并审阅回复，再交付同目录下的 .reviewed 文件。

```powershell
$py = 'build/cf2291/sky14/upstream/.venv/Scripts/python.exe'
& $py -X utf8 -B -u research/experiments/evox/whole.py --smoke
& $py -X utf8 -B -u research/experiments/evox/whole.py build/cf2291/r14/B1 bench0-wide.in bench0-mix.in bench0-tight.in --iterations 5 --switch 2 --threshold .24
```

阈值以本批配对总分差为单位。B1 设置 .24，B2 设置 .05，均属探索值。每个进程只跑一路。B1 的第五次模型请求是 Python 策略，第六次才是第五个程序。检查上游控制器日志与下次提示后才能确认切换。

## 历史模块实验

使用 [SkyDiscover Optimize](https://github.com/skydiscover-ai/skydiscover/tree/0d932b690670a7e544388ad362e9876c8bd256a0/skydiscover/optimize) 的 [EvoX 控制器](https://github.com/skydiscover-ai/skydiscover/blob/0d932b690670a7e544388ad362e9876c8bd256a0/skydiscover/optimize/search/evox/controller.py)。[论文图 3 与第 6.3 节](https://arxiv.org/pdf/2602.23413#page=13)有 10 道 AtCoder 启发式题的私测结果，也记录了从强初解出发时的局限。

适合用它决定每轮从哪些程序继续改、借鉴哪些失败分支、停滞后怎么重新选父代。保留 12-13 轮换中有效的做法，分开记录结构假设、配对实测和独立复评。上游 Optimize 通常调用模型 API。本目录用 `init_client` 把请求交给当前 Codex 会话，两个层次都走文件，不另开模型、不需要提供密钥。**启动脚本后需要有会话逐轮接手**。没有后台生成服务，也没有 Codeforces 提交操作。

## 复现环境

从仓库根目录运行。现有安装在被忽略的 `build/cf2291/sky14/upstream`。全新环境才需要以下准备，固定上游提交，使用 Python 3.12 和上游锁文件。另需 PATH 上的 `g++` 以及已编译的官方本地评分器 `build/cf2291/score.exe`。

```powershell
$up = 'build/cf2291/sky14/upstream'
git clone --filter=blob:none --sparse https://github.com/skydiscover-ai/skydiscover.git $up
git -C $up sparse-checkout set skydiscover
git -C $up checkout --detach 0d932b690670a7e544388ad362e9876c8bd256a0
uv sync --directory $up --frozen --python 3.12 --no-dev
```

### 自检和实际入口

```powershell
$py = 'build/cf2291/sky14/upstream/.venv/Scripts/python.exe'
& $py -X utf8 -B research/experiments/evox/smoke.py
```

[自检](smoke.py)用两节点输入和预写的回复。它运行上游两层搜索、编译 C++、调用评分器，并检查新策略对下一轮父代的选择、非法排列被拒后重试、最终复评和四段源码的无损拼接。自检中的分差没有竞赛意义。

以下是一次开发实验的示例，只有开始新研究时才需要启动。固定开发图，留出图单独保管。

```powershell
& $py -X utf8 -B -u research/experiments/evox/relay.py orbit build/cf2291/bench0-wide.in build/cf2291/bench0-mix.in build/cf2291/bench0-cluster.in --iterations 12 --switch 3 --repeat 2
```

[驱动](relay.py)基于 [V22](../../solvers/CF2291A-Direct-ProReview-Codex-V22.cpp)。整份源码规范化换行后为 139071 字符，超过上游示例中 60000 字符的候选上限。每次选择一段完整替换，允许在段内写新函数。建议在不同实验中分别从 `orbit` 和 `defect` 出发，前者便于快速验证，后者可以换整套多步搜索机制。

| 参数 | 可改范围 | 需要留意 |
|---|---|---|
| `orbit` | 从最好解反复出发的多步搜索 | 试探结束恢复边价，保持位置表与当前排列同步 |
| `defect` | 第一整段 defect 命名空间，含开口、分岔、轨迹和定价 | 保留外部调用的接口，后面的 warm 仍在固定部分 |
| `market` | 基于位置和指派残差的边价修正 | 只有部分实例和阶段调用，先确认开发集能触发 |
| `route` | optimizeRoute 及新增算法 | 已有预算内首解，遵守总时限，不动评测及输出 |

### 每轮如何交接

1. 首行输出新建的 `run-*` 目录。先在 `base.cpp` 上跑自身对照。每轮读取 `NNN.cpp.md` 中的父代与参考程序，再查调用处和已有配对日志。把一个明确的结构假设落实为完整模块，保留原排版和必要的中文注释。检查后在该目录把草稿重命名为 `NNN.cpp.reviewed`，只放源码。先写完再改名，避免读到半份文件。
2. 最优分连续若干轮未上升超过 0.01 时，控制器可能请求 `NNN.py.md`。此时交付完整的 Python 采样策略 `NNN.py.reviewed`。策略要兼容存量程序和指标，保留基线，依据收益与分支差异选择父代、参考程序。查看 `sky/logs` 中的 `Switched to search algorithm` 和下一轮父代，确认发生了迁移。只看到一个 Python 文件不能证明切换成功。
3. `share_llm` 让策略也走本地接力。变化标签使用上游默认模板，种群统计直接传原文，其余摘要回退到模板。上游可能为失败候选重试，迭代数与成功入库数有差异。每次等文件默认最多 1200 秒，可用 `--wait` 调整。放置 `STOP` 文件会在下一次等待回复时退出。已有检查点保留在 `sky/checkpoints`，本驱动尚未实现从中断位置自动恢复。
4. **仅交付已审阅的源码**。上游会在本进程导入 Python 策略，C++ 也会在本机执行。文件名只表示交接约定，没有沙箱或身份校验。不要把外部生成结果直接写成 `.reviewed`。

### 如何读成绩

用 [duel.py](../duel.py) 串行交替运行基线和试验程序，5 秒单次进程限制，内部搜索截止为 4.20 秒。每图先取配对差均值，再求和得到 `delta`。同源码对照在搜索中按 0 计，原始实测抖动保留。为使合法负差与失败分开，`combined_score = 100 × 图数 + delta`，只在同组内排序。编译失败、非法输出和超时不能晋级，基线失败需检查实验设置。

- `run.json` 记录参数与输入哈希，`duels.jsonl` 按顺序索引候选。`pairNNN/report/` 内保留完整源码、逐次输出、`pairs.csv`、`by_case.csv` 和 `summary.json`。请求号包含策略请求，与配对编号未必一致。
- `result.json` 和 `nominee.cpp` 记录搜索结果。上游的 `test_delta` 仍是同一开发集重跑。**晋级要另用未参与搜索的图做配对复评**，比较多种结构、预算压力和不同种子，检查费用、合法性、时限及峰值内存。小规模对拍可参考 [pro13](../pro13/README.md)，改到的模块要确认覆盖。保留单类大幅获益的候选，另查是否可由输入结构识别适用范围。
- 要比较 EvoX 与固定策略，保持同样的基线、开发图和生成预算，把对照组的 `--switch` 设为迭代数即可保留初始采样策略。比较独立留出总差和单位时间有效创新数，避免按同一开发集的最高分选框架。

## 12-14 接入记录

真实接力用 `bench0-wide.in`（500 点），当前会话改了一处 `orbit` 的选根逻辑。收尾时比较原弧两端现在的接缝，优先从机会成本较高的一端继续。完整候选 SHA-256 为 `027aca7b773f1e534f9222ecc7490136c88ea2e0c4ab9e1b8d12c505825a42d3`。

| 同一开发图，每组两对 | 配对差均值 |
|---|---:|
| V22 对自身，原始计时波动 | +0.030270 |
| 候选对 V22 | +0.011944 |
| 同候选重新编译复评 | +0.003515 |

原始对照在 `build/cf2291/sky14/run-w7pksj1s/pair000` 至 `pair002`。每组约 43～46 秒，含两次编译和四次求解。只验证接入，不计为新版本或有效提分。该单轮没有触发策略切换，切换由两节点自检单独验证。

加上样例 1 后用同一份冻结候选复查多图汇总，见 `build/cf2291/sky14/run-nw6vyudj`。样例分差始终为零。500 点图换次序后初评 +0.005561，复评 −0.033684，出现反转。两次实验都用了相同的开发图，没有独立留出增益证据。两节点切换及非法输出重试记录在 `build/cf2291/sky14/run-1s86l22w`。
