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
#include <numeric>
#include <unordered_map>
#include <utility>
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
constexpr double NEG = -1e100;

Clock::time_point started;
double deadline;
u64 randomState = 0x8b78952ca478bd31ULL;
double exponentialTable[16384];

// 输入和预处理时间一并计入搜索预算。
inline double elapsed() {
    return chrono::duration<double, milli>(Clock::now() - started).count();
}

// 使用 xorshift64* 生成随机数。
inline uint32_t random32() {
    randomState ^= randomState >> 12;
    randomState ^= randomState << 25;
    randomState ^= randomState >> 27;
    return uint32_t((randomState * 2685821657736338717ULL) >> 32);
}

// 乘法高位映射到整数区间。
inline int rnd(int n) {
    return int((u64(random32()) * unsigned(n)) >> 32);
}

// 生成开区间内的均匀随机数。
inline double uniform() {
    return (random32() + 0.5) / 4294967296.0;
}

// 缓冲读取标准输入。
inline int nextChar() {
    static unsigned char buffer[1 << 16];
    static int at = 0, size = 0;
    if (at == size) {
        size = int(fread(buffer, 1, sizeof(buffer), stdin));
        at = 0;
        if (!size) return 0;
    }
    return buffer[at++];
}

// 小数转换为千分之一单位，所有原始指标均用整数累计。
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
            int factor = 100;
            c = nextChar();
            while (c >= '0' && c <= '9') {
                x += (c - '0') * factor;
                factor /= 10;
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

int n, initialLength, edgeCount, quality;
i64 budget, fixedCost;
int output[N], price[N], low[N], high[N];
int topo[N], rankSmith[N], flexible[N], flexibleCount;
Edge edges[N][N], used[N];
vector<int> pred[N], succ[N], outgoing[N], incoming[N];
bitset<N> ancestors[N], descendants[N];
bool possible[N][N];

Route cur, best, cheapest;
bool haveBest, haveCheap;
int pos[N], prefixO[N], prefixP[N], work[N];
double scale, riskWeight, costWeight, gainWeight;
double expectedGain, penalty = 1.0, temperature;
bool costOnly, probing;
vector<double> samples;

// 分离固定费用，保留排列相关的输出与输入价格交叉项。
void readInput() {
    n = int(readNumber());
    initialLength = int(readNumber());
    budget = readNumber();
    for (int x = 1; x <= n; ++x) {
        quality += int(readNumber(true));
        output[x] = int(readNumber());
        price[x] = int(readNumber());
        int q = int(readNumber());
        fixedCost += i64(initialLength) * price[x] + i64(q) * output[x];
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
    for (int x = 1; x <= n; ++x) {
        low[x] = int(readNumber());
        high[x] = int(readNumber());
    }
    scale = 125.0 * n;
    riskWeight = 0.000002 * scale;
    costWeight = scale / double(budget);
}

// 拓扑传播传递闭包，根据前驱和后继能够占用的位置收紧时间窗。
void prepareConstraints() {
    int degree[N]{}, head = 0, tail = 0;
    for (int x = 1; x <= n; ++x) {
        degree[x] = int(pred[x].size());
        if (!degree[x]) topo[tail++] = x;
    }
    while (head < tail) {
        int x = topo[head++];
        for (int y : succ[x]) {
            ancestors[y] |= ancestors[x];
            ancestors[y].set(x);
            if (--degree[y] == 0) topo[tail++] = y;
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
    for (int x = 1; x <= n; ++x) {
        ids[x - 1] = x;
        if (low[x] < high[x]) flexible[flexibleCount++] = x;
    }
    sort(ids, ids + n, [](int a, int b) {
        i64 x = i64(output[a]) * price[b];
        i64 y = i64(output[b]) * price[a];
        return x != y ? x < y : a < b;
    });
    for (int i = 0; i < n; ++i) rankSmith[ids[i]] = i;
}

// 排除不可能相邻的任务，按估计的边际对数收益建立候选表。
void prepareCandidates() {
    double sumMax = 0;
    for (int i = 1; i <= n; ++i) {
        int maximum = 0;
        for (int j = 1; j <= n; ++j)
            maximum = max(maximum, edges[i][j].gain);
        sumMax += maximum;
    }
    expectedGain = max(1.0, quality + 0.88 * sumMax);

    auto merit = [](int x, int y) {
        Edge e = edges[x][y];
        return e.gain - expectedGain * 0.000002 * e.risk;
    };

    for (int i = 1; i <= n; ++i) {
        possible[0][i] = low[i] == 1;
        possible[i][0] = high[i] == n;
        for (int j = 1; j <= n; ++j) {
            if (i == j || ancestors[i][j]) continue;
            if (low[i] >= high[j] || high[i] + 1 < low[j]) continue;
            if ((descendants[i] & ancestors[j]).any()) continue;
            possible[i][j] = true;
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

// 对官方目标取对数，去掉各排列共有的常数。
inline double objective(const Route& route) {
    return scale * log(max(1e-8, double(route.gain)))
         - riskWeight * route.risk - costWeight * route.cost;
}

// 计算当前线性化目标下的有向边价值。
inline double linkValue(int x, int y) {
    Edge e = edges[x][y];
    return gainWeight * e.gain - riskWeight * e.risk;
}

// 同时保留最低费用解与最高分合法解。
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

// 仅重建发生变化的区间。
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

// 精确重算排列的所有指标。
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

// 恢复已保存的排列。
inline void restore(const Route& route) {
    cur = route;
    synchronize(1, n);
    gainWeight = scale / max(1e-8, double(cur.gain));
}

// 优先填充最早饱和的截止期，避免构造时耗尽后续任务的可用位置。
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
            double original = priority[x];
            for (int y : (reverse ? pred[x] : succ[x]))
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

// 相交费用只与两个块的总输出和总输入价格有关。
inline i64 cross(i64 ox, i64 px, i64 oy, i64 py) {
    return ox * py - oy * px;
}

// 检查 X Y Z 变为 Z Y X 时的窗口及跨块依赖。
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

// 预算超额只在搜索过程中受到额外惩罚。
inline i64 excess(i64 cost) {
    return max<i64>(0, cost - budget);
}

// 统一处理交换、插入与块旋转，先用切线界快速筛除，再精确判定。
inline bool exchange(int a, int b, int c, int d) {
    if (high[cur.v[b]] < d || low[cur.v[c + 1]] > a + 1) return false;

    i64 ox = prefixO[b] - prefixO[a], px = prefixP[b] - prefixP[a];
    i64 oy = prefixO[c] - prefixO[b], py = prefixP[c] - prefixP[b];
    i64 oz = prefixO[d] - prefixO[c], pz = prefixP[d] - prefixP[c];
    i64 dc = cross(oz + oy, pz + py, ox + oy, px + py);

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

    double threshold = temperature > 0
        ? -temperature * exponentialTable[random32() & 16383] : 0.0;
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

// 直接依赖和时间窗共同决定单任务的移动范围。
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

// 混合短距离调整和长距离迁移。
inline int distanceSample(int bound) {
    int type = rnd(8);
    if (type < 3) bound = min(bound, 6);
    else if (type < 5) bound = min(bound, 27);
    return 1 + rnd(bound);
}

// 几何分布优先选择短块。
inline int blockSize(int bound) {
    if (bound <= 1) return 1;
    if (!rnd(7)) return 1 + rnd(bound);
    return min(bound, 2 + int(countr_zero(random32() | (1u << 12))));
}

// 对高质量邻居分层随机采样。
inline int neighbor(const vector<int>& list) {
    if (list.empty()) return 0;
    int k = rnd(10);
    int limit = k < 4 ? 4 : (k < 8 ? 16 : 56);
    return list[rnd(min(limit, int(list.size())))];
}

// 先选择希望新增的边，再尝试通过第三条高价值连接补全旋转。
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
        int mode = rnd(6);
        if (mode == 0 && j > 0) {
            int z = neighbor(outgoing[cur.v[j]]);
            if (z) k = pos[z] - 1;
        } else if (mode == 1 && i < n) {
            int z = neighbor(incoming[cur.v[i + 1]]);
            if (z) k = pos[z];
        }

        if (i < j) {
            if (k < 0 || (k >= i && k <= j)) {
                if (i > 0 && (j == n || (random32() & 1)))
                    k = i - (rnd(3) ? 1 : blockSize(i));
                else if (j < n)
                    k = j + (rnd(3) ? 1 : blockSize(n - j));
                else return;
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

// 在可移动任务附近生成多尺度交换与插入。
inline void propose() {
    int type = rnd(100);
    if (!costOnly && type < 28) {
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
            int z = rnd(3) ? blockSize(distance) : 1;
            if (!rnd(3)) z = min(x, distance);
            c = d - z;
            if (!rnd(4)) a = b - 1;
        }
    } else {
        a = i - distance - 1;
        c = i - 1;
        int z = type < 69 ? 1 : blockSize(n - i + 1);
        d = c + z;
        b = c;
        if (type >= 85) {
            int x = rnd(3) ? blockSize(distance) : 1;
            if (!rnd(3)) x = min(z, distance);
            b = a + x;
            if (!rnd(4)) d = c + 1;
        }
    }
    exchange(a, b, c, d);
}

// 用真实可行邻域的损失中位数标定温度。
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

// 位集表示当前前缀与原排列前缀的差异。
// 允许局部任意重排，也允许少数任务跨越更大的距离。
struct Pattern {
    u64 mask;
    int back, front, begin, end;
};

struct Transition {
    int offset, to;
};

struct Automaton {
    int radius = 0;
    vector<Pattern> states;
    vector<Transition> moves;

    // 构造一次状态图，在所有局部动态规划中复用。
    void build(int s, int width, int doubleWidth) {
        if (radius) return;
        radius = s;
        unordered_map<u64, int> index;
        index.reserve(16384);
        u64 base = (u64(1) << s) - 1;

        auto add = [&](u64 mask) {
            auto it = index.find(mask);
            if (it != index.end()) return it->second;
            int back = s - int(countr_one(mask));
            int front = int(bit_width(mask)) - s;
            int id = int(states.size());
            index.emplace(mask, id);
            states.push_back({mask, back, front, 0, 0});
            return id;
        };

        add(base);
        for (int i = 0; i < int(states.size()); ++i) {
            u64 p = states[i].mask;
            states[i].begin = int(moves.size());
            int bound = (p & 1) ? 2 * s : 1;
            for (int b = 0; b < bound; ++b) {
                u64 bit = u64(1) << b;
                if (p & bit) continue;
                u64 q = (p | bit) >> 1;
                int span = int(bit_width(q)) - int(countr_one(q));
                int displaced = int(popcount(q >> s));
                if (span > width && displaced > 1 &&
                    (displaced > 2 || span > doubleWidth)) continue;
                moves.push_back({b - s, add(q)});
            }
            states[i].end = int(moves.size());
        }
    }
};

Automaton automata[4];

struct Unit {
    int l, r, length, out, pay, head, tail;
    int earliest, latest, gapPrice;
    u64 required;
};

struct Option {
    double value;
    int head, choice;
};

vector<unsigned char> trace;
vector<Option> optionsA, optionsB;
vector<int> countsA, countsB;

// 滑动前缀动态规划同时优化大量重叠窗口。
// 状态决定累计输出和已占位置，转移保留下一任务以计算有向边价值。
// 不等长块可整体迁移，稀疏模式则允许跨越位置固定的任务。
bool optimizeBand(double stop, int level, int left, int right, int mode) {
    double begin = elapsed();
    if (begin >= stop) return false;

    Automaton& graph = automata[level];
    if (level == 0) graph.build(15, 8, 10);
    if (level == 1) graph.build(25, 10, 14);
    if (level == 2) graph.build(30, 12, 17);
    if (level == 3) graph.build(n, n, n);
    if (elapsed() >= stop) return false;

    int s = graph.radius;
    int owner[N];
    fill(owner, owner + n + 2, -1);
    Unit units[N]{};
    int m = 0;

    if (mode == 1) {
        for (int i = left; i <= right; ++i) {
            int x = cur.v[i];
            if (low[x] == high[x] || rnd(10) < 3) continue;
            units[m].l = units[m].r = i;
            owner[i] = m++;
        }
    } else {
        for (int i = left; i <= right;) {
            int length = 1;
            if (mode == 2) {
                while (i + length <= right && length < 6) {
                    int p = i + length - 1;
                    double merit = linkValue(cur.v[p], cur.v[p + 1]);
                    int probability = merit > 50 ? 68 : (merit > 10 ? 51 : 32);
                    if (rnd(100) >= probability) break;
                    ++length;
                }
            }
            units[m].l = i;
            units[m].r = i + length - 1;
            for (int p = i; p < i + length; ++p) owner[p] = m;
            ++m;
            i += length;
        }
    }
    if (m < 2) return true;

    bool variableLength = mode == 2;
    for (int j = 0; j < m; ++j) {
        Unit& u = units[j];
        u.length = u.r - u.l + 1;
        u.out = prefixO[u.r] - prefixO[u.l - 1];
        u.pay = prefixP[u.r] - prefixP[u.l - 1];
        u.head = cur.v[u.l];
        u.tail = cur.v[u.r];
        u.earliest = 1;
        u.latest = n;
        if (j + 1 < m)
            u.gapPrice = prefixP[units[j + 1].l - 1] - prefixP[u.r];

        for (int p = u.l; p <= u.r; ++p) {
            int x = cur.v[p], offset = p - u.l;
            u.earliest = max(u.earliest, low[x] - offset);
            u.latest = min(u.latest, high[x] - offset);
            for (int y : pred[x]) {
                int k = owner[pos[y]];
                if (k < 0)
                    u.earliest = max(u.earliest, pos[y] + 1 - offset);
                else if (k != j && j - k <= 2 * s)
                    u.required |= u64(1) << (2 * s + k - j);
            }
            for (int y : succ[x])
                if (owner[pos[y]] < 0)
                    u.latest = min(u.latest, pos[y] - 1 - offset);
        }
    }

    double cw = costWeight;
    if (!costOnly && (cur.cost > budget ||
        (cur.cost > budget * 0.98 && !rnd(3))))
        cw *= 1.0 + penalty * (cur.cost > budget ? 1.0 : uniform());

    auto link = [](int x, int y) {
        return costOnly ? 0.0 : linkValue(x, y);
    };

    int stateCount = int(graph.states.size());
    int edgeTotal = int(graph.moves.size());
    trace.resize(size_t(m) * edgeTotal);
    optionsA.resize(edgeTotal + 1);
    optionsB.resize(edgeTotal + 1);
    countsA.resize(stateCount);
    countsB.resize(stateCount);
    fill(countsB.begin(), countsB.end(), 0);
    countsB[0] = 1;
    optionsB[0] = {0.0, cur.v[units[m - 1].r + 1], 0};

    u64 base = (u64(1) << s) - 1;
    for (int t = m - 1; t >= 0; --t) {
        if ((t & 3) == 0 && elapsed() >= stop) return false;
        int basePosition = units[t].l;
        int baseOutput = prefixO[basePosition - 1];
        bool gapBefore = t && units[t - 1].gapPrice;
        int gapPrice = units[t].gapPrice;
        unsigned char* record = trace.data() + size_t(t) * edgeTotal;

        for (int id = 0; id < stateCount; ++id) {
            const Pattern& state = graph.states[id];
            countsA[id] = 0;
            if (state.back > t || state.front > m - t) continue;

            int start = basePosition, accumulated = baseOutput;
            u64 missing = base & ~state.mask;
            u64 extra = state.mask & ~base;
            while (missing) {
                int j = t - s + int(countr_zero(missing));
                missing &= missing - 1;
                accumulated -= units[j].out;
                if (variableLength) start -= units[j].length;
            }
            while (extra) {
                int j = t - s + int(countr_zero(extra));
                extra &= extra - 1;
                accumulated += units[j].out;
                if (variableLength) start += units[j].length;
            }

            if (start > units[t - state.back].latest) continue;

            int count = 0;
            for (int e = state.begin; e < state.end; ++e) {
                const Transition& move = graph.moves[e];
                int successor = move.to;
                int available = countsB[successor];
                if (!available) continue;
                int j = t + move.offset;
                if (j < 0 || j >= m) continue;
                const Unit& u = units[j];
                if (start < u.earliest || start > u.latest) continue;
                if ((u.required >> (s - move.offset)) & ~state.mask) continue;

                const Option* next = optionsB.data() + graph.states[successor].begin;
                double maximum = NEG;
                int choice = 0;
                for (int k = 0; k < available; ++k) {
                    double value = next[k].value + link(u.tail, next[k].head);
                    if (value > maximum) {
                        maximum = value;
                        choice = next[k].choice;
                    }
                }
                maximum -= cw * (double(accumulated) * u.pay
                           + double(accumulated + u.out) * gapPrice);
                if (gapPrice)
                    maximum += link(u.tail, cur.v[units[t].r + 1]);
                if (gapBefore)
                    maximum += link(cur.v[units[t].l - 1], u.head);

                record[e] = static_cast<unsigned char>(choice);
                optionsA[state.begin + count++] = {
                    maximum, gapBefore ? 0 : u.head, e - state.begin
                };
            }
            countsA[id] = count;
        }
        countsA.swap(countsB);
        optionsA.swap(optionsB);
    }

    if (!countsB[0]) return true;
    double maximum = NEG;
    int choice = 0;
    for (int k = 0; k < countsB[0]; ++k) {
        double value = optionsB[k].value
                     + link(cur.v[units[0].l - 1], optionsB[k].head);
        if (value > maximum) {
            maximum = value;
            choice = optionsB[k].choice;
        }
    }

    Route old = cur;
    int state = 0, destination = units[0].l;
    bool changed = false;
    for (int t = 0; t < m; ++t) {
        int e = graph.states[state].begin + choice;
        const Transition& move = graph.moves[e];
        int j = t + move.offset;
        const Unit& u = units[j];
        changed |= j != t;
        if (mode == 1) destination = units[t].l;
        memcpy(cur.v + destination, old.v + u.l, sizeof(int) * u.length);
        destination += u.length;
        state = move.to;
        choice = trace[size_t(t) * edgeTotal + e];
    }
    if (!changed) return true;

    rebuild();
    remember();
    double improvement = costOnly ? costWeight * (old.cost - cur.cost)
        : cur.value - old.value - penalty * costWeight *
          (excess(cur.cost) - excess(old.cost));
    if (improvement < -1e-8) restore(old);
    return true;
}

// 按剩余时间选择状态宽度，轮换普通、稀疏和保留优质边的块模式。
void bandSearch(double stop, int round) {
    static double perUnit[3] = {0.047, 0.205, 0.62};
    int iteration = 0;
    while (elapsed() + 0.4 < stop) {
        double begin = elapsed();
        double leftTime = stop - begin;
        int level = 0;
        if (!iteration && round % 4 == 0 && leftTime > 75) level = 2;
        else if ((!iteration || rnd(3) == 0) && leftTime > 9) level = 1;

        int span = min(n, max(12, int(leftTime * 0.79 / perUnit[level])));
        if (span < min(n, 25) && level) {
            --level;
            span = min(n, max(12, int(leftTime * 0.79 / perUnit[level])));
        }
        int l = 1 + rnd(n - span + 1);
        int mode = iteration == 0 ? (round % 3 == 2 ? 2 : 0)
                                  : (1 + rnd(2));
        if (costOnly && !rnd(2)) mode = 0;

        bool completed = optimizeBand(stop, level, l, l + span - 1, mode);
        double duration = elapsed() - begin;
        if (!completed) {
            perUnit[level] = min(4.0, perUnit[level] * 1.35);
            break;
        }
        double estimate = duration / span;
        if (mode) estimate *= 1.5;
        perUnit[level] = max(0.002, 0.7 * perUnit[level] + 0.3 * estimate);
        ++iteration;
        if (costOnly && haveBest) return;
    }
}

// 多切口搜索的候选表保存当前排列下重新连接两条边的边际价值。
constexpr int FAN = 12;
double jumpGain[N][N];
int candidate[N][FAN], candidateCount[N];
int cuts[8], newPosition[N], trialOrder[N];
bool activeCut[N];
double cycleImprovement, cycleSlack;
int cycleDepth, fuel;
Route cycleBest;

// 沿切口的有向连接重建路径，拒绝子环，并精确验证费用与依赖。
inline void evaluateCycle(int k, double linear) {
    int first = 0;
    for (int i = 1; i < k; ++i)
        if (cuts[i] < cuts[first]) first = i;

    int a = cuts[first], at = first;
    int blockLeft[8], blockRight[8];
    int p = a, accumulated = prefixO[a];
    i64 dc = 0;

    for (int t = 0; t < k - 1; ++t) {
        int target = k == 4 ? (at ^ 1) : (at + 1 == k ? 0 : at + 1);
        int l = cuts[target], r = n + 1, next = -1;
        for (int j = 0; j < k; ++j) {
            int q = cuts[j];
            if (q > l && q < r) {
                r = q;
                next = j;
            }
        }
        if (next < 0) return;
        if (p + 1 < low[cur.v[l + 1]] || p + 1 > high[cur.v[l + 1]])
            return;
        int end = p + r - l;
        if (end < low[cur.v[r]] || end > high[cur.v[r]]) return;

        dc += i64(accumulated - prefixO[l]) * (prefixP[r] - prefixP[l]);
        accumulated += prefixO[r] - prefixO[l];
        p = end;
        blockLeft[t] = l;
        blockRight[t] = r;
        at = next;
    }

    int finalTarget = k == 4 ? (at ^ 1) : (at + 1 == k ? 0 : at + 1);
    if (cuts[finalTarget] != p || cur.cost + dc > budget) return;
    if (linear - costWeight * dc <= cycleImprovement + 1e-9) return;

    int dg = 0, dr = 0;
    for (int i = 0; i < k; ++i) {
        int j = k == 4 ? (i ^ 1) : (i + 1 == k ? 0 : i + 1);
        Edge e = edges[cur.v[cuts[i]]][cur.v[cuts[j] + 1]];
        dg += e.gain - used[cuts[i]].gain;
        dr += e.risk - used[cuts[i]].risk;
    }

    double delta = scale * log(max(1e-8, double(cur.gain + dg)) /
                               max(1e-8, double(cur.gain)))
                 - riskWeight * dr - costWeight * dc;
    if (delta <= cycleImprovement + 1e-8) return;

    int end = p;
    p = a;
    for (int t = 0; t < k - 1; ++t) {
        for (int i = blockLeft[t] + 1; i <= blockRight[t]; ++i) {
            int x = cur.v[i];
            ++p;
            if (p < low[x] || p > high[x]) return;
            trialOrder[p] = x;
            newPosition[x] = p;
        }
    }
    if (edgeCount) {
        for (int i = a + 1; i <= end; ++i)
            for (int y : succ[trialOrder[i]])
                if (pos[y] <= end && newPosition[y] <= i) return;
    }

    cycleImprovement = delta;
    cycleBest = cur;
    memcpy(cycleBest.v + a + 1, trialOrder + a + 1, sizeof(int) * (end - a));
    cycleBest.cost += dc;
    cycleBest.gain += dg;
    cycleBest.risk += dr;
    cycleBest.value = objective(cycleBest);
}

// 枚举三、五、七切口连接环，以累计边际收益限制分支数。
void extendCycle(int depth, double gain) {
    if (--fuel <= 0) return;
    int x = cuts[depth - 1];
    if (depth >= 3 && (depth & 1)) {
        double value = gain + jumpGain[x][cuts[0]];
        if (value > -cycleSlack) evaluateCycle(depth, value);
    }
    if (depth == cycleDepth) return;

    int count = candidateCount[x];
    if (depth >= 4) count = min(count, 6);
    for (int h = 0; h < count && fuel > 0; ++h) {
        int y = candidate[x][h];
        if (activeCut[y]) continue;
        double value = gain + jumpGain[x][y];
        if (value < -cycleSlack) continue;
        cuts[depth] = y;
        activeCut[y] = true;
        extendCycle(depth + 1, value);
        activeCut[y] = false;
    }
}

// 搜索复合重连，包括两对交错切口构成的四切口交换。
// 候选排序同时考虑新边收益、旧边损失和移动距离。
void cycleSearch(double stop, double typical, int round) {
    if (n < 4 || !haveBest) return;
    int pass = 0;
    while (elapsed() + 0.3 < stop) {
        restore(best);
        int radius = min(n, (round + pass) % 3 == 0 ? 35 :
                            ((round + pass) % 3 == 1 ? 90 : n));
        double distancePenalty = typical * 0.16 / max(1, radius);
        double average = 0;
        double old[N];
        for (int i = 1; i < n; ++i) {
            old[i] = linkValue(cur.v[i], cur.v[i + 1]);
            average += old[i];
        }
        old[0] = old[n] = average / max(1, n - 1);

        for (int i = 0; i <= n; ++i) {
            if ((i & 31) == 0 && elapsed() >= stop) return;
            pair<double, int> top[FAN];
            int count = 0;
            for (int j = 0; j <= n; ++j) {
                int x = cur.v[i], y = cur.v[j + 1];
                if (i == j || !possible[x][y]) {
                    jumpGain[i][j] = NEG;
                    continue;
                }

                double value = (x && y ? linkValue(x, y) : old[0])
                             - 0.5 * (old[i] + old[j]);
                jumpGain[i][j] = value;
                int distance = abs(i - j);
                if (distance > radius) continue;
                double priority = value - distancePenalty * distance;

                if (count == FAN && priority <= top[FAN - 1].first) continue;
                int place = min(count, FAN - 1);
                while (place && top[place - 1].first < priority) {
                    top[place] = top[place - 1];
                    --place;
                }
                top[place] = {priority, j};
                if (count < FAN) ++count;
            }
            candidateCount[i] = count;
            for (int k = 0; k < count; ++k) candidate[i][k] = top[k].second;
        }

        cycleImprovement = 0;
        cycleDepth = (round + pass) % 3 == 1 ? 7 : 5;
        cycleSlack = max(1e-8, typical * (0.018 + 0.035 * uniform()));
        int offset = rnd(n + 1);
        for (int t = 0; t <= n; ++t) {
            if ((t & 3) == 0 && elapsed() >= stop) break;
            int a = (t + offset) % (n + 1);
            cuts[0] = a;
            activeCut[a] = true;
            fuel = cycleDepth == 7 ? 1250 : 750;
            extendCycle(1, 0);
            activeCut[a] = false;

            for (int h = 0; h < candidateCount[a]; ++h) {
                int c = candidate[a][h];
                if (c < a + 2 || c == n) continue;
                double leftGain = jumpGain[a][c] + jumpGain[c][a];
                if (leftGain < -2.0 * cycleSlack) continue;
                cuts[0] = a;
                cuts[1] = c;
                for (int b = a + 1; b < c; ++b) {
                    cuts[2] = b;
                    for (int q = 0; q < candidateCount[b]; ++q) {
                        int d = candidate[b][q];
                        if (d <= c) continue;
                        double total = leftGain + jumpGain[b][d] + jumpGain[d][b];
                        if (total < -cycleSlack) continue;
                        cuts[3] = d;
                        evaluateCycle(4, total);
                    }
                }
            }
        }

        if (cycleImprovement > 0) {
            restore(cycleBest);
            remember();
        } else if (pass >= 1) {
            break;
        }
        ++pass;
    }
}

// 按距离递增扫描交换、插入和短块交换。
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
            if (distance > 3 && distance <= 58) {
                exchange(i - 1, i + 1, i + 1, j);
                exchange(i - 1, j - 2, j - 2, j);
                exchange(i - 1, i + 1, j - 2, j);
            }
            if (distance >= 6 && distance <= 30) {
                exchange(i - 1, i + 2, i + 2, j);
                exchange(i - 1, j - 3, j - 3, j);
                exchange(i - 1, i + 2, j - 3, j);
            }
        }
    }
}

// 对优质候选边枚举第三个切口，寻找远距离旋转。
void guidedPolish(double stop) {
    temperature = 0;
    int offset = rnd(n);
    for (int t = 0; t < n; ++t) {
        if (elapsed() >= stop) return;
        int x = 1 + (t + offset) % n;
        int count = min(10, int(outgoing[x].size()));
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
                if (!done)
                    for (int k = j + 1; k <= n; ++k)
                        if (exchange(i, j, j, k)) break;
            } else {
                for (int k = j + 1; k < i; ++k)
                    if (exchange(j, k, k, i)) break;
            }
        }
    }
}

// 多轮重热退火，按越界比例调节预算乘子。
// 中温阶段充分探索，末段快速降温并保留全局最佳合法排列。
void anneal(double stop, double typical, int round) {
    double begin = elapsed();
    if (begin >= stop) return;
    static constexpr double reheat[] = {
        0.113, 0.061, 0.037, 0.079, 0.047,
        0.096, 0.028, 0.057, 0.040, 0.070
    };
    double startFactor = costOnly ? (round % 2 ? 1.25 : 0.48)
                                  : reheat[round % 10];
    double endFactor = costOnly ? 0.004 : (round % 3 ? 0.011 : 0.007);
    double startT = typical * startFactor;
    double cooling = log(endFactor / startFactor);
    int stranded = 0;
    double now = begin;
    bool recovered = false;

    while (now < stop) {
        double progress = (now - begin) / (stop - begin);
        temperature = startT * exp(cooling * progress);
        if (progress > 0.89)
            temperature *= max(0.0, (1.0 - progress) / 0.11);

        if (!costOnly && !recovered && progress > 0.72) {
            recovered = true;
            if (cur.value < best.value - typical * 0.65 || cur.cost > budget)
                restore(best);
        }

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

// 先保证费用可行，再交替进行退火、滑动动态规划和多切口搜索。
void search() {
    if (n <= 1 || !flexibleCount) return;

    if (n <= 15 && elapsed() < deadline) {
        costOnly = !haveBest;
        restore(haveBest ? best : cheapest);
        optimizeBand(deadline, 3, 1, n, 0);
        if (haveBest && elapsed() < deadline) {
            costOnly = false;
            restore(best);
            optimizeBand(deadline, 3, 1, n, 0);
        }
    }

    int feasibleRound = 0, scoringRound = 0;
    int rounds = n >= 350 ? 8 : (n >= 180 ? 11 : (n >= 80 ? 16 : 25));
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
            fraction = round == 0 ? 2.65 / (left + 1.65) : 1.0 / left;
        }
        double stop = min(deadline, begin + max(5.0, remaining * fraction));
        double length = stop - begin;

        if (costOnly) {
            restore(cheapest);
        } else if (round > 0 && round % 10 == 5 && cheapest.cost <= budget) {
            restore(cheapest);
        } else {
            restore(best);
        }

        if (round == 0 || round % 10 == 5) {
            temperature = 0;
            int batches = max(2, n / 18);
            for (int batch = 0; batch < batches; ++batch) {
                if (elapsed() >= begin + length * 0.08) break;
                for (int i = 0; i < 1536; ++i) propose();
                if (costOnly && haveBest) break;
            }
        }
        if (costOnly && haveBest) continue;

        if (round == 0 || round % 3 == 0) typical = calibrate();
        if (elapsed() >= stop) continue;

        double annealEnd = begin + length * (costOnly ? 0.76 : 0.715);
        anneal(annealEnd, typical, round);
        if (costOnly && haveBest) continue;

        restore(costOnly ? cheapest : best);
        double localEnd = begin + length * (costOnly ? 0.84 : 0.765);
        if (elapsed() < localEnd) polish(localEnd);
        if (costOnly && haveBest) continue;

        double dpEnd = begin + length * (costOnly ? 1.0 : 0.905);
        if (elapsed() < dpEnd) {
            restore(costOnly ? cheapest : best);
            bandSearch(dpEnd, round);
        }
        if (costOnly && haveBest) continue;

        if (!costOnly && elapsed() < stop) {
            restore(best);
            double cycleEnd = begin + length * 0.978;
            if (elapsed() < cycleEnd)
                cycleSearch(cycleEnd, typical, round);
            if (elapsed() < stop) {
                restore(best);
                guidedPolish(stop);
            }
        }
    }
}

// 独立验证位置窗口、排列完整性、全部依赖和整数费用。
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

// 从多个方向构造初解并在统一时间预算内优化。
int run() {
    started = Clock::now();
    deadline = max(0.0, double(SEARCH_MS) - 10.0);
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