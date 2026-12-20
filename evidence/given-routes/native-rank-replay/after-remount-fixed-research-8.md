# 同一 C441 四轨的三个源码归因附核

此表接 after-remount-fixed-research-7.md。三包都放在 `evidence/validation/fixed-replay-portability/`。共同且唯一的数据依赖还是① `evidence/given-routes/native-rank-replay/base/fixed-native-replay.tar.gz.part00..07`，按序重组 SHA256 8ae96b7721b9ef9f7440e26a61382fb8d9cda6f6d95fc552c35f1597d3877ede。无新输入、无求解器运行、无外推线上分数。

|文件名|Git blob|字节|SHA256|证据的确切射程|
|---|---|---:|---|---|
|fixed-side-word-flow.tar.gz|d3c23a8f85911682d2456f92d39fd82f0151cb00|4684|03433f751378e7b18fc74ceeb998d155fd5fd51a122760ffa6ef80e867561513|274个旁账记录有273个词不在同一进程整个主账。唯一同词风险首1042/1054不是末尾把旁账拷回主账；仍共享父词和计时。|
|fixed-side-charge-footprint.tar.gz|8f311e71dcbd7d47fafd75544c9caa098cddf055|5768|afe7a87b6bec5ee71821fc7aec547e2f4e72d4e5978cd25b9eaeb73ee52e1dd8|3849次旁调用内无主游标抽数；每次取根到调用之间的ek属于主结算。两张时间表总微秒相等，但快照与资格检查在两者之前。|
|fixed-side-guard-slack.tar.gz|3501df6fadef53ac144fcfb77ff38c155c5ffe95|4449|52a3ba323181c8d2b91565bc4f50e55b66557af3eee07ec357d56135a7a975db|四轨全部进入均非75ms余额缩短；当既往次数达到82/227/158/210，后续计数门通过就足以保证动态支出门通过。不能据此判断其他门或改版后的轨迹。|

一个时间层级校验：两图首/复的第一笔不同内容都在 warm；从各自这笔已记差异到首次 fx_setup，四条原报告轴上仍相隔0.403620/0.408717/0.407775/0.405073秒。所以本次运行中首次分歧的内容不能由尚未执行的旁路取根/工作直接造成，后续的计时反馈不排除。此处只读已有的 warm 分歧证和 P_PHASE，不能说明真实初次接受分歧精确在任何一个打印微秒。

三个薄包合计14,901字节。校验脚本均静态展开同一原源并读取既有实机日志，不要把累计数不同的运行拼成新的同状态试验。
