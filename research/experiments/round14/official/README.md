# 官方 Flame Chase 切换记录

12 月 14 日收到用户指令后，在已有独立 Codex 会话写完交接、停止试验后切换。之前的 A1、A2 是按交接规则运行的 Codex 研究，不计作官方启动。此后的两路均使用 [KDA 的 Agent Flow](https://github.com/NVlabs/kda/blob/main/docs/agent-flow.md) 指向的 Humanize 流程。EvoX 继续使用原有控制器。

## 安装与实际入口

WSL KDA-HMZ 中安装了 [Humanize CLI](https://github.com/humanfia/humanize/blob/v0.3.0/protocol/cli.md) 0.3.0。核对本机 KDA acdd793、Humanize 2f15d05 和已安装的 [flame_chase v0.1.0](https://github.com/humanfia/flame-chase-flow/tree/v0.1.0) 420e349。安装入口 __init__.py 与本机上游副本消除行尾差异后相同，LF SHA-256 为 527d9ca01d576a870b68da48debcec1a58eea2b815d84c1b6784fff2334537b9。

在两个独立的工作目录中分别执行下列命令，标准输出和诊断各自重定向。角色独立上下文和下一轮派发均由 hmz 控制。一次调用中两位追逐者交替多轮，每轮只做一项 KDA 实验。

```bash
hmz exec -f flame_chase \
  -a first_chaser=codex/gpt-6.3-astra:xhigh \
  -a second_chaser=codex/gpt-6.3-astra:xhigh \
  -p budget.output_tokens=24000 -p budget.graceful=false \
  -p first_chaser_output_tokens=13000 -p second_chaser_output_tokens=13000 \
  --backup none --json \
  "Read TASK.md in this workspace and perform exactly one KDA iteration. Stay offline, write evidence, no git changes or external submissions."
```

A1 原始日志在本机 build/cf2291/r14/official/evidence/a1r4.ndjson，A2 为同目录 a2r1.ndjson。首轮材料分别为 [A1](A1-task.md) 与 [A2](A2-task.md)。各目录含种子、公开题面摘要、[试验入口](trial.py)、官方评分器、样例及四张合成图。初轮均执行 `python trial.py seed.cpp sample1 sample2 bench1-mix`。

## 版本与失败记录

- WSL 原有 CLI 0.172.0 的模型列表缺少 Astra 6.3。a1r1 在临时启动目录消失后走到该版本，返回 modelNotFound。a1r2、a1r3 在把审计输出写到工作目录以外时被拒，均无完成的模型轮次。保持目录权限，改在工作目录内写审计文件。没有改模型、降档或让其他服务兜底。
- 成功调用使用已登录 ChatGPT 的桌面 Codex CLI 0.177.4。模型目录列出 xhigh 和 max。hmz 从进程 PATH 调用 [cwd_only.py](cwd_only.py) 的同内容可执行文件 codex。CF_DESKTOP_CLI 指向已安装的桌面可执行文件，CF_EFFORT 取 xhigh。启动前对 command -v 和版本做强校验。Linux 风格的 cwd 会被 Windows 版解析为多余的盘符子目录，因此只转换同一目录的路径并记录必要字段，模型请求和回复都经过原版 app-server。未改全局 PATH、登录或任何官方包。
- [实际后端](backend.csv)分别列出 thread/start 回复及 turn/start 的请求和接受结果。回复不回显 effort，故核对请求值和接受状态。[官方轮换事件](runs.csv)来自 hmz --json，仅保留代号、模型、时间、工具次数与结果中实际报告的输出 token 数。未返回 result 的轮次没有完整用量，不能据 0 推断未消耗。各启动的代号可能重用，以 lane、launch 和时间区分。
- [实测流水](trials.csv)按目录原 evidence.jsonl 行号记录，时间和得分均为本机数据。首轮 A1 的 V37 在 mix 得 42.4159098398，A2 的 V27 得 42.0103308131。各有两例官方样例通过。A1 的 Leoreia300 在 07:21:37 交给 ApoRia152，A2 的 ScreW 在 07:21:42 交给 Leoreia300。原始研究草案见 [A1](A1-draft.md)、[A2](A2-draft.md)，当前交接见 [A1](A1-handoff.md)、[A2](A2-handoff.md)。

## 第二批的 Max 档与恢复

首批两路 hmz 均因配置的总输出上限结束并返回 0。A1 第四轮在登记计划后中止，未完成新候选。A2 第三轮交接已写入，原后端退出后转接器一直等输入。确认其唯一子进程为僵尸后结束等待的转接器，hmz 自动恢复原会话，仍为 XHigh，随后报告输出预算已用完。结果字段为 0 的最后一轮为不完整快照。

第二批在 build/cf2291/r14/deep/official 下另开同名目录，保留旧交接。实际入口仍为上述 hmz exec，两角色参数均改成 `codex/gpt-6.3-astra:max`，总输出 42000，每轮 19000。A1 和 A2 启动日志分别是 deep1c 与 deep2。前两次 Max 尝试 deep1、deep1b 在发送 turn/start 前由本机检查拒绝，均未降档执行。实测 hmz 后台沿用早先的 PATH 与进程环境。把检查改为按目录核验，初批只允许 XHigh，deep 只允许 Max。保留了[后续转接器](guard.py)，另含在 app-server 退出时传递退出状态的处理。

- [后端](deep/backend.csv)前两项失败尝试只有 thread/start 回复，没有 turn/start 回复。A1 于 07:36:34、A2 于 07:39:06 获得 Max 的 turn/start 成功回执，并有[轮换和工具调用](deep/runs.csv)及[实际试验](deep/trials.csv)。
- [A1](deep/A1-task.md)研究多处违约后的连锁恢复，[A2](deep/A2-task.md)从全局切段和重新排序研究早期构造。两路均基于 V37.1。


## 第三批专项

第二批 A1、A2 均在输出预算用完后返回 0。第三批工作区为 build/cf2291/r14/deep/wave/official，仍使用上述入口，角色均指定 max，单次总输出 52000、单角色每轮 23500。保留[按目录检查的转接器](wave/guard.py)。[轮次](wave/runs.csv)、[实际请求与接受记录](wave/backend.csv)、[全部评分](wave/trials.csv)。A1 与 A2 按 V44 独立重测，分别研究全窗稀疏图和高约束图。A2 前两轮交接自报在读 TASK.md 时同时查过本机历史记忆索引，首轮还检查了上级指令文件是否存在。该批已经继承本轮合并源码，不计入白纸比较。

[A1 交接](wave/A1-handoff.md)中第一候选尝试一条未闭合长交换链，同起点后程三图累计 +0.005916，原搜索 +0.390833。第二候选改为两个交错的短交换环，后半段预先列出低价后继互换，内外各开一处恢复单路径。实际正式限时首测增量合计只有 +0.041590，未开新分支的三图也涨了 +0.033115。另做[同一起点后程对照](wave/paired53.jsonl)，三图均胜，合计 +0.067706，整份诊断是两条轨迹依次跑，不能作正式运行时间使用。[A2 交接](wave/A2-handoff.md)记录保留固定位置的多链重排和后续方向。

交接中用代码格式标出的相对路径按本机各批次工作目录读取。未将可执行程序、全部过程输出、会话内容、登录信息或机器目录写入版本库。


## 第四批差距诊断

第三批 A1、A2 均由 hmz 在输出预算到达时停止并返回 0。第四批另设 build/cf2291/r14/deep/jump/official，入口仍为 hmz exec -f flame_chase，两位角色均使用 max，配置总输出 61000、单轮 24000、备份关闭。启动标签 jump1、jump2。[轮次清单](jump/runs.csv)、[实际后端](jump/backend.csv)、[评分流水](jump/trials.csv)。

- [A1](jump/A1-task.md)用 V53 作为基准，研究继续走另一条近优路径、树内信用估计。[A2](jump/A2-task.md)用 V44.3 作为基准，研究多链图。两路已知历史。A1 和 A2 的部分轮次在读取隔离范围之前检索了本地历史记忆索引，交接注明不将结果用于实验，不能视作无历史材料的白纸路线。
- [A1 交接](jump/A1-handoff.md)和 [A2 交接](jump/A2-handoff.md)保存包括否决结果在内的记录。合成例出现的原始文件引用按各自工作目录解析。


第四批结束时两路均由输出预算停止，返回码均为 0。末轮未完成交接或同起点复评的提案不视为验证完毕。A2 第 2 轮的 57,096 字节完整程序逐字节作为 [V58](../../../solvers/CF2291A-KDA-FlameChase-AstraA2-V58.cpp) 实交。保留[定价统计](jump/pricing.csv)、[束端点统计](jump/search.csv)、[开发配对](jump/delta.csv)、[独立检查](jump/check.txt)和[环形反例](jump/cycle.txt)。两张专项图的可用上界分别由 47.4193、67.7888 收紧至 43.6106、42.1637。在双向投影中同时被多次认领的端口减少，不等于同幅的得分增加。

## 第五批

沿用上面的官方命令，工作目录 build/cf2291/r14/deep/last/official，启动标签 last1、last2。两角色均为 codex/gpt-6.3-astra:max，设总输出 36000 和 35500、每轮 21000，备份仍关闭。两路均基于 V54.1，第一条消息改成下面的内容。

> Local offline experiment only. Read only TASK.md before anything else and only this working directory thereafter. Do not read memory files or parent directories. Perform one KDA iteration, no git, no network or submissions.

[轮次](last/runs.csv) · [后端](last/backend.csv) · [实测](last/trials.csv) · [A1 任务](last/A1-task.md) · [A2 任务](last/A2-task.md)


第五批 A1 与 A2 最终均报告输出额度用完，返回码 0。A1 的第一个追逐者先生成两份版本再做同机会验证，第二位研究等长交换。A2 第一位的前缀搜索在同热身回放的 64% 位置领先 0.383，终局落后 0.283。两路已保存[交接一](last/A1-handoff.md)和[交接二](last/A2-handoff.md)。未能在预算中断前完成的复测、结论和日志不当作完整轮次。主控对 [V54.2](../../../solvers/CF2291A-KDA-FlameChase-AstraA1-V54.2.cpp) 和 [V54.3](../../../solvers/CF2291A-KDA-FlameChase-AstraA1-V54.3.cpp) 分别另做独立动作核验。
