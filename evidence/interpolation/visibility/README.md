# 同步步幅的证据

见[结论与证明](../../../knowledge/synchronous-moves.md)及[事先预测](PLAN.md)。在仓库根目录用 Python 3.11 或更高版本运行。

```powershell
python -B evidence/interpolation/visibility/star.py
python -B evidence/interpolation/visibility/belt.py
python -B evidence/interpolation/visibility/angles.py
python -B evidence/interpolation/visibility/radius.py
```

前两个脚本生成题面原生的星形和分层例，分别按原始输入逐字复核及分层计数，.in.gz 的解压指纹在同名 JSON 中。星形首次核算时误把 50000×10000 写成 50000×9999。原输入整账捕捉到每个负角固定差 50000，已修正后复验。预算舍入用整数完成。

后两个脚本需要 [自造记录](../../given-routes/README.md) 指定的归档，并利用主面板、H/P 和另 24 图对应的观测表。不重新运行任何参赛稿。angles.jsonl.gz 中每行记录一个固定端点对的高角编号、槽位开关映射与两端指纹。只翻转这里已经给定的位，所有角均在原分门槛与预算上精确复核。共同先后由分量结构保证。radius.tsv 逐对记录观测值，阈值图按各实际变化量逐层连通，以连通时所需的最小跳幅为准。parts 按十六进制列出高角同步类，最低位为最早遇到的分量。r、r_tasks、r_lost 分别按开关数、实际任务改位数、实邻接丢失数，不含哨兵。各列单独最小，若要声称可同时取得需联合检查。

[独立复核](../visibility-review/README.md)使用另一个端点读数和重放口径，并检查三指标是否由同一条单调路径取得。
