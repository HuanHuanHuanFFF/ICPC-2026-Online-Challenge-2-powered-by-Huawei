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

namespace macr {

using namespace std;
using i64 = long long;
using u32 = uint32_t;
using u64 = uint64_t;
using Clock = chrono::steady_clock;

constexpr int N = 504;
constexpr int LIST = 48;
constexpr int SMALL = 18;
constexpr int KMAX = 60;
constexpr int WIDTH = 256;
constexpr int HISTORY = 8;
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
bitset<N> ancestors[N], descendants[N];

bool windows, symmetric;
double invBudget, scale, deviation, costUnit, totalWidth;
double logTable[65536];
u64 randomState = 0x243f6a8885a308d3ULL;

/** 从程序启动开始计算毫秒数，输入时间也计入预算。 */
inline double elapsed() {
    return chrono::duration<double, milli>(Clock::now() - startup).count();
}

/** 使用 xorshift64* 产生快速伪随机数。 */
inline u32 random32() {
    randomState ^= randomState >> 12;
    randomState ^= randomState << 25;
    randomState ^= randomState >> 27;
    return u32((randomState * 2685821657736338717ULL) >> 32);
}

/** 使用乘法高位将随机数映射到指定整数区间。 */
inline int rnd(int bound) {
    return int((u64(random32()) * u32(bound)) >> 32);
}

/** 生成严格位于零和一之间的随机实数。 */
inline double uniform() {
    return (random32() + 0.5) / 4294967296.0;
}

struct Reader {
    unsigned char buffer[65536];
    int index = 0, length = 0;

    /** 分块读取标准输入。 */
    inline int get() {
        if (index == length) {
            length = int(fread(buffer, 1, sizeof(buffer), stdin));
            index = 0;
            if (!length) return -1;
        }
        return buffer[index++];
    }

    /** 将实数精确转换为千分之一单位，整数保持原值。 */
    i64 number(bool decimal = false) {
        int c;
        do {
            c = get();
        } while (c >= 0 && c <= 32);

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
    i64 cost = INF;
    int gain = 0, risk = 0;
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
int history[HISTORY][2][N], historyCount, historyCursor;

/** 读取任务、矩阵、依赖和窗口，并初始化随机序列。 */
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
        randomState = randomState * 6364136223846793005ULL
                    + output[u] + 100003ULL * price[u];
    }

    for (int i = 1; i <= n; ++i)
        for (int j = 1; j <= n; ++j)
            arc[i][j].gain = int(input.number(true));

    for (int i = 1; i <= n; ++i)
        for (int j = 1; j <= n; ++j)
            arc[i][j].risk = int(input.number(true));

    edgeCount = int(input.number());
    for (int e = 0; e < edgeCount; ++e) {
        int u = int(input.number());
        int v = int(input.number());
        succ[u].push_back(v);
        pred[v].push_back(u);
    }

    for (int u = 1; u <= n; ++u) {
        low[u] = int(input.number());
        high[u] = int(input.number());
        windows |= low[u] != 1 || high[u] != n;
    }

    randomState ^= u64(budget) + u64(n) * 11995408973635179863ULL;
    if (!randomState) randomState = 1;

    for (int i = 0; i < 65536; ++i)
        logTable[i] = -log((i + 0.5) / 65536.0);
}

/** 计算传递闭包，并利用祖先和后继的占位需求收紧窗口。 */
void prepareGraph() {
    int degree[N]{};

    for (int u = 1; u <= n; ++u) {
        degree[u] = int(pred[u].size());
        if (!degree[u]) topo.push_back(u);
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

/** 排除必然违反方向、窗口或中间任务要求的相邻边。 */
inline bool possibleEdge(int u, int v) {
    if (u == v || descendants[v][u]) return false;
    if (low[u] + 1 > high[v] || low[v] > high[u] + 1)
        return false;
    return !(descendants[u] & ancestors[v]).any();
}

/** 根据对数目标的一阶导数建立双向候选表和退火尺度。 */
void prepareCandidates() {
    scale = max(1.0, quality * 0.001 + 82.0 * (n - 1));

    fill(rowMax, rowMax + N, NEG);
    fill(colMax, colMax + N, NEG);

    for (int i = 1; i <= n; ++i)
        for (int j = 1; j <= n; ++j)
            weight[i][j] = float(0.001 * arc[i][j].gain
                              - 0.000002 * scale * arc[i][j].risk);

    double sum = 0, squares = 0, asymmetry = 0, cross = 0;
    int count = 0;

    for (int u = 1; u <= n; ++u) {
        for (int v = 1; v <= n; ++v) {
            double d = double(output[u]) * price[v]
                     - double(output[v]) * price[u];
            cross += d * d;
            if (!possibleEdge(u, v)) continue;

            double w = weight[u][v];
            rowMax[u] = max(rowMax[u], w);
            colMax[v] = max(colMax[v], w);
            sum += w;
            squares += w * w;
            asymmetry += abs(w - weight[v][u]);
            ++count;
        }
    }

    count = max(1, count);
    double mean = sum / count;
    deviation = sqrt(max(0.0025, squares / count - mean * mean));
    symmetric = asymmetry / count < deviation * 0.24;
    costUnit = max(1.0, sqrt(cross / (double(n) * n)));

    for (int u = 1; u <= n; ++u) {
        if (rowMax[u] < NEG / 2) rowMax[u] = mean;
        if (colMax[u] < NEG / 2) colMax[u] = mean;
    }

    for (int dir = 0; dir < 2; ++dir) {
        for (int x = 1; x <= n; ++x) {
            vector<pair<double, int>> rank;
            rank.reserve(n);

            for (int y = 1; y <= n; ++y) {
                int u = dir ? y : x;
                int v = dir ? x : y;
                if (!possibleEdge(u, v)) continue;

                double opportunity = dir ? rowMax[u] : colMax[v];
                rank.emplace_back(0.48 * opportunity - weight[u][v], y);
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

/** 按官方目标的对数比较解，省略固定归一化常数。 */
inline double objective(int gain, int risk, i64 cost) {
    return log(max(1e-15, double(quality + gain)))
         - invBudget * double(cost) - 0.000002 * risk;
}

/** 独立维护最低费用解及预算内最高分解。 */
inline void record() {
    current.value = objective(current.gain, current.risk, current.cost);

    if (current.cost < cheapest.cost ||
        (current.cost == cheapest.cost && current.value > cheapest.value))
        cheapest = current;

    if (current.cost <= budget && current.value > best.value)
        best = current;
}

/** 更新受修改区间的位置和输出、单价前缀和。 */
inline void refresh(int left, int right) {
    int o = prefixO[left - 1], p = prefixP[left - 1];

    for (int i = left; i <= right; ++i) {
        int u = a[i];
        pos[u] = i;
        prefixO[i] = o += output[u];
        prefixP[i] = p += price[u];
    }
}

/** 从完整排列精确重算费用及相邻边贡献。 */
void evaluate() {
    a[0] = a[n + 1] = 0;
    refresh(1, n);

    current.cost = 0;
    current.gain = current.risk = 0;
    i64 length = initialLength;

    for (int p = 1; p <= n; ++p) {
        int u = a[p];
        current.cost += length * price[u] + i64(output[u]) * outPrice[u];
        length += output[u];
        current.gain += arc[a[p - 1]][u].gain;
        current.risk += arc[a[p - 1]][u].risk;
    }
    record();
}

/** 恢复保存的解和所有前缀辅助数据。 */
inline void restore(const Plan &plan) {
    current = plan;
    refresh(1, n);
}

/** 保存退火轨迹中的有向连接，供后续轮次重组。 */
void remember() {
    int h = historyCursor;
    historyCursor = (historyCursor + 1) % HISTORY;
    historyCount = min(HISTORY, historyCount + 1);

    for (int p = 1; p <= n; ++p) {
        history[h][0][a[p]] = a[p + 1];
        history[h][1][a[p]] = a[p - 1];
    }
}

/** 用紧截止区间保证槽位可用，再按费用及相邻收益双向构造。 */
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
        double blend = mode == 2 ? 0.58 : 0.18 + 0.66 * uniform();

        for (int t = n - 1; t >= 0; --t) {
            int u = topo[backward ? n - 1 - t : t];
            const auto &next = backward ? pred[u] : succ[u];
            double unlocked = raw[u];

            for (int v : next)
                unlocked = max(unlocked, priority[v]);

            priority[u] += blend * (unlocked - raw[u]);
        }
    }

    double adjacency = mode < 3 ? 0 : 0.04 + 0.93 * uniform();
    double noise = mode < 3 ? 0 : 0.23 * uniform();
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

// 将 (x,y]、(y,z]、(z,w] 三块按第三、第二、第一的顺序重排。
// y=z 为相邻块旋转，y=0 为区间翻转。
struct Move {
    int x, y, z, w;
};

struct Delta {
    i64 cost = 0;
    int gain = 0, risk = 0;
};

/** 对被替换的两条边累加精确收益和风险差。 */
inline void replaceEdge(Delta &d, int u, int v, int oldU, int oldV) {
    d.gain += arc[u][v].gain - arc[oldU][oldV].gain;
    d.risk += arc[u][v].risk - arc[oldU][oldV].risk;
}

/** 利用交叉费用的双线性形式，在常数时间计算块交换费用。 */
inline Delta difference(const Move &m) {
    Delta d;
    int x = m.x, y = m.y, z = m.z, w = m.w;

    if (!y) {
        replaceEdge(d, a[x], a[w], a[x], a[x + 1]);
        replaceEdge(d, a[x + 1], a[w + 1], a[w], a[w + 1]);

        for (int k = x + 1; k <= w; ++k) {
            int u = a[k];
            i64 after = prefixO[w] - prefixO[k];
            i64 before = prefixO[k - 1] - prefixO[x];
            d.cost += (after - before) * price[u];

            if (k < w)
                replaceEdge(d, a[k + 1], u, u, a[k + 1]);
        }
        return d;
    }

    // 三对块的交叉项合并为两个区间向量的行列式。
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

/** 只检查发生位移的窗口和发生顺序反转的依赖。 */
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
        low[a[w]] > w - left)
        return false;

    bool checkOut = edgeCount && (y != z || y - x <= w - z);
    bool checkIn = edgeCount && (y != z || y - x > w - z);

    if (windows || checkOut) {
        for (int k = x + 1; k <= y; ++k) {
            int u = a[k];
            if (high[u] < k + right) return false;
            if (checkOut)
                for (int v : succ[u])
                    if (pos[v] <= w) return false;
        }
    }

    if (windows || checkIn) {
        for (int k = z + 1; k <= w; ++k) {
            int u = a[k];
            if (low[u] > k - left) return false;
            if (checkIn)
                for (int v : pred[u])
                    if (pos[v] > x) return false;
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

/** 执行块操作，并仅刷新被修改的连续区间。 */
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
        int length = 0;
        for (int i = z + 1; i <= w; ++i) buffer[length++] = a[i];
        for (int i = y + 1; i <= z; ++i) buffer[length++] = a[i];
        for (int i = x + 1; i <= y; ++i) buffer[length++] = a[i];
        memcpy(a + x + 1, buffer, length * sizeof(int));
    }

    refresh(x + 1, w);
    current.cost += d.cost;
    current.gain += d.gain;
    current.risk += d.risk;
    record();
}

/** 对小幅收益变化使用快速收敛的对称对数展开。 */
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

/** 对超预算费用的变化附加可调罚项。 */
inline double energyChange(const Delta &d, double penalty) {
    i64 oldExcess = max(0LL, current.cost - budget);
    i64 newExcess = max(0LL, current.cost + d.cost - budget);

    return scale * (logGainChange(d.gain) - 0.000002 * d.risk
         - invBudget * (double(d.cost) + penalty * (newExcess - oldExcess)));
}

/** 混合短块微调和长块整体迁移。 */
inline int blockLength() {
    int r = rnd(100);
    if (r < 56) return 1;
    if (r < 76) return 2;
    if (r < 90) return 3 + rnd(3);
    if (r < 97) return 6 + rnd(7);
    return 13 + rnd(max(1, n / 6));
}

/** 混合静态优质边和其他搜索轨迹发现的连接。 */
inline int neighbor(int u, int dir, int exclude = -1) {
    if (!u) return 0;

    if (historyCount && rnd(6) == 0) {
        int v = history[rnd(historyCount)][dir][u];
        if (v && v != exclude) return v;
    }

    const auto &list = candidates[dir][u];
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

/** 从一条目标有向边推导旋转、交换或翻转的切点。 */
inline bool guidedMove(Move &m) {
    int dir = rnd(2);
    int u = rnd(3) ? movable[rnd(int(movable.size()))] : 1 + rnd(n);
    int v = neighbor(u, dir, a[pos[u] + (dir ? -1 : 1)]);
    if (!v) return false;

    int p = dir ? pos[v] : pos[u];
    int q = (dir ? pos[u] : pos[v]) - 1;
    if (p == q) return false;

    int l = min(p, q), r = max(p, q);
    int type = rnd(100);

    if (symmetric && p < q && type < 17) {
        if (rnd(2)) m = {p, 0, 0, q + 1};
        else m = {p - 1, 0, 0, q};
        return true;
    }

    if (type < 31 && r - l >= 2) {
        bool left = rnd(2);
        if (!l) left = false;
        if (r == n) left = true;

        int available = min(r - l - 1, left ? l : n - r);
        if (available > 0) {
            int len = min(available, blockLength());
            if (left) m = {l - len, l, r - len, r};
            else m = {l, l + len, r, r + len};

            if (rnd(5) == 0) {
                int z = l + 1 + rnd(r - l - 1);
                int x = neighbor(a[z], 0, a[z + 1]);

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

    if (type >= 31 && type < 67) {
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

/** 根据实际依赖范围随机产生插入、交换和翻转。 */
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

    if (type < (symmetric ? 19 : 4)) {
        if (!symmetric && j - i > 8) j = i + 1 + rnd(8);
        m = {i - 1, 0, 0, j};
        return true;
    }

    int len = blockLength();

    if (type < 48) {
        int first = min({len, j - i, n - j + 1});
        int second = first;
        if (type >= 41) second = min(blockLength(), n - j + 1);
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

double temperatureHint, penaltyHint = 0.65;

/** 通过实际劣化接受率调温，并在末段收紧预算和冻结搜索。 */
void anneal(double endTime, bool costOnly, int heat) {
    double begin = elapsed(), duration = endTime - begin;
    if (duration <= 0 || movable.empty()) return;

    double temperature = costOnly ? 2.6 : max(0.03, deviation * 0.56);

    if (!costOnly && heat && temperatureHint > 0) {
        double factor = heat == 1 ? 1.38 : heat == 2 ? 0.98 : 0.65;
        temperature = temperatureHint * factor;
    }

    double startTarget = costOnly ? 0.095 :
        heat == 0 ? 0.055 : heat == 1 ? 0.015 :
        heat == 2 ? 0.0052 : 0.0022;

    double endTarget = costOnly ? 0.0015 :
        min(0.003, 0.00037 + 0.30 / n);

    startTarget = max(startTarget, endTarget);

    double penalty = max(0.05, penaltyHint);
    double freezeTemperature = temperature;
    double learned = 0, lastTune = 0;

    int learnCount = 0, downhill = 0, accepted = 0;
    int observed = 0, excess = 0;
    bool frozen = false, finalStage = false;

    for (;;) {
        double now = elapsed();
        if (now >= endTime) break;
        double progress = (now - begin) / duration;

        if (progress >= 0.76 && !frozen) {
            frozen = true;
            freezeTemperature = temperature;
        }

        if (frozen) {
            temperature = freezeTemperature * exp(-14.2 * (progress - 0.76));
            if (progress > 0.973) temperature = 0;
        }

        if (!finalStage && progress >= 0.89) {
            finalStage = true;
            if (costOnly) {
                restore(cheapest);
            } else {
                remember();
                if (best.cost != INF) restore(best);
            }
        }

        int guidedRate = costOnly ? 0 : int(40 + 32 * progress);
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

            Delta d = difference(m);
            if (finalStage && !costOnly && current.cost + d.cost > budget)
                continue;

            double change = costOnly ? -double(d.cost) / costUnit
                                     : energyChange(d, penalty);

            if (change < -1e-11) {
                ++downhill;
                if (temperature <= 0 ||
                    -change > temperature * logTable[random32() & 65535])
                    continue;
                ++accepted;
            } else if (change < 1e-11 && rnd(3) == 0) {
                continue;
            }

            commit(m, d);
            if (costOnly && current.cost <= budget) return;
        }

        if (!frozen && (downhill >= 2300 ||
            (progress - lastTune >= 0.018 && downhill >= 100))) {
            double f = min(1.0, progress / 0.76);
            double target = startTarget * pow(endTarget / startTarget, f);
            double actual = (accepted + 0.22) / (downhill + 1.0);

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

            if (progress > 0.80 && current.cost > budget)
                penalty = min(1e8, penalty * 1.45 + 0.25);

            observed = excess = 0;
        }
    }

    if (!costOnly && learnCount) {
        double t = exp(learned / learnCount);
        if (!heat || temperatureHint <= 0) temperatureHint = t;
        else temperatureHint = 0.74 * temperatureHint + 0.26 * t;
    }

    if (!costOnly) penaltyHint = clamp(penalty, 0.04, 10000.0);
}

// 小规模完整子集动态规划，最大约占用 42 MiB。
double smallDP[1 << SMALL][SMALL];
unsigned char smallParent[1 << SMALL][SMALL];
int smallOutput[1 << SMALL];

/** 枚举已执行集合和末任务，精确优化给定的线性化目标。 */
bool exactPass(bool costOnly, double multiplier, double endTime) {
    int masks = 1 << n;
    u32 required[SMALL]{};
    double reward[SMALL][SMALL];

    double factor = max(0.001, 0.001 * (quality + current.gain));
    double costFactor = costOnly ? 1.0 : factor * invBudget * multiplier;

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

/** 迭代更新对数切线，必要时二分预算的拉格朗日乘子。 */
bool solveSmall(double endTime) {
    if (n > SMALL) return false;

    if (best.cost == INF) {
        restore(cheapest);
        if (!exactPass(true, 1, endTime)) return false;
    }
    if (best.cost == INF) return false;

    double lower = 1, upper = 0, multiplier = 1;

    for (int iteration = 0; iteration < 16 && elapsed() < endTime; ++iteration) {
        restore(best);
        int oldGain = current.gain;

        if (!exactPass(false, multiplier, endTime)) return false;

        if (current.cost <= budget) {
            // 切线最优解与切点收益相同，此时也达到原目标上界。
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

// 链式交换将一个暂时较差的新连接留给下一步修复。
// 已修复连接短期锁定，防止搜索立即撤销上一步操作。
struct ChainSearch {
    double referenceOut[N], referenceIn[N];
    bool locked[N];
    int mark[N]{}, stamp = 0;
    int points[N], pointCount;
    double average, alpha, noise, penalty;
    double bestRank, baseValue;
    Move selected{};
    Delta selectedDelta{};
    int openSource;

    /** 用端点原有连接的收益估计新边尚可修复的损失。 */
    inline double deficit(int u, int v) const {
        double w = u && v ? weight[u][v] : average;
        return max(0.0, referenceOut[u] + referenceIn[v] - w);
    }

    /** 比较候选操作，优先闭合能够直接刷新全局记录的交换链。 */
    inline void consider(const Move &m) {
        int x = m.x, y = m.y, z = m.z, w = m.w;

        int u0 = a[x], u1 = a[y], u2 = a[z], u3 = a[w];

        if (locked[u0] || locked[u1] || locked[u2] || locked[u3])
            return;

        if (high[a[x + 1]] < x + 1 + w - y ||
            low[a[w]] > w - z + x)
            return;

        Delta d = difference(m);
        i64 cost = current.cost + d.cost;

        double change = energyChange(d, penalty);
        double gap = deficit(u0, a[z + 1]);
        int root = u0;

        double g = deficit(u1, a[w + 1]);
        if (g > gap) {
            gap = g;
            root = u1;
        }

        if (y != z) {
            g = deficit(u2, a[x + 1]);
            if (g > gap) {
                gap = g;
                root = u2;
            }
        }

        g = deficit(u3, a[(y == z ? x : y) + 1]);
        if (g > gap) {
            gap = g;
            root = u3;
        }

        double rank = change + alpha * gap;

        if (cost <= budget) {
            double actual = current.value - baseValue
                          + logGainChange(d.gain)
                          - 0.000002 * d.risk - invBudget * d.cost;

            if (actual > 1e-13)
                rank = 1e9 + actual * scale;
        }

        if (rank + noise <= bestRank) return;
        if (rank < 1e8) rank += noise * uniform();
        if (rank <= bestRank || !legal(m)) return;

        bestRank = rank;
        selected = m;
        selectedDelta = d;
        openSource = root;
    }

    /** 在本轮切点集合中去重，保留合法的路径端点。 */
    inline void addPoint(int p, int root) {
        if (p < 0 || p > n || p == root || mark[p] == stamp)
            return;
        if (locked[a[p]]) return;
        mark[p] = stamp;
        points[pointCount++] = p;
    }

    /** 混合局部切点、双向候选邻居和历史轨迹中的切点。 */
    void buildPoints(int root) {
        ++stamp;
        pointCount = 0;

        int radius = 5 + rnd(10);
        for (int d = 1; d <= radius; ++d) {
            addPoint(root - d, root);
            addPoint(root + d, root);
        }

        int u = a[root], v = a[root + 1];
        int count = 7 + rnd(10);

        if (u) {
            const auto &list = candidates[0][u];
            for (int i = 0; i < min(count, list.count); ++i)
                addPoint(pos[list.id[i]] - 1, root);
        }

        if (v) {
            const auto &list = candidates[1][v];
            for (int i = 0; i < min(count, list.count); ++i)
                addPoint(pos[list.id[i]], root);
        }

        for (int h = 0; h < historyCount; ++h) {
            int b = history[h][0][u];
            int c = history[h][1][v];
            if (b) addPoint(pos[b] - 1, root);
            if (c) addPoint(pos[c], root);
        }

        int extra = 6 + rnd(8);
        for (int i = 0; i < extra; ++i) {
            int p = rnd(2) ? rnd(n + 1) : root + rnd(101) - 50;
            addPoint(p, root);
        }

        if (rnd(3) == 0) {
            addPoint(0, root);
            addPoint(n, root);
        }
    }

    /** 枚举经过指定断边的三切点旋转和短块四切点交换。 */
    void expand(int root) {
        buildPoints(root);
        bestRank = NEG;

        for (int i = 0; i < pointCount; ++i) {
            int p = points[i];
            int l = min(root, p), r = max(root, p);

            for (int j = 0; j < i; ++j) {
                int q = points[j];

                if (q < l)
                    consider({q, l, l, r});
                else if (q > r)
                    consider({l, r, r, q});
                else
                    consider({l, q, q, r});
            }

            int maxLength = min(4, r - l - 1);
            for (int len = 1; len <= maxLength; ++len) {
                if (l >= len)
                    consider({l - len, l, r - len, r});
                if (r + len <= n)
                    consider({l, l + len, r, r + len});
            }

            // 远端切点附近补充短块搬移。
            if (r - l > 4) {
                if (l > 0) consider({l - 1, l, l, r});
                if (r < n) consider({l, r, r, r + 1});
                consider({l, l + 1, l + 1, r});
                consider({l, r - 1, r - 1, r});
            }
        }
    }

    /** 从当前最好排列抽取一个收益偏低的断边。 */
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
                value += min(0.4 * deviation, scale * invBudget * cross);
            }

            if (value > worst) {
                worst = value;
                root = p;
            }
        }
        return root;
    }

    /** 执行变深度交换链，允许暂时下降并锁定已经修复的边。 */
    void run(double endTime) {
        restore(best);
        baseValue = best.value;

        fill(locked, locked + N, false);

        average = 0;
        for (int p = 1; p < n; ++p)
            average += weight[a[p]][a[p + 1]];
        average /= max(1, n - 1);

        for (int p = 0; p <= n; ++p) {
            int u = a[p], v = a[p + 1];
            double w = u && v ? weight[u][v] : average;
            referenceOut[u] = 0.5 * (0.76 * w + 0.24 * average);
            referenceIn[v] = referenceOut[u];
        }

        alpha = 0.62 + 0.36 * uniform();
        noise = deviation * (0.008 + 0.085 * uniform());
        penalty = min(10000.0, max(0.5, penaltyHint * (0.6 + uniform())));

        int root = chooseRoot();
        int depth = 4 + rnd(12);
        double tolerance = deviation * (0.85 + 1.8 * uniform());

        for (int step = 0; step < depth; ++step) {
            if (elapsed() >= endTime) return;

            expand(root);
            if (bestRank <= NEG / 2) return;

            int sources[4] = {
                a[selected.x], a[selected.y], a[selected.z], a[selected.w]
            };

            for (int u : sources)
                if (u != openSource) locked[u] = true;

            commit(selected, selectedDelta);

            if (best.value > baseValue + 1e-13) return;

            double loss = scale * (baseValue - current.value
                         + penalty * invBudget * max(0LL, current.cost - budget));

            if (loss > tolerance) return;
            root = openSource ? pos[openSource] : 0;
        }
    }
};

ChainSearch chain;

/** 重复从全局最好解出发，搜索跨越多个局部极值的交换链。 */
void improveChains(double endTime) {
    while (elapsed() + 0.08 < endTime)
        chain.run(endTime);
}

// 大邻域束搜索允许连续块整体重排。
// 同一已用集合和末块具有相同的可选后续任务。
struct Piece {
    int l, r, first, last;
    int length, sumO, sumP;
    int earliest, latest;
    u64 required;
};

struct State {
    u64 used;
    i64 cost;
    double value, key;
    int last, parent, length;
};

State layers[KMAX + 1][WIDTH], buckets[WIDTH * 4];
int active[WIDTH * 4];
Piece pieces[KMAX + 1];
double connection[KMAX + 1][KMAX + 1];
u64 expired[N];

/** 混合已用集合和末块编号，供束内近似去重。 */
inline int stateHash(u64 mask, int last, int bucketMask) {
    u64 x = mask ^ (0x9e3779b97f4a7c15ULL * (last + 1));
    x ^= x >> 30;
    x *= 0xbf58476d1ce4e5b9ULL;
    x ^= x >> 27;
    return int(x & u64(bucketMask));
}

/** 将切点压缩为固定内部顺序的块，并计算块窗口和块依赖。 */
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
        b.first = backward ? a[b.r] : a[b.l];
        b.last = backward ? a[b.l] : a[b.r];
        b.length = b.r - b.l + 1;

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
        expired[b.latest + 1] |= 1ULL << i;
    }

    for (int p = 1; p <= length; ++p)
        expired[p] |= expired[p - 1];

    pieces[k].last = backward ? a[right + 1] : a[left];
    pieces[k].first = backward ? a[left] : a[right + 1];

    double factor = max(0.001, 0.001 * (quality + current.gain));
    double raw[KMAX + 1][KMAX + 1];

    for (int i = 0; i <= k; ++i) {
        for (int j = 0; j <= k; ++j) {
            int u = pieces[i].last, v = pieces[j].first;
            Edge e = backward ? arc[v][u] : arc[u][v];
            raw[i][j] = costOnly ? 0 :
                0.001 * e.gain - 0.000002 * factor * e.risk;
        }
    }

    // 将旧边收益分摊到出端和入端，使原排列的每步增量为零。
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
 * 按块扩展束搜索并精确累加逆序费用。
 * 每当已用集合重新成为原排列前缀，立即尝试接回未修改的后缀。
 * 这样即使后续层发生剪枝，也可以保留中途发现的改进。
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
        extra = min(150.0, penaltyHint * (0.12 + uniform()));

    double fragmentPenalty = costOnly ? 0 :
        deviation * (0.025 + 0.34 * uniform());

    double overPenalty = costOnly ? 0 :
        unit * min(1000.0, 0.5 + 0.65 * penaltyHint);

    layers[0][0] = {0, 0, 0, 0, k, -1, 0};

    int count = 1;
    int winnerDepth = 0, winnerLast = 0, winnerParent = 0;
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
                             - unit * (1 + extra) * double(change);

                u64 used = base.used | bit;

                if (used == prefix && (costOnly || current.cost + cost <= budget)) {
                    double completed = value + connection[i][depth + 1]
                                     + unit * extra * double(cost);

                    if (completed > bestCompletion) {
                        bestCompletion = completed;
                        winnerDepth = depth + 1;
                        winnerLast = i;
                        winnerParent = s;
                    }
                }

                if (finalLayer) continue;

                // 统计已经失去原前驱且尚未接入路径的块。
                u64 dangling = ((used << 1) | 1ULL) & restMask & ~(bit << 1);
                double key = value - fragmentPenalty * popcount(dangling);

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

    int sequence[KMAX];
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

/** 从随机位置中挑选连接较弱或费用顺序较差的搜索中心。 */
inline int weakPosition(bool costOnly) {
    int chosen = 1 + rnd(n);
    double worst = 1e100;

    for (int t = 0; t < 7; ++t) {
        int p = 1 + rnd(n);
        int u = a[p];
        double value;

        if (costOnly) {
            int v = a[p + 1];
            value = (double(output[v]) * price[u]
                   - double(output[u]) * price[v]) / costUnit;
        } else {
            double left = p == 1 ? 0 : weight[a[p - 1]][u] - colMax[u];
            double right = p == n ? 0 : weight[u][a[p + 1]] - rowMax[u];
            value = left + right + 0.36 * deviation * uniform();

            if (low[u] == high[u]) value += 2 * deviation;
        }

        if (value < worst) {
            worst = value;
            chosen = p;
        }
    }

    return chosen;
}

/** 选择连续单任务、随机短块或保留强连接的稀疏切点。 */
int chooseCuts(int *cuts, bool costOnly) {
    int k = min(n, 13 + rnd(39));
    int mode = rnd(100);
    int length = k;

    if (mode >= 45 && mode < 82)
        length = min(n, k + 1 + rnd(2 * k));
    else if (mode >= 82)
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
            int trials = mode >= 82 ? 6 : 3;
            double worst = 1e100;

            for (int j = 0; j < trials; ++j) {
                int h = rnd(count), p = available[h];
                int u = a[p], v = a[p + 1];

                double w = weight[u][v]
                         - 0.32 * (rowMax[u] + colMax[v])
                         + 0.38 * deviation * uniform();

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

/** 交替运行正向与反向束搜索，并混合不同束宽。 */
void improveBeam(double endTime, bool costOnly) {
    int cuts[KMAX + 1];
    int iteration = 0;

    while (elapsed() + 0.15 < endTime) {
        if (costOnly) restore(cheapest);
        else if (best.cost != INF) restore(best);
        else return;

        int k = chooseCuts(cuts, costOnly);
        if (k < 2) return;

        int choice = rnd(100);
        int width = choice < 23 ? 32 : choice < 73 ? 64 : 128;
        if (k <= 23 && choice >= 89) width = 256;

        beamPass(cuts, k, width, iteration & 1, costOnly, endTime);

        if (costOnly && best.cost != INF) return;
        ++iteration;
    }
}

/** 对确定性精修中的候选操作进行真实目标和可行性检查。 */
inline bool improving(const Move &m) {
    Delta d = difference(m);
    if (current.cost + d.cost > budget) return false;

    double change = logGainChange(d.gain)
                  - 0.000002 * d.risk - invBudget * double(d.cost);

    if (change <= 1e-13 || !legal(m)) return false;
    commit(m, d);
    return true;
}

/** 系统枚举短块搬移和等长交换，补充随机搜索遗漏的操作。 */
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
                    if (improving({i, i + len, i + len, j})) {
                        changed = true;
                        continue;
                    }

                    if (j - i != 2 * len &&
                        improving({i, j - len, j - len, j})) {
                        changed = true;
                        continue;
                    }

                    if (j - i > 2 * len &&
                        improving({i, i + len, j - len, j}))
                        changed = true;
                }
            }
        }

        if (!changed) break;
    }
}

/** 独立复核编号、窗口、全部依赖和整数总费用。 */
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
 * 先构造可行解并修复预算，再交替使用退火、束搜索和链式交换。
 * 窗口越紧，越多时间分配给能够联合移动多个任务的束搜索。
 * 所有阶段共用启动时刻和截止时间，最终按原始目标保留最好解。
 */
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
            elapsed() + 0.32 * max(0.0, deadline - elapsed()));
        if (solveSmall(endTime)) return;
    }

    int repair = 0;
    while (best.cost == INF && elapsed() < deadline) {
        restore(cheapest);

        double now = elapsed();
        double endTime = min(deadline, now + min(420.0, 85.0 + 0.49 * n));

        anneal(now + 0.70 * (endTime - now), true, repair % 3);
        if (best.cost == INF && elapsed() < endTime)
            improveBeam(endTime, true);

        ++repair;
    }

    if (best.cost == INF || elapsed() >= deadline) return;

    double begin = elapsed();
    double remaining = deadline - begin;
    double freedom = totalWidth / max(1.0, double(n) * (n - 1));

    double difficulty = 0.65 * n + 1.35 * sqrt(max(1.0, totalWidth));
    int rounds = clamp(3 + int(2050.0 / max(1.0, difficulty)), 5, 24);

    if (remaining < 650) rounds = min(rounds, 3);
    if (remaining < 180) rounds = 1;

    double polishTime = min(95.0, remaining * 0.032);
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

        double beamFraction = round == 0 ? 0.12 : 0.17;
        double chainFraction = round == 0 ? 0.10 : 0.18;

        if (freedom < 0.18 || edgeCount > 5 * n) {
            beamFraction += 0.075;
            chainFraction -= 0.045;
        }

        if (round == rounds - 1) {
            beamFraction += 0.045;
            chainFraction += 0.11;
        }

        if (n < 40) {
            beamFraction += 0.06;
            chainFraction *= 0.60;
        }

        double duration = endTime - now;
        double annealEnd = endTime - duration * (beamFraction + chainFraction);
        double beamEnd = endTime - duration * chainFraction;

        anneal(annealEnd, false, heat);

        if (elapsed() < beamEnd)
            improveBeam(beamEnd, false);

        if (elapsed() < endTime)
            improveChains(endTime);
    }

    polish(deadline);

    if (elapsed() + 0.5 < deadline)
        improveChains(deadline);
}

/** 从标准输入读取一个实例，输出经过复核的最佳排列。 */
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

} // namespace macr

/** 启动求解器。 */
int main() {
    return macr::run();
}