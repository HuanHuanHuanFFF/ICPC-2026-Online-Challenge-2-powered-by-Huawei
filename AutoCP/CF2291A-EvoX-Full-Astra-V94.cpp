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
using u64 = uint64_t;
using u32 = uint32_t;
using Clock = chrono::steady_clock;

constexpr int N = 504;
constexpr int LIST = 44;
constexpr int HISTORY = 8;
constexpr int SMALL = 18;
constexpr int MAXK = 60;
constexpr int WIDTH = 256;
constexpr i64 INF = numeric_limits<i64>::max();
constexpr double NEG = -1e100;

const auto startup = Clock::now();
const double deadline = max(1.0, double(SEARCH_MS) - 9.0);

int n, initialLength, edgeCount, quality;
i64 budget;
int output[N], price[N], outPrice[N], low[N], high[N];

struct Edge {
    int gain, risk;
};

Edge arc[N][N];
float weight[N][N];
double rowMax[N], colMax[N];

vector<int> pred[N], succ[N], topo, movable;
bitset<N> ancestor[N], descendant[N];

bool windows, symmetric;
double invBudget, scale, deviation, costUnit, totalWidth;
double temperatureHint, penaltyHint = 0.65;
double exponential[32768];

u64 rng = 0x243f6a8885a308d3ULL;

/** 从启动时刻计算毫秒数，包含输入和预处理。 */
inline double elapsed() {
    return chrono::duration<double, milli>(Clock::now() - startup).count();
}

/** 使用快速 xorshift64* 随机序列。 */
inline u32 random32() {
    rng ^= rng >> 12;
    rng ^= rng << 25;
    rng ^= rng >> 27;
    return u32((rng * 2685821657736338717ULL) >> 32);
}

/** 用乘法高位将随机数映射到指定区间。 */
inline int rnd(int bound) {
    return int((u64(random32()) * u32(bound)) >> 32);
}

/** 生成开区间内的均匀随机数。 */
inline double uniform() {
    return (random32() + 0.5) / 4294967296.0;
}

struct Reader {
    unsigned char data[65536];
    int cursor = 0, length = 0;

    /** 分块读取标准输入。 */
    inline int get() {
        if (cursor == length) {
            length = int(fread(data, 1, sizeof(data), stdin));
            cursor = 0;
            if (!length) return -1;
        }
        return data[cursor++];
    }

    /** 实数精确转换为千分之一单位。 */
    i64 number(bool decimal = false) {
        int c;
        do c = get(); while (c >= 0 && c <= 32);

        i64 x = 0;
        while (c >= '0' && c <= '9') {
            x = x * 10 + c - '0';
            c = get();
        }

        if (decimal) {
            x *= 1000;
            if (c == '.') {
                int unit = 100;
                c = get();
                while (c >= '0' && c <= '9') {
                    x += (c - '0') * unit;
                    unit /= 10;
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

Neighbors candidate[2][N];
int history[HISTORY][2][N];
int historyCount, historyCursor;

/** 读取实例并初始化随机序列和退火概率表。 */
void readInput() {
    n = int(input.number());
    initialLength = int(input.number());
    budget = input.number();
    invBudget = 1.0 / double(budget);

    for (int u = 1; u <= n; ++u) {
        quality += int(input.number(true));
        output[u] = int(input.number());
        price[u] = int(input.number());
        outPrice[u] = int(input.number());
        rng = rng * 6364136223846793005ULL
            + output[u] + 100003ULL * price[u];
    }

    for (int i = 1; i <= n; ++i)
        for (int j = 1; j <= n; ++j)
            arc[i][j].gain = int(input.number(true));

    for (int i = 1; i <= n; ++i)
        for (int j = 1; j <= n; ++j)
            arc[i][j].risk = int(input.number(true));

    edgeCount = int(input.number());
    for (int i = 0; i < edgeCount; ++i) {
        int u = int(input.number());
        int v = int(input.number());
        pred[v].push_back(u);
        succ[u].push_back(v);
    }

    for (int u = 1; u <= n; ++u) {
        low[u] = int(input.number());
        high[u] = int(input.number());
        windows |= low[u] != 1 || high[u] != n;
    }

    rng ^= u64(budget) + u64(n) * 11995408973635179863ULL;
    if (!rng) rng = 1;

    for (int i = 0; i < 32768; ++i)
        exponential[i] = -log((i + 0.5) / 32768.0);
}

/** 求传递闭包，并利用祖先和后继的槽位需求收紧窗口。 */
void prepareGraph() {
    int degree[N]{}, temp[N];

    for (int u = 1; u <= n; ++u) {
        degree[u] = int(pred[u].size());
        if (!degree[u]) topo.push_back(u);
    }

    for (int t = 0; t < int(topo.size()); ++t) {
        int u = topo[t];
        for (int v : succ[u]) {
            ancestor[v] |= ancestor[u];
            ancestor[v].set(u);
            if (!--degree[v]) topo.push_back(v);
        }
    }

    for (int t = n - 1; t >= 0; --t) {
        int u = topo[t];
        for (int v : succ[u]) {
            descendant[u] |= descendant[v];
            descendant[u].set(v);
        }
    }

    for (int u : topo) {
        int m = 0;
        for (int v = 1; v <= n; ++v)
            if (ancestor[u][v]) temp[m++] = low[v];

        sort(temp, temp + m);
        int next = 1;
        for (int j = 0; j < m; ++j)
            next = max(next, temp[j]) + 1;

        low[u] = max(low[u], next);
    }

    for (int t = n - 1; t >= 0; --t) {
        int u = topo[t], m = 0;
        for (int v = 1; v <= n; ++v)
            if (descendant[u][v]) temp[m++] = high[v];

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

/** 排除方向、窗口和必需中间任务导致的不可能相邻边。 */
inline bool possible(int u, int v) {
    if (u == v || descendant[v][u]) return false;
    if (low[u] + 1 > high[v] || low[v] > high[u] + 1)
        return false;
    return !(descendant[u] & ancestor[v]).any();
}

/** 按当前收益尺度和端点机会成本建立双向候选表。 */
void prepareCandidates(double factor) {
    scale = max(1.0, factor);

    fill(rowMax, rowMax + N, NEG);
    fill(colMax, colMax + N, NEG);

    double sum = 0, squares = 0, cross = 0, asym = 0;
    int count = 0;

    for (int u = 1; u <= n; ++u)
        for (int v = 1; v <= n; ++v)
            weight[u][v] = float(0.001 * arc[u][v].gain
                               - 0.000002 * scale * arc[u][v].risk);

    for (int u = 1; u <= n; ++u) {
        for (int v = 1; v <= n; ++v) {
            double d = double(output[u]) * price[v]
                     - double(output[v]) * price[u];
            cross += d * d;

            if (!possible(u, v)) continue;
            double w = weight[u][v];
            rowMax[u] = max(rowMax[u], w);
            colMax[v] = max(colMax[v], w);
            sum += w;
            squares += w * w;
            asym += abs(w - weight[v][u]);
            ++count;
        }
    }

    count = max(1, count);
    double mean = sum / count;
    deviation = sqrt(max(0.0025, squares / count - mean * mean));
    costUnit = max(1.0, sqrt(cross / (double(n) * n)));
    symmetric = asym / count < 0.24 * deviation;

    for (int u = 0; u <= n; ++u) {
        if (rowMax[u] < NEG / 2) rowMax[u] = mean;
        if (colMax[u] < NEG / 2) colMax[u] = mean;
    }

    vector<pair<double, int>> rank;
    rank.reserve(n);

    for (int dir = 0; dir < 2; ++dir) {
        for (int x = 1; x <= n; ++x) {
            rank.clear();

            for (int y = 1; y <= n; ++y) {
                int u = dir ? y : x;
                int v = dir ? x : y;
                if (!possible(u, v)) continue;

                double alternative = dir ? rowMax[u] : colMax[v];
                double distance = max({0, low[v] - high[u] - 1,
                                          low[u] + 1 - high[v]});
                rank.emplace_back(0.49 * alternative - weight[u][v]
                                 + distance * 0.01, y);
            }

            int k = min(LIST, int(rank.size()));
            partial_sort(rank.begin(), rank.begin() + k, rank.end());

            auto &list = candidate[dir][x];
            list.count = k;
            for (int j = 0; j < k; ++j)
                list.id[j] = rank[j].second;
        }
    }
}

/** 用原始对数目标记录预算内最优解和最低费用解。 */
inline void record() {
    current.value = log(max(1e-15, double(quality + current.gain)))
                  - double(current.cost) * invBudget
                  - 0.000002 * current.risk;

    if (current.cost < cheapest.cost ||
        (current.cost == cheapest.cost && current.value > cheapest.value))
        cheapest = current;

    if (current.cost <= budget && current.value > best.value)
        best = current;
}

/** 重建指定区间的位置和两个前缀和。 */
inline void refresh(int left, int right) {
    int o = prefixO[left - 1], p = prefixP[left - 1];

    for (int i = left; i <= right; ++i) {
        int u = a[i];
        pos[u] = i;
        prefixO[i] = o += output[u];
        prefixP[i] = p += price[u];
    }
}

/** 从完整排列精确重算费用、相邻收益和风险。 */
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

/** 恢复保存的排列及其辅助数组。 */
inline void restore(const Plan &plan) {
    current = plan;
    refresh(1, n);
}

/** 保存不同搜索轨迹中的有向连接，用于后续重组。 */
void remember(const Plan &plan) {
    if (plan.cost == INF) return;
    int h = historyCursor;
    historyCursor = (historyCursor + 1) % HISTORY;
    historyCount = min(HISTORY, historyCount + 1);

    for (int i = 1; i <= n; ++i) {
        int u = plan.a[i];
        history[h][0][u] = plan.a[i + 1];
        history[h][1][u] = plan.a[i - 1];
    }
}

/** 双向构造拓扑序，优先保障最早紧截止区间的槽位。 */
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

        double x = price[u] * sumO, y = output[u] * sumP;
        raw[u] = (x - y) / max(1.0, x + y);
        if (backward) raw[u] = -raw[u];
        priority[u] = raw[u];
    }

    if (mode >= 2) {
        double blend = mode == 2 ? 0.58 : 0.15 + 0.70 * uniform();

        for (int t = n - 1; t >= 0; --t) {
            int u = topo[backward ? n - 1 - t : t];
            const auto &next = backward ? pred[u] : succ[u];
            double unlocked = raw[u];

            for (int v : next)
                unlocked = max(unlocked, priority[v]);

            priority[u] += blend * (unlocked - raw[u]);
        }
    }

    double adjacency = mode < 3 ? 0 : 0.045 + 0.85 * uniform();
    double noise = mode < 3 ? 0 : 0.20 * uniform();
    double opportunity = mode < 3 ? 0 : 0.62 * uniform();
    int last = 0;

    for (int t = 1; t <= n; ++t) {
        int jobs = 0, limit = n;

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
                if (last)
                    w -= opportunity * (backward ? rowMax[u] : colMax[u]);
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

// 将连续三块 A B C 改为 C B A，块内部方向保持不变。
// y=z 表示两块旋转，y=0 表示整个区间翻转。
struct Move {
    int x, y, z, w;
};

struct Delta {
    i64 cost = 0;
    int gain = 0, risk = 0;
};

/** 比较新旧有向边并累加精确差值。 */
inline void replaceEdge(Delta &d, int u, int v, int s, int t) {
    d.gain += arc[u][v].gain - arc[s][t].gain;
    d.risk += arc[u][v].risk - arc[s][t].risk;
}

/** 用区间向量行列式计算所有反序块对的费用差。 */
inline Delta difference(const Move &m) {
    int x = m.x, y = m.y, z = m.z, w = m.w;
    Delta d;

    if (!y) {
        replaceEdge(d, a[x], a[w], a[x], a[x + 1]);
        replaceEdge(d, a[x + 1], a[w + 1], a[w], a[w + 1]);

        for (int k = x + 1; k <= w; ++k) {
            i64 change = prefixO[w] - prefixO[k]
                       - prefixO[k - 1] + prefixO[x];
            d.cost += change * price[a[k]];
            if (k < w)
                replaceEdge(d, a[k + 1], a[k], a[k], a[k + 1]);
        }
        return d;
    }

    d.cost = i64(prefixP[z] - prefixP[x]) * (prefixO[w] - prefixO[y])
           - i64(prefixO[z] - prefixO[x]) * (prefixP[w] - prefixP[y]);

    replaceEdge(d, a[x], a[z + 1], a[x], a[x + 1]);
    replaceEdge(d, a[y], a[w + 1], a[w], a[w + 1]);

    if (y == z) {
        replaceEdge(d, a[w], a[x + 1], a[y], a[y + 1]);
    } else {
        replaceEdge(d, a[w], a[y + 1], a[y], a[y + 1]);
        replaceEdge(d, a[z], a[x + 1], a[z], a[z + 1]);
    }
    return d;
}

/** 只检查跨块反序依赖，允许同一块内部存在先后约束。 */
inline bool legal(const Move &m) {
    if (!windows && !edgeCount) return true;

    int x = m.x, y = m.y, z = m.z, w = m.w;

    if (!y) {
        for (int k = x + 1; k <= w; ++k) {
            int u = a[k], target = x + w + 1 - k;
            if (target < low[u] || target > high[u]) return false;
            for (int v : pred[u])
                if (pos[v] > x) return false;
        }
        return true;
    }

    int right = w - y, left = z - x;

    if (high[a[x + 1]] < x + 1 + right ||
        low[a[w]] > w - left ||
        high[a[y]] < w || low[a[z + 1]] > x + 1)
        return false;

    bool checkOut = edgeCount && (y != z || y - x <= w - z);
    bool checkIn = edgeCount && (y != z || y - x > w - z);

    if (windows || checkOut) {
        for (int k = x + 1; k <= y; ++k) {
            int u = a[k];
            if (high[u] < k + right) return false;

            if (checkOut)
                for (int v : succ[u])
                    if (pos[v] > y && pos[v] <= w) return false;
        }
    }

    if (windows || checkIn) {
        for (int k = z + 1; k <= w; ++k) {
            int u = a[k];
            if (low[u] > k - left) return false;

            if (checkIn)
                for (int v : pred[u])
                    if (pos[v] > x && pos[v] <= z) return false;
        }
    }

    if (windows && y < z) {
        int shift = w - z - (y - x);

        if (shift > 0) {
            for (int k = y + 1; k <= z; ++k)
                if (high[a[k]] < k + shift) return false;
        } else if (shift < 0) {
            for (int k = y + 1; k <= z; ++k)
                if (low[a[k]] > k + shift) return false;
        }
    }
    return true;
}

/** 执行块重排并仅刷新发生变化的连续区间。 */
inline void commit(const Move &m, const Delta &d) {
    int x = m.x, y = m.y, z = m.z, w = m.w;
    int buffer[N];

    if (!y) {
        reverse(a + x + 1, a + w + 1);
    } else if (y - x == w - z) {
        swap_ranges(a + x + 1, a + y + 1, a + z + 1);
    } else if (y == z) {
        int first = y - x, second = w - y;

        if (first <= second) {
            memcpy(buffer, a + x + 1, first * sizeof(int));
            memmove(a + x + 1, a + y + 1, second * sizeof(int));
            memcpy(a + x + second + 1, buffer, first * sizeof(int));
        } else {
            memcpy(buffer, a + y + 1, second * sizeof(int));
            memmove(a + x + second + 1, a + x + 1, first * sizeof(int));
            memcpy(a + x + 1, buffer, second * sizeof(int));
        }
    } else {
        int count = 0;
        for (int k = z + 1; k <= w; ++k) buffer[count++] = a[k];
        for (int k = y + 1; k <= z; ++k) buffer[count++] = a[k];
        for (int k = x + 1; k <= y; ++k) buffer[count++] = a[k];

        memcpy(a + x + 1, buffer, count * sizeof(int));
    }

    refresh(x + 1, w);
    current.cost += d.cost;
    current.gain += d.gain;
    current.risk += d.risk;
    record();
}

/** 用对称对数展开加速小幅收益变化的计算。 */
inline double logChange(int delta) {
    if (!delta) return 0;

    double old = quality + current.gain;
    double next = old + delta;

    if (old > 0 && next > 0 && abs(delta) * 8.0 < old) {
        double x = delta / (old + next), y = x * x;
        return 2 * x * (1 + y * (1.0 / 3 + y * (0.2 + y / 7)));
    }
    return log(max(1e-15, next) / max(1e-15, old));
}

/** 计算官方目标变化并加入可调整的超预算罚项。 */
inline double energy(const Delta &d, double penalty) {
    i64 oldExcess = max(0LL, current.cost - budget);
    i64 newExcess = max(0LL, current.cost + d.cost - budget);

    return scale * (logChange(d.gain) - 0.000002 * d.risk
         - invBudget * (double(d.cost) + penalty * (newExcess - oldExcess)));
}

/** 混合单任务、短块和长块的移动长度。 */
inline int blockLength() {
    int r = rnd(100);
    if (r < 53) return 1;
    if (r < 74) return 2;
    if (r < 89) return 3 + rnd(3);
    if (r < 97) return 6 + rnd(7);
    return 13 + rnd(max(1, n / 6));
}

/** 从静态候选表和不同搜索轨迹中抽取优质连接。 */
inline int neighbor(int u, int dir, int exclude = -1) {
    if (!u) return 0;

    if (historyCount && rnd(6) == 0) {
        int v = history[rnd(historyCount)][dir][u];
        if (v && v != exclude) return v;
    }

    const auto &list = candidate[dir][u];
    int count = list.count;
    if (!count) return 0;

    int k = rnd(count);
    if (rnd(5)) k = rnd(k + 1);
    if (rnd(2)) k = min(k, rnd(min(8, count)));

    if (list.id[k] == exclude) {
        if (count == 1) return 0;
        k = (k + 1 + rnd(count - 1)) % count;
    }

    return list.id[k];
}

/** 从目标有向边推导三切点旋转或四切点交换。 */
inline bool guidedMove(Move &m, int begin, int end) {
    int dir = rnd(2);
    int u = a[begin + 1 + rnd(end - begin)];

    if (!begin && end == n && rnd(3))
        u = movable[rnd(int(movable.size()))];

    int v = neighbor(u, dir, a[pos[u] + (dir ? -1 : 1)]);
    if (!v) return false;

    int p = dir ? pos[v] : pos[u];
    int q = (dir ? pos[u] : pos[v]) - 1;
    if (p == q) return false;

    int l = min(p, q), r = max(p, q);
    if (l < begin || r > end) return false;

    int type = rnd(100);

    if (symmetric && p < q && type < 17) {
        if (q < end && (p == begin || rnd(2)))
            m = {p, 0, 0, q + 1};
        else if (p > begin)
            m = {p - 1, 0, 0, q};
        else
            return false;
        return true;
    }

    if (type < 31 && r - l >= 2) {
        bool left = rnd(2);
        if (l == begin) left = false;
        if (r == end) left = true;

        int available = min(r - l - 1, left ? l - begin : end - r);
        if (available > 0) {
            int len = min(available, blockLength());

            if (left) m = {l - len, l, r - len, r};
            else m = {l, l + len, r, r + len};

            if (rnd(5) == 0) {
                int z = l + 1 + rnd(r - l - 1);
                int x = neighbor(a[z], 0, a[z + 1]);

                if (x) {
                    int t = pos[x] - 1;
                    if (begin <= t && t < l) m = {t, l, z, r};
                    if (r < t && t <= end) m = {l, z, r, t};
                }
            }
            return true;
        }
    }

    int z = -1;

    if (type >= 31 && type < 68) {
        double highest = NEG;
        int trials = 2 + rnd(4);

        for (int attempt = 0; attempt < trials; ++attempt) {
            int t;

            if (rnd(2)) {
                int x = neighbor(a[q], 0, a[q + 1]);
                if (!x) continue;
                t = pos[x] - 1;
            } else {
                int x = neighbor(a[p + 1], 1, a[p]);
                if (!x) continue;
                t = pos[x];
            }

            if (t < begin || t > end) continue;
            if (p < q ? !(t < p || t > q) : !(q < t && t < p))
                continue;

            double value = weight[a[q]][a[t + 1]]
                         + weight[a[t]][a[p + 1]]
                         - weight[a[t]][a[t + 1]];

            if (value > highest) {
                highest = value;
                z = t;
            }
        }
    }

    if (z < 0) {
        int len = blockLength();

        if (p < q) {
            bool left = rnd(2);
            if (l == begin) left = false;
            if (r == end) left = true;

            int available = left ? l - begin : end - r;
            if (available <= 0) return false;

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

/** 在当前允许移动范围内混合近邻操作和远距离迁移。 */
inline bool randomMove(Move &m, int begin, int end) {
    int u = !begin && end == n
          ? movable[rnd(int(movable.size()))]
          : a[begin + 1 + rnd(end - begin)];

    int p = pos[u];
    int l = max(begin + 1, low[u]), r = min(end, high[u]);

    for (int v : pred[u]) l = max(l, pos[v] + 1);
    for (int v : succ[u]) r = min(r, pos[v] - 1);
    if (l >= r) return false;

    int mode = rnd(100);
    if (mode < 49) {
        int radius = mode < 12 ? 1 + rnd(3)
                   : mode < 31 ? 3 + rnd(10) : 10 + rnd(37);
        l = max(l, p - radius);
        r = min(r, p + radius);
    }

    int q = l + rnd(r - l);
    if (q >= p) ++q;

    int i = min(p, q), j = max(p, q);
    int type = rnd(100);

    if (type < (symmetric ? 19 : 4)) {
        if (!symmetric && j - i > 8) j = i + 1 + rnd(8);
        m = {i - 1, 0, 0, j};
        return true;
    }

    if (type >= 94 && j - i > 2) {
        int cut = i + rnd(j - i);
        m = {i - 1, cut, cut, j};
        return true;
    }

    int len = blockLength();

    if (type < 48) {
        int first = min({len, j - i, end - j + 1});
        int second = first;

        if (type >= 40)
            second = min(blockLength(), end - j + 1);

        m = {i - 1, i + first - 1, j - 1, j + second - 1};
    } else {
        len = min(len, end - j + 1);

        if (p == i)
            m = {i - 1, i + len - 1, i + len - 1, j + len - 1};
        else
            m = {i - 1, j - 1, j - 1, j + len - 1};
    }
    return true;
}

/** 依据端点机会损失选择值得重新优化的薄弱位置。 */
inline int weakPosition(bool costOnly = false) {
    int chosen = 1 + rnd(n);
    double worst = NEG;
    int trials = 3 + rnd(8);

    for (int t = 0; t < trials; ++t) {
        int p = 1 + rnd(n), u = a[p], v = a[p + 1];
        double value;

        if (costOnly) {
            value = (double(output[u]) * price[v]
                   - double(output[v]) * price[u]) / costUnit;
        } else {
            value = 0.28 * deviation * uniform();

            if (p > 1)
                value += colMax[u] - weight[a[p - 1]][u];
            if (p < n)
                value += rowMax[u] - weight[u][v];

            if (low[u] == high[u]) value -= 1.8 * deviation;
        }

        if (value > worst) {
            worst = value;
            chosen = p;
        }
    }
    return chosen;
}

/**
 * 通过实际劣化接受率校温。
 * 局部轮次只扰动选定区间，使其他区域已经取得的改进保持稳定。
 */
void anneal(double endTime, bool costOnly, int heat,
            int begin, int end) {
    double start = elapsed(), duration = endTime - start;
    if (duration <= 0 || end - begin < 2 || movable.empty()) return;

    bool local = begin || end != n;
    int length = end - begin;

    double temperature = costOnly ? 2.6 : 0.55 * deviation;
    if (!costOnly && heat && temperatureHint > 0) {
        double factor = heat == 1 ? 1.36 : heat == 2 ? 0.97 : 0.68;
        temperature = temperatureHint * factor;
    }

    if (local && temperatureHint > 0)
        temperature = temperatureHint * (0.85 + 0.85 * uniform());

    double startTarget = costOnly ? 0.095 :
        local ? 0.018 + 0.023 * uniform() :
        heat == 0 ? 0.052 : heat == 1 ? 0.013 :
        heat == 2 ? 0.005 : 0.0022;

    double endTarget = costOnly ? 0.0015 :
        min(0.0034, 0.00035 + 0.29 / length);

    startTarget = max(startTarget, endTarget);

    double penalty = max(0.045, penaltyHint);
    double freezeTemperature = temperature;
    double learned = 0, lastTune = 0;
    int learnCount = 0, downhill = 0, accepted = 0;
    int observed = 0, excess = 0;
    bool frozen = false, finalStage = false;

    int batch = local ? 512 : 1280;
    int tuningCount = local ? 850 : 2300;

    for (;;) {
        double now = elapsed();
        if (now >= endTime) break;
        double progress = (now - start) / duration;

        if (progress >= 0.76 && !frozen) {
            frozen = true;
            freezeTemperature = temperature;
        }

        if (frozen) {
            temperature = freezeTemperature * exp(-14.0 * (progress - 0.76));
            if (progress > 0.972) temperature = 0;
        }

        if (!finalStage && progress >= 0.89) {
            finalStage = true;
            if (costOnly) {
                restore(cheapest);
            } else {
                if (!local && current.cost <= budget) remember(current);
                if (best.cost != INF) restore(best);
            }
        }

        int guidedRate = costOnly ? 0 : int(40 + 31 * progress);
        if (length < 26) guidedRate /= 2;
        else if (local) guidedRate = guidedRate * 4 / 5;

        for (int iteration = 0; iteration < batch; ++iteration) {
            if (!(iteration & 15)) {
                ++observed;
                excess += current.cost > budget;
            }

            Move m;
            bool made = guidedRate && rnd(100) < guidedRate
                     && guidedMove(m, begin, end);

            if (!made && !randomMove(m, begin, end)) continue;
            if (!legal(m)) continue;

            Delta d = difference(m);
            if (finalStage && !costOnly && current.cost + d.cost > budget)
                continue;

            double change = costOnly ? -double(d.cost) / costUnit
                                     : energy(d, penalty);

            if (change < -1e-11) {
                ++downhill;
                if (temperature <= 0 ||
                    -change > temperature * exponential[random32() & 32767])
                    continue;
                ++accepted;
            } else if (change < 1e-11 && rnd(3) == 0) {
                continue;
            }

            commit(m, d);
            if (costOnly && current.cost <= budget) return;
        }

        if (!frozen && (downhill >= tuningCount ||
            (progress - lastTune >= 0.020 && downhill >= 80))) {

            double f = min(1.0, progress / 0.76);
            double target = startTarget * pow(endTarget / startTarget, f);
            double actual = (accepted + 0.19) / (downhill + 1.0);
            double adjust = clamp(0.21 * log(target / actual), -0.24, 0.24);

            temperature = clamp(temperature * exp(adjust), 1e-9, 1e8);

            if (!costOnly && progress > 0.43 && progress < 0.70) {
                learned += log(temperature);
                ++learnCount;
            }

            downhill = accepted = 0;
            lastTune = progress;
        }

        if (!costOnly && !finalStage && observed >= (local ? 128 : 384)) {
            double rate = double(excess) / observed;

            if (rate > 0.25)
                penalty = min(1e8, penalty * 1.24 + 0.09);
            else if (rate < 0.025)
                penalty = max(0.01, penalty * 0.89);

            if (progress > 0.80 && current.cost > budget)
                penalty = min(1e8, penalty * 1.45 + 0.25);

            observed = excess = 0;
        }
    }

    if (!costOnly && !local && learnCount) {
        double learnedTemperature = exp(learned / learnCount);

        if (!heat || temperatureHint <= 0)
            temperatureHint = learnedTemperature;
        else
            temperatureHint = 0.74 * temperatureHint
                            + 0.26 * learnedTemperature;
    }

    if (!costOnly) {
        double value = clamp(penalty, 0.04, 10000.0);
        penaltyHint = local ? 0.75 * penaltyHint + 0.25 * value : value;
    }
}

// 小规模子集动态规划占用约 42 MiB。
double smallDP[1 << SMALL][SMALL];
unsigned char smallParent[1 << SMALL][SMALL];
int smallOutput[1 << SMALL];

/** 对给定线性化目标枚举完整任务集合和末任务。 */
bool exactPass(bool costOnly, double multiplier, double endTime) {
    int masks = 1 << n;
    u32 required[SMALL]{};
    double reward[SMALL][SMALL];

    double factor = max(0.001, 0.001 * (quality + current.gain));
    double costFactor = costOnly ? 1.0 : factor * invBudget * multiplier;

    for (int i = 0; i < n; ++i) {
        for (int v : pred[i + 1])
            required[i] |= 1u << (v - 1);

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
        int position = popcount(u32(mask));

        smallOutput[mask] = smallOutput[mask & (mask - 1)] + output[bit + 1];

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

            value = maximum - costFactor *
                    double(i64(smallOutput[previous]) * price[u]);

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

/** 迭代更新对数切线，并用费用乘子搜索预算边界。 */
bool solveSmall(double endTime) {
    if (n > SMALL) return false;

    if (best.cost == INF) {
        restore(cheapest);
        if (!exactPass(true, 1, endTime)) return false;
    }
    if (best.cost == INF) return false;

    double lower = 1, upper = 0, multiplier = 1;

    for (int t = 0; t < 16 && elapsed() < endTime; ++t) {
        restore(best);
        int oldGain = current.gain;

        if (!exactPass(false, multiplier, endTime)) return false;

        if (current.cost <= budget) {
            // 切线最优解的收益等于切点时，原目标也达到全局上界。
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

// 交换链并行保留少量不同的待修复连接。
// 完成连接后锁定其出端，防止下一步直接撤销操作。
struct ChainSearch {
    static constexpr int BRANCH = 3;

    struct Node {
        Plan plan;
        bitset<N> locked;
        int root;
    };

    struct Choice {
        Move move;
        Delta delta;
        double rank;
        int parent, source, target;
    };

    Node layer[2][BRANCH];
    Choice choice[BRANCH];

    int width, count, parent;
    int mark[N]{}, stamp = 0, points[N], pointCount;

    double referenceOut[N], referenceIn[N];
    double average, alpha, noise, penalty, floorValue;
    double baseValue, parentValue;
    const bitset<N> *locked;

    /** 估计一个新连接通过后续交换能够修复的损失。 */
    inline double deficit(int u, int v) const {
        double w = u && v ? weight[u][v] : average;
        return max(0.0, referenceOut[u] + referenceIn[v] - w);
    }

    /** 保留高分且待修复端点不同的分支。 */
    inline void insertChoice(const Choice &item) {
        int at = count;

        for (int i = 0; i < count; ++i) {
            if (choice[i].source == item.source &&
                choice[i].target == item.target) {
                if (choice[i].rank >= item.rank) return;
                at = i;
                break;
            }
        }

        if (at == count) {
            if (count < width) ++count;
            else at = width - 1;
        }

        while (at > 0 && item.rank > choice[at - 1].rank) {
            choice[at] = choice[at - 1];
            --at;
        }

        choice[at] = item;
    }

    /** 比较真实目标和剩余修复潜力，优先闭合完整改进。 */
    inline void consider(const Move &m) {
        int x = m.x, y = m.y, z = m.z, w = m.w;
        int u0 = a[x], u1 = a[y], u2 = a[z], u3 = a[w];

        if ((*locked)[u0] || (*locked)[u1] ||
            (*locked)[u2] || (*locked)[u3])
            return;

        if (high[a[y]] < w || low[a[z + 1]] > x + 1 ||
            high[a[x + 1]] < x + 1 + w - y ||
            low[a[w]] > w - z + x)
            return;

        Delta d = difference(m);
        i64 cost = current.cost + d.cost;

        double actual = parentValue + scale *
            (logChange(d.gain) - 0.000002 * d.risk - invBudget * d.cost);

        double value = actual - penalty * scale * invBudget
                              * double(max(0LL, cost - budget));

        if (value < floorValue) return;

        int source = u0, target = a[z + 1];
        double gap = deficit(source, target);

        auto examine = [&](int u, int v) {
            double g = deficit(u, v);
            if (g > gap) {
                gap = g;
                source = u;
                target = v;
            }
        };

        examine(u1, a[w + 1]);
        if (y != z) examine(u2, a[x + 1]);
        examine(u3, a[(y == z ? x : y) + 1]);

        double rank = value + alpha * gap;

        if (cost <= budget && actual > 1e-9)
            rank = 1e9 + actual;

        double limit = count == width ? choice[width - 1].rank : NEG;
        if (rank + noise <= limit) return;

        if (rank < 1e8) rank += noise * uniform();
        if (rank <= limit || !legal(m)) return;

        insertChoice({m, d, rank, parent, source, target});
    }

    /** 将有效且未锁定的切点加入本轮候选集合。 */
    inline void addPoint(int p, int root) {
        if (p < 0 || p > n || p == root || mark[p] == stamp)
            return;
        if ((*locked)[a[p]]) return;

        mark[p] = stamp;
        points[pointCount++] = p;
    }

    /** 合并近邻切点、候选边、历史连接和随机远端切点。 */
    void buildPoints(int root) {
        ++stamp;
        pointCount = 0;

        int radius = 4 + rnd(8);
        for (int d = 1; d <= radius; ++d) {
            addPoint(root - d, root);
            addPoint(root + d, root);
        }

        int u = a[root], v = a[root + 1];
        int limit = 7 + rnd(9);

        const auto &out = candidate[0][u];
        const auto &in = candidate[1][v];

        for (int i = 0; i < min(limit, out.count); ++i)
            addPoint(pos[out.id[i]] - 1, root);

        for (int i = 0; i < min(limit, in.count); ++i)
            addPoint(pos[in.id[i]], root);

        for (int h = 0; h < historyCount; ++h) {
            int b = history[h][0][u];
            int c = history[h][1][v];
            if (b) addPoint(pos[b] - 1, root);
            if (c) addPoint(pos[c], root);
        }

        int extra = 5 + rnd(8);
        for (int i = 0; i < extra; ++i)
            addPoint(rnd(2) ? rnd(n + 1) : root + rnd(81) - 40, root);

        if (rnd(3) == 0) {
            addPoint(0, root);
            addPoint(n, root);
        }
    }

    /** 枚举经过指定断边的旋转、短块交换和双候选连接。 */
    void expand(int root) {
        buildPoints(root);

        for (int i = 0; i < pointCount; ++i) {
            int p = points[i];
            int l = min(root, p), r = max(root, p);

            for (int j = 0; j < i; ++j) {
                int q = points[j];

                if (q < l) consider({q, l, l, r});
                else if (q > r) consider({l, r, r, q});
                else consider({l, q, q, r});
            }

            int maxLength = min(4, r - l - 1);

            for (int len = 1; len <= maxLength; ++len) {
                if (l >= len)
                    consider({l - len, l, r - len, r});
                if (r + len <= n)
                    consider({l, l + len, r, r + len});
            }

            if (r - l > 4) {
                if (l > 0) consider({l - 1, l, l, r});
                if (r < n) consider({l, r, r, r + 1});

                consider({l, l + 1, l + 1, r});
                consider({l, r - 1, r - 1, r});

                // 第二个连接从远端的候选表补充。
                const auto &list = candidate[0][a[p]];

                for (int j = 0; j < min(5, list.count); ++j) {
                    int q = pos[list.id[j]] - 1;
                    if (q < l) consider({q, l, l, r});
                    else if (q > r) consider({l, r, r, q});
                    else if (q > l && q < r)
                        consider({l, q, q, r});
                }
            }
        }
    }

    /** 从弱连接或高费用反序附近选择初始断边。 */
    int chooseRoot() const {
        int root = rnd(n + 1);
        double worst = NEG;
        int trials = 1 + rnd(10);

        for (int t = 0; t < trials; ++t) {
            int p = rnd(n + 1);
            int u = a[p], v = a[p + 1];
            double value = 0.18 * deviation * uniform();

            if (u && v) {
                value += 0.5 * (rowMax[u] + colMax[v]) - weight[u][v];

                double cross = double(output[u]) * price[v]
                             - double(output[v]) * price[u];

                value += clamp(scale * invBudget * cross,
                               -0.4 * deviation, 0.4 * deviation);
            }

            if (value > worst) {
                worst = value;
                root = p;
            }
        }

        return root;
    }

    /** 执行有限宽度变深度交换链，找到完整改进后立即返回。 */
    void run(double endTime) {
        restore(best);
        baseValue = best.value;
        average = 0;

        for (int p = 1; p < n; ++p)
            average += weight[a[p]][a[p + 1]];

        average /= max(1, n - 1);

        for (int p = 0; p <= n; ++p) {
            int u = a[p], v = a[p + 1];
            double w = u && v ? weight[u][v] : average;

            referenceOut[u] = 0.5 * (0.77 * w + 0.23 * average);
            referenceIn[v] = referenceOut[u];
        }

        alpha = 0.65 + 0.34 * uniform();
        noise = deviation * (0.006 + 0.079 * uniform());
        penalty = clamp(penaltyHint * (0.55 + uniform()), 0.4, 10000.0);
        floorValue = -deviation * (0.9 + 1.9 * uniform());

        width = rnd(100) < 42 ? 1 : 2 + rnd(2);
        int depth = 4 + rnd(11);

        layer[0][0].plan = best;
        layer[0][0].locked.reset();
        layer[0][0].root = chooseRoot();

        int live = 1;

        for (int step = 0; step < depth; ++step) {
            int side = step & 1;
            count = 0;

            for (parent = 0; parent < live; ++parent) {
                if (elapsed() >= endTime) return;

                Node &node = layer[side][parent];

                restore(node.plan);
                locked = &node.locked;
                parentValue = scale * (current.value - baseValue);

                expand(node.root);
                if (count && choice[0].rank > 1e8) break;
            }

            if (!count) return;
            live = count;

            for (int i = 0; i < live; ++i) {
                const Choice &item = choice[i];
                const Node &source = layer[side][item.parent];
                Node &dest = layer[side ^ 1][i];

                restore(source.plan);
                dest.locked = source.locked;

                int cuts[4] = {item.move.x, item.move.y,
                               item.move.z, item.move.w};

                for (int p : cuts)
                    if (a[p] != item.source)
                        dest.locked.set(a[p]);

                commit(item.move, item.delta);
                if (best.value > baseValue + 1e-13) return;

                dest.plan = current;
                dest.root = item.source ? pos[item.source] : 0;
            }
        }
    }
};

ChainSearch chain;

/** 反复从当前最好解探索具有不同根节点的交换链。 */
void improveChains(double endTime) {
    while (elapsed() + 0.08 < endTime)
        chain.run(endTime);
}

// 大邻域束搜索。每个块内部方向固定，块之间允许任意可行重排。
struct Piece {
    int l, r, length, first, last;
    int sumO, sumP, earliest, latest;
    u64 required;
};

struct State {
    u64 used;
    i64 cost;
    double value, key;
    int last, parent, length;
};

Piece pieces[MAXK + 1];
State layers[MAXK + 1][WIDTH], buckets[WIDTH * 4];
int active[WIDTH * 4];
double connection[MAXK + 1][MAXK + 1];
u64 expired[N];

/** 混合已用集合和末块编号，进行束内近似去重。 */
inline int stateHash(u64 mask, int last, int bucketMask) {
    u64 x = mask ^ (0x9e3779b97f4a7c15ULL * (last + 1));
    x ^= x >> 30;
    x *= 0xbf58476d1ce4e5b9ULL;
    x ^= x >> 27;
    return int(x & u64(bucketMask));
}

/** 将切点转换为块窗口、块依赖和相对连接收益。 */
void preparePieces(const int *cuts, int k, bool backward, bool costOnly) {
    int owner[N];
    fill(owner, owner + N, -1);

    int left = cuts[0], right = cuts[k];
    int length = right - left;

    for (int i = 0; i < k; ++i) {
        int j = backward ? k - 1 - i : i;
        Piece &b = pieces[i];

        b.l = cuts[j] + 1;
        b.r = cuts[j + 1];
        b.length = b.r - b.l + 1;
        b.first = backward ? a[b.r] : a[b.l];
        b.last = backward ? a[b.l] : a[b.r];
        b.sumO = prefixO[b.r] - prefixO[b.l - 1];
        b.sumP = prefixP[b.r] - prefixP[b.l - 1];

        b.required = 0;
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
        Piece &b = pieces[i];

        for (int p = b.l; p <= b.r; ++p) {
            int u = a[p];
            const auto &need = backward ? succ[u] : pred[u];

            for (int v : need) {
                int j = owner[v];
                if (j >= 0 && j != i) b.required |= 1ULL << j;
            }
        }
    }

    // 利用块间依赖传播最迟开始时间，提前淘汰无解分支。
    for (int i = k - 1; i >= 0; --i) {
        Piece &b = pieces[i];

        for (u64 mask = b.required; mask; mask &= mask - 1) {
            int j = countr_zero(mask);
            pieces[j].latest = min(pieces[j].latest,
                                    b.latest - pieces[j].length);
        }
    }

    for (int i = 0; i < k; ++i)
        expired[pieces[i].latest + 1] |= 1ULL << i;

    for (int p = 1; p <= length; ++p)
        expired[p] |= expired[p - 1];

    pieces[k].last = backward ? a[right + 1] : a[left];
    pieces[k].first = backward ? a[left] : a[right + 1];

    double factor = max(0.001, 0.001 * (quality + current.gain));
    double raw[MAXK + 1][MAXK + 1];

    for (int i = 0; i <= k; ++i) {
        for (int j = 0; j <= k; ++j) {
            int u = pieces[i].last, v = pieces[j].first;
            Edge e = backward ? arc[v][u] : arc[u][v];

            raw[i][j] = costOnly ? 0 :
                0.001 * e.gain - 0.000002 * factor * e.risk;
        }
    }

    // 分摊原路径边权，使保留原连接的增量为零。
    double alpha = 0.22 + 0.56 * uniform();

    for (int i = 0; i <= k; ++i) {
        int next = i == k ? 0 : i + 1;

        for (int j = 0; j <= k; ++j) {
            int previous = j == 0 ? k : j - 1;

            connection[i][j] = raw[i][j]
                - alpha * raw[i][next]
                - (1 - alpha) * raw[previous][j];
        }
    }
}

/**
 * 按块扩展路径，并精确累计跨越未使用块产生的费用差。
 * 当已用集合重新形成原排列前缀时，立即尝试接回原后缀。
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
    if (!costOnly && current.cost > 0.95 * double(budget) && rnd(3))
        extra = min(150.0, penaltyHint * (0.12 + uniform()));

    double fragment = costOnly ? 0 :
        deviation * (0.025 + 0.34 * uniform());

    double overPenalty = costOnly ? 0 :
        unit * min(1000.0, 0.5 + 0.65 * penaltyHint);

    layers[0][0] = {0, 0, 0, 0, k, -1, 0};

    int count = 1, winnerDepth = 0, winnerLast = 0, winnerParent = 0;
    double bestCompletion = 1e-11;

    for (int depth = 0; depth < k; ++depth) {
        if (!(depth & 1) && elapsed() >= endTime) return false;

        int live = 0;
        bool finalLayer = depth + 1 == k;
        u64 prefix = (1ULL << (depth + 1)) - 1;

        for (int i = 0; i < bucketCount; ++i)
            buckets[i].key = NEG;

        for (int s = 0; s < count; ++s) {
            const State &base = layers[depth][s];
            u64 remaining = full ^ base.used;

            i64 priorO = 0, priorP = 0;

            for (u64 rest = remaining; rest; rest &= rest - 1) {
                int i = countr_zero(rest);
                u64 bit = 1ULL << i;
                const Piece &b = pieces[i];

                i64 change = direction *
                    (i64(b.sumO) * priorP - i64(b.sumP) * priorO);

                priorO += b.sumO;
                priorP += b.sumP;

                if (base.length < b.earliest || base.length > b.latest ||
                    (b.required & remaining))
                    continue;

                int length = base.length + b.length;
                u64 restMask = remaining ^ bit;

                if (expired[length] & restMask) continue;

                i64 cost = base.cost + change;

                double value = base.value + connection[base.last][i]
                             - unit * double(change);

                u64 used = base.used | bit;

                if (used == prefix && (costOnly || current.cost + cost <= budget)) {
                    double completed = value + connection[i][depth + 1];

                    if (completed > bestCompletion) {
                        bestCompletion = completed;
                        winnerDepth = depth + 1;
                        winnerLast = i;
                        winnerParent = s;
                    }
                }

                if (finalLayer) continue;

                // 尚未接回原前驱的块越多，后续连接通常越困难。
                u64 dangling = ((used << 1) | 1ULL)
                             & restMask & ~(bit << 1);

                double key = value - fragment * popcount(dangling)
                           - unit * extra * double(cost);

                if (!costOnly && current.cost + cost > budget)
                    key -= overPenalty * double(current.cost + cost - budget);

                int h = stateHash(used, costOnly ? 0 : i, bucketCount - 1);
                State &slot = buckets[h];

                if (key > slot.key) {
                    if (slot.key == NEG) active[live++] = h;
                    slot = {used, cost, value, key, i, s, length};
                }
            }
        }

        if (finalLayer || !live) break;

        if (live > width) {
            nth_element(active, active + width, active + live,
                [](int x, int y) {
                    return buckets[x].key > buckets[y].key;
                });
            live = width;
        }

        count = live;
        for (int i = 0; i < count; ++i)
            layers[depth + 1][i] = buckets[active[i]];
    }

    if (!winnerDepth) return false;

    int sequence[MAXK];
    iota(sequence, sequence + k, 0);

    sequence[winnerDepth - 1] = winnerLast;
    int parent = winnerParent;

    for (int d = winnerDepth - 1; d >= 1; --d) {
        const State &s = layers[d][parent];
        sequence[d - 1] = s.last;
        parent = s.parent;
    }

    int buffer[N], length = 0;

    for (int j = 0; j < k; ++j) {
        int i = sequence[backward ? k - 1 - j : j];

        for (int p = pieces[i].l; p <= pieces[i].r; ++p)
            buffer[length++] = a[p];
    }

    memcpy(a + cuts[0] + 1, buffer, length * sizeof(int));
    evaluate();
    return true;
}

/**
 * 选择连续单任务、弱连接切点或历史解存在分歧的连接。
 * 历史解共同保留的路径片段更倾向于作为整体参与重排。
 */
int chooseCuts(int *cuts, bool costOnly) {
    int k = min(n, 13 + rnd(41));
    int mode = rnd(100);
    int length = k;

    if (mode >= 43 && mode < 78)
        length = min(n, k + 1 + rnd(2 * k));
    else if (mode >= 78)
        length = min(n, k + rnd(n - k + 1));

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

    int other = historyCount && mode >= 75 && !costOnly
              ? rnd(historyCount) : -1;

    for (int t = 1; t < k; ++t) {
        int chosen = rnd(count);

        if (!costOnly && rnd(5)) {
            int trials = mode >= 78 ? 6 : 3;
            double worst = 1e100;

            for (int j = 0; j < trials; ++j) {
                int h = rnd(count), p = available[h];
                int u = a[p], v = a[p + 1];

                double w = weight[u][v]
                         - 0.34 * (rowMax[u] + colMax[v])
                         + 0.36 * deviation * uniform();

                if (other >= 0 && history[other][0][u] != v)
                    w -= 0.85 * deviation;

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

/** 交替执行正反向束搜索，并随机化束宽和块数量。 */
void improveBeam(double endTime, bool costOnly) {
    int cuts[MAXK + 1];
    int iteration = 0;

    while (elapsed() + 0.14 < endTime) {
        if (costOnly) restore(cheapest);
        else if (best.cost != INF) restore(best);
        else return;

        int k = chooseCuts(cuts, costOnly);
        if (k < 2) return;

        int choice = rnd(100);
        int width = choice < 23 ? 32 : choice < 72 ? 64 : 128;
        if (k <= 24 && choice >= 89) width = 256;

        beamPass(cuts, k, width, iteration & 1, costOnly, endTime);

        if (costOnly && best.cost != INF) return;
        ++iteration;
    }
}

/** 在薄弱区域执行独立短退火，降低远处随机扰动的影响。 */
void localAnnealing(double endTime) {
    while (elapsed() + 0.6 < endTime) {
        restore(best);

        int mode = rnd(100);
        int length = mode < 32 ? 18 + rnd(27)
                   : mode < 77 ? 38 + rnd(58)
                   : 85 + rnd(105);

        length = min(n, length);

        int center = rnd(4) ? weakPosition() : 1 + rnd(n);
        int left = clamp(center - 1 - rnd(length), 0, n - length);

        double duration = 3.5 + 0.105 * length;
        duration *= 0.72 + 0.65 * uniform();

        double until = min(endTime, elapsed() + duration);
        anneal(until, false, 1 + rnd(3), left, left + length);
    }
}

/** 对确定性精修操作先比较目标，再检查全部约束。 */
inline bool improving(const Move &m) {
    Delta d = difference(m);
    if (current.cost + d.cost > budget) return false;

    double change = logChange(d.gain)
                  - 0.000002 * d.risk - invBudget * double(d.cost);

    if (change <= 1e-13 || !legal(m)) return false;

    commit(m, d);
    return true;
}

/** 系统枚举短块移动和等长交换，补充随机搜索遗漏的邻域。 */
void polish(double endTime) {
    if (best.cost == INF || elapsed() >= endTime) return;
    restore(best);

    for (int pass = 0; pass < 5; ++pass) {
        bool changed = false;
        int limit = min(n / 2, pass == 0 ? 7 : 12);

        for (int len = 1; len <= limit; ++len) {
            int start = rnd(n - len);

            for (int step = 0; step < n - len; ++step) {
                if (!(step & 7) && elapsed() >= endTime) return;

                int i = (start + step) % (n - len);

                for (int j = i + len + 1; j <= n; ++j) {
                    if (high[a[i + len]] >= j &&
                        improving({i, i + len, i + len, j})) {
                        changed = true;
                        continue;
                    }

                    if (j - i != 2 * len && low[a[j - len + 1]] <= i + 1 &&
                        improving({i, j - len, j - len, j})) {
                        changed = true;
                        continue;
                    }

                    if (j - i > 2 * len && high[a[i + len]] >= j &&
                        low[a[j - len + 1]] <= i + 1 &&
                        improving({i, i + len, j - len, j}))
                        changed = true;
                }
            }
        }

        if (!changed) break;
    }
}

/** 独立复核编号、窗口、有向依赖和整数总费用。 */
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

/**
 * 先寻找预算内排列，再交替采用全局退火、局部退火、束搜索和交换链。
 * 首轮后按照实际收益重新估计风险权重，改善候选连接的排序。
 * 约束较紧时增加联合重排的时间，降低无效随机操作的比例。
 */
void solve() {
    prepareGraph();
    prepareCandidates(0.001 * quality + 82.0 * (n - 1));

    for (int iteration = 0; iteration < 24; ++iteration) {
        construct(iteration);
        if (iteration >= 5 && elapsed() >= deadline * 0.075) break;
    }

    initialBest = best;
    if (movable.empty()) return;

    if (n <= SMALL) {
        double endTime = min(deadline,
            elapsed() + 0.32 * max(0.0, deadline - elapsed()));

        if (solveSmall(endTime)) return;
    }

    // 费用修复统一维护最低费用排列，避免反复从较差起点开始。
    int repair = 0;

    while (best.cost == INF && elapsed() < deadline) {
        restore(cheapest);

        double now = elapsed();
        double endTime = min(deadline, now + min(420.0, 85.0 + 0.49 * n));

        anneal(now + 0.70 * (endTime - now), true, repair % 3, 0, n);

        if (best.cost == INF && elapsed() < endTime)
            improveBeam(endTime, true);

        ++repair;
    }

    if (best.cost == INF || elapsed() >= deadline) return;

    initialBest = best;

    double begin = elapsed();
    double remaining = deadline - begin;
    double freedom = totalWidth / max(1.0, double(n) * (n - 1));

    double difficulty = 0.65 * n + 1.35 * sqrt(max(1.0, totalWidth));
    int rounds = clamp(3 + int(2050.0 / max(1.0, difficulty)), 5, 23);

    if (remaining < 650) rounds = min(rounds, 3);
    if (remaining < 180) rounds = 1;

    double polishTime = min(96.0, remaining * 0.032);
    double searchTime = remaining - polishTime;
    double totalWeight = rounds + 1.15;
    double completedWeight = 0;

    for (int round = 0; round < rounds; ++round) {
        double now = elapsed();
        if (now >= deadline - polishTime) break;

        completedWeight += round == 0 ? 2.15 : 1.0;

        double endTime = min(deadline - polishTime,
            begin + searchTime * completedWeight / totalWeight);

        if (endTime <= now) continue;

        if (round == 1 && endTime - now > 35) {
            double factor = max(1.0, 0.001 * (quality + best.gain));

            if (abs(factor - scale) > 0.045 * scale) {
                double oldScale = scale;
                prepareCandidates(factor);
                temperatureHint *= scale / oldScale;
            }
        }

        int heat;

        if (round == 0) {
            heat = 0;
            restore(best);
        } else if (round == rounds - 1) {
            heat = 3;
            restore(best);
        } else if (round % 6 == 4) {
            heat = 0;
            if (rnd(2)) restore(initialBest);
            else restore(cheapest);
        } else {
            heat = round % 3 == 1 ? 1 : 2;
            restore(best);
        }

        double beamFraction = round == 0 ? 0.115 : 0.155;
        double chainFraction = round == 0 ? 0.105 : 0.205;
        double localFraction = round && n >= 65 ? 0.21 : 0.0;

        if (freedom < 0.18 || edgeCount > 5 * n) {
            beamFraction += 0.080;
            chainFraction -= 0.045;
        }

        if (round == rounds - 1) {
            beamFraction += 0.035;
            chainFraction += 0.085;

            if (n >= 65 && rounds > 1)
                localFraction += 0.075;
        }

        if (n < 40) {
            beamFraction += 0.055;
            chainFraction *= 0.62;
        }

        if (heat == 0 && round > 0)
            localFraction *= 0.48;

        now = elapsed();
        if (now >= endTime) continue;

        double duration = endTime - now;
        double chainStart = endTime - duration * chainFraction;
        double beamStart = chainStart - duration * beamFraction;
        double localStart = beamStart - duration * localFraction;

        anneal(localStart, false, heat, 0, n);

        if (localFraction > 0 && elapsed() < beamStart)
            localAnnealing(beamStart);

        if (elapsed() < chainStart)
            improveBeam(chainStart, false);

        if (elapsed() < endTime)
            improveChains(endTime);

        remember(best);
    }

    polish(deadline);

    if (elapsed() + 0.5 < deadline)
        improveChains(deadline);
}

/** 输出经过独立检查的最好排列，保留初始可行解作为后备。 */
int run() {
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

/** 启动单实例求解器。 */
int main() {
    return routing::run();
}