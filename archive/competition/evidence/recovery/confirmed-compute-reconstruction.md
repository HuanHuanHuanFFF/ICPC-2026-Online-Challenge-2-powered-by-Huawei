# CF2291A CPU 恢复账单（重建说明，非原始收据）

日期：2026-12-20，约12:10 UTC共享云目录回滚后。只列实际进程的CPU下界，不是额度、墙时或官方显示时间。本文件从远端已校验工件和回滚前已读的实际收据重建；不替代丢失的原始数据、验证器、签名清单或实验包。未执行任何求解或编译，也未提交代码。

## 远端已核字节

固定 main f2c920db0bbd52ef472f4da5cd11bbf19147489d，树 e14938428ecb512827b7af842a968125858b2e3a。以下在固定提交下逐个核了 Git blob SHA 与原gzip的SHA-256：

| 远端路径 | Git blob | SHA-256 |
|---|---|---|
| evidence/validation/measured-resources/confirmed-process-cpu-part1.tar.gz | 05980b4da375a07b0492409bf2de056d3d630ac7 | a09486562bdafe0615eba3c6da48f600540c165630e13c054a4e88223033dcb6 |
| evidence/validation/final-leaf/independent-true-save-acceptance.tar.gz | bb30b994bcba233264a51b21cea08725d708477c | 1d57e4d7bed5180027297cabed487ac7e3ddc792501f372517484c595c870011 |
| evidence/validation/measured-resources/hn-arena-independent-review.tar.gz | ee772c2175f8e3bc60259e0307f27a809d39062b | 3340ec80311dc257a64293e073f7fa8c04676aecda7753ddeaad5a91f5462a57 |
| evidence/validation/cold-fallback/current-60311-process-audit.tar.gz | 5a50f8cdf87c6fd548d2a55d581ba2895aa9c962 | e9f0fc525ef70f7cc17d99cf77f76636a7175023462cbc7648f5012f7260ba44 |

原 Caravan 基线源 Git blob 91dc3f28785c587521b4a9a428edc171dbd0a514，SHA-256 c441cbc2fc8ef93c38d7b291cf892f8c7edbce3826a7ca02626088c7ee0c2d43。现存 main 的实物 CPU 证据只核到195.131541秒。

## 独立新增实际进程（CPU秒）

| 证据范围 | 新增求解/诊断 | 新增编译 | 累积CPU下界 |
|---|---:|---:|---:|
| 远端 part1：85求解+4编译 | 132.116468 | 35.804661 | 167.921129 |
| 远端 TrueSave：10定向+5普通/烟测 | 18.161426 | 0 | 186.082555 |
| 远端 HN主流程单探针 | 4.524442 | 0 | 190.606997 |
| 远端当前60311唯一重现 | 4.524544 | 0 | **195.131541** |
| 回滚前核完、原包未在上述main：Buffered两图四次固定钟 | 2.582081 | 0 | 197.713622 |
| 回滚前核完、原包未在上述main：b6原密集诊断+其编译 | 4.526459 | 9.911590 | **212.151671** |
| 回滚前读出并核了签名字段：SparseSync两编译+两定向+两固定钟 | 1.172897 | 20.613770 | **233.938338（含收据读回）** |

远端持存层：102求解=159.326880，4编译=35.804661。旧独审封包层（含未远存原包）：107求解=166.435420，5编译=45.716251。六条SparseSync读回层：111求解=167.608317，7编译=66.330021。各层共享早先进程，绝不能相加。

Buffered四个wait4（UTC 11:35:57–11:35:59）：链A=.515554/B=.489068、风险B=.778988/A=.798471；ELF为固定钟1b148315…/e619e3d3…，不是原样发布对。回滚前封包SHA 98adc6ab91954aa8de9f89ac7caf154595bc7881ebe85977c679dcc30853beb5。b6原密集诊断实际wait4收据 SHA 9b004b09e048b8bd5c6191505b0344730458f67a55468580f781ea34ffe5a5e2、实际编译收据 b71990369f7beafd6473a380100430f376b9ae14bc7e2bc22539786c13402642；已验ELF 456a6faaaf2899852767f5bf588ddf867865f0caf00113bc9532457d5580bf69。回滚前独审包 SHA 3fe825df7cd0fc52c6353b758e1c515935d8619f45e0649108b1ac5cef5cebab。

### SparseSync 六条已见收据

| 实际进程 | UTC 开始 / 命名空间PID | CPU秒 | 原收据所见 SHA-256 |
|---|---|---:|---|
| g++固定A | 12:06:05.074715 / 6 | 10.115460 | 142c450b011cec93920da463cb8daf539d2bc3e09480dc13ecfd70bb832a0a10 |
| g++固定B | 12:06:15.222831 / 11 | 10.498310 | d8815706279acbb6066e4817612e8a65f5c46a3d4b2fa4fa5dee7028ae4ca7d9 |
| 定向A | 12:06:44.171264 / 6 | 0.011197 | c0f655b85c39e0df9696abd901d78c65fc49388a371aad7ea931c388d3b8b05f |
| 定向B | 12:06:44.191954 / 7 | 0.006766 | 7b861bac3d3b72c92142b7b47cd7e9f5f60eb61acbd13381b5a98a2b2b835440 |
| 链02固定A | 12:06:44.210342 / 8 | 0.592265 | 12c6af321401e627f7034512a25fca0cfd8a9c5e44c6c8f532f4c767b39dfa6c |
| 链02固定B | 12:06:44.827599 / 9 | 0.562669 | e4558e6523a24e338c4e37ef0c61f2ae8ee64cf5b617842fd3faa57eb2d8fc3e |

两固定ELF分别 050c74b3c0135a3cf1d8b1acadae6a174dc4ac8b9e70829275beab28f6ca9ba5 / 7f160d83e419e916613d7888c75397802e639eac6f5809ceefd78fbdc75dfbee。上述字段来自回滚前对实际收据的签名与读回，不是将丢失的JSON补造出来。定向和固定链的两臂 stdout/stderr 均已直接对照摘要；诊断版本没有正式计时归因力。

## 明确缺什么

回滚前实际看见的已签原目录、若干同轮 post19:30 本地包及固定/普通 raw stdout/stderr 已不在当前云文件系统。上述远端四包存活不意味着整个共享目录恢复。SparseSync 发布编译和普通真钟正式子进程的 CPU 数字未由这份 readback 完整保存：此账不加、不假定没发生，等唯一实际收据恢复才审。也不加预处理/失败的时间工具启动、核验及压缩、重复汇总、历史时钟显示、官方 ms、文件大小或推测 token。

从安全 main 的 c441 原稿和两条确切 b6 编辑，已经在内存中复算规范稿 SHA 76b240fc9fdbb69f141af8bb12a9df37eebad2cbee8797ead2529bb61df8c6a8（65,629 CRLF，超上限）；不是已观测的打包源 592b190de464ce511c51a8eb968c26e207c92b266621eca9c1331cf4e0e9398f（记录64,853 CRLF）。打包字节若另恢复必须独立验，不能用重构规范稿替代或据此提交。
