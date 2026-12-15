#include <algorithm>
#include <array>
#include <bit>
#include <bitset>
#include <chrono>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <limits>
#include <numeric>
#include <vector>

#ifndef SEARCH_MS
#define SEARCH_MS 4500
#endif

namespace routing {

using namespace std;
using i64 = long long;
using u32 = uint32_t;
using u64 = uint64_t;
using Clock = chrono::steady_clock;

constexpr int N = 505;
constexpr int LIST = 48;
constexpr int MAXK = 16;
constexpr int DP_SIZE = 1500000;
constexpr i64 INF_COST = numeric_limits<i64>::max();
constexpr double NEG = -1e100;

Clock::time_point startTime;
double deadline;

int n, initialLength, edgeCount;
i64 budget;
int quality;
int output[N], price[N], outputPrice[N];
int low[N], high[N];
int synergy[N][N], risk[N][N];

vector<int> pred[N], succ[N], topo, movable;
bitset<N> ancestors[N], descendants[N];

double scale, edgeDeviation, costUnit;
double inverseBudget, totalWidth;
bool unrestricted, symmetricEdges;

u64 randomState = 0x9e3779b97f4a7c15ULL;
double exponentialTable[65536];

/** 从程序启动时刻计算已用毫秒数。 */
inline double elapsed() {
    return chrono::duration<double, milli>(Clock::now() - startTime).count();
}

/** 使用 xorshift64* 生成快速伪随机数。 */
inline u32 random32() {
    randomState ^= randomState >> 12;
    randomState ^= randomState << 25;
    randomState ^= randomState >> 27;
    return u32((randomState * 2685821657736338717ULL) >> 32);
}

/** 通过乘法高位生成 [0,bound) 内的随机整数。 */
inline int randomInt(int bound) {
    return int((u64(random32()) * u32(bound)) >> 32);
}

/** 生成严格位于零和一之间的随机实数。 */
inline double randomReal() {
    return (double(random32()) + 0.5) * (1.0 / 4294967296.0);
}

struct Reader {
    static constexpr int SIZE = 1 << 16;
    unsigned char buffer[SIZE];
    int ptr = 0, size = 0;

    /** 分块读取输入，减少逐字符读取开销。 */
    inline int get() {
        if (ptr == size) {
            size = int(fread(buffer, 1, SIZE, stdin));
            ptr = 0;
            if (!size) return -1;
        }
        return buffer[ptr++];
    }

    /** 整数直接读取，小数精确转换为千分之一单位。 */
    i64 number(bool fixed = false) {
        int c;
        do {
            c = get();
        } while (c >= 0 && c <= 32);

        i64 x = 0;
        while (c >= '0' && c <= '9') {
            x = x * 10 + c - '0';
            c = get();
        }

        if (fixed) {
            x *= 1000;
            if (c == '.') {
                int weight = 100;
                c = get();
                while (c >= '0' && c <= '9') {
                    x += (c - '0') * weight;
                    weight /= 10;
                    c = get();
                }
            }
        }
        return x;
    }
} input;

struct Plan {
    int a[N]{};
    int gain = 0, danger = 0;
    i64 cost = INF_COST;
    double value = NEG;
};

Plan current, best, cheapest, greedyBest;
int *const order = current.a;
int position[N], prefixOutput[N], prefixPrice[N];

struct CandidateList {
    int count = 0;
    int ids[LIST];
};

CandidateList candidates[2][N];

/** 读取实例并保留收益、风险的精确整数表示。 */
void readInput() {
    n = int(input.number());
    initialLength = int(input.number());
    budget = input.number();
    inverseBudget = 1.0 / double(budget);

    for (int i = 1; i <= n; ++i) {
        quality += int(input.number(true));
        output[i] = int(input.number());
        price[i] = int(input.number());
        outputPrice[i] = int(input.number());
    }

    for (int i = 1; i <= n; ++i)
        for (int j = 1; j <= n; ++j)
            synergy[i][j] = int(input.number(true));

    for (int i = 1; i <= n; ++i)
        for (int j = 1; j <= n; ++j)
            risk[i][j] = int(input.number(true));

    edgeCount = int(input.number());
    for (int i = 0; i < edgeCount; ++i) {
        int u = int(input.number());
        int v = int(input.number());
        pred[v].push_back(u);
        succ[u].push_back(v);
    }

    for (int i = 1; i <= n; ++i) {
        low[i] = int(input.number());
        high[i] = int(input.number());
    }

    randomState ^= u64(budget) + u64(n) * 123456789123ULL;
    for (int i = 1; i <= n; ++i)
        randomState = randomState * 6364136223846793005ULL
                    + output[i] + 100003ULL * price[i];
    if (!randomState) randomState = 1;

    for (int i = 0; i < 65536; ++i)
        exponentialTable[i] = -log((i + 0.5) / 65536.0);
}

/** 求传递闭包，并用全部祖先和后继的占位需求收紧窗口。 */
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

    int values[N];
    for (int u : topo) {
        int m = 0;
        for (int v = 1; v <= n; ++v)
            if (ancestors[u][v]) values[m++] = low[v];

        sort(values, values + m);
        int next = 1;
        for (int j = 0; j < m; ++j)
            next = max(next, values[j]) + 1;
        low[u] = max(low[u], next);
    }

    for (int t = n - 1; t >= 0; --t) {
        int u = topo[t], m = 0;
        for (int v = 1; v <= n; ++v)
            if (descendants[u][v]) values[m++] = high[v];

        sort(values, values + m, greater<int>());
        int next = n;
        for (int j = 0; j < m; ++j)
            next = min(next, values[j]) - 1;
        high[u] = min(high[u], next);
    }

    unrestricted = edgeCount == 0;
    for (int i = 1; i <= n; ++i) {
        totalWidth += high[i] - low[i];
        if (low[i] < high[i]) movable.push_back(i);
        if (low[i] != 1 || high[i] != n) unrestricted = false;
    }
}

/** 将边的收益和风险折算到统一的收益尺度。 */
inline double edgeWeight(int u, int v) {
    return 0.001 * synergy[u][v] - 0.000002 * scale * risk[u][v];
}

/** 排除窗口不相交、方向错误或必须夹有其他任务的相邻边。 */
inline bool possibleEdge(int u, int v) {
    if (u == v || descendants[v][u]) return false;
    if (low[u] + 1 > high[v] || low[v] > high[u] + 1) return false;
    return !(descendants[u] & ancestors[v]).any();
}

/** 建立双向候选边表，并估计退火所需的收益和费用尺度。 */
void prepareCandidates() {
    scale = max(1.0, quality * 0.001 + 84.0 * (n - 1));

    double rowMax[N], colMax[N];
    fill(rowMax, rowMax + N, NEG);
    fill(colMax, colMax + N, NEG);

    double sum = 0, sum2 = 0, asym = 0;
    double pairSquares = 0;
    int count = 0;

    for (int i = 1; i <= n; ++i) {
        for (int j = 1; j <= n; ++j) {
            double diff = double(output[i]) * price[j]
                        - double(output[j]) * price[i];
            pairSquares += diff * diff;

            if (!possibleEdge(i, j)) continue;
            double w = edgeWeight(i, j);
            rowMax[i] = max(rowMax[i], w);
            colMax[j] = max(colMax[j], w);
            sum += w;
            sum2 += w * w;
            asym += abs(w - edgeWeight(j, i));
            ++count;
        }
    }

    count = max(1, count);
    double mean = sum / count;
    edgeDeviation = sqrt(max(0.0, sum2 / count - mean * mean));
    edgeDeviation = max(0.05, edgeDeviation);
    symmetricEdges = asym / count < 0.25 * edgeDeviation;
    costUnit = max(1.0, sqrt(pairSquares / (double(n) * n)));

    for (int direction = 0; direction < 2; ++direction) {
        for (int i = 1; i <= n; ++i) {
            vector<pair<double, int>> ranked;
            ranked.reserve(n);

            for (int j = 1; j <= n; ++j) {
                int u = direction ? j : i;
                int v = direction ? i : j;
                if (!possibleEdge(u, v)) continue;

                // 扣除目标端的部分机会成本，保留稀缺的优质边。
                double alternative = direction ? rowMax[u] : colMax[v];
                double w = edgeWeight(u, v) - 0.55 * alternative;
                ranked.emplace_back(-w, j);
            }

            int k = min(LIST, int(ranked.size()));
            partial_sort(ranked.begin(), ranked.begin() + k, ranked.end());

            auto &list = candidates[direction][i];
            list.count = k;
            for (int j = 0; j < k; ++j)
                list.ids[j] = ranked[j].second;
        }
    }
}

/** 用原始目标的对数比较排列，省略所有与排列无关的常数。 */
inline double objective(int gain, int danger, i64 cost) {
    return log(max(1e-12, double(quality + gain)))
         - double(cost) * inverseBudget - 0.000002 * danger;
}

/** 更新最便宜的排列以及满足预算的最高分排列。 */
inline void record() {
    current.value = objective(current.gain, current.danger, current.cost);
    if (current.cost < cheapest.cost ||
        (current.cost == cheapest.cost && current.value > cheapest.value))
        cheapest = current;

    if (current.cost <= budget && current.value > best.value)
        best = current;
}

/** 重算指定区间的位置和前缀和，区间外的总和保持不变。 */
inline void refresh(int left, int right) {
    int o = prefixOutput[left - 1];
    int p = prefixPrice[left - 1];
    for (int i = left; i <= right; ++i) {
        int u = order[i];
        position[u] = i;
        prefixOutput[i] = o += output[u];
        prefixPrice[i] = p += price[u];
    }
}

/** 从完整排列重新计算精确费用、相邻收益和风险。 */
void evaluateCurrent() {
    order[0] = order[n + 1] = 0;
    refresh(1, n);
    i64 length = initialLength;
    current.cost = 0;
    current.gain = current.danger = 0;

    for (int i = 1; i <= n; ++i) {
        int u = order[i], v = order[i - 1];
        current.cost += length * price[u] + i64(output[u]) * outputPrice[u];
        length += output[u];
        current.gain += synergy[v][u];
        current.danger += risk[v][u];
    }
    record();
}

/** 恢复已保存的排列并重建搜索辅助数组。 */
inline void restore(const Plan &plan) {
    current = plan;
    refresh(1, n);
}

/** 利用最早紧截止点保留必要槽位，再按费用和相邻收益选任务。 */
bool construct(int iteration) {
    bool backward = iteration & 1;
    int mode = iteration / 2;
    int from[N], until[N], degree[N], frequency[N]{};
    double priority[N], raw[N];

    double totalO = 0, totalP = 0;
    for (int i = 1; i <= n; ++i) {
        totalO += output[i];
        totalP += price[i];
    }

    for (int i = 1; i <= n; ++i) {
        from[i] = backward ? n + 1 - high[i] : low[i];
        until[i] = backward ? n + 1 - low[i] : high[i];
        degree[i] = int(backward ? succ[i].size() : pred[i].size());
        ++frequency[until[i]];

        double a = price[i] * totalO;
        double b = output[i] * totalP;
        raw[i] = (a - b) / max(1.0, a + b);
        if (backward) raw[i] = -raw[i];
        priority[i] = raw[i];
    }

    if (mode >= 2) {
        double blend = mode == 2 ? 0.48 : 0.2 + 0.55 * randomReal();
        for (int t = n - 1; t >= 0; --t) {
            int u = topo[backward ? n - 1 - t : t];
            const auto &next = backward ? pred[u] : succ[u];
            double unlocked = raw[u];

            for (int v : next)
                unlocked = max(unlocked, priority[v]);

            priority[u] = raw[u] + blend * (unlocked - raw[u]);
        }
    }

    double adjacency = mode < 3 ? 0.0 : 0.08 + 0.85 * randomReal();
    double noise = mode < 3 ? 0.0 : 0.25 * randomReal();
    int last = 0;

    for (int t = 1; t <= n; ++t) {
        int jobs = 0, limit = n;

        // 截止到 limit 的剩余任务恰好填满当前至 limit 的位置。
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
                double w = backward ? edgeWeight(u, last) : edgeWeight(last, u);
                key += adjacency * w / edgeDeviation + noise * randomReal();
            }

            if (key > highest) {
                highest = key;
                chosen = u;
            }
        }

        if (!chosen) return false;
        order[backward ? n + 1 - t : t] = chosen;
        degree[chosen] = -1;
        --frequency[until[chosen]];

        const auto &next = backward ? pred[chosen] : succ[chosen];
        for (int v : next) --degree[v];

        last = chosen;
    }

    evaluateCurrent();
    return true;
}

// 区间为 (a,b]、(b,c]、(c,d]，普通操作将 B C D 改为 D C B。
struct Move {
    int a, b, c, d;
    bool reverse = false;
};

struct Delta {
    i64 cost = 0;
    int gain = 0, danger = 0;
};

/** 以短块为主，同时保留较长块整体移动的机会。 */
inline int blockLength() {
    int r = randomInt(100);
    if (r < 58) return 1;
    if (r < 75) return 2;
    if (r < 89) return 3 + randomInt(3);
    if (r < 97) return 6 + randomInt(7);
    return 13 + randomInt(max(1, n / 5));
}

/** 从候选表中偏向前几名抽样，跳过已经连接的边。 */
inline int neighbor(int u, int direction, int exclude = -1) {
    const auto &list = candidates[direction][u];
    int count = list.count;
    if (!count) return 0;

    int rank = randomInt(count);
    if (randomInt(5)) rank = randomInt(rank + 1);
    if (randomInt(2)) rank = min(rank, randomInt(min(8, count)));

    if (list.ids[rank] == exclude) {
        if (count == 1) return 0;
        rank = (rank + 1 + randomInt(count - 1)) % count;
    }
    return list.ids[rank];
}

/** 选定目标边后，寻找能同时形成第二条优质边的第三个切点。 */
inline bool guidedRotation(int i, int j, Move &move) {
    int p = i, q = j - 1;
    for (int attempt = 0; attempt < 3; ++attempt) {
        int z;
        if (randomInt(2)) {
            int v = neighbor(order[q], 0, order[q + 1]);
            if (!v) continue;
            z = position[v] - 1;
        } else {
            int v = neighbor(order[p + 1], 1, order[p]);
            if (!v) continue;
            z = position[v];
        }

        if (p < q) {
            if (z < p) {
                move = {z, p, p, q};
                return true;
            }
            if (z > q) {
                move = {p, q, q, z};
                return true;
            }
        } else if (q < z && z < p) {
            move = {q, z, z, p};
            return true;
        }
    }
    return false;
}

/** 用两组交叉切点构造四边交换，尽量保留块内的优质连接。 */
inline bool guidedBridge(int i, int j, Move &move) {
    int l = min(i, j - 1), r = max(i, j - 1);
    if (r - l < 2) return false;

    for (int attempt = 0; attempt < 3; ++attempt) {
        int middle = l + 1 + randomInt(r - l - 1);
        int outside;

        if (randomInt(2)) {
            int v = neighbor(order[middle], 0, order[middle + 1]);
            if (!v) continue;
            outside = position[v] - 1;
        } else {
            int v = neighbor(order[middle + 1], 1, order[middle]);
            if (!v) continue;
            outside = position[v];
        }

        if (outside < l) {
            move = {outside, l, middle, r};
            return true;
        }
        if (outside > r) {
            move = {l, middle, r, outside};
            return true;
        }
    }
    return false;
}

/** 用插入、等长交换、三切点或四切点操作尝试连接优质有向边。 */
inline bool guidedMove(Move &move) {
    int direction = randomInt(2);
    int u;
    if (randomInt(3) && !movable.empty())
        u = movable[randomInt(int(movable.size()))];
    else
        u = order[1 + randomInt(n)];

    int p = position[u];
    int v = neighbor(u, direction, order[p + (direction ? -1 : 1)]);
    if (!v) return false;

    int i = direction ? position[v] : p;
    int j = direction ? p : position[v];
    if (i == j || i + 1 == j) return false;

    int type = randomInt(100);
    if (type < 25 && guidedRotation(i, j, move)) return true;
    if (type >= 25 && type < 36 && guidedBridge(i, j, move)) return true;

    if (symmetricEdges && i + 1 < j && type >= 36 && type < 54) {
        if (randomInt(2)) move = {i, 0, 0, j, true};
        else move = {i - 1, 0, 0, j - 1, true};
        return true;
    }

    bool moveSecond = randomInt(2);
    int len = blockLength();

    if (type >= 67) {
        if (moveSecond) {
            int a = min(i + 1, j) - 1;
            int c = max(i + 1, j) - 1;
            int available = min(c - a, n - c);
            if (j < i) available = min(available, i - j);
            if (available <= 0) return false;

            len = min(len, available);
            move = {a, a + len, c, c + len};
        } else {
            int b = min(i, j - 1);
            int d = max(i, j - 1);
            int available = min(b, d - b);
            if (i > j) available = min(available, i - j);
            if (available <= 0) return false;

            len = min(len, available);
            move = {b - len, b, d - len, d};
        }
        return true;
    }

    if (moveSecond) {
        if (i < j) {
            len = min(len, n - j + 1);
            move = {i, j - 1, j - 1, j + len - 1};
        } else {
            len = min(len, i - j);
            move = {j - 1, j + len - 1, j + len - 1, i};
        }
    } else {
        if (i < j) {
            len = min(len, i);
            move = {i - len, i, i, j - 1};
        } else {
            len = min(len, i - j);
            move = {j - 1, i - len, i - len, i};
        }
    }
    return true;
}

/** 从任务实际可移动范围中采样，兼顾邻近微调和远距离交换。 */
inline bool randomMove(Move &move) {
    int u = movable[randomInt(int(movable.size()))];
    int p = position[u];
    int l = low[u], r = high[u];

    for (int v : pred[u]) l = max(l, position[v] + 1);
    for (int v : succ[u]) r = min(r, position[v] - 1);

    if (l >= r) return false;

    int mode = randomInt(100);
    if (mode < 46) {
        int radius;
        if (mode < 12) radius = 1 + randomInt(3);
        else if (mode < 31) radius = 3 + randomInt(10);
        else radius = 10 + randomInt(36);
        l = max(l, p - radius);
        r = min(r, p + radius);
    }

    int q = l + randomInt(r - l);
    if (q >= p) ++q;

    int i = min(p, q), j = max(p, q);
    int type = randomInt(100);

    if (type < (symmetricEdges ? 15 : 4)) {
        if (!symmetricEdges && j - i > 9)
            j = i + 1 + randomInt(9);
        move = {i - 1, 0, 0, j, true};
        return true;
    }

    int len = blockLength();

    if (type < 49) {
        int first = min({len, j - i, n - j + 1});
        int second = first;
        if (type >= 40 && randomInt(2))
            second = min(blockLength(), n - j + 1);

        move = {i - 1, i + first - 1, j - 1, j + second - 1};
    } else {
        len = min(len, n - j + 1);
        if (p == i)
            move = {i - 1, i + len - 1, i + len - 1, j + len - 1};
        else
            move = {i - 1, j - 1, j - 1, j + len - 1};
    }
    return true;
}

/** 检查翻转后的窗口，以及翻转区间中是否存在先后约束。 */
inline bool legalReverse(const Move &m) {
    if (unrestricted) return true;

    for (int k = m.a + 1; k <= m.d; ++k) {
        int u = order[k], target = m.a + m.d + 1 - k;
        if (target < low[u] || target > high[u]) return false;
        for (int v : pred[u])
            if (position[v] > m.a) return false;
    }
    return true;
}

/** 按三个块的位移检查窗口，仅检查相对次序发生变化的约束。 */
inline bool legal(const Move &m) {
    if (unrestricted) return true;
    if (m.reverse) return legalReverse(m);

    int a = m.a, b = m.b, c = m.c, d = m.d;
    int rightShift = d - b, leftShift = c - a;

    if (high[order[a + 1]] < a + 1 + rightShift ||
        low[order[d]] > d - leftShift)
        return false;

    if (b == c) {
        // 两块相邻时，只扫描较短一侧的约束即可。
        bool checkFirst = b - a <= d - c;

        for (int k = a + 1; k <= b; ++k) {
            int u = order[k];
            if (high[u] < k + rightShift) return false;

            if (checkFirst)
                for (int v : succ[u])
                    if (position[v] <= d) return false;
        }

        for (int k = c + 1; k <= d; ++k) {
            int u = order[k];
            if (low[u] > k - leftShift) return false;

            if (!checkFirst)
                for (int v : pred[u])
                    if (position[v] > a) return false;
        }
        return true;
    }

    for (int k = a + 1; k <= b; ++k) {
        int u = order[k];
        if (high[u] < k + rightShift) return false;
        for (int v : succ[u])
            if (position[v] <= d) return false;
    }

    for (int k = c + 1; k <= d; ++k) {
        int u = order[k];
        if (low[u] > k - leftShift) return false;
        for (int v : pred[u])
            if (position[v] > a) return false;
    }

    int middleShift = (d - c) - (b - a);
    if (middleShift > 0) {
        for (int k = b + 1; k <= c; ++k)
            if (high[order[k]] < k + middleShift) return false;
    } else if (middleShift < 0) {
        for (int k = b + 1; k <= c; ++k)
            if (low[order[k]] > k + middleShift) return false;
    }
    return true;
}

/** 累加一条新边与一条被删除边的收益和风险差。 */
inline void edgeDelta(Delta &delta, int u, int v, int x, int y) {
    delta.gain += synergy[u][v] - synergy[x][y];
    delta.danger += risk[u][v] - risk[x][y];
}

/** 利用块输出和与单价和计算精确的交叉费用变化。 */
inline Delta difference(const Move &m) {
    Delta delta;
    int a = m.a, b = m.b, c = m.c, d = m.d;

    if (m.reverse) {
        edgeDelta(delta, order[a], order[d], order[a], order[a + 1]);
        edgeDelta(delta, order[a + 1], order[d + 1], order[d], order[d + 1]);

        for (int k = a + 1; k <= d; ++k) {
            int u = order[k];
            i64 newBefore = prefixOutput[d] - prefixOutput[k];
            i64 oldBefore = prefixOutput[k - 1] - prefixOutput[a];
            delta.cost += (newBefore - oldBefore) * price[u];

            if (k < d)
                edgeDelta(delta, order[k + 1], u, u, order[k + 1]);
        }
        return delta;
    }

    i64 ob = prefixOutput[b] - prefixOutput[a];
    i64 oc = prefixOutput[c] - prefixOutput[b];
    i64 od = prefixOutput[d] - prefixOutput[c];
    i64 pb = prefixPrice[b] - prefixPrice[a];
    i64 pc = prefixPrice[c] - prefixPrice[b];
    i64 pd = prefixPrice[d] - prefixPrice[c];

    // 每对相对次序交换的块贡献 O_后 P_前 - O_前 P_后。
    delta.cost = od * (pb + pc) + oc * pb
               - ob * (pc + pd) - oc * pd;

    edgeDelta(delta, order[a], order[c + 1], order[a], order[a + 1]);
    edgeDelta(delta, order[b], order[d + 1], order[d], order[d + 1]);

    if (b == c) {
        edgeDelta(delta, order[d], order[a + 1], order[b], order[b + 1]);
    } else {
        edgeDelta(delta, order[d], order[b + 1], order[b], order[b + 1]);
        edgeDelta(delta, order[c], order[a + 1], order[c], order[c + 1]);
    }
    return delta;
}

/** 执行已接受的块操作，并仅刷新受影响的连续区间。 */
inline void apply(const Move &m, const Delta &delta) {
    int a = m.a, b = m.b, c = m.c, d = m.d;

    if (m.reverse) {
        reverse(order + a + 1, order + d + 1);
    } else if (b - a == d - c) {
        swap_ranges(order + a + 1, order + b + 1, order + c + 1);
    } else if (b == c) {
        rotate(order + a + 1, order + b + 1, order + d + 1);
    } else {
        int buffer[N];
        int length = 0;

        for (int k = c + 1; k <= d; ++k)
            buffer[length++] = order[k];
        for (int k = b + 1; k <= c; ++k)
            buffer[length++] = order[k];
        for (int k = a + 1; k <= b; ++k)
            buffer[length++] = order[k];

        memcpy(order + a + 1, buffer, sizeof(int) * length);
    }

    refresh(a + 1, d);
    current.cost += delta.cost;
    current.gain += delta.gain;
    current.danger += delta.danger;
    record();
}

double temperatureHint = 0;
double penaltyHint = 0.6;

/** 用原始对数目标和自适应超预算罚项计算退火增量。 */
inline double energyChange(const Delta &delta, double penalty) {
    double change = 0;
    if (delta.gain) {
        double oldGain = quality + current.gain;
        double newGain = oldGain + delta.gain;
        change = log(max(1e-12, newGain) / max(1e-12, oldGain));
    }

    double costChange = double(delta.cost);
    i64 oldExcess = max(0LL, current.cost - budget);
    i64 newExcess = max(0LL, current.cost + delta.cost - budget);

    costChange += penalty * double(newExcess - oldExcess);
    return scale * (change - 0.000002 * delta.danger
                   - inverseBudget * costChange);
}

/** 多邻域模拟退火，按实际劣化接受率校温，并在末段恢复可行最优解。 */
void anneal(double endTime, bool costOnly, int heat) {
    if (movable.empty()) return;

    double begin = elapsed();
    double duration = endTime - begin;
    if (duration <= 0) return;

    double temperature;
    if (costOnly) {
        temperature = 2.8;
    } else if (heat == 0 || temperatureHint <= 0) {
        temperature = max(0.03, edgeDeviation * 0.60);
    } else {
        double multiplier = heat == 1 ? 1.45 : (heat == 2 ? 1.0 : 0.68);
        temperature = temperatureHint * multiplier;
    }

    double startTarget = costOnly ? 0.105 :
        (heat == 0 ? 0.073 : heat == 1 ? 0.022 :
         heat == 2 ? 0.0075 : 0.0028);

    double endTarget = costOnly ? 0.002 :
        min(0.003, 0.0006 + 0.55 / max(1, n));

    double penalty = max(0.08, penaltyHint);
    double freezeTemperature = temperature;
    double learnedSum = 0;
    int learnedCount = 0;
    int downhill = 0, downhillAccepted = 0;
    int observed = 0, over = 0;
    double lastTune = 0;
    bool finalStage = false;
    bool frozen = false;

    for (;;) {
        double now = elapsed();
        if (now >= endTime) break;
        double progress = (now - begin) / duration;

        if (progress >= 0.74 && !frozen) {
            frozen = true;
            freezeTemperature = temperature;
        }

        if (frozen) {
            double fraction = (progress - 0.74) / 0.26;
            temperature = freezeTemperature * exp(-3.3 * fraction);
            if (progress > 0.972) temperature = 0;
        }

        if (!finalStage && progress >= 0.89) {
            finalStage = true;
            if (costOnly) {
                restore(cheapest);
            } else if (best.cost != INF_COST) {
                restore(best);
            }
        }

        int guidedRate = costOnly ? 0 : min(72, int(43 + 28 * progress));
        if (n < 25) guidedRate /= 2;

        for (int iteration = 0; iteration < 2048; ++iteration) {
            if (!(iteration & 15)) {
                ++observed;
                over += current.cost > budget;
            }

            Move move;
            bool made = false;
            if (guidedRate && randomInt(100) < guidedRate)
                made = guidedMove(move);

            if (!made && !randomMove(move)) continue;
            if (!legal(move)) continue;

            Delta delta = difference(move);
            if (finalStage && !costOnly && current.cost + delta.cost > budget)
                continue;

            double change = costOnly
                ? -double(delta.cost) / costUnit
                : energyChange(delta, penalty);

            if (change < -1e-11) {
                ++downhill;
                if (temperature <= 0 ||
                    -change > temperature * exponentialTable[random32() & 65535])
                    continue;
                ++downhillAccepted;
            } else if (change < 1e-11 && randomInt(3) == 0) {
                continue;
            }

            apply(move, delta);
            if (costOnly && current.cost <= budget) return;
        }

        if (!frozen && (downhill >= 1700 ||
            (progress - lastTune > 0.017 && downhill >= 100))) {
            double fraction = min(1.0, progress / 0.74);
            double target = startTarget * pow(endTarget / startTarget, fraction);
            double actual = (downhillAccepted + 0.18) / (downhill + 1.0);
            double adjust = clamp(0.21 * log(target / actual), -0.235, 0.235);

            temperature *= exp(adjust);
            temperature = clamp(temperature, 1e-8, 1e8);

            if (!costOnly && progress > 0.44 && progress < 0.69) {
                learnedSum += log(max(1e-8, temperature));
                ++learnedCount;
            }

            downhill = downhillAccepted = 0;
            lastTune = progress;
        }

        if (!costOnly && !finalStage && observed >= 384) {
            double rate = double(over) / observed;
            if (rate > 0.28)
                penalty = min(1e8, penalty * 1.23 + 0.10);
            else if (rate < 0.025)
                penalty = max(0.01, penalty * 0.90);

            if (progress > 0.78 && current.cost > budget)
                penalty = min(1e8, penalty * 1.40 + 0.25);

            observed = over = 0;
        }
    }

    if (!costOnly && learnedCount) {
        double learned = exp(learnedSum / learnedCount);
        if (temperatureHint <= 0 || heat == 0)
            temperatureHint = learned;
        else
            temperatureHint = 0.75 * temperatureHint + 0.25 * learned;
    }

    if (!costOnly)
        penaltyHint = clamp(penalty, 0.05, 10000.0);
}

// 联合重插的状态由固定前缀长度、已插入集合和最后任务组成。
double dp[DP_SIZE];
unsigned char parentLast[DP_SIZE];
u32 reachable[DP_SIZE];
int subsetOutput[1 << MAXK];
unsigned char subsetSize[1 << MAXK];

/** 选择一组待重插任务，混合弱连接、局部连续块和候选邻居。 */
void chooseRemoved(int k, int *removed) {
    bool used[N]{};
    int mode = randomInt(5);
    int first = 1 + randomInt(n);

    if (mode == 0) first = 1 + randomInt(n - k + 1);

    for (int t = 0; t < k; ++t) {
        int chosen = 0;

        if (mode == 0) {
            chosen = order[first + t];
        } else if (mode == 1 && t) {
            int base = removed[randomInt(t)];
            for (int attempt = 0; attempt < 6; ++attempt) {
                int v = neighbor(base, randomInt(2));
                if (v && !used[v]) {
                    chosen = v;
                    break;
                }
            }
        } else if (mode == 2 && t) {
            for (int attempt = 0; attempt < 8; ++attempt) {
                int p = clamp(first + randomInt(2 * k + 1) - k, 1, n);
                if (!used[order[p]]) {
                    chosen = order[p];
                    break;
                }
            }
        }

        if (!chosen) {
            int trials = mode == 4 ? 1 : 5;
            double worst = 1e100;

            for (int attempt = 0; attempt < trials; ++attempt) {
                int p = 1 + randomInt(n);
                int u = order[p];
                if (used[u]) continue;

                double w = edgeWeight(order[p - 1], u)
                         + edgeWeight(u, order[p + 1])
                         + edgeDeviation * 0.25 * randomReal();

                if (low[u] == high[u]) w += 3 * edgeDeviation;
                if (w < worst) {
                    worst = w;
                    chosen = u;
                }
            }
        }

        if (!chosen) {
            int p = randomInt(n);
            while (used[order[p + 1]]) p = (p + 1) % n;
            chosen = order[p + 1];
        }

        removed[t] = chosen;
        used[chosen] = true;
    }
}

/**
 * 固定未选任务的相对次序，精确枚举选中任务的所有排列及插入位置。
 * 已执行集合决定输入长度，因此同一状态只需保留最优线性化目标。
 */
bool insertionDP(const int *removed, int k, bool costOnly,
                 double costMultiplier, double endTime) {
    int fixed[N]{}, fixedIndex[N]{}, selectedIndex[N];
    fill(selectedIndex, selectedIndex + N, -1);

    for (int t = 0; t < k; ++t)
        selectedIndex[removed[t]] = t;

    int m = 0;
    int fixedOutput[N]{};

    for (int p = 1; p <= n; ++p) {
        int u = order[p];
        if (selectedIndex[u] >= 0) continue;
        fixed[++m] = u;
        fixedIndex[u] = m;
        fixedOutput[m] = fixedOutput[m - 1] + output[u];
    }

    int masks = 1 << k;
    int width = k + 1;
    int states = (m + 1) * masks;
    if (i64(states) * width > DP_SIZE) return false;

    memset(reachable, 0, sizeof(u32) * states);

    u32 required[N]{};
    int requiredFixed[N]{};

    for (int u = 1; u <= n; ++u) {
        for (int v : pred[u]) {
            int index = selectedIndex[v];
            if (index >= 0)
                required[u] |= 1u << index;
            else
                requiredFixed[u] = max(requiredFixed[u], fixedIndex[v]);
        }
    }

    subsetOutput[0] = subsetSize[0] = 0;
    for (int mask = 1; mask < masks; ++mask) {
        int bit = countr_zero(u32(mask));
        int previous = mask & (mask - 1);

        subsetOutput[mask] = subsetOutput[previous] + output[removed[bit]];
        subsetSize[mask] = static_cast<unsigned char>(subsetSize[previous] + 1);
    }

    double factor = max(0.001, (quality + current.gain) * 0.001);
    double costFactor = costOnly ? 1.0 :
        costMultiplier * factor * inverseBudget;

    dp[0] = 0;
    reachable[0] = 1;

    int lastTask[MAXK + 1], nextTask[MAXK + 1];
    double reward[MAXK + 1][MAXK + 1];

    for (int j = 1; j <= k; ++j)
        lastTask[j] = nextTask[j] = removed[j - 1];

    for (int i = 0; i <= m; ++i) {
        lastTask[0] = fixed[i];
        nextTask[0] = fixed[i + 1];

        for (int j = 0; j <= k; ++j) {
            for (int h = 0; h <= k; ++h) {
                int u = lastTask[h], v = nextTask[j];
                reward[j][h] = costOnly ? 0.0 :
                    0.001 * synergy[u][v] - 0.000002 * factor * risk[u][v];
            }
        }

        for (int mask = 0; mask < masks; ++mask) {
            int state = i * masks + mask;

            if (!(state & 2047) && elapsed() >= endTime)
                return false;

            u32 previousLast = reachable[state];
            if (!previousLast) continue;

            int newPosition = i + subsetSize[mask] + 1;
            i64 before = fixedOutput[i] + subsetOutput[mask];
            int base = state * width;

            u32 choices = u32(masks - 1) ^ u32(mask);
            if (i < m) choices |= 1u << k;

            while (choices) {
                int bit = countr_zero(choices);
                choices &= choices - 1;

                int j = bit == k ? 0 : bit + 1;
                int v = nextTask[j];

                if (newPosition < low[v] || newPosition > high[v] ||
                    requiredFixed[v] > i || (required[v] & ~u32(mask)))
                    continue;

                double maximum = NEG;
                int parent = 0;

                for (u32 possible = previousLast; possible; possible &= possible - 1) {
                    int h = countr_zero(possible);
                    double value = dp[base + h] + reward[j][h];

                    if (value > maximum) {
                        maximum = value;
                        parent = h;
                    }
                }

                int nextState = bit == k ? state + masks : state + (1 << bit);
                int index = nextState * width + j;

                // 每个目标状态及其末任务唯一确定前一个集合状态。
                dp[index] = maximum - costFactor * double(before * price[v]);
                parentLast[index] = static_cast<unsigned char>(parent);
                reachable[nextState] |= 1u << j;
            }
        }
    }

    int state = states - 1;
    if (!reachable[state]) return false;

    double maximum = NEG;
    int last = 0;

    for (u32 possible = reachable[state]; possible; possible &= possible - 1) {
        int h = countr_zero(possible);
        if (dp[state * width + h] > maximum) {
            maximum = dp[state * width + h];
            last = h;
        }
    }

    int i = m, mask = masks - 1;
    for (int p = n; p >= 1; --p) {
        int index = (i * masks + mask) * width + last;
        int parent = parentLast[index];

        if (last == 0) {
            order[p] = fixed[i--];
        } else {
            order[p] = removed[last - 1];
            mask ^= 1 << (last - 1);
        }

        last = parent;
    }

    evaluateCurrent();
    return true;
}

/** 重复大邻域联合重插，并用不同费用乘子探索预算边界。 */
void improveDP(double endTime, bool costOnly) {
    int k = min(n, 12);
    while (k > 1 && i64(n - k + 1) * (1 << k) * (k + 1) > 420000)
        --k;

    int removed[MAXK];
    int iteration = 0;

    while (elapsed() + 0.15 < endTime) {
        if (costOnly)
            restore(cheapest);
        else if (best.cost != INF_COST)
            restore(best);
        else
            return;

        int size = k;
        if (size > 5 && randomInt(4) == 0) --size;
        chooseRemoved(size, removed);

        double multiplier = 1.0;
        if (!costOnly && current.cost > double(budget) * 0.965) {
            if (iteration % 3 == 1) multiplier += penaltyHint;
            if (iteration % 3 == 2) multiplier += 0.5 + 6.0 * randomReal();
        }

        if (!insertionDP(removed, size, costOnly, multiplier, endTime))
            break;

        if (costOnly && best.cost != INF_COST) break;

        if (!costOnly && current.cost > budget && elapsed() + 0.2 < endTime) {
            restore(best);
            double larger = max(2.5, multiplier * 2.2);
            if (!insertionDP(removed, size, false, larger, endTime))
                break;
        }
        ++iteration;
    }
}

/** 小规模时进行完整子集动态规划，并迭代更新对数目标的切线。 */
bool solveSmall(double endTime) {
    if (n > MAXK) return false;

    int removed[MAXK];
    for (int i = 0; i < n; ++i) removed[i] = i + 1;

    if (best.cost == INF_COST) {
        restore(cheapest);
        if (!insertionDP(removed, n, true, 1, endTime)) return false;
    }
    if (best.cost == INF_COST) return false;

    double lower = 1.0, upper = 0;
    double multiplier = 1.0;

    for (int iteration = 0; iteration < 16 && elapsed() < endTime; ++iteration) {
        restore(best);
        int oldGain = current.gain;

        if (!insertionDP(removed, n, false, multiplier, endTime))
            return false;

        if (current.cost <= budget) {
            // 对数函数的切线提供全局上界，同收益时达到该上界。
            if (multiplier == 1.0 && current.gain == oldGain &&
                quality + oldGain > 0)
                return true;

            if (multiplier == 1.0) continue;
            upper = multiplier;
        } else {
            lower = multiplier;
        }

        if (upper > 0)
            multiplier = 0.5 * (lower + upper);
        else
            multiplier = lower * 2.0;
    }
    return false;
}

/** 独立复核编号、窗口、先后约束和总费用，避免增量状态影响输出。 */
bool validate(const Plan &plan, bool requireBudget) {
    if (plan.cost == INF_COST) return false;

    int where[N]{};
    i64 length = initialLength, cost = 0;

    for (int p = 1; p <= n; ++p) {
        int u = plan.a[p];
        if (u < 1 || u > n || where[u]) return false;
        if (p < low[u] || p > high[u]) return false;

        where[u] = p;
        cost += length * price[u] + i64(output[u]) * outputPrice[u];
        length += output[u];
    }

    for (int u = 1; u <= n; ++u)
        for (int v : succ[u])
            if (where[u] >= where[v]) return false;

    return !requireBudget || cost <= budget;
}

/** 先取得时间窗可行解，必要时专门降低费用，再进行多轮退火和重插。 */
void solve() {
    prepareGraph();
    prepareCandidates();

    for (int iteration = 0; iteration < 20; ++iteration) {
        construct(iteration);
        if (iteration >= 3 && elapsed() > deadline * 0.08) break;
    }

    greedyBest = best;

    if (movable.empty() || n == 1) return;

    if (n <= MAXK) {
        double smallEnd = min(deadline, elapsed() + 0.22 * max(0.0, deadline - elapsed()));
        if (solveSmall(smallEnd)) return;
    }

    // 费用可行性优先，找到首个预算内排列后立即转向原目标。
    int repairRound = 0;
    while (best.cost == INF_COST && elapsed() < deadline) {
        restore(cheapest);

        double now = elapsed();
        double duration = min(500.0, 95.0 + 0.55 * n);
        double end = min(deadline, now + duration);
        double annealEnd = now + (end - now) * 0.87;

        anneal(annealEnd, true, repairRound % 3);
        if (best.cost == INF_COST && elapsed() < end)
            improveDP(end, true);

        ++repairRound;
    }

    if (best.cost == INF_COST || elapsed() >= deadline) return;

    double remaining = deadline - elapsed();
    double difficulty = 0.6 * n + 2.0 * sqrt(max(1.0, totalWidth));
    int rounds = clamp(2 + int(2850.0 / max(1.0, difficulty)), 4, 28);

    if (remaining < 500) rounds = min(rounds, 3);

    double begin = elapsed();
    double weights = rounds + 1.25;
    double accumulated = 0;

    for (int round = 0; round < rounds; ++round) {
        double now = elapsed();
        if (now >= deadline) break;

        accumulated += round == 0 ? 2.25 : 1.0;
        double end = min(deadline, begin + remaining * accumulated / weights);
        if (end <= now) continue;

        int heat;
        if (round == 0) {
            heat = 0;
            restore(best);
        } else if (round == rounds - 1) {
            heat = 3;
            restore(best);
        } else if (round % 5 == 3) {
            heat = 0;
            if (greedyBest.cost != INF_COST && randomInt(2))
                restore(greedyBest);
            else
                restore(cheapest);
        } else {
            heat = round % 3 == 1 ? 1 : 2;
            restore(best);
        }

        double dpFraction = n <= 40 ? 0.12 : 0.065;
        if (round == rounds - 1) dpFraction = 0.10;

        double annealEnd = end - (end - now) * dpFraction;
        anneal(annealEnd, false, heat);

        if (elapsed() < end)
            improveDP(end, false);
    }

    if (elapsed() + 0.5 < deadline) {
        restore(best);
        anneal(deadline, false, 3);
    }
}

/** 从启动开始计时，最终只输出经过独立检查的最佳排列。 */
int run() {
    startTime = Clock::now();
    deadline = max(1.0, double(SEARCH_MS) - 6.0);

    readInput();

    if (n == 1) {
        puts("1");
        return 0;
    }

    solve();

    const Plan *answer = &best;

    if (!validate(best, true)) {
        if (validate(greedyBest, true))
            answer = &greedyBest;
        else
            answer = &cheapest;
    }

    for (int p = 1; p <= n; ++p)
        printf("%d%c", answer->a[p], p == n ? '\n' : ' ');

    return 0;
}

} // namespace routing

int main() {
    return routing::run();
}