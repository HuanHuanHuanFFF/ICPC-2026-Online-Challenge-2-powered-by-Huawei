#include <algorithm>
#include <array>
#include <bit>
#include <bitset>
#include <chrono>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <functional>
#include <limits>
#include <numeric>
#include <utility>
#include <vector>

#ifndef SEARCH_MS
#define SEARCH_MS 4500
#endif

namespace routing {

using namespace std;
using i64 = long long;
using u32 = uint32_t;
using u64 = uint64_t;
using Timer = chrono::steady_clock;

constexpr int N = 504;
constexpr int LIST = 40;
constexpr int SMALL = 16;
constexpr int KMAX = 60;
constexpr int WIDTH = 256;
constexpr i64 INF = numeric_limits<i64>::max();
constexpr double NEG = -1e100;

const auto started = Timer::now();
double deadline;

int n, initialLength, edges, quality;
i64 budget;
int output[N], price[N], outPrice[N];
int low[N], high[N];

struct Edge {
    int gain, risk;
};

Edge arc[N][N];
float weight[N][N];
vector<int> pred[N], succ[N], topo, movable;
bitset<N> ancestors[N], descendants[N];

bool windows, symmetric;
double invBudget, scale, deviation, costUnit, totalWidth;
double logTable[65536];
u64 rngState = 0x6a09e667f3bcc909ULL;

/** 从程序启动时刻计算已用毫秒数。 */
inline double elapsed() {
    return chrono::duration<double, milli>(Timer::now() - started).count();
}

/** 使用快速整数随机数生成器。 */
inline u32 random32() {
    rngState ^= rngState >> 12;
    rngState ^= rngState << 25;
    rngState ^= rngState >> 27;
    return u32((rngState * 2685821657736338717ULL) >> 32);
}

/** 用乘法高位生成指定范围的随机整数。 */
inline int rnd(int bound) {
    return int((u64(random32()) * u32(bound)) >> 32);
}

/** 生成开区间内的均匀随机数。 */
inline double uniform() {
    return (random32() + 0.5) / 4294967296.0;
}

struct Reader {
    static constexpr int SIZE = 65536;
    unsigned char data[SIZE];
    int cursor = 0, length = 0;

    /** 分块读取标准输入。 */
    inline int get() {
        if (cursor == length) {
            length = int(fread(data, 1, SIZE, stdin));
            cursor = 0;
            if (!length) return -1;
        }
        return data[cursor++];
    }

    /** 整数直接读取，实数精确转换为千分之一单位。 */
    i64 number(bool decimal = false) {
        int c;
        do {
            c = get();
        } while (c >= 0 && c <= 32);

        i64 x = 0;
        while (c >= '0' && c <= '9') {
            x = 10 * x + c - '0';
            c = get();
        }

        if (decimal) {
            x *= 1000;
            if (c == '.') {
                int multiplier = 100;
                c = get();
                while (c >= '0' && c <= '9') {
                    x += (c - '0') * multiplier;
                    multiplier /= 10;
                    c = get();
                }
            }
        }
        return x;
    }
} input;

struct Plan {
    int a[N]{};
    int gain = 0, risk = 0;
    i64 cost = INF;
    double value = NEG;
};

Plan current, best, cheapest, initialBest;
int *const a = current.a;
int pos[N], prefixO[N], prefixP[N];

struct Neighbors {
    int count = 0;
    int id[LIST];
};

Neighbors candidates[2][N];

/** 读取实例，并根据实例数据初始化随机序列。 */
void readInput() {
    n = int(input.number());
    initialLength = int(input.number());
    budget = input.number();
    invBudget = 1.0 / double(budget);

    for (int i = 1; i <= n; ++i) {
        quality += int(input.number(true));
        output[i] = int(input.number());
        price[i] = int(input.number());
        outPrice[i] = int(input.number());
        rngState = rngState * 6364136223846793005ULL
                 + output[i] + 100003ULL * price[i];
    }

    for (int i = 1; i <= n; ++i)
        for (int j = 1; j <= n; ++j)
            arc[i][j].gain = int(input.number(true));

    for (int i = 1; i <= n; ++i)
        for (int j = 1; j <= n; ++j)
            arc[i][j].risk = int(input.number(true));

    edges = int(input.number());
    for (int i = 0; i < edges; ++i) {
        int u = int(input.number());
        int v = int(input.number());
        pred[v].push_back(u);
        succ[u].push_back(v);
    }

    for (int i = 1; i <= n; ++i) {
        low[i] = int(input.number());
        high[i] = int(input.number());
        windows |= low[i] != 1 || high[i] != n;
    }

    rngState ^= u64(budget) + 123456781234567ULL * n;
    if (!rngState) rngState = 1;

    for (int i = 0; i < 65536; ++i)
        logTable[i] = -log((i + 0.5) / 65536.0);
}

/** 按拓扑序求传递闭包，再利用祖先和后继占用的位置收紧窗口。 */
void prepareGraph() {
    int degree[N]{};
    for (int i = 1; i <= n; ++i) {
        degree[i] = int(pred[i].size());
        if (!degree[i]) topo.push_back(i);
    }

    for (int t = 0; t < int(topo.size()); ++t) {
        int u = topo[t];
        for (int v : succ[u]) {
            ancestors[v] |= ancestors[u];
            ancestors[v].set(u);
            if (!--degree[v]) topo.push_back(v);
        }
    }

    for (int t = n - 1; t >= 0; --t) {
        int u = topo[t];
        for (int v : succ[u]) {
            descendants[u] |= descendants[v];
            descendants[u].set(v);
        }
    }

    int temp[N];
    for (int u : topo) {
        int m = 0;
        for (int v = 1; v <= n; ++v)
            if (ancestors[u][v]) temp[m++] = low[v];

        sort(temp, temp + m);
        int next = 1;
        for (int j = 0; j < m; ++j)
            next = max(next, temp[j]) + 1;
        low[u] = max(low[u], next);
    }

    for (int t = n - 1; t >= 0; --t) {
        int u = topo[t], m = 0;
        for (int v = 1; v <= n; ++v)
            if (descendants[u][v]) temp[m++] = high[v];

        sort(temp, temp + m, greater<int>());
        int next = n;
        for (int j = 0; j < m; ++j)
            next = min(next, temp[j]) - 1;
        high[u] = min(high[u], next);
    }

    for (int u = 1; u <= n; ++u) {
        totalWidth += high[u] - low[u];
        if (low[u] < high[u]) movable.push_back(u);
    }
}

/** 排除方向、位置或必须存在中间任务导致的不可能相邻边。 */
inline bool possibleEdge(int u, int v) {
    if (u == v || descendants[v][u]) return false;
    if (low[u] + 1 > high[v] || low[v] > high[u] + 1)
        return false;
    return !(descendants[u] & ancestors[v]).any();
}

/** 根据收益、风险和端点机会成本建立双向候选边表。 */
void prepareCandidates() {
    scale = max(1.0, 0.001 * quality + 84.0 * (n - 1));

    double row[N], col[N];
    fill(row, row + N, NEG);
    fill(col, col + N, NEG);

    double sum = 0, squares = 0, asymmetry = 0, cross = 0;
    int count = 0;

    for (int i = 1; i <= n; ++i)
        for (int j = 1; j <= n; ++j)
            weight[i][j] = float(0.001 * arc[i][j].gain
                              - 0.000002 * scale * arc[i][j].risk);

    for (int i = 1; i <= n; ++i) {
        for (int j = 1; j <= n; ++j) {
            double d = double(output[i]) * price[j]
                     - double(output[j]) * price[i];
            cross += d * d;
            if (!possibleEdge(i, j)) continue;

            double w = weight[i][j];
            row[i] = max(row[i], w);
            col[j] = max(col[j], w);
            sum += w;
            squares += w * w;
            asymmetry += abs(w - weight[j][i]);
            ++count;
        }
    }

    count = max(count, 1);
    double mean = sum / count;
    deviation = sqrt(max(0.0025, squares / count - mean * mean));
    costUnit = max(1.0, sqrt(cross / (double(n) * n)));
    symmetric = asymmetry / count < 0.23 * deviation;

    for (int dir = 0; dir < 2; ++dir) {
        for (int x = 1; x <= n; ++x) {
            vector<pair<double, int>> rank;
            rank.reserve(n);

            for (int y = 1; y <= n; ++y) {
                int u = dir ? y : x;
                int v = dir ? x : y;
                if (!possibleEdge(u, v)) continue;

                double alternative = dir ? row[u] : col[v];
                double w = weight[u][v] - 0.48 * alternative;
                rank.emplace_back(-w, y);
            }

            int k = min(LIST, int(rank.size()));
            partial_sort(rank.begin(), rank.begin() + k, rank.end());

            auto &list = candidates[dir][x];
            list.count = k;
            for (int j = 0; j < k; ++j)
                list.id[j] = rank[j].second;
        }
    }
}

/** 使用官方目标的对数，省略与排列无关的归一化常数。 */
inline double objective(int gain, int risk, i64 cost) {
    return log(max(1e-15, double(quality + gain)))
         - double(cost) * invBudget - 0.000002 * risk;
}

/** 分别保存最低费用排列和预算内最高分排列。 */
inline void record() {
    current.value = objective(current.gain, current.risk, current.cost);

    if (current.cost < cheapest.cost ||
        (current.cost == cheapest.cost && current.value > cheapest.value))
        cheapest = current;

    if (current.cost <= budget && current.value > best.value)
        best = current;
}

/** 仅重建受修改区间的位置和两个前缀和。 */
inline void refresh(int l, int r) {
    int o = prefixO[l - 1], p = prefixP[l - 1];

    for (int i = l; i <= r; ++i) {
        int u = a[i];
        pos[u] = i;
        prefixO[i] = o += output[u];
        prefixP[i] = p += price[u];
    }
}

/** 从完整排列重新计算所有精确指标。 */
void evaluate() {
    a[0] = a[n + 1] = 0;
    refresh(1, n);
    current.cost = 0;
    current.gain = current.risk = 0;
    i64 length = initialLength;

    for (int i = 1; i <= n; ++i) {
        int u = a[i];
        current.cost += length * price[u] + i64(output[u]) * outPrice[u];
        length += output[u];
        current.gain += arc[a[i - 1]][u].gain;
        current.risk += arc[a[i - 1]][u].risk;
    }
    record();
}

/** 恢复一个完整排列及其辅助数组。 */
inline void restore(const Plan &plan) {
    current = plan;
    refresh(1, n);
}

/** 双向构造可行拓扑序，优先保留紧截止区间需要的槽位。 */
bool construct(int iteration) {
    bool backward = iteration & 1;
    int mode = iteration / 2;
    int from[N], until[N], degree[N], frequency[N]{};
    double raw[N], priority[N];
    double sumO = 0, sumP = 0;

    for (int u = 1; u <= n; ++u) {
        sumO += output[u];
        sumP += price[u];
    }

    for (int u = 1; u <= n; ++u) {
        from[u] = backward ? n + 1 - high[u] : low[u];
        until[u] = backward ? n + 1 - low[u] : high[u];
        degree[u] = int(backward ? succ[u].size() : pred[u].size());
        ++frequency[until[u]];

        double x = price[u] * sumO;
        double y = output[u] * sumP;
        raw[u] = (x - y) / max(1.0, x + y);
        if (backward) raw[u] = -raw[u];
        priority[u] = raw[u];
    }

    if (mode >= 2) {
        double blend = mode == 2 ? 0.57 : 0.20 + 0.61 * uniform();
        for (int t = n - 1; t >= 0; --t) {
            int u = topo[backward ? n - 1 - t : t];
            const auto &next = backward ? pred[u] : succ[u];
            double unlocked = raw[u];
            for (int v : next)
                unlocked = max(unlocked, priority[v]);
            priority[u] += blend * (unlocked - raw[u]);
        }
    }

    double adjacency = mode < 3 ? 0 : 0.05 + 0.85 * uniform();
    double noise = mode < 3 ? 0 : 0.24 * uniform();
    int last = 0;

    for (int t = 1; t <= n; ++t) {
        int jobs = 0, limit = n;

        // 一旦截止任务恰好填满区间，当前任务必须属于该区间。
        for (int d = t; d <= n; ++d) {
            jobs += frequency[d];
            if (jobs == d - t + 1) {
                limit = d;
                break;
            }
        }

        int chosen = 0;
        double highest = NEG;

        for (int u = 1; u <= n; ++u) {
            if (degree[u] || from[u] > t || until[u] > limit) continue;

            double key = priority[u];
            if (mode == 0) key = -until[u] + 0.1 * raw[u];

            if (mode >= 3) {
                double w = backward ? weight[u][last] : weight[last][u];
                key += adjacency * w / deviation + noise * uniform();
            }

            if (key > highest) {
                highest = key;
                chosen = u;
            }
        }

        if (!chosen) return false;
        a[backward ? n + 1 - t : t] = chosen;
        degree[chosen] = -1;
        --frequency[until[chosen]];

        const auto &next = backward ? pred[chosen] : succ[chosen];
        for (int v : next) --degree[v];
        last = chosen;
    }

    evaluate();
    return true;
}

// 普通操作将三个连续块 B、C、D 改为 D、C、B。
// b 为零表示翻转区间 (a,d]，b 等于 c 表示两块旋转。
struct Move {
    int a, b, c, d;
};

struct Delta {
    i64 cost = 0;
    int gain = 0, risk = 0;
};

/** 短块承担精细调整，长块承担跨区域重新连接。 */
inline int blockLength() {
    int r = rnd(100);
    if (r < 57) return 1;
    if (r < 76) return 2;
    if (r < 90) return 3 + rnd(3);
    if (r < 97) return 6 + rnd(7);
    return 13 + rnd(max(1, n / 6));
}

/** 对候选边表进行偏向前列的随机抽样。 */
inline int neighbor(int u, int dir) {
    const auto &list = candidates[dir][u];
    if (!list.count) return 0;
    int k = rnd(list.count);
    if (rnd(5)) k = rnd(k + 1);
    if (rnd(2)) k = min(k, rnd(min(7, list.count)));
    return list.id[k];
}

/** 根据目标有向边确定旋转方向，并为其寻找第三个切点。 */
inline bool guidedMove(Move &m) {
    int dir = rnd(2);
    int u = rnd(3) ? movable[rnd(int(movable.size()))] : 1 + rnd(n);
    int v = neighbor(u, dir);
    if (!v) return false;

    int p = dir ? pos[v] : pos[u];
    int q = (dir ? pos[u] : pos[v]) - 1;
    if (p == q) return false;

    int l = min(p, q), r = max(p, q);
    int type = rnd(100);

    if (symmetric && p < q && type < 16) {
        if (rnd(2)) m = {p, 0, 0, q + 1};
        else m = {p - 1, 0, 0, q};
        return true;
    }

    // 两个交叉切点对形成保持块内方向的四边交换。
    if (type < 32 && r - l >= 2) {
        bool left = rnd(2);
        if (!l) left = false;
        if (r == n) left = true;

        int available = min(r - l - 1, left ? l : n - r);
        if (available > 0) {
            int len = min(available, blockLength());
            if (left) m = {l - len, l, r - len, r};
            else m = {l, l + len, r, r + len};

            // 少量非等长交换用于同时引入第二条候选边。
            if (rnd(5) == 0) {
                int z = l + 1 + rnd(r - l - 1);
                int x = neighbor(a[z], 0);
                if (x) {
                    int t = pos[x] - 1;
                    if (t < l) m = {t, l, z, r};
                    if (t > r) m = {l, z, r, t};
                }
            }
            return true;
        }
    }

    int z = -1;

    // 第三切点同时决定另外两条新边，优先选择联合收益较高者。
    if (type >= 32 && type < 65) {
        double bestScore = NEG;
        int trials = 2 + rnd(4);

        for (int attempt = 0; attempt < trials; ++attempt) {
            int t;
            if (rnd(2)) {
                int x = neighbor(a[q], 0);
                if (!x) continue;
                t = pos[x] - 1;
            } else {
                int x = neighbor(a[p + 1], 1);
                if (!x) continue;
                t = pos[x];
            }

            if (p < q ? !(t < p || t > q) : !(q < t && t < p))
                continue;

            double score = weight[a[q]][a[t + 1]]
                         + weight[a[t]][a[p + 1]]
                         - weight[a[t]][a[t + 1]];

            if (score > bestScore) {
                bestScore = score;
                z = t;
            }
        }
    }

    if (z < 0) {
        int len = blockLength();
        if (p < q) {
            bool left = rnd(2);
            if (!l) left = false;
            if (r == n) left = true;
            int available = left ? l : n - r;
            if (!available) return false;
            len = min(len, available);
            z = left ? l - len : r + len;
        } else {
            if (r - l < 2) return false;
            len = min(len, r - l - 1);
            z = rnd(2) ? l + len : r - len;
        }
    }

    if (z < l) m = {z, l, l, r};
    else if (z > r) m = {l, r, r, z};
    else m = {l, z, z, r};
    return true;
}

/** 从任务当前允许的移动范围中生成插入、交换和翻转。 */
inline bool randomMove(Move &m) {
    int u = movable[rnd(int(movable.size()))];
    int p = pos[u], l = low[u], r = high[u];

    for (int v : pred[u]) l = max(l, pos[v] + 1);
    for (int v : succ[u]) r = min(r, pos[v] - 1);
    if (l >= r) return false;

    int mode = rnd(100);
    if (mode < 51) {
        int radius = mode < 13 ? 1 + rnd(3)
                   : mode < 33 ? 3 + rnd(10) : 10 + rnd(36);
        l = max(l, p - radius);
        r = min(r, p + radius);
    }

    int q = l + rnd(r - l);
    if (q >= p) ++q;
    int i = min(p, q), j = max(p, q);
    int type = rnd(100);

    if (type < (symmetric ? 18 : 4)) {
        if (!symmetric && j - i > 8) j = i + 1 + rnd(8);
        m = {i - 1, 0, 0, j};
        return true;
    }

    int len = blockLength();

    if (type < 48) {
        int first = min({len, j - i, n - j + 1});
        int second = first;
        if (type >= 41)
            second = min(blockLength(), n - j + 1);
        m = {i - 1, i + first - 1, j - 1, j + second - 1};
    } else {
        len = min(len, n - j + 1);
        if (p == i)
            m = {i - 1, i + len - 1, i + len - 1, j + len - 1};
        else
            m = {i - 1, j - 1, j - 1, j + len - 1};
    }
    return true;
}

/** 仅检查位置改变的任务和相对次序改变的约束。 */
inline bool legal(const Move &m) {
    if (!windows && !edges) return true;
    int x = m.a, b = m.b, c = m.c, d = m.d;

    if (!b) {
        for (int k = x + 1; k <= d; ++k) {
            int u = a[k], target = x + d + 1 - k;
            if (target < low[u] || target > high[u]) return false;
            for (int v : pred[u])
                if (pos[v] > x) return false;
        }
        return true;
    }

    int right = d - b, left = c - x;

    if (high[a[x + 1]] < x + 1 + right ||
        low[a[d]] > d - left)
        return false;

    bool checkOut = edges && (b != c || b - x <= d - c);
    bool checkIn = edges && (b != c || b - x > d - c);

    if (windows || checkOut) {
        for (int k = x + 1; k <= b; ++k) {
            int u = a[k];
            if (high[u] < k + right) return false;
            if (checkOut)
                for (int v : succ[u])
                    if (pos[v] <= d) return false;
        }
    }

    if (windows || checkIn) {
        for (int k = c + 1; k <= d; ++k) {
            int u = a[k];
            if (low[u] > k - left) return false;
            if (checkIn)
                for (int v : pred[u])
                    if (pos[v] > x) return false;
        }
    }

    if (windows && b < c) {
        int shift = (d - c) - (b - x);
        if (shift > 0) {
            for (int k = b + 1; k <= c; ++k)
                if (high[a[k]] < k + shift) return false;
        } else if (shift < 0) {
            for (int k = b + 1; k <= c; ++k)
                if (low[a[k]] > k + shift) return false;
        }
    }
    return true;
}

/** 累加一条新边替换旧边产生的收益和风险差。 */
inline void replaceEdge(Delta &t, int u, int v, int x, int y) {
    t.gain += arc[u][v].gain - arc[x][y].gain;
    t.risk += arc[u][v].risk - arc[x][y].risk;
}

/** 利用块输出和与块单价和计算精确的交叉费用变化。 */
inline Delta difference(const Move &m) {
    Delta t;
    int x = m.a, b = m.b, c = m.c, d = m.d;

    if (!b) {
        replaceEdge(t, a[x], a[d], a[x], a[x + 1]);
        replaceEdge(t, a[x + 1], a[d + 1], a[d], a[d + 1]);

        for (int k = x + 1; k <= d; ++k) {
            int u = a[k];
            i64 after = prefixO[d] - prefixO[k];
            i64 before = prefixO[k - 1] - prefixO[x];
            t.cost += (after - before) * price[u];
            if (k < d)
                replaceEdge(t, a[k + 1], u, u, a[k + 1]);
        }
        return t;
    }

    i64 ob = prefixO[b] - prefixO[x];
    i64 oc = prefixO[c] - prefixO[b];
    i64 od = prefixO[d] - prefixO[c];
    i64 pb = prefixP[b] - prefixP[x];
    i64 pc = prefixP[c] - prefixP[b];
    i64 pd = prefixP[d] - prefixP[c];

    t.cost = od * (pb + pc) + oc * pb
           - ob * (pc + pd) - oc * pd;

    replaceEdge(t, a[x], a[c + 1], a[x], a[x + 1]);
    replaceEdge(t, a[b], a[d + 1], a[d], a[d + 1]);

    if (b == c) {
        replaceEdge(t, a[d], a[x + 1], a[b], a[b + 1]);
    } else {
        replaceEdge(t, a[d], a[b + 1], a[b], a[b + 1]);
        replaceEdge(t, a[c], a[x + 1], a[c], a[c + 1]);
    }
    return t;
}

/** 执行已经接受的操作，对短块旋转使用连续内存复制。 */
inline void commit(const Move &m, const Delta &t) {
    int x = m.a, b = m.b, c = m.c, d = m.d;
    int buffer[N];

    if (!b) {
        reverse(a + x + 1, a + d + 1);
    } else if (b - x == d - c) {
        swap_ranges(a + x + 1, a + b + 1, a + c + 1);
    } else if (b == c) {
        int first = b - x, second = d - b;

        if (first <= second) {
            memcpy(buffer, a + x + 1, first * sizeof(int));
            memmove(a + x + 1, a + b + 1, second * sizeof(int));
            memcpy(a + x + second + 1, buffer, first * sizeof(int));
        } else {
            memcpy(buffer, a + b + 1, second * sizeof(int));
            memmove(a + x + second + 1, a + x + 1, first * sizeof(int));
            memcpy(a + x + 1, buffer, second * sizeof(int));
        }
    } else {
        int k = 0;
        for (int i = c + 1; i <= d; ++i) buffer[k++] = a[i];
        for (int i = b + 1; i <= c; ++i) buffer[k++] = a[i];
        for (int i = x + 1; i <= b; ++i) buffer[k++] = a[i];
        memcpy(a + x + 1, buffer, k * sizeof(int));
    }

    refresh(x + 1, d);
    current.cost += t.cost;
    current.gain += t.gain;
    current.risk += t.risk;
    record();
}

double temperatureHint = 0;
double penaltyHint = 0.65;

/** 对较小的收益变化使用对数级数加速，较大变化直接计算。 */
inline double logGainChange(int delta) {
    if (!delta) return 0;
    double old = quality + current.gain;
    double next = old + delta;

    if (old > 0 && next > 0 && abs(delta) * 8.0 < old) {
        double x = delta / (old + next);
        double y = x * x;
        return 2 * x * (1 + y * (1.0 / 3 + y * (0.2 + y / 7)));
    }
    return log(max(1e-15, next) / max(1e-15, old));
}

/** 计算目标变化，并根据超预算的增量施加自适应罚项。 */
inline double energyChange(const Delta &t, double penalty) {
    i64 oldExcess = max(0LL, current.cost - budget);
    i64 newExcess = max(0LL, current.cost + t.cost - budget);

    return scale * (logGainChange(t.gain) - 0.000002 * t.risk
        - invBudget * (double(t.cost) + penalty * (newExcess - oldExcess)));
}

/** 多邻域退火，通过实际劣化接受率校温，并在末段逐步冻结。 */
void anneal(double endTime, bool costOnly, int heat) {
    if (movable.empty()) return;
    double begin = elapsed(), duration = endTime - begin;
    if (duration <= 0) return;

    double temperature = costOnly ? 2.5 : max(0.03, deviation * 0.57);

    if (!costOnly && heat && temperatureHint > 0) {
        double factor = heat == 1 ? 1.40 : heat == 2 ? 1.0 : 0.67;
        temperature = temperatureHint * factor;
    }

    double startTarget = costOnly ? 0.09 :
        heat == 0 ? 0.059 : heat == 1 ? 0.016 :
        heat == 2 ? 0.0055 : 0.0024;

    double endTarget = costOnly ? 0.0016 :
        min(0.0032, 0.00042 + 0.32 / max(1, n));

    startTarget = max(startTarget, endTarget);
    double penalty = max(0.06, penaltyHint);
    double freezeTemperature = temperature;
    double learned = 0, lastTune = 0;
    int learnCount = 0, downhill = 0, accepted = 0;
    int observed = 0, excess = 0;
    bool frozen = false, finalStage = false;

    for (;;) {
        double now = elapsed();
        if (now >= endTime) break;
        double progress = (now - begin) / duration;

        if (progress >= 0.75 && !frozen) {
            frozen = true;
            freezeTemperature = temperature;
        }

        if (frozen) {
            temperature = freezeTemperature * exp(-13.6 * (progress - 0.75));
            if (progress > 0.965) temperature = 0;
        }

        if (!finalStage && progress >= 0.88) {
            finalStage = true;
            if (costOnly) restore(cheapest);
            else if (best.cost != INF) restore(best);
        }

        int guidedRate = costOnly ? 0 : int(40 + 31 * progress);
        if (n < 25) guidedRate /= 2;

        for (int iteration = 0; iteration < 1536; ++iteration) {
            if (!(iteration & 15)) {
                ++observed;
                excess += current.cost > budget;
            }

            Move m;
            bool made = guidedRate && rnd(100) < guidedRate && guidedMove(m);
            if (!made && !randomMove(m)) continue;
            if (!legal(m)) continue;

            Delta t = difference(m);
            if (finalStage && !costOnly && current.cost + t.cost > budget)
                continue;

            double change = costOnly ? -double(t.cost) / costUnit
                                     : energyChange(t, penalty);

            if (change < -1e-11) {
                ++downhill;
                if (temperature <= 0 ||
                    -change > temperature * logTable[random32() & 65535])
                    continue;
                ++accepted;
            } else if (change < 1e-11 && rnd(3) == 0) {
                continue;
            }

            commit(m, t);
            if (costOnly && current.cost <= budget) return;
        }

        if (!frozen && (downhill >= 2300 ||
            (progress - lastTune >= 0.019 && downhill >= 100))) {
            double f = min(1.0, progress / 0.75);
            double target = startTarget * pow(endTarget / startTarget, f);
            double actual = (accepted + 0.23) / (downhill + 1.0);
            double adjust = clamp(0.205 * log(target / actual), -0.23, 0.23);

            temperature = clamp(temperature * exp(adjust), 1e-9, 1e8);

            if (!costOnly && progress > 0.43 && progress < 0.70) {
                learned += log(temperature);
                ++learnCount;
            }

            downhill = accepted = 0;
            lastTune = progress;
        }

        if (!costOnly && !finalStage && observed >= 384) {
            double rate = double(excess) / observed;
            if (rate > 0.25)
                penalty = min(1e8, penalty * 1.24 + 0.09);
            else if (rate < 0.025)
                penalty = max(0.01, penalty * 0.89);

            if (progress > 0.79 && current.cost > budget)
                penalty = min(1e8, penalty * 1.45 + 0.25);

            observed = excess = 0;
        }
    }

    if (!costOnly && learnCount) {
        double t = exp(learned / learnCount);
        if (!heat || temperatureHint <= 0) temperatureHint = t;
        else temperatureHint = 0.73 * temperatureHint + 0.27 * t;
    }

    if (!costOnly) penaltyHint = clamp(penalty, 0.04, 10000.0);
}

// 小规模完整子集动态规划。
double smallDP[1 << SMALL][SMALL];
unsigned char smallParent[1 << SMALL][SMALL];
int smallOutput[1 << SMALL];

/** 枚举完整任务子集，以末任务为状态求解线性化目标。 */
bool exactPass(bool costOnly, double multiplier, double endTime) {
    int masks = 1 << n;
    u32 required[SMALL]{};
    double factor = max(0.001, 0.001 * (quality + current.gain));
    double costFactor = costOnly ? 1.0 : factor * invBudget * multiplier;
    double reward[SMALL][SMALL];

    for (int i = 0; i < n; ++i) {
        for (int v : pred[i + 1]) required[i] |= 1u << (v - 1);
        for (int j = 0; j < n; ++j) {
            Edge e = arc[i + 1][j + 1];
            reward[i][j] = costOnly ? 0 :
                0.001 * e.gain - 0.000002 * factor * e.risk;
        }
    }

    smallOutput[0] = 0;
    for (int mask = 1; mask < masks; ++mask) {
        if (!(mask & 1023) && elapsed() >= endTime) return false;

        int bit = countr_zero(u32(mask));
        smallOutput[mask] = smallOutput[mask & (mask - 1)] + output[bit + 1];
        int position = popcount(u32(mask));

        for (u32 choices = mask; choices; choices &= choices - 1) {
            int j = countr_zero(choices);
            int u = j + 1, previous = mask ^ (1 << j);
            double &value = smallDP[mask][j];
            value = NEG;

            if (position < low[u] || position > high[u] ||
                (required[j] & ~u32(previous)))
                continue;

            double maximum = previous ? NEG : 0;
            int parent = 0;

            for (u32 rest = previous; rest; rest &= rest - 1) {
                int h = countr_zero(rest);
                double v = smallDP[previous][h] + reward[h][j];
                if (v > maximum) {
                    maximum = v;
                    parent = h;
                }
            }

            if (maximum <= NEG / 2) continue;
            value = maximum - costFactor * double(i64(smallOutput[previous]) * price[u]);
            smallParent[mask][j] = static_cast<unsigned char>(parent);
        }
    }

    int mask = masks - 1;
    int last = int(max_element(smallDP[mask], smallDP[mask] + n)
                 - smallDP[mask]);

    if (smallDP[mask][last] <= NEG / 2) return false;

    for (int p = n; p >= 1; --p) {
        a[p] = last + 1;
        int previous = smallParent[mask][last];
        mask ^= 1 << last;
        last = previous;
    }

    evaluate();
    return true;
}

/** 迭代对数目标的切线，并搜索使最优排列满足预算的费用乘子。 */
bool solveSmall(double endTime) {
    if (n > SMALL) return false;

    if (best.cost == INF) {
        restore(cheapest);
        if (!exactPass(true, 1, endTime)) return false;
    }
    if (best.cost == INF) return false;

    double lower = 1, upper = 0, multiplier = 1;
    for (int iteration = 0; iteration < 15 && elapsed() < endTime; ++iteration) {
        restore(best);
        int oldGain = current.gain;
        if (!exactPass(false, multiplier, endTime)) return false;

        if (current.cost <= budget) {
            // 切线最优解与切点收益一致时，原目标也达到全局上界。
            if (multiplier == 1 && oldGain == current.gain &&
                quality + oldGain > 0)
                return true;

            if (multiplier == 1) continue;
            upper = multiplier;
        } else {
            lower = multiplier;
        }

        multiplier = upper ? (lower + upper) * 0.5 : lower * 2;
    }
    return false;
}

// 大邻域束搜索。每个块内部顺序固定，块之间允许整体重新排列。
struct Piece {
    int l, r, first, last;
    int length, sumO, sumP;
    int earliest, latest;
    u64 requiresMask;
};

struct State {
    u64 used;
    i64 cost;
    double value, priority;
    int last, parent, length, holes;
};

State layers[KMAX + 1][WIDTH];
State buckets[WIDTH * 4];
int active[WIDTH * 4];
Piece piece[KMAX + 1];
double connection[KMAX + 1][KMAX + 1];
u64 expired[N];

/** 对已使用集合和末块进行混合散列，用于束内去重。 */
inline int stateHash(u64 mask, int last, int bucketMask) {
    u64 x = mask ^ (0x9e3779b97f4a7c15ULL * (last + 1));
    x ^= x >> 30;
    x *= 0xbf58476d1ce4e5b9ULL;
    x ^= x >> 27;
    return int(x & u64(bucketMask));
}

/** 按给定切点建立块窗口、块依赖以及前后端连接收益。 */
void preparePieces(const int *cuts, int k, bool backward, bool costOnly) {
    int owner[N];
    fill(owner, owner + N, -1);
    int left = cuts[0], right = cuts[k];
    int length = right - left;

    for (int i = 0; i < k; ++i) {
        int j = backward ? k - 1 - i : i;
        Piece &b = piece[i];
        b.l = cuts[j] + 1;
        b.r = cuts[j + 1];
        b.first = backward ? a[b.r] : a[b.l];
        b.last = backward ? a[b.l] : a[b.r];
        b.length = b.r - b.l + 1;
        b.sumO = prefixO[b.r] - prefixO[b.l - 1];
        b.sumP = prefixP[b.r] - prefixP[b.l - 1];
        b.requiresMask = 0;
        b.earliest = 0;
        b.latest = length - b.length;

        int offset = backward ? right - b.r : b.l - left - 1;

        for (int p = b.l; p <= b.r; ++p) {
            int u = a[p];
            owner[u] = i;
            int lo = backward ? p - high[u] : low[u] - p;
            int hi = backward ? p - low[u] : high[u] - p;
            b.earliest = max(b.earliest, offset + lo);
            b.latest = min(b.latest, offset + hi);
        }
    }

    fill(expired, expired + length + 1, 0);

    for (int i = 0; i < k; ++i) {
        Piece &b = piece[i];
        for (int p = b.l; p <= b.r; ++p) {
            int u = a[p];
            const auto &need = backward ? succ[u] : pred[u];
            for (int v : need) {
                int j = owner[v];
                if (j >= 0 && j != i) b.requiresMask |= 1ULL << j;
            }
        }

        if (b.latest < length)
            expired[b.latest + 1] |= 1ULL << i;
    }

    for (int p = 1; p <= length; ++p)
        expired[p] |= expired[p - 1];

    piece[k].last = backward ? a[right + 1] : a[left];
    piece[k].first = backward ? a[left] : a[right + 1];

    double factor = max(0.001, 0.001 * (quality + current.gain));
    double raw[KMAX + 1][KMAX + 1];

    for (int i = 0; i <= k; ++i) {
        for (int j = 0; j <= k; ++j) {
            int u = piece[i].last, v = piece[j].first;
            Edge e = backward ? arc[v][u] : arc[u][v];
            raw[i][j] = costOnly ? 0 :
                0.001 * e.gain - 0.000002 * factor * e.risk;
        }
    }

    // 分摊旧边收益，消除不同部分排列之间的基准差异。
    double alpha = 0.20 + 0.60 * uniform();
    for (int i = 0; i <= k; ++i) {
        int originalNext = i == k ? 0 : i + 1;
        for (int j = 0; j <= k; ++j) {
            int originalPrevious = j == 0 ? k : j - 1;
            connection[i][j] = raw[i][j]
                - alpha * raw[i][originalNext]
                - (1 - alpha) * raw[originalPrevious][j];
        }
    }
}

/**
 * 每层扩展一个完整块。
 * 新块越过的所有未使用前块决定精确费用差。
 * 相同已用集合和末块具有相同后续选择，按搜索目标合并。
 */
bool beamPass(const int *cuts, int k, int width, bool backward,
              bool costOnly, double endTime) {
    preparePieces(cuts, k, backward, costOnly);

    const u64 full = (1ULL << k) - 1;
    const int bucketCount = width * 4;
    const int direction = backward ? -1 : 1;

    double factor = max(0.001, 0.001 * (quality + current.gain));
    double unit = costOnly ? 1.0 : factor * invBudget;
    double extra = 0;

    if (!costOnly && current.cost > 0.955 * double(budget) && rnd(3))
        extra = min(100.0, penaltyHint * (0.15 + uniform()));

    double fragmentPenalty = costOnly ? 0 :
        deviation * (0.025 + 0.37 * uniform());

    double overPenalty = costOnly ? 0 :
        unit * min(1000.0, 0.45 + 0.65 * penaltyHint);

    layers[0][0] = {0, 0, 0, 0, k, -1, 0, 0};
    int count = 1;
    State winner{};
    double bestPriority = NEG;

    for (int depth = 0; depth < k; ++depth) {
        if (!(depth & 1) && elapsed() >= endTime) return false;

        int live = 0;
        bool finalLayer = depth + 1 == k;

        for (int h = 0; h < bucketCount; ++h)
            buckets[h].priority = NEG;

        for (int s = 0; s < count; ++s) {
            const State &base = layers[depth][s];
            u64 remaining = full ^ base.used;

            // 按原顺序扫描剩余块，累积所有会被当前块越过的块。
            i64 priorO = 0, priorP = 0;

            for (u64 rest = remaining; rest; rest &= rest - 1) {
                int i = countr_zero(rest);
                u64 bit = 1ULL << i;
                const Piece &b = piece[i];

                i64 change = direction *
                    (i64(b.sumO) * priorP - i64(b.sumP) * priorO);
                priorO += b.sumO;
                priorP += b.sumP;

                if (base.length < b.earliest || base.length > b.latest ||
                    (b.requiresMask & remaining))
                    continue;

                int length = base.length + b.length;
                if (expired[length] & (remaining ^ bit)) continue;

                i64 cost = base.cost + change;
                double value = base.value + connection[base.last][i]
                             - unit * (1 + extra) * double(change);

                u64 used = base.used | bit;
                int holes = base.holes;

                if (!costOnly) {
                    u64 nextBit = base.last == k ? 1ULL : 2ULL << base.last;
                    holes += !(base.used & nextBit);
                    holes -= bool(((base.used << 1) | 1ULL) & bit);
                }

                if (finalLayer) {
                    if (!costOnly && current.cost + cost > budget)
                        continue;

                    double score = value + connection[i][k]
                                 + unit * extra * double(cost);

                    if (score > bestPriority) {
                        bestPriority = score;
                        winner = {used, cost, value, score, i, s, length, holes};
                    }
                    continue;
                }

                // 对尚未闭合的旧路径片段估计后续连接损失。
                double priority = value - fragmentPenalty * holes;

                if (!costOnly && current.cost + cost > budget)
                    priority -= overPenalty * double(current.cost + cost - budget);

                int h = stateHash(used, i, bucketCount - 1);
                State &slot = buckets[h];

                if (priority > slot.priority) {
                    if (slot.priority == NEG) active[live++] = h;
                    slot = {used, cost, value, priority, i, s, length, holes};
                }
            }
        }

        if (finalLayer) break;
        if (!live) return false;

        if (live > width) {
            nth_element(active, active + width, active + live,
                [](int x, int y) {
                    return buckets[x].priority > buckets[y].priority;
                });
            live = width;
        }

        count = live;
        for (int i = 0; i < count; ++i)
            layers[depth + 1][i] = buckets[active[i]];
    }

    if (bestPriority <= NEG / 2) return false;

    int sequence[KMAX];
    sequence[k - 1] = winner.last;
    int parent = winner.parent;

    for (int d = k - 1; d >= 1; --d) {
        const State &s = layers[d][parent];
        sequence[d - 1] = s.last;
        parent = s.parent;
    }

    int buffer[N], length = 0;
    for (int j = 0; j < k; ++j) {
        int i = sequence[backward ? k - 1 - j : j];
        for (int p = piece[i].l; p <= piece[i].r; ++p)
            buffer[length++] = a[p];
    }

    memcpy(a + cuts[0] + 1, buffer, length * sizeof(int));
    evaluate();
    return true;
}

/** 从若干随机位置中挑选弱连接，作为大邻域的搜索中心。 */
inline int weakPosition(bool costOnly) {
    int chosen = 1 + rnd(n);
    double worst = numeric_limits<double>::infinity();

    for (int t = 0; t < 7; ++t) {
        int p = 1 + rnd(n);
        int u = a[p];
        double value;

        if (costOnly) {
            int v = a[p + 1];
            value = (double(output[v]) * price[u]
                   - double(output[u]) * price[v]) / costUnit;
        } else {
            value = weight[a[p - 1]][u] + weight[u][a[p + 1]]
                  + 0.33 * deviation * uniform();
            if (low[u] == high[u]) value += 2 * deviation;
        }

        if (value < worst) {
            worst = value;
            chosen = p;
        }
    }
    return chosen;
}

/** 混合连续单任务、随机长块和稀疏切点三种大邻域。 */
int chooseCuts(int *cuts, bool costOnly) {
    int k = min(n, 12 + rnd(33));
    int mode = rnd(100);
    int length = k;

    if (mode >= 49 && mode < 83)
        length = min(n, k + 1 + rnd(2 * k));
    else if (mode >= 83)
        length = min(n, k + rnd(max(1, n - k + 1)));

    int center = rnd(4) ? weakPosition(costOnly) : 1 + rnd(n);
    int left = clamp(center - 1 - rnd(length), 0, n - length);
    int right = left + length;

    if (length == k) {
        for (int i = 0; i <= k; ++i) cuts[i] = left + i;
        return k;
    }

    int available[N], count = 0;
    for (int p = left + 1; p < right; ++p)
        available[count++] = p;

    cuts[0] = left;
    cuts[k] = right;

    for (int t = 1; t < k; ++t) {
        int chosen = rnd(count);

        if (!costOnly && rnd(4)) {
            int trials = mode >= 83 ? 5 : 3;
            double worst = 1e100;

            for (int j = 0; j < trials; ++j) {
                int h = rnd(count), p = available[h];
                double w = weight[a[p]][a[p + 1]]
                         + 0.42 * deviation * uniform();
                if (w < worst) {
                    worst = w;
                    chosen = h;
                }
            }
        }

        cuts[t] = available[chosen];
        available[chosen] = available[--count];
    }

    sort(cuts + 1, cuts + k);
    return k;
}

/** 反复重排不同范围的块，交替使用正向和反向束搜索。 */
void improveBeam(double endTime, bool costOnly) {
    int cuts[KMAX + 1];
    int iteration = 0;

    while (elapsed() + 0.20 < endTime) {
        if (costOnly) restore(cheapest);
        else if (best.cost != INF) restore(best);
        else return;

        int k = chooseCuts(cuts, costOnly);
        if (k < 2) return;

        int width = 64;
        int choice = rnd(100);
        if (choice < 24) width = 32;
        else if (choice >= 74) width = 128;
        if (k <= 21 && choice >= 89) width = 256;

        beamPass(cuts, k, width, iteration & 1, costOnly, endTime);
        if (costOnly && best.cost != INF) return;
        ++iteration;
    }
}

/** 判断一个预算内操作能否严格改善官方目标。 */
inline bool improving(const Move &m) {
    if (!legal(m)) return false;
    Delta t = difference(m);
    if (current.cost + t.cost > budget) return false;

    double change = logGainChange(t.gain)
                  - 0.000002 * t.risk - invBudget * double(t.cost);

    if (change <= 1e-13) return false;
    commit(m, t);
    return true;
}

/** 系统枚举短块插入与等长交换，补充随机抽样未覆盖的邻域。 */
void polish(double endTime) {
    if (best.cost == INF || elapsed() >= endTime) return;
    restore(best);

    for (int pass = 0; pass < 4; ++pass) {
        bool changed = false;
        int limit = min(n / 2, pass == 0 ? 7 : 11);

        for (int len = 1; len <= limit; ++len) {
            int start = rnd(max(1, n - len));

            for (int step = 0; step < n - len; ++step) {
                if (!(step & 7) && elapsed() >= endTime) return;

                int i = (start + step) % (n - len);
                for (int j = i + len + 1; j <= n; ++j) {
                    Move first{i, i + len, i + len, j};
                    if (improving(first)) {
                        changed = true;
                        continue;
                    }

                    if (j - i != 2 * len) {
                        Move second{i, j - len, j - len, j};
                        if (improving(second)) {
                            changed = true;
                            continue;
                        }
                    }

                    if (j - i > 2 * len) {
                        Move exchange{i, i + len, j - len, j};
                        if (improving(exchange)) changed = true;
                    }
                }
            }
        }

        if (!changed) break;
    }
}

/** 独立检查排列、位置、先后约束和精确总费用。 */
bool validate(const Plan &plan) {
    if (plan.cost == INF) return false;

    int where[N]{};
    i64 length = initialLength, cost = 0;

    for (int p = 1; p <= n; ++p) {
        int u = plan.a[p];
        if (u < 1 || u > n || where[u]) return false;
        if (p < low[u] || p > high[u]) return false;

        where[u] = p;
        cost += length * price[u] + i64(output[u]) * outPrice[u];
        length += output[u];
    }

    for (int u = 1; u <= n; ++u)
        for (int v : succ[u])
            if (where[u] >= where[v]) return false;

    return cost <= budget;
}

/** 先寻找预算内排列，再交替执行退火、大邻域重排和确定性精修。 */
void solve() {
    prepareGraph();
    prepareCandidates();

    for (int iteration = 0; iteration < 24; ++iteration) {
        construct(iteration);
        if (iteration >= 5 && elapsed() >= deadline * 0.075) break;
    }

    initialBest = best;
    if (movable.empty() || n == 1) return;

    if (n <= SMALL) {
        double endTime = min(deadline,
            elapsed() + 0.24 * max(0.0, deadline - elapsed()));
        if (solveSmall(endTime)) return;
    }

    // 费用修复阶段不消耗精力优化尚不可行的相邻收益。
    int repair = 0;
    while (best.cost == INF && elapsed() < deadline) {
        restore(cheapest);
        double now = elapsed();
        double endTime = min(deadline, now + min(410.0, 85.0 + 0.48 * n));

        anneal(now + 0.72 * (endTime - now), true, repair % 3);
        if (best.cost == INF && elapsed() < endTime)
            improveBeam(endTime, true);
        ++repair;
    }

    if (best.cost == INF || elapsed() >= deadline) return;

    double begin = elapsed();
    double remaining = deadline - begin;
    double difficulty = 0.65 * n + 1.35 * sqrt(max(1.0, totalWidth));
    int rounds = clamp(3 + int(2150.0 / max(1.0, difficulty)), 5, 25);

    if (remaining < 650) rounds = min(rounds, 3);
    if (remaining < 180) rounds = 1;

    double polishTime = min(105.0, remaining * 0.036);
    double searchTime = remaining - polishTime;
    double totalWeight = rounds + 1.1;
    double completedWeight = 0;

    for (int round = 0; round < rounds; ++round) {
        double now = elapsed();
        if (now >= deadline - polishTime) break;

        completedWeight += round == 0 ? 2.1 : 1.0;
        double endTime = min(deadline - polishTime,
            begin + searchTime * completedWeight / totalWeight);

        if (endTime <= now) continue;

        int heat;
        if (round == 0) {
            heat = 0;
            restore(best);
        } else if (round == rounds - 1) {
            heat = 3;
            restore(best);
        } else if (round % 6 == 4) {
            heat = 0;
            if (initialBest.cost != INF && rnd(2)) restore(initialBest);
            else restore(cheapest);
        } else {
            heat = round % 3 == 1 ? 1 : 2;
            restore(best);
        }

        double beamFraction = round == 0 ? 0.13 : 0.20;
        if (round == rounds - 1) beamFraction = 0.29;
        if (n < 50) beamFraction += 0.06;

        double annealEnd = endTime - (endTime - now) * beamFraction;
        anneal(annealEnd, false, heat);

        if (elapsed() < endTime)
            improveBeam(endTime, false);
    }

    polish(deadline);

    if (elapsed() + 1.0 < deadline) {
        restore(best);
        anneal(deadline, false, 3);
    }
}

/** 从启动开始计时，最终输出经过独立复核的最好排列。 */
int run() {
    deadline = max(1.0, double(SEARCH_MS) - 8.0);
    readInput();

    if (n == 1) {
        puts("1");
        return 0;
    }

    solve();

    const Plan *answer = &best;
    if (!validate(best)) {
        if (validate(initialBest)) answer = &initialBest;
        else answer = &cheapest;
    }

    for (int p = 1; p <= n; ++p)
        printf("%d%c", answer->a[p], p == n ? '\n' : ' ');

    return 0;
}

} // namespace routing

int main() {
    return routing::run();
}