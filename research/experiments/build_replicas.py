"""Generate an experimental population optimizer using V4.1's moves."""
from pathlib import Path
import sys


def assemble():
    here = Path(__file__).resolve().parent
    main = (here.parent / 'solvers'/'CF2291A-Legacy-Start-Unknown-V4.1.cpp').read_text(encoding='utf-8')
    main = main.replace('bool exchangeBlocks(int l,', 'int moveCounter;\nbool exchangeBlocks(int l,')
    main = main.replace('    cur.cost = newCost;', '    ++moveCounter;\n    cur.cost = newCost;')
    code = (here / 'replicas.hpp').read_text(encoding='utf-8')
    main = main[:main.index('// 三段沿用同一条退火轨迹')] + main[main.index('} // namespace pivot'):]
    main = main.replace('void optimizeRoute() {', code + '\nvoid optimizeRoute() {')
    start = main.index('    cur = best;', main.index('void optimizeRoute() {'))
    end = main.index('    circuits::search(', start)
    return main[:start] + '    replicas::search(start, end);\n' + main[end:]


if __name__ == '__main__':
    source = assemble()
    with Path(sys.argv[1]).open('x', encoding='utf-8') as out:
        out.write(source)
