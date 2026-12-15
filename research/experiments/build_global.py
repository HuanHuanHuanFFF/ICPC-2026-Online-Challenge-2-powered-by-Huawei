"""Bundle a standalone V3 from V1 and the global search components."""
from pathlib import Path
import sys


def assemble():
    here = Path(__file__).resolve().parent
    v1 = (here.parent / 'solvers'/'CF2291A-Legacy-Start-Unknown-V1.cpp').read_text(encoding='utf-8')
    matching = (here / 'assignment.hpp').read_text(encoding='utf-8')
    search = (here / 'global.hpp').read_text(encoding='utf-8')
    pre, solve = v1.split('void solve() {')
    feasibility, _ = solve.split('    double begin = elapsed();')
    _, main = v1.split('int main() {')
    pre = pre[pre.index('#include <bits/stdc++.h>'):]
    header = """// CF2291A - Multi-Agent Collaboration Routing - V3
// https://codeforces.com/contest/2291/problem/A
// 标签: 指派对偶、拓扑束搜索、整块重插、模拟退火
// 对偶价格引导前缀构造；精确核算逆序费用；按当前收益采样整块落点。
// 指派 O(n^3)，束宽 W 的构造 O(W*n*(n+log W)+W*m)，退火限时。
// 空间 O(n^2 + W*n + n*d*4^d)，d <= 6；n <= 10 时枚举。
"""
    return (header + pre + matching.replace('#pragma once', '') + '\n' + search
            + '\nvoid solve() {' + feasibility
            + '    globalSearch::optimize();\n}\n\nint main() {' + main)


if __name__ == '__main__':
    with Path(sys.argv[1]).open('x', encoding='utf-8') as out:
        out.write(assemble())
