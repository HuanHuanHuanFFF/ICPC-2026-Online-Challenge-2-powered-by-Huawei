# H14 私库精选 · 单文件入口和可独立重建的自造压力

四份参赛入口在同一私有分支的 H14-before，最小自造复现工具在 H14-after。完整云归档有更多历史材料，**无需**为以下流程先取所有 tar。使用空的私人复建目录，把 before 与 after 两次精选的 A-lead、A-blank、A-revival 相对路径并在一起（同名取 after），只复制需要的文件。以下在 A-lead 目录运行。不要将该目录与比赛账户、直接提交程序或历史控制器绑定。

- 目标版本：scripts/circuit/AL262-Quay.cpp。父版 AL255-Pontoon.cpp 在同目录。另一条独立路线为 ../A-blank/a299.cpp、直接父 a293.cpp。四份源码均为单个 GNU C++23 文件，标准输入、标准输出，不要开 LOCAL、CHECK、DEBUG 选项。
- 参考环境为 Linux GNU g++ 14.2、libstdc++、Python 3.12 与 NumPy 2.3.5。Windows 可用相同的 Linux 环境；nestbench 导入 POSIX resource。不同标准库的 shuffle、文本换行或 NumPy 可能改变图的字节。核对 SHA 时使用仓库 LF 原件，不用自动 CRLF 改写后的文本。
- 这些是复现说明，不是已在用户电脑执行的记录。下面最小例只跑一份候选和一份自造输入，不需要网络。建议在新建的空目录中复建，压力生成器会覆盖指定的同名输出。计时路径在不同机器上可以不同。

## 单例检查

```sh
mkdir -p bin cases
export OPENBLAS_NUM_THREADS=1 OMP_NUM_THREADS=1
g++ -std=c++23 -O2 scripts/circuit/AL262-Quay.cpp -o bin/quay
python3 -c "from pathlib import Path; import bench; bench.mkcase('mix',500,95007,Path('cases/mix.in'))"
bin/quay <cases/mix.in >cases/mix.ans
python3 -c "from pathlib import Path; import bench; print(bench.inspect(bench.parse('cases/mix.in'),Path('cases/mix.ans').read_bytes()))"
```

bench.inspect 是本人的独立本地检查，按原输入逐项计算 C，检查全排列、DAG、窗口和预算；不能替代官方回执。用官方公开评分器时另从比赛页取原始源，按 REPRODUCE.md 的官方评分器入口调用。正式源码指纹、构建后本地结果与初测分属不同层，见 candidates.csv、MAST.md 和 reports/H14-pressure.md。

## 从已记录配方重建紧预算输入

在 A-lead 中，除上面已建的 bin 和 cases 外，只需 scripts 下的 nestbench.py、nest25_local.py、nest28_local.py、harbour/estuary241.py、harbour/crown244.py 及兄弟目录的两个 cert 源。以下 Python 片段一次只选一个名字，写入输入及一份独立恰额合法见证。例如 harbour241；换名时使用表的原键。

```python
from pathlib import Path
import sys, hashlib
sys.path[:0] = ["scripts","scripts/harbour"]
import nestbench, nest25_local, nest28_local, estuary241, crown244, bench

name = "harbour241"
recipe = {
    "harbour241": (estuary241,(42,11,241036,0,5)),
    "crown244202": (crown244,(30,12,244202,1,4)),
    "nest25-12-39-8334-1": (nest25_local,(12,39,8334,1)),
    "nest25-14-33-8336-0": (nest25_local,(14,33,8336,0)),
    "nest25-16-26-8337-1": (nest25_local,(16,26,8337,1)),
    "nest28-27-18-8335-0": (nest28_local,(27,18,8335,0)),
    "nest28-41-12-8338-1": (nest28_local,(41,12,8338,1)),
    "nest28-64-7-8339-0": (nest28_local,(64,7,8339,0)),
}
module,args=recipe[name]
z,w,_=module.make(*args)
p=Path("cases",name+".in")
nestbench.dump(z,p)
out=" ".join(str(i+1) for i in w)+"\n"
p.with_suffix(".wit").write_text(out)
answer=bench.inspect(bench.parse(p),out)
assert answer["status"]=="ok" and answer["cost"]==answer["B"]
print(hashlib.sha256(p.read_bytes()).hexdigest(),answer["cost"])
```

另两个为同一目的、独立实现的完整格 DP 生成器。保留 assert，按记录的参数，最后一项是不含后缀的输出前缀：

```sh
g++ -std=c++23 -O2 ../A-revival/cert262.cpp -o bin/c262
bin/c262 262791 5 22 4 42 cases/lock262-262791
g++ -std=c++23 -O2 ../A-revival/cert264.cpp -o bin/c264
bin/c264 264922 5 22 4 12 4 18 24 cases/lock264-264922
```

每个写 .in 和 .wit。四个重点图的输入、见证 SHA、费用和各版表现见 H14-before/A-lead/reports/H14-pressure.md。示例把上面的 mix.in/mix.ans 分别改成 lock264-264922.in 和 lock264-264922.wit，可核验见证；再以 .ans 输出自己的候选，保留 .wit 不被覆盖。该组压力仅证实已见失败和这些实例的响应，不外推真实测试中出现概率。

### A306 反号对照（回执与成绩见 candidates.csv）

完整原件在本地整包 A-blank/a306.cpp。为不重复上传几乎相同的 65k 代码，私库 H14-before 的 A-blank/a299.cpp 可以从其 LF 原字节精确恢复 A306：仅第 2 行的开头 `// A299:` 改成 `// A306:`，第 474 行将 `gauge=.8,temp=.215` 改成 `gauge=-.8,temp=.215`。不要改变任何空格、编码和换行。目标是 64,777 字节，SHA-256 `41fa588e6920ff4ab53e64f9fc205f3fa3d693b2c06fb7c28f10d3f812c2c676`。这是原件间逐行差异记录，不表示已获正式成绩，不表示 A306 原件测过 lock264。
