// CF2291A - Multi-Agent Collaboration Routing - V3
// https://codeforces.com/contest/2291/problem/A
// 标签: 指派对偶、拓扑束搜索、整块重插、模拟退火
// 对偶价格引导前缀构造；精确核算逆序费用；按当前收益采样整块落点。
// 指派 O(n^3)，束宽 W 的构造 O(W*n*(n+log W)+W*m)，退火限时。
// 空间 O(n^2 + W*n + n*d*4^d)，d <= 6；n <= 10 时枚举。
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


#include <algorithm>
#include <limits>
#include <stdexcept>
#include <utility>
#include <vector>

struct AssignmentDual {
    std::vector<double> u, v;
};

// 方阵最小权指派。行列从 0 起，禁边用正无穷。返回目标值、每列匹配的行。
template<class Cost>
std::pair<double, std::vector<int>> minAssignment(int size, Cost cost, AssignmentDual *dual = nullptr) {
    const double inf = std::numeric_limits<double>::infinity();
    const int root = size;
    std::vector<double> u(size + 1), v(size + 1), dist(size);
    std::vector<int> row(size + 1, -1), from(size);
    std::vector<char> used(size + 1);
    for (int i = 0; i < size; ++i) {
        row[root] = i;
        int j = root;
        std::fill(dist.begin(), dist.end(), inf);
        std::fill(used.begin(), used.end(), false);
        do {
            int x = row[j], to = -1;
            double step = inf;
            used[j] = true;
            for (int y = 0; y < size; ++y) if (!used[y]) {
                double d = cost(x, y) - u[x] - v[y];
                if (d < dist[y]) dist[y] = d, from[y] = j;
                if (dist[y] < step) step = dist[y], to = y;
            }
            if (to == -1) throw std::runtime_error("no matching");
            for (int y = 0; y <= root; ++y) {
                if (used[y]) u[row[y]] += step, v[y] -= step;
                else dist[y] -= step;
            }
            j = to;
        } while (row[j] != -1);
        while (j != root) {
            row[j] = row[from[j]];
            j = from[j];
        }
    }
    row.pop_back();
    double value = -v[root];
    if (dual) {
        u.pop_back();
        v.pop_back();
        *dual = {std::move(u), std::move(v)};
    }
    return {value, std::move(row)};
}

// CF2291A V3: 插入 V1 的 solve() 前。对偶定价 + 双向束搜索 + 整块重插。
namespace globalSearch {
double loss[N][N], charge[N][N], gumbel[16384];
ll inversion[N][N], allowance;
int numArcs;
uint64_t fingerprint[N];

// 按 O/p 排序。把 x 放在第 k 个切口产生的额外费用可以从前缀和精确计算。
// 对 i,j 合成一个大任务时，最好的切口是它们合并后的 Smith 秩。
void priceArcs() {
    vector<int> ids(n);
    iota(ids.begin(), ids.end(), 1);
    sort(ids.begin(), ids.end(), [](int x, int y) {
        return len[x] * price[y] < len[y] * price[x];
    });
    ll L[N]{}, P[N]{}, atHome[N]{};
    for (int k = 1; k <= n; ++k) {
        int x = ids[k - 1];
        L[k] = L[k - 1] + len[x];
        P[k] = P[k - 1] + price[x];
    }
    auto cut = [&](int x, int k) {
        return price[x] * L[k] + len[x] * (P[n] - P[k]);
    };
    allowance = budget - fixedCost;
    uint64_t key = 3141592653ULL;
    for (int x = 1; x <= n; ++x) {
        atHome[ids[x - 1]] = cut(ids[x - 1], x);
        numArcs += int(goodNext[x].size());
        key += 0x9e3779b97f4a7c15ULL;
        uint64_t h = (key ^ (key >> 30)) * 0xbf58476d1ce4e5b9ULL;
        h = (h ^ (h >> 27)) * 0x94d049bb133111ebULL;
        fingerprint[x] = h ^ (h >> 31);
        for (int y = 1; y < x; ++y) {
            ll xy = len[x] * price[y], yx = len[y] * price[x];
            if (before[y][x] || hi[x] <= lo[y]) allowance -= xy;
            else if (before[x][y] || hi[y] <= lo[x]) allowance -= yx;
            else {
                allowance -= min(xy, yx);
                inversion[x][y] = max(0LL, xy - yx);
                inversion[y][x] = max(0LL, yx - xy);
            }
        }
    }
    // 费用分摊只用于候选排序。先后关系越强，越少依赖自由排序模型。
    double factor = 0.25 * sqrt(double(numArcs) / n / (n - 1)) / budget;
    double D = 0.55 * best.quality + 0.45 * (qsum + 90000.0 * (n - 1));
    for (int x = 0; x <= n; ++x) fill(loss[x], loss[x] + n + 1, INF);
    for (int x = 1; x <= n; ++x) {
        if (lo[x] == 1) loss[0][x] = charge[0][x] = factor * (cut(x, 0) - atHome[x]);
        if (hi[x] == n) loss[x][0] = charge[x][0] = factor * (cut(x, n) - atHome[x]);
        for (int y : goodNext[x]) {
            ll o = len[x] + len[y], p = price[x] + price[y];
            int left = 0, right = n;
            while (left < right) {
                int mid = (left + right) >> 1, z = ids[mid];
                if (len[z] * p < o * price[z]) left = mid + 1;
                else right = mid;
            }
            ll direct = max(0LL, len[x] * price[y] - len[y] * price[x]);
            ll diff = cut(x, left) - atHome[x] + cut(y, left) - atHome[y];
            charge[x][y] = factor * (2 * direct + diff);
            loss[x][y] = charge[x][y] + 2e-6 * edge[x][y].risk - edge[x][y].gain / D;
        }
    }
    AssignmentDual dual;
    minAssignment(n + 1, [&](int x, int y) { return loss[x][y]; }, &dual);
    for (int x = 0; x <= n; ++x)
        for (int y = 0; y <= n; ++y)
            loss[x][y] -= dual.u[x] + dual.v[y];
    auto weight = [&](int x, int y) {
        return loss[x][y] + 0.30 * (2e-6 * edge[x][y].risk - edge[x][y].gain / D);
    };
    for (int x = 1; x <= n; ++x) {
        sort(goodNext[x].begin(), goodNext[x].end(),
             [&](int u, int v) { return weight(x, u) < weight(x, v); });
        sort(goodPrev[x].begin(), goodPrev[x].end(),
             [&](int u, int v) { return weight(u, x) < weight(v, x); });
    }
    for (int i = 0; i < 16384; ++i) gumbel[i] = -log(noise[i]);
}

struct Prefix {
    short degree[N], count[N], order[N];
    ll pay[N], slack;
    double regret;
    uint64_t hash;
};
struct Child {
    int parent, x;
    double regret;
    uint64_t hash;
};

// 选 x 时一次性结清它与全部剩余任务的逆序费。未结清部分非负。
// 束宽截断和同 (集合,末点) 的标签合并都是启发式，最后按原式复评。
void beam(bool rev, int width, double until) {
    if (elapsed() >= until) return;
    vector<Prefix> states(width), next(width);
    vector<Child> pool;
    pool.reserve(width * 5);
    int release[N], due[N];
    Prefix &root = states.front();
    root.slack = allowance;
    auto pairFee = [&](int x, int y) { return rev ? inversion[y][x] : inversion[x][y]; };
    for (int x = 1; x <= n; ++x) {
        release[x] = rev ? n + 1 - hi[x] : lo[x];
        due[x] = rev ? n + 1 - lo[x] : hi[x];
        ++root.count[due[x]];
        root.degree[x] = short((rev ? succ[x] : pred[x]).size());
        for (int y = 1; y <= n; ++y) root.pay[x] += pairFee(x, y);
    }
    int live = 1;
    uint64_t seen[1024]{};
    int epoch[1024]{};
    for (int step = 1; step <= n; ++step) {
        if ((step & 7) == 0 && elapsed() >= until) return;
        pool.clear();
        for (int id = 0; id < live; ++id) {
            const Prefix &s = states[id];
            int t = step, freeSlots = 0;
            for (; t <= n; ++t) {
                freeSlots += 1 - s.count[t];
                if (freeSlots == 0) break;
            }
            int last = s.order[step - 1];
            Child choices[6];
            int size = 0;
            for (int x = 1; x <= n; ++x) {
                if (s.degree[x] || release[x] > step || due[x] > t || s.pay[x] > s.slack) continue;
                int i = rev ? x : last, j = rev ? last : x;
                if (loss[i][j] > 1e20) continue;
                double regret = s.regret + loss[i][j] - charge[i][j] + double(s.pay[x]) / budget;
                if (size == 5 && regret >= choices[4].regret) continue;
                int k = size;
                while (k && choices[k - 1].regret > regret) {
                    choices[k] = choices[k - 1];
                    --k;
                }
                choices[k] = {id, x, regret, s.hash ^ fingerprint[x]};
                size = min(5, size + 1);
            }
            pool.insert(pool.end(), choices, choices + size);
        }
        if (pool.empty()) return;
        sort(pool.begin(), pool.end(), [](const Child &a, const Child &b) {
            return a.regret < b.regret;
        });
        int cnt = 0;
        for (const auto &c : pool) {
            int x = c.x;
            uint64_t h = c.hash + 0xc6a4a7935bd1e995ULL * x;
            int slot = int(h & 1023);
            while (epoch[slot] == step && seen[slot] != h) slot = (slot + 1) & 1023;
            if (epoch[slot] == step) continue;
            epoch[slot] = step;
            seen[slot] = h;
            Prefix &s = next[cnt++];
            s = states[c.parent];
            s.order[step] = short(x);
            s.hash = c.hash;
            s.regret = c.regret;
            s.slack -= s.pay[x];
            --s.count[due[x]];
            s.degree[x] = -1;
            for (int y : (rev ? pred[x] : succ[x])) --s.degree[y];
            for (int y = 1; y <= n; ++y) s.pay[y] -= pairFee(y, x);
            if (cnt == width) break;
        }
        live = cnt;
        states.swap(next);
    }
    for (int i = 0; i < live; ++i) {
        Route s;
        for (int k = 1; k <= n; ++k) s.a[rev ? n + 1 - k : k] = states[i].order[k];
        s.measure();
        record(s);
    }
}

// 选块后同时考察所有合法插入位置，以 Gumbel-max 采样。一个方向出现
// 首个越窗或跨依赖的任务时，所有更远的插入都必然不合法。
void relocate(double temp, double penalty) {
    auto &a = cur.a;
    int l = 1 + rnd(n), size = 1;
    int kind = rnd(10);
    if (kind < 4) size += rnd(kind < 2 ? 4 : 13);
    if (kind == 4 && l > 1) {
        const auto &v = goodNext[a[l - 1]];
        if (!v.empty()) {
            int y = pos[v[rnd(min(12, int(v.size())))]];
            if (y > l && y - l <= 45) size = y - l;
        }
    }
    if (kind >= 7) {
        for (int i = 0; i < 3; ++i) {
            int y = 1 + rnd(n);
            if (loss[a[y - 1]][a[y]] + loss[a[y]][a[y + 1]]
                > loss[a[l - 1]][a[l]] + loss[a[l]][a[l + 1]]) l = y;
        }
    }
    int r = min(n, l + size - 1);
    size = r - l + 1;
    int left = 1 - l, right = n - r;
    for (int k = l; k <= r; ++k) {
        left = max(left, lo[a[k]] - k);
        right = min(right, hi[a[k]] - k);
    }
    if (!left && !right) return;
    ll o = sumLen[r] - sumLen[l - 1], p = sumPrice[r] - sumPrice[l - 1];
    double invQ = 1.0 / max(1, cur.quality);
    auto w = [&](int u, int v) {
        return edge[u][v].gain * invQ - edge[u][v].risk * 2e-6;
    };
    double common = w(a[l - 1], a[r + 1]) - w(a[l - 1], a[l]) - w(a[r], a[r + 1]);
    double top = temp * gumbel[rnd(16384)];
    int gap = l - 1;
    auto test = [&](int i, ll dc) {
        if (penalty < 0 && cur.cost + dc > budget) return;
        int x = a[i], y = a[i + 1];
        double z = common + w(x, a[l]) + w(a[r], y) - w(x, y) - dc / double(budget);
        if (penalty > 0)
            z -= penalty * (max(0LL, cur.cost + dc - budget) - max(0LL, cur.cost - budget)) / budget;
        z += temp * gumbel[rnd(16384)];
        if (z > top) top = z, gap = i;
    };
    for (int i = r + 1; i <= r + right; ++i) {
        if (i - size < lo[a[i]]) break;
        bool blocked = false;
        for (int x : pred[a[i]]) if (l <= pos[x] && pos[x] <= r) { blocked = true; break; }
        if (blocked) break;
        test(i, (sumLen[i] - sumLen[r]) * p - (sumPrice[i] - sumPrice[r]) * o);
    }
    for (int i = l - 1; i >= l + left; --i) {
        if (i + size > hi[a[i]]) break;
        bool blocked = false;
        for (int x : succ[a[i]]) if (l <= pos[x] && pos[x] <= r) { blocked = true; break; }
        if (blocked) break;
        test(i - 1, (sumPrice[l - 1] - sumPrice[i - 1]) * o - (sumLen[l - 1] - sumLen[i - 1]) * p);
    }
    if (gap < l - 1) exchangeBlocks(gap + 1, l - 1, l, r, INF, penalty, false);
    if (gap > r) exchangeBlocks(l, r, r + 1, gap, INF, penalty, false);
}

void optimize() {
    double start = elapsed(), available = timeLimit - start;
    if (available < 0.1) return;
    priceArcs();
    beam(false, 56, start + 0.055 * available);
    beam(true, 56, start + 0.11 * available);
    Route initial = best;
    start = elapsed();
    const double ends[] = {0.35, 0.61, 0.83, 1};
    const double heat[] = {0.33, 0.28, 0.17, 0.105};
    int frequency = 7 + numArcs / (n * 14);
    for (int run = 0; run < 4 && elapsed() < timeLimit; ++run) {
        cur = run == 1 ? cheapest : best;
        if (run == 1 && cur.cost > budget) cur = initial;
        refresh(1, n);
        double begin = elapsed(), end = start + (timeLimit - start) * ends[run];
        double penalty = run == 3 ? -1 : 6 + 6 * run;
        for (double now = begin; now < end; now = elapsed()) {
            double progress = (now - begin) / (end - begin);
            double temp = edgeScale * heat[run] * exp(-2.65 * progress);
            for (int i = 0; i < 1024; ++i) {
                if (rnd(frequency) == 0) relocate(temp, penalty);
                else propose(temp, penalty, false);
            }
        }
        if (run < 3) bandDP(best, 5, false);
    }
}
} // namespace globalSearch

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

    globalSearch::optimize();
}

int main() {
    readInput();
    solve();
    const auto &ans = best.cost <= budget ? best : cheapest;
    for (int i = 1; i <= n; ++i) cout << ans.a[i] << (i == n ? '\n' : ' ');
}
