# 小步幅与联合观测

[统一定理及上界](bound.md) · [实数域取等](attain.md) · [101 组原生输入与独立核验](native.md)

## 初始预测

接[四群大步幅构造](../../../visibility-counter/next/README.md)、[低层见证](../low.md)。先记录待证伪的预测。

* 若 \(3\le r\le d+1\)，期待最迟恢复宽度满足 \(w\le k-d-1\)。反证目标是 \(F_{k-d-1}\) 中出现跨色短边。第一步尝试排除两个异色原好角有至多 \(d+1\) 个支撑并位置。再检查所有含固定 d 元 H 的 \(H+c\) 中都有好子角时是否同色。
* 固定 d，令 \(b=r-2\)，把四群数改成 \(1,b,d,m\)。当 \(2\le b<d\) 时预期原二次参数仍适用。\(b=1\) 时改用 \(\eta=0.3/d,\delta=0.16/d\)，使 \(x=1,y=0,z=d-1,e=2\) 高而能直达 W。预期 \(w=k-d-1\)。将逐层核验 \(r,d\)、到 Y 的短边及 \(F_{k-d-1}\) 下的隔绝。一个不满足的固定模式、角或缺失边即可推翻对应构造。

只考察给定两端与所有角硬合法的显式加性族。抽象二次参数、过渡到实数对数参数以及题面整数精度分开记录。

## 原生化前的追加预测

通用式对 \(3\le b=r-2<d\) 已给出 \(m=jd\) 的实数参数。将试 \(d\ge9\) 的原生输入。允许把线性项改为
\[
L=\sigma(d+b(1-x)-y-z)+\tau(y-b(1-x))+\rho e+(1-x)\delta^2-x\kappa.
\]
目标仍是 \(w=k-d-1\)。初试 \(b=3,\eta=1/4,\varepsilon=.59,\sigma=-.14,\tau=.327,\rho=.064,\delta=.004,\kappa=.0008\)，希望 \(m=4d\) 或 \(4d+2\) 即可。若 V 有过近的好角、U/W 未达标、Y 达标、出现禁 d 位模式、真正路径中断或门槛舍入改变关键比较，则记录失败，再调整参数。原生输入全检只针对本组指定两端。

## 结论与复现

最初对 \(r=3\) 的上界预测被[两群族](../../two.md)推翻，其精确上界为 \(k-d\)。于是无须再用 b 为一的四群模型追求较小的 \(k-d-1\)。\(r=4\) 的上界由两群族取等。更大的 r 分两步处理，先用相邻集合的颜色和双侧见证给出统一上界，再把第二群缩短并增大外位质量构造取等族。对 \(b=3\) 的初始原生参数，保留了[失败模式](reject.txt)及[逐项复现](reject.py)。

以下从仓库根目录运行。第一条 Python 命令会重建输入并逐个调用独立的 C++ 检查。第二条核查归档的六张 500 项原图及两端原排列。Lean 使用 4.33.1 标准库。

```powershell
$v = 'evidence/interpolation/visibility-cohorts/ext/small'
g++ -O3 -std=c++17 -Wall -Wextra "$v/direct.cpp" -o "$v/direct.exe"
python -B "$v/family.py" --check "$v/direct.exe" --emit
python -B "$v/endpoints.py"
python -B "$v/reject.py"
Remove-Item -LiteralPath "$v/direct.exe"
lean -j1 "$v/Coverage.lean"
```

[Lean 文件](Coverage.lean)及[公理记录](Coverage.txt)只核验选好见证后的基数不等式及各个上界的合并。颜色传递、取等族的解析证明与实际计分由文稿和独立程序核验。[清单](SHA256SUMS)使用相对仓库根目录的路径。本包没有盲发现、求解器或线上成绩结论。
