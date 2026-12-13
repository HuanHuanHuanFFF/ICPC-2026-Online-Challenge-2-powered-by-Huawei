// 固定一个切口，联合采样左右两块的长度。左块每长一格，
// 右块的可行长度上界单调不增，可用一次扫描维护。
namespace pivot {
void sample(int j, int radius, double temp, double penalty) {
    const auto &a = cur.a;
    int u = a[j], v = a[j + 1];
    if (hi[u] == j || lo[v] == j + 1) return;
    double q = 1.0 / max(1, cur.quality);
    const double rate = 1.0 / budget;
    auto w = [&](int x, int y) {
        const auto &e = edge[x][y];
        return e.gain * q - e.risk * 2e-6;
    };
    double top = w(u, v) + temp * globalSearch::gumbel[rnd(16384)];
    int left = 0, right = 0;
    int last = min(n, j + radius);
    double bonus[N];
    const ll free = budget - cur.cost;
    for (int l = j, stop = max(1, j - radius + 1); l >= stop; --l) {
        int x = a[l];
        last = min(last, j + hi[x] - l);
        for (int y : succ[x]) if (pos[y] > j) last = min(last, pos[y] - 1);
        if (last == j || l < lo[v]) break;
        ll o = sumLen[j] - sumLen[l - 1], p = sumPrice[j] - sumPrice[l - 1];
        double shift = w(a[l - 1], v) - w(a[l - 1], x);
        for (int r = j + 1; r <= last; ++r) {
            int y = a[r];
            if (r - (j - l + 1) < lo[y]) {
                last = r - 1;
                break;
            }
            if (l == j) bonus[r] = w(u, a[r + 1]) - w(y, a[r + 1]);
            ll dc = (sumLen[r] - sumLen[j]) * p - (sumPrice[r] - sumPrice[j]) * o;
            if (dc > free && penalty < 0) continue;
            double z = shift + bonus[r] + w(y, x) - dc * rate;
            if (penalty > 0 && (free < 0 || dc > free))
                z -= penalty * rate * (max(0LL, dc - free) - max(0LL, -free));
            z += temp * globalSearch::gumbel[rnd(16384)];
            if (z > top) top = z, left = l, right = r;
        }
    }
    if (left) exchangeBlocks(left, j, j + 1, right, INF, penalty, false);
}

void run(double until, int phase) {
    cur = best;
    refresh(1, n);
    int freq = 3 + min(11, globalSearch::numArcs / (n * 30));
    double warm[] = {0.34, 0.21, 0.14};
    double begin = elapsed();
    for (double t = begin; t < until; t = elapsed()) {
        double progress = (t - begin) / (until - begin);
        double penalty = (progress > 0.86 || phase == 2) ? -1 : 8 + 12 * phase;
        double temp = edgeScale * warm[phase] * exp(-2.1 * progress);
        for (int i = 0; i < 256; ++i) {
            if (!rnd(freq)) {
                int j = 1 + rnd(n - 1);
                int v = rnd(12);
                int r = v == 0 ? 64 : v < 5 ? 26 : 11;
                sample(j, r, temp, penalty);
            } else if (!rnd(12)) globalSearch::relocate(temp, penalty);
            else propose(temp, penalty, false);
        }
    }
}
} // namespace pivot
