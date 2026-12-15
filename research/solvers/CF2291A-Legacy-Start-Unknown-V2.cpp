// CF2291A - Multi-Agent Collaboration Routing
// https://codeforces.com/contest/2291/problem/A
// 标签: 拓扑调度, 模拟退火, 状压 DP
// 先按紧截止区间构造, 再用块交换和限位 DP 优化。始终单独保存合法最优解。
// 小规模枚举 O(n! * n); 大规模限时搜索, 单次提案最坏 O(n+m),
// 一轮带宽 d 的 DP 为 O(n * 4^d * d^2), 空间 O(n^2 + n * 4^d * d), d <= 6。
#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using Timer = chrono::steady_clock;

constexpr int N = 505;
constexpr double INF = 1e100;
const auto startTime = Timer::now();
double elapsed() {
    return chrono::duration<double>(Timer::now() - startTime).count();
}

uint64_t seed = 0x7fe32b81491a35d9ULL;
int rnd(int range) {
    seed ^= seed << 7;
    seed ^= seed >> 9;
    return int(((seed >> 32) * range) >> 32);
}

// 收益、风险记为千分之一单位, 反复增量更新不积累浮点误差。
struct Edge {
    int gain, risk;
} edge[N][N];
int n, qsum, lo[N], hi[N];
ll budget, fixedCost, len[N], price[N];
vector<int> pred[N], succ[N], goodNext[N], goodPrev[N];
bitset<N> before[N], after[N];
double timeLimit, edgeScale, costScale, noise[16384];

struct Route {
    // 0 是首尾哨兵, 与它相连的边权为零。
    array<int, N> a{};
    ll cost = LLONG_MAX;
    int quality = 0, risk = 0;

    void measure() {
        cost = fixedCost;
        quality = qsum;
        risk = 0;
        ll prefix = 0;
        for (int i = 1; i <= n; ++i) {
            int x = a[i];
            cost += prefix * price[x];
            prefix += len[x];
            Edge e = edge[a[i - 1]][x];
            quality += e.gain;
            risk += e.risk;
        }
    }
    double value() const {
        if (quality == 0) return -1e50;
        return log(double(quality)) - cost / double(budget) - 2e-6 * risk;
    }
} cheapest, best, cur;
double bestValue = -INF;

void record(const Route &s) {
    if (s.cost < cheapest.cost) cheapest = s;
    if (s.cost <= budget && s.value() > bestValue) {
        bestValue = s.value();
        best = s;
    }
}

void readInput() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    ll initial, outPrice;
    cin >> n >> initial >> budget;
    auto milli = [] {
        double x;
        cin >> x;
        return int(x * 1000 + 0.5);
    };
    for (int x = 1; x <= n; ++x) {
        qsum += milli();
        cin >> len[x] >> price[x] >> outPrice;
        fixedCost += initial * price[x] + outPrice * len[x];
    }
    for (int x = 1; x <= n; ++x)
        for (int y = 1; y <= n; ++y) edge[x][y].gain = milli();
    for (int x = 1; x <= n; ++x)
        for (int y = 1; y <= n; ++y) edge[x][y].risk = milli();
    int m;
    cin >> m;
    for (int i = 0, u, v; i < m; ++i) {
        cin >> u >> v;
        succ[u].push_back(v);
        pred[v].push_back(u);
    }
    for (int x = 1; x <= n; ++x) cin >> lo[x] >> hi[x];
}

// 小规模直接枚举, 已产生的前缀输出也必须被所有剩余节点读取。
void enumerate(int i, int used, ll prefix, ll cost, ll remainingPrice) {
    if (cost + prefix * remainingPrice > budget) return;
    if (i > n) {
        cur.measure();
        record(cur);
        return;
    }
    for (int x = 1; x <= n; ++x) {
        if ((used >> x & 1) || i < lo[x] || i > hi[x]) continue;
        bool ready = true;
        for (int y : pred[x]) if (!(used >> y & 1)) ready = false;
        if (!ready) continue;
        cur.a[i] = x;
        enumerate(i + 1, used | (1 << x), prefix + len[x],
                  cost + prefix * price[x], remainingPrice - price[x]);
    }
}

void prepare() {
    vector<int> topo;
    int deg[N];
    for (int x = 1; x <= n; ++x) {
        deg[x] = int(pred[x].size());
        if (!deg[x]) topo.push_back(x);
    }
    for (int i = 0; i < n; ++i) {
        int x = topo[i];
        for (int y : succ[x]) {
            before[y] |= before[x];
            before[y].set(x);
            if (!--deg[y]) topo.push_back(y);
        }
    }
    for (int i = n - 1; i >= 0; --i) {
        int x = topo[i];
        for (int y : succ[x]) {
            after[x] |= after[y];
            after[x].set(y);
        }
    }
    // 每个祖先都要在 x 前占用一个位置; 反向对后代做同样的收紧。
    for (int rev : {0, 1}) {
        for (int x : topo) {
            vector<int> releases;
            const auto &required = rev ? after[x] : before[x];
            for (int y = 1; y <= n; ++y)
                if (required[y]) releases.push_back(rev ? n + 1 - hi[y] : lo[y]);
            sort(releases.begin(), releases.end());
            int slot = 1;
            for (int t : releases) slot = max(slot, t) + 1;
            if (rev) hi[x] = min(hi[x], n + 1 - slot);
            else lo[x] = max(lo[x], slot);
        }
        reverse(topo.begin(), topo.end());
    }

    // 在典型总收益处线性化 log(Q+G), 为定向搜索准备候选边。
    double base = qsum + 80000.0 * (n - 1);
    auto weight = [base](int x, int y) {
        return edge[x][y].gain / base - 2e-6 * edge[x][y].risk;
    };
    double s = 0, ss = 0, c = 0;
    int count = 0;
    for (int x = 1; x <= n; ++x) {
        for (int y = 1; y <= n; ++y) {
            if (x == y || before[x][y] || hi[x] + 1 < lo[y] || lo[x] + 1 > hi[y]) continue;
            if ((after[x] & before[y]).any()) continue;
            goodNext[x].push_back(y);
            goodPrev[y].push_back(x);
            double w = weight(x, y);
            s += w;
            ss += w * w;
            c += abs(len[x] * price[y] - len[y] * price[x]);
            ++count;
        }
    }
    for (int x = 1; x <= n; ++x) {
        sort(goodNext[x].begin(), goodNext[x].end(),
             [&](int u, int v) { return weight(x, u) > weight(x, v); });
        sort(goodPrev[x].begin(), goodPrev[x].end(),
             [&](int u, int v) { return weight(u, x) > weight(v, x); });
    }
    count = max(1, count);
    costScale = max(1e-15, c / count / budget);
    edgeScale = max(4 * costScale, sqrt(max(0.0, ss / count - (s / count) * (s / count))));
    for (int i = 0; i < 16384; ++i) noise[i] = -log((i + 0.5) / 16384);
}

// 若剩余任务中恰有 t-k+1 个截止于 t 或更早, 本次必须选其中一个。
// 截止时间沿依赖边严格递增, 这样选择不会挤掉后续必须安排的任务。
void construct(bool rev, int mode) {
    int deg[N], release[N], deadline[N], cnt[N]{};
    Route s;
    double base = qsum + 80000.0 * (n - 1);
    for (int x = 1; x <= n; ++x) {
        deg[x] = int((rev ? succ[x] : pred[x]).size());
        release[x] = rev ? n + 1 - hi[x] : lo[x];
        deadline[x] = rev ? n + 1 - lo[x] : hi[x];
        ++cnt[deadline[x]];
    }
    int last = 0;
    for (int k = 1; k <= n; ++k) {
        int t = k, slack = 0;
        for (; t <= n; ++t) {
            slack += 1 - cnt[t];
            if (!slack) break;
        }
        int pick = 0;
        double top = -INF;
        for (int x = 1; x <= n; ++x) {
            if (deg[x] || release[x] > k || deadline[x] > t) continue;
            double ratio = len[x] / double(price[x]);
            double score = (rev ? 1 : -1) * ratio / (5 + ratio);
            if (mode == 1) score = -deadline[x];
            if (mode == 2) score = rev ? x : -x;
            if (mode >= 3) {
                Edge e = rev ? edge[x][last] : edge[last][x];
                score = score * (mode == 3 ? 0.0 : edgeScale * 1.8)
                        + e.gain / base - 2e-6 * e.risk;
            }
            if (score > top || (score == top && deadline[x] < deadline[pick])) {
                top = score;
                pick = x;
            }
        }
        if (!pick) return;
        s.a[rev ? n + 1 - k : k] = last = pick;
        deg[pick] = -1;
        --cnt[deadline[pick]];
        for (int y : (rev ? pred[pick] : succ[pick])) --deg[y];
    }
    s.measure();
    record(s);
}

// 当预算非常紧且 n 不大时, 集合即可确定前缀长度, 能精确求最低费用。
void minimumCost() {
    int full = (1 << n) - 1, need[N]{};
    vector<ll> dp(full + 1, LLONG_MAX);
    vector<int> prefix(full + 1);
    vector<unsigned char> last(full + 1);
    for (int x = 1; x <= n; ++x)
        for (int y : pred[x]) need[x] |= 1 << (y - 1);
    dp[0] = fixedCost;
    for (int mask = 0; mask < full; ++mask) {
        if (dp[mask] > budget) continue;
        int i = __builtin_popcount(mask) + 1;
        for (int bits = full ^ mask; bits; bits &= bits - 1) {
            int x = __builtin_ctz(bits) + 1;
            if (i < lo[x] || i > hi[x] || (need[x] & ~mask)) continue;
            int to = mask | (bits & -bits);
            ll cost = dp[mask] + price[x] * prefix[mask];
            if (cost < dp[to]) {
                dp[to] = cost;
                prefix[to] = int(prefix[mask] + len[x]);
                last[to] = x;
            }
        }
    }
    if (dp[full] > budget) return;
    Route s;
    for (int i = n, mask = full; i; --i) {
        s.a[i] = last[mask];
        mask ^= 1 << (s.a[i] - 1);
    }
    s.measure();
    record(s);
}

int pos[N];
ll sumLen[N], sumPrice[N];
void refresh(int l, int r) {
    for (int i = l; i <= r; ++i) {
        int x = cur.a[i];
        pos[x] = i;
        sumLen[i] = sumLen[i - 1] + len[x];
        sumPrice[i] = sumPrice[i - 1] + price[x];
    }
}

// 允许每个节点在参考排列中偏移至多 d 格。mask 表示窗口中已选节点。
// 额外记录上一个节点, 从而把相邻边权和前缀费用一起计入转移。
void bandDP(Route s, int d, bool costOnly) {
    if (elapsed() >= timeLimit) return;
    const int w = 2 * d + 1, states = (1 << (2 * d)) * w;
    const int initial = (1 << d) - 1;
    vector<int> masks;
    for (int m = 0; m < (1 << (2 * d)); ++m)
        if (__builtin_popcount(m) == d) masks.push_back(m);
    vector<double> dp(states, -INF), ndp(states);
    vector<unsigned char> parent((n + 1) * states);
    dp[initial * w + d] = 0;
    cur = s;
    refresh(1, n);
    double unit = costOnly ? 0 : double(budget) / max(1, s.quality);
    double riskUnit = costOnly ? 0 : 2e-6 * budget;
    for (int i = 1; i <= n; ++i) {
        if ((i & 15) == 0 && elapsed() >= timeLimit) return;
        int l = i - d;
        int allowed = 0, need[13]{};
        double bonus[13][13]{};
        ll lengths[13]{}, prices[13]{};
        for (int t = 0; t < w; ++t) {
            int j = l + t;
            if (j < 1 || j > n) continue;
            int x = s.a[j];
            lengths[t] = len[x];
            prices[t] = price[x];
            if (i < lo[x] || i > hi[x]) continue;
            allowed |= 1 << t;
            for (int y : pred[x]) if (pos[y] >= l) need[t] |= 1 << (pos[y] - l);
            for (int h = 0; h < w; ++h) {
                int k = l - 1 + h;
                if (k < 0 || k > n) continue;
                Edge e = edge[s.a[k]][x];
                bonus[t][h] = unit * e.gain - riskUnit * e.risk;
            }
        }
        fill(ndp.begin(), ndp.end(), -INF);
        for (int m : masks) {
            int choices = allowed & ~m;
            if (!(m & 1)) choices &= 1; // 窗口最左位置即将滑出
            if (!choices) continue;
            ll prefix = sumLen[max(0, l - 1)];
            for (int b = m; b; b &= b - 1) prefix += lengths[__builtin_ctz(b)];
            for (; choices; choices &= choices - 1) {
                int t = __builtin_ctz(choices);
                if (need[t] & ~m) continue;
                int to = ((m | (1 << t)) >> 1) * w + t;
                double top = -INF;
                int from = 0;
                for (int h = 0; h < w; ++h) {
                    double v = dp[m * w + h] + bonus[t][h];
                    if (v > top) top = v, from = h;
                }
                if (top <= -INF / 2) continue;
                // to 中的 t 和右移后的 mask 可唯一恢复当前 m。
                ndp[to] = top - prefix * prices[t];
                parent[i * states + to] = (unsigned char)from;
            }
        }
        dp.swap(ndp);
    }
    int m = initial, h = 0;
    for (int j = 1; j < w; ++j)
        if (dp[m * w + j] > dp[m * w + h]) h = j;
    if (dp[m * w + h] <= -INF / 2) return;
    for (int i = n; i >= 1; --i) {
        int prev = parent[i * states + m * w + h];
        cur.a[i] = s.a[i - d + h];
        m = ((m << 1) | 1) ^ (1 << h);
        h = prev;
    }
    cur.measure();
    record(cur);
}

// A=[l,j], B=[k,r], M 是两块的间隔。把 A M B 换成 B M A。
// M 为空时即相邻块换位, 同时覆盖插入、交换和有向 3-opt。
bool exchangeBlocks(int l, int j, int k, int r, double temp, double penalty, bool costOnly) {
    auto &a = cur.a;
    if (hi[a[j]] < r || lo[a[k]] > l) return false;
    int da = r - j, db = k - l, dm = (r - k) - (j - l);
    ll oa = sumLen[j] - sumLen[l - 1], pa = sumPrice[j] - sumPrice[l - 1];
    ll ob = sumLen[r] - sumLen[k - 1], pb = sumPrice[r] - sumPrice[k - 1];
    ll om = sumLen[k - 1] - sumLen[j], pm = sumPrice[k - 1] - sumPrice[j];
    // 每对换序的块 X,Y 只将 O_X * P_Y 替换成 O_Y * P_X。
    ll dc = ob * (pa + pm) - pb * (oa + om) + om * pa - pm * oa;
    ll newCost = cur.cost + dc;
    if (penalty < 0 && newCost > budget) return false;
    int dg = 0, dr = 0;
    auto change = [&](int x, int y, int u, int v) {
        dg += edge[u][v].gain - edge[x][y].gain;
        dr += edge[u][v].risk - edge[x][y].risk;
    };
    change(a[l - 1], a[l], a[l - 1], a[k]);
    change(a[r], a[r + 1], a[j], a[r + 1]);
    if (k == j + 1) {
        change(a[j], a[k], a[r], a[l]);
    } else {
        change(a[j], a[j + 1], a[r], a[j + 1]);
        change(a[k - 1], a[k], a[k - 1], a[l]);
    }
    double delta = -dc / double(budget);
    if (!costOnly) {
        if (dg) delta += log(double(max(1, cur.quality + dg)) / max(1, cur.quality));
        delta -= 2e-6 * dr;
        if (penalty > 0)
            delta -= penalty * (max(0LL, newCost - budget) - max(0LL, cur.cost - budget)) / budget;
    }
    if (delta < 0 && delta < -temp * noise[rnd(16384)]) return false;

    // 只需检查跨过块边界的依赖。块内相对顺序保持不变。
    for (int i = l; i <= j; ++i) {
        int x = a[i];
        if (i + da > hi[x]) return false;
        if (k > j + 1 || j - l <= r - k)
            for (int y : succ[x]) if (pos[y] > j && pos[y] <= r) return false;
    }
    for (int i = k; i <= r; ++i) {
        int x = a[i];
        if (i - db < lo[x]) return false;
        if (k > j + 1 || j - l > r - k)
            for (int y : pred[x]) if (pos[y] >= l && pos[y] < k) return false;
    }
    if (dm != 0) {
        for (int i = j + 1; i < k; ++i)
            if (i + dm < lo[a[i]] || i + dm > hi[a[i]]) return false;
    }
    int tmp[N];
    int *p = copy(a.begin() + k, a.begin() + r + 1, tmp);
    p = copy(a.begin() + j + 1, a.begin() + k, p);
    p = copy(a.begin() + l, a.begin() + j + 1, p);
    copy(tmp, p, a.begin() + l);
    cur.cost = newCost;
    cur.quality += dg;
    cur.risk += dr;
    refresh(l, r);
    record(cur);
    return true;
}

void propose(double temp, double penalty, bool costOnly) {
    const int i = 1 + rnd(n), x = cur.a[i];
    int l, r, j, k;
    if (!costOnly && rnd(100) < 42) {
        // 直接尝试接上一条高价值边 u -> v。
        bool forward = rnd(2);
        const auto &list = forward ? goodNext[x] : goodPrev[x];
        if (list.empty()) return;
        int y = list[rnd(1 + rnd(min(40, int(list.size()))))];
        int u = forward ? i : pos[y], v = forward ? pos[y] : i;
        if (v == u + 1) return;
        int type = rnd(6);
        if (type < 2 && u < n && v > 1) {
            int a = type == 0 ? u + 1 : v - 1, b = type == 0 ? v : u;
            l = j = min(a, b);
            k = r = max(a, b);
        } else if (u < v) {
            int extra = type < 4 ? 0 : rnd(6);
            if (rnd(2)) {
                l = u + 1;
                j = v - 1;
                r = min(n, v + extra);
            } else {
                l = max(1, u - extra);
                j = u;
                r = v - 1;
            }
            k = j + 1;
        } else {
            l = v;
            r = u;
            j = type == 2 ? l : type == 3 ? r - 1 : l + rnd(r - l);
            k = j + 1;
        }
    } else {
        int reach = rnd(4);
        int radius = reach == 0 ? 4 : reach == 1 ? 20 : n;
        int a = max(lo[x], i - radius), b = min(hi[x], i + radius);
        if (b <= a) return;
        int y = a + rnd(b - a);
        if (y >= i) ++y;
        l = min(i, y);
        r = max(i, y);
        int type = rnd(10);
        if (type <= 2) {
            j = l;
            k = r;
        } else if (type <= 5) {
            j = i == l ? l : r - 1;
            k = j + 1;
        } else if (type <= 7) {
            j = l + rnd(r - l);
            k = j + 1;
        } else {
            int cap = min(6, (r - l + 1) / 2);
            int size = 1 + rnd(cap);
            j = l + size - 1;
            k = r + 1 - (type == 8 ? size : 1 + rnd(cap));
        }
    }
    exchangeBlocks(l, j, k, r, temp, penalty, costOnly);
}

void anneal(Route s, double until, double heat, double penalty, bool costOnly) {
    cur = s;
    refresh(1, n);
    double begin = elapsed();
    for (double now = begin; now < until; now = elapsed()) {
        double progress = (now - begin) / (until - begin);
        double temp = heat * exp(-3.7 * progress);
        for (int it = 0; it < 4096; ++it) {
            propose(temp, penalty, costOnly);
            if (costOnly && best.cost <= budget) return;
        }
    }
}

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

void solve() {
    if (n <= 10) {
        enumerate(1, 0, 0, fixedCost, accumulate(price + 1, price + n + 1, 0LL));
        return;
    }
    timeLimit = min(4.20, 0.40 + 0.034 * n);
    prepare();
    for (int mode = 0; mode < 5; ++mode)
        for (bool rev : {false, true}) construct(rev, mode);
    bool fixed = true;
    for (int x = 1; x <= n; ++x) if (lo[x] < hi[x]) fixed = false;
    if (fixed) return;

    if (best.cost > budget && n <= 20) minimumCost();
    if (best.cost > budget) bandDP(cheapest, 5, true);
    for (int run = 0; best.cost > budget && elapsed() < timeLimit; ++run) {
        anneal(cheapest, min(timeLimit, elapsed() + 0.20),
               costScale * (run % 2 ? 9 : 2), 0, true);
        if (best.cost > budget) bandDP(cheapest, 6, true);
    }
    if (best.cost > budget) return;

    double begin = elapsed();
    // 先大范围搜索, 再从历史最优处多次重热, 最后一轮严格限制预算。
    const double ends[] = {0.36, 0.59, 0.77, 0.90, 1.0};
    const double heat[] = {0.55, 0.36, 0.26, 0.17, 0.095};
    for (int run = 0; run < 5 && elapsed() < timeLimit; ++run) {

        if (run == 4) {
            // 依赖或窗口排除了大部分可能相邻的有向边时，用块重排收尾。
            int arcs = 0;
            for (int x = 1; x <= n; ++x) arcs += int(goodNext[x].size());
            if (2 * arcs < n * (n - 1)) {
                blocks::search(timeLimit);
                break;
            }
        }
        double until = begin + (timeLimit - begin) * ends[run];
        anneal(run == 0 ? cheapest : best, until, edgeScale * heat[run],
               run == 4 ? -1 : 4 + 4 * run, false);
        if (run < 4) bandDP(best, run == 2 ? 6 : 5, false);
    }
}

int main() {
    readInput();
    solve();
    const auto &ans = best.cost <= budget ? best : cheapest;
    for (int i = 1; i <= n; ++i) cout << ans.a[i] << (i == n ? '\n' : ' ');
}
