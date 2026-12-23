# 重挂后本席薄包与固定单样本账（远端无ref blob清单）

本表只列本席新近成果；①至⑯其余既有依赖以19:30主库及 replay-map.md 为准。字节完整性比较是 SHA256；Git列是带 blob 头的对象名。压缩包内固定的tar mtime仅为了可复现，不是原观测、登记或算力时刻。数据源均是自己的旧输入/公开题规/已存词，没有线上分归因。

|档案|建议私库相对路径|Git blob|字节|SHA256|执行依赖与层级|
|---|---|---|---:|---|---|
|⑰+⑱短恢复|evidence/validation/folio-cutoff/clock-17-18-revalidated.tar.gz|b289be2ddde69aa1b709c13aa9158b52d533758f|17941|2209dcc2980c52b2578f84cde04816d5820a90dd7ca1a4260f48ac265ea24fb9|内含旧5卡及原5次裁剪切片；复原整张统计另用⑲。非原字节|
|⑲短恢复|evidence/validation/folio-cutoff/active-23-revalidated.tar.gz|ba2deca84d0233abdba86fa7e7d5f15229858218|71071|3a3c70decad9f48e1a3f9c8daae81e65cbfb0e985c094aa2e341ae2a1ec231c3|自含6既有输入的原种+原日志+元数据排序器；不运行求解器。非原字节|
|⑳|evidence/given-routes/native-rank-replay/native-block-distance-13.tar.gz|35d4e1be31a64126ff8591070b894deacd17f6df|8741|3fa39f93ab98ee22a9bccb5acfbb2c0ec3a6130c66d8a29beddbea84d9db5ad5|原封字节，①；13个真父子与一步集的区别|
|㉑|evidence/given-routes/native-rank-replay/named-target-arc-rank-3.tar.gz|667ad230cb59214869c1140151abb08b362be6b4|8968|efa72dc1a8856f6d8a8429fce49f1289232ec8ed345be034cf42ffc7aadc6f55|原封字节，①；⑳仅概念依赖|
|㉒|evidence/given-routes/native-rank-replay/prior-arc-register-13.tar.gz|6b45c129a8374fc03179ffb5388c0b8cccc3736a|12824|5d2f205ba317b54dbeedffefe1a040ee0a71b85aaedf7ff16ed7af0a9ff3718a|原封字节，①；⑳/㉑仅概念依赖|
|㉓A|evidence/given-routes/native-rank-replay/fixed-ancestry-primary.tar.gz|e31b5c3dbfddf25750bea7e8e89d59a4293551fd|153893|c35fe3b792957089e2ffd14326d9ceb97e5803d27c3ba8899d4e0e39815753a4|自含唯一完整chain-01热轨、原种和原输入重建器；不是4份缺失的02|
|㉓B|evidence/given-routes/native-rank-replay/fixed-event-label-177826.tar.gz|bf64b5699b870a984f275793415686c01cd9c049|42199|766e5fb9bb5762025b3ddab714fb356c4bbd12bcb725d934501413ba92ce16b4|㉓A；只查177826该对是否真有一手标签|
|㉓C|evidence/given-routes/native-rank-replay/fixed-protected-credit-35.tar.gz|3f4daf9af68a1e20f3a19ebb8e5a2bd65d75ba43|17259|d3f968b63308a7f2883ccaa7f6de0fe5e181c2b48a85a71052a3eaf9e1cd61e4|㉓A/B与⑲；35条保护收益闭环，本地母/旧保护账的误归因|
|同步席图10旗舰独审|evidence/given-routes/native-rank-replay/directed-10-b-independent.tar.gz|b9f770960a9511c92dc531c7280ef82156d2b6ce|8089|7395d3fb0a802de26e8c166984db16819f5480ed3410a2d6ef010bb9d4a28d67|frozen-endpoints.tar.gz（df2fd66c…）独审原图10/B与8×；04只作给定摘要纸核|
|㉔|evidence/given-routes/native-rank-replay/fixed-cadence-area-36.tar.gz|bfc9d3127d6093f943a69a9af0b96da0baa04da4|10836|9b7f77316b6605b1c8b54ddb1ecdb5af2700586546b1b9f9aa9ff52619c3ee28|㉓A即可；㉓C仅解释背景；只改变观察时间粗细，不改词|

为何⑰–⑲不能叫同字节恢复：“原包”SHA分别70a2e5f9…、df8193c2…、36c49884…未从精简远端找到；重做复核了同一旧数据中的数值而非原工具/PLAN字节。原①可由 main 基础目录分卷00…07逐字还原至8ae96b77…；⑯ archived-frozen-terminal-coverage.tar.gz同字节83b82287…。

