# H42 白纸样例：PASS、重复与 RSS 的证据口径

这里只复核 12 月 17 日自有存档。未运行求解器、编译或样例生成脚本，不计入本轮 CPU。

- H42 原报告的 AB310–316 是 **22 次定向检查、22 个不同输入 SHA-256**（14 个 n=500），原日志均 PASS。AB310–334 的本地原日志是 76 次、76 个不同输入；加续稿 A335 是 79 次、77 个不同输入。两处同输入都在 AB327 对 A335，属不同源码/ELF，不是同一程序复跑。源码包含反向坐标变换，不能由对照估计同 ELF 波动。存档仅证明这些观测，不能把 PASS 总数当作单一版本的独立重复。
- 两处同输入 A335−AB327：eighteen-rings 原分 −0.079674624237740、CPU −42.453 ms；north-quay 原分 +0.021116530901033、CPU +7.101 ms。四份原词的窗、DAG、真费与真分已独立核对，方向一正一负。没有同时保存的执行时 ELF 摘要或同源 A/A；不推断普遍收益。
- 串行 wrapper 的 CPU 是两次 `RUSAGE_CHILDREN` 用户态、系统态累积量的差；`peak_children_KiB` 直接读取该进程已等待子程序的累计 `ru_maxrss` 上界，不是每行一次独立峰值。该调用只增加一个子程序时，严格上升可识别新峰；持平只给出本行的上界。实际三处持平：AB310 第二例、AB322 和 AB325 末例。日志仍支持已测进程的峰值低于断言阈值；原 wrapper 是 8 秒超时，5 秒 CPU 和 256 MiB RSS 为事后断言，并非复现官方判定的硬上限。

原证据（文件 SHA-256）：
- `A-blank/STAGE-H42.md`：`6767a130cd5737538cadb0f1bb35fb05a499d90ac3dfae665df525697ab3ff52`；H42-after 的 `A-blank.tar.gz`：`f1fad287fab2a6ee12665d4f6ef5798072ed85e1dc759367ce5220ae75ac6356`，早期 wrapper 与日志实字节同清单及工作副本。
- `A-blank/AB327-smoke.txt`：`8e0d5d04ee8d3a549889620255096ba1452fa8e6f4c88a7b5136ac620dbca0ec`；`A335-smoke.txt`：`4c2bde9f44af0123a02f5f2d2b773e349882ef50315201ebe9d9a71ab7823d0a`。
- 两个原输入分别为 `e829cf5ea876d32b7cac9113499824a6539bf1037bd07c06b7cd1f70ab5ca5ee`、`be71e3c8bb715f0c95852c32f7dfba990ba84e81feedccac19cb1747bd05b70b`。
