# 四群的下一档

仅延续[三群核验](../sharp.md)的观测问题。原猜测是只要 \(3\le r<2d\)，联合全部 \(D=k-r\) 位的观测即能恢复真实步长。寻找相邻染色失败时，用四种相同增量手推了二次凹函数候选，以下在原题计分转换和缩小尺寸前记录。

定向四群计数 \(a,b,i,e\)，大小 \(1,3,3,n\)。预期有 \(r=5,d=3\)，一端 \(V=(0,3,3,0)\) 独立于所有四步边，另一端为其补角。低角 \(Y=(1,0,3,0)\) 的 D 位联合观测仍可通过，且到 V 只差 4 位。初始权为 \(5.99,2,1,0.025\)，\(n=165\)。记 \(h=5.99(a-1)+2b+i-3+0.025e\)。把
\[
-h^2-0.5(i-3)-0.15b+0.00085e-0.0002+(1-a)(0.45+0.0003)
\]
与零比较，先手查全部计数、高角和角间距离。尝试缩小第四群、再以真实 log 评分和题面整数重现。若投影、补角合法性或十位读数不能维持，就保留失败的范围，不把近似当作原生证据。

## 验证结果

初始二次模型有 818 组高计数，V 到其余高计数的最短距离为 5。[整数检查](majorization.py)保留这一诊断。进一步把 E 缩到 13 位，调整四群增量并直接构造[40 项原生输入](twenty.in)，三位自由，真实步幅 5。合看全部 15 位观测只能推出步幅 4，合看 16 位才恢复 5。[证明](proof.md)给出原始计费、门槛两侧的严格间隔、完整观测曲线和六对六的主序比较。

缩到 12 位及以下时，初试的几组同质增量未通过。不从这些失败样本推断最小性。对最终选定的四个质量增量比例、相同的指定见证条件，主序比较独立证明了 13 个 E 位的必要性。改用其他比例能否进一步缩小，本文未定。更大的 d 见[另一份题面核验](../../../visibility-counter/next/four.py)。

此处只对指定两端与同一计分门槛下的数学性质作比较。没有盲发现、同预算提分或正式评测结论。

## 复现

从仓库根目录运行下列命令。第一项重新生成输入，用有理数确定全部 448 个计数的分数关系，再检查各类观测。第二项复核 104 个主序比较及初始二次模型。C++ 直接读题面，按真实前缀独立验证每条带标识排列。Lean 4.33.1 仅需标准库。

```powershell
$v = 'evidence/interpolation/visibility-cohorts/ext/wide'
python -B "$v/prove.py"
python -B "$v/majorization.py"
g++ -O3 -std=c++17 -Wall -Wextra "$v/physical_check.cpp" -o "$v/physical_check.exe"
& "$v/physical_check.exe"
Remove-Item -LiteralPath "$v/physical_check.exe"
lean -j1 "$v/Major.lean"
```

本地记录依次见 [prove.json](prove.json)、[majorization.txt](majorization.txt)、[physical_check.txt](physical_check.txt)、[Major.txt](Major.txt)。[SHA256SUMS](SHA256SUMS)中的路径均相对仓库根目录。
