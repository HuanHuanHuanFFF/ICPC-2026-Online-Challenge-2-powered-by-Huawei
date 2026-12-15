"""Local V4 experiment. Writes a multi-output benchmark, not a submission."""
from pathlib import Path
import sys


def assemble():
    src = (Path(__file__).resolve().parents[1] / 'solvers'/'CF2291A-Legacy-Start-Unknown-V4.cpp').read_text(encoding='utf-8')
    start = src.index('void run(double until, int phase) {')
    end = src.index('} // namespace pivot', start)
    run = src[start:end]
    # Control for the 2 band-DP calls and the original budget-penalty clock.
    continuous = run.replace('void run(double until, int phase) {',
        '''void segment(double until, int phase, int heat, double from, double to,
             double warmFactor = 1, double decay = 2.1) {''').replace(
        '    cur = best;', '    if (heat == phase) cur = best;').replace(
        'warm[phase] * exp(-2.1 * progress)',
        'warm[heat] * warmFactor * exp(-decay * ((t - from) / (to - from)))')
    assert 'warmFactor *' in continuous
    src = src[:end] + continuous + src[end:]
    left = src.index('    pivot::run(until(')
    right = src.index('\n}', left)
    src = src[:left] + r'''
    const double f1 = 0.34 - open * 0.06, f2 = 0.56 - open * 0.09;
    const double f3 = 0.69 - open * 0.11, f4 = 0.72 + open * 0.13;
    const double circuitRatio = (f4 - f3) / (1 - f3);
    struct Fork {
        Route saved = best, cheap = cheapest;
        double value = bestValue;
        uint64_t randomState = seed;
        void restore(double remaining) const {
            best = saved;
            cheapest = cheap;
            bestValue = value;
            seed = randomState;
            timeLimit = elapsed() + remaining;
        }
    };
    auto dump = [&](const char *name) {
        cout << name;
        for (int i = 1; i <= n; ++i) cout << ' ' << best.a[i];
        cout << '\n';
    };
    auto finish = [&](double fraction, const char *name) {
        circuits::search(timeLimit - span * (1 - fraction) * (1 - circuitRatio));
        relink::search(timeLimit);
        dump(name);
    };
    auto keepTrajectory = [&] {
        Route state = cur;
        bandDP(best, 5, false);
        cur = state;
    };
    // All arms start with the same assignment, beam results, RNG and remaining time.
    Fork initial;
    start = elapsed();
    timeLimit = start + span;
    pivot::run(until(f1), 0);
    bandDP(best, 5, false);
    Fork first;
    double afterFirst = timeLimit - elapsed();
    pivot::run(until(f2), 1);
    bandDP(best, 5, false);
    Fork second;
    double afterSecond = timeLimit - elapsed();
    pivot::run(until(f3), 2);
    Fork third;
    circuits::search(until(f4));
    Fork joined;
    relink::search(timeLimit);
    dump("three");
    best = first.saved; dump("p1");
    best = second.saved; dump("p2");
    best = third.saved; dump("p3");
    best = joined.saved; dump("joined");

    // Shorten annealing and give the remaining time to the two reconnection stages.
    second.restore(afterSecond);
    finish(f2, "short2");
    first.restore(afterFirst);
    bandDP(best, 5, false);
    finish(f1, "short1");

    // Merge the last two anneals. Keep the first anneal and its DP bit-identical.
    auto two = [&](double heat, const char *label) {
        first.restore(afterFirst);
        start = timeLimit - span;
        double reheat = elapsed();
        pivot::segment(until(f2), 1, 1, reheat, until(f3), heat / 0.21);
        keepTrajectory();
        pivot::segment(until(f3), 2, 1, reheat, until(f3), heat / 0.21);
        finish(f3, label);
    };
    two(0.21, "two");
    two(0.30, "hot2");

    // One uninterrupted cooling curve. DP is still evaluated at both checkpoints.
    auto single = [&](double factor, double decay, const char *label) {
        initial.restore(span);
        start = timeLimit - span;
        pivot::segment(until(f1), 0, 0, start, until(f3), factor, decay);
        keepTrajectory();
        pivot::segment(until(f2), 1, 0, start, until(f3), factor, decay);
        keepTrajectory();
        pivot::segment(until(f3), 2, 0, start, until(f3), factor, decay);
        finish(f3, label);
    };
    single(1, 2.1, "one");
    single(0.21 / 0.34, 2.1, "cool");
    single(0.45 / 0.34, 2.1, "hot1");
    // Run the three-phase control again to estimate trajectory noise.
    initial.restore(span);
    start = timeLimit - span;
    pivot::run(until(f1), 0);
    bandDP(best, 5, false);
    pivot::run(until(f2), 1);
    bandDP(best, 5, false);
    pivot::run(until(f3), 2);
    finish(f3, "repeat");''' + src[right:]
    return src[:src.index('    const auto &ans = best.cost')] + '    return 0;\n}\n'


if __name__ == '__main__':
    with Path(sys.argv[1]).open('x', encoding='utf-8') as out:
        out.write(assemble())
