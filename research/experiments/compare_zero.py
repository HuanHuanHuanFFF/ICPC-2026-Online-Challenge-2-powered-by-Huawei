"""Make a local, multi-output ablation from the archived V4.1 submission."""
from pathlib import Path
import sys


def assemble(wide=False):
    src = (Path(__file__).resolve().parents[1] / 'solvers'/'CF2291A-Legacy-Start-Unknown-V4.1.cpp').read_text(encoding='utf-8')
    # Zero temperature alone isn't enough: sample() and relocate() rank with
    # tangents and use INF to accept the selected move. Check its true delta.
    src = src.replace('bool exchangeBlocks(int l,', 'bool climbing;\nbool exchangeBlocks(int l,')
    src = src.replace('    if (delta < 0 &&', '''    if (climbing && (newCost > budget || delta <= 0)) return false;
    if (delta < 0 &&''')
    src = src.replace('        for (int i = 0; i < 256; ++i) {',
                      '''        if (climbing) temp = 0, penalty = -1;
        for (int i = 0; i < 256; ++i) {''')
    src = src.replace('    globalSearch::priceArcs();', '''    auto dump = [](const char *label) {
        cout << label;
        for (int i = 1; i <= n; ++i) cout << ' ' << best.a[i];
        cout << '\\n';
    };
    dump("construct");
    globalSearch::priceArcs();''')
    pre, schedule = src.split('    double end = until(0.69 - open * 0.11);')
    sa, post = schedule.split('    circuits::search(until(0.72 + open * 0.13));')
    _, solve = post.split('void solve() {')
    sa = sa.replace('        cur = trajectory;', '        cur = climbing ? best : trajectory;')
    src = pre + r'''    dump("beam");
    const auto parent = best, lowCost = cheapest;
    const double base = bestValue;
    const auto rng = seed;
    auto reset = [&] {
        cur = best = parent;
        cheapest = lowCost;
        bestValue = base;
        seed = rng;
        start = elapsed();
        timeLimit = start + span;
    };
    auto run = [&](int method) {
        reset();
        climbing = method == 1;
        if (method == 2) {
            // Keep the two DP calls; divide the extra time between both reconnection stages.
            double saEnd = 0.69 - open * 0.11;
            double ratio = (0.72 + open * 0.13 - saEnd) / (1 - saEnd);
            bandDP(best, 5, false);
            circuits::search(until(ratio));
            bandDP(best, 5, false);
            relink::search(timeLimit);
            dump("direct");
            return;
        }
        double end = until(0.69 - open * 0.11);''' + sa + r'''
        dump(climbing ? "climb_raw" : "sa_raw");
        circuits::search(until(0.72 + open * 0.13));
        relink::search(timeLimit);
        dump(climbing ? "climb" : "sa");
    };
    for (int i = 0; i < 3; ++i) run((i + offset) % 3);
}
void solve() {''' + solve
    src = src.replace('void optimizeRoute() {', 'int offset;\nvoid optimizeRoute() {')
    src = src.replace('int main() {', 'int main(int argc, char **argv) {\n    offset = argc > 1 ? atoi(argv[1]) : 0;')
    src = src.replace('        anneal(cheapest,', '        cerr << "budget repair needed\\n";\n        anneal(cheapest,')
    if wide:
        src = src.replace('    for (int i = 0; i < 3; ++i) run((i + offset) % 3);',
                          '    for (int i = 0; i < 2; ++i) run((i + offset) % 2 ? 3 : 0);')
        src = src.replace('        if (method == 2) {', r'''        if (method == 3) {
            double saEnd = 0.69 - open * 0.11;
            double stop = until(saEnd);
            for (int width : {192, 512, 832}) {
                for (bool rev : {false, true}) {
                    if (elapsed() < stop) globalSearch::beam(rev, width, stop);
                }
            }
            dump("wide_raw");
            double ratio = (0.72 + open * 0.13 - saEnd) / (1 - saEnd);
            double circuitEnd = timeLimit - (timeLimit - elapsed()) * (1 - ratio);
            bandDP(best, 5, false);
            circuits::search(circuitEnd);
            bandDP(best, 5, false);
            relink::search(timeLimit);
            dump("wide");
            return;
        }
        if (method == 2) {''')
    return src[:src.index('    const auto &ans = best.cost')] + '    return 0;\n}\n'


if __name__ == '__main__':
    with Path(sys.argv[1]).open('x', encoding='utf-8') as out:
        out.write(assemble('--wide' in sys.argv))
