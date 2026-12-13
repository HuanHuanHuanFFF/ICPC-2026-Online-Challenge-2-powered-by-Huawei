// 固定最左或最右切口，考察不同的中间切口和另一端点。
// 在反向扫描时交换输出长度与价格，所有成对费用保持不变。
namespace anchor {
template<bool rev>
void scan(int l, int radius, double temp, double penalty) {
    auto at = [&](int i) { return cur.a[rev ? n + 1 - i : i]; };
    auto index = [&](int x) { return rev ? n + 1 - pos[x] : pos[x]; };
    auto low = [&](int x) { return rev ? n + 1 - hi[x] : lo[x]; };
    auto high = [&](int x) { return rev ? n + 1 - lo[x] : hi[x]; };
    double q = 1.0 / max(1, cur.quality);
    auto arc = [&](int x, int y) {
        const auto &e = rev ? edge[y][x] : edge[x][y];
        return e.gain * q - e.risk * 2e-6;
    };
    int v = at(l);
    if (high(v) == l) return;
    int h = min(n, l + radius - 1);
    int x = at(l - 1);
    ll o[66]{}, p[66]{};
    double close[66];
    int earliest[66];
    int jBest = 0, rBest = 0, right = n;
    double threshold = arc(x, v) + temp * globalSearch::gumbel[rnd(16384)];
    ll room = budget - cur.cost;
    for (int i = l; i <= h; ++i) {
        int y = at(i), z = i - l + 1;
        o[z] = o[z - 1] + (rev ? price[y] : len[y]);
        p[z] = p[z - 1] + (rev ? len[y] : price[y]);
        if (i == l) continue;
        close[z] = arc(y, v) - arc(y, at(i + 1));
        int first = n + 1;
        for (int t : (rev ? succ[y] : pred[y])) {
            int u = index(t);
            if (u >= l) first = min(first, u);
        }
        earliest[z] = max(first == n + 1 ? 0 : i - first + 1, low(y) - l + 1);
    }
    for (int j = l; j < h; ++j) {
        int y = at(j), u = at(j + 1);
        right = min(right, high(y) - j);
        if (right <= 0) break;
        if (low(u) > l) continue;
        int a = j - l + 1;
        double base = arc(x, u) - arc(y, u);
        for (int r = j + 1, stop = min(h, j + right); r <= stop; ++r) {
            int b = r - l + 1;
            if (earliest[b] > r - j) break;
            ll dc = o[b] * p[a] - p[b] * o[a];
            if (penalty < 0 && dc > room) continue;
            double score = base + close[b] + arc(y, at(r + 1)) - dc / double(budget);
            if (penalty > 0 && (room < 0 || dc > room))
                score -= penalty * (max(0LL, dc - room) - max(0LL, -room)) / budget;
            score += temp * globalSearch::gumbel[rnd(16384)];
            if (score > threshold) threshold = score, jBest = j, rBest = r;
        }
    }
    if (jBest) {
        if (rev) exchangeBlocks(n + 1 - rBest, n - jBest, n + 1 - jBest, n + 1 - l, INF, penalty, false);
        else exchangeBlocks(l, jBest, jBest + 1, rBest, INF, penalty, false);
    }
}
} // namespace anchor
