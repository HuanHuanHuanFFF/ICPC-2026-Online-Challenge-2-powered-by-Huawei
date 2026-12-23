# 本席后续固定专题：远端精确物件与依赖

另见此前 after-remount-map.md（旧⑰—㉔）。①的文件 SHA256 为 8ae96b7721b9ef9f7440e26a61382fb8d9cda6f6d95fc552c35f1597d3877ede，可由基础目录分卷00…07重组。所有下列 tar 都已在本地逐字回放、独立上传核Git blob；下表不意味着它们皆已出现在某个main，也不设置任何ref。

|建议私库路径|Git blob|字节|SHA256|重放依赖|范围|
|---|---|--:|---|---|---|
|evidence/given-routes/native-rank-replay/fixed-long-fee-13.tar.gz|3b33f067a684ac3cbabdf6ee9d660bb9526b91b5|13368|f959b9c0f648e31006c903e5d78c76d7103352b2c5ab1a43e3bb114ef95b1cf7|①；13个已付DT对|两端都远的倒转只占冻结清单一部分，抵消远项后13个旧分差仍正|
|evidence/given-routes/native-rank-replay/fixed-stationary-invoice-13.tar.gz|9f54db75d023fd237d76eeacbccfbc863e04712c|20223|74de639360c52ff4f7e0158efb5ea853353f79242d836b0f4fa0c3ff0dae3252|①；13个已付DT对|固定不动任务的前缀长度账仍会变；风险1052的五邻槽反号示例|
|evidence/validation/official-receipts/fixed-own-nine-strength.tar.gz|a4a2cbb7029febcdd4de408e820255cd0a43de7b|12989|1562f31ba2b068e4bc78006b4a94437581ff6fef84dbd45c3703c959a174cef9|自含9份自有公判回单|9×25穷核单隐强度拟合残差；仅说明回单排序不能无误一维化|
|evidence/validation/cold-fallback/fixed-cold-60311-arc-obstruction.tar.gz|6fa94ed0e3eda1eb862b119ee17615bf7c55094a|17229|1de70b414e278c2386e4f883eea6d608f94114ae051c71bf538c349992091bc9|原60311-proof-and-receipt.tar.gz（15715c1b…）；原始既有两笔已付词|唯一超费F的434条已见弧不能连续放两任务端日；从F修复需≥109这种四断弧操作，非历史归因|
|evidence/validation/cold-fallback/fixed-cold-60311-origin.tar.gz|d465232bb3205f6dc2722ac8165e820fbb32def5|19773|118bbc38e8da53e5e558ea07430de36d7cb1f1ce82fb37bea8d90683177075bc|同上原60311包；原CaravanQuayGale.cpp（c441cbc2…）|F字面不能由两条必经零噪声构造直接首写，剩余来源类未知|
|evidence/given-routes/native-rank-replay/fixed-ancestry-bridge-debt.tar.gz|6d608df8a277092d75dc85679194195172f0e81f|30790|536232cf6aab3c2ed22bbeeab59f2a2513a35e3e9f692c9e4fac7a8bfed05a99|㉓A fixed-ancestry-primary.tar.gz|35个已存成功分支/96个预取对照，几何余步的等式；不猜未写轨线|
|evidence/given-routes/native-rank-replay/fixed-native-antichain-13.tar.gz|9c33b9e311681a78dadfdd3b90209df5666fec81|19004|8b3254de396ee1dfc94fb26444c7dd6624872e1eff2247ad72a0d57d345294dd|①；13个已付DT对|每笔严格非单反链，四个任务是最小证；六级过线不是六手下界|
|evidence/given-routes/native-rank-replay/fixed-dag-pattern-history-13.tar.gz|81d3e1f99d4fb09b1daa818bad346e228def9c3c|11420|4c3cd40fe4e0a5699e5a38dea171f07ad7a19122fa795007191aa28b72eb598e|①及本表fixed-native-antichain-13|13组预定局部先后在前史的实录；1107每对至少20份但目标三项同现0|
|evidence/given-routes/native-rank-replay/fixed-subsequence-census-13.tar.gz|9c270eee2b2ace0cc2b98db8a36a13c8630862af|6948|4cb8a3c6ba4680d1f66591c9aa11235947ef16ca0bdf061a3c75057cbc5cf428|①；13个已付DT对|最少新名字数9笔为2、3笔为4；复风险1106所有四名投影旧见，止于≥5|
|evidence/given-routes/native-rank-replay/fixed-eight-prefix-windows.tar.gz|9465c264656a2b7d843e0eff6605a8eed0a11ceb|4237|19967d57ee62a0c8d5fa2541af4297c08f6ee1bf0ba7bf52647e2d02f770d928|①；限8个实名日期切点|窗口硬禁共同或并集恰占其人数日期；6个文字距离由真父/子给等号|
|evidence/given-routes/native-rank-replay/fixed-native-three-arc-independent.tar.gz|8799cfad224b6b2c0dca9dadc54bfdb1fd16bce4|4277|8ead5aca09df8acc8340565ebfc22665d6fcc36e5f559e7b138430e1d61a654c|原图13固定A/B端点和原DAG/费用/窗；对seams 3179ab1f…独审|三共有弧自有固定组合，8种步数复核至原硬门，一般算法/普通分数非结论|

非重复声明：原始硬约束/窗证与当前线上回单是不同层；没有把监控缺失、局部次序首次、先后静态或距离证明称为实分进展。
