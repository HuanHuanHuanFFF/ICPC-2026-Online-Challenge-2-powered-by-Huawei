# [ICPC 2026 Online Challenge 2 powered by Huawei](https://codeforces.com/contest/2291)

[题面和计分规则](https://codeforces.com/contest/2291/problem/A) · [当前研究账本](research/CF2291A_STATE.md) · [版本索引](research/CF2291A_VERSIONS.md) · [正式提交](research/CF2291A_RESULTS.md)

## 从这里继续

截至 2026-12-15 第 16 轮结束，初测峰值为 [V131](research/solvers/CF2291A-EvoX-Counterfactual-AstraE-V131.cpp) 的 910.620。该轮最后一次正分提交是 [V131.2](research/solvers/CF2291A-Fusion-Deadline-Codex-V131.2.cpp)，得分 909.841。下一轮开始前核对线上状态。

| 用途 | 入口 |
| --- | --- |
| 看结论与瓶颈 | [完整复盘](research/experiments/r16/FINAL.md) · [历轮复盘](research/CF2291A_DEEP_REVIEW.md) · [本地打开交互图](research/experiments/r16/dashboard.html) |
| 选算法和父代 | [算法家族](research/experiments/r16/CATALOG.md) · [谱系](research/experiments/r16/lineage.csv) · [源码库](research/solvers/) |
| 查线上证据 | [总分](research/experiments/r16/online.csv) · [逐点](research/experiments/r16/points.csv) · [前排轨迹及迁移复核](research/review/) |
| 查框架与资源 | [各轮实验](research/experiments/) · [Pro 讨论](research/experiments/r16/pro.md) · [调用记录](research/experiments/r16/requests.csv) · [历史要求](docs/history.md) |

## 本地验证

从仓库根目录运行。Python 3.11 以上。以下命令只读，不发起提交。

~~~powershell
python -B research/experiments/cf_versions.py
python -B research/experiments/test_cf_versions.py
python -B research/experiments/cf_versions.py V131 V131.2
~~~

新版本保存到 research/solvers，沿用题号、框架、场景、作者、版本号的命名。登记回执后运行 python -B research/experiments/cf_versions.py --write 更新索引。历史版本以原始字节和 SHA-256 为准。

每轮新建 research/experiments/轮次 子目录。通用工具放在 tools，历史提交脚本只供审计。运行产物、独立工作区和 AI 交流包留在本机 build/cf2291 下，Git 不跟踪。历史控制器依赖当轮机器环境、时限和本机状态，不可直接重启。
