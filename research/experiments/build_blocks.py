"""Assemble an experimental single-file submission from the unmodified V1."""
from pathlib import Path
import argparse


def assemble(mode):
    root = Path(__file__).resolve().parent
    base = (root.parent / 'solvers'/'CF2291A-Legacy-Start-Unknown-V1.cpp').read_text(encoding='utf-8')
    blocks = (root / 'blocks.hpp').read_text(encoding='utf-8')
    if mode == 'adaptive':
        phase = '''
        if (run == 4) {
            // 依赖或窗口排除了大部分可能相邻的有向边时，用块重排收尾。
            int arcs = 0;
            for (int x = 1; x <= n; ++x) arcs += int(goodNext[x].size());
            if (2 * arcs < n * (n - 1)) {
                blocks::search(timeLimit);
                break;
            }
        }
'''
    elif mode == 'blocks':
        phase = '''
        if (run == 4) {
            blocks::search(timeLimit);
            break;
        }
'''
    else:
        # Offline only: output the shared parent and both children separately.
        phase = r'''
        if (run == 4) {
            auto dump = [] {
                for (int i = 1; i <= n; ++i) cout << best.a[i] << ' ';
                cout << '\n';
            };
            Route original = best;
            auto oldSeed = seed;
            auto oldValue = bestValue;
            double span = (timeLimit - begin) * 0.10;
            dump();
            anneal(best, elapsed() + span, edgeScale * heat[4], -1, false);
            dump();
            best = original;
            bestValue = oldValue;
            seed = oldSeed;
            blocks::search(elapsed() + span);
            break;
        }
'''
    start = 'void solve() {'
    marker = '        double until = begin + (timeLimit - begin) * ends[run];'
    if base.count(start) != 1 or base.count(marker) != 1:
        raise RuntimeError('V1 layout changed; review insertion points')
    return base.replace(start, blocks + '\n' + start).replace(marker, phase + marker)


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('output', type=Path)
    parser.add_argument('--mode', choices=['adaptive', 'blocks', 'compare'], default='adaptive')
    args = parser.parse_args()
    source = assemble(args.mode)
    with args.output.open('x', encoding='utf-8') as out:
        out.write(source)
