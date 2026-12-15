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
constexpr int GUIDE_SIZE = 24;
constexpr int FAN = 12;

Clock::time_point started;
double deadline;
u64 randomState = 0x8b78952ca478bd31ULL;
double exponentialTable[16384];

// 从启动时刻计算总耗时，包含输入和预处理。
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

// 用乘法高位映射到整数区间。
inline int rnd(int bound) {
    return int((u64(random32()) * unsigned(bound)) >> 32);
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

// 小数转换为千分之一单位，全部原始指标使用整数累计。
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
int topo[N], smith[N], flexibleCount;
vector<int> pred[N], succ[N], outgoing[N], incoming[N];
bitset<N> ancestors[N], descendants[N];
bool possible[N][N];
Edge edges[N][N], used[N];

Route cur, best, cheapest;
bool haveBest, haveCheap;
int pos[N], prefixO[N], prefixP[N], work[N];
double scale, costWeight, riskWeight, gainWeight, expectedGain;
double temperature, penalty = 1.0;
bool costOnly, probing;
vector<double> samples;

// 分离固定费用，保留排列相关的输出长度与输入价格交叉项。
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
    for (int x = 1; x <= n; ++x) {
        low[x] = int(readNumber());
        high[x] = int(readNumber());
    }
    scale = 125.0 * n;
    costWeight = scale / double(budget);
    riskWeight = scale * 0.000002;
    expectedGain = max(1.0, quality + 85000.0 * (n - 1));
}

// 传播传递闭包，并按祖先与后继占用的最早最晚位置收紧时间窗。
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
        flexibleCount += low[x] < high[x];
    }
    sort(ids, ids + n, [](int a, int b) {
        i64 x = i64(output[a]) * price[b];
        i64 y = i64(output[b]) * price[a];
        return x != y ? x < y : a < b;
    });
    for (int i = 0; i < n; ++i) smith[ids[i]] = i;
}

// 去除固定分母后对官方目标取对数。
inline double objective(const Route& r) {
    return scale * log(max(1e-8, double(r.gain)))
         - costWeight * r.cost - riskWeight * r.risk;
}

// 当前对数目标的边际相邻收益。
inline double link(int x, int y) {
    Edge e = edges[x][y];
    return gainWeight * e.gain - riskWeight * e.risk;
}

// 计算超过费用限制的部分。
inline i64 excess(i64 cost) {
    return max<i64>(0, cost - budget);
}

// 同时维护最低费用解与最高分预算内解。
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

// 仅更新排列发生变化的区间及边界。
inline void synchronize(int l, int r) {
    for (int i = l; i <= r; ++i) {
        int x = cur.v[i];
        pos[x] = i;
        prefixO[i] = prefixO[i - 1] + output[x];
        prefixP[i] = prefixP[i - 1] + price[x];
    }
    for (int i = l - 1; i <= r; ++i)
        used[i] = edges[cur.v[i]][cur.v[i + 1]];
    gainWeight = scale / max(1e-8, double(cur.gain));
}

// 从排列精确重算费用、收益、风险和全部辅助数据。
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

// 恢复已保存的搜索状态。
inline void restore(const Route& r) {
    cur = r;
    synchronize(1, n);
}

// 线性化动态规划产生的候选解仍用真实目标复核。
void finishCandidate(const Route& old) {
    rebuild();
    remember();
    double delta = costOnly ? costWeight * (old.cost - cur.cost)
        : cur.value - old.value
          - costWeight * penalty * (excess(cur.cost) - excess(old.cost));
    if (delta < -1e-8 || (!costOnly && old.cost <= budget && cur.cost > budget))
        restore(old);
}

// 按最早饱和截止期选取可执行任务，保证剩余窗口仍存在匹配。
// 交替使用正反方向、费用优先级和后继优先级构造初始排列。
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
        priority[x] = double(reverse ? smith[x] : n - smith[x]) / n;
    }

    if (trial >= 2 && trial % 4 < 2) {
        for (int i = 0; i < n; ++i) {
            int x = topo[reverse ? i : n - 1 - i];
            double base = priority[x];
            for (int y : (reverse ? pred[x] : succ[x]))
                priority[x] = max(priority[x], 0.31 * base + 0.69 * priority[y]);
        }
    }

    double affinity = trial < 4 ? 0.0 : (trial % 3 == 0 ? 1.8 : 0.48);
    double noise = trial < 4 ? 0.0 : 0.04 + 0.18 * uniform();
    int previous = 0;
    bool choice = false;
    for (int t = 1; t <= n; ++t) {
        int limit = t, forced = 0;
        for (; limit <= n; ++limit) {
            forced += count[limit];
            if (forced == limit - t + 1) break;
        }

        int selected = 0, options = 0;
        double maximum = NEG;
        for (int x = 1; x <= n; ++x) {
            if (taken[x] || degree[x] || left[x] > t || right[x] > limit)
                continue;
            ++options;
            Edge e = reverse ? edges[x][previous] : edges[previous][x];
            double w = priority[x] + noise * uniform();
            w += affinity * (e.gain - expectedGain * 0.000002 * e.risk) / 100000.0;
            if (trial == 2 || trial == 3) w -= 4.0 * right[x] / n;
            if (w > maximum) {
                maximum = w;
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

// 清除不可能相邻的有向边，并用端点替代收益修正候选优先级。
void prepareCandidates() {
    double sumMax = 0;
    for (int x = 1; x <= n; ++x) {
        int maximum = 0;
        for (int y = 1; y <= n; ++y)
            maximum = max(maximum, edges[x][y].gain);
        sumMax += maximum;
    }
    expectedGain = max(1.0, quality + sumMax * 0.89);
    auto merit = [](int x, int y) {
        Edge e = edges[x][y];
        return e.gain - expectedGain * 0.000002 * e.risk;
    };

    double row[N], column[N];
    fill(row, row + N, NEG);
    fill(column, column + N, NEG);
    for (int x = 1; x <= n; ++x) {
        possible[0][x] = low[x] == 1;
        possible[x][0] = high[x] == n;
        for (int y = 1; y <= n; ++y) {
            if (x == y || ancestors[x][y]) continue;
            if (low[x] >= high[y] || high[x] + 1 < low[y]) continue;
            if ((descendants[x] & ancestors[y]).any()) continue;
            possible[x][y] = true;
            outgoing[x].push_back(y);
            incoming[y].push_back(x);
            double w = merit(x, y);
            row[x] = max(row[x], w);
            column[y] = max(column[y], w);
        }
    }
    for (int x = 1; x <= n; ++x) {
        sort(outgoing[x].begin(), outgoing[x].end(), [&](int a, int b) {
            return merit(x, a) - 0.46 * column[a]
                 > merit(x, b) - 0.46 * column[b];
        });
        sort(incoming[x].begin(), incoming[x].end(), [&](int a, int b) {
            return merit(a, x) - 0.46 * row[a]
                 > merit(b, x) - 0.46 * row[b];
        });
    }
}

// 对三个连续块 X Y Z 交换为 Z Y X，交叉费用化简为两个乘积。
inline i64 exchangeCost(int a, int b, int c, int d) {
    return i64(prefixO[d] - prefixO[b]) * (prefixP[c] - prefixP[a])
         - i64(prefixP[d] - prefixP[b]) * (prefixO[c] - prefixO[a]);
}

// 检查移动后的时间窗，以及跨越块边界的直接依赖。
inline bool legalExchange(int a, int b, int c, int d) {
    int sx = d - b, sz = c - a, sy = (d - c) - (b - a);
    for (int i = a + 1; i <= b; ++i)
        if (i + sx > high[cur.v[i]]) return false;
    for (int i = c + 1; i <= d; ++i)
        if (i - sz < low[cur.v[i]]) return false;
    if (sy > 0) {
        for (int i = b + 1; i <= c; ++i)
            if (i + sy > high[cur.v[i]]) return false;
    } else if (sy < 0) {
        for (int i = b + 1; i <= c; ++i)
            if (i + sy < low[cur.v[i]]) return false;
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

// 统一交换、插入和块旋转，使用对数切线上界提前拒绝候选。
// 仅在通过收益筛选后检验完整依赖并计算精确对数。
inline bool exchange(int a, int b, int c, int d) {
    int* v = cur.v;
    if (high[v[b]] < d || low[v[c + 1]] > a + 1) return false;

    i64 dc = exchangeCost(a, b, c, d);
    double delta = -costWeight * dc;
    double threshold = temperature > 0
        ? -temperature * exponentialTable[random32() & 16383] : 0.0;
    if (costOnly && !probing && delta < threshold) return false;

    Edge e1 = edges[v[a]][v[c + 1]];
    Edge e2 = edges[v[b]][v[d + 1]];
    int dg = e1.gain + e2.gain - used[a].gain - used[d].gain;
    int dr = e1.risk + e2.risk - used[a].risk - used[d].risk;
    if (b == c) {
        Edge e = edges[v[d]][v[a + 1]];
        dg += e.gain - used[b].gain;
        dr += e.risk - used[b].risk;
    } else {
        Edge e3 = edges[v[d]][v[b + 1]];
        Edge e4 = edges[v[c]][v[a + 1]];
        dg += e3.gain + e4.gain - used[b].gain - used[c].gain;
        dr += e3.risk + e4.risk - used[b].risk - used[c].risk;
    }

    if (!costOnly) {
        delta -= riskWeight * dr;
        if (!probing && (cur.cost > budget || cur.cost + dc > budget))
            delta -= costWeight * penalty *
                     (excess(cur.cost + dc) - excess(cur.cost));
    }
    if (!probing && delta + (costOnly ? 0.0 : gainWeight * dg) < threshold)
        return false;
    if (!legalExchange(a, b, c, d)) return false;

    if (!costOnly && dg)
        delta += scale * log(max(1e-8, double(cur.gain + dg)) /
                             max(1e-8, double(cur.gain)));
    if (probing) {
        if (abs(delta) > 1e-10) samples.push_back(abs(delta));
        return false;
    }
    if (delta < threshold) return false;
    if (delta == 0 && (temperature == 0 || rnd(4))) return false;

    int x = b - a, y = c - b, z = d - c;
    if (x == 1 && z == 1) {
        swap(v[b], v[d]);
    } else if (!y && x == 1) {
        int t = v[b];
        memmove(v + b, v + b + 1, sizeof(int) * z);
        v[d] = t;
    } else if (!y && z == 1) {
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
    cur.value = objective(cur);
    remember();
    return true;
}

struct Guide {
    int count;
    int v[GUIDE_SIZE];

    // 对最优候选和较宽候选按不同概率取样。
    inline int pick() const {
        if (!count) return 0;
        int type = rnd(10);
        int bound = type < 4 ? 4 : (type < 8 ? 11 : GUIDE_SIZE);
        return v[rnd(min(count, bound))];
    }
};

Guide outGuide[N], inGuide[N];
int regionL, regionR, active[N], activeCount;

// 固定区域外全部任务，重新筛选区域内的高价值相邻边。
void setRegion(int l, int r) {
    regionL = l;
    regionR = r;
    activeCount = 0;
    for (int i = l; i <= r; ++i) {
        int x = cur.v[i];
        if (low[x] < high[x]) active[activeCount++] = x;
        if (costOnly) continue;
        Guide& out = outGuide[x];
        Guide& in = inGuide[x];
        out.count = in.count = 0;
        for (int y : outgoing[x]) {
            if (pos[y] < l || pos[y] > r) continue;
            out.v[out.count++] = y;
            if (out.count == GUIDE_SIZE) break;
        }
        for (int y : incoming[x]) {
            if (pos[y] < l || pos[y] > r) continue;
            in.v[in.count++] = y;
            if (in.count == GUIDE_SIZE) break;
        }
    }
}

// 利用当前直接前驱后继与区域边界确定移动范围。
inline int mobility(int i, bool right) {
    int x = cur.v[i];
    if (right) {
        int limit = min(regionR, high[x]);
        for (int y : succ[x]) limit = min(limit, pos[y] - 1);
        return limit - i;
    }
    int limit = max(regionL, low[x]);
    for (int y : pred[x]) limit = max(limit, pos[y] + 1);
    return i - limit;
}

// 短距离精修与全范围迁移混合取样。
inline int distanceSample(int bound) {
    int type = rnd(9);
    if (type < 3) bound = min(bound, 6);
    else if (type < 6) bound = min(bound, 29);
    return 1 + rnd(bound);
}

// 几何分布优先生成短块，偶尔保留大块。
inline int blockSize(int bound) {
    if (bound <= 1) return 1;
    if (!rnd(7)) return 1 + rnd(bound);
    return min(bound, 2 + int(countr_zero(random32() | (1u << 12))));
}

// 先指定一条优质新边，再尝试用第二条候选边补齐旋转。
// 所有切口均限制于当前局部退火区间。
inline void guidedMove() {
    int x = active[rnd(activeCount)];
    int i, j;
    if (random32() & 1) {
        int y = outGuide[x].pick();
        if (!y) return;
        i = pos[x];
        j = pos[y] - 1;
    } else {
        int y = inGuide[x].pick();
        if (!y) return;
        i = pos[y];
        j = pos[x] - 1;
    }
    if (i == j) return;

    int left = regionL - 1, right = regionR;
    if (rnd(10) < 8) {
        int k = -1;
        int mode = rnd(5);
        if (mode == 0 && j > left) {
            int z = outGuide[cur.v[j]].pick();
            if (z) k = pos[z] - 1;
        } else if (mode == 1 && i < right) {
            int z = inGuide[cur.v[i + 1]].pick();
            if (z) k = pos[z];
        }
        if (i < j) {
            if (k < left || (k >= i && k <= j)) {
                if (i > left && (j == right || (random32() & 1)))
                    k = i - (rnd(3) ? 1 : blockSize(i - left));
                else if (j < right)
                    k = j + (rnd(3) ? 1 : blockSize(right - j));
                else return;
            }
            if (k < i) exchange(k, i, i, j);
            else if (k > j) exchange(i, j, j, k);
        } else {
            if (i - j < 2) return;
            if (k <= j || k >= i) {
                int length = distanceSample(i - j - 1);
                k = random32() & 1 ? j + length : i - length;
            }
            exchange(j, k, k, i);
        }
    } else {
        int a = min(i, j), c = max(i, j);
        if (a == left || (c < right && (random32() & 1))) {
            if (c == right) return;
            int xlen = rnd(3) ? 1 : blockSize(c - a);
            int zlen = rnd(3) ? 1 : blockSize(right - c);
            exchange(a, a + xlen, c, c + zlen);
        } else {
            int xlen = rnd(3) ? 1 : blockSize(a - left);
            int zlen = rnd(3) ? 1 : blockSize(c - a);
            exchange(a - xlen, a, c - zlen, c);
        }
    }
}

// 混合候选边引导、单点交换、插入和非相邻块交换。
inline void propose() {
    int type = rnd(100);
    if (!costOnly && type < 31) {
        guidedMove();
        return;
    }
    int i = pos[active[rnd(activeCount)]];
    bool right = random32() & 1;
    int limit = mobility(i, right);
    if (limit <= 0) {
        right = !right;
        limit = mobility(i, right);
        if (limit <= 0) return;
    }

    int distance = distanceSample(limit);
    if (type < 48) {
        int j = right ? i + distance : i - distance;
        int l = min(i, j), r = max(i, j);
        exchange(l - 1, l, r - 1, r);
        return;
    }

    int a, b, c, d;
    if (right) {
        b = i;
        d = i + distance;
        int x = type < 69 ? 1 : blockSize(i - regionL + 1);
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
        int z = type < 69 ? 1 : blockSize(regionR - i + 1);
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

// 通过可行邻域损失的中位数标定退火温度。
double calibrate() {
    samples.clear();
    temperature = 0;
    probing = true;
    for (int d = 1; d <= min(n - 1, 9); ++d) {
        for (int i = 1, j = i + d; j <= n; ++i, ++j) {
            exchange(i - 1, i, j - 1, j);
            if (d > 1) {
                exchange(i - 1, i, i, j);
                exchange(i - 1, j - 1, j - 1, j);
            }
        }
    }
    probing = false;
    if (samples.empty()) return costOnly ? 0.1 : 50.0;
    auto mid = samples.begin() + samples.size() / 2;
    nth_element(samples.begin(), mid, samples.end());
    return max(1e-10, *mid);
}

// 找出当前解与最优解具有相同前缀集合的分界。
// 分别吸收各独立区间的改善，避免其他区间的退化抵消局部收益。
void combineRegions() {
    if (!haveBest || costOnly) return;
    int farthest = 0, a = 0;
    for (int d = 1; d <= n; ++d) {
        farthest = max(farthest, pos[best.v[d]]);
        if (farthest != d) continue;
        if (d == a + 1) {
            a = d;
            continue;
        }

        i64 dc = 0;
        int dg = 0, dr = 0, oldOut = 0, newOut = 0;
        int oldPrev = best.v[a], newPrev = best.v[a];
        for (int i = a + 1; i <= d; ++i) {
            int x = best.v[i], y = cur.v[i];
            dc += i64(newOut) * price[y] - i64(oldOut) * price[x];
            oldOut += output[x];
            newOut += output[y];
            Edge e = edges[newPrev][y], f = edges[oldPrev][x];
            dg += e.gain - f.gain;
            dr += e.risk - f.risk;
            oldPrev = x;
            newPrev = y;
        }
        int next = best.v[d + 1];
        dg += edges[newPrev][next].gain - edges[oldPrev][next].gain;
        dr += edges[newPrev][next].risk - edges[oldPrev][next].risk;

        if (best.cost + dc <= budget) {
            double delta = scale * log(max(1e-8, double(best.gain + dg)) /
                                       max(1e-8, double(best.gain)))
                         - riskWeight * dr - costWeight * dc;
            if (delta > 1e-8) {
                memcpy(best.v + a + 1, cur.v + a + 1, sizeof(int) * (d - a));
                best.cost += dc;
                best.gain += dg;
                best.risk += dr;
                best.value = objective(best);
                if (best.cost < cheapest.cost) cheapest = best;
            }
        }
        a = d;
    }
}

// 指数降温并根据越界比例调整费用乘子。
// 局部重热时测量边变化比例，自动校准后续区域的探索强度。
void anneal(double stop, double typical, double factor, double* adaptive = nullptr) {
    double begin = elapsed();
    if (!activeCount || begin >= stop) return;

    double endFactor = costOnly ? 0.004 : min(0.010, factor * 0.29);
    double cooling = log(endFactor / factor);
    double startT = typical * factor;
    int initialNext[N]{};
    if (adaptive)
        for (int i = regionL - 1; i <= regionR; ++i)
            initialNext[cur.v[i]] = cur.v[i + 1];

    int stranded = 0, batches = 0;
    bool measured = false, recovered = false;
    double now = begin;
    while (now < stop) {
        double progress = (now - begin) / (stop - begin);
        temperature = startT * exp(cooling * progress);
        if (progress > 0.90)
            temperature *= max(0.0, (1.0 - progress) * 10.0);

        if (adaptive && !measured && progress >= 0.24) {
            int changed = 0;
            for (int i = regionL - 1; i <= regionR; ++i)
                changed += initialNext[cur.v[i]] != cur.v[i + 1];
            double ratio = double(changed) / (regionR - regionL + 2);
            *adaptive = clamp(*adaptive * exp(0.32 * (0.37 - ratio)),
                              0.027, 0.155);
            measured = true;
        }

        if (!costOnly && !recovered && progress > 0.73) {
            recovered = true;
            combineRegions();
            if (cur.cost > budget || cur.value < best.value - typical * 0.72)
                restore(best);
        }

        int over = 0;
        for (int k = 0; k < 1024; ++k) {
            propose();
            over += cur.cost > budget;
            if (costOnly && haveBest) return;
        }

        if (!costOnly) {
            if (over > 300) penalty = min(1e8, penalty * 1.20 + 0.018);
            else if (over < 50) penalty = max(0.02, penalty * 0.962);
            if (over == 1024) {
                if (++stranded >= 22) {
                    restore(best);
                    stranded = 0;
                }
            } else stranded = 0;

            if ((++batches & 63) == 0 && !adaptive)
                combineRegions();
        }
        now = elapsed();
    }
    if (!costOnly) combineRegions();
}

// 零温度扫描常见邻域，快速消除可直接改善的短距离移动。
void polish(double stop, int radius) {
    temperature = 0;
    for (int d = 1; d <= min(n - 1, radius); ++d) {
        if (elapsed() >= stop) return;
        for (int i = 1, j = i + d; j <= n; ++i, ++j) {
            exchange(i - 1, i, j - 1, j);
            if (d > 1) {
                exchange(i - 1, i, i, j);
                exchange(i - 1, j - 1, j - 1, j);
            }
            if (d >= 4 && d <= 52) {
                exchange(i - 1, i + 1, i + 1, j);
                exchange(i - 1, j - 2, j - 2, j);
                exchange(i - 1, i + 1, j - 2, j);
            }
        }
    }
}

// 动态规划在预算附近尝试不同费用影子价格。
inline double linearCostWeight() {
    double cw = costWeight;
    if (!costOnly && cur.cost > budget * 0.982 && !rnd(3))
        cw *= 1.0 + penalty * uniform();
    return cw;
}

struct BlockBounds {
    short right, left, up, down;
};

struct RotationTrace {
    short a, last, c;
};

BlockBounds boundsTable[N][N];
RotationTrace rotationTrace[N][N];
double jump[N][N], rotationDP[N][N];

// 预计算每个连续块的可移动距离及跨块依赖边界。
// 后续旋转和四切口交换可在常数时间内判定合法性。
bool prepareBlocks(int width, double stop) {
    for (int b = 1; b <= n; ++b) {
        if ((b & 31) == 0 && elapsed() >= stop) return false;
        int latest = n, slack = n;
        for (int a = b - 1; a >= max(0, b - width); --a) {
            int x = cur.v[a + 1];
            slack = min(slack, high[x] - a - 1);
            for (int y : succ[x])
                if (pos[y] > b) latest = min(latest, pos[y] - 1);
            auto& entry = boundsTable[a][b];
            entry.right = short(min(latest, b + slack));
            entry.up = short(slack);
        }
    }

    for (int c = 0; c < n; ++c) {
        if ((c & 31) == 0 && elapsed() >= stop) return false;
        int earliest = 0, slack = n;
        for (int d = c + 1; d <= min(n, c + width); ++d) {
            int x = cur.v[d];
            slack = min(slack, d - low[x]);
            for (int y : pred[x])
                if (pos[y] <= c) earliest = max(earliest, pos[y]);
            auto& entry = boundsTable[c][d];
            entry.left = short(max(earliest, c - slack));
            entry.down = short(slack);
        }
    }
    return true;
}

// 将排列划分成若干不相交区间，每个区间任选保留、旋转或短块交换。
// 状态记录前缀长度和末任务，允许同时完成多个相互配合的重连。
// 相邻区间之间的连接收益由动态规划统一计算。
bool rotationSearch(double stop, int width, int smallBlock) {
    if (elapsed() >= stop) return false;
    width = min(width, n);
    if (!prepareBlocks(width, stop)) return false;
    double cw = linearCostWeight();

    for (int i = 0; i <= n; ++i) {
        if ((i & 31) == 0 && elapsed() >= stop) return false;
        double old = costOnly ? 0.0 : link(cur.v[i], cur.v[i + 1]);
        int l = max(0, i - width * 2), r = min(n, i + width * 2);
        for (int j = l; j <= r; ++j)
            jump[i][j] = costOnly ? 0.0 : link(cur.v[i], cur.v[j + 1]) - old;
        fill(rotationDP[i] + max(0, i - width), rotationDP[i] + i + 1, NEG);
    }
    rotationDP[0][0] = 0;

    double entry[N];
    int from[N];
    for (int a = 0; a < n; ++a) {
        if ((a & 3) == 0 && elapsed() >= stop) return false;
        int end = min(n, a + width);
        fill(entry + a, entry + end, NEG);

        for (int u = max(0, a - width + 1); u <= a; ++u) {
            double base = rotationDP[a][u];
            if (base < NEG / 2) continue;
            for (int c = a; c < end; ++c) {
                double value = base + jump[u][c];
                if (value > entry[c]) {
                    entry[c] = value;
                    from[c] = u;
                }
            }
        }

        rotationDP[a + 1][a + 1] = entry[a];
        rotationTrace[a + 1][a + 1] = {
            short(a), short(from[a]), short(a)
        };

        for (int b = a + 1; b < end; ++b) {
            int limit = min(end, int(boundsTable[a][b].right));
            for (int d = b + 1; d <= limit; ++d) {
                if (boundsTable[b][d].left > a) break;
                double value = entry[b] + jump[d][a]
                             - cw * exchangeCost(a, b, b, d);
                if (value > rotationDP[d][b]) {
                    rotationDP[d][b] = value;
                    rotationTrace[d][b] = {
                        short(a), short(from[b]), short(b)
                    };
                }
            }
        }

        for (int b = a + 1; b <= min(end - 2, a + smallBlock); ++b) {
            int limit = min(end, int(boundsTable[a][b].right));
            for (int c = b + 1; c < limit; ++c) {
                double base = entry[c] + jump[c][a];
                int maxD = min(limit, c + smallBlock);
                for (int d = c + 1; d <= maxD; ++d) {
                    if (boundsTable[c][d].left > a) break;
                    int shift = d - c - (b - a);
                    if (shift > boundsTable[b][c].up ||
                        -shift > boundsTable[b][c].down) continue;

                    double value = base + jump[d][b]
                                 - cw * exchangeCost(a, b, c, d);
                    if (value > rotationDP[d][b]) {
                        rotationDP[d][b] = value;
                        rotationTrace[d][b] = {
                            short(a), short(from[c]), short(c)
                        };
                    }
                }
            }
        }
    }

    double maximum = 1e-9;
    int last = -1;
    for (int b = max(0, n - width + 1); b <= n; ++b) {
        double value = rotationDP[n][b] + jump[b][n];
        if (value > maximum) {
            maximum = value;
            last = b;
        }
    }
    if (last < 0) return true;

    Route old = cur;
    int d = n, b = last;
    while (d > 0) {
        RotationTrace trace = rotationTrace[d][b];
        int a = trace.a, c = trace.c;
        if (b != d) {
            int p = a + 1;
            for (int i = c + 1; i <= d; ++i) cur.v[p++] = old.v[i];
            for (int i = b + 1; i <= c; ++i) cur.v[p++] = old.v[i];
            for (int i = a + 1; i <= b; ++i) cur.v[p++] = old.v[i];
        }
        d = a;
        b = trace.last;
    }
    finishCandidate(old);
    return true;
}

constexpr int MAX_CHAINS = 16;
constexpr int MAX_UNITS = 63;
constexpr int MAX_STATES = 65536;

struct Unit {
    int l, r, head, tail;
    int length, out, pay, earliest, latest;
    u64 required;
};

struct MergeCell {
    int tag;
    unsigned available;
    double score[MAX_CHAINS];
    unsigned char next[MAX_CHAINS];
};

MergeCell mergeDP[MAX_STATES];
Unit units[MAX_UNITS];
int chains[MAX_CHAINS][MAX_UNITS];
int cursor[MAX_CHAINS], stride[MAX_CHAINS];
int chainCount, chainLength, unitCount, mergeTag;
int mergeRight, visits;
u64 fullMask;
double mergeStop, mergeCW;
bool interrupted;

// 多链归并动态规划，每条链内部顺序固定，链间可任意交错。
// 混合进制状态唯一决定已执行集合、当前时间及累计输出。
// 只递归访问能通过窗口与前驱检验的状态。
unsigned solveMerge(int key, int position, int accumulated, u64 mask) {
    MergeCell& cell = mergeDP[key];
    if (cell.tag == mergeTag) return cell.available;
    cell.tag = mergeTag;
    cell.available = 0;
    if ((++visits & 511) == 0 && elapsed() >= mergeStop) {
        interrupted = true;
        return 0;
    }

    for (int h = 0; h < chainCount; ++h) {
        if (cursor[h] == chainLength) continue;
        int j = chains[h][cursor[h]];
        const Unit& u = units[j];
        if (position < u.earliest || position > u.latest) continue;
        if (u.required & ~mask) continue;

        u64 nextMask = mask | (u64(1) << j);
        double maximum = NEG;
        int choice = 0;
        if (nextMask == fullMask) {
            maximum = costOnly ? 0.0 : link(u.tail, cur.v[mergeRight + 1]);
        } else {
            int nextKey = key + stride[h];
            ++cursor[h];
            unsigned options = solveMerge(nextKey, position + u.length,
                                          accumulated + u.out, nextMask);
            if (interrupted) {
                --cursor[h];
                return 0;
            }
            MergeCell& next = mergeDP[nextKey];
            while (options) {
                int k = int(countr_zero(options));
                options &= options - 1;
                int y = units[chains[k][cursor[k]]].head;
                double value = next.score[k] + (costOnly ? 0.0 : link(u.tail, y));
                if (value > maximum) {
                    maximum = value;
                    choice = k;
                }
            }
            --cursor[h];
        }
        if (maximum <= NEG / 2) continue;
        cell.available |= 1u << h;
        cell.score[h] = maximum - mergeCW * double(accumulated) * u.pay;
        cell.next[h] = static_cast<unsigned char>(choice);
    }
    return cell.available;
}

// 随机生成连续链、交错链及分散链，重复优化不同的排列子空间。
// 选择性保留原有高价值相邻边，使一次归并能移动更长的任务块。
bool mergeSearch(double stop, bool exactSmall = false) {
    if (elapsed() >= stop) return false;
    if (exactSmall) {
        if (n > MAX_CHAINS) return false;
        chainCount = n;
        chainLength = 1;
    } else {
        static constexpr int counts[] = {3, 3, 4, 4, 5, 6, 7, 9, 11};
        static constexpr int lengths[] = {16, 12, 9, 7, 5, 4, 3, 1, 1};
        int mode = rnd(9);
        chainCount = min(n, counts[mode]);
        chainLength = min(n / chainCount, lengths[mode]);
    }
    unitCount = chainCount * chainLength;
    if (unitCount < 2) return true;

    int span = unitCount;
    if (!exactSmall && n > span && rnd(10) < 4)
        span += rnd(min(n - span, unitCount * 2) + 1);

    int left = 1 + rnd(n - span + 1);
    mergeRight = left + span - 1;
    int cuts[MAX_UNITS + 1];
    cuts[0] = left - 1;
    cuts[unitCount] = mergeRight;
    if (span == unitCount) {
        for (int j = 1; j < unitCount; ++j) cuts[j] = left + j - 1;
    } else {
        pair<double, int> priorities[N];
        for (int i = left; i < mergeRight; ++i) {
            double w = costOnly ? 0.0 : link(cur.v[i], cur.v[i + 1]);
            priorities[i - left] = {w + 115.0 * uniform(), i};
        }
        nth_element(priorities, priorities + unitCount - 1,
                    priorities + span - 1);
        for (int j = 1; j < unitCount; ++j)
            cuts[j] = priorities[j - 1].second;
        sort(cuts + 1, cuts + unitCount);
    }

    int owner[N];
    for (int j = 0; j < unitCount; ++j) {
        Unit& u = units[j];
        u.l = cuts[j] + 1;
        u.r = cuts[j + 1];
        u.head = cur.v[u.l];
        u.tail = cur.v[u.r];
        u.length = u.r - u.l + 1;
        u.out = prefixO[u.r] - prefixO[u.l - 1];
        u.pay = prefixP[u.r] - prefixP[u.l - 1];
        u.earliest = 1;
        u.latest = n;
        u.required = 0;
        for (int p = u.l; p <= u.r; ++p) owner[p] = j;
    }
    for (int j = 0; j < unitCount; ++j) {
        Unit& u = units[j];
        for (int p = u.l; p <= u.r; ++p) {
            int x = cur.v[p], offset = p - u.l;
            u.earliest = max(u.earliest, low[x] - offset);
            u.latest = min(u.latest, high[x] - offset);
            for (int y : pred[x]) {
                int q = pos[y];
                if (q >= left && q <= mergeRight && owner[q] != j)
                    u.required |= u64(1) << owner[q];
            }
        }
    }

    int order[MAX_UNITS];
    iota(order, order + unitCount, 0);
    int pattern = exactSmall ? 0 : rnd(5);
    if (pattern >= 3) {
        for (int j = 1; j < unitCount; ++j)
            swap(order[j], order[rnd(j + 1)]);
    }
    int states = 1;
    for (int h = 0; h < chainCount; ++h) {
        stride[h] = states;
        states *= chainLength + 1;
        cursor[h] = 0;
        for (int k = 0; k < chainLength; ++k) {
            int index = pattern == 2 ? k * chainCount + h : h * chainLength + k;
            chains[h][k] = order[index];
        }
        sort(chains[h], chains[h] + chainLength);
    }
    if (states > MAX_STATES) return true;

    fullMask = (u64(1) << unitCount) - 1;
    mergeCW = linearCostWeight();
    mergeStop = stop;
    interrupted = false;
    visits = 0;
    ++mergeTag;

    unsigned available = solveMerge(0, left, 0, 0);
    if (interrupted) return false;
    if (!available) return true;

    int choice = -1;
    double maximum = NEG;
    while (available) {
        int h = int(countr_zero(available));
        available &= available - 1;
        int x = units[chains[h][0]].head;
        double value = mergeDP[0].score[h]
                     + (costOnly ? 0.0 : link(cur.v[left - 1], x));
        if (value > maximum) {
            maximum = value;
            choice = h;
        }
    }

    Route old = cur;
    int key = 0, destination = left;
    bool changed = false;
    for (int t = 0; t < unitCount; ++t) {
        int h = choice;
        int j = chains[h][cursor[h]++];
        const Unit& u = units[j];
        changed |= j != t;
        memcpy(cur.v + destination, old.v + u.l, sizeof(int) * u.length);
        destination += u.length;
        choice = mergeDP[key].next[h];
        key += stride[h];
    }
    if (changed) finishCandidate(old);
    return true;
}

int candidate[N][FAN], candidateCount[N];
int cycleCuts[8], newPosition[N], trialOrder[N];
bool activeCut[N];
double cycleImprovement, cycleSlack;
int depthLimit, fuel;
Route cycleBest;

// 沿新的有向连接重建若干连续块，提前排除子环和时间窗冲突。
// 在完整检查先后依赖前，先用块前缀和计算精确费用差。
inline void evaluateCycle(int k, double linear) {
    int first = 0;
    for (int i = 1; i < k; ++i)
        if (cycleCuts[i] < cycleCuts[first]) first = i;

    int a = cycleCuts[first], at = first;
    int blockL[8], blockR[8];
    int p = a, accumulated = prefixO[a];
    i64 dc = 0;

    for (int t = 0; t < k - 1; ++t) {
        int target = at + 1 == k ? 0 : at + 1;
        int l = cycleCuts[target], r = n + 1, next = -1;
        for (int j = 0; j < k; ++j) {
            int cut = cycleCuts[j];
            if (cut > l && cut < r) {
                r = cut;
                next = j;
            }
        }
        if (next < 0) return;
        int end = p + r - l;
        if (end > n || p + 1 < low[cur.v[l + 1]] ||
            p + 1 > high[cur.v[l + 1]] ||
            end < low[cur.v[r]] || end > high[cur.v[r]]) return;

        dc += i64(accumulated - prefixO[l]) * (prefixP[r] - prefixP[l]);
        accumulated += prefixO[r] - prefixO[l];
        blockL[t] = l;
        blockR[t] = r;
        p = end;
        at = next;
    }

    int target = at + 1 == k ? 0 : at + 1;
    if (cycleCuts[target] != p || cur.cost + dc > budget) return;
    if (linear - costWeight * dc <= cycleImprovement + 1e-9) return;

    int dg = 0, dr = 0;
    for (int i = 0; i < k; ++i) {
        int j = i + 1 == k ? 0 : i + 1;
        int x = cycleCuts[i], y = cycleCuts[j];
        Edge e = edges[cur.v[x]][cur.v[y + 1]];
        dg += e.gain - used[x].gain;
        dr += e.risk - used[x].risk;
    }
    double delta = scale * log(max(1e-8, double(cur.gain + dg)) /
                               max(1e-8, double(cur.gain)))
                 - riskWeight * dr - costWeight * dc;
    if (delta <= cycleImprovement + 1e-8) return;

    int end = p;
    p = a;
    for (int t = 0; t < k - 1; ++t) {
        for (int i = blockL[t] + 1; i <= blockR[t]; ++i) {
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

// 枚举三、五、七切口连接环，按累计边际收益和分支预算剪枝。
void extendCycle(int depth, double gain) {
    if (--fuel <= 0) return;
    int x = cycleCuts[depth - 1];
    if (depth >= 3 && (depth & 1)) {
        double value = gain + jump[x][cycleCuts[0]];
        if (value > -cycleSlack) evaluateCycle(depth, value);
    }
    if (depth == depthLimit) return;

    int count = candidateCount[x];
    if (depth >= 4) count = min(count, 6);
    for (int i = 0; i < count && fuel > 0; ++i) {
        int y = candidate[x][i];
        if (activeCut[y]) continue;
        double value = gain + jump[x][y];
        if (value < -cycleSlack) continue;
        cycleCuts[depth] = y;
        activeCut[y] = true;
        extendCycle(depth + 1, value);
        activeCut[y] = false;
    }
}

// 按当前排列的旧边损失修正连接收益，搜索跨区域多切口改善。
void cycleSearch(double stop, double typical, int round) {
    if (n < 5 || !haveBest) return;
    int pass = 0;
    while (elapsed() + 0.3 < stop) {
        restore(best);
        int mode = (round + pass) % 3;
        int radius = min(n, mode == 0 ? 40 : (mode == 1 ? 100 : n));
        double distancePenalty = typical * 0.15 / max(1, radius);
        double old[N], average = 0;
        for (int i = 1; i < n; ++i) {
            old[i] = link(cur.v[i], cur.v[i + 1]);
            average += old[i];
        }
        old[0] = old[n] = average / max(1, n - 1);

        for (int i = 0; i <= n; ++i) {
            if ((i & 15) == 0 && elapsed() >= stop) return;
            pair<double, int> top[FAN];
            int count = 0;
            for (int j = 0; j <= n; ++j) {
                int x = cur.v[i], y = cur.v[j + 1];
                if (i == j || !possible[x][y]) {
                    jump[i][j] = NEG;
                    continue;
                }
                double value = (x && y ? link(x, y) : old[0])
                             - 0.5 * (old[i] + old[j]);
                jump[i][j] = value;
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
            for (int j = 0; j < count; ++j) candidate[i][j] = top[j].second;
        }

        cycleImprovement = 0;
        depthLimit = mode == 1 ? 7 : 5;
        cycleSlack = max(1e-8, typical * (0.016 + 0.040 * uniform()));
        int offset = rnd(n + 1);
        for (int t = 0; t <= n; ++t) {
            if ((t & 3) == 0 && elapsed() >= stop) break;
            int a = (t + offset) % (n + 1);
            cycleCuts[0] = a;
            activeCut[a] = true;
            fuel = depthLimit == 7 ? 1650 : 850;
            extendCycle(1, 0.0);
            activeCut[a] = false;
        }
        if (cycleImprovement > 0) {
            restore(cycleBest);
            remember();
        } else if (pass >= 1) break;
        ++pass;
    }
}

// 预算不可行时优先最小化费用，交替执行退火与大邻域精确优化。
void findFeasible() {
    costOnly = true;
    int round = 0;
    while (!haveBest && elapsed() + 0.5 < deadline) {
        restore(cheapest);
        setRegion(1, n);
        double begin = elapsed();
        double duration = max(4.0, (deadline - begin) * (round ? 0.21 : 0.09));
        double stop = min(deadline, begin + duration);
        double length = stop - begin;

        polish(begin + length * 0.08, n);
        if (haveBest) break;
        restore(cheapest);
        double typical = calibrate();
        if (haveBest) break;

        anneal(begin + length * 0.70, typical, round % 2 ? 1.25 : 0.48);
        if (haveBest) break;
        restore(cheapest);
        rotationSearch(begin + length * 0.85, round % 2 ? 100 : 56, 3);
        if (haveBest) break;
        while (elapsed() + 0.15 < stop && !haveBest)
            if (!mergeSearch(stop)) break;
        ++round;
    }
}

// 随机局部重热，固定区域外已有的优质结构。
// 小区域可独立接受较大扰动，保留全局最优排列作为每轮起点。
void regionalSearch(double stop, double typical, double& heat) {
    int failed = 0;
    while (elapsed() + 0.5 < stop) {
        restore(best);
        int mode = rnd(10);
        int length = mode < 3 ? 24 + rnd(40)
                   : mode < 8 ? 58 + rnd(78) : 125 + rnd(115);
        length = min(n, length);
        int left = 1 + rnd(n - length + 1);
        if (!rnd(8)) left = rnd(2) ? 1 : n - length + 1;

        setRegion(left, left + length - 1);
        if (activeCount < 2) {
            if (++failed >= 12) break;
            continue;
        }
        failed = 0;
        double now = elapsed();
        double duration = (0.065 + 0.105 * uniform()) * length;
        double end = min(stop, now + max(1.1, duration));
        double factor = heat * (0.68 + 0.76 * uniform());
        anneal(end, typical, factor, &heat);
    }
}

// 全局退火负责长距离迁移，区域重热负责局部突破。
// 旋转动态规划、多链归并和多切口搜索提供互补的大邻域。
void search() {
    if (n <= 1 || !flexibleCount || elapsed() >= deadline) return;

    if (n <= MAX_CHAINS) {
        costOnly = !haveBest;
        restore(haveBest ? best : cheapest);
        mergeSearch(deadline, true);
        if (haveBest && elapsed() < deadline) {
            costOnly = false;
            restore(best);
            mergeSearch(deadline, true);
        }
    }
    if (!haveBest) findFeasible();
    if (!haveBest || elapsed() >= deadline) return;

    costOnly = false;
    restore(best);
    setRegion(1, n);
    double begin = elapsed();
    double remaining = deadline - begin;
    double initialEnd = begin + remaining * (n >= 160 ? 0.245 : 0.185);

    temperature = 0;
    for (int batch = 0; batch < max(3, n / 12); ++batch) {
        if (elapsed() >= begin + remaining * 0.025) break;
        for (int i = 0; i < 1536; ++i) propose();
    }
    double typical = calibrate();
    anneal(initialEnd, typical, 0.111);

    double heat = 0.057;
    int rounds = n >= 350 ? 6 : (n >= 180 ? 8 : (n >= 80 ? 11 : 17));
    static constexpr double factors[] = {
        0.063, 0.039, 0.081, 0.047, 0.031, 0.069,
        0.044, 0.091, 0.035, 0.056, 0.026, 0.071
    };

    for (int round = 0; round < rounds && elapsed() + 1.0 < deadline; ++round) {
        begin = elapsed();
        double stop = begin + (deadline - begin) / (rounds - round);
        double length = stop - begin;
        restore(best);
        if (round % 2 == 0) typical = calibrate();

        if (round % 8 == 5 && cheapest.cost <= budget) restore(cheapest);
        setRegion(1, n);
        double globalEnd = begin + length * 0.355;
        anneal(globalEnd, typical, factors[round % 12]);

        restore(best);
        double regionEnd = begin + length * 0.755;
        regionalSearch(regionEnd, typical, heat);

        restore(best);
        double localEnd = begin + length * 0.788;
        if (elapsed() < localEnd) polish(localEnd, round % 2 ? 70 : n);

        restore(best);
        double rotationEnd = begin + length * 0.858;
        int width = round % 3 == 0 ? 62 : (round % 3 == 1 ? 108 : 42);
        if (elapsed() < rotationEnd)
            rotationSearch(rotationEnd, width, round % 3 == 2 ? 5 : 3);

        restore(best);
        double mergeEnd = begin + length * 0.949;
        while (elapsed() + 0.12 < mergeEnd) {
            if (!mergeSearch(mergeEnd)) break;
        }
        if (elapsed() < stop)
            cycleSearch(stop, typical, round);

        if (elapsed() + 0.4 < stop) {
            restore(best);
            while (elapsed() + 0.15 < stop)
                if (!mergeSearch(stop)) break;
        }
    }
}

// 独立复核排列完整性、时间窗、全部依赖及整数费用。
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

// 构造多组初解，在统一时间预算内搜索并输出最高分合法排列。
int run() {
    started = Clock::now();
    deadline = max(0.0, double(SEARCH_MS) - 10.0);
    readInput();
    prepareConstraints();

    for (int i = 0; i < 16384; ++i)
        exponentialTable[i] = -log((i + 0.5) / 16384.0);

    bool multiple = construct(0);
    if (multiple && flexibleCount && elapsed() < deadline) {
        prepareCandidates();
        int trials = n >= 300 ? 20 : 30;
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