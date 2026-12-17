# [ICPC 2026 Online Challenge 2 powered by Huawei](https://codeforces.com/contest/2291)

[题面和计分规则](https://codeforces.com/contest/2291/problem/A) · [当前研究账本](research/CF2291A_STATE.md) · [版本索引](research/CF2291A_VERSIONS.md) · [正式提交](research/CF2291A_RESULTS.md)

## 从这里继续

2026-12-17 本机 10 小时离线研究见[最终复盘](research/experiments/offline10h/H10.md)、[给 dot 的候选和实测](research/experiments/offline10h/TO_DOT.md)、[52.573 秒突破的四种组合](research/experiments/offline10h/wait52.html)与[复现入口](research/experiments/offline10h/REPRODUCE.md)。私有研究分支为 `local/cf2291a-offline-research`。

2026-12-16 的本地研究、云端快照和未实交候选见[离线研究状态](research/experiments/offline5h/STATUS.md)。下文保留 R17 截面的线上记录。

截至 2026-12-15 第 17 轮结束，初测峰值为 [V166](research/solvers/CF2291A-KDA-FlameRepairValue-AstraC-V166.cpp) [实交 402246421](https://codeforces.com/contest/2291/submission/402246421)，**910.740**。最后正分为 [V166.3](research/solvers/CF2291A-Fusion-FanIn-Codex-V166.3.cpp) [实交 402281833](https://codeforces.com/contest/2291/submission/402281833)，**910.608**。终测尚无结果。下一轮提交前重新核对线上状态。

| 用途 | 入口 |
| --- | --- |
| 看结论与瓶颈 | [R17 复盘](research/experiments/r17/FINAL.md) · [交互看板](research/experiments/r17/dashboard.html) · [R16 复盘](research/experiments/r16/FINAL.md) · [历轮记录](research/CF2291A_DEEP_REVIEW.md) |
| 选算法和父代 | [R17 家族](research/experiments/r17/families.csv) · [谱系](research/experiments/r17/lineage.csv) · [历史目录](research/experiments/r16/CATALOG.md) · [源码库](research/solvers/) |
| 查线上证据 | [总分](research/experiments/r17/online.csv) · [逐点](research/experiments/r17/points.csv) · [单点纪录](research/experiments/r17/coverage.csv) · [前排记录分析](research/experiments/r17/README.md) |
| 查过程与资源 | [框架记录](research/experiments/r17/README.md) · [Pro 研究](research/experiments/r17/pro.md) · [计时](research/experiments/r17/allocation.csv) · [历史要求](docs/history.md) |

## 本地验证

从仓库根目录运行。Python 3.11 以上。以下命令只读，不发起提交。

~~~powershell
python -B research/experiments/cf_versions.py
python -B research/experiments/test_cf_versions.py
python -B research/experiments/cf_versions.py V166 V166.3
~~~

新版本保存到 research/solvers，沿用题号、框架、场景、作者、版本号的命名。登记回执后运行 python -B research/experiments/cf_versions.py --write 更新索引。历史版本以原始字节和 SHA-256 为准。

每轮新建 research/experiments/轮次 子目录。通用工具放在 tools，历史提交脚本只供审计。运行产物、独立工作区和 AI 交流包留在本机 build/cf2291 下，Git 不跟踪。历史控制器依赖当轮机器环境、时限和本机状态，不可直接重启。
