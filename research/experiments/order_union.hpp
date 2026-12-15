// 父代 A/B 的前缀并集。走一步时选其中一条路径的首个未使用点。
// i,j 记录两条路径最近一次主动选取的位置，最后一个点属于 A 或 B。
namespace orderUnion {
struct Label {
    double score;
    ll cost;
    int parent;
};
struct Node {
    Label f[2];
    ll length;
    int depth;
    unsigned short na, nb;
};
Node grid[N][N];
void combine(const Route &one, const Route &two, bool rev, double multiplier = 1) {
    int a[N]{}, b[N]{}, rankA[N], rankB[N];
    for (int i = 1; i <= n; ++i) {
        a[i] = one.a[rev ? n + 1 - i : i];
        b[i] = two.a[rev ? n + 1 - i : i];
        rankA[a[i]] = rankB[b[i]] = i;
    }
    for (int i = n; i >= 0; --i) {
        for (int j = n; j >= 0; --j) {
            auto &v = grid[i][j];
            v.na = i == n ? 0 : rankB[a[i+1]] > j ? i+1 : grid[i+1][j].na;
            v.nb = j == n ? 0 : rankA[b[j+1]] > i ? j+1 : grid[i][j+1].nb;
            v.f[0].score = v.f[1].score = -INF;
        }
    }
    grid[0][0].f[0] = {0, fixedCost, -1};
    grid[0][0].depth = 0;
    grid[0][0].length = 0;
    double invQuality = 1. / max(1, best.quality);
    double high = -INF;
    int end = -1;
    for (int i = 0; i <= n; ++i) {
        for (int j = 0; j <= n; ++j) {
            const auto &v = grid[i][j];
            if (max(v.f[0].score, v.f[1].score) == -INF) continue;
            if (v.depth == n) {
                for (int d : {0,1}) if (v.f[d].score > high) {
                    high = v.f[d].score;
                    end = 2 * (i * N + j) + d;
                }
                continue;
            }
            int slot = rev ? n - v.depth : v.depth + 1;
            for (int d : {0, 1}) {
                int next = d ? v.nb : v.na;
                if (!next) continue;
                int x = d ? b[next] : a[next];
                if (slot < lo[x] || slot > hi[x]) continue;
                auto &u = d ? grid[i][next] : grid[next][j];
                auto &to = u.f[d];
                ll fee = v.length * (rev ? len[x] : price[x]);
                for (int h : {0,1}) {
                    auto &from = v.f[h];
                    if (from.score == -INF || from.cost + fee > budget) continue;
                    int y = h ? b[j] : a[i];
                    Edge e = rev ? edge[x][y] : edge[y][x];
                    double score = from.score + e.gain * invQuality - e.risk * 2e-6
                                   - multiplier * fee / budget;
                    if (score <= to.score) continue;
                    u.length = v.length + (rev ? price[x] : len[x]);
                    u.depth = v.depth + 1;
                    to = {score, from.cost + fee, 2 * (i * N + j) + h};
                }
            }
        }
    }
    if (end == -1) return;
    Route child;
    for (int k = n; k > 0; --k) {
        int i = end / 2 / N, j = end / 2 % N, d = end % 2;
        child.a[rev ? n + 1 - k : k] = d ? b[j] : a[i];
        end = grid[i][j].f[d].parent;
    }
    child.measure();
    record(child);
}
} // namespace orderUnion
