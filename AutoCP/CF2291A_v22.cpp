// CF2291A - Multi-Agent Collaboration Routing - V22
// https://codeforces.com/contest/2291/problem/A
// 标签：偏序链覆盖、双链投影、束搜索、模拟退火、稀疏槽位 DP
// 先看 solve() 如何找到预算内的排列，再看 optimizeRoute() 如何分配剩余时间。
// V22 在首解阶段加入 front13::rescue()，跨过暂时固定的任务联合重排自由槽。
// 指派和链覆盖 O(n^3)，双链投影共 O(n^2)。局部搜索按剩余时间截断。

#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using Timer = chrono::steady_clock;

constexpr int N = 505;
constexpr double INF = 1e100;
const auto startTime = Timer::now();

double elapsed() { return chrono::duration<double>(Timer::now() - startTime).count(); }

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

// cheapest 只比较费用，可能仍然超支。best 保存预算内原分最高的排列。
void record(const Route &s) {
    if (s.cost < cheapest.cost) cheapest = s;
    if (s.cost <= budget && s.value() > bestValue) {
        bestValue = s.value();
        best = s;
    }
}

// 题面实数均为非负、至多三位小数。按千分之一读入，直接跳过 ASCII 空白。
namespace input {
constexpr int bufferSize = 65536;
unsigned char buf[bufferSize];
int position, available;

inline int get() {
    if (position == available) {
        available = int(fread(buf, 1, bufferSize, stdin));
        position = 0;
        if (!available) return -1;
    }
    return buf[position++];
}

template <bool decimal = false> ll number() {
    int c;
    do c = get();
    while (c >= 0 && c <= 32);
    ll x = 0;
    while (c >= '0' && c <= '9') {
        x = 10 * x + c - '0';
        c = get();
    }
    if constexpr (decimal) {
        int scale = 1000;
        if (c == '.') {
            for (c = get(); c >= '0' && c <= '9'; c = get()) {
                x = 10 * x + c - '0';
                scale /= 10;
            }
        }
        x *= scale;
    }
    return x;
}
} // namespace input

void readInput() {
    using input::number;
    n = int(number());
    ll initial = number();
    budget = number();
    for (int x = 1; x <= n; ++x) {
        qsum += int(number<true>());
        len[x] = number();
        price[x] = number();
        fixedCost += initial * price[x] + number() * len[x];
    }
    for (int x = 1; x <= n; ++x)
        for (int y = 1; y <= n; ++y) edge[x][y].gain = int(number<true>());
    for (int x = 1; x <= n; ++x)
        for (int y = 1; y <= n; ++y) edge[x][y].risk = int(number<true>());
    int m = int(number());
    for (int i = 0; i < m; ++i) {
        int x = int(number()), y = int(number());
        succ[x].push_back(y);
        pred[y].push_back(x);
    }
    for (int x = 1; x <= n; ++x) {
        lo[x] = int(number());
        hi[x] = int(number());
    }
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
        for (int y : pred[x])
            if (!(used >> y & 1)) ready = false;
        if (!ready) continue;
        cur.a[i] = x;
        enumerate(i + 1, used | (1 << x), prefix + len[x], cost + prefix * price[x],
                  remainingPrice - price[x]);
    }
}

bool unrestricted;

void prepare() {
    unrestricted = true;
    for (int x = 1; x <= n; ++x) unrestricted &= lo[x] == 1 && hi[x] == n;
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
            if (rev)
                hi[x] = min(hi[x], n + 1 - slot);
            else
                lo[x] = max(lo[x], slot);
        }
        reverse(topo.begin(), topo.end());
    }

    // 在典型总收益处线性化 log(Q+G), 为定向搜索准备候选边。
    double base = qsum + 80000.0 * (n - 1);
    auto weight = [base](int x, int y) { return edge[x][y].gain / base - 2e-6 * edge[x][y].risk; };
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
                score = score * (mode == 3 ? 0.0 : edgeScale * 1.8) + e.gain / base - 2e-6 * e.risk;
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
            for (int y : pred[x])
                if (pos[y] >= l) need[t] |= 1 << (pos[y] - l);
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
int moved;
// 退火时用 B / λ 调整费用的权重，保存答案仍检查原预算。
double softBudget;
double savedPressure = 1.;
bool flex;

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
    double delta = -dc / softBudget;
    if (!costOnly) {
        if (dg) delta += log(double(max(1, cur.quality + dg)) / max(1, cur.quality));
        delta -= 2e-6 * dr;
        if (penalty > 0)
            delta -= penalty * (max(0LL, newCost - budget) - max(0LL, cur.cost - budget)) / softBudget;
    }
    if (delta < 0 && delta < -temp * noise[rnd(16384)]) return false;

    // 只需检查跨过块边界的依赖。块内相对顺序保持不变。
    for (int i = l; i <= j; ++i) {
        int x = a[i];
        if (i + da > hi[x]) return false;
        if (k > j + 1 || j - l <= r - k)
            for (int y : succ[x])
                if (pos[y] > j && pos[y] <= r) return false;
    }
    for (int i = k; i <= r; ++i) {
        int x = a[i];
        if (i - db < lo[x]) return false;
        if (k > j + 1 || j - l > r - k)
            for (int y : pred[x])
                if (pos[y] >= l && pos[y] < k) return false;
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
    ++moved;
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

struct AssignmentDual {
    std::vector<double> u, v;
};

// 方阵最小权指派。行列从 0 起，禁边用正无穷。返回目标值、每列匹配的行。
template <class Cost>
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
            for (int y = 0; y < size; ++y)
                if (!used[y]) {
                    double d = cost(x, y) - u[x] - v[y];
                    if (d < dist[y]) dist[y] = d, from[y] = j;
                    if (dist[y] < step) step = dist[y], to = y;
                }
            if (to == -1) throw std::runtime_error("no matching");
            for (int y = 0; y <= root; ++y) {
                if (used[y])
                    u[row[y]] += step, v[y] -= step;
                else
                    dist[y] -= step;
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

namespace globalSearch {
double loss[N][N], charge[N][N], gumbel[16384];
int numArcs;
uint64_t fingerprint[N];

// 按 O/p 排序。把 x 放在第 k 个切口产生的额外费用可以从前缀和精确计算。
// 对 i,j 合成一个大任务时，最好的切口是它们合并后的 Smith 秩。
void priceArcs() {
    vector<int> ids(n);
    iota(ids.begin(), ids.end(), 1);
    sort(ids.begin(), ids.end(), [](int x, int y) { return len[x] * price[y] < len[y] * price[x]; });
    ll L[N]{}, P[N]{}, atHome[N]{};
    for (int k = 1; k <= n; ++k) {
        int x = ids[k - 1];
        L[k] = L[k - 1] + len[x];
        P[k] = P[k - 1] + price[x];
    }
    auto cut = [&](int x, int k) { return price[x] * L[k] + len[x] * (P[n] - P[k]); };
    uint64_t key = 3141592653ULL;
    for (int x = 1; x <= n; ++x) {
        atHome[ids[x - 1]] = cut(ids[x - 1], x);
        numArcs += int(goodNext[x].size());
        key += 0x9e3779b97f4a7c15ULL;
        uint64_t h = (key ^ (key >> 30)) * 0xbf58476d1ce4e5b9ULL;
        h = (h ^ (h >> 27)) * 0x94d049bb133111ebULL;
        fingerprint[x] = h ^ (h >> 31);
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
                if (len[z] * p < o * price[z])
                    left = mid + 1;
                else
                    right = mid;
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
        for (int y = 0; y <= n; ++y) loss[x][y] -= dual.u[x] + dual.v[y];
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
            if (loss[a[y - 1]][a[y]] + loss[a[y]][a[y + 1]] > loss[a[l - 1]][a[l]] + loss[a[l]][a[l + 1]])
                l = y;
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
    auto w = [&](int u, int v) { return edge[u][v].gain * invQ - edge[u][v].risk * 2e-6; };
    double common = w(a[l - 1], a[r + 1]) - w(a[l - 1], a[l]) - w(a[r], a[r + 1]);
    double top = temp * gumbel[rnd(16384)];
    int gap = l - 1;
    auto test = [&](int i, ll dc) {
        if (penalty < 0 && cur.cost + dc > budget) return;
        int x = a[i], y = a[i + 1];
        double z = common + w(x, a[l]) + w(a[r], y) - w(x, y) - dc / softBudget;
        if (penalty > 0)
            z -= penalty * (max(0LL, cur.cost + dc - budget) - max(0LL, cur.cost - budget)) / softBudget;
        z += temp * gumbel[rnd(16384)];
        if (z > top) top = z, gap = i;
    };
    for (int i = r + 1; i <= r + right; ++i) {
        if (i - size < lo[a[i]]) break;
        bool blocked = false;
        for (int x : pred[a[i]])
            if (l <= pos[x] && pos[x] <= r) {
                blocked = true;
                break;
            }
        if (blocked) break;
        test(i, (sumLen[i] - sumLen[r]) * p - (sumPrice[i] - sumPrice[r]) * o);
    }
    for (int i = l - 1; i >= l + left; --i) {
        if (i + size > hi[a[i]]) break;
        bool blocked = false;
        for (int x : succ[a[i]])
            if (l <= pos[x] && pos[x] <= r) {
                blocked = true;
                break;
            }
        if (blocked) break;
        test(i - 1, (sumPrice[l - 1] - sumPrice[i - 1]) * o - (sumLen[l - 1] - sumLen[i - 1]) * p);
    }
    if (gap < l - 1) exchangeBlocks(gap + 1, l - 1, l, r, INF, penalty, false);
    if (gap > r) exchangeBlocks(l, r, r + 1, gap, INF, penalty, false);
}

} // namespace globalSearch

// 固定一个切口，联合采样左右两块的长度。左块每长一格，
// 右块的可行长度上界单调不增，可用一次扫描维护。
namespace pivot {
void sample(int j, int radius, double temp, double penalty) {
    const auto &a = cur.a;
    int u = a[j], v = a[j + 1];
    if (hi[u] == j || lo[v] == j + 1) return;
    double q = 1.0 / max(1, cur.quality);
    const double rate = 1.0 / softBudget;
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
        for (int y : succ[x])
            if (pos[y] > j) last = min(last, pos[y] - 1);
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

// 三段沿用同一条退火轨迹，分段只为更新预算惩罚并检查带宽 DP。
void run(double until, int phase, double start, double end) {
    refresh(1, n);
    static double offset;
    static int samples;
    if (!phase) {
        moved = samples = 0;
        offset = 0;
    }
    int freq = 3 + min(11, globalSearch::numArcs / (n * 30));
    double begin = elapsed();
    for (double t = begin; t < until; t = elapsed()) {
        double progress = (t - begin) / (until - begin);
        double penalty = (progress > 0.86 || phase == 2) ? -1 : 8 + 12 * phase;
        // 用实际移动率作负反馈，避免不同实例在相同温度下过早冻结。
        double t0 = (t - start) / (end - start);
        if (samples >= 12288) {
            double target = 0.055 * exp(-4.4 * t0);
            double measured = (moved + 1.0) / samples;
            double step = clamp(0.14 * log(target / measured), -0.11, 0.11);
            offset = clamp(offset * 0.965 + step, -0.60, 0.69);
            samples = moved = 0;
        }

        static const bool active = best.cost > 0.984 * budget || cheapest.cost > 0.96 * budget;
        if (active) {
            static int tick;
            static double pressure = clamp(0.08 * budget / max(1LL, budget - cheapest.cost), 1., 128.);
            if (t0 < 0.84) {
                if ((tick++ & 3) == 0) {
                    double distance = (cur.cost - budget) / double(max(1LL, budget - cheapest.cost));
                    pressure = clamp(pressure * exp(clamp(0.42 * distance, -0.12, 0.12)), 1., 512.);
                    savedPressure = pressure;
                    softBudget = budget / pressure;
                }
                penalty = 0.35;
            } else {
                softBudget = double(budget);
                penalty = -1;
                if (cur.cost > budget) {
                    cur = best;
                    refresh(1, n);
                }
            }
        }
        if (!active && penalty < 0 && cur.cost > budget) {
            cur = best;
            refresh(1, n);
        }
        samples += 256;
        double temp = edgeScale * 0.52 * exp(offset - 1.65 * t0 - 3.8 * max(0.0, t0 - 0.89));
        for (int i = 0; i < 256; ++i) {
            if (!rnd(freq)) {
                int j = 1 + rnd(n - 1);
                int v = rnd(12);
                int r = v == 0 ? 64 : v < 5 ? 26 : 11;
                sample(j, r, temp, penalty);
            } else if (!rnd(12))
                globalSearch::relocate(temp, penalty);
            else
                propose(temp, penalty, false);
        }
    }
}
} // namespace pivot

// 把 A 变成 B 的相邻交换按位置记录。相邻两格在公共边界的交换次数相同，
// 它们选取的局部历史就能拼起来。每次交换的费用差只计在左格。

namespace slice {
struct Node {
    short x, l, r, via;
    ll fee;
    double val;
};

Node line[N][2 * N];
int last[N];

void join(const Route &A, const Route &B) {
    if (A.a == B.a) return;
    int pos0[N];
    for (int i = 1; i <= n; ++i) {
        int x = A.a[i];
        pos0[x] = i;
        line[i][last[i] = 0] = {short(x), 0, 0, 0, 0, 0};
    }
    for (int i = 1; i <= n; ++i) {
        int t = B.a[i];
        for (int j = pos0[t] - 1; j >= i; --j) {
            auto a = line[j][last[j]], b = line[j + 1][last[j + 1]];
            int u = a.x;
            ++a.r;
            ++b.l;
            a.fee += len[t] * price[u] - len[u] * price[t];
            a.x = t;
            b.x = u;
            pos0[u] = j + 1;
            line[j][++last[j]] = a;
            line[j + 1][++last[j + 1]] = b;
        }
    }
    double scale = 1. / max(1, A.quality), rate = 1. / budget;
    for (int i = 1; i <= n; ++i) {
        int l = 0;
        for (int j = 0; j <= last[i]; ++j) {
            auto &b = line[i][j];
            b.val = -INF;
            if (lo[b.x] > i || hi[b.x] < i) continue;
            while (l <= last[i - 1] && line[i - 1][l].r < b.l) ++l;
            for (int k = l; k <= last[i - 1] && line[i - 1][k].r == b.l; ++k) {
                auto &a = line[i - 1][k];
                Edge e = edge[a.x][b.x];
                double z = a.val + scale * e.gain - 2.e-6 * e.risk;
                if (z > b.val) b.val = z, b.via = k;
            }
            b.val -= b.fee * rate;
        }
    }
    int j = 0;
    for (int k = 1; k <= last[n]; ++k)
        if (line[n][k].val > line[n][j].val) j = k;
    Route s;
    for (int i = n; i; --i) {
        auto &p = line[i][j];
        s.a[i] = p.x;
        j = p.via;
    }
    s.measure();
    record(s);
}
} // namespace slice

// 每一步保持完整排列，允许暂时低估一条新边的损失。若继续展开，下一步必须拆掉这条欠边。
namespace defect {
struct Arc {
    float value, credit;
};

Arc tab[N][N];
double unitCost;
// 每次展开随机选一个起点，随后顺序读取扰动表。
float rolls[16384];

// 切线近似仅用于选移动，闭合时始终用原目标。入、出弧的最好替代给出
// 两个端点的粗略估价，掺入全局指派残差以区分热门和冷门端点。
void priceEdges(int quality) {
    unsigned u0 = 233;
    for (int i = 0; i < 16384; ++i) {
        u0 = u0 * 1664525 + 1013904223;
        rolls[i] = float(globalSearch::gumbel[u0 >> 18]);
    }
    unitCost = 1.0 / (budget * edgeScale);
    double u = 1.0 / (max(1, quality) * edgeScale), v = 2e-6 / edgeScale;
    float row[N], col[N];
    fill(row, row + n + 1, -1e30f);
    fill(col, col + n + 1, -1e30f);
    for (int x = 0; x <= n; ++x)
        for (int y = 0; y <= n; ++y) {
            if (globalSearch::loss[x][y] > 1e20) {
                tab[x][y] = {-1e12f, 1e12f};
                continue;
            }
            float z = float(edge[x][y].gain * u - edge[x][y].risk * v);
            tab[x][y].value = z;
            row[x] = max(row[x], z);
            col[y] = max(col[y], z);
        }
    for (int x = 0; x <= n; ++x)
        for (int y = 0; y <= n; ++y) {
            if (globalSearch::loss[x][y] > 1e20) continue;
            float regret = (row[x] + col[y]) * 0.5f - tab[x][y].value;
            float dual = float(globalSearch::loss[x][y] / edgeScale);
            tab[x][y].credit = max(0.0f, 0.75f * regret + 0.25f * min(dual, regret + 0.7f));
        }
}

// 固定外切口 h，第一块长度为 d。第二块的每个任务都要向 h 移动 d 格。
// 用位置窗和最近的依赖限制 d，遇到障碍就不用再延长第二块。

int hintOutside[2][N];

template <bool rev, class Visit> inline void outside(int h, int radius, Visit &visit) {
    constexpr int step = rev ? -1 : 1;
    const auto &a = cur.a;
    const int space = rev ? h : n - h;
    int thin = abs(radius);
    int extent = radius < 0 ? space : radius;
    int high = min(space - 1, extent), room = extent, seen = 1;
    int cap[N];
    auto &hint = hintOutside[rev];
    for (int d = 1; d <= high; ++d) {
        int j = h + step * d, t = j + int(rev), x = a[t];
        room = min(room, rev ? t - lo[x] : hi[x] - t);
        if (!room) break;
        if (d >= seen) {
            int y = a[t + step];
            if (rev ? hi[y] < h : lo[y] > h + 1) continue;
            int z = hint[y];
            if (z && (rev ? pos[z] <= h : pos[z] > h)) continue;
            for (int k : (rev ? succ[y] : pred[y]))
                if (rev ? pos[k] <= h : pos[k] > h) {
                    hint[y] = k;
                    goto reject;
                }
        } else if (cap[d + 1] < d)
            continue;
        {
            auto row = visit.line(rev ? j : h, rev ? h : j, false);
            row(j + step);
            int last = min(room, space - d);
            if (d > thin) last = min(last, thin);
            for (int k = 2; k <= last; ++k) {
                int i = d + k, f = j + step * k;
                if (i > seen) {
                    int s = f + int(rev), y = a[s];
                    int limit = rev ? hi[y] - s : s - lo[y];
                    for (int w : (rev ? succ[y] : pred[y])) {
                        int b = rev ? h - pos[w] : pos[w] - h - 1;
                        if (b >= 0) limit = min(limit, b);
                    }
                    cap[i] = limit;
                    seen = i;
                }
                if (cap[i] < d) break;
                row(f);
            }
        }
    reject:;
    }
}

template <class Visit> inline void neighbors(int h, int radius, Visit &visit) {
    outside<false>(h, radius, visit);
    outside<true>(h, radius, visit);
    const auto &a = cur.a;
    int thin = abs(radius);
    if (radius < 0) radius = n;
    int end = min(n, h + radius);
    for (int p = h - 1; p >= max(0, h - radius) && end > h; --p) {
        if (h - p > thin) end = min(end, h + thin);
        int x = a[p + 1];
        end = min(end, h + hi[x] - p - 1);
        for (int y : succ[x])
            if (pos[y] > h) end = min(end, pos[y] - 1);
        auto row = visit.line(p, h, false);
        for (int r = h + 1; r <= end; ++r) {
            if (r - (h - p) < lo[a[r]]) {
                end = r - 1;
                break;
            }
            row(r);
        }
    }
}

namespace lens {
int style;

// 断点 p<q<r，交换 [p+1,q] 与 [q+1,r]，仅需检查跨这两段的依赖。
// 稀疏模式先按切线筛，再给可能入选的提案做本检查。
inline bool legal(int p, int q, int r) {
    const auto &a = cur.a;
    // 原始位置窗全开时，收紧后的窗完全由偏序蕴含。只查短段的跨界依赖。
    if (unrestricted) {
        if (q - p <= r - q) {
            for (int i = q; i > p; --i)
                for (int y : succ[a[i]])
                    if (pos[y] > q && pos[y] <= r) return false;
        } else {
            for (int i = q + 1; i <= r; ++i)
                for (int y : pred[a[i]])
                    if (pos[y] > p && pos[y] <= q) return false;
        }
        return true;
    }
    if (hi[a[q]] < r || lo[a[q + 1]] > p + 1) return false;
    for (int i = q; i > p; --i) {
        int x = a[i];
        if (i + r - q > hi[x]) return false;
        if (q - p <= r - q)
            for (int y : succ[x])
                if (pos[y] > q && pos[y] <= r) return false;
    }
    for (int i = q + 1; i <= r; ++i) {
        int x = a[i];
        if (i - q + p < lo[x]) return false;
        if (q - p > r - q)
            for (int y : pred[x])
                if (pos[y] > p && pos[y] <= q) return false;
    }
    return true;
}

// 新弧 a[u] -> a[v+1]。若 u<v，中间整段可左移或右移；
// 若 u>v，则须把中间段一分为二。只扫较近端的 b 个切口。
template <class Visit> inline void complete(int u, int v, int b, Visit &take) {
    if (u < v) {
        for (int i = v + 1; i <= min(n, v + b); ++i) take(i);
        for (int i = u - 1; i >= max(0, u - b); --i) take(i);
    } else if (u > v) {
        int stop = min(u - 1, v + b);
        for (int i = v + 1; i <= stop; ++i) take(i);
        for (int i = max(stop + 1, u - b); i < u; ++i) take(i);
    }
}

} // namespace lens

struct Move {
    double rank = -INF;
    int p = 0, q = 0, r = 0, h = 0, gap = 0;
    double plain = 0; // 连同父级、费用和临时边租，不含欠边返还和随机扰动

    bool apply() const {
        // 候选排序用切线近似。实际换块时，按原始整数重新结算费用和三条接缝。

        if (gap) return exchangeBlocks(p + 1, q, q + gap + 1, r, INF, flex ? 0 : -1, false);
        auto &a = cur.a;
        auto swapHead = [&](int i, int j) {
            auto u = edge[a[i]][a[i + 1]], v = edge[a[i]][a[j + 1]];
            cur.risk += v.risk - u.risk;
            cur.quality += v.gain - u.gain;
        };
        cur.cost += (sumLen[r] - sumLen[q]) * (sumPrice[q] - sumPrice[p])
                    - (sumLen[q] - sumLen[p]) * (sumPrice[r] - sumPrice[q]);
        swapHead(p, q);
        swapHead(q, r);
        swapHead(r, p);
        int temp[N];
        int *b = copy(a.begin() + q + 1, a.begin() + r + 1, temp);
        copy(a.begin() + p + 1, a.begin() + q + 1, b);
        ll u = sumLen[p], v = sumPrice[p];
        for (int i = p + 1; i <= r; ++i) {
            int x = temp[i - p - 1];
            a[i] = x;
            pos[x] = i;
            sumLen[i] = u += len[x];
            sumPrice[i] = v += price[x];
        }

        record(cur);
        return true;
    }
};

struct Selector {
    double discount, temperature, prefix;
    Move next, close;
    Move branch[4]{};
    unsigned cursor = unsigned(rnd(16384));

    inline void keep(Move e) {
        int i = 3;
        while (i > 0 && e.rank > branch[i - 1].rank) {
            branch[i] = branch[i - 1];
            --i;
        }
        branch[i] = e;
        next.rank = max(next.rank, branch[3].rank);
    }

    __attribute__((always_inline)) inline void submit(int p, int q, int r, double gain, double priority,
                                                      int h, bool filter) {
        if (filter && !lens::legal(p, q, r)) return;
        if (gain > close.rank) close = {gain, p, q, r, 0};
        if (priority > next.rank) keep({priority, p, q, r, h, 0, gain});
    }

    __attribute__((noinline)) void finalist(int u, int v, int t, double gain, double priority, bool test) {
        int p, q, r;
        if (u > v)
            p = v, q = t, r = u;
        else if (t < u)
            p = t, q = u, r = v;
        else
            p = u, q = v, r = t;
        const auto &a = cur.a;
        float A = tab[a[p]][a[q + 1]].credit, B = tab[a[r]][a[p + 1]].credit, C = tab[a[q]][a[r + 1]].credit;
        float high = max({A, B, C});
        if (min({A, B, C}) < 0) {
            if (gain <= max(close.rank, 1e-6) || high < 0) return;
            priority = -INF;
        }
        int h = high == A ? p : high == B ? p + r - q : r;
        submit(p, q, r, gain, priority, h, test);
    }

    // 固定切口 u、v 后，扫第三个切口 t，费用差为 dP·L[t] − dL·P[t] 加常数。

    struct Sweep {
        Selector &sel;
        int u, v, i, y;
        ll dL, dP, constant;
        double base;
        float credit;
        bool test;

        __attribute__((always_inline)) inline void operator()(int t) const {
            const auto &a = cur.a;
            ll dc = dP * sumLen[t] - dL * sumPrice[t] + constant;
            if (!flex && dc > budget - cur.cost) return;
            int x = a[t], j = a[t + 1];
            Arc b = tab[y][j], c = tab[x][i];
            double gain = base - dc * unitCost + b.value + (c.value - tab[x][j].value);
            double priority = gain + sel.discount * max(credit, max(b.credit, c.credit))
                              + sel.temperature * rolls[(sel.cursor++) & 16383];
            if (__builtin_expect((gain > sel.close.rank) | (priority > sel.next.rank), false))
                sel.finalist(u, v, t, gain, priority, test);
        }
    };

    __attribute__((always_inline)) inline Sweep line(int u, int v, bool test) {
        const auto &a = cur.a;
        int x = a[u], i = a[u + 1], y = a[v], j = a[v + 1];
        ll dL = sumLen[v] - sumLen[u], dP = sumPrice[v] - sumPrice[u];
        Arc e = tab[x][j];
        return {*this,
                u,
                v,
                i,
                y,
                dL,
                dP,
                dL * sumPrice[u] - dP * sumLen[u],
                prefix + (e.value - tab[x][i].value) - tab[y][j].value,
                e.credit,
                test};
    }

    // 隔着固定窗对换两段等长块，正中间所有节点的时刻都不变。
    inline void operator()(int p, int q, int r, int s) {
        const auto &a = cur.a;
        ll la = sumLen[q] - sumLen[p], lb = sumLen[s] - sumLen[r], lm = sumLen[r] - sumLen[q];
        ll pa = sumPrice[q] - sumPrice[p], pb = sumPrice[s] - sumPrice[r], pm = sumPrice[r] - sumPrice[q];
        ll dc = lb * (pa + pm) - pb * (la + lm) + lm * pa - pm * la;
        if (!flex && dc > budget - cur.cost) return;
        int x = a[p], y = a[q], z = a[r], w = a[s];
        int i = a[p + 1], j = a[q + 1], k = a[r + 1], m = a[s + 1];
        Arc b = tab[x][k], c = tab[w][j], d = tab[z][i], e = tab[y][m];
        double gain = prefix - dc * unitCost + (b.value - tab[x][i].value) + (c.value - tab[w][m].value)
                      + (d.value - tab[z][k].value) + (e.value - tab[y][j].value);
        bool taboo = min({b.credit, c.credit, d.credit, e.credit}) < 0;
        if (gain > close.rank
            && (!taboo || (gain > 1e-6 && max({b.credit, c.credit, d.credit, e.credit}) >= 0)))
            close = {gain, p, q, s, 0, r - q};
        if (taboo) return;
        float credit = max({b.credit, c.credit, d.credit, e.credit});
        double priority = gain + discount * credit + temperature * globalSearch::gumbel[rnd(16384)];
        if (priority > next.rank) {
            int h = credit == b.credit   ? p
                    : credit == c.credit ? p + s - r
                    : credit == d.credit ? p + s - q
                                         : s;
            keep({priority, p, q, s, h, r - q, gain});
        }
    }
};

// 当相邻换位被固定点截断，仍能把欠边传到另一侧。固定一个块，
// 用后继/前驱把对面块的位置收紧，再检查对面块与中间段的冲突。
template <class Visit> inline void bridges(int h, int radius, int width, Visit &visit) {
    const auto &a = cur.a;
    for (int d = 1; d <= width; ++d)
        for (int u : {h, h - d}) {
            if (u < 0 || u + d > n) continue;
            int left = max(0, u - radius), right = min(n - d, u + radius);
            for (int i = u + 1; i <= u + d; ++i) {
                int x = a[i];
                left = max(left, u + lo[x] - i);
                right = min(right, u + hi[x] - i);
                for (int y : pred[x])
                    if (pos[y] <= u) left = max(left, pos[y]);
                for (int y : succ[x])
                    if (pos[y] > u + d) right = min(right, pos[y] - d - 1);
            }
            for (int v = left; v <= u - d - 1; ++v) {
                bool ok = true;
                for (int i = v + 1; i <= v + d && ok; ++i) {
                    int x = a[i];
                    if (hi[x] < i + u - v)
                        ok = false;
                    else
                        for (int y : succ[x])
                            if (pos[y] > v + d && pos[y] <= u) {
                                ok = false;
                                break;
                            }
                }
                if (ok) visit(v, v + d, u, u + d);
            }
            for (int v = u + d + 1; v <= right; ++v) {
                bool ok = true;
                for (int i = v + 1; i <= v + d && ok; ++i) {
                    int x = a[i];
                    if (lo[x] > i + u - v)
                        ok = false;
                    else
                        for (int y : pred[x])
                            if (pos[y] > u + d && pos[y] <= v) {
                                ok = false;
                                break;
                            }
                }
                if (ok) visit(u, u + d, v, v + d);
            }
        }
}

template <class Visit> inline void others(int h, int radius, int width, Visit &visit) {
    if (radius < 0) radius = n;
    if (width > 0) bridges(h, radius, width, visit);
}

struct Removed {
    Arc *edge;
    float credit;
};

struct Schedule {
    double pivotShare;
    int bridgeWidth;
};

// 链内保留几个暂未展开的分岔。队列只存对应的父节点和动作；
// 真正选到时再恢复该排列，把祖先路径（不含旁枝）上的删边暂设为禁忌。
template <bool rev> inline int selectPorts(int pivot, int degree, int *list) {
    const auto &a = cur.a;
    int x = rev ? a[pivot + 1] : a[pivot], z = rev ? a[pivot] : a[pivot + 1];
    const auto &cand = rev ? goodPrev[x] : goodNext[x];
    float cost[16];
    int k = 0;
    int c = 0;
    int half = 0;
    constexpr int nlook = 18;
    for (int y : cand) {
        if (y == z) continue;
        if (++c > nlook) break;
        int q = pos[y] - int(!rev), old = rev ? a[q + 1] : a[q];
        auto link = rev ? tab[y][x] : tab[x][y];
        auto current = rev ? tab[y][old] : tab[old][y];
        if (link.credit < 0) continue;
        // 窗口限制下，距离远的两个端点通常更难相接。

        int shift = abs(pivot - q);
        float key = current.credit - link.credit;
        key -= .0024f * shift;
        key += .13f * float(globalSearch::gumbel[rnd(16384)]);
        if (k == degree && key <= cost[k - 1]) continue;
        int j = min(k, degree - 1);
        while (j > half && cost[j - 1] < key) {
            cost[j] = cost[j - 1];
            list[j] = list[j - 1];
            --j;
        }
        list[j] = y;
        cost[j] = key;
        k = min(degree, k + 1);
    }
    return k;
}

// 先指定新边 a[u] → a[v+1]，再从两端附近和优质入边、出边里选第三个切口。

template <class Visit> void chase(int u, int v, int width, int quota, Visit &take) {
    auto row = take.line(u, v, true);
    lens::complete(u, v, width, row);
    if (!quota) return;
    auto &a = cur.a;
    auto tryCut = [&](int t) {
        if (u < v) {
            if (t > v + width)
                row(t);
            else if (t < u - width)
                row(t);
        } else if (v + width < t && t < u - width)
            row(t);
    };
    int used = 0;
    for (int z : goodNext[a[v]]) {
        if (used++ == quota) break;
        tryCut(pos[z] - 1);
    }
    used = 0;
    for (int z : goodPrev[a[u + 1]]) {
        if (used++ == quota) break;
        tryCut(pos[z]);
    }
}

template <class Visit> void fillPorts(int h, Visit &take, int degree, int width, int quota) {
    int t[16];
    int k = selectPorts<false>(h, degree, t);
    for (int j = 0; j < k; ++j) chase(h, pos[t[j]] - 1, width, quota, take);
    k = selectPorts<true>(h, degree, t);
    for (int j = 0; j < k; ++j) chase(pos[t[j]], h, width, quota, take);
}

constexpr int maxNodes = 36;

struct Node {
    Route s;
    int parent, depth, h;
    Move edit;
};

struct Pending {
    Move m;
    int from;
};

static Node tree[maxNodes];

template <bool tilted = false> int descend(int h, int limit, int radius, double discount, double jitter,
                                           double temp, int width, int shift = 0) {
    int style = lens::style;
    Pending live[4 * maxNodes];
    int count = 0, l = n + 1, r = 0;
    double initial = cur.value(), cutoff = -temp * noise[rnd(16384)];
    tree[0].s = cur;
    tree[0].depth = 0;
    tree[0].h = h;
    int tail = 0;
    Move finish;
    for (int at = 0; at < limit; ++at) {
        const Node &node = tree[at];
        double prefix = tilted ? node.edit.plain : (cur.value() - initial) / edgeScale;
        Removed history[4 * maxNodes];
        int size = 0;
        for (int p = at; p; p = tree[p].parent) {
            const Move &e = tree[p].edit;
            const auto &a = tree[tree[p].parent].s.a;
            auto ban = [&](int j) {
                Arc &x = tab[a[j]][a[j + 1]];
                history[size++] = {&x, x.credit};
                x.credit = -1;
            };
            ban(e.p);
            ban(e.q);
            ban(e.r);
            if (e.gap) ban(e.q + e.gap);
        }
        Selector take{discount, jitter, prefix, {}, {}};
        // 闭合须超过接受阈值和已有闭合。续步即使进了本层前四，也要过全树的门槛。

        take.close.rank = max(cutoff, finish.rank);
        take.next.rank = take.close.rank - .3500000001;
        int extent = radius;
        if (at && shift && !rnd(2)) extent = radius < 0 ? (rnd(2) ? 22 : 11) : -1 - rnd(5);
        if (style == 1) {

            neighbors(node.h, 4, take);
            fillPorts(node.h, take, 5, 4, 4);
        } else {
            // 局部枚举只在根和每四次展开时用全半径。长薄块仍允许跨越全图。

            if (!width && extent > 0 && at % 4) extent = min(4, extent);
            neighbors(node.h, extent, take);
            if (width) others(node.h, extent, width, take);
        }
        while (size) {
            auto x = history[--size];
            x.edge->credit = x.credit;
        }
        if (take.close.rank > finish.rank) {
            finish = take.close;
            tail = at;
        }
        if (finish.rank > 1e-6 || at + 1 == limit) break;
        for (const Move &e : take.branch) {
            if (e.rank < max(cutoff, finish.rank) - 0.35) break;
            live[count++] = {e, at};
        }
        if (!count) break;
        int f = 0;
        for (int j = 1; j < count; ++j)
            if (live[j].m.rank > live[f].m.rank) f = j;
        auto [m, from] = live[f];
        live[f] = live[--count];
        if (m.rank < max(cutoff, finish.rank) - 0.35) break;
        if (from != at) {
            cur = tree[from].s;
            refresh(l, r);
        }
        if (!m.apply()) break;
        l = min(l, m.p + 1);
        r = max(r, m.r);
        tree[at + 1] = {cur, from, tree[from].depth + 1, m.h, m};
    }
    if (finish.rank > cutoff) {
        cur = tree[tail].s;
        refresh(l, r);
        if (finish.apply()) {
            return tree[tail].depth + 1;
        }
    }
    cur = tree[0].s;
    refresh(l, r);
    return 0;
}

// 抽到长薄邻域时，先放开一侧的限长，让短块携带欠边跨越原先的半径。
// 有大量固定点时，等长跳块本已覆盖分量之间的通道，保留局部分岔。
void campaign(double until, int width) {
    if (elapsed() >= until) return;
    cur = best;
    refresh(1, n);
    priceEdges(cur.quality);
    double begin = elapsed();
    for (double t = begin; t < until; t = elapsed()) {
        double progress = (t - begin) / (until - begin);
        double temp = .43 * exp(log(.052 / .43) * progress);
        for (int bat = 0; bat < 8; ++bat) {
            int h = rnd(n + 1);
            int tournament = rnd(6);
            auto cost = [](int j) { return tab[cur.a[j]][cur.a[j + 1]].credit; };
            for (int i = 0; i < tournament; ++i) {
                int p = rnd(n + 1);
                if (cost(p) > cost(h)) h = p;
            }
            int v = rnd(12);
            int radius = v == 0 ? 51 : v < 5 ? 22 : 11;
            if (!width && v < 4) radius = -1 - rnd(5);
            double discount = .70 + .03 * rnd(11);
            double jitter = .026 + .019 * rnd(6) + temp * .35;
            descend(h, 12, radius, discount, .55 * jitter, temp, width);
        }
    }
}

// 最近几轮仍在使用的接边临时收租，原分和费用记录完全独立。
// 昂贵的旧边越容易成为开口；若下一步仍要移走它，返还的机会成本也更大。
struct Lease {
    Arc *at;
    Arc saved;
    double rent;

    void set(double strength) const {
        at->value = saved.value - rent * strength;
        at->credit = saved.credit + rent * strength;
    }
};

int choose(int l, int r) {
    auto score = [](int j) { return tab[cur.a[j]][cur.a[j + 1]].credit; };
    int h = l + rnd(r - l + 1);
    for (int k = rnd(7); k; --k) {
        int p = l + rnd(r - l + 1);
        if (score(p) > score(h)) h = p;
    }
    return h;
}

// 每一轮沿用同一条轨迹。先收费再退租，按时钟调慢降温、加深搜索。
// 租金对整棵树固定；子节点继承父分，而非用原目标计算相对差。
void tide(double until, int width) {
    if (elapsed() >= until) return;
    cur = best;
    refresh(1, n);
    priceEdges(cur.quality);
    tree[0].edit = {};
    int age[N]{}, owner[N];
    iota(owner, owner + n + 1, 0);
    double begin = elapsed();
    Lease old[N];
    while (elapsed() < until) {
        for (int j = 0; j <= n; ++j) {
            int x = cur.a[j], y = cur.a[j + 1];
            if (owner[x] != y) owner[x] = y, age[x] = 0;
            ++age[x];
            Arc &e = tab[x][y];
            double f =
                (.30 + .23 * rnd(7)) * clamp(.70 + .60 * e.credit, .6, 1.9) * min(1., .50 + .25 * age[x]);
            old[j] = {&e, e, .18 * f};
        }
        Route anchor = cur;
        int period = 2 * n;
        for (int i = 0; i < period; i += 8) {
            double now = elapsed();
            if (now >= until) break;
            double t = (now - begin) / (until - begin);
            double temp = .45 * exp(log(.042 / .45) * t);
            double strength = max(0., 1 - 1.6 * i / period) * (1.2 - t);
            // 允许当前排列暂时超支。每八棵树更新一次 λ，整棵树内的费用权重固定。

            if (flex) {
                double drift = double(cur.cost - budget) / max(1LL, budget - cheapest.cost);
                savedPressure = clamp(savedPressure * exp(clamp(.145 * drift, -.045, .045)), 1., 1024.);
                unitCost = savedPressure / (budget * edgeScale);
            }
            for (int j = 0; j <= n; ++j) old[j].set(strength);
            for (int k = 0; k < 8; ++k) {
                int h = choose(0, n), v = rnd(12);
                int radius = v == 0 ? 51 : v < 5 ? 22 : 11;
                if (!width && v < 4) radius = -1 - rnd(5);
                double discount = .70 + .03 * rnd(11);
                double jitter = .026 + .019 * rnd(6) + temp * .35;
                descend<true>(h, int(5 + 15 * t), radius, discount, .55 * jitter, temp, width);
            }
        }
        if (!flex) slice::join(anchor, cur);
        for (int j = 0; j <= n; ++j) old[j].set(0);
    }
}

// 用当前位置附近的指派估计欠边可补回的价值。距离和位移费只参与估价。

void rescale(int style) {
    static float a[N][N];
    double row[N], col[N], mx[N];
    fill_n(row, n + 1, 1.);
    fill_n(col, n + 1, 1.);
    double temp = .125;
    double inv = 1. / temp;
    double cost = 1.;
    double local = style ? .0016 : .0065;
    for (int i = 0; i <= n; ++i) {
        int x = cur.a[i];
        double z = -INF;
        for (int j = 0; j <= n; ++j) {
            int y = cur.a[j + 1];
            double w = tab[x][y].value - local * abs(i - j);
            if (cost && i != j && x && y) {
                ll dl = sumLen[j] - sumLen[i], dp = sumPrice[j] - sumPrice[i];
                double b = unitCost * min(dl * price[x] - dp * len[x], dp * len[y] - dl * price[y]);
                w -= cost * clamp(b, -.12, 1.2);
            }
            z = max(z, w);
            a[x][y] = w;
        }
        mx[x] = z;
        for (int y = 0; y <= n; ++y) {
            double v = (a[x][y] - z) * inv;
            a[x][y] = v < -22. ? 0 : float(exp(v));
        }
    }
    for (int it = 0; it < 10; ++it) {
        double next[N]{};
        for (int x = 0; x <= n; ++x) {
            double sum = 0.;
            for (int y = 0; y <= n; ++y) sum += a[x][y] * col[y];
            row[x] = 1. / max(1.e-28, sum);
            for (int y = 0; y <= n; ++y) next[y] += a[x][y] * row[x];
        }
        for (int y = 0; y <= n; ++y) col[y] = 1. / max(1.e-28, next[y]);
    }
    for (int x = 0; x <= n; ++x) {
        row[x] = mx[x] - temp * log(row[x]);
        col[x] = -temp * log(col[x]);
    }
    for (int x = 0; x <= n; ++x)
        for (int y = 0; y <= n; ++y) {
            Arc &e = tab[x][y];
            e.credit = max(0., row[x] + col[y] - e.value);
        }
}

namespace market {
struct EdgeBid {
    int x, y;
    float w;
};

constexpr int radius = 54;
constexpr float temp = .11f;
static EdgeBid bids[N * (2 * radius + 1)];

void quote() {
    priceEdges(cur.quality);
    const auto &a = cur.a;
    int earliest[N]{}, latest[N]{};
    for (int x = 1; x <= n; ++x) {
        earliest[x] = lo[x];
        latest[x] = hi[x];
        for (int y : pred[x]) earliest[x] = max(earliest[x], pos[y] + 1);
        for (int y : succ[x]) latest[x] = min(latest[x], pos[y] - 1);
    }
    auto shift = [&](int x, int i, int k) {
        return price[x] * (sumLen[k] - sumLen[i]) - len[x] * (sumPrice[k] - sumPrice[i]);
    };
    float u[N], v[N], w[N];
    int count = 0;
    fill_n(u, n + 1, -1.e30f);
    fill_n(v, n + 1, -1.e30f);
    for (int i = 0; i <= n; ++i)
        for (int j = max(0, i - radius); j <= min(i + radius, n); ++j) {
            int x = a[i], y = a[j + 1];
            if (globalSearch::loss[x][y] > 1.e20) continue;
            float charge = 0;
            if (x && y && i != j) {
                // 左右两点向中间靠近。若两侧的可动范围不相交，另加冲突费。
                int left = min(i, j), right = max(i, j);
                int p = clamp(i > j ? earliest[x] : earliest[y] - 1, left, right);
                int q = clamp(i > j ? latest[y] - 1 : latest[x], left, right);
                auto meet = [&](int k) { return shift(x, i, k) + shift(y, j, k); };
                ll low = min({meet(p), meet(q), meet((p + q) / 2)});
                charge = clamp(float(low * unitCost), -.8f, 1.8f);
                if (p > q) charge += .50f;
            }
            float z = tab[x][y].value - .60f * charge;
            u[x] = max(u[x], z);
            v[y] = max(v[y], z);
            bids[count++] = {x, y, z};
        }
    // 当前排列本身给出一个在带内的匹配，行列最大值都有定义。
    for (int x = 0; x <= n; ++x) u[x] *= .5f, v[x] *= .5f;
    int top = 0;
    for (int i = 0; i < count; ++i) {
        auto [x, y, z] = bids[i];
        float d = (z - u[x] - v[y]) / temp;
        if (d >= -9) bids[top++] = {x, y, expf(min(d, 0.f))};
    }
    float row[N], col[N];
    fill_n(col, n + 1, 1.f);
    for (int it = 0; it < 5; ++it) {
        fill_n(w, n + 1, .0001f);
        for (int i = 0; i < top; ++i) {
            auto [x, y, z] = bids[i];
            w[x] += z * col[y];
        }
        for (int x = 0; x <= n; ++x) row[x] = 1.f / w[x];
        fill_n(w, n + 1, .0001f);
        for (int i = 0; i < top; ++i) {
            auto [x, y, z] = bids[i];
            w[y] += z * row[x];
        }
        for (int y = 0; y <= n; ++y) col[y] = 1.f / w[y];
    }
    for (int x = 0; x <= n; ++x) {
        u[x] -= temp * logf(row[x]);
        v[x] -= temp * logf(col[x]);
    }
    for (int x = 0; x <= n; ++x)
        for (int y = 0; y <= n; ++y) {
            Arc &e = tab[x][y];
            if (globalSearch::loss[x][y] > 1.e20) continue;
            float market = max(.0f, u[x] + v[y] - e.value - temp * .70f);
            e.credit += clamp(.7f * (market - e.credit), -.6f, .6f);
        }
}
} // namespace market

// 连续记录若干完整路径。任一弧的附加价取决于它在近期几条路径中的
// 占用量。离开当前路径的弧仍继续收费；最后一个引用出队时精确还原。
namespace stream {
constexpr int period = 4;

struct Mark {
    Arc base;
    int count;
    double rent;

    void change(Arc &edge, double amount, int delta) {
        if (!count) base = edge;
        count += delta;
        if (count) {
            rent += amount;
            edge = {base.value - float(rent), base.credit + float(rent)};
        } else {
            rent = 0;
            edge = base;
        }
    }
};

Mark mark[N][N];

struct Slot {
    int other[N];
    double weight[N];

    void erase() {
        for (int x = 0; x <= n; ++x) {
            int y = other[x];
            mark[x][y].change(tab[x][y], -weight[x], -1);
        }
    }

    void capture(double rate) {
        for (int i = 0; i <= n; ++i) {
            int x = cur.a[i], y = cur.a[i + 1];
            Mark &memo = mark[x][y];
            Arc &e = tab[x][y];
            const Arc &original = memo.count ? memo.base : e;
            other[x] = y;
            weight[x] = rate * clamp(.58 + .85 * original.credit, .6, 1.9);
            memo.change(e, weight[x], 1);
        }
    }
};

struct History {
    Slot path[period];
    int at = 0, size = 0;

    void push(double t) {
        if (size == period)
            path[at].erase();
        else
            ++size;
        path[at].capture(.12 * (1 - t) / period);
        if (++at == period) at = 0;
    }

    void clear() {
        for (int i = 0; i < size; ++i) path[i].erase();
        size = at = 0;
    }
};
} // namespace stream

// 树的展开和回溯期间历史不变；时间进度只影响新增快照。
void streamSearch(double until, int width) {
    if (elapsed() >= until) return;
    cur = best;
    refresh(1, n);
    priceEdges(cur.quality);
    tree[0].edit = {};
    static stream::History memory;
    int countdown = 0;
    double next = elapsed();
    double begin = elapsed();
    for (double now = begin; now < until; now = elapsed()) {
        double t = (now - begin) / (until - begin);
        if (now >= next) {
            memory.clear();
            market::quote();
            next += max(.052, (until - begin) / 14);
            countdown = 0;
        }
        if (countdown <= 0) {
            memory.push(t);
            countdown += max(12, n / 7);
        }
        countdown -= 8;
        double temp = .45 * exp(log(.042 / .45) * t);
        for (int k = 0; k < 8; ++k) {
            int h = choose(0, n), v = rnd(12);
            int radius = !width && v < 4 ? -1 - rnd(5) : 11;
            double discount = .70 + .03 * rnd(11);
            double jitter = .026 + .019 * rnd(6) + temp * .35;
            descend<true>(h, int(5 + 15 * t), radius, discount, .55 * jitter, temp, width);
        }
    }
    memory.clear();
}

// 从最好解出发，按净换边数调节旧边的临时价格。后半程撤销临时价格，再按原目标收尾。
void orbit(double until, int width) {
    if (elapsed() >= until) return;
    priceEdges(best.quality);
    tree[0].edit = {};
    int old[N], changed[N];
    int counter = 0;
    Arc backup[N];
    while (elapsed() < until) {
        cur = best;
        refresh(1, n);
        Route anchor = cur;
        if (counter++ % 15 == 0) rescale(lens::style);
        int target = 36;
        int pivot = choose(0, n), num = 0;
        for (int i = 0; i <= n; ++i) {
            int x = cur.a[i];
            old[x] = cur.a[i + 1];
            backup[x] = tab[x][old[x]];
        }
        int duration = min(1152, target * 15);
        auto findRoot = [&](double time) {
            if (!num) return pivot;
            if (rnd(6) == 0 && time < .48) return choose(0, n);
            int h = changed[rnd(num)];
            if (!rnd(3)) return h;
            int d = 2 + rnd(time > .6 ? 8 : 18);
            return choose(max(0, h - d), min(n, h + d));
        };
        double integral = .05;
        for (int i = 0; i < duration; i += 6) {
            if (elapsed() >= until) break;
            double t = double(i) / duration;
            double zone = 0.59;
            double error = (target - num) / double(target);
            integral = clamp(integral + .045 * error, -.17, .42);
            double force = t < zone ? clamp(integral + .18 * error, -.19, .60) : 0.;
            for (int x = 0; x <= n; ++x)
                tab[x][old[x]] = {float(backup[x].value - force), max(0.f, float(backup[x].credit + force))};
            double temp = t < zone ? 0.2 : .21 * exp(-2.2 * (t - zone) / (1. - zone));
            for (int j = 0; j < 6; ++j) {
                int h = findRoot(t);
                int p = rnd(12), r = p == 0 ? 43 : p < 6 ? 18 : 10;
                if (!width && p < 4) r = -1 - rnd(5);
                if (!descend<true>(h, int(7 + 14 * t), r, .70 + .03 * rnd(11), .035 + .15 * temp, temp,
                                   width))
                    continue;
                num = 0;
                for (int q = 0; q <= n; ++q)
                    if (old[cur.a[q]] != cur.a[q + 1]) changed[num++] = q;
            }
            if (!num && t > zone) break;
        }
        slice::join(anchor, cur);
        for (int x = 0; x <= n; ++x) tab[x][old[x]] = backup[x];
    }
}

// 移动一个点跨越全图的典型费用 / 单边标准差，乘上当前每个切口的
// 平均指派残差（也按标准差计）。两项都大时，先给全图重排留下更多时间。
Schedule schedule() {
    int pins = 0;
    double slack = 0;
    for (int x = 1; x <= n; ++x) pins += hi[x] == lo[x];
    for (int j = 0; j <= n; ++j) slack += globalSearch::loss[best.a[j]][best.a[j + 1]];
    double pressure = (n * costScale / edgeScale) * (slack / ((n + 1) * edgeScale));
    double share = 0.43 + 0.34 * clamp((pressure - 4.3) / 4.0, 0.0, 1.0);
    // 定点把连续换块的可达分量切断；同时开放等长跨区间换块。
    if (pins * 20 > n) return {max(0.73, share), 3};
    return {share, 0};
}
} // namespace defect

namespace relink {
using Mask = uint64_t;
constexpr int K = 64;

struct Segment {
    int l, r, first, last, size, low, high;
    ll o, p;
    Mask need, costly;
};

Segment part[K];
int owner[N], k, length, route[K], answer[K];
double mat[K][K], slack[K][K], scale, cap;
ll inversion[K][K];

struct Arc {
    int to;
    double regret;
};

Arc moves[K][K];
int degree[K], work;
Mask late[N], possible[N];
Mask partner[K];
bool improved;

// 以 t = 当前 Q+G 作切点：候选要优于原解，切线目标必须更优。
// 枚举时只积累非负的指派残差和已决定的相对次序损失。
void dfs(Mask remaining, int x, int at, int depth, double spent, ll extra, ll limit, Mask lost) {
    if (remaining == 0) {
        double loss = spent + slack[x][0];
        if (loss + 1e-13 < cap) {
            cap = loss;
            copy(route, route + k, answer);
            improved = true;
        }
        return;
    }
    if (--work < 0 || (late[at] & remaining)) return;
    // 只对匹配目标已经占用的行计算补全残差下界，其余行有零残差匹配边。
    double bound = spent;
    for (Mask rows = lost; rows; rows &= rows - 1) {
        int i = __builtin_ctzll(rows);
        double low = slack[i][0];
        for (int p = 0; p < degree[i]; ++p) {
            if (moves[i][p].regret >= low) break;
            if (remaining >> moves[i][p].to & 1) {
                low = moves[i][p].regret;
                break;
            }
        }
        bound += low;
        if (bound >= cap) return;
    }
    Mask choices = possible[at] & remaining;
    for (int h = 0; h < degree[x]; ++h) {
        auto [y, residual] = moves[x][h];
        double z = spent + residual;
        if (z >= cap || work < 0) break;
        if (!(choices >> y & 1)) continue;
        const auto &b = part[y];
        if (b.need & remaining) continue;
        Mask rem = remaining ^ (1ULL << y);
        if (late[at + b.size] & rem) continue;
        ll fee = 0;
        for (Mask m = rem & b.costly; m; m &= m - 1) fee += inversion[y][__builtin_ctzll(m)];
        if (extra + fee > limit) continue;
        z += scale * fee;
        if (z >= cap) continue;
        route[depth] = y;
        dfs(rem, y, at + b.size, depth + 1, z, extra + fee, limit, (lost | partner[y]) & remaining);
    }
}

// 还剩 R 个段，当前末点为 x。未支付的转接是行 {x}+R 和列 R+{0} 间的
// 一个匹配。若取 y，就删行 x、列 y，子状态的行集恒为 R。
// 对每一行扫描两个仍在的最廉价列，把被迫改用次选的债记在首选列账上。
// 入边则只须求所有列的最小值之和，再扣去 y。这样所有孩子可以共用扫描。
namespace completion {
constexpr int W = 256;

struct State {
    Mask rem;
    double spent;
    ll extra;
    int x, at, parent;
};

struct Key {
    double rank;
    int index;

    bool operator<(const Key &b) const { return rank < b.rank; }
};

State front[W], nodes[W * K];
Key keys[W * K];
int prevState[K][W], choice[K][W];
unsigned char rows[K][K], cols[K][K];
double shadow = 1;
bool splice = true;
double stopAt = INF;

inline Mask bit(int x) { return 1ULL << x; }

inline int low(Mask x) { return __builtin_ctzll(x); }

void run(ll limit, int width) {
    const Mask all = ~0ULL >> (63 - k);
    double tail[K]{};
    ll feeTail[K]{};
    tail[k] = slack[k][0];
    for (int y = k - 1; y > 0; --y) {
        ll fee = 0;
        for (Mask m = part[y].costly & ((~0ULL << y) << 1); m; m &= m - 1) fee += inversion[y][low(m)];
        tail[y] = tail[y + 1] + scale * fee + slack[y][y + 1];
        feeTail[y] = feeTail[y + 1] + fee;
    }
    auto close = [&](int d, int f, int y, double v) {
        if (v + 1e-13 >= cap) return;
        cap = v;
        improved = true;
        for (int i = d + 1; i < k; ++i) answer[i] = i + 1;
        answer[d] = y;
        for (int h = d; h > 0; --h) {
            answer[h - 1] = choice[h][f];
            f = prevState[h][f];
        }
    };
    for (int i = 0; i <= k; ++i) {
        int h = 0;
        for (int j = 0; j <= k; ++j)
            if (j != i) rows[i][h] = cols[i][h] = j, ++h;
        sort(rows[i], rows[i] + k, [i](int x, int y) { return slack[i][x] < slack[i][y]; });
        sort(cols[i], cols[i] + k, [i](int x, int y) { return slack[x][i] < slack[y][i]; });
    }
    front[0] = {all ^ 1, 0, 0, 0, 1, 0};
    int live = 1;
    for (int d = 0; d < k; ++d) {
        if (!(d & 3) && elapsed() >= stopAt) return;
        int cnt = 0;
        Mask suffix = all & ((~0ULL << (d + 1)) << 1);
        for (int f = 0; f < live; ++f) {
            const auto &s = front[f];
            Mask rem = s.rem;
            if (d == k - 1) {
                int y = low(rem);
                if (!(possible[s.at] & rem)) continue;
                double v = s.spent + slack[s.x][y] + slack[y][0];
                close(d, f, y, v);
                continue;
            }
            Mask ready = 0, unlock[K]{};
            for (Mask z = rem; z; z &= z - 1) {
                int i = low(z);
                Mask r = part[i].need & rem;
                if (!r)
                    ready |= bit(i);
                else if (!(r & (r - 1)))
                    unlock[low(r)] |= bit(i);
            }
            Mask allowed = ready & possible[s.at];
            if (!allowed) continue;
            double ro = 0, co = 0, outgoing[K], incoming[K], debt[K]{};
            if (shadow > 0) {
                for (Mask z = rem; z; z &= z - 1) {
                    int i = low(z);
                    const auto *p = rows[i];
                    while (!(bit(*p) & (rem | 1))) ++p;
                    int j = *p++;
                    double a = slack[i][j];
                    ro += a;
                    outgoing[i] = a;
                    if (allowed & bit(j)) {
                        while (!(bit(*p) & (rem | 1))) ++p;
                        debt[j] += slack[i][*p] - a;
                    }
                }
                for (Mask z = rem | 1; z; z &= z - 1) {
                    int j = low(z);
                    const auto *p = cols[j];
                    while (!(bit(*p) & rem)) ++p;
                    co += incoming[j] = slack[*p][j];
                }
                if (s.spent + ro >= cap) continue;
            }
            for (Mask z = allowed; z; z &= z - 1) {
                int y = low(z);
                double v = s.spent + slack[s.x][y];
                if (v >= cap) continue;
                Mask r = rem ^ bit(y);
                int t = s.at + part[y].size;
                if (late[t] & r) continue;
                Mask nxt = (ready | unlock[y]) & r & possible[t];
                if (!nxt) continue;
                ll fee = 0;
                for (Mask m = part[y].costly & r; m; m &= m - 1) fee += inversion[y][low(m)];
                if (s.extra + fee > limit) continue;
                v += scale * fee;
                // 中途重逢：即便该状态在层末出局，原解的后缀仍能精确接回。
                if (splice && r == suffix && s.extra + fee + feeTail[d + 2] <= limit)
                    close(d, f, y, v + slack[y][d + 2] + tail[d + 2]);
                double rank = v;
                if (shadow > 0) {
                    const auto *p = rows[y];
                    while (!(bit(*p) & nxt)) ++p;
                    double out = ro + debt[y] - outgoing[y] + slack[y][*p], in = co - incoming[y];
                    if (v + max(in, out) >= cap) continue;
                    rank += shadow * (0.78 * out + 0.55 * in);
                } else if (v >= cap)
                    continue;
                if (splice && r == suffix && y == d + 1) rank = -1;
                keys[cnt] = {rank, cnt};
                nodes[cnt++] = {r, v, s.extra + fee, y, t, f};
            }
        }
        if (!cnt) break;
        int target = min(cnt, width + width / 2);
        if (cnt > target) nth_element(keys, keys + target, keys + cnt);
        int id[W * 4]{};
        int distinct = 0;
        for (int h = 0; h < target; ++h) {
            const auto &s = nodes[keys[h].index];
            int p = int((s.rem ^ (s.x * 0x9e3779b97f4a7c15ULL)) * 0xbf58476d1ce4e5b9ULL >> 54);
            while (id[p]) {
                auto &a = keys[id[p] - 1];
                auto &b = nodes[a.index];
                if (s.rem == b.rem && s.x == b.x) {
                    if (s.spent < b.spent) a = keys[h];
                    break;
                }
                p = (p + 1) & (W * 4 - 1);
            }
            if (!id[p]) {
                keys[distinct] = keys[h];
                id[p] = ++distinct;
            }
        }
        if (distinct > width) nth_element(keys, keys + width, keys + distinct);
        live = min(width, distinct);
        for (int h = 0; h < live; ++h) {
            front[h] = nodes[keys[h].index];
            prevState[d + 1][h] = front[h].parent;
            choice[d + 1][h] = front[h].x;
        }
    }
}
} // namespace completion

// 返回在给定工作量内找到的最好切线候选，最终由原评分函数复核。
void solveRegion(const Route &s, int start, int end, const int *cuts, int count, bool rev, int visits) {
    length = end - start + 1;
    k = count;
    const auto &a = s.a;
    part[0] = {};
    part[0].last = rev ? a[end + 1] : a[start - 1];
    part[0].first = rev ? a[start - 1] : a[end + 1];
    part[0].low = part[0].high = 0;
    fill(owner, owner + n + 1, 0);
    fill(late, late + length + 2, 0);
    fill(possible, possible + length + 2, 0);
    for (int i = 1; i <= k; ++i) {
        Segment &b = part[i];
        b = {};
        int t = rev ? k - i : i - 1;
        b.l = cuts[t];
        b.r = cuts[t + 1] - 1;
        b.first = a[rev ? b.r : b.l];
        b.last = a[rev ? b.l : b.r];
        b.size = b.r - b.l + 1;
        b.low = 1;
        b.high = length + 1 - b.size;
        for (int j = b.l; j <= b.r; ++j) {
            int x = a[j];
            int offset = rev ? b.r - j : j - b.l;
            b.o += rev ? price[x] : len[x];
            b.p += rev ? len[x] : price[x];
            b.low = max(b.low, (rev ? end - hi[x] : lo[x] - start) + 1 - offset);
            b.high = min(b.high, (rev ? end - lo[x] : hi[x] - start) + 1 - offset);
            for (int y : (rev ? succ[x] : pred[x]))
                if (owner[y] && owner[y] != i) b.need |= 1ULL << owner[y];
            owner[x] = i;
        }
        late[b.high + 1] |= 1ULL << i;
        for (int j = b.low; j <= b.high; ++j) possible[j] |= 1ULL << i;
    }
    for (int j = 1; j <= length + 1; ++j) late[j] |= late[j - 1];
    ll old = 0;
    for (int i = 1; i <= k; ++i) {
        auto &b = part[i];
        for (Mask m = b.need; m; m &= m - 1) b.need |= part[__builtin_ctzll(m)].need;
        for (int j = 1; j < i; ++j) {
            auto &f = part[j];
            if ((b.need >> j & 1) || b.low + b.size > f.high) continue;
            ll diff = f.o * b.p - b.o * f.p;
            if (diff > 0) {
                f.costly |= 1ULL << i;
                inversion[j][i] = diff;
                old += diff;
            } else if (diff < 0) {
                b.costly |= 1ULL << j;
                inversion[i][j] = -diff;
            }
        }
    }
    Mask downstream[K]{};
    if (visits < 0) {
        for (int j = 1; j <= k; ++j)
            for (Mask m = part[j].need; m; m &= m - 1) downstream[__builtin_ctzll(m)] |= 1ULL << j;
    }
    const double invQ = 1.0 / max(1, s.quality);
    for (int i = 0; i <= k; ++i) {
        const auto &b = part[i];
        for (int j = 0; j <= k; ++j) {
            const auto &c = part[j];
            mat[i][j] = 10;
            if (i == j || (b.need >> j & 1)) continue;
            // 两段间有第三段必经，或端点还有依赖，不能把这种弧作为免费补全。
            if (visits < 0 && ((!i && c.need) || (!j && downstream[i]) || (downstream[i] & c.need))) continue;
            if (j && (i ? (b.low + b.size > c.high || b.high + b.size < c.low) : c.low > 1)) continue;
            if (!j && b.high + b.size <= length) continue;
            Edge e = rev ? edge[c.first][b.last] : edge[b.last][c.first];
            mat[i][j] = 2e-6 * e.risk - invQ * e.gain;
        }
    }
    AssignmentDual dual;
    auto assignment = minAssignment(k + 1, [](int i, int j) { return mat[i][j]; }, &dual);
    // 每对匹配行列的价格一增一减，指派目标不变。
    // 让替代出边、替代入边的最小残差接近，减少近零代价分支。
    for (int j = 0; j <= k; ++j) {
        int i = assignment.second[j];
        partner[j] = 1ULL << i;
        double row = 1, col = 1;
        for (int z = 0; z <= k; ++z) {
            if (z != j) row = min(row, mat[i][z] - dual.u[i] - dual.v[z]);
            if (z != i) col = min(col, mat[z][j] - dual.u[z] - dual.v[j]);
        }
        double shift = 0.5 * (row - col);
        dual.u[i] += shift;
        dual.v[j] -= shift;
    }
    scale = 1.0 / budget;
    cap = scale * old;
    for (int i = 0; i <= k; ++i) {
        for (int j = 0; j <= k; ++j) slack[i][j] = mat[i][j] - dual.u[i] - dual.v[j];
        cap += slack[i][i == k ? 0 : i + 1];
    }
    if (cap < 1e-12) return;
    if (visits >= 0)
        for (int i = 0; i <= k; ++i) {
            degree[i] = 0;
            for (int j = 1; j <= k; ++j) {
                if (mat[i][j] == 10 || slack[i][j] >= cap) continue;
                moves[i][degree[i]++] = {j, slack[i][j]};
            }
            sort(moves[i], moves[i] + degree[i], [](Arc x, Arc y) { return x.regret < y.regret; });
        }
    improved = false;
    work = visits;
    if (visits < 0)
        completion::run(old + (budget - s.cost), -visits);
    else
        dfs((~0ULL >> (63 - k)) ^ 1, 0, 1, 0, 0, 0, old + (budget - s.cost), 0);
    if (!improved) return;
    Route trial = s;
    int dst = start;
    for (int i = 0; i < k; ++i) {
        const auto &b = part[answer[rev ? k - 1 - i : i]];
        for (int j = b.l; j <= b.r; ++j) trial.a[dst++] = s.a[j];
    }
    trial.measure();
    record(trial);
}

void search(double until) {
    for (int it = 0; elapsed() < until; ++it) {
        int cnt = min(n, 15 + rnd(22));
        int span = min(n, cnt + (rnd(2) ? 0 : rnd(2 * cnt)));
        int l = 1 + rnd(n - span + 1);
        int cuts[K + 1];
        cuts[0] = l;
        cuts[cnt] = l + span;
        if (span == cnt) {
            for (int j = 1; j < cnt; ++j) cuts[j] = l + j;
        } else {
            bool chosen[N]{};
            auto weak = [&](int i) { return globalSearch::loss[best.a[i - 1]][best.a[i]]; };
            for (int j = 1; j < cnt; ++j) {
                int t;
                do t = l + 1 + rnd(span - 1);
                while (chosen[t]);
                for (int h = 0; h < 3; ++h) {
                    int v = l + 1 + rnd(span - 1);
                    if (!chosen[v] && weak(v) > weak(t)) t = v;
                }
                chosen[t] = true;
            }
            int p = 1;
            for (int j = l + 1; j < l + span; ++j)
                if (chosen[j]) cuts[p++] = j;
        }
        solveRegion(best, l, l + span - 1, cuts, cnt, rnd(2), 2200);
    }
}

// 交错轮扫。压段时只锁部分强连接；上一轮有改进则让邻区尽早看到新解。
// 未改进区域逐步提高宽度，避免在同一窗口里重复丢弃同一批状态。
void polish(double until, bool narrow) {
    completion::stopAt = until;
    int age[N]{}, queue[N], centers = 0;
    for (int p = 1; p <= n; p += 10) queue[centers++] = p;
    int revisit = 0;
    for (int turn = 0; elapsed() < until; ++turn) {
        int idx = turn % centers;
        swap(queue[idx], queue[idx + rnd(centers - idx)]);
        int pivot = min(n, queue[idx] + rnd(10));
        if (revisit) pivot = revisit, revisit = 0;
        int level = age[pivot] / 4;
        int width = level >= 4 && rnd(2) ? 144 : level >= 1 && rnd(3) ? 80 : 36;
        int kind = rnd(10);
        int cnt = min(n, 17 + rnd(17));
        if (kind < 5 || level >= 2) cnt = min(n, 25 + rnd(20));
        if (kind == 0 && level > 0) cnt = min(n, 38 + rnd(19));
        int span = cnt;
        if (kind >= 3) {
            int room = kind >= 8 && !narrow ? cnt * 2 : cnt / 2;
            span = min(n, cnt + rnd(room + 1));
        }
        int l = clamp(pivot - rnd(span / 2 + 1) - span / 4, 1, n - span + 1);
        int cuts[K + 1];
        cuts[0] = l;
        cuts[cnt] = l + span;
        if (span == cnt) {
            for (int j = 1; j < cnt; ++j) cuts[j] = l + j;
        } else {
            auto weak = [&](int p) { return globalSearch::loss[best.a[p - 1]][best.a[p]]; };
            // 先随机排列所有内部切口，再以小锦标赛选择，避免重复抽到已选切口。
            int pool[N], left = span - 1;
            iota(pool, pool + left, l + 1);
            for (int j = 1; j < cnt; ++j) {
                int t = rnd(left);
                for (int h = 0; h < 3; ++h) {
                    int v = rnd(left);
                    if (weak(pool[v]) > weak(pool[t])) t = v;
                }
                cuts[j] = pool[t];
                pool[t] = pool[--left];
            }
            sort(cuts + 1, cuts + cnt);
        }
        completion::shadow = rnd(6) == 0 ? 0.0 : 1.0;
        double old = bestValue;
        solveRegion(best, l, l + span - 1, cuts, cnt, rnd(2), -width);
        if (bestValue > old) {
            fill(age + l, age + l + span, 0);
            if (rnd(2)) revisit = rnd(2) ? l : l + span - 1;
        } else
            for (int i = l; i < l + span; ++i) ++age[i];
    }
}
} // namespace relink

// 把偏序覆盖成若干条链。每次从某一条链取出链头，结清它在各双链投影中的增量。

namespace chainPath {
using namespace globalSearch;
constexpr ll big = 1LL << 55;
vector<vector<int>> chains;
int matched[N], stamp[N], nextJob[N], owner[N], head[N];
int startDate[N], endDate[N];
ll fee[N][N], lower;
bitset<N> forced[N];
bool reverseOrder;

bool earlier(int x, int y) { return reverseOrder ? forced[x][y] : forced[y][x]; }

bool augment(int x, int epoch) {
    for (int y = 1; y <= n; ++y) {
        if (stamp[y] == epoch || !earlier(x, y)) continue;
        stamp[y] = epoch;
        if (!matched[y] || augment(matched[y], epoch)) {
            matched[y] = x;
            return true;
        }
    }
    return false;
}

void cover() {
    // 若 hi[y] ≤ lo[x]，两项又不能共用同一个位置，则 y 必须排在 x 前面。
    for (int x = 1; x <= n; ++x) {
        forced[x] = before[x];
        for (int y = 1; y <= n; ++y)
            if (x != y && hi[y] <= lo[x]) forced[x].set(y);
    }
    for (int k = 1; k <= n; ++k)
        for (int x = 1; x <= n; ++x)
            if (forced[x][k]) forced[x] |= forced[k];
    chains.clear();
    fill(matched, matched + n + 1, 0);
    fill(stamp, stamp + n + 1, 0);
    fill(nextJob, nextJob + n + 1, 0);
    for (int x = 1; x <= n; ++x) augment(x, x);
    for (int y = 1; y <= n; ++y)
        if (matched[y]) nextJob[matched[y]] = y;
    for (int x = 1; x <= n; ++x)
        if (!matched[x]) {
            head[chains.size()] = x;
            vector<int> chain;
            for (int y = x; y; y = nextJob[y]) {
                owner[y] = int(chains.size());
                chain.push_back(y);
            }
            chains.push_back(move(chain));
        }
}

ll O(int x) { return reverseOrder ? price[x] : len[x]; }

ll P(int x) { return reverseOrder ? len[x] : price[x]; }

// 对两条链逆推最小交错费用。另一条链头为 y 时，先取 x 相对最优续排多付 fee[x][y]。

ll project(const vector<int> &a, const vector<int> &b) {
    int h = int(a.size()), w = int(b.size());
    static ll d[N][N], l[N], r[N];
    l[0] = r[0] = 0;
    for (int i = 0; i < h; ++i) l[i + 1] = l[i] + O(a[i]);
    for (int j = 0; j < w; ++j) r[j + 1] = r[j] + O(b[j]);
    d[h][w] = 0;
    for (int i = h; i >= 0; --i) {
        for (int j = w; j >= 0; --j) {
            if (i == h && j == w) continue;
            int x = i == h ? 0 : a[i], y = j == w ? 0 : b[j];
            int at = i + j + 1;
            int outside = n - h - w;
            ll u = big, v = big;
            if (x && !earlier(y, x) && at <= endDate[x] && at + outside >= startDate[x])
                u = d[i + 1][j] + r[j] * P(x);
            if (y && !earlier(x, y) && at <= endDate[y] && at + outside >= startDate[y])
                v = d[i][j + 1] + l[i] * P(y);
            ll z = d[i][j] = min({big, u, v});
            // 不可行的转移已由全局入度和位置窗排除，无需把无穷大存进增量表。

            if (x && y) {
                fee[x][y] = u >= big ? 0 : u - z;
                fee[y][x] = v >= big ? 0 : v - z;
            }
        }
    }
    return d[0][0];
}

void prepareChains(bool rev) {
    reverseOrder = rev;
    cover();
    for (int x = 1; x <= n; ++x) {
        fill(fee[x], fee[x] + n + 1, 0);
        startDate[x] = rev ? n + 1 - hi[x] : lo[x];
        endDate[x] = rev ? n + 1 - lo[x] : hi[x];
    }
    lower = fixedCost;
    for (int i = 0; i < int(chains.size()); ++i) {
        ll prefix = 0;
        for (int x : chains[i]) {
            lower += prefix * P(x);
            prefix += O(x);
        }
        for (int j = 0; j < i; ++j) lower += project(chains[i], chains[j]);
    }
}

ll trace(const Route &s) {
    int first[N]{};
    copy(head, head + chains.size(), first);
    ll cost = lower;
    for (int i = 1; i <= n; ++i) {
        int x = s.a[reverseOrder ? n + 1 - i : i];
        if (first[owner[x]] != x) return -1;
        for (int j = 0; j < int(chains.size()); ++j) cost += fee[x][first[j]];
        first[owner[x]] = nextJob[x];
    }
    return cost;
}

struct Walk {
    array<short, N> first{}, degree{}, deadlines{}, order{};
    array<ll, N> pay{};
    uint64_t maskHash = 0;
    ll extra = 0;
    double score = 0;
};

struct Option {
    int parent, x;
    double score;
    ll extra;
    uint64_t hash;
};

// 按各链的进度与末任务去重。束宽只限制保留的前缀数，不保证找到全局最优。

void solve(bool rev, int width, double until) {
    prepareChains(rev);
    if (lower > budget || trace(best) != best.cost || elapsed() >= until) return;
    int count = int(chains.size());
    vector<Walk> layer(width), next(width);
    auto &root = layer.front();
    for (int i = 0; i < count; ++i) {
        root.first[i] = short(head[i]);
        for (int j = 0; j < count; ++j) root.pay[i] += fee[head[i]][head[j]];
    }
    for (int x = 1; x <= n; ++x) {
        ++root.deadlines[endDate[x]];
        root.degree[x] = short((rev ? succ[x] : pred[x]).size());
    }
    vector<Option> pool;
    pool.reserve(width * 6);
    int live = 1;
    int epoch[8192]{};
    uint64_t seen[8192]{};
    for (int t = 1; t <= n; ++t) {
        if ((t & 7) == 0 && elapsed() >= until) return;
        pool.clear();
        for (int z = 0; z < live; ++z) {
            auto &state = layer[z];
            int stop = t, left = 0;
            for (; stop <= n; ++stop) {
                left += 1 - state.deadlines[stop];
                if (left == 0) break;
            }
            int prev = state.order[t - 1], used = 0;
            Option keep[7];
            for (int i = 0; i < count; ++i) {
                int x = state.first[i];
                if (!x || state.degree[x] || t < startDate[x] || endDate[x] > stop) continue;
                int a = rev ? x : prev, b = rev ? prev : x;
                if (loss[a][b] >= 1e20) continue;
                double val = state.score + loss[a][b] - charge[a][b];
                if (used == 6 && val >= keep[5].score) continue;
                ll more = state.pay[i];
                if (lower + state.extra + more > budget) continue;
                val += more / double(budget);
                if (t == n) val += rev ? loss[0][x] - charge[0][x] : loss[x][0] - charge[x][0];
                int r = used;
                while (r && keep[r - 1].score > val) {
                    keep[r] = keep[r - 1];
                    --r;
                }
                keep[r] = {z, x, val, state.extra + more, state.maskHash ^ fingerprint[x]};
                used = min(6, used + 1);
            }
            pool.insert(pool.end(), keep, keep + used);
        }
        if (pool.empty()) return;
        sort(pool.begin(), pool.end(), [](const Option &a, const Option &b) { return a.score < b.score; });
        live = 0;
        for (const auto &v : pool) {
            int x = v.x;
            uint64_t key = v.hash + x * 0x94d049bb133111ebULL;
            int slot = int(key & 8191);
            while (epoch[slot] == t && seen[slot] != key) slot = (slot + 1) & 8191;
            if (epoch[slot] == t) continue;
            epoch[slot] = t;
            seen[slot] = key;
            auto &s = next[live++];
            s = layer[v.parent];
            int idx = owner[x], u = nextJob[x];
            s.first[idx] = short(u);
            ll value = 0;
            for (int j = 0; j < count; ++j) {
                int h = s.first[j];
                s.pay[j] += fee[h][u] - fee[h][x];
                value += fee[u][h];
            }
            s.pay[idx] = value;
            s.order[t] = short(x);
            s.maskHash = v.hash;
            s.score = v.score;
            s.extra = v.extra;
            --s.deadlines[endDate[x]];
            for (int y : (rev ? pred[x] : succ[x])) --s.degree[y];
            if (live == width) break;
        }
        layer.swap(next);
    }
    for (int i = 0; i < live; ++i) {
        Route s;
        for (int k = 1; k <= n; ++k) s.a[rev ? n + 1 - k : k] = layer[i].order[k];
        s.measure();
        if (s.cost == lower + layer[i].extra) record(s);
    }
}
} // namespace chainPath

// 常规降费仍没有进入预算时，按可交换的槽位分组，保留组外任务的实际位置。

namespace rescue13 {
using Slots = vector<int>;
vector<Slots> hard;

bool valid(const Route &s) {
    int at[N]{};
    for (int i = 1; i <= n; ++i) {
        int x = s.a[i];
        if (x < 1 || x > n || at[x] || i < lo[x] || i > hi[x]) return false;
        for (int y : pred[x])
            if (!at[y]) return false;
        at[x] = i;
    }
    return true;
}

// 若位置 i 的任务允许放在 j，则连边 i → j。重排是若干个环，只能使用强连通分量内部的边。

vector<Slots> components() {
    bitset<N> reach[N], used;
    for (int i = 1; i <= n; ++i) {
        int x = cheapest.a[i];
        for (int j = lo[x]; j <= hi[x]; ++j) reach[i].set(j);
    }
    for (int k = 1; k <= n; ++k)
        for (int i = 1; i <= n; ++i)
            if (reach[i][k]) reach[i] |= reach[k];
    vector<Slots> result;
    for (int i = 1; i <= n; ++i)
        if (!used[i]) {
            Slots block;
            for (int j = i; j <= n; ++j)
                if (reach[i][j] && reach[j][i]) {
                    block.push_back(j);
                    used.set(j);
                }
            if (block.size() > 1) result.push_back(move(block));
        }
    sort(result.begin(), result.end(), [](const Slots &a, const Slots &b) { return a.size() < b.size(); });
    return result;
}

// 每条链已取的任务数构成混合进制状态。bins 为 0 时只保留强制的链，
// 否则把多条链按原序合并，缩小状态空间。超时或超出容量就放弃本次重排。

bool weave(const Slots &slots, int bins, int cap, double until) {
    if (elapsed() >= until) return false;
    const auto &a = cheapest.a;
    int label[N]{}, step[N], at[N], left[N], right[N];
    int count = 0, states = 1;
    vector<int> seq[N];
    bitset<N> remaining;
    for (int t : slots) {
        int x = a[t], &g = label[chainPath::owner[x]];
        if (!g) g = bins ? 1 + rnd(bins) : 1 + count++;
        seq[g].push_back(x);
        remaining.set(x);
    }
    if (bins) count = bins;
    for (int j = 1; j <= count; ++j) {
        int radix = 1 + int(seq[j].size());
        if (states > cap / radix) return false;
        step[j] = states;
        states *= radix;
    }
    if (states == int(slots.size()) + 1) return true;
    ll outsideLen[N]{}, outsidePrice[N]{};
    for (int t = 1; t <= n; ++t) {
        int x = a[t];
        at[x] = t;
        outsideLen[t] = outsideLen[t - 1] + (remaining[x] ? 0 : len[x]);
        outsidePrice[t] = outsidePrice[t - 1] + (remaining[x] ? 0 : price[x]);
    }
    for (int t : slots) {
        int x = a[t];
        left[x] = lo[x];
        right[x] = hi[x];
        for (int y : pred[x])
            if (!remaining[y]) left[x] = max(left[x], at[y] + 1);
        for (int y : succ[x])
            if (!remaining[y]) right[x] = min(right[x], at[y] - 1);
    }
    vector<ll> dp(states, LLONG_MAX);
    vector<short> last(states);
    int digit[N]{}, used = 0;
    ll prefix = 0;
    dp[0] = 0;
    for (int id = 0; id + 1 < states; ++id) {
        if (!(id & 2047) && elapsed() >= until) return false;
        if (dp[id] != LLONG_MAX) {
            int t = slots[used];
            ll l = prefix + outsideLen[t], p = outsidePrice[n] - outsidePrice[t];
            for (int j = 1; j <= count; ++j)
                if (digit[j] < int(seq[j].size())) {
                    int x = seq[j][digit[j]];
                    if (t < left[x] || t > right[x] || (before[x] & remaining).any()) continue;
                    int next = id + step[j];
                    ll v = dp[id] + l * price[x] + p * len[x];
                    if (v < dp[next]) dp[next] = v, last[next] = short(x);
                }
        }
        // 混合进制计数器进一位，同步维护余集和前缀输出量。
        for (int j = 1; j <= count; ++j) {
            if (digit[j] < int(seq[j].size())) {
                int x = seq[j][digit[j]++];
                remaining.reset(x);
                prefix += len[x];
                ++used;
                break;
            }
            for (int x : seq[j]) {
                remaining.set(x);
                prefix -= len[x];
                --used;
            }
            digit[j] = 0;
        }
    }
    if (dp.back() == LLONG_MAX) return false;
    Route r = cheapest;
    int id = states - 1;
    for (auto i = slots.rbegin(); i != slots.rend(); ++i) {
        int x = r.a[*i] = last[id];
        id -= step[label[chainPath::owner[x]]];
    }
    if (!valid(r)) return false;
    r.measure();
    if (r.cost < cheapest.cost) record(r);
    return true;
}

void run(int pass, double until) {
    if (best.cost <= budget || elapsed() >= until) return;
    if (!pass) {
        if (!valid(cheapest)) return;
        chainPath::reverseOrder = false;
        chainPath::cover();
        hard.clear();
        for (const Slots &v : components()) {
            if (best.cost <= budget || elapsed() >= until) return;
            if (!weave(v, 0, 4800000, until)) hard.push_back(v);
        }
    }
    // 大分量交替尝试全局分组和小段精确重排。
    until = min(until, elapsed() + 0.085);
    for (int it = 0; it < 8; ++it) {
        for (const Slots &v : hard) {
            if (best.cost <= budget || elapsed() >= until) return;
            int m = int(v.size());
            if (it % 2 == 0) {
                weave(v, m <= 165 ? 3 : 2, 200000, until);
            } else {
                int k = min(m, 13);
                int l = rnd(m - k + 1);
                Slots block(v.begin() + l, v.begin() + l + k);
                weave(block, 0, 8192, until);
            }
        }
    }
}
} // namespace rescue13

// 选取等长且互不相邻的路径段。两侧邻居固定，接缝收益可以按槽相加，
// 跨段的费用还要在指派后一起结算。

namespace slot13 {

struct Stats {
    int passes = 0, active = 0, live = 0, span = 0, components = 0, match = 0, wins = 0;
    int arcs = 0, moves = 0, cycles = 0, maxCycle = 0, far = 0, wholeOver = 0, subset = 0;
    ll maxCross = 0, maxError2 = 0;
};

enum Pick { Blind, Live, Structured };

struct Options {
    Pick pick = Structured;
    int maxRounds = 4096;
    bool blocks = true, subsets = true;
    unsigned rng = 0xa3d61c91u;
};

struct Unit {
    int at, left, right;
    ll out, pin, prefix, suffix;

    bool accepts(int t) const { return left <= t && t <= right; }
};

struct Change {
    int g = 0, r = 0;
    ll c = 0;

    void add(Change v, int sign = 1) {
        g += sign * v.g;
        r += sign * v.r;
        c += sign * v.c;
    }
};

struct Solver {
    Options opt;
    Stats st;
    Route src;
    int d, pos[N];
    ll lpre[N], ppre[N];
    vector<Unit> slots;
    vector<int> from;
    double lambda = 1;

    unsigned roll() {
        auto &x = opt.rng;
        x ^= x << 13;
        x ^= x >> 17;
        x ^= x << 5;
        return x;
    }

    // 段内边保留，只重算两个端点与固定邻居的接缝。
    Edge ports(const Unit &u, const Unit &v) const {
        auto &a = src.a;
        Edge e = edge[a[v.at - 1]][a[u.at]], f = edge[a[u.at + d - 1]][a[v.at + d]];
        return {e.gain + f.gain, e.risk + f.risk};
    }

    // 顺序费用的一阶项乘二。互换两段时精确，多个段组成环时还需补交叉项。

    ll linear2(const Unit &u, const Unit &v) const {
        return (u.pin - v.pin) * (2 * v.prefix + v.out) + (u.out - v.out) * (2 * v.suffix + v.pin);
    }

    bool select(int round) {
        src = best;
        d = opt.blocks ? (round % 6 == 1 ? 2 : round % 6 == 4 ? 3 : 1) : 1;
        if (n < 2 * d + 1) return false;
        auto &a = src.a;
        lpre[0] = ppre[0] = 0;
        for (int t = 1; t <= n; ++t) {
            int x = a[t];
            pos[x] = t;
            lpre[t] = lpre[t - 1] + len[x];
            ppre[t] = ppre[t - 1] + price[x];
        }
        // 段内依赖天然满足，只有外部依赖会限制整段的起点。
        int last = n - d + 1;
        vector<Unit> pool(last + 1);
        int avail[N]{}, start[N]{};
        for (int t = 1; t <= last; ++t) {
            auto &b = pool[t];
            b = {t,
                 1,
                 last,
                 lpre[t + d - 1] - lpre[t - 1],
                 ppre[t + d - 1] - ppre[t - 1],
                 lpre[t - 1],
                 ppre[n] - ppre[t + d - 1]};
            for (int j = 0; j < d; ++j) {
                int x = a[t + j];
                b.left = max(b.left, lo[x] - j);
                b.right = min(b.right, hi[x] - j);
                for (int y : pred[x])
                    if (pos[y] < t) b.left = max(b.left, pos[y] + 1 - j);
                for (int y : succ[x])
                    if (pos[y] >= t + d) b.right = min(b.right, pos[y] - 1 - j);
            }
            bool ok = t - b.left > d || b.right - t > d;
            avail[t] = avail[t - 1] + ok;
            if (ok) {
                ++start[b.left];
                --start[b.right + 1];
            }
        }
        if (!round) st.active = avail[last];
        if (avail[last] < 2) return false;
        // 先排除没有替代位置的段，再用区间 DP 选槽。每段右侧留一个固定任务。

        int f[N]{}, take[N]{}, inside = 0;
        for (int t = 1; t <= last; ++t) {
            inside += start[t];
            auto &b = pool[t];
            bool live = avail[t] != avail[t - 1];
            int other = avail[b.right] - avail[b.left - 1] - live;
            bool keep = opt.pick == Blind || (live && (opt.pick == Live || (inside >= 2 && other > 0)));
            int weight = 1 + int(roll() % 4096);
            if (opt.pick == Structured) weight += round ? 600 : 4096;
            int score = f[max(0, t - d - 1)] + weight;
            f[t] = f[t - 1];
            if (keep && score > f[t]) {
                f[t] = score;
                take[t] = 1;
            }
        }
        slots.clear();
        int id[N]{};
        for (int t = last; t > 0;) {
            if (!take[t]) {
                --t;
                continue;
            }
            if (avail[t] != avail[t - 1]) slots.push_back(pool[t]);
            t -= d + 1;
        }
        reverse(slots.begin(), slots.end());
        if (slots.size() < 2) return false;
        for (int i = 0; i < (int)slots.size(); ++i)
            for (int j = 0; j < d; ++j) id[a[slots[i].at + j]] = i + 1;
        // 在原序的两个端点之间选一道分界，保证只执行部分指派环时也满足跨段依赖。

        for (auto &u : slots)
            for (int j = 0; j < d; ++j) {
                int x = a[u.at + j];
                for (int y : succ[x])
                    if (id[y] && id[y] != id[x]) {
                        auto &v = slots[id[y] - 1];
                        int cut = pos[x] + int(roll() % unsigned(pos[y] - pos[x]));
                        u.right = min(u.right, cut - j);
                        v.left = max(v.left, cut + 1 - (pos[y] - v.at));
                    }
            }
        return true;
    }

    // 在单个强连通分量内做指派。费用相同时优先取未匹配的列。

    void assign(const vector<int> &ids) {
        int m = (int)ids.size();
        ++st.components;
        st.span = max(st.span, slots[ids.back()].at - slots[ids.front()].at);
        vector<double> w(m * m, 1e30);
        double inv = 1. / max(1, src.quality);
        for (int j = 0; j < m; ++j) {
            auto &v = slots[ids[j]];
            auto old = ports(v, v);
            for (int i = 0; i < m; ++i) {
                auto &u = slots[ids[i]];
                if (!u.accepts(v.at)) continue;
                st.arcs += (i != j);
                auto e = ports(u, v);
                w[i * m + j] = (old.gain - e.gain) * inv + 2e-6 * (e.risk - old.risk)
                               + lambda * linear2(u, v) * (.5 / budget);
            }
        }
        double u[N]{}, v[N]{}, dist[N];
        int mate[N], parent[N], freeCol[N], visited[N];
        fill_n(mate, m + 1, -1);
        for (int r = 0; r < m; ++r) {
            iota(freeCol, freeCol + m, 0);
            fill_n(dist, m, 1e31);
            int c = m, k = m;
            mate[c] = r;
            do {
                visited[m - k] = c;
                int x = mate[c], idx = 0;
                const double *row = &w[x * m];
                double step = 1e32;
                for (int p = 0; p < k; ++p) {
                    int j = freeCol[p];
                    double z = row[j] - u[x] - v[j];
                    if (z < dist[j]) {
                        dist[j] = z;
                        parent[j] = c;
                    }
                    if (dist[j] < step || (dist[j] == step && mate[j] < 0)) step = dist[j], idx = p;
                }
                for (int p = 0; p <= m - k; ++p) {
                    int j = visited[p];
                    u[mate[j]] += step;
                    v[j] -= step;
                }
                for (int p = 0; p < k; ++p) dist[freeCol[p]] -= step;
                c = freeCol[idx];
                freeCol[idx] = freeCol[--k];
            } while (mate[c] >= 0);
            while (c != m) {
                mate[c] = mate[parent[c]];
                c = parent[c];
            }
        }
        for (int j = 0; j < m; ++j) from[ids[j]] = ids[mate[j]];
    }

    // 完美指派分解成环，跨强连通分量的边一定用不到。

    void match() {
        int k = (int)slots.size(), tin[N]{}, low[N], stack[N], top = 0, tick = 0, total = 0;
        bool on[N]{};
        from.resize(k);
        iota(from.begin(), from.end(), 0);
        auto visit = [&](auto &&self, int i) -> void {
            stack[top++] = i;
            on[i] = true;
            low[i] = tin[i] = ++tick;
            for (int j = 0; j < k; ++j)
                if (slots[i].accepts(slots[j].at)) {
                    if (!tin[j])
                        self(self, j), low[i] = min(low[i], low[j]);
                    else if (on[j])
                        low[i] = min(low[i], tin[j]);
                }
            if (low[i] != tin[i]) return;
            vector<int> ids;
            do {
                int j = stack[--top];
                ids.push_back(j);
                on[j] = false;
            } while (ids.back() != i);
            if (ids.size() > 1) {
                sort(ids.begin(), ids.end());
                total += (int)ids.size();
                assign(ids);
            }
        };
        for (int i = 0; i < k; ++i)
            if (!tin[i]) visit(visit, i);
        st.live = max(st.live, total);
        ++st.match;
    }

    // 按环分解真实费用变化。仅看一阶项，甚至可能把超预算误判成可行。

    void evaluate() {
        int k = (int)slots.size(), id[N]{}, c = 0;
        for (int i = 0; i < k; ++i)
            if (from[i] != i && !id[i]) {
                ++c;
                int size = 0;
                for (int j = i; !id[j]; j = from[j]) id[j] = c, ++size;
                st.maxCycle = max(st.maxCycle, size);
            }
        if (!c) {
            lambda = 1 + (lambda - 1) * .5;
            return;
        }
        st.cycles += c;
        vector<Change> own(c + 1);
        vector<ll> cross((c + 1) * (c + 1));
        auto pairCost = [&](int i, int j) -> ll & { return cross[i * (c + 1) + j]; };
        ll dl[N]{}, predicted = 0;
        Change all;
        for (int j = 0; j < k; ++j)
            if (int t = id[j]) {
                auto &v = slots[j], &u = slots[from[j]];
                Edge x = ports(u, v), y = ports(v, v);
                dl[j] = u.out - v.out;
                ll dp = u.pin - v.pin;
                predicted += linear2(u, v);
                own[t].add({x.gain - y.gain, x.risk - y.risk, dp * v.prefix + dl[j] * v.suffix});
                for (int i = 0; i < j; ++i)
                    if (int h = id[i]) {
                        ll dc = dl[i] * dp;
                        if (h == t)
                            own[t].c += dc;
                        else
                            pairCost(h, t) += dc, pairCost(t, h) += dc;
                    }
            }
        for (int i = 1; i <= c; ++i) {
            all.add(own[i]);
            for (int j = 1; j < i; ++j) {
                all.c += pairCost(i, j);
                st.maxCross = max(st.maxCross, abs(pairCost(i, j)));
            }
        }
        st.maxError2 = max(st.maxError2, abs(predicted - 2 * all.c));
        bool over = src.cost + all.c > budget;
        st.wholeOver += over;
        lambda = over ? min(256., lambda * 1.6) : max(1., lambda * .82);
        auto value = [&](Change z) {
            if (src.cost + z.c > budget || src.quality + z.g <= 0) return -1e99;
            return log(double(src.quality + z.g)) - 2e-6 * (src.risk + z.r)
                   - (src.cost + z.c) / double(budget);
        };
        double top = src.value();
        vector<char> chosen(c + 1, 1), keep;
        Change result;
        auto test = [&](Change z) {
            double score = value(z);
            if (score > top + 1e-14) {
                top = score;
                keep = chosen;
                result = z;
            }
        };
        test(all);
        if (opt.subsets && c >= 2) {
            if (c <= 10) {
                // 环数不超过 10 时枚举全部环子集。
                auto walk = [&](auto &&self, int i, Change z) -> void {
                    if (i > c) {
                        test(z);
                        return;
                    }
                    chosen[i] = 0;
                    self(self, i + 1, z);
                    chosen[i] = 1;
                    z.add(own[i]);
                    for (int j = 1; j < i; ++j)
                        if (chosen[j]) z.c += pairCost(i, j);
                    self(self, i + 1, z);
                };
                walk(walk, 1, Change{});
            } else {
                // 环多时，分别从全集删环和从空集加环。
                for (int dir : {-1, 1}) {
                    fill(chosen.begin(), chosen.end(), dir < 0);
                    Change cur = dir < 0 ? all : Change{};
                    vector<Change> inc = own;
                    if (dir < 0)
                        for (int i = 1; i <= c; ++i)
                            for (int j = 1; j <= c; ++j) inc[i].c += pairCost(i, j);
                    for (int step = 1; step < c; ++step) {
                        int take = 0;
                        double mx = -1e100;
                        for (int j = 1; j <= c; ++j)
                            if (bool(chosen[j]) == (dir < 0)) {
                                auto z = inc[j];
                                double cost = z.c / double(budget);
                                double w =
                                    dir * (z.g / double(max(1, src.quality + cur.g)) - 2e-6 * z.r - cost);
                                if (src.cost + cur.c + dir * z.c > budget) w -= 1 + max(0., dir * cost);
                                if (w > mx) mx = w, take = j;
                            }
                        chosen[take] ^= 1;
                        cur.add(inc[take], dir);
                        test(cur);
                        for (int j = 1; j <= c; ++j) inc[j].c += dir * pairCost(j, take);
                    }
                }
            }
        }
        if (keep.empty()) return;
        Route r = src;
        for (int j = 0; j < k; ++j)
            if (id[j] && keep[id[j]]) {
                int t = slots[j].at, b = slots[from[j]].at;
                copy_n(src.a.begin() + b, d, r.a.begin() + t);
                ++st.moves;
                st.far = max(st.far, abs(t - b));
            }
        r.measure();
        if (r.cost != src.cost + result.c || r.quality != src.quality + result.g
            || r.risk != src.risk + result.r)
            return;
        if (r.cost <= budget && r.value() > src.value()) {
            record(r);
            ++st.wins;
            st.subset += bool(count(keep.begin() + 1, keep.end(), 0));
        }
    }

    Stats run(double until) {
        if (best.cost > budget) return st;
        for (int it = 0; it < opt.maxRounds && elapsed() < until; ++it) {
            ++st.passes;
            if (!select(it)) continue;
            match();
            evaluate();
        }
        return st;
    }
};

inline Stats run(double until, Options opt = {}) {
    Solver s;
    s.opt = opt;
    return s.run(until);
}

// 估计可以远距离互换的位置数，只用来决定是否给分散槽位指派预留时间。
struct Space {
    int movable = 0, distant = 0, span = 0;

    bool sparse() const { return 3 * movable <= 2 * n && distant >= 2; }
};

inline Space probe(const Route &r) {
    int where[N], left[N], right[N], count[N]{};
    for (int t = 1; t <= n; ++t) where[r.a[t]] = t;
    for (int t = 1; t <= n; ++t) {
        int x = r.a[t];
        left[t] = lo[x];
        right[t] = hi[x];
        for (int y : pred[x]) left[t] = max(left[t], where[y] + 1);
        for (int y : succ[x]) right[t] = min(right[t], where[y] - 1);
        count[t] = count[t - 1] + (t - left[t] >= 2 || right[t] - t >= 2);
    }
    Space f;
    int first = 0, radius = max(2, int(sqrt(n) * 2));
    for (int t = 1; t <= n; ++t)
        if (count[t] != count[t - 1]) {
            int l = left[t], h = right[t];
            if (count[h] - count[l - 1] <= 1) continue;
            ++f.movable;
            if (!first) first = t;
            f.span = t - first;
            if ((t - l >= radius && count[t - radius] != count[l - 1])
                || (h - t >= radius && count[h] != count[t + radius - 1]))
                ++f.distant;
        }
    return f;
}
} // namespace slot13

// 跨固定位置重排。把参考序中该排却还没排的任务暂时留在余集里，限制同时拖欠的个数。
namespace pinDP {
using I = ll;
using M = uint64_t;

inline M bit(int i) { return 1ULL << i; }

inline int first(M x) { return __builtin_ctzll(x); }

struct Portals {
    static constexpr int H = 16, L = 24;

    struct Mask {
        M a[8]{};

        void flip(int i) { a[i >> 6] ^= bit(i & 63); }

        bool test(int i) const { return (a[i >> 6] >> (i & 63)) & 1; }

        bool intersects(const Mask &b) const {
            M x = 0;
            for (int i = 0; i < 8; ++i) x |= a[i] & b.a[i];
            return x != 0;
        }
    };

    struct Node {
        M hash;
        float g, key;
        int par;
        int16_t last, runs;
    };

    struct Link {
        int16_t j;
        uint16_t par;
    };

    bitset<N> direct[N];
    int *seed;
    double until;
    vector<Node> cur, next;
    vector<Link> hist;
    vector<Mask> rem, rem2;
    int step, width;
    static constexpr int cap = H, Kout = 10;
    int job[N], lo[N], hi[N], po[N], pp[N], o[N], p[N], latest[N], np[N], list[N][L], stamp[N], seen[N]{},
        version = 0;
    Mask pre[N];
    M id[N];
    float edge[N][N], shift[N][N], bonus[N], future[N][N];
    double mult;

    void init() {
        mt19937_64 rnd(7712345);
        double den = max(1., ::best.quality * .001);
        mult = den / budget;
        job[0] = job[n + 1] = 0;
        po[0] = pp[0] = 0;
        for (int j = 1; j <= n; ++j) {
            id[j] = rnd();
            pre[j] = {};
            int u = job[j] = seed[step == 1 ? j : n + 1 - j];
            o[j] = step == 1 ? len[u] : price[u];
            p[j] = step == 1 ? price[u] : len[u];
            lo[j] = step == 1 ? (::lo)[u] : n + 1 - (::hi)[u];
            hi[j] = step == 1 ? (::hi)[u] : n + 1 - (::lo)[u];
            po[j] = po[j - 1] + o[j];
            pp[j] = pp[j - 1] + p[j];
            latest[j] = 0;
            for (int i = 1; i < j; ++i)
                if (step == 1 ? direct[u][job[i]] : direct[job[i]][u]) {
                    pre[j].flip(i);
                    lo[j] = max(lo[j], lo[i] + 1);
                    latest[j] = i;
                }
        }
        for (int j = n; j >= 1; --j)
            for (int i = 1; i < j; ++i)
                if (pre[j].test(i)) hi[i] = min(hi[i], hi[j] - 1);
        float base[N];
        auto cost = [&](int i, int j) {
            if (step < 0) swap(i, j);
            return float(2e-6 * den * ::edge[job[i]][job[j]].risk - .001 * ::edge[job[i]][job[j]].gain);
        };
        for (int i = 0; i <= n; ++i) base[i] = cost(i, i + 1);
        for (int i = 0; i <= n; ++i)
            for (int j = 1; j <= n + 1; ++j) {
                edge[i][j] = cost(i, j) - .5f * (base[i] + base[j - 1]);
                if (i == j || pre[i].test(j)) edge[i][j] = 1e6f;
                if (i >= 1 && j <= n)
                    shift[i][j] = j <= i ? 0.f
                                         : float(mult
                                                 * (I(o[j]) * (pp[j - 1] - pp[i - 1])
                                                    - I(p[j]) * (po[j - 1] - po[i - 1])));
            }
        {
            int choices[N];
            for (int j = 1; j <= n; ++j) {
                int nc = 0;
                for (int k = 1; k <= n; ++k)
                    if (k != j && k != j + 1 && lo[j] < hi[k] && hi[j] + 1 >= lo[k] && !pre[j].test(k))
                        choices[nc++] = k;
                int keep = min(18, nc);
                if (keep < nc)
                    nth_element(choices, choices + keep, choices + nc,
                                [&](int x, int y) { return edge[j][x] < edge[j][y]; });
                if (j != n) choices[keep++] = j + 1;
                for (int t = lo[j]; t <= hi[j]; ++t) {
                    if (t == n) {
                        future[t][j] = edge[j][n + 1];
                        continue;
                    }
                    float cost = 19;
                    for (int i = 0; i < keep; ++i) {
                        int x = choices[i];
                        if (x > t && lo[x] <= t + 1)
                            cost = min(cost, edge[j][x] + max(-6.f, shift[t + 1][x]));
                    }
                    future[t][j] = max(cost, -19.f);
                }
            }
        }
        fill_n(stamp, n + 1, 0);
    }

    void propose(int last, int t) {
        // 按接缝收益和提前搬到第 t 位的估计费用，给每个末任务选一组后继。

        if (stamp[last] == t) return;
        stamp[last] = t;
        float best[L + 1];
        int *dst = list[last], k = 0;
        for (int j = t; j <= n; ++j) {
            if (lo[j] > t) continue;
            float value = edge[last][j] + bonus[j];
            if (k == Kout && value >= best[k - 1]) continue;
            int b = min(k, Kout - 1);
            while (b > 0 && value < best[b - 1]) {
                best[b] = best[b - 1];
                dst[b] = dst[b - 1];
                --b;
            }
            dst[b] = j;
            best[b] = value;
            if (k < Kout) ++k;
        }
        np[last] = k;
    }

    int pass(float bias, float lag) {
        init();
        cur.resize(width);
        next.resize(size_t(width) * (Kout + H + 4));
        hist.resize(size_t(n) * width);
        rem.resize(width);
        rem2.resize(width);
        Mask orig{};
        for (int i = 1; i <= n; ++i) orig.flip(i);
        rem[0] = orig;
        cur[0] = {0, 0, 0, 0, 0, 0};
        int live = 1, finish = 0, last = 0, par = 0;
        float best = -1e-4f;
        for (int t = 1; t <= n; ++t) {
            if (elapsed() >= until) break;
            int nc = 0, keep = -1;
            for (int j = t; j <= n; ++j) {
                float price = shift[t][j];
                bonus[j] = max(-12.f, price) * .8f + float(j - t) * .025f;
            }
            for (int i = 0; i < live; ++i) propose(cur[i].last, t);
            for (int start = 0, end; start < live; start = end) {
                end = start + 1;
                // 指纹只用于排序。选父状态前逐字比较余集，才能保证拖欠的任务数不超过 H。

                while (end < live && cur[start].hash == cur[end].hash
                       && !memcmp(rem[start].a, rem[end].a, sizeof rem[start].a))
                    ++end;
                auto &r = rem[start];
                int diff[2 * H + 1], so[2 * H + 1], sp[2 * H + 1], num = 0, forced = 0;
                so[0] = sp[0] = 0;
                for (int k = 0; k < 8; ++k)
                    for (M x = orig.a[k] ^ r.a[k]; x; x &= x - 1) {
                        // 最后一格留给哨兵和前缀和。
                        if (num >= 2 * H) return 0;
                        int j = 64 * k + first(x);
                        diff[num] = j;
                        int s = j < t ? 1 : -1;
                        so[num + 1] = so[num] + o[j] * s;
                        sp[num + 1] = sp[num] + p[j] * s;
                        if (s > 0 && hi[j] <= t) forced = j;
                        ++num;
                    }
                if (hi[t] == t && r.test(t)) forced = t;
                int old = num / 2, add = r.test(t);
                diff[num] = n + 2;
                ++version;
                auto emit = [&](int j) {
                    if (seen[j] == version) return;
                    seen[j] = version;
                    if (!r.test(j) || lo[j] > t || hi[j] < t || pre[j].intersects(r)) return;
                    // 若 t 仍未使用，基准前缀前进一步会多欠一项。选取原序编号 ≤ t 的任务则还掉一项。
                    int h = old + add - (j <= t);
                    if (h > cap) return;
                    int k = start;
                    float g = cur[start].g + edge[cur[start].last][j];
                    for (int i = start + 1; i < end; ++i) {
                        float v = cur[i].g + edge[cur[i].last][j];
                        if (v < g) g = v, k = i;
                    }
                    int at = 0;
                    while (diff[at] < j) ++at;
                    g += shift[t][j] + float(mult * (I(o[j]) * sp[at] - I(p[j]) * so[at]));
                    M code = cur[start].hash ^ id[j];
                    if (h == 0) {
                        float f = g + edge[j][t + 1];
                        if (f < best) best = f, finish = t, last = j, par = k;
                        if (j == t) keep = nc;
                    }
                    int open = cur[start].runs + (j > 1 && r.test(j - 1));
                    int run = open - (j != n && !r.test(j + 1));
                    float key = g + bias * open + lag * h;
                    key += .75f * future[t][j];
                    next[nc++] = {code, g, key, k, int16_t(j), int16_t(run)};
                };
                if (forced) {
                    emit(forced);
                    continue;
                }
                for (int j = 0; j < old; ++j) emit(diff[j]);
                emit(t);
                if (t < n) emit(t + 1);
                for (int i = start; i < end; ++i) {
                    int x = cur[i].last;
                    if (x < n) emit(x + 1);
                    for (int b = 0; b < np[x]; ++b) emit(list[x][b]);
                }
            }
            if (!nc) break;
            if (keep >= 0) next[keep].key = -1e8f;
            live = min(width, nc);
            if (live < nc)
                nth_element(next.begin(), next.begin() + live, next.begin() + nc,
                            [](auto &a, auto &b) { return a.key < b.key; });
            copy_n(next.begin(), live, cur.begin());
            sort(cur.begin(), cur.begin() + live, [](auto &a, auto &b) { return a.hash < b.hash; });
            for (int i = 0; i < live; ++i) {
                auto x = cur[i];
                hist[width * (t - 1) + i] = {x.last, uint16_t(x.par)};
                rem2[i] = rem[x.par];
                rem2[i].flip(x.last);
            }
            orig.flip(t);
            rem.swap(rem2);
        }
        if (!finish) return 0;
        Route candidate = ::best;
        for (int t = finish; t >= 1; --t) {
            candidate.a[step == 1 ? t : n + 1 - t] = job[last];
            if (t > 1) {
                auto h = hist[width * (t - 2) + par];
                par = h.par;
                last = h.j;
            }
        }
        if (!rescue13::valid(candidate)) return 0;
        candidate.measure();
        record(candidate);
        return 1;
    }

    void run(double stop) {
        for (int x = 1; x <= n; ++x)
            for (int y : pred[x]) direct[x].set(y);
        seed = ::best.a.data();
        until = stop;
        for (int i = 0; elapsed() < until; ++i) {
            step = i & 1 ? -1 : 1;
            width = min(8000, 512 * (1 + i / 2));
            bool mild = chainPath::chains.size() <= .12 * n;
            float bias = mild ? 14.f : 24.f, lag = mild ? 5.5f : 9.f;
            if (i % 4 >= 2) bias *= .7f, lag *= .7f;
            pass(bias, lag);
        }
    }
};

void retry(double end) {
    if (elapsed() >= end) return;
    auto p = new Portals;
    p->run(end);
    delete p;
}
} // namespace pinDP

namespace slot13 {
inline void tail(double until) {
    double now = elapsed();
    if (now >= until) return;
    double width = double(chainPath::chains.size()) / n;
    double frac = clamp(0.14 + 1.8 * max(0., width - 0.32), 0.14, 1.);
    double end = until - (probe(best).sparse() ? .045 : 0.);
    int pins = 0;
    for (int x = 1; x <= n; ++x) pins += lo[x] == hi[x] && lo[x] > 1 && hi[x] < n;
    if (pins) {
        pinDP::retry(end);
        if (elapsed() < until && probe(best).sparse()) run(until);
        return;
    }
    relink::search(now + frac * max(0., end - now));
    if (frac < 1) relink::polish(end, width < .17);
    if (elapsed() < until && best.cost <= budget && probe(best).sparse())
        run(until);
    else
        relink::search(until);
}
} // namespace slot13

// 固定中央分界，左右各做一次相邻块旋转。两侧只通过新的中央边相互影响，
// 可先分别选出每个端点的最优外切口，再枚举端点组合。

namespace twin {
struct Arm {
    int cut, outer, x;
    float score;
};

Arm first[N], second[N];
float tile[N][N], jit[32768], temperature, beta;
int blocker[N], ref;
int hits;

void price() {
    ref = max(1, cur.quality);
    const float risk = ref * 2.e-9f;
    for (int i = 0; i <= n; ++i)
        for (int j = 0; j <= n; ++j) tile[i][j] = .001f * edge[i][j].gain - risk * edge[i][j].risk;
    beta = float(.001 * ref / budget);
}

inline float gumbel() { return temperature * jit[rnd(32768)]; }

template <bool left> inline int half(int t, int radius, int cap, Arm *out) {
    const auto &p = cur.a;
    auto at = [&](int side) { return left ? t + 1 - side : t + side; };
    auto arc = [&](int i, int j) { return left ? tile[p[at(j)]][p[at(i)]] : tile[p[at(i)]][p[at(j)]]; };
    int span = min(radius, left ? t : n - t), room = span, scan = 0, count = 1;
    out[0] = {t, t, p[at(1)], gumbel()};
    for (int u = 1; u < span && u <= cap; ++u) {
        int j = at(u), x = p[j];
        room = min(room, left ? j - lo[x] : hi[x] - j);
        if (room == 0) break;
        int split = left ? t - u : t + u;
        ll o = sumLen[split] - sumLen[t], h = sumPrice[split] - sumPrice[t];
        int last = min(span, u + room), take = 0;
        float high = -1.e30f;
        for (int k = u + 1; k <= last; ++k) {
            int i = at(k), v = p[i];
            if (left ? i + u > hi[v] : i - u < lo[v]) break;
            if (k > scan) {
                int bound = k;
                if constexpr (left) {
                    for (int y : succ[v])
                        if (pos[y] <= t) bound = min(bound, t + 1 - pos[y]);
                } else {
                    for (int y : pred[v])
                        if (pos[y] > t) bound = min(bound, pos[y] - t);
                }
                blocker[k] = bound;
                scan = k;
            }
            if (blocker[k] <= u) break;
            int end = left ? i - 1 : i;
            ll cost = o * (sumPrice[end] - sumPrice[split]) - h * (sumLen[end] - sumLen[split]);
            if (!left) cost = -cost;
            float z = arc(k, 1) + arc(u, k + 1) - arc(k, k + 1) - beta * cost + gumbel();
            if (z > high) high = z, take = k;
        }
        if (take) out[count++] = {split, left ? t - take : t + take, p[at(u + 1)], high - arc(u, u + 1)};
    }
    return count;
}

inline void draw(int t, int r, int cap) {
    const auto &a = cur.a;
    if (lo[a[t]] == t && hi[a[t + 1]] == t + 1) return;
    int A = half<true>(t, r, cap, first);
    int B = half<false>(t, r, cap, second);
    if (A + B == 2) return;
    float top = -1.e30f;
    int ai = 0, bi = 0;
    for (int i = 0; i < A; ++i) {
        const Arm &u = first[i];
        for (int j = 0; j < B; ++j) {

            const Arm &v = second[j];
            float z = u.score + v.score + tile[u.x][v.x];
            if (z > top) top = z, ai = i, bi = j;
        }
    }
    if (!ai && !bi) return;
    auto [b, l, x, lv] = first[ai];
    auto [c, h, y, rv] = second[bi];
    auto rotation = [](int i, int j, int k) {
        return (sumLen[k] - sumLen[j]) * (sumPrice[j] - sumPrice[i])
               - (sumPrice[k] - sumPrice[j]) * (sumLen[j] - sumLen[i]);
    };
    ll dc = rotation(l, b, t) + rotation(t, c, h);
    if (cur.cost + dc > budget) return;
    int g = 0, s = 0;
    auto diff = [&](int u, int v, int i, int j) {
        g += edge[a[i]][a[j]].gain - edge[a[u]][a[v]].gain;
        s += edge[a[i]][a[j]].risk - edge[a[u]][a[v]].risk;
    };
    diff(t, t + 1, b, c + 1);
    if (ai) {
        diff(l, l + 1, l, b + 1);
        diff(b, b + 1, t, l + 1);
    }
    if (bi) {
        diff(c, c + 1, c, h + 1);
        diff(h, h + 1, h, t + 1);
    }
    int *p = cur.a.data() + 1;
    if (ai) rotate(p + l, p + b, p + t);
    if (bi) rotate(p + t, p + c, p + h);
    cur.cost += dc;
    cur.quality += g;
    cur.risk += s;
    refresh(l + 1, h);
    ++hits;

    record(cur);
}

void run(double until) {
    cur = best;
    refresh(1, n);
    for (int i = 0; i < 32768; ++i) jit[i] = float(-log(-log((i + .5) / 32768.)));
    price();
    bool combine = chainPath::chains.size() > .15 * n;
    if (combine) defect::priceEdges(cur.quality);
    int circuit = 0;
    int spread = 0;
    for (int i = 1; i <= n; ++i) spread += hi[i] - lo[i];
    const double openness = spread / double(n * n);
    double start = elapsed(), offset = 0;
    hits = 0;
    int samples = 0;
    for (double now = start; now < until; now = elapsed()) {
        double t = (now - start) / (until - start);
        if (abs(ref - cur.quality) > .009 * max(1, cur.quality)) price();
        if (samples >= 4096) {
            double target = (.28 + .20 * openness) * exp(-3.8 * t);
            offset =
                clamp(offset * .975 + clamp(log(target * samples / (hits + .1)) * .11, -.11, .11), -1.3, 1.);
            hits = samples = 0;
        }
        temperature = float(12.5 * exp(-1.9 * t + offset));
        for (int q = 0; q < 128; ++q) {
            int j = 1 + rnd(n - 1), v = rnd(20);
            int r = v < 5 ? 5 : v < 11 ? 11 : v < 16 ? 22 : v < 19 ? 40 : 85;
            draw(j, r, v >= 16 && rnd(2) ? 5 : r);
        }
        samples += 128;
        // 双侧旋转和欠边搜索共用一条轨迹。切换时把温度换算到单边分值的尺度。

        if (combine) {
            if ((++circuit & 511) == 0) defect::priceEdges(cur.quality);
            double temp = clamp(temperature / (.001 * ref * edgeScale), .025, .62);
            for (int s = 0; s < 8; ++s) {
                int h = defect::choose(0, n);
                int v = rnd(12), radius = v < 4 ? -1 - rnd(4) : v < 6 ? 19 : 9;
                double heat = temp * 1.4;
                double discount = .70 + .03 * rnd(11);
                defect::descend(h, 3 + int(8 * t), radius, discount, .03 + .14 * heat, heat, 0);
            }
        }
    }
}
} // namespace twin

// 开阔图直接用欠边搜索热身。每 256 棵树按实际接受率调温，接受一次只计一棵。

namespace defect {
void warm(double until) {
    cur = best;
    refresh(1, n);
    tree[0].edit = {};
    priceEdges(cur.quality);
    double begin = elapsed(), correction = 0.;
    int moved = 0, done = 0;
    while (elapsed() < until) {
        Route parent = cur;
        if (abs(cur.quality - best.quality) > .008 * cur.quality || !rnd(8)) priceEdges(cur.quality);
        for (int i = 0; i < 768; i += 8) {
            double t = (elapsed() - begin) / (until - begin);
            if (t >= 1) break;
            if (done >= 256) {
                double goal = (.58 - .13 * t) * exp(-2.75 * t * t);
                double observed = (moved + .1) / done;
                correction = clamp(.95 * correction + clamp(log(goal / observed) * .28, -.22, .22), -.8, 1.2);
                done = moved = 0;
            }
            double temperature = .36 * exp(-1.93 * t + correction);
            for (int j = 0; j < 8; ++j) {
                int h = choose(0, n);
                int r = descend(h, 5 + int(14 * t), 0, .70 + .03 * rnd(11), .035 + .16 * temperature,
                                temperature, 0);
                moved += r > 0;
                ++done;
            }
        }
        slice::join(parent, cur);
    }
}
} // namespace defect

// V22：从当前排列中选 k 个不必连续的槽，固定其余位置，只优化费用。
// 第 t 层已填前 t 个槽。同一余集的后续费用增量相同，只保留费用最低的前缀。
// 截束时把余下任务按原序放回，估计完整费用。这个补全可能越窗，不能用作下界。
namespace front13 {
using Mask = uint64_t;

struct State {
    Mask rem;
    ll fee;
    int parent;
};

Route solve(const Route &s, vector<int> slots, int width, bool rev) {
    int k = slots.size();
    if (k < 2 || k > 63 || width < 1 || width > 128) return s;
    if (rev) reverse(slots.begin(), slots.end());
    int job[64], at[N]{}, lo2[64], hi2[64];
    ll o[64], p[64], ext[64][64], os[N]{}, ps[N]{};
    // need 记录自由任务之间的依赖。allowed[t] 表示窗口允许放在槽 t 的任务，
    // due[t] 中尚未放置的任务必须在本槽完成，否则下一个槽就太晚了。
    Mask need[64]{}, id[N]{}, allowed[64]{}, due[64]{};
    auto pos2 = [&](int i) { return rev ? n + 1 - i : i; };
    // 反向填槽时同时交换输出量与输入价，每一对任务的顺序费用保持不变。
    for (int j = 0; j < k; ++j) {
        int x = job[j] = s.a[slots[j]];
        id[x] = Mask(1) << j;
        o[j] = rev ? price[x] : len[x];
        p[j] = rev ? len[x] : price[x];
    }
    for (int i = 1; i <= n; ++i) {
        int x = s.a[pos2(i)];
        at[x] = i;
        os[i] = os[i - 1] + (id[x] ? 0 : (rev ? price[x] : len[x]));
        ps[i] = ps[i - 1] + (id[x] ? 0 : (rev ? len[x] : price[x]));
    }
    for (int i = 0; i < k; ++i) {
        int x = job[i];
        lo2[i] = rev ? n + 1 - hi[x] : lo[x];
        hi2[i] = rev ? n + 1 - lo[x] : hi[x];
        for (int y : (rev ? succ[x] : pred[x])) {
            if (id[y])
                need[i] |= id[y];
            else
                lo2[i] = max(lo2[i], at[y] + 1);
        }
        for (int y : (rev ? pred[x] : succ[x]))
            if (!id[y]) hi2[i] = min(hi2[i], at[y] - 1);
        // ext[t][i] 一次计入任务 i 与槽 t 前后所有固定任务的费用。
        for (int t = 0; t < k; ++t) {
            int loc = pos2(slots[t]);
            ext[t][i] = p[i] * os[loc] + o[i] * (ps[n] - ps[loc]);
            if (lo2[i] <= loc && loc <= hi2[i]) allowed[t] |= id[x];
            if (t + 1 == k || pos2(slots[t + 1]) > hi2[i]) due[t] |= id[x];
        }
    }
    const Mask all = (Mask(1) << k) - 1;
    vector<State> memo((k + 1) * width), pool;
    pool.reserve(width * k);
    memo[0] = {all, 0, -1};
    int live = 1;
    constexpr int cap = 1 << 14;
    static int key[cap], epoch[cap];
    static int stamp;
    for (int t = 0; t < k; ++t) {
        pool.clear();
        if (stamp == INT_MAX) {
            fill_n(epoch, cap, 0);
            stamp = 0;
        }
        ++stamp;
        for (int h = 0; h < live; ++h) {
            auto &u = memo[t * width + h];
            Mask can = u.rem & allowed[t], must = u.rem & due[t];
            if (must) {
                if (must & (must - 1)) continue;
                can &= must;
            }
            ll O = 0, P = 0, shift = 0;
            int idx = t;
            for (Mask m = u.rem; can && m; m &= m - 1, ++idx) {
                int j = __builtin_ctzll(m);
                Mask bit = m & -m;
                if ((can & bit) && !(u.rem & need[j])) {
                    Mask rest = u.rem ^ bit;
                    // 把 j 从第 idx 个槽提前到 t。O、P 是被跨过任务的输出和、输入价和，
                    // shift 补上它们各自后移一格后，与固定任务之间的费用变化。
                    ll f = u.fee + shift + o[j] * P - p[j] * O + ext[t][j] - ext[idx][j];
                    Mask mix = rest * 0x9e3779b97f4a7c15ULL;
                    int z = int((mix ^ (mix >> 23)) >> (64 - 14));
                    while (epoch[z] == stamp && pool[key[z]].rem != rest) z = (z + 1) & (cap - 1);
                    if (epoch[z] != stamp) {
                        key[z] = int(pool.size());
                        epoch[z] = stamp;
                        pool.push_back({rest, f, h});
                    } else if (pool[key[z]].fee > f)
                        pool[key[z]] = {rest, f, h};
                }
                can &= ~bit;
                O += o[j];
                P += p[j];
                // 若下一项提前放到槽 t，已经扫过的任务各后移一个自由槽。
                if (idx + 1 < k) shift += ext[idx + 1][j] - ext[idx][j];
            }
        }
        // 同一余集已经合并，再按补全费用截到 width 个不同状态。
        live = min(width, int(pool.size()));
        if (!live) return s;
        if (live < int(pool.size()))
            nth_element(pool.begin(), pool.begin() + live, pool.end(),
                        [](auto &a, auto &b) { return a.fee < b.fee; });
        copy_n(pool.begin(), live, &memo[(t + 1) * width]);
    }
    ll dc = memo[k * width].fee;
    if (dc >= 0) return s;
    Route z = s;
    for (int i = k, j = 0; i > 0; --i) {
        auto &v = memo[i * width + j];
        j = v.parent;
        z.a[slots[i - 1]] = job[__builtin_ctzll(v.rem ^ memo[(i - 1) * width + j].rem)];
    }
    z.measure();
    if (z.cost != s.cost + dc || !rescue13::valid(z)) return s;
    return z;
}

// 部分轮次暂时固定恰好卡在窗口边界的任务，其他轮次再放开。

template <class Dice> Route draw(const Route &s, Dice &dice, int pass) {
    int style = dice(6);
    vector<int> slots;
    for (int i = 1; i <= n; ++i) {
        int x = s.a[i];
        if (lo[x] == hi[x]) continue;
        bool border = lo[x] == i || hi[x] == i;
        if ((style < 3 && border) || (style == 3 && border && dice(3))) continue;
        slots.push_back(i);
    }
    int w = min(int(slots.size()), pass % 4 == 1 ? 58 : 17 + dice(27));
    if (w < 2) return s;
    int start = dice(int(slots.size()) - w + 1);
    return solve(s, vector<int>(slots.begin() + start, slots.begin() + start + w), pass % 5 == 0 ? 96 : 32,
                 (pass & 1) != 0);
}

struct Dice {
    unsigned x = 7781903;

    int operator()(int bound) {
        x ^= x << 13;
        x ^= x >> 17;
        x ^= x << 5;
        return (uint64_t(x) * bound) >> 32;
    }
};

// 每次救援分配 85 ms，仍受总截止时间限制。
void rescue() {
    static Dice generator;
    static int pass;
    double stop = min(timeLimit, elapsed() + 0.085);
    while (best.cost > budget && elapsed() < stop) {
        Route z = draw(cheapest, generator, ++pass);
        if (z.cost < cheapest.cost) record(z);
    }
}
} // namespace front13

void optimizeRoute() {
    double start = elapsed(), span = timeLimit - start;
    if (span < 0.12) return;
    globalSearch::priceArcs();
    chainPath::solve(false, 76, start + 0.080 * span);
    chainPath::solve(true, 76, start + 0.160 * span);

    // 用预处理后仍可能相邻的有向边比例分配各阶段时间。
    double freedom = double(globalSearch::numArcs) / n / (n - 1);
    double open = clamp((freedom - 0.40) / 0.54, 0.0, 1.0);
    start = elapsed();
    span = timeLimit - start;
    if (span <= 0) return;
    auto until = [&](double f) { return start + span * f; };
    auto policy = defect::schedule();
    double routeEnd = 0.81 - open * 0.07;
    bool tight = best.cost > .984 * budget || cheapest.cost > .96 * budget;
    double mix = (tight ? .58 : policy.pivotShare) * routeEnd;
    double end = until(mix);
    cur = best;

    // DP 的改进记入最优解，但不从该解重新升温。
    auto evaluateBand = [] {
        Route trajectory = cur;
        bandDP(best, 5, false);
        cur = trajectory;
    };
    int pins = 0;
    for (int i = 1; i <= n; ++i) pins += lo[i] == hi[i] && lo[i] > 1 && hi[i] < n;
    bool broad = open > .85 && chainPath::chains.size() > .55 * n;
    // 需要跨固定位置等长换块时，保留桥接枚举。
    defect::lens::style = broad && !policy.bridgeWidth;
    if (broad && chainPath::chains.size() > .75 * n && unrestricted && !tight && !pins && n >= 96
        && n * costScale <= 11.5 * edgeScale) {
        defect::warm(until(.3182));
        defect::orbit(timeLimit, 0);
        return;
    }
    if (!tight && !pins) {
        twin::run(end);
    } else {
        pivot::run(until(0.49 * mix), 0, start, end);
        evaluateBand();
        pivot::run(until(0.81 * mix), 1, start, end);
        evaluateBand();
        pivot::run(end, 2, start, end);
    }

    int width = policy.bridgeWidth;
    if (tight) {
        flex = true;
        defect::tide(until(.956), width);
        flex = false;
    } else if (pins || chainPath::chains.size() <= .15 * n) {
        if (broad || width)
            defect::campaign(until(routeEnd), width);
        else
            defect::streamSearch(until(routeEnd), width);
    }
    if (!tight) defect::orbit(until(width ? .876 : .948), width);
    slot13::tail(timeLimit);
}

void solve() {
    if (n <= 10) {
        enumerate(1, 0, 0, fixedCost, accumulate(price + 1, price + n + 1, 0LL));
        return;
    }
    timeLimit = min(4.20, 0.40 + 0.034 * n);
    softBudget = double(budget);
    prepare();
    for (int mode = 0; mode < 5; ++mode)
        for (bool rev : {false, true}) construct(rev, mode);
    bool fixed = true;
    for (int x = 1; x <= n; ++x)
        if (lo[x] < hi[x]) fixed = false;
    if (fixed) return;

    // 先找预算内首解。小图用子集 DP，大图交替尝试降费退火、带宽 DP 和分散槽位重排。
    if (best.cost > budget && n <= 20) minimumCost();
    if (best.cost > budget) bandDP(cheapest, 5, true);

    // 每三轮从初始低费排列重启一次，本轮结束后仍保留此前更便宜的结果。
    Route origin = cheapest;
    for (int run = 0; best.cost > budget && elapsed() < timeLimit; ++run) {
        Route saved = cheapest;
        if (run % 3 == 2) cheapest = origin;
        anneal(cheapest, min(timeLimit, elapsed() + 0.20), costScale * (run % 2 ? 9 : 2), 0, true);
        if (best.cost > budget) bandDP(cheapest, 6, true);
        if (best.cost > budget) rescue13::run(run, timeLimit);
        if (best.cost > budget) front13::rescue();
        if (saved.cost < cheapest.cost) cheapest = saved;
    }
    if (best.cost > budget) return;

    // 有了首解才开始优化得分。收尾完整复算一次，失败时退回入口解。
    Route fallback = best;
    optimizeRoute();
    best.measure();
    if (best.cost > budget || !rescue13::valid(best) || best.value() < fallback.value()) best = fallback;
}

int main() {
    readInput();
    solve();
    const auto &ans = best.cost <= budget ? best : cheapest;
    for (int i = 1; i <= n; ++i) cout << ans.a[i] << (i == n ? '\n' : ' ');
    return 0;
}
