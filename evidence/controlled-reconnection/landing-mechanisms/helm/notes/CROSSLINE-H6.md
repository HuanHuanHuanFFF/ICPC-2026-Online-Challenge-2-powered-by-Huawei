# 三线共识：线上、实现、数学三本账

冻结前本地回执账有 26 个不同正式回执，其中有分 21。本轮官方初测最好 **GaleBarge 911.967，#402677798**，对先前911.917为 +0.050。一次刷新不等于真实算法均值抬升；它的固定输入组消融和各测试本来就有波动。

| 本轮线上可核最高的五份 | 分 | 回执 |
|---|---:|---|
|GaleBarge|911.967|402677798|
|PocketCutSwift|911.833|402679631|
|BreezeDock|911.829|402676924|
|RelicPlain|911.731|402676943|
|BraidedBarge|911.728|402680809|

## Ultra 主线

- 先修通了官方编译：早期三份源码 CF 返回编译超时，本机 Linux 编得过不是证据；将旧 GCC 无区别 O3 + 全局展开改为更细的优化策略后，新的提交陆续得到正式点数。
- 从39条真实暖根及独立47条宽切新根提取完整词，切口两侧保成员但重排的真收益/风险/全对费用可精确并单。给出当轮有限配偶与能对未来任意对侧词复用的两类证书，证明并用完整物理输出推翻二者无差别的说法。制作了允许一侧多次搬移、保护异根和预留晚段时间的单文件。详见 H6-FRONT。

## 数学 Max

- 解码器将临时不满足位置窗的 PPX 当作待修复的前体，不用作输出。500点构造上，仅1个实际孤件报价能修至唯一最优；两个仅存的合法PPX至少需221、224次挪动。四个真实次优终词彼此配对，连非法PPX也算至少距目标257–266步。
- 反方完整跑两个旧/新程序各两次：原图4/4都获最优；密集诱饵图4次都不达最优，而传入人工A+B仍可达到。诱饵的满分弧本身是包含目标整链的DAG，故其目标能用拓扑排序直接解出，不能宣称一般困难。案例只揭示这个亲本生成域与保留策略的差异。
- 准备34份确切源，特别区分数学机制、校时对照和只改编译的变体。整包QA在解压目录按文件逐一核对。

## 算法融合 Max

- TrioDagBondSwift 明确允许多颜色占位环互相修复先后依赖，拒绝单环违法的中间结果不代表双环违法。12条自然暖段有4次实际采用一对相互修复的环。4份实际低分根在一套固定工作续跑4.75M能反超起点，换独立种子对最佳单环均值退至−.00344；另12图整机相对原参考−.02450。原型、真正进程序、通过编译、实交与已证提分五种状态必须分开。
- TrioInlaySwift 三父分区先完整拷贝一段，再修另一父冲突孔。原12图相对TrioMedian重复基线均值+.02044，另12图+.00866；图间和重复波动都不小。绝不把两组本地结果写成线上涨分。

## 可归档的父线入口

- `math-front/SHIPPING-EVIDENCE.tsv`，SHA-256 `da7017ba3c4385167b5461e21c30c3f79c65489e7fffc8bdb81391184b12075c`。
- `math-front/EXTENSION-RESULTS.md`，SHA-256 `9b96f5ab1eed6187180754ad736607da90340542debe9610842e09ed13d4e734`。
- `math-front/portable/orphan-quay/500-independent-certificate.json`，SHA-256 `a77d8648b007452d69fe23d38790a054478ea82e2a4517ba444ea079825ab118`。
- `math-front/frozen/MathFront-final6-1118-mechanisms.zip`，SHA-256 `dcfff8906a224a02e2622dac1b9d7f5b2f8cd3790cad0e4f35a3c13f572d7d43`。
- `math-front/frozen/MathFront-actual-pair-addendum.zip`，SHA-256 `b844fa7ac966f0ee710431de3a611532176f075566b306cc44e5e26dc0be303b`。
- `fusion-gen/results/bond-confirm-sidecar.jsonl`，SHA-256 `6ef89f2567c1dfe9527511aace9ffc13f62dc79c60f785989c20d972283cb979`。
- `fusion-gen/results/triolay-whole.jsonl`，SHA-256 `cacb8f5c095aa7f51fcd52287d0750006173366757094b43ba156b8272580b97`。
- `fusion-gen/results/whole-rejudge-beforeFinal-summary.json`，SHA-256 `24ccbbb4916b92722b3e3591f25a4450f215b9065ab1d08f139990e67bf72245`。
- 冻结融合版表：`fusion-gen/notes/ALL-SHIP-final.tsv`，SHA-256 `63a4607b6785f428172844c4b68f8915bbc7c152c05ac7e84a360f6570d83274`。
- 冻结融合版表：`fusion-gen/notes/ALL-SHIP-stage1130.tsv`，SHA-256 `c8c4e8a6c21abd92f10ccb71648e2d9ea4241079be3f85cfcb027939e76c43ed`。

增补：在预制500任务拥挤父本上，新加82个真实合法但不改善目标的供体格，有限120候选容器会把4个已指定联合结构中的3个挤掉；稀疏父本相同4个均能取到。相同120个圈/7个槽，TrioScoutBondSwift 改为先考察两步内可能偿付依赖的槽，拥挤4例从旧1/4回到4/4。但12个真实暖父对照新旧输出逐字相同。该发生率只适用于明确构造，不代表线上频率。物理原件 `fusion-gen/results/bond-capacity-stress.jsonl`。

后续优先把强父词的“生成、存档、进入重组、守到输出”四关分开计数，先做能推翻假设的同成本对照。冻结清单中尚未有回执的均不写成“已交”。
