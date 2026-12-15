"""Build a chain-frontier submission from archived V4.1."""
from pathlib import Path
import sys


def assemble():
    here = Path(__file__).resolve().parent
    code = (here.parent/'solvers'/'CF2291A-Legacy-Start-Unknown-V4.1.cpp').read_text(encoding='utf-8')
    code = code.replace('Routing - V4 (1x, 0.45)', 'Routing - V5')
    start = code.index('// 标签')
    code = code[:start]+'''// 标签：偏序链覆盖、双链投影、全局束搜索、反馈退火、交错环
// 沿链前缀乘积图建序，每取出一个链头就结清跨链投影中的增量。
// 匹配 O(n^3)，投影 DP 共 O(n^2)，单方向束搜索 O(W*n*(n+log W)+W*m)。
// n<=10 枚举；空间 O(n^2 + W*n + n*d*4^d)，d<=6。
''' + code[code.index('#include <bits/stdc++.h>'):]
    code = code.replace('bool exchangeBlocks(int l,', 'int moved;\nbool exchangeBlocks(int l,')
    code = code.replace('    cur.cost = newCost;', '    ++moved;\n    cur.cost = newCost;')
    code = code.replace('    int freq = 3 +', '''    static double offset;
    static int samples;
    if (!phase) moved = 0;
    int freq = 3 +''')
    code = code.replace('        double temp = edgeScale * 0.45 * exp(-2.1 * ((t - start) / (end - start)));',
        '''        // 用实际移动率作负反馈，避免不同实例在相同温度下过早冻结。
        double t0 = (t - start) / (end - start);
        if (samples >= 12288) {
            double target = 0.055 * exp(-4.4 * t0);
            double measured = (moved + 1.0) / samples;
            double step = clamp(0.14 * log(target / measured), -0.11, 0.11);
            offset = clamp(offset * 0.965 + step, -0.60, 0.69);
            samples = moved = 0;
        }
        samples += 256;
        double temp = edgeScale * 0.52 * exp(offset - 1.65 * t0 - 3.8 * max(0.0, t0 - 0.89));''')
    code = code[:code.index('struct Prefix {')] + code[code.index('// 选块后同时考察'): ]
    # The chain formulation replaces the old per-pair allowance and inversions.
    code = code.replace('ll inversion[N][N], allowance;\n','')
    code = code.replace('    allowance = budget - fixedCost;\n','')
    pos = code.index('        fingerprint[x] =')
    code = code[:code.index('        for (int y = 1; y < x; ++y) {',pos)] + code[code.index('    }\n    // 费用分摊',pos):]
    code = code.replace('void optimizeRoute() {', (here/'chain_path.hpp').read_text(encoding='utf-8')
                        + '\nvoid optimizeRoute() {')
    code = code.replace('globalSearch::beam(false, 56, start + 0.055 * span);',
                        'chainPath::solve(false, 76, start + 0.080 * span);')
    code = code.replace('globalSearch::beam(true, 56, start + 0.110 * span);',
                        'chainPath::solve(true, 76, start + 0.160 * span);')
    return code


if __name__ == '__main__':
    source = assemble()
    with Path(sys.argv[1]).open('x', encoding='utf-8') as out:
        out.write(source)
