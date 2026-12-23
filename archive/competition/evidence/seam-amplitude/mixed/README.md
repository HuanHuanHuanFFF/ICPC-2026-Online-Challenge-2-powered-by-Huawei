# 合法混合答卷的分数能确定多少路径信息

这里研究给定两端、固定非交错对子、一步对调一对的路径。每条路径的谷底是含两端在内的最低真实原分。问能达到的最高谷底，以及只读一部分完整合法答卷时，是否已经能判定存在全程守住较低端分数的路径。全章的数值均为 [CF2291A 题面](https://codeforces.com/contest/2291/problem/A) 的原始分。

|读法|证明与原图|
|---|---|
|先看为什么两端各两步以内的合法读数能把余量压到至多四问|[可辨识性及上界](OBSERVATION.md)|
|只漏一张合法答卷，答案能差多少|[中央单点、完整谷底公式与四对例外](ONE.md)|
|两步资料后还需四问，四个中央开关均能独立翻号|[500 任务，两个界相等](STAR.md)|
|给完一步资料，全角合法，补问双翻恰需 123 次。若可任选完整答卷，已证 99 至 123 次|[498 任务，124 个三角](LOWER.md)|

已知非交错的槽对、合法域及精确正原分，上界按此观测口径。下界还允许获知所读答卷的总费用、总收益及总风险。原题本来可直接看矩阵，因而询问下界不能套到直接读原图的程序上。固定分数表上的路径数值结论无需限制读数。未运行求解器、使用隐藏图或提交，亦无同预算提分结论。

## 复核

在项目根运行 Python 3.10 或以上版本的标准库脚本。保留断言，脚本默认只读。

~~~powershell
python -B evidence/seam-amplitude/mixed/replay.py
~~~

[一键复核](replay.py) 先比对 [SHA-256 清单](SHA256SUMS)，再由各生成器从固定参数重建并逐字节核对解压后的原题输入。核验脚本另按任务和物理位置读回，使用 [整数千分格与有理指数包围](../audit.py)，逐份核对原始结果。清单按磁盘字节计，含上级的公用算术脚本，输入解压前后哈希要区分。各组汇总还包含解压原图的 SHA-256。

|预设检验与范围|原始数据|读回或核验|
|---|---|---|
|[初版](predictions.md)、[单格](single-plan.md)、[中央](center-plan.md)、[校准](calibration.md)|[19 图](inputs/)、[投影表](projection.tsv)、[逐步](steps.tsv.gz)、[汇总](summary.json)|[生成](fixtures.py)、[读回](verify.py)|
|[单点分类](classification-plan.md)|[小型费用域与接触图计数](classification.json)|[检验](classification.py)|
|[四对例外](exception-plan.md)|[三张输入](exception/)、[全部账](exception/summary.json)|[生成与物理排列枚举](four_exception.py)|
|[四个中央点与五对例外](star-plan.md)|[20 图](star/)、[逐步](star/steps.tsv.gz)、[汇总](star/summary.json)|[生成](star.py)、[读回](check_star.py)|
|[两步资料](radius-plan.md)|[小型精确秩表](radius.json)|[检验](radius.py)|
|[83 个四环的先行检验](radius-plan.md)|[五图](rings/)、[逐步](rings/steps.tsv.gz)、[汇总](rings/summary.json)|[生成](rings.py)、[读回](check_rings.py)|
|[124 个三角](triangle-plan.md)|[六图](triangles/)、[逐步](triangles/steps.tsv.gz)、[汇总](triangles/summary.json)|[生成](triangles.py)、[读回](check_triangles.py)|
|[独立十进制检验](reaudit-plan.md)|[原始结果](reaudit.json)|[另写的物理读回](reaudit.py)|

共 53 份原题格式的压缩输入。最后一项独立核对 48 份图的 13,859 行原路径记录，按每一步真实对调重建全部任务顺序。费用从每个输出所处位置重新计算，风险与费用的指数分开按 70 位十进制计算，再对照全部三账与展示值。另对九份八任务图各逐一检查 \(8!\) 个排列及 \(4!\) 种单调次序，并检验严格高于声称谷底的合法角无法连通两端。九份中有六份也在 48 份内。另两份十任务图由四点章节的读回脚本逐角核验。十进制只用作交叉检查，证明中的严格比较使用有理包围。

主文件的 SHA-256 如下。

~~~text
fc8f8bcedcd3399c1b56b6a20eeca807b4a91144308170346d67dc58c576229c  summary.json
3ccac3d9f45769d8add77dac38c3b18658a9baca4bc29f5dc0cec60135356ac7  exception/summary.json
6f8d1748075ea8b0d590ce97b9983f997ce24375ea40cf85efe4dd7ad6f0b6a2  star/summary.json
aac19b89dc9858e02ec5510ab75d48c65373c946a614c4353a1575d516efa7ed  rings/summary.json
e4d8563b8fbc2b9d5862812e81f0d3c5f6b65feaa866e8b23adb1ca86de192ca  triangles/summary.json
1eff384646e2cd88ce626cce5bbb39d1e5f7bf24f82b832746636ce5a8080f33  reaudit.json
~~~
