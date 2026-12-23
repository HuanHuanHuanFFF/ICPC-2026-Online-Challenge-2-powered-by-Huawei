# 给定端点的复现

数学说明见[双支撑](../../knowledge/dual-support.md)、[接缝与低谷](../../knowledge/slot-barriers.md)、[嵌套对窗](../../knowledge/nested-barriers.md)、[三账插值](../../knowledge/interpolation.md)和[硬预算扩展](../../knowledge/nested-budget.md)。先读[预言](PREDICTIONS.md)、[交集预测](INTERSECTION.md)和[不同图族的检验口径](other-family/PLAN.md)。所有数学结果均限定明确的任务族、既给答卷或冻结观测，不比较求解器线上优劣。

下列命令从仓库根目录运行。Python 3.14，按行置换和部分独立复核用 NumPy 2.4.6。重写的是本目录生成的结果表，不改旧归档。结构与合成夹具无需外部附件。

```powershell
python -B evidence/interpolation/slots.py small
python -B evidence/interpolation/intersection.py
python -B evidence/interpolation/ternary.py
lean -j1 evidence/interpolation/Barrier.lean
python -B evidence/interpolation/other-family/records.py
python -B evidence/interpolation/other-family/calibration.py
```

Lean 4.33.1 的独立文件只依赖标准库，两个主定理均带公理回报。它没有加入先前的 4.19.0 Mathlib 工程。输入 `Instance(h).input()` 在 [ternary.py](ternary.py) 定义，实任务编号用 1 起，程序内部从 0 计。首次 h=2 复核推翻了只按子树长度数失边的旧猜想，见稿中四条弧的修正。

[早期日程的原端点](other-family/routes.json.gz)保留 24 张图各 13 份旧输出及对应输入、输出的原始字节 SHA。输入由当时自有生成器的[固定片段](other-family/family.py)逐字重建，未执行旧求解器。文件来源与两个日程标签版本的区别见[选择审计](selection/README.md)。

以下命令读 433 对与后续同图不同端点的 294 对。需要[原始自造记录](../given-routes/README.md)所说的私人附件，用环境变量 `CF2291A_PROBES` 指定，SHA-256 必须为 `7dd2ec4c835e5c070c5fb05f654ebcb18672a2f6509fdf2e5f5347698bd87f6b`。附件不在仓内。其余图、原始读数和补测记录依本仓归档恢复。验证面板时仅把不合格式的 S、R 对角置零，保留源数据。

```powershell
python -B evidence/interpolation/slots.py
python -B evidence/interpolation/valleys.py
python -B evidence/interpolation/certificates.py
python -B evidence/interpolation/joint.py
python -B evidence/interpolation/other-family/conditional.py
```

[独立整数账本](crosscheck/README.md)含 433 对逐角压缩表、各配对读数、完整的 H/P 阶段和原生对照。主程序 48 位 Decimal，按行置换对临界量重用 60 位精度。十位记录只用于分开报告。第一轮 k=0 时两个方向列误写原分数，现已修为布尔值并独立重跑，原 64 项保留在交叉核验目录。按行置换以最低位序号 0 表示每行的首样本，不是实际运行随机种子。

独立复核入口分别是[按行随机化](conditional-check/README.md)、[桥梁和整数价](bridge-review/README.md)、[一般树和投影](tree-check/README.md)、[硬预算](nested-budget/README.md)、[三账几何与有限随机样本](geometry-review/README.md)。每个子目录独立维护本地 SHA，父目录清单只覆盖直接文件和 other-family。
