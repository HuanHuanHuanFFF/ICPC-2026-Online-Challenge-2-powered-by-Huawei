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

namespace Routing {

using namespace std;
using i64 = long long;
using u64 = uint64_t;
using Clock = chrono::steady_clock;

constexpr int N = 505;
constexpr int MAXK = 16;
constexpr int MASKS = 1 << MAXK;
constexpr double NEG = -1e100;

Clock::time_point started;
double deadline;
u64 randomState = 0x8b78952ca478bd31ULL;
double exponentialTable[16384];

// 从程序启动时刻计算已用毫秒数，输入时间也计入预算。
inline double elapsed() {
    return chrono::duration<double, milli>(Clock::now() - started).count();
}

// 使用 xorshift64* 产生随机数。
inline uint32_t random32() {
    randomState ^= randomState >> 12;
    randomState ^= randomState << 25;
    randomState ^= randomState >> 27;
    return uint32_t((randomState * 2685821657736338717ULL) >> 32);
}

// 通过乘法高位映射到 [0,n)。
inline int rnd(int n) {
    return int((u64(random32()) * unsigned(n)) >> 32);
}

// 生成均匀分布的实数。
inline double uniform() {
    return (random32() + 0.5) * (1.0 / 4294967296.0);
}

// 缓冲读取标准输入。
inline int nextChar() {
    static unsigned char buffer[1 << 16];
    static int index = 0, size = 0;
    if (index == size) {
        size = int(fread(buffer, 1, sizeof(buffer), stdin));
        index = 0;
        if (!size) return 0;
    }
    return buffer[index++];
}

// 实数统一转换为千分之一单位，避免累计舍入误差。
i64 readNumber(bool decimal = false) {
    int c = nextChar();
    while (c && c <= 32) c = nextChar();
    i64 x = 0;
    while (c >= '0' && c <= '9') {
        x = x * 10 + c - '0';
        c = nextChar();
    }
    if (decimal) {
        x *= 1000;
        if (c == '.') {
            int weight = 100;
            c = nextChar();
            while (c >= '0' && c <= '9') {
                x += (c - '0') * weight;
                weight /= 10;
                c = nextChar();
            }
        }
    }
    return x;
}

struct Edge {
    int gain = 0, risk = 0;
};

struct Route {
    int v[N]{};
    i64 cost = 0;
    int gain = 0, risk = 0;
    double value = NEG;
};

int n, initialLength, edgeCount;
i64 budget, fixedCost;
int quality, output[N], price[N], low[N], high[N];
Edge edges[N][N];

vector<int> pred[N], succ[N], outgoing[N], incoming[N];
bitset<N> ancestors[N], descendants[N];
int topo[N], rankSmith[N], flexible[N], flexibleCount;

Route cur, best, cheapest;
bool haveBest = false, haveCheap = false;
int pos[N], prefixO[N], prefixP[N], work[N];
Edge used[N];

double scale, riskWeight, costWeight, gainWeight;
double expectedGain, penalty = 1.0, temperature;
bool costOnly = false, probing = false;
vector<double> samples;

// 读取整个实例，同时分离与排列无关的费用。
void readInput() {
    n = int(readNumber());
    initialLength = int(readNumber());
    budget = readNumber();
    for (int i = 1; i <= n; ++i) {
        quality += int(readNumber(true));
        output[i] = int(readNumber());
        price[i] = int(readNumber());
        int q = int(readNumber());
        fixedCost += i64(initialLength) * price[i] + i64(q) * output[i];
    }
    for (int i = 1; i <= n; ++i)
        for (int j = 1; j <= n; ++j)
            edges[i][j].gain = int(readNumber(true));
    for (int i = 1; i <= n; ++i)
        for (int j = 1; j <= n; ++j)
            edges[i][j].risk = int(readNumber(true));

    edgeCount = int(readNumber());
    for (int i = 0; i < edgeCount; ++i) {
        int a = int(readNumber()), b = int(readNumber());
        succ[a].push_back(b);
        pred[b].push_back(a);
    }
    for (int i = 1; i <= n; ++i) {
        low[i] = int(readNumber());
        high[i] = int(readNumber());
    }
    scale = 125.0 * n;
    riskWeight = 0.000002 * scale;
    costWeight = scale / double(budget);
}

// 拓扑传播祖先和后继集合，再按可用位置数量收紧时间窗。
void prepareConstraints() {
    int deg[N]{}, head = 0, tail = 0;
    for (int i = 1; i <= n; ++i) {
        deg[i] = int(pred[i].size());
        if (!deg[i]) topo[tail++] = i;
    }
    while (head < tail) {
        int x = topo[head++];
        for (int y : succ[x]) {
            ancestors[y] |= ancestors[x];
            ancestors[y].set(x);
            if (--deg[y] == 0) topo[tail++] = y;
        }
    }
    for (int t = n - 1; t >= 0; --t) {
        int x = topo[t];
        for (int y : succ[x]) {
            descendants[x] |= descendants[y];
            descendants[x].set(y);
        }
    }

    int bounds[N];
    for (int t = 0; t < n; ++t) {
        int x = topo[t], count = 0;
        for (int y = 1; y <= n; ++y)
            if (ancestors[x][y]) bounds[count++] = low[y];
        sort(bounds, bounds + count);
        int last = 0;
        for (int i = 0; i < count; ++i)
            last = max(last + 1, bounds[i]);
        low[x] = max(low[x], last + 1);
    }
    for (int t = n - 1; t >= 0; --t) {
        int x = topo[t], count = 0;
        for (int y = 1; y <= n; ++y)
            if (descendants[x][y]) bounds[count++] = high[y];
        sort(bounds, bounds + count, greater<int>());
        int first = n + 1;
        for (int i = 0; i < count; ++i)
            first = min(first - 1, bounds[i]);
        high[x] = min(high[x], first - 1);
    }

    int ids[N];
    for (int i = 1; i <= n; ++i) {
        ids[i - 1] = i;
        if (low[i] < high[i]) flexible[flexibleCount++] = i;
    }
    sort(ids, ids + n, [](int a, int b) {
        i64 x = i64(output[a]) * price[b];
        i64 y = i64(output[b]) * price[a];
        return x != y ? x < y : a < b;
    });
    for (int i = 0; i < n; ++i) rankSmith[ids[i]] = i;
}

// 预估对数目标的收益边际，筛选可能相邻的优质有向边。
void prepareCandidates() {
    double sumMax = 0;
    for (int i = 1; i <= n; ++i) {
        int maximum = 0;
        for (int j = 1; j <= n; ++j)
            maximum = max(maximum, edges[i][j].gain);
        sumMax += maximum;
    }
    expectedGain = max(1.0, quality + sumMax * 0.88);
    auto merit = [](int a, int b) {
        Edge e = edges[a][b];
        return e.gain - expectedGain * 0.000002 * e.risk;
    };
    for (int i = 1; i <= n; ++i) {
        for (int j = 1; j <= n; ++j) {
            if (i == j || ancestors[i][j]) continue;
            if (low[i] >= high[j] || high[i] + 1 < low[j]) continue;
            if ((descendants[i] & ancestors[j]).any()) continue;
            outgoing[i].push_back(j);
            incoming[j].push_back(i);
        }
    }
    for (int i = 1; i <= n; ++i) {
        sort(outgoing[i].begin(), outgoing[i].end(), [&](int a, int b) {
            return merit(i, a) > merit(i, b);
        });
        sort(incoming[i].begin(), incoming[i].end(), [&](int a, int b) {
            return merit(a, i) > merit(b, i);
        });
    }
}

// 去掉固定分母后取对数，保持所有合法解的得分顺序。
inline double objective(const Route& route) {
    return scale * log(max(1e-8, double(route.gain)))
         - riskWeight * route.risk - costWeight * route.cost;
}

// 同时保留最低费用解和预算内最高分解。
inline void remember() {
    if (!haveCheap || cur.cost < cheapest.cost ||
        (cur.cost == cheapest.cost && cur.value > cheapest.value)) {
        cheapest = cur;
        haveCheap = true;
    }
    if (cur.cost <= budget && (!haveBest || cur.value > best.value)) {
        best = cur;
        haveBest = true;
    }
}

// 只重建被修改区间的反向位置、前缀和及相邻边。
inline void synchronize(int l, int r) {
    for (int i = l; i <= r; ++i) {
        int x = cur.v[i];
        pos[x] = i;
        prefixO[i] = prefixO[i - 1] + output[x];
        prefixP[i] = prefixP[i - 1] + price[x];
    }
    for (int i = l - 1; i <= r; ++i)
        used[i] = edges[cur.v[i]][cur.v[i + 1]];
}

// 从当前排列精确重算费用、收益和风险。
void rebuild() {
    synchronize(1, n);
    cur.cost = fixedCost;
    cur.gain = quality;
    cur.risk = 0;
    for (int i = 1; i <= n; ++i) {
        cur.cost += i64(prefixO[i - 1]) * price[cur.v[i]];
        cur.gain += used[i].gain;
        cur.risk += used[i].risk;
    }
    cur.value = objective(cur);
    gainWeight = scale / max(1e-8, double(cur.gain));
}

// 恢复已保存的排列及全部增量计算数据。
inline void restore(const Route& route) {
    cur = route;
    synchronize(1, n);
    gainWeight = scale / max(1e-8, double(cur.gain));
}

// 在最早饱和的截止期之前选择可执行任务，保证剩余时间窗仍可匹配。
// 正反两个方向分别结合 Smith 费用顺序、后继优先级和相邻收益构造初解。
bool construct(int trial) {
    bool reverse = trial & 1;
    int left[N], right[N], degree[N], count[N]{};
    bool taken[N]{};
    double priority[N];
    for (int x = 1; x <= n; ++x) {
        left[x] = reverse ? n + 1 - high[x] : low[x];
        right[x] = reverse ? n + 1 - low[x] : high[x];
        degree[x] = int(reverse ? succ[x].size() : pred[x].size());
        ++count[right[x]];
        priority[x] = double(reverse ? rankSmith[x] : n - rankSmith[x]) / n;
    }

    if (trial >= 2 && trial % 4 < 2) {
        for (int j = 0; j < n; ++j) {
            int x = topo[reverse ? j : n - 1 - j];
            const auto& children = reverse ? pred[x] : succ[x];
            double original = priority[x];
            for (int y : children)
                priority[x] = max(priority[x], 0.32 * original + 0.68 * priority[y]);
        }
    }

    double affinity = trial < 4 ? 0.0 : (trial % 3 == 0 ? 1.8 : 0.48);
    double noise = trial < 4 ? 0.0 : 0.04 + 0.18 * uniform();
    bool choice = false;
    int previous = 0;
    for (int t = 1; t <= n; ++t) {
        int limit = t, forced = 0;
        for (; limit <= n; ++limit) {
            forced += count[limit];
            if (forced == limit - t + 1) break;
        }
        int selected = 0, options = 0;
        double top = NEG;
        for (int x = 1; x <= n; ++x) {
            if (taken[x] || degree[x] || left[x] > t || right[x] > limit)
                continue;
            ++options;
            Edge e = reverse ? edges[x][previous] : edges[previous][x];
            double w = priority[x] + noise * uniform();
            w += affinity * (e.gain - 0.000002 * expectedGain * e.risk) / 100000.0;
            if (trial == 2 || trial == 3) w -= 4.0 * right[x] / n;
            if (w > top) {
                top = w;
                selected = x;
            }
        }
        if (!selected) return false;
        choice |= options > 1;
        int x = selected;
        taken[x] = true;
        cur.v[reverse ? n + 1 - t : t] = x;
        previous = x;
        --count[right[x]];
        for (int y : (reverse ? pred[x] : succ[x])) --degree[y];
    }
    rebuild();
    remember();
    return choice;
}

// 计算两个有序块的交叉费用，交换块时内部费用完全抵消。
inline i64 cross(i64 ox, i64 px, i64 oy, i64 py) {
    return ox * py - oy * px;
}

// 验证 X Y Z -> Z Y X 的窗口及跨块先后关系。
// 相邻两块只需从较短的一侧检查跨越的有向边。
inline bool legalExchange(int a, int b, int c, int d) {
    int shiftX = d - b, shiftZ = a - c;
    int shiftY = (d - c) - (b - a);
    for (int i = a + 1; i <= b; ++i)
        if (i + shiftX > high[cur.v[i]]) return false;
    for (int i = c + 1; i <= d; ++i)
        if (i + shiftZ < low[cur.v[i]]) return false;

    if (shiftY > 0) {
        for (int i = b + 1; i <= c; ++i)
            if (i + shiftY > high[cur.v[i]]) return false;
    } else if (shiftY < 0) {
        for (int i = b + 1; i <= c; ++i)
            if (i + shiftY < low[cur.v[i]]) return false;
    }
    if (!edgeCount) return true;

    if (b != c || b - a <= d - c) {
        for (int i = a + 1; i <= b; ++i)
            for (int y : succ[cur.v[i]])
                if (pos[y] > b && pos[y] <= d) return false;
    }
    if (b != c || b - a > d - c) {
        for (int i = c + 1; i <= d; ++i)
            for (int y : pred[cur.v[i]])
                if (pos[y] > a && pos[y] <= c) return false;
    }
    return true;
}

// 计算预算超额，仅对超过上限的部分增加搜索惩罚。
inline i64 excess(i64 cost) {
    return max<i64>(0, cost - budget);
}

// 统一处理插入、交换、三切口重连和四切口重连。
// 前缀和给出精确费用差，最多四条边发生变化。
// 利用对数函数的切线上界提前拒绝低质量候选，再做精确退火判定。
inline bool exchange(int a, int b, int c, int d) {
    if (high[cur.v[b]] < d || low[cur.v[c + 1]] > a + 1) return false;

    i64 ox = prefixO[b] - prefixO[a], px = prefixP[b] - prefixP[a];
    i64 oy = prefixO[c] - prefixO[b], py = prefixP[c] - prefixP[b];
    i64 oz = prefixO[d] - prefixO[c], pz = prefixP[d] - prefixP[c];

    i64 dc = cross(oz, pz, ox, px);
    if (b != c)
        dc += cross(oy, py, ox, px) + cross(oz, pz, oy, py);

    Edge e1 = edges[cur.v[a]][cur.v[c + 1]];
    Edge e2 = edges[cur.v[b]][cur.v[d + 1]];
    int dg = e1.gain + e2.gain - used[a].gain - used[d].gain;
    int dr = e1.risk + e2.risk - used[a].risk - used[d].risk;
    if (b == c) {
        Edge e = edges[cur.v[d]][cur.v[a + 1]];
        dg += e.gain - used[b].gain;
        dr += e.risk - used[b].risk;
    } else {
        Edge e3 = edges[cur.v[d]][cur.v[b + 1]];
        Edge e4 = edges[cur.v[c]][cur.v[a + 1]];
        dg += e3.gain + e4.gain - used[b].gain - used[c].gain;
        dr += e3.risk + e4.risk - used[b].risk - used[c].risk;
    }

    double delta = -costWeight * dc;
    if (!costOnly) {
        delta -= riskWeight * dr;
        if (!probing && (cur.cost > budget || cur.cost + dc > budget))
            delta -= costWeight * penalty *
                     (excess(cur.cost + dc) - excess(cur.cost));
    }

    if (probing) {
        if (!legalExchange(a, b, c, d)) return false;
        if (!costOnly && dg)
            delta += scale * log(max(1e-8, double(cur.gain + dg)) /
                                 max(1e-8, double(cur.gain)));
        if (abs(delta) > 1e-10) samples.push_back(abs(delta));
        return false;
    }

    double threshold = -temperature * exponentialTable[random32() & 16383];
    if (delta + (costOnly ? 0.0 : gainWeight * dg) < threshold) return false;
    if (!legalExchange(a, b, c, d)) return false;

    if (!costOnly && dg)
        delta += scale * log(max(1e-8, double(cur.gain + dg)) /
                             max(1e-8, double(cur.gain)));
    if (delta < threshold) return false;
    if (delta == 0 && (temperature == 0 || rnd(4))) return false;

    int* v = cur.v;
    int x = b - a, y = c - b, z = d - c;
    if (x == 1 && z == 1) {
        swap(v[b], v[d]);
    } else if (b == c && x == 1) {
        int t = v[b];
        memmove(v + b, v + b + 1, sizeof(int) * z);
        v[d] = t;
    } else if (b == c && z == 1) {
        int t = v[d];
        memmove(v + a + 2, v + a + 1, sizeof(int) * x);
        v[a + 1] = t;
    } else {
        memcpy(work, v + c + 1, sizeof(int) * z);
        memcpy(work + z, v + b + 1, sizeof(int) * y);
        memcpy(work + z + y, v + a + 1, sizeof(int) * x);
        memcpy(v + a + 1, work, sizeof(int) * (d - a));
    }

    cur.cost += dc;
    cur.gain += dg;
    cur.risk += dr;
    synchronize(a + 1, d);
    gainWeight = scale / max(1e-8, double(cur.gain));
    cur.value = objective(cur);
    remember();
    return true;
}

// 根据当前直接前驱或后继，确定单任务可移动的最远边界。
inline int mobility(int i, bool right) {
    int x = cur.v[i];
    if (right) {
        int limit = high[x];
        for (int y : succ[x]) limit = min(limit, pos[y] - 1);
        return limit - i;
    }
    int limit = low[x];
    for (int y : pred[x]) limit = max(limit, pos[y] + 1);
    return i - limit;
}

// 混合短距离与全范围采样，兼顾局部精修和跨区域迁移。
inline int distanceSample(int bound) {
    int type = rnd(8);
    if (type < 3) bound = min(bound, 6);
    else if (type < 5) bound = min(bound, 27);
    return 1 + rnd(bound);
}

// 块长以短块为主，保留少量大块移动。
inline int blockSize(int bound) {
    if (bound <= 1) return 1;
    if (rnd(7) == 0) return 1 + rnd(bound);
    return min(bound, 2 + int(countr_zero(random32() | (1u << 12))));
}

// 从高收益、低风险的候选邻居中分层采样。
inline int neighbor(const vector<int>& list) {
    if (list.empty()) return 0;
    int k = rnd(10);
    int limit = k < 4 ? 4 : (k < 8 ? 16 : 56);
    return list[rnd(min(limit, int(list.size())))];
}

// 指定一条希望建立的有向边，再补齐三切口或四切口重连。
inline void guidedMove() {
    int x = flexible[rnd(flexibleCount)];
    int i, j;
    if (random32() & 1) {
        int y = neighbor(outgoing[x]);
        if (!y) return;
        i = pos[x];
        j = pos[y] - 1;
    } else {
        int y = neighbor(incoming[x]);
        if (!y) return;
        i = pos[y];
        j = pos[x] - 1;
    }
    if (i == j) return;

    if (rnd(10) < 7) {
        int k = -1;
        if (j > 0 && rnd(5) == 0) {
            int z = neighbor(outgoing[cur.v[j]]);
            if (z) k = pos[z] - 1;
        }
        if (i < j) {
            if (k < 0 || (k >= i && k <= j)) {
                if (i > 0 && (j == n || (random32() & 1))) {
                    k = i - (rnd(3) ? 1 : blockSize(i));
                } else if (j < n) {
                    k = j + (rnd(3) ? 1 : blockSize(n - j));
                } else return;
            }
            if (k < i) exchange(k, i, i, j);
            else if (k > j) exchange(i, j, j, k);
        } else {
            if (i - j < 2) return;
            if (k <= j || k >= i) {
                int length = distanceSample(i - j - 1);
                k = (random32() & 1) ? j + length : i - length;
            }
            exchange(j, k, k, i);
        }
    } else {
        int a = min(i, j), c = max(i, j);
        if (a == 0 || (c < n && (random32() & 1))) {
            if (c >= n) return;
            int xlen = rnd(3) ? 1 : blockSize(c - a);
            int zlen = rnd(3) ? 1 : blockSize(n - c);
            exchange(a, a + xlen, c, c + zlen);
        } else {
            int xlen = rnd(3) ? 1 : blockSize(a);
            int zlen = rnd(3) ? 1 : blockSize(c - a);
            exchange(a - xlen, a, c - zlen, c);
        }
    }
}

// 在可移动任务附近抽取单点交换、插入、块旋转及非相邻块交换。
inline void propose() {
    int type = rnd(100);
    if (!costOnly && type < 27) {
        guidedMove();
        return;
    }
    int i = pos[flexible[rnd(flexibleCount)]];
    bool right = random32() & 1;
    int limit = mobility(i, right);
    if (limit <= 0) {
        right = !right;
        limit = mobility(i, right);
        if (limit <= 0) return;
    }

    int distance = distanceSample(limit);
    int a, b, c, d;
    if (type < 48) {
        int j = right ? i + distance : i - distance;
        int l = min(i, j), r = max(i, j);
        exchange(l - 1, l, r - 1, r);
        return;
    }

    if (right) {
        b = i;
        d = i + distance;
        int x = type < 69 ? 1 : blockSize(i);
        a = b - x;
        c = b;
        if (type >= 85) {
            int z = rnd(3) == 0 ? 1 : blockSize(distance);
            if (rnd(3) == 0) z = min(x, distance);
            c = d - z;
            if (rnd(4) == 0) a = b - 1;
        }
    } else {
        a = i - distance - 1;
        c = i - 1;
        int z = type < 69 ? 1 : blockSize(n - i + 1);
        d = c + z;
        b = c;
        if (type >= 85) {
            int x = rnd(3) == 0 ? 1 : blockSize(distance);
            if (rnd(3) == 0) x = min(z, distance);
            b = a + x;
            if (rnd(4) == 0) d = c + 1;
        }
    }
    exchange(a, b, c, d);
}

// 从真实可行的局部变化中估计典型损失，适应不同数据尺度。
double calibrate() {
    samples.clear();
    probing = true;
    for (int distance = 1; distance <= min(n - 1, 9); ++distance) {
        for (int i = 1; i + distance <= n; ++i) {
            int j = i + distance;
            exchange(i - 1, i, j - 1, j);
            if (distance > 1) {
                exchange(i - 1, i, i, j);
                exchange(i - 1, j - 1, j - 1, j);
            }
        }
    }
    probing = false;
    if (samples.empty()) return costOnly ? 0.1 : 50.0;
    auto middle = samples.begin() + samples.size() / 2;
    nth_element(samples.begin(), middle, samples.end());
    return max(1e-10, *middle);
}

double dp[MASKS][MAXK];
signed char parent[MASKS][MAXK], bestLast[MASKS];
int maskOutput[MASKS], maskLength[MASKS];

// 用子集动态规划精确优化一个线性化邻域。
// 连续模式允许不同长度的块任意重排；稀疏模式保留选中位置之间的固定任务。
// 状态记录已放置的块集合及末块，集合决定累计输出长度和下一位置。
// 最终用原始非线性目标复核，避免线性化误差损害当前解。
void optimizeWindow(double stop, bool exactSmall = false) {
    int m = exactSmall ? n : min(n, 10 + rnd(3));
    if (m < 2 || m > MAXK) return;

    bool sparse = !exactSmall && n > m && rnd(10) < 4;
    int first[MAXK], last[MAXK];
    int span = m;
    if (n > m && !exactSmall) {
        if (sparse) span += rnd(min(n - m, 5 * m) + 1);
        else if (rnd(3) == 0) span += rnd(min(n - m, 2 * m) + 1);
    }
    int origin = 1 + rnd(n - span + 1);

    if (sparse) {
        int choices[N];
        for (int i = 0; i < span; ++i) choices[i] = origin + i;
        for (int i = 0; i < m; ++i)
            swap(choices[i], choices[i + rnd(span - i)]);
        sort(choices, choices + m);
        for (int i = 0; i < m; ++i) first[i] = last[i] = choices[i];
    } else {
        int lengths[MAXK];
        fill(lengths, lengths + m, 1);
        for (int i = m; i < span; ++i) ++lengths[rnd(m)];
        int p = origin;
        for (int i = 0; i < m; ++i) {
            first[i] = p;
            p += lengths[i];
            last[i] = p - 1;
        }
    }

    int owner[N];
    fill(owner, owner + n + 2, -1);
    for (int i = 0; i < m; ++i)
        for (int p = first[i]; p <= last[i]; ++p)
            owner[p] = i;

    int required[MAXK]{}, earliest[MAXK], latest[MAXK];
    int len[MAXK], out[MAXK], pay[MAXK], head[MAXK], tail[MAXK];
    int gapP[MAXK]{}, gapLength[MAXK + 1]{}, gapOutput[MAXK + 1]{};
    for (int i = 0; i < m; ++i) {
        earliest[i] = 1;
        latest[i] = n;
        len[i] = last[i] - first[i] + 1;
        out[i] = prefixO[last[i]] - prefixO[first[i] - 1];
        pay[i] = prefixP[last[i]] - prefixP[first[i] - 1];
        head[i] = cur.v[first[i]];
        tail[i] = cur.v[last[i]];

        for (int p = first[i]; p <= last[i]; ++p) {
            int x = cur.v[p], offset = p - first[i];
            earliest[i] = max(earliest[i], low[x] - offset);
            latest[i] = min(latest[i], high[x] - offset);
            for (int y : pred[x]) {
                int k = owner[pos[y]];
                if (k < 0) earliest[i] = max(earliest[i], pos[y] + 1 - offset);
                else if (k != i) required[i] |= 1 << k;
            }
            for (int y : succ[x])
                if (owner[pos[y]] < 0)
                    latest[i] = min(latest[i], pos[y] - 1 - offset);
        }
        if (i + 1 < m) {
            int l = last[i], r = first[i + 1] - 1;
            gapP[i] = prefixP[r] - prefixP[l];
            gapLength[i + 1] = gapLength[i] + r - l;
            gapOutput[i + 1] = gapOutput[i] + prefixO[r] - prefixO[l];
        }
    }

    double cw = costWeight;
    if (!costOnly && (cur.cost > budget ||
        (cur.cost > budget * 0.985 && rnd(3) == 0)))
        cw *= 1 + penalty * (cur.cost > budget ? 1.0 : uniform());

    auto link = [](int x, int y) {
        if (costOnly) return 0.0;
        Edge e = edges[x][y];
        return gainWeight * e.gain - riskWeight * e.risk;
    };

    double connection[MAXK][MAXK];
    for (int i = 0; i < m; ++i)
        for (int j = 0; j < m; ++j)
            connection[i][j] = link(tail[i], head[j]);

    int full = (1 << m) - 1;
    bestLast[0] = -1;
    maskOutput[0] = maskLength[0] = 0;
    for (int mask = 1; mask <= full; ++mask) {
        if ((mask & 255) == 0 && elapsed() >= stop) return;
        int bit = countr_zero(unsigned(mask));
        int rest = mask & (mask - 1);
        maskOutput[mask] = maskOutput[rest] + out[bit];
        maskLength[mask] = maskLength[rest] + len[bit];
        int slot = popcount(unsigned(mask)) - 1;
        int endPosition = first[0] + maskLength[mask] + gapLength[slot];
        double maximum = NEG;
        bestLast[mask] = -1;

        for (int bits = mask; bits; bits &= bits - 1) {
            int j = countr_zero(unsigned(bits));
            int pre = mask ^ (1 << j);
            dp[mask][j] = NEG;
            int start = endPosition - len[j];
            if (start < earliest[j] || start > latest[j]) continue;
            if ((required[j] & pre) != required[j]) continue;

            int previous = -1;
            double value = NEG;
            if (!pre) {
                value = link(cur.v[first[0] - 1], head[j]);
            } else if (bestLast[pre] < 0) {
                continue;
            } else if (gapP[slot - 1]) {
                previous = bestLast[pre];
                value = dp[pre][previous] + link(cur.v[first[slot] - 1], head[j]);
            } else {
                for (int candidates = pre; candidates; candidates &= candidates - 1) {
                    int i = countr_zero(unsigned(candidates));
                    double w = dp[pre][i] + connection[i][j];
                    if (w > value) {
                        value = w;
                        previous = i;
                    }
                }
            }
            if (value <= NEG / 2) continue;

            value -= cw * (double(maskOutput[pre] + gapOutput[slot]) * pay[j]
                         + double(maskOutput[mask]) * gapP[slot]);
            if (gapP[slot]) value += link(tail[j], cur.v[last[slot] + 1]);
            if (mask == full) value += link(tail[j], cur.v[last[m - 1] + 1]);
            dp[mask][j] = value;
            parent[mask][j] = static_cast<signed char>(previous);
            if (value > maximum) {
                maximum = value;
                bestLast[mask] = static_cast<signed char>(j);
            }
        }
    }

    if (bestLast[full] < 0) return;
    int order[MAXK], mask = full, at = bestLast[full];
    bool changed = false;
    for (int i = m - 1; i >= 0; --i) {
        order[i] = at;
        changed |= at != i;
        int next = parent[mask][at];
        mask ^= 1 << at;
        at = next;
    }
    if (!changed) return;

    Route old = cur;
    int p = first[0];
    for (int i = 0; i < m; ++i) {
        int j = order[i];
        if (sparse) p = first[i];
        memcpy(cur.v + p, old.v + first[j], len[j] * sizeof(int));
        p += len[j];
    }
    rebuild();
    remember();
    double improvement = costOnly ? costWeight * (old.cost - cur.cost)
        : cur.value - old.value - penalty * costWeight *
          (excess(cur.cost) - excess(old.cost));
    if (improvement < -1e-8) restore(old);
}

// 枚举短距离到长距离的交换与插入，用零温度完成局部精修。
void polish(double stop) {
    temperature = 0;
    for (int distance = 1; distance < n; ++distance) {
        if (elapsed() >= stop) return;
        for (int i = 1, j = i + distance; j <= n; ++i, ++j) {
            exchange(i - 1, i, j - 1, j);
            if (distance > 1) {
                exchange(i - 1, i, i, j);
                exchange(i - 1, j - 1, j - 1, j);
            }
            if (distance > 3 && distance <= 48) {
                exchange(i - 1, i + 1, i + 1, j);
                exchange(i - 1, j - 2, j - 2, j);
                exchange(i - 1, i + 1, j - 2, j);
            }
        }
    }
}

// 对高价值有向边枚举第三个切口，搜索较远的有利块旋转。
void guidedPolish(double stop) {
    temperature = 0;
    int offset = rnd(n);
    for (int t = 0; t < n; ++t) {
        if (elapsed() >= stop) return;
        int x = 1 + (t + offset) % n;
        int count = min(8, int(outgoing[x].size()));
        for (int h = 0; h < count; ++h) {
            int y = outgoing[x][h];
            int i = pos[x], j = pos[y] - 1;
            if (i == j) continue;
            if (i < j) {
                bool done = false;
                for (int k = i - 1; k >= 0; --k) {
                    if (exchange(k, i, i, j)) {
                        done = true;
                        break;
                    }
                }
                if (!done) {
                    for (int k = j + 1; k <= n; ++k)
                        if (exchange(i, j, j, k)) break;
                }
            } else {
                for (int k = j + 1; k < i; ++k)
                    if (exchange(j, k, k, i)) break;
            }
        }
    }
}

// 退火过程中根据越界停留比例调节预算乘子。
// 允许短暂越界跨越局部障碍，独立保存所有遇到的合法最优解。
void anneal(double stop, double typical, int round) {
    double begin = elapsed();
    if (begin >= stop) return;
    static constexpr double reheat[] = {
        0.105, 0.053, 0.032, 0.072, 0.040, 0.095, 0.024, 0.055, 0.036
    };
    double startFactor = costOnly ? (round % 2 ? 1.25 : 0.48)
                                  : reheat[round % 9];
    double endFactor = costOnly ? 0.004 : 0.0035;
    double startT = typical * startFactor;
    double cooling = log(endFactor / startFactor);
    int stranded = 0;
    double now = begin;
    while (now < stop) {
        double progress = (now - begin) / (stop - begin);
        temperature = startT * exp(cooling * progress);
        if (progress > 0.95) temperature *= max(0.0, (1 - progress) * 20);

        int over = 0;
        for (int k = 0; k < 2048; ++k) {
            propose();
            over += cur.cost > budget;
            if (costOnly && haveBest) return;
        }

        if (!costOnly) {
            if (over > 600) penalty = min(1e8, penalty * 1.28 + 0.025);
            else if (over < 100) penalty = max(0.02, penalty * 0.94);
            if (over == 2048) {
                if (++stranded >= 14) {
                    restore(best);
                    stranded = 0;
                }
            } else stranded = 0;
        }
        now = elapsed();
    }
}

// 先找到预算可行解，再通过多轮退火、重热和子集优化提高官方目标。
void search() {
    if (n <= 1 || !flexibleCount) return;
    if (n <= MAXK && elapsed() < deadline) {
        costOnly = !haveBest;
        restore(haveBest ? best : cheapest);
        optimizeWindow(deadline, true);
    }

    int feasibleRound = 0, scoringRound = 0;
    int rounds = n >= 350 ? 8 : (n >= 180 ? 11 : (n >= 80 ? 16 : 26));
    double typical = 1.0;

    while (elapsed() + 1.0 < deadline) {
        costOnly = !haveBest;
        int round = costOnly ? feasibleRound++ : scoringRound++;
        double begin = elapsed();
        double remaining = deadline - begin;
        double fraction;
        if (costOnly) {
            fraction = round == 0 ? 0.095 : 0.21;
        } else {
            int left = max(1, rounds - round);
            fraction = round == 0 ? 2.7 / (left + 1.7) : 1.0 / left;
        }
        double stop = min(deadline, begin + max(5.0, remaining * fraction));
        double length = stop - begin;

        if (costOnly) {
            restore(cheapest);
        } else if (round > 0 && round % 9 == 5 && cheapest.cost <= budget) {
            restore(cheapest);
        } else {
            restore(best);
        }

        if (round == 0 || round % 7 == 5) {
            temperature = 0;
            int batches = max(2, n / 18);
            for (int batch = 0; batch < batches; ++batch) {
                if (elapsed() >= begin + length * 0.09) break;
                for (int i = 0; i < 1536; ++i) propose();
                if (costOnly && haveBest) break;
            }
        }
        if (costOnly && haveBest) continue;

        if (round == 0 || round % 3 == 0) typical = calibrate();
        if (elapsed() >= stop) continue;

        double annealEnd = begin + length * (costOnly ? 0.83 : 0.85);
        anneal(annealEnd, typical, round);
        if (costOnly && haveBest) continue;

        restore(costOnly ? cheapest : best);
        double localEnd = begin + length * 0.905;
        if (elapsed() < localEnd) polish(localEnd);
        if (costOnly && haveBest) continue;

        double dpEnd = begin + length * 0.973;
        while (elapsed() + 0.10 < dpEnd) {
            optimizeWindow(dpEnd);
            if (costOnly && haveBest) break;
        }
        if (costOnly && haveBest) continue;

        if (!costOnly && elapsed() < stop) {
            restore(best);
            guidedPolish(stop);
        }
    }
}

// 最终独立验证排列、位置、先后关系以及整数费用。
bool valid(const Route& route) {
    int where[N]{};
    i64 total = fixedCost, length = 0;
    for (int i = 1; i <= n; ++i) {
        int x = route.v[i];
        if (x < 1 || x > n || where[x]) return false;
        if (i < low[x] || i > high[x]) return false;
        where[x] = i;
        total += length * price[x];
        length += output[x];
    }
    if (total > budget) return false;
    for (int x = 1; x <= n; ++x)
        for (int y : succ[x])
            if (where[x] >= where[y]) return false;
    return true;
}

// 初始化搜索并输出最高分合法排列；未找到预算解时保留最低费用结果。
int run() {
    started = Clock::now();
    deadline = max(0.0, double(SEARCH_MS) - 8.0);
    readInput();
    prepareConstraints();

    for (int i = 0; i < 16384; ++i)
        exponentialTable[i] = -log((i + 0.5) / 16384.0);

    expectedGain = max(1.0, quality + 85000.0 * (n - 1));
    bool multiple = construct(0);
    if (multiple && flexibleCount && elapsed() < deadline) {
        prepareCandidates();
        int trials = n >= 300 ? 18 : 28;
        for (int trial = 1; trial < trials; ++trial) {
            if (elapsed() >= deadline * 0.12) break;
            construct(trial);
        }
        search();
    }

    const Route& answer = haveBest && valid(best) ? best : cheapest;
    for (int i = 1; i <= n; ++i)
        printf("%d%c", answer.v[i], i == n ? '\n' : ' ');
    return 0;
}

} // namespace Routing

// 标准输入输出入口。
int main() {
    return Routing::run();
}