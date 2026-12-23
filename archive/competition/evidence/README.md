# 实证与复现

按[数学主题](../knowledge/README.md)进入相应原始材料。给定排列的主入口是[冻结端点与真分](given-routes/README.md)、[路径和阈值实验](interpolation/README.md)、[峰集构造](peak-count/README.md)。旧 22 张自造图含非零矩阵对角，合法格式副本仅清零这些从不读取的项。旧运行计时仍属于原输入。

仓库根目录下运行 `python -B tools/verify-mathematics.py` 核主题清单、相对链接、结构化文件和回执源码的一致性，再按各主题复现命令重算。只验指纹不替代证明、独立判分或实际复跑。`python -B tools/verify-research.py` 另验原有源码索引和冻结反例。

- [协同重连的控制实验与结果](controlled-reconnection/landing-mechanisms/DECISION.md)：强基线、确切回执、正式正负例。
- [结构探索续接点](structural-discovery/PAUSE.md)：两层后继表示、约束补边、低分轨迹。尚无同预算整算法提分；对应原型及数据在同目录。
- 旧验证工具依赖同批产生的冻结原始数据。旧目录、路径及字节完整保留在迁移父提交，按 [主题入口](../knowledge/README.md) 定位精确复现路径；提取时整包取出，不打散逐个改名。
- 新机制的复现实验同目录存输入来源、预测、反例、真实评分、基线、种子和预算；继续实验产生新文件，不重写冻结的原始材料。

## 归档锚点

本次迁移的原布局（含 R 十四个提交、全部既存云端研究和旧工具）已固定在 [历史合并提交 13952a2](https://github.com/HuanHuanHuanFFF/ICPC-2026-Online-Challenge-2-powered-by-Huawei/tree/13952a25aa9d5c284e3cb578506b81bcdb2252ad)。旧判分工具的历史数据、M 的固定 H42 helpers、R 的固定证书仍从它们对应的不可变路径或 commit 取，不靠修改老路径的重定向猜测。H6 的独立可执行小包及反例在本目录中可直接解开；大体量原始轨迹另作冻结原档，常规研究无需下载。
