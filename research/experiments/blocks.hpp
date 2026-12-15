// CF2291A. 实验组件，接在 V1 的 solve() 前，使用 V1 的原始评分与合法解池。
// 每轮固定 b<=11 个块的内部顺序，DP 重排块；O(m+n+b^2*2^b) 时间。
namespace blocks {
constexpr int K = 11, M = 1 << K;
constexpr ll impossible = 1LL << 60;
struct Piece {
    int first, last, l, r, count, needs;
    ll output, weight;
};
struct Label {
    ll spent;
    double score;
    int parent;
};
Label dp[M][K];
ll tail[M], output[M];
int possible[M], taken[M];

void optimize(int l, int r, int count, int *cuts) {
    Piece block[K]{};
    int owner[N];
    fill(owner, owner + n + 1, -1);
    const auto &a = best.a;
    ll oldCost = 0, prefix = 0;
    for (int b = 0; b < count; ++b) {
        auto &t = block[b];
        t.l = 1;
        t.r = n;
        t.count = cuts[b + 1] - cuts[b];
        t.first = a[cuts[b]];
        t.last = a[cuts[b + 1] - 1];
        for (int i = cuts[b]; i < cuts[b + 1]; ++i) {
            int x = a[i];
            owner[x] = b;
            t.l = max(t.l, lo[x] - (i - cuts[b]));
            t.r = min(t.r, hi[x] - (i - cuts[b]));
            t.output += len[x];
            t.weight += price[x];
            for (int y : pred[x])
                if (owner[y] >= 0 && owner[y] != b) t.needs |= 1 << owner[y];
        }
        oldCost += prefix * t.weight;
        prefix += t.output;
    }
    // 区间外、块内、跨区间的费用均不变。只算当前区间块与块间的费用。
    const ll cap = budget - best.cost + oldCost;
    const int full = (1 << count) - 1;
    for (int m = 1; m <= full; ++m) {
        auto &t = block[__builtin_ctz(m)];
        taken[m] = taken[m & (m - 1)] + t.count;
        output[m] = output[m & (m - 1)] + t.output;
    }
    tail[full] = 0;
    for (int m = full - 1; m >= 0; --m) {
        int start = l + taken[m];
        ll low = impossible;
        int valid = 0;
        for (int s = full ^ m; s; s &= s - 1) {
            int b = __builtin_ctz(s), next = m | (1 << b);
            auto &t = block[b];
            if ((t.needs & ~m) || start < t.l || start > t.r || tail[next] > cap) continue;
            ll cost = output[m] * t.weight + tail[next];
            if (cost > cap) continue;
            low = min(low, cost);
            valid |= 1 << b;
        }
        possible[m] = valid;
        tail[m] = low;
    }
    // 切线只用于优化候选。每种末块留一个满足精确最低补全费用的前缀。
    const double D = max(1, best.quality);
    auto arc = [&](int x, int y) {
        const auto &e = edge[x][y];
        return e.gain - D * (2e-6 * e.risk);
    };
    double link[K][K];
    for (int i = 0; i < count; ++i)
        for (int j = 0; j < count; ++j)
            link[i][j] = arc(block[i].last, block[j].first);
    // (m|{b}, b) 只会从同一个 m 转移来，无需清空整个 dp。
    int ends[M]{};
    for (int m = 0; m < full; ++m) {
        if (m && !ends[m]) continue;
        for (int s = possible[m]; s; s &= s - 1) {
            int b = __builtin_ctz(s), next = m | (1 << b);
            auto &res = dp[next][b];
            if (m == 0) {
                res = {0, arc(a[l - 1], block[b].first), -1};
            } else {
                ll dc = output[m] * block[b].weight;
                ll available = cap - tail[next] - dc;
                res.score = -INF;
                for (int prev = ends[m]; prev; prev &= prev - 1) {
                    int h = __builtin_ctz(prev);
                    auto &from = dp[m][h];
                    if (from.spent > available) continue;
                    double score = from.score + link[h][b];
                    if (score > res.score) res = {from.spent + dc, score, h};
                }
                if (res.score == -INF) continue;
                res.score -= D * dc / budget;
            }
            ends[next] |= 1 << b;
        }
    }
    // 保留未改动的参考排列，复评每一种末块对应的真目标，包括右边界。
    Route initial = best;
    for (int options = ends[full]; options; options &= options - 1) {
        Route cand = initial;
        int m = full, b = __builtin_ctz(options), at = r;
        while (m) {
            for (int i = cuts[b + 1] - 1; i >= cuts[b]; --i)
                cand.a[at--] = initial.a[i];
            int prev = dp[m][b].parent;
            m ^= 1 << b;
            b = prev;
        }
        cand.measure();
        record(cand);
    }
}

void search(double until) {
    for (int t = 0; elapsed() < until; ++t) {
        int b = min(n, 9 + rnd(3));
        int size = min(n, b + (t % 4 == 0 ? 0 : rnd(t % 4 == 1 ? 12 : 60)));
        int l = 1 + rnd(n - size + 1), r = l + size - 1;
        int cuts[K + 1];
        cuts[0] = l;
        cuts[b] = r + 1;
        bool used[N]{};
        // 一半切口随机，另一半用小型锦标赛优先拆弱边。
        auto weak = [&](int j) {
            const auto &e = edge[best.a[j - 1]][best.a[j]];
            return e.gain - (2e-6 * best.quality) * e.risk;
        };
        for (int j = 1; j < b; ++j) {
            int p;
            do p = l + 1 + rnd(size - 1); while (used[p]);
            if (j % 2) {
                for (int h = 0; h < 4; ++h) {
                    int y = l + 1 + rnd(size - 1);
                    if (!used[y] && weak(y) < weak(p)) p = y;
                }
            }
            used[p] = true;
        }
        int j = 1;
        for (int p = l + 1; p <= r; ++p) if (used[p]) cuts[j++] = p;
        optimize(l, r, b, cuts);
    }
}
} // namespace blocks
