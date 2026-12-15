"""Assemble a standalone V4 from V3 and the reoptimization operators."""
from pathlib import Path
import sys


def read(path):
    return (Path(__file__).resolve().parent / path).read_text(encoding='utf-8')


def assemble():
    v3 = read('../CF2291A-Legacy-Start-Unknown-V3.cpp')
    code = v3[v3.index('#include <bits/stdc++.h>'):]
    body, tail = code.split('void solve() {')
    prefix, rest = body.split('void readInput() {')
    rest = rest[rest.index('// 小规模直接枚举'):]
    # Use V3's constructors, feasibility repair, assignment and bidirectional beam,
    # replacing its final SA schedule.
    rest = rest[:rest.index('void optimize() {')]
    rest = rest.replace('// CF2291A V3: 插入 V1 的 solve() 前。对偶定价 + 双向束搜索 + 整块重插。\n', '')
    operator = '\n'.join(read(h + '.hpp') for h in ['pivot', 'circuits', 'relink'])
    header = """// CF2291A - Multi-Agent Collaboration Routing - V4
// https://codeforces.com/contest/2291/problem/A
// 标签：拓扑束搜索、定轴块交换、交错环、指派对偶与分支限界
// 指派 O(n^3)，束宽 W 的构造 O(W*n*(n+log W)+W*m)；n<=10 枚举。
// 其余部分限时；局部指派最多 37 行，分支搜索限制展开量。
// 空间 O(n^2 + W*n + n*d*4^d)，d<=6。
"""
    schedule = """
void optimizeRoute() {
    double start = elapsed(), span = timeLimit - start;
    if (span < 0.12) return;
    globalSearch::priceArcs();
    globalSearch::beam(false, 56, start + 0.055 * span);
    globalSearch::beam(true, 56, start + 0.110 * span);
    // 用预处理后仍可能相邻的有向边比例分配各阶段时间。
    double freedom = double(globalSearch::numArcs) / n / (n - 1);
    double open = clamp((freedom - 0.40) / 0.54, 0.0, 1.0);
    start = elapsed();
    span = timeLimit - start;
    if (span <= 0) return;
    auto until = [&](double f) { return start + span * f; };
    pivot::run(until(0.34 - open * 0.06), 0);
    bandDP(best, 5, false);
    pivot::run(until(0.56 - open * 0.09), 1);
    bandDP(best, 5, false);
    pivot::run(until(0.69 - open * 0.11), 2);
    circuits::search(until(0.72 + open * 0.13));
    relink::search(timeLimit);
}
"""
    return (header + prefix + read('fast_input.hpp') + '\n' + rest
            + '} // namespace globalSearch\n\n' + operator + '\n' + schedule
            + '\nvoid solve() {' + tail.replace('globalSearch::optimize();', 'optimizeRoute();'))


if __name__ == '__main__':
    source = assemble()
    with Path(sys.argv[1]).open('x', encoding='utf-8') as out:
        out.write(source)
