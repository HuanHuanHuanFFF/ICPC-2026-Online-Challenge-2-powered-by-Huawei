# CF2291A objective 研究的局部恢复包

00:01Z 云盘断开使原工作树不可访问。这里从本轮保留的工具正文、已打印结果与数学构造复原，不是原工作树，不是官方榜单成绩。没有重建 checkout、实交、push 或重跑等时实验。先看 [证据账](EVIDENCE-LEDGER.md) 区分遗失原卷与本包新回放。

- [核心数学](THEORY.md)：虚拟邻边真账、二次下降密度、四端口保底费、真实前缀流。
- [前一轮两链与目标](CURVATURE-RECOVERY.md)：有证的最大曲率损失、三支持词 n500、真正联合费转折识别。
- recovered_invoice.py、recovered_assignment.py：独立原生整数/评分/端口/微型指派检查。未恢复两面板的全文原账。
- PortTables.inc：确切复原的原 C++ 数表片段，旧 SHA256 051a1ad57a05ca1b68288dcc3aa08ee982cecbfa336bce4b5724379b2d9f6754，不是整稿。宿主导出位图必须是同一真实 DAG/窗证明，贷方预付同一 C_F。
- 三个恢复生成脚本与原生输入：四点价错误排序、五点全枢轴有理反例、500点 zipper 及联合转折律。复建的输入 ID/哈希独立记。
- 两份 Lean：重置前已验证的原正文，父线程在新环境再次独立跑通。两次公理输出范围相同，见 arc-invoice-lean-recheck.txt 和 native-pivot-lean-recheck.txt。

短无时基准复核（Python 3，两个指派/LP 检查另需 NumPy 与 SciPy；使用单线程可复现）：

    export OPENBLAS_NUM_THREADS=1 OMP_NUM_THREADS=1 PYTHONDONTWRITEBYTECODE=1
    python3 -B recovered_invoice.py
    python3 -B recovered_assignment.py
    python3 -B recover_fractional_pivot.py
    python3 -B recover_zipper.py
    python3 -B recover_turn_count.py
    python3 -B recovered_turn_recognizer.py
    sha256sum -c MANIFEST.sha256

所有这些命令只检数学和功能，不访问比赛网络；缺少普通逐例原卷时不建议从聚合倒灌「复现」成绩。若未来找回原始档案，应独立比较 SHA、真分和证书行列，勿用本包的构造输入去替代普通图。

复原 C++ 表格片段的额外独立功能测试（不计时）：

    mkdir -p .smoke
    g++ -std=gnu++23 -O2 check_recovered_tables.cpp -o .smoke/check_recovered_tables
    .smoke/check_recovered_tables < native-port-misorder.recreated.in
    .smoke/check_recovered_tables < native-full-pivot-fraction.recreated.in
    gzip -dc native-zipper500.recreated.in.gz | .smoke/check_recovered_tables
    gzip -dc native-turn50.recreated.in.gz | .smoke/check_recovered_tables

两小两大复建原图共 251,026 个非哨兵结构支持弧，原精确散列的 C++ 快表与新写的逐第三人算账逐一相等；见 tables-smoke.recovery.txt。此 251,026 不是旧盘 5,507,653 的原卷替代。
