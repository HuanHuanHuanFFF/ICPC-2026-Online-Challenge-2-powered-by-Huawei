"""Assemble the budget-price and resource recombination solver from V5."""
from pathlib import Path
import sys


def assemble():
    here = Path(__file__).resolve().parent
    src = (here.parent/'solvers'/'CF2291A-Legacy-Start-Unknown-V5.cpp').read_text(encoding='utf-8')
    src = src.replace('Routing - V5', 'Routing - V6')
    src = src.replace('// 标签：', '// 标签：自适应预算定价、跨区间资源分配、')
    src = src.replace('int moved;\n', '''int moved;
double multiplierCost = 1;
bool binding = false;
vector<Route> pool;
''')
    src = src.replace('double delta = -dc / double(budget);',
                      'double delta = -dc * multiplierCost / budget;')
    src = src.replace(' - w(x, y) - dc / double(budget);',
                      ' - w(x, y) - multiplierCost * dc / budget;')
    src = src.replace('w(y, x) - dc * rate;', 'w(y, x) - dc * (multiplierCost * rate);')
    src = src.replace('        samples += 256;', '''        if (binding) {
            // 在费用限制附近往返，保存不同费用下的完整结构，最后统一结算。
            static double nextSave = 0.24;
            static int tick;
            if (t0 >= nextSave && pool.size() < 10) {
                pool.push_back(cur);
                nextSave += 0.085;
            }
            if (t0 < 0.84) {
                if ((tick++ & 3) == 0) {
                    double distance = (cur.cost - budget) / double(max(1LL, budget - cheapest.cost));
                    multiplierCost = clamp(multiplierCost * exp(clamp(0.42 * distance, -0.12, 0.12)),
                                           1., 512.);
                }
                penalty = 0.35 * multiplierCost;
            } else {
                penalty = -1;
                multiplierCost = 1;
                if (cur.cost > budget) {
                    cur = best;
                    refresh(1, n);
                }
            }
        }
        samples += 256;''')
    src = src.replace('void optimizeRoute() {',(here/'forest.hpp').read_text(encoding='utf-8')+
                      '\nvoid optimizeRoute() {')
    src = src.replace('    double end = until(0.69 - open * 0.11);',
                      '''    binding = (best.cost > 0.984 * budget || cheapest.cost > 0.96 * budget);
    if (binding) {
        pool.push_back(cheapest);
        pool.push_back(best);
        multiplierCost = clamp(0.08 * budget / max(1LL, budget - cheapest.cost), 1., 128.);
    }
    double end = until(0.69 - open * 0.11);''')
    src = src.replace('    circuits::search(until(0.72 + open * 0.13));', '''    multiplierCost = 1;
    if (binding) {
        double stop = min(timeLimit, end + 0.10 * span);
        pool.push_back(best);
        forest::combine(best, pool, 100, stop);
        for (int i = int(pool.size()) - 2; i >= 0 && elapsed() < stop; i -= 2)
            forest::combine(pool[i], pool, 64, stop);
    }
    circuits::search(until(0.72 + open * 0.13));''')
    return src


if __name__ == '__main__':
    source = assemble()
    with Path(sys.argv[1]).open('x', encoding='utf-8') as out:
        out.write(source)
