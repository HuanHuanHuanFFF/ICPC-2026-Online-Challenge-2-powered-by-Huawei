# 固定排列与评分复核

[预注册](PREDICTIONS.md) · [数学结论和适用域](../../knowledge/score-audit.md) · [原始回执](audit.txt)

在仓库根目录用 Python 3.10 以上和支持 C++23 的 GCC 运行。此份回执使用 Python 3.14、MinGW GCC 13.1.0、单线程。请保持 Python 默认断言开启。

```powershell
python evidence/score-audit/audit.py
python evidence/score-audit/lift.py
Get-FileHash -LiteralPath build/score-audit/audit.txt,evidence/score-audit/audit.txt -Algorithm SHA256
Get-FileHash -LiteralPath build/score-audit/lift.txt,evidence/score-audit/lift.txt -Algorithm SHA256
```

[audit.py](audit.py) 对原始 [CaravanQuayGale.cpp](../../solvers/search-dynamics/caravan-quay/CaravanQuayGale.cpp) 核 SHA-256，生成仅改入口名并在包含原稿后清除宏的头文件。编译 [audit.cpp](audit.cpp)，不调用竞赛入口、搜索或实交。`-Wno-return-type` 仅处理入口改名后原 `main` 失去隐式返回值产生的告警。所有编译产物、生成数据和新回执都在 `build/score-audit`。脚本不覆盖这里的冻结回执。不同编译器和数学库的浮点末位、版本和报告 SHA 可能不同。

- 无参审计程序固定 `mt19937(2291)`，穷举 $n\le4$ 的结构输入并抽样 $n=5,6$。每图固定恒等排列可行，输入按该排列重编号。`tiny-stream.txt` 是逐例以换行分隔的完整原始输入。每例所有排列均以未经窗口传播的原始数据，按 token 逐步传播公式复核。`words` 计受试任务段数，`starts` 是返回起点数之和，`allowed` 只计结构通过。`orders` 只计固定排列全量对照，不重复计后续同一排列上的动作。
- `wide-*.in` 覆盖 32、64 的相邻分组尺寸和 500 个任务。`dense-500.in` 含 5,000 条不同边和强制的全链。`max-500.in` 同时取各数值极大值及精确成本预算。大样本由 Python 确定式产生，C++ 单独按原始文件读取并核对所有矩阵单元。固定切口和双交换抽样也使用 `mt19937(2291)`。
- [linear.in](linear.in)、[inversion.in](inversion.in)、[tie.in](tie.in) 是针对性构造。前者在审计中追加，线性目标用给定排列的有理数差直接计算。其余微型输入覆盖 [单任务](one.in)、[零质量](zero.in)、[风险](risk.in)、[预算](budget.in)、[不连续位置](hole.in)。Python 独立枚举每一份微型输入的所有排列，计算 75 位精度的分数，并用 $\exp(-x)$ 30、31 阶交错级数的有理数上下界验证十位就近舍入。`selected` 记录当前保留排列的第一个任务，`retained` 给出整个微型排列。人为制造的旧费用探针在回执里单列。
- 对照组是相同输入、相同排列、相同切口上的原始公式全量复算。没有搭建另一个求解器，未作同秒终分比较。`integer_and_feasibility_checks=PASS` 只报告受测整数和结构命题。`measured_double` 单列浮点反序、并列或次序一致的观测。

主回执 SHA-256 为 `a04ae8c0fa04ce5447ca7916a590c567dbc37a0461bcf69d6a86eb4f87f2d212`。源码、预注册和每份主数据的 SHA-256 均在 [audit.txt](audit.txt) 中。

[lift.py](lift.py) 是构造反例后的补充复算，单独读取 `linear.in`，检查 $n=3,\ldots,500$ 时三条指定顺序的费用与得分次序。`linear-500.in` 生成在临时目录，新增前缀的任务编号为 4 到 500，原三项编号不变。[补充回执](lift.txt) SHA-256 为 `441e318b849b5567808df4618f439be47589f727a3c640b3cc948128de614c1c`。
