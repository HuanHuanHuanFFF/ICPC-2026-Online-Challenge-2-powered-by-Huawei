# 离允许的最小 k 还差多少

[一般五群界](bound.md) · [步幅五的常数余量](five.md) · [500 项真分见证](actual.md) · [调和权重的加强](../../../visibility-counter/harmonic/README.md)

## 原始预测

接[小步幅统一界](../small/bound.md)与[四群取等族](../small/attain.md)。想把固定 \(b=r-2\ge3\) 的 \(w=k-d-1\) 见证从 \(k\asymp b^2 d\) 压到 \(2d+O_b(\sqrt d)\)。由一般步幅界，必有 \(k\ge2d+b\)。

采用一组可替代 I 位的新群 M。这个想法来自另一路在 [大步幅样例](../../../visibility-counter/next/README.md) 后研究额外一位时的建议。设 \(t=d+1-b\) 个 M，质量 \(1+\nu,\ \nu\asymp1/d\)。外群 O 有 \(n\asymp\sqrt d\) 个，质量 \(\eta\asymp1/\sqrt d\)。Y 如漏一个 M 和一个 I，改用 \(Y-I+M\)。漏 \(d+2\) 位却不漏 I 和 O 的情况依赖 \(1+b+t=d+2\)，恰好可以改用 V。

可证伪的预期是只要 \(b\ge3\) 固定，任何
\[
C>\sqrt{b(b+1)(b-1-\sqrt{b-1})}
\]
都允许充分大的 d 取 \(n=\lceil C\sqrt d\rceil\)，近到 \(k=2d+n+2\)。若 d 位置零太多时质量补偿不足、过多 M 置一造成超量、V 有短边，或 T 到 U 断开，则对应预测失败。另试 \(b=3,k=250\) 的题面真分，希望把 d 从 54 提到 85 以上。两种规模结论分开核查。

## 已核结果

一般五群的实数模型证明了预测的上界。随后对 \(r=5\) 把 O 缩到九个，证明 \(2d+3\le K_3(d)\le2d+11\) 对充分大的 d 成立。原生图另取十个 O，250 位中任意 119 位指定都能实现，合看所有 129 位观测仍会少估步幅。第 130 位才恢复真实步幅五。

模式选择引理早稿只写 \(d\ge n+6\)，不足以保证附加的 m 上下限。例如 \(n=9,d=15,x=0,p=3,o=9\) 时 (1) 同时需要 \(m\ge11\) 和 \(m\le5\)，而该模式只指定了 13 位。改为 \(d\ge2n+6\) 后，[Lean 检查](Five.lean)验证了任意指定下 x、y、m 的选择，最低 g 系数，以及未观测子集的分类。[Lean 输出](Five.txt)列出实际公理。计分与渐近比较另由文稿和程序完成。

## 复现

从仓库根目录运行。Python 重建原图，保留[有理检查结果](spot.json)。[另一程序](direct.cpp)从原始文本独立重算，按空矩形检查全部部分指定，结果见 [direct.txt](direct.txt)。Lean 用 4.33.1 标准库。

```powershell
$v = 'evidence/interpolation/visibility-cohorts/ext/near'
python -B "$v/spot.py" --emit
g++ -O3 -std=c++17 -Wall -Wextra "$v/direct.cpp" -o "$v/direct.exe"
python -B -c "from pathlib import Path;import gzip,subprocess;v=Path('$v'); subprocess.run([v/'direct.exe'],input=gzip.decompress((v/'d119.in.gz').read_bytes()),check=True)"
Remove-Item -LiteralPath "$v/direct.exe"
lean -j1 "$v/Five.lean"
```

[SHA256SUMS](SHA256SUMS) 以仓库根目录为基准。这里只做明确给定两端的数学核验，没有同预算提分或正式评测主张。
