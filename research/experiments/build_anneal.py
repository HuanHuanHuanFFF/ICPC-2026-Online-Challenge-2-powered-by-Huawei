"""Build a standalone V4 variant with independent temperature and reheat controls."""
import argparse
from pathlib import Path


def assemble(heat, rounds):
    path = Path(__file__).resolve().parents[1] / 'solvers'/'CF2291A-Legacy-Start-Unknown-V4.cpp'
    src = path.read_text(encoding='utf-8')
    if rounds == 3 and heat == 0.34:
        return src
    src = src.replace('Routing - V4\n', f'Routing - V4 ({rounds}x, {heat})\n', 1)
    if rounds == 3:
        return src.replace('warm[] = {0.34,', 'warm[] = {' + str(heat) + ',')
    assert rounds == 1
    # Same position of the band-DP checks and hard/soft budget intervals as V4.
    start = src.index('void run(double until, int phase) {')
    end = src.index('} // namespace pivot', start)
    part = src[start:end]
    part = part.replace('void run(double until, int phase) {\n    cur = best;',
                        '''// 三段沿用同一条退火轨迹，分段只为更新预算惩罚并检查带宽 DP。
void run(double until, int phase, double start, double end) {''')
    part = part.replace('    double warm[] = {0.34, 0.21, 0.14};\n', '')
    part = part.replace('warm[phase] * exp(-2.1 * progress)',
                        f'{heat} * exp(-2.1 * ((t - start) / (end - start)))')
    src = src[:start] + part + src[end:]
    start = src.index('    pivot::run(until(')
    end = src.index('    circuits::search(', start)
    return src[:start] + '''    double end = until(0.69 - open * 0.11);
    cur = best;
    // DP 的改进记入最优解，但不从该解重新升温。
    auto evaluateBand = [] {
        Route trajectory = cur;
        bandDP(best, 5, false);
        cur = trajectory;
    };
    pivot::run(until(0.34 - open * 0.06), 0, start, end);
    evaluateBand();
    pivot::run(until(0.56 - open * 0.09), 1, start, end);
    evaluateBand();
    pivot::run(end, 2, start, end);
''' + src[end:]


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('output', type=Path)
    parser.add_argument('--heat', type=float, default=0.45)
    parser.add_argument('--rounds', type=int, choices=(1, 3), default=1)
    args = parser.parse_args()
    source = assemble(args.heat, args.rounds)
    with args.output.open('x', encoding='utf-8') as out:
        out.write(source)
