/*
  修复原程序中 movable 与 C++23 标准库概念的命名冲突。

  1. 利用拓扑序传播时间窗，按紧截止期和 Smith 比率构造初始解。
  2. 精确维护费用、收益、风险，使用自适应退火搜索多种交换邻域。
  3. 邻接候选表综合收益、风险、费用排序以及先后约束。
  4. 局部动态规划同时优化多个可自由移动的块与一条保序任务链。
     这样既能重排短区间，也能在较大范围内联合调整多个任务。
  5. 超预算时优先降低费用，找到合法解后始终保存真实得分最高者。

  大规模紧预算实例的可行性搜索仍为启发式。
  按任务要求，未使用外部工具编译或实测。
*/
#pragma GCC optimize("O3")
#include <bits/stdc++.h>
using namespace std;

#ifndef SEARCH_MS
#define SEARCH_MS 4500
#endif

namespace Routing {

using ll = long long;
using ull = unsigned long long;
using Clock = chrono::steady_clock;
const auto startup = Clock::now();

constexpr int N = 505;
constexpr int K = 18;
constexpr int MAXS = 1 << K;
constexpr double INF = 1e100;

int n, initialLen, quality;
ll budget, fixedFee;
int outLen[N], price[N], lo[N], hi[N];
vector<int> pred[N], succ[N];
bool hasArcs, hasWindows;

struct Edge {
    int g, r;

    // 同时累加千分整数表示的收益和风险。
    Edge operator+(Edge b) const {
        return {g + b.g, r + b.r};
    }

    // 同时扣除两种边权。
    Edge operator-(Edge b) const {
        return {g - b.g, r - b.r};
    }
};

struct State {
    ll cost;
    Edge total;
    double score;
};

Edge edge[N][N];
State cur, best{LLONG_MAX, {}, -INF};

int path[N], answer[N], pos[N];
int sumO[N], sumP[N];
int flexJobs[N], flexCount, smithPos[N];
int candidate[2][N][N], candCount[2][N];

double scaleValue, pairMean, baseTemp;
double temperature, penalty, noise[32768];
bool repair, hardLimit;
int worse, accepted;

ull seed = 0x9e3779b97f4a7c15ULL;

// 从程序启动时计时，包含输入和预处理。
inline double elapsed() {
    return chrono::duration<double, milli>(
        Clock::now() - startup).count();
}

// 使用固定缓冲区读取标准输入。
inline int getByte() {
    static unsigned char buf[65536];
    static int p, len;
    if (p == len) {
        len = int(fread(buf, 1, sizeof(buf), stdin));
        p = 0;
        if (!len) return -1;
    }
    return buf[p++];
}

// 将非负十进制数直接转换为指定倍率的整数。
ll readNum(int factor = 1) {
    int c = getByte();
    while (c >= 0 && c <= 32) c = getByte();
    ll x = 0;
    while (c >= '0' && c <= '9') {
        x = x * 10 + c - '0';
        c = getByte();
    }
    x *= factor;
    if (c == '.') {
        c = getByte();
        while (c >= '0' && c <= '9') {
            factor /= 10;
            x += (c - '0') * factor;
            c = getByte();
        }
    }
    return x;
}

// xorshift64* 随机数生成器。
inline unsigned rnd() {
    seed ^= seed >> 12;
    seed ^= seed << 25;
    seed ^= seed >> 27;
    return unsigned((seed * 2685821657736338717ULL) >> 32);
}

// 在半开区间 [0,m) 内抽样。
inline int draw(int m) {
    return int((ull(rnd()) * unsigned(m)) >> 32);
}

// 读入实例并分离顺序无关的费用。
void input() {
    n = int(readNum());
    initialLen = int(readNum());
    budget = readNum();
    for (int i = 1; i <= n; ++i) {
        quality += int(readNum(1000));
        outLen[i] = int(readNum());
        price[i] = int(readNum());
        ll q = readNum();
        fixedFee += ll(initialLen) * price[i] + q * outLen[i];
    }
    for (int i = 1; i <= n; ++i)
        for (int j = 1; j <= n; ++j)
            edge[i][j].g = int(readNum(1000));
    for (int i = 1; i <= n; ++i)
        for (int j = 1; j <= n; ++j)
            edge[i][j].r = int(readNum(1000));

    int m = int(readNum());
    hasArcs = m != 0;
    while (m--) {
        int u = int(readNum()), v = int(readNum());
        pred[v].push_back(u);
        succ[u].push_back(v);
    }
    for (int i = 1; i <= n; ++i) {
        lo[i] = int(readNum());
        hi[i] = int(readNum());
        hasWindows |= lo[i] > 1 || hi[i] < n;
    }
}

bitset<N> ancestors[N], descendants[N];

// 沿拓扑序传播位置限制，同时计算传递闭包。
void tighten() {
    int deg[N] = {};
    vector<int> order;
    for (int i = 1; i <= n; ++i) {
        deg[i] = int(pred[i].size());
        if (!deg[i]) order.push_back(i);
    }
    for (int t = 0; t < n; ++t) {
        int x = order[t];
        lo[x] = max(lo[x], 1 + int(ancestors[x].count()));
        for (int y : succ[x]) {
            lo[y] = max(lo[y], lo[x] + 1);
            ancestors[y] |= ancestors[x];
            ancestors[y].set(x);
            if (!--deg[y]) order.push_back(y);
        }
    }
    for (int t = n - 1; t >= 0; --t) {
        int x = order[t];
        hi[x] = min(hi[x], n - int(descendants[x].count()));
        for (int y : pred[x]) {
            hi[y] = min(hi[y], hi[x] - 1);
            descendants[y] |= descendants[x];
            descendants[y].set(x);
        }
    }
    for (int i = 1; i <= n; ++i)
        if (lo[i] < hi[i]) flexJobs[flexCount++] = i;
}

// 构造费用排序和过滤不可行邻接后的双向候选表。
void prepare() {
    int ids[N];
    iota(ids, ids + n, 1);
    sort(ids, ids + n, [](int x, int y) {
        ll a = ll(outLen[x]) * price[y];
        ll b = ll(outLen[y]) * price[x];
        return a != b ? a < b : x < y;
    });
    for (int i = 0; i < n; ++i) smithPos[ids[i]] = i;

    double upper = 0;
    for (int i = 1; i <= n; ++i) {
        int mx = 0;
        for (int j = 1; j <= n; ++j)
            mx = max(mx, edge[i][j].g);
        upper += mx;
    }
    scaleValue = max(1.0, quality + 0.90 * upper);

    static double w[N][N];
    double row[N] = {}, col[N] = {}, pairs = 0;
    double cnt = max(1, n * (n - 1));

    for (int i = 1; i <= n; ++i)
        for (int j = 1; j <= n; ++j) if (i != j) {
            Edge e = edge[i][j];
            w[i][j] = e.g - 0.000002 * scaleValue * e.r;
            row[i] += w[i][j];
            col[j] += w[i][j];
            pairs += abs(ll(outLen[i]) * price[j]
                       - ll(outLen[j]) * price[i]);
        }

    pairMean = max(1.0, pairs / cnt);
    double unit = scaleValue / budget * (pairs / cnt);
    double s = 0, ss = 0;

    for (int i = 1; i <= n; ++i)
        for (int j = 1; j <= n; ++j) if (i != j) {
            double v = w[i][j]
                - 0.75 * (row[i] + col[j]) / max(1, n - 1);
            s += v;
            ss += v * v;
            double d = smithPos[i] - smithPos[j];
            w[i][j] = v - 0.24 * unit * d * d / n;
        }

    double sigma = sqrt(max(0.0, ss / cnt - s / cnt * (s / cnt)));
    baseTemp = max(1e-7, 0.47 * sigma + 3.0 * unit);

    for (int rev = 0; rev < 2; ++rev)
        for (int i = 1; i <= n; ++i) {
            int *a = candidate[rev][i], m = 0;
            double key[N];
            for (int j = 1; j <= n; ++j) if (i != j) {
                int x = rev ? j : i, y = rev ? i : j;
                if (lo[x] + 1 > hi[y] || hi[x] + 1 < lo[y])
                    continue;
                if (ancestors[x][y]) continue;
                if (ancestors[y][x] &&
                    (descendants[x] & ancestors[y]).any()) continue;
                a[m++] = j;
                key[j] = w[x][y];
            }
            int keep = min(m, 40);
            partial_sort(a, a + keep, a + m, [&](int x, int y) {
                return key[x] > key[y];
            });
            candCount[rev][i] = keep;
        }
    for (int i = 0; i < 32768; ++i)
        noise[i] = -log((i + 0.5) / 32768.0);
}

int epoch, stamp[N], lowerPos[N], upperPos[N];

// 仅更新发生变化的区间，区间外的前缀和保持不变。
inline void refresh(int l, int r) {
    ++epoch;
    for (int t = l; t < r; ++t) {
        int x = path[t];
        pos[x] = t;
        sumO[t] = sumO[t - 1] + outLen[x];
        sumP[t] = sumP[t - 1] + price[x];
    }
}

// 省略所有排列共有的常数，计算精确对数目标。
inline double objective(ll cost, Edge e) {
    return log(max(1e-12, double(e.g)))
         - double(cost) / budget - 0.000002 * e.r;
}

// 尚未满足费用限制时优先保留低费用解。
inline void remember() {
    bool good = best.cost > budget
        ? cur.cost < best.cost ||
          (cur.cost == best.cost && cur.score > best.score)
        : cur.cost <= budget && cur.score > best.score + 1e-14;
    if (good) {
        best = cur;
        memcpy(answer + 1, path + 1, n * sizeof(int));
    }
}

// 从完整排列重新计算费用和相邻边贡献。
void install(const int *a) {
    memcpy(path + 1, a + 1, n * sizeof(int));
    refresh(1, n + 1);
    cur = {fixedFee, {quality, 0}, 0};
    for (int t = 1; t <= n; ++t) {
        int x = path[t];
        cur.cost += ll(sumO[t - 1]) * price[x];
        cur.total = cur.total + edge[path[t - 1]][x];
    }
    cur.score = objective(cur.cost, cur.total);
    remember();
}

// 恢复历史最佳解作为下一次搜索的起点。
inline void restore() {
    memcpy(path + 1, answer + 1, n * sizeof(int));
    refresh(1, n + 1);
    cur = best;
}

// 在首个容量恰好用满的截止期内选择就绪任务。
void construct(bool rev, bool earliest) {
    int release[N], due[N], deg[N], hist[N] = {}, a[N];
    bool used[N] = {};
    for (int i = 1; i <= n; ++i) {
        release[i] = rev ? n + 1 - hi[i] : lo[i];
        due[i] = rev ? n + 1 - lo[i] : hi[i];
        deg[i] = int((rev ? succ[i] : pred[i]).size());
        ++hist[due[i]];
    }
    for (int t = 1; t <= n; ++t) {
        int count = 0, limit = n;
        for (int d = t; d <= n; ++d) {
            count += hist[d];
            if (count == d - t + 1) {
                limit = d;
                break;
            }
        }
        int x = 0;
        for (int i = 1; i <= n; ++i) {
            if (used[i] || deg[i] || release[i] > t || due[i] > limit)
                continue;
            if (!x || (earliest && due[i] != due[x]
                ? due[i] < due[x]
                : rev ? smithPos[i] > smithPos[x]
                      : smithPos[i] < smithPos[x]))
                x = i;
        }
        if (!x) return;
        a[rev ? n + 1 - t : t] = x;
        used[x] = true;
        --hist[due[x]];
        for (int y : (rev ? pred[x] : succ[x])) --deg[y];
    }
    install(a);
}

// 缓存单任务移动时由直接前驱和后继确定的位置界。
inline void bounds(int x) {
    if (stamp[x] == epoch) return;
    stamp[x] = epoch;
    int l = lo[x], r = hi[x];
    for (int y : pred[x]) l = max(l, pos[y] + 1);
    for (int y : succ[x]) r = min(r, pos[y] - 1);
    lowerPos[x] = l;
    upperPos[x] = r;
}

// 检查平移后所有任务的原始位置限制。
inline bool fitsWindow(int l, int r, int d) {
    if (!hasWindows || !d) return true;
    if (d > 0) {
        for (int t = l; t < r; ++t)
            if (t + d > hi[path[t]]) return false;
    } else {
        for (int t = l; t < r; ++t)
            if (t + d < lo[path[t]]) return false;
    }
    return true;
}

// 检查移动块是否跨过了必须保持先后顺序的任务。
inline bool fitsBlock(int l, int r, int d) {
    if (r == l + 1) {
        int x = path[l];
        bounds(x);
        return lowerPos[x] <= l + d && l + d <= upperPos[x];
    }
    if (!fitsWindow(l, r, d)) return false;
    if (!hasArcs) return true;
    if (d > 0) {
        for (int t = l; t < r; ++t)
            for (int y : succ[path[t]])
                if (pos[y] >= r && pos[y] < r + d) return false;
    } else {
        for (int t = l; t < r; ++t)
            for (int y : pred[path[t]])
                if (pos[y] >= l + d && pos[y] < l) return false;
    }
    return true;
}

// 按对数目标变化及预算惩罚执行 Metropolis 接受判定。
inline bool acceptChange(ll dc, Edge de) {
    State next{cur.cost + dc, cur.total + de, 0};
    if (hardLimit && next.cost > budget) return false;
    next.score = objective(next.cost, next.total);
    double delta = repair ? -double(dc) / pairMean
        : scaleValue * (next.score - cur.score)
        - penalty * (max(0LL, next.cost - budget)
                   - max(0LL, cur.cost - budget));

    if (delta < -1e-10) {
        ++worse;
        if (-delta > temperature * noise[rnd() & 32767] &&
            !(next.cost <= budget && next.score > best.score))
            return false;
        ++accepted;
    }
    cur = next;
    return true;
}

// 将 A X B 改为 B X A，利用三段前缀和精确计算费用差。
inline void exchangeBlocks(int i, int j, int k, int h) {
    int a = j - i, b = h - k;
    if (j == k) {
        if (a <= b) {
            if (!fitsBlock(i, j, b) || !fitsWindow(k, h, -a))
                return;
        } else {
            if (!fitsBlock(k, h, -a) || !fitsWindow(i, j, b))
                return;
        }
    } else {
        if (!fitsBlock(i, j, h - j) || !fitsBlock(k, h, i - k)
            || !fitsWindow(j, k, b - a)) return;
    }

    ll oa = sumO[j - 1] - sumO[i - 1];
    ll pa = sumP[j - 1] - sumP[i - 1];
    ll ob = sumO[h - 1] - sumO[k - 1];
    ll pb = sumP[h - 1] - sumP[k - 1];
    ll ox = sumO[k - 1] - sumO[j - 1];
    ll px = sumP[k - 1] - sumP[j - 1];
    ll dc = ob * pa - oa * pb + (ob - oa) * px + (pa - pb) * ox;

    int *p = path;
    Edge de = edge[p[i - 1]][p[k]] + edge[p[j - 1]][p[h]]
            - edge[p[i - 1]][p[i]] - edge[p[h - 1]][p[h]];
    if (j == k) {
        de = de + edge[p[h - 1]][p[i]] - edge[p[j - 1]][p[j]];
    } else {
        de = de + edge[p[h - 1]][p[j]] + edge[p[k - 1]][p[i]]
                - edge[p[j - 1]][p[j]] - edge[p[k - 1]][p[k]];
    }
    if (!acceptChange(dc, de)) return;

    if (j == k) {
        rotate(p + i, p + j, p + h);
    } else if (a == b) {
        for (int t = 0; t < a; ++t) swap(p[i + t], p[k + t]);
    } else {
        int tmp[N];
        memcpy(tmp, p + k, b * sizeof(int));
        memcpy(tmp + b, p + j, (k - j) * sizeof(int));
        memcpy(tmp + b + k - j, p + i, a * sizeof(int));
        memcpy(p + i, tmp, (h - i) * sizeof(int));
    }
    refresh(i, h);
    remember();
}

// 在优质入边或出边中偏向较高排名抽样。
inline int neighborPos(int x, int rev) {
    int m = candCount[rev][x];
    if (!m) return 1 + draw(n);
    if (draw(3) == 0) m = min(m, 7);
    return pos[candidate[rev][x][draw(1 + draw(m))]];
}

// 用两个优质邻接关系确定三切点旋转。
inline void guided() {
    int x = 1 + draw(n + 1);
    int y = neighborPos(path[x - 1], 0);
    if (x == y) return;
    int z = draw(2) ? neighborPos(path[x], 1) + 1
                    : neighborPos(path[y - 1], 0);
    if (x == z || y == z) return;
    if ((x < y) + (y < z) + (z < x) != 2) return;
    if (x > y) swap(x, y);
    if (y > z) swap(y, z);
    if (x > y) swap(x, y);
    exchangeBlocks(x, y, y, z);
}

// 混合单点插入、任务交换、块移动和候选边引导。
inline void propose() {
    int kind = draw(100);
    if (kind >= 80 && !repair) {
        guided();
        return;
    }
    int x = flexJobs[draw(flexCount)];
    int i = pos[x];
    bool sw = kind < 27 || (kind >= 69 && kind < 80);
    int a = 1;
    if (kind >= 57) {
        int span = draw(5) ? 5 : 20;
        a = min(n + 1 - i, 2 + draw(1 + draw(span)));
    }
    int b = sw ? (draw(4) ? a : 1 + draw(a)) : 0;
    int l = lo[x], r = hi[x];
    if (a == 1) {
        bounds(x);
        l = lowerPos[x];
        r = upperPos[x];
    }
    r = min(r, n + 1 - (sw ? b : a));
    if (l >= r) return;

    int j = i;
    if (!repair && draw(100) < 43) {
        j = draw(2) ? neighborPos(path[i], 1) + 1
                    : neighborPos(path[i + a - 1], 0) - b;
        if (!sw && j > i) j -= a;
    }
    if (j < l || j > r || j == i) {
        if (draw(2)) {
            int radius = 1 << draw(8);
            l = max(l, i - radius);
            r = min(r, i + radius);
        }
        if (l >= r) return;
        j = l + draw(r - l);
        if (j >= i) ++j;
    }
    if (j == i || j < 1) return;
    if (sw) {
        if (j + b > n + 1) return;
        if (i + a <= j) exchangeBlocks(i, i + a, j, j + b);
        else if (j + b <= i) exchangeBlocks(j, j + b, i, i + a);
    } else {
        if (j + a > n + 1) return;
        if (i < j) exchangeBlocks(i, i + a, i + a, j + a);
        else exchangeBlocks(j, i, i, i + a);
    }
}

struct Block {
    int start, len, low, high, o, p;
    int need, wait, first, last;
};

double dp[MAXS][K + 1];
unsigned char parentDP[MAXS][K + 1];
int live[MAXS], maskLen[MAXS], maskO[MAXS];

// 随机切块，将自由块集合与保序链联合进行子集动态规划。
void refine(double deadline) {
    int mode = draw(10);
    int m = min(n, mode < 4 ? 10 + draw(4)
                 : mode < 8 ? 15 + draw(28) : 48 + draw(n));
    if (repair && n <= K) m = n;
    int span = m;
    if (draw(2))
        span += draw(1 + min(n - m, draw(4) ? 2 * m : n));
    int l = 1 + draw(n - span + 1), r = l + span;

    int limit = repair ? (n <= K ? MAXS : 32768) : 8192;
    int k = min(m, repair ? K : 13);
    while ((m - k + 1) * (1 << k) > limit) --k;
    int base = 1 << k, chain = m - k;
    int states = (chain + 1) * base;

    int cut[N], pool[N], label[N], group[N] = {};
    cut[0] = l;
    cut[m] = r;
    for (int i = 1; i < span; ++i) pool[i] = l + i;
    for (int i = 1; i < m; ++i) {
        swap(pool[i], pool[i + draw(span - i)]);
        cut[i] = pool[i];
    }
    sort(cut + 1, cut + m);
    for (int i = 0; i < m; ++i) {
        label[i] = i;
        swap(label[i], label[draw(i + 1)]);
    }

    Block b[N] = {};
    int nextId = k;
    for (int i = 0; i < m; ++i) {
        int id = label[i] < k ? label[i] : nextId++;
        Block &u = b[id];
        u.start = cut[i];
        u.len = cut[i + 1] - cut[i];
        u.low = l;
        u.high = r - u.len;
        u.first = path[cut[i]];
        u.last = path[cut[i + 1] - 1];
        u.o = sumO[cut[i + 1] - 1] - sumO[cut[i] - 1];
        u.p = sumP[cut[i + 1] - 1] - sumP[cut[i] - 1];

        for (int t = cut[i]; t < cut[i + 1]; ++t) {
            int x = path[t];
            group[x] = id;
            u.low = max(u.low, lo[x] - (t - cut[i]));
            u.high = min(u.high, hi[x] - (t - cut[i]));
            for (int y : pred[x]) if (pos[y] >= l) {
                int z = group[y];
                if (z == id) continue;
                if (z < k) u.need |= 1 << z;
                else u.wait = max(u.wait, z - k + 1);
            }
        }
    }

    for (int mask = 1; mask < base; ++mask) {
        int x = __builtin_ctz(unsigned(mask));
        int rest = mask & (mask - 1);
        maskLen[mask] = maskLen[rest] + b[x].len;
        maskO[mask] = maskO[rest] + b[x].o;
    }

    double raw = max(1, cur.total.g);
    double cp = repair ? 1.0 : raw / budget;
    if (!repair && cur.cost > 0.98 * budget && draw(2))
        cp *= 1.5 + draw(5);

    fill(live, live + states, 0);
    live[0] = base;
    dp[0][k] = 0;
    int fixedLen = 0, fixedO = 0, finalLast = -1;

    // 状态由保序链前缀长度、已选自由块集合、末块组成。
    for (int t = 0; t <= chain; ++t) {
        double w[K + 1][K + 1];
        for (int y = 0; y <= k; ++y) {
            int u = y < k ? b[y].last
                  : t ? b[k + t - 1].last : path[l - 1];
            for (int x = 0; x <= k; ++x) {
                int v = x < k ? b[x].first
                      : t < chain ? b[k + t].first : path[r];
                Edge e = edge[u][v];
                w[y][x] = repair ? 0.0 : e.g - 0.000002 * raw * e.r;
            }
        }

        for (int mask = 0; mask < base; ++mask) {
            int id = t * base + mask;
            if (!(id & 4095) && elapsed() >= deadline) return;
            if (!live[id]) continue;

            if (id == states - 1) {
                double val = -INF;
                for (int bits = live[id]; bits; bits &= bits - 1) {
                    int y = __builtin_ctz(unsigned(bits));
                    double v = dp[id][y] + w[y][k];
                    if (v > val) val = v, finalLast = y;
                }
                continue;
            }

            int at = l + fixedLen + maskLen[mask];
            int beforeO = fixedO + maskO[mask];
            int options = (base - 1) ^ mask;
            if (t < chain) options |= base;

            for (; options; options &= options - 1) {
                int x = __builtin_ctz(unsigned(options));
                const Block &u = b[x < k ? x : k + t];
                if (at < u.low || at > u.high ||
                    u.wait > t || (u.need & ~mask)) continue;

                double val = -INF;
                int from = -1;
                for (int bits = live[id]; bits; bits &= bits - 1) {
                    int y = __builtin_ctz(unsigned(bits));
                    double v = dp[id][y] + w[y][x];
                    if (v > val) val = v, from = y;
                }
                val -= cp * double(beforeO) * u.p;
                int to = id + (1 << x);

                // 纯费用模式无需区分末块，保留唯一最优前驱。
                if (repair && live[to]) {
                    int y = __builtin_ctz(unsigned(live[to]));
                    if (dp[to][y] >= val) continue;
                    live[to] = 0;
                }
                live[to] |= 1 << x;
                dp[to][x] = val;
                parentDP[to][x] = static_cast<unsigned char>(from);
            }
        }
        if (t < chain) {
            fixedLen += b[k + t].len;
            fixedO += b[k + t].o;
        }
    }

    if (finalLast < 0) return;
    int a[N];
    memcpy(a + 1, path + 1, n * sizeof(int));
    int id = states - 1, at = r, x = finalLast;
    while (id) {
        int z = x < k ? x : k + (id >> k) - 1;
        at -= b[z].len;
        memcpy(a + at, path + b[z].start, b[z].len * sizeof(int));
        int y = parentDP[id][x];
        id -= 1 << x;
        x = y;
    }
    install(a);
    restore();
}

// 分阶段降温，根据初期劣解接受率修正温度尺度。
void anneal(double deadline, int round) {
    restore();
    double begin = elapsed();
    if (begin >= deadline) return;
    static const double reheat[] = {0.68, 0.84, 0.53, 0.95};
    double base = baseTemp * (round ? reheat[(round - 1) & 3] : 1.0);
    double adjust = 1;
    bool reset = false;
    worse = accepted = 0;

    for (;;) {
        double now = elapsed();
        if (now >= deadline || (repair && best.cost <= budget)) break;
        double f = (now - begin) / (deadline - begin);

        if (repair) {
            temperature = (round & 1 ? 7.0 : 2.6) * exp(-6.8 * f);
            penalty = 0;
            hardLimit = false;
        } else {
            if (f < 0.20 && worse >= 3500) {
                double rate = double(accepted) / worse;
                if (rate < 0.006) adjust *= 1.10;
                if (rate > 0.044) adjust *= 0.91;
                adjust = clamp(adjust, 0.38, 1.75);
                worse = accepted = 0;
            }
            temperature = base * adjust *
                ((1 - f) * (1 - 0.62 * f) + 0.009);
            penalty = scaleValue / budget *
                (2.0 + 85.0 * f * f * f * f);
            hardLimit = f > 0.84;
            if (hardLimit && !reset) {
                restore();
                reset = true;
            }
        }
        for (int t = 0; t < 512; ++t) propose();
    }
    restore();
}

// 对小实例枚举全部排列并精确比较合法得分。
void tiny() {
    int a[N], where[N];
    iota(a + 1, a + n + 1, 1);
    do {
        bool ok = true;
        for (int i = 1; i <= n; ++i) {
            int x = a[i];
            where[x] = i;
            if (i < lo[x] || i > hi[x]) {
                ok = false;
                break;
            }
        }
        if (!ok) continue;
        for (int x = 1; x <= n && ok; ++x)
            for (int y : pred[x])
                if (where[y] >= where[x]) {
                    ok = false;
                    break;
                }
        if (ok) install(a);
    } while (next_permutation(a + 1, a + n + 1));
}

// 按剩余时间分配费用修复、多轮退火和联合重排。
void search() {
    const double deadline = SEARCH_MS - 6.0;
    if (n <= 9) {
        tiny();
        return;
    }

    construct(false, false);
    construct(true, false);
    construct(false, true);
    construct(true, true);
    if (best.cost == LLONG_MAX || flexCount < 2) return;

    restore();
    repair = true;
    if (n <= K && best.cost > budget)
        refine(deadline);

    int round = 0;
    while (best.cost > budget && elapsed() < deadline) {
        double begin = elapsed();
        double end = min(deadline, begin + min(320.0, SEARCH_MS * 0.15));
        anneal(begin + 0.80 * (end - begin), round++);
        while (best.cost > budget && elapsed() < end)
            refine(end);
    }
    if (best.cost > budget) return;

    repair = false;
    double start = elapsed();
    double remaining = deadline - start;
    if (remaining <= 0) return;

    int rounds = clamp(int(0.00092 * remaining *
                            sqrt(450.0 / n) + 0.5), 2, 20);
    for (int i = 0; i < rounds; ++i) {
        double begin = elapsed();
        if (begin >= deadline) break;

        // 首轮较长，后续从最佳排列进行不同强度的再加热。
        double fraction = pow(double(i + 1) / rounds, 0.74);
        double end = start + remaining * fraction;
        if (end <= begin) continue;
        double dpShare = n <= 13 ? 0.025 : 0.115;
        anneal(end - dpShare * (end - begin), i);
        while (elapsed() < end) refine(end);
    }
}

// 完成预处理和搜索，仅输出最终任务排列。
int run() {
    input();
    tighten();
    prepare();
    seed ^= ull(Clock::now().time_since_epoch().count());
    if (!seed) seed = 1357913579ULL;
    search();
    for (int i = 1; i <= n; ++i)
        printf("%d%c", answer[i], i == n ? '\n' : ' ');
    return 0;
}

} // namespace Routing

// 标准输入输出入口。
int main() {
    return Routing::run();
}