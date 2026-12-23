# 已封证据：原生非二元钱约束、两个各有合法原排程的词、可交Star处理与真暖长续搜

本卷只读归档。档案库根为 CF2291A-main，以下 D 是 evidence/global-models/fee-bridge-matching/density-flux，C=D/clock-flow，N=C/native-tariff，K=C/quota-tariff，S=K/side-implications，P=S/fee-order，H=P/skeleton-clearing。新一轮 open-date-words/ 不在本卷。限自造原规则开发数据；未探查隐例，未代交，无新增成绩。

- **不可用任意无条件箭头表达的三体真钱约束。** P/THEOREM.md、RESULTS.zh.md；P/minimal-certified-example.json（两份完整可付父母和一份超支第三词）；P/{panel,pair-truth,consensus-proof,two-proof}、S/{decontact,ordinary,geometry-opposites,observed24}逐图原账；P/proof_pack.py可重导两父最小例。227个全共识反例，49个最少两亲；其余未证不等于不存在。原native箭头/费用下界实现为K/quota[_consensus].cpp、S/sides.cpp、S/decontact.cpp、P/{orders,common_word,two_parent}.cpp。直接逐整数复算不是依赖日志摘要。
- **源侧生成和未成形前缀。** P/partial-prefix/{FERRERS.md,PROTOCOL.md,RESULTS.zh.md,summary.json}；source-catalog、ferrers-catalog、ordinary-/early-/mature-/positive-prefix 都是逐母图原记录，脚本summary.py重汇。92个小图＋真实500人独立压力源附着。134对未看目标的实际宽束以及10条刻意选择的阳性对均无释放席位。
- **原图两词证书。** H/{PROTOCOL.md,RESULTS.zh.md,summary.json}；single-proofs真的给每个词一份含它且可付的原500名左右排列，不是独立下界。contact-context给509条三种完整原稿对照，其中503条保持原词真实绝对时刻。pair-market给四类转换计数和预定hash抽样；material-proofs为296个双禁、1,024个哈希方向等保存两种相对序的按名物理见证及对照下界。再H/bundle-ordinary及bundle-material保存4,608/768个未完成词束的实际提名及完整排程比较，332个可付端点两法全同，不能宣称增益。summary.py可重新计算全部计数。
- **Star源码和真进程状态分叉。** N/RELEASE.zh.md，bench已收的完整稿N/{StarInvoice.cpp,StarEcho.cpp,StarPaid.cpp,OriginalLess30ms.cpp}，N/build_release.sh可逐字节重建四稿。无新版本！StarInvoice.audit.cpp 的SHA 0008d59a…是超长审计旧稿，不是另一项待交。N/CLONE-PROTOCOL.md、N/full-state-3m（24图）、N/full-state-fresh-15m（12图）、N/actual-guide-committed（24图）：共享原进程暖状态N/P/O/D、真实票、原分/成本/W初始化、同步、第一物理动作、终局结果。原盲稿3M和新图15M的8臂全控原数在C/sponsor-{3m,fresh-15m}。各自同名summary与脚本都在。本卷排除被V0诊断错误替代的实际同步旧账；源/二进制签名已经留在对应回执。N/P同票同末序；新12图真暖15M D−P=−.002502而D−等量W=+.001423，不支持稳定增分。原生实际暖边界依赖机器时钟，跨机器重跑不保证相同根；同一次fork四臂状态相同。源表可复算并不令诊断变成正式5秒证据。

**复核命令（从本卷目录启动，不写其他团队文件）：**

~~~
(cd ../../../.. && sha256sum -c evidence/global-models/fee-bridge-matching/verified-release-1219/STABLE-FILES.sha256)
python -B recover_inputs.py /tmp/fee-certificate-inputs
CF_BLIND_DIR=/tmp/fee-certificate-inputs/blind python -B verify_witnesses.py /tmp/fee-certificate-inputs/old /tmp/fee-certificate-inputs/fresh
sh build_diagnostics.sh /tmp/star-fork-rebuild
sh ../density-flux/clock-flow/native-tariff/build_release.sh
~~~

recover_inputs.py只访问12个旧开发与12个新开发已公示的生成种子，每一图SHA都得与原存档相同；不得打开holdout。上面24图已经全部在新的临时目录逐个重新生成核过。检查器对每个不同完整真词同时计算原逐项费用与独立全对公式；verify_witnesses.py从原输入核对每一条三体禁序见证、三份日历同日前后证书、二词左右共现及原热根子稿。它不从“完整见证超支”推导“所有安排超支”；全域必要下界推导分别在P/THEOREM.md、K/CONSENSUS.md及H/PROTOCOL.md。上次验收输出分存 all-witness-recheck.json、rebuild-four-source.txt、rebuild-true-fork.txt。对于 H/summary.py 用 shell 打印，和封存的summary.json直接 cmp；同理P/partial-prefix/summary.py。所有复检均为离线，不启动正式5秒，不占评测管线。
