// 将一段分成两条保序队列，按温度从所有合法交错中抽样，而非只取最好的一条。
namespace interleave {
constexpr int K = 161;
double f[K][K][2], addLog[4097], logistic[16384];
bool ready;
struct Queue {
    int item[K], low[K], high[K], size;
    ll output[K];
};
void resample(double temperature) {
    if (cur.cost > budget || temperature < 1e-14 || cur.quality == 0) return;
    if (!ready) {
        for (int i = 0; i <= 4096; ++i) addLog[i] = log1p(exp(-i / 256.));
        for (int i = 0; i < 16384; ++i) logistic[i] = log((i + 0.5) / (16383.5 - i));
        ready = true;
    }
    int width = min(n, 34 + rnd(127));
    int start = 1 + rnd(n - width + 1), finish = start + width - 1;
    Queue q[2]{};
    int index[N], side[N];
    int bit = 0, rule = rnd(5), gap = 3 + rnd(5);
    int cut = start + rnd(width);
    for (int p = start; p <= finish; ++p) {
        int x = cur.a[p];
        if (rule == 0) bit = p >= cut;
        if (rule == 1) bit = rnd(2);
        if (rule == 2) bit = !rnd(gap);
        if (rule == 3 && rnd(gap) == 0) bit ^= 1;
        if (rule == 4) {
            bit = !rnd(gap);
            for (int y : pred[x]) if (pos[y] >= start && side[y]) bit = 1;
        }
        side[x] = bit;
        auto &b = q[bit];
        int i = index[x] = ++b.size;
        b.item[i] = x;
        b.output[i] = b.output[i - 1] + len[x];
        b.low[i] = max(0, lo[x] - start + 1 - i);
        b.high[i] = hi[x] - start + 1 - i;
        for (int y : pred[x])
            if (pos[y] >= start && side[y] != bit) b.low[i] = max(b.low[i], index[y]);
    }
    const auto &a = q[0];
    const auto &b = q[1];
    if (!a.size || !b.size) return;
    double inv = 1. / temperature;
    double g = inv / cur.quality, risk = 2e-6 * inv, priceUnit = inv / budget;
    auto arc = [&](int x, int y) {
        Edge e = edge[x][y];
        return e.gain * g - e.risk * risk;
    };
    auto combine = [](double u, double v) {
        double d = abs(u - v);
        return max(u, v) + (d >= 16 ? 0. : addLog[int(256 * d + 0.5)]);
    };
    q[0].item[0] = q[1].item[0] = cur.a[start - 1];
    f[0][0][0] = 0;
    f[0][0][1] = -INF;
    for (int i = 0; i <= a.size; ++i) {
        int x = a.item[i];
        for (int j = !i; j <= b.size; ++j) {
            int y = b.item[j];
            double *d = f[i][j];
            d[0] = d[1] = -INF;
            if (i && a.low[i] <= j && j <= a.high[i]) {
                double *v = f[i - 1][j];
                if (max(v[0], v[1]) > -INF / 2)
                    d[0] = combine(v[0] + arc(a.item[i - 1], x), v[1] + arc(y, x))
                           - (a.output[i - 1] + b.output[j]) * price[x] * priceUnit;
            }
            if (j && b.low[j] <= i && i <= b.high[j]) {
                double *v = f[i][j - 1];
                if (max(v[0], v[1]) > -INF / 2)
                    d[1] = combine(v[0] + arc(x, y), v[1] + arc(b.item[j - 1], y))
                           - (a.output[i] + b.output[j - 1]) * price[y] * priceUnit;
            }
        }
    }
    int i = a.size, j = b.size;
    Route s = cur;
    for (int p = finish; p >= start; --p) {
        int t = s.a[p + 1];
        double u = f[i][j][0] + arc(a.item[i], t);
        double v = f[i][j][1] + arc(b.item[j], t);
        if (max(u, v) < -INF / 2) return;
        s.a[p] = (u - v > logistic[rnd(16384)]) ? a.item[i--] : b.item[j--];
    }
    s.measure();
    if (s.cost > budget || s.quality == 0 || s.a == cur.a) return;
    cur = s;
    refresh(start, finish);
    record(cur);
}
} // namespace interleave
