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
constexpr int GUIDE = 22;
constexpr double INF = 1e90;

const auto started = Clock::now();
double deadline;
u64 seed = 0x8b78952ca478bd31ULL;
double logarithms[16384];

// 统一使用从程序启动开始的毫秒计时。
inline double elapsed() {
    return chrono::duration<double, milli>(Clock::now() - started).count();
}

// 快速生成均匀随机整数。
inline uint32_t random32() {
    seed ^= seed >> 12;
    seed ^= seed << 25;
    seed ^= seed >> 27;
    return uint32_t((seed * 2685821657736338717ULL) >> 32);
}

// 将随机整数映射到指定半开区间。
inline int rnd(int bound) {
    return int((u64(random32()) * unsigned(bound)) >> 32);
}

// 生成开区间内均匀分布的实数。
inline double uniform() {
    return (random32() + 0.5) / 4294967296.0;
}

// 缓冲读取标准输入。
inline int nextChar() {
    static unsigned char buffer[65536];
    static int at = 0, size = 0;
    if (at == size) {
        size = int(fread(buffer, 1, sizeof(buffer), stdin));
        at = 0;
        if (!size) return 0;
    }
    return buffer[at++];
}

// 小数统一转换为千分之一单位，避免累计误差。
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
    double value = -INF;
};

int n, initialLength, edgeCount, quality;
i64 budget, fixedCost;
int output[N], price[N], low[N], high[N];
int topo[N], smith[N], flexibleCount;
vector<int> pred[N], succ[N];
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

// 分离固定费用，保留随任务顺序变化的交叉项。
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

// 计算传递闭包，结合祖先和后继所需的位置收紧时间窗。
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

// 取对数并去掉固定分母，保持合法解的得分顺序。
inline double objective(const Route& r) {
    return scale * log(max(1e-8, double(r.gain)))
         - costWeight * r.cost - riskWeight * r.risk;
}

// 按当前总收益计算相邻边的边际价值。
inline double link(int x, int y) {
    Edge e = edges[x][y];
    return gainWeight * e.gain - riskWeight * e.risk;
}

// 计算超出预算的费用。
inline i64 excess(i64 cost) {
    return max<i64>(0, cost - budget);
}

// 独立保存最低费用排列和最高分合法排列。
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

// 仅更新发生变化的区间及其边界。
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

// 从完整排列重新计算整数指标。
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

// 恢复保存的排列及辅助数据。
inline void restore(const Route& r) {
    cur = r;
    synchronize(1, n);
}

// 优先满足最早饱和的截止期，按正反方向构造多组初解。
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
        double maximum = -INF;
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
        taken[selected] = true;
        cur.v[reverse ? n + 1 - t : t] = selected;
        previous = selected;
        --count[right[selected]];
        for (int y : (reverse ? pred[selected] : succ[selected])) --degree[y];
    }
    rebuild();
    remember();
    return choice;
}

double rowBest[N], colBest[N];
double merit[N][N];

// 排除必定不可相邻的边，估计各端点的替代收益。
void prepareCandidates() {
    double sumMax = 0;
    for (int x = 1; x <= n; ++x) {
        int maximum = 0;
        for (int y = 1; y <= n; ++y)
            maximum = max(maximum, edges[x][y].gain);
        sumMax += maximum;
    }
    expectedGain = haveBest && best.gain > 0
        ? double(best.gain) : max(1.0, quality + sumMax * 0.89);
    double weight = scale / expectedGain;

    fill(rowBest, rowBest + N, -INF);
    fill(colBest, colBest + N, -INF);
    for (int x = 1; x <= n; ++x) {
        for (int y = 1; y <= n; ++y) {
            if (x == y || ancestors[x][y]) continue;
            if (low[x] >= high[y] || high[x] + 1 < low[y]) continue;
            if ((descendants[x] & ancestors[y]).any()) continue;
            possible[x][y] = true;
            Edge e = edges[x][y];
            double w = weight * e.gain - riskWeight * e.risk;
            merit[x][y] = w;
            rowBest[x] = max(rowBest[x], w);
            colBest[y] = max(colBest[y], w);
        }
    }
    for (int x = 1; x <= n; ++x) {
        if (rowBest[x] < -INF / 2) rowBest[x] = 0;
        if (colBest[x] < -INF / 2) colBest[x] = 0;
    }
}

// 三个连续块交换后的费用差可化简为两个乘积。
inline i64 exchangeCost(int a, int b, int c, int d) {
    return i64(prefixO[d] - prefixO[b]) * (prefixP[c] - prefixP[a])
         - i64(prefixP[d] - prefixP[b]) * (prefixO[c] - prefixO[a]);
}

// 验证交换后的窗口及跨块依赖。
inline bool legalExchange(int a, int b, int c, int d) {
    int sx = d - b, sz = c - a, sy = d - c - (b - a);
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

struct Change {
    int a, b, c, d, dg, dr;
    i64 dc;
};

// 先检验四个块端点，再计算精确整数增量。
inline bool inspect(Change& change, int a, int b, int c, int d) {
    const int* v = cur.v;
    if (high[v[b]] < d || low[v[c + 1]] > a + 1) return false;
    if (high[v[a + 1]] < a + 1 + d - b || low[v[d]] > d - c + a)
        return false;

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
    change = {a, b, c, d, dg, dr, exchangeCost(a, b, c, d)};
    return true;
}

inline void perform(const Change& change);

// 使用对数切线上界筛选，最后按真实得分判定。
inline bool exchange(int a, int b, int c, int d) {
    Change change;
    if (!inspect(change, a, b, c, d)) return false;
    int dg = change.dg, dr = change.dr;
    i64 dc = change.dc;
    double delta = -costWeight * dc;
    double threshold = temperature > 0
        ? -temperature * logarithms[random32() & 16383] : 0.0;

    if (!costOnly) {
        delta -= riskWeight * dr;
        if (!probing && (cur.cost > budget || cur.cost + dc > budget)) {
            if (!temperature && cur.cost <= budget) return false;
            delta -= costWeight * penalty *
                     (excess(cur.cost + dc) - excess(cur.cost));
        }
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
    perform(change);
    return true;
}

// 对已经验证的移动更新排列、前缀和及历史最优解。
inline void perform(const Change& change) {
    auto [a, b, c, d, dg, dr, dc] = change;
    int* v = cur.v;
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
}

struct Guide {
    int count;
    int v[GUIDE];

    // 分层抽取高价值候选。
    inline int pick(int rank = -1) const {
        if (!count) return 0;
        if (rank >= 0 && rank < count) return v[rank];
        int k = rnd(10);
        int bound = k < 4 ? 4 : (k < 8 ? 10 : GUIDE);
        return v[rnd(min(count, bound))];
    }

    // 仅排序需要保留的候选前缀。
    void build(pair<double, int>* list, int size) {
        count = min(size, GUIDE);
        if (size > GUIDE)
            nth_element(list, list + GUIDE, list + size);
        sort(list, list + count);
        for (int i = 0; i < count; ++i) v[i] = list[i].second;
    }
};

Guide outGuide[N], inGuide[N];
int regionL, regionR, active[N], activeCount;

// 估计连接相对两个端点最佳替代边的损失。
inline double edgeLoss(int x, int y) {
    return x && y ? 0.5 * (rowBest[x] + colBest[y]) - merit[x][y] : 0.0;
}

// 计算当前切口的薄弱程度。
inline double weakness(int cut) {
    return edgeLoss(cur.v[cut], cur.v[cut + 1]);
}

// 综合迁移费用、连接收益和拆除旧边的机会重建候选表。
void setRegion(int l, int r, double typical = 100.0) {
    regionL = l;
    regionR = r;
    activeCount = 0;
    pair<double, int> out[N], in[N];
    double distanceWeight = typical * (0.00020 + 0.00078 * uniform());
    double travelWeight = rnd(5) < 3 ? costWeight * (0.12 + 0.52 * uniform()) : 0;
    double credit[N]{};
    double strength = rnd(3) ? 0.12 + 0.35 * uniform() : 0;
    if (!costOnly) {
        for (int i = l - 1; i <= r; ++i)
            credit[i] = strength * weakness(i);
    }

    for (int i = l; i <= r; ++i) {
        int x = cur.v[i];
        if (low[x] < high[x]) active[activeCount++] = x;
        if (costOnly) continue;
        int no = 0, ni = 0;
        for (int j = l; j <= r; ++j) {
            int y = cur.v[j];
            if (!possible[x][y] && !possible[y][x]) continue;
            double distance = distanceWeight * min(160, abs(i - j));
            if (travelWeight && abs(i - j) > 2) {
                int a = min(i, j), b = max(i, j);
                i64 o = prefixO[b - 1] - prefixO[a];
                i64 p = prefixP[b - 1] - prefixP[a];
                int u = cur.v[a], v = cur.v[b];
                i64 moveLeft = i64(output[v]) * p - o * price[v];
                i64 moveRight = o * price[u] - i64(output[u]) * p;
                distance += min(typical * 0.22,
                    travelWeight * max<i64>(0, min(moveLeft, moveRight)));
            }
            if (possible[x][y])
                out[no++] = {distance - merit[x][y] + 0.46 * colBest[y]
                             - credit[j - 1], y};
            if (possible[y][x])
                in[ni++] = {distance - merit[y][x] + 0.46 * rowBest[y]
                            - credit[j], y};
        }
        outGuide[x].build(out, no);
        inGuide[x].build(in, ni);
    }
}

// 利用直接依赖、时间窗和区域边界计算单任务移动范围。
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

// 混合短距离、中距离及全范围采样。
inline int distanceSample(int bound) {
    int type = rnd(9);
    if (type < 3) bound = min(bound, 6);
    else if (type < 6) bound = min(bound, 29);
    return 1 + rnd(bound);
}

// 几何分布优先生成短块。
inline int blockSize(int bound) {
    if (bound <= 1) return 1;
    if (!rnd(7)) return 1 + rnd(bound);
    return min(bound, 2 + int(countr_zero(random32() | (1u << 12))));
}

// 给定希望建立的新边，尝试多个第三切口，复用前两个切口。
inline bool scanRotation(int i, int j) {
    int left = regionL - 1, right = regionR;
    int length = 2 + rnd(6);
    bool reverse = random32() & 1;

    if (i < j) {
        for (int side = 0; side < 2; ++side) {
            if (reverse ^ bool(side)) {
                if (high[cur.v[i]] < j) continue;
                int end = max(left, i - length);
                for (int k = i - 1; k >= end; --k)
                    if (exchange(k, i, i, j)) return true;
            } else {
                if (low[cur.v[j + 1]] > i + 1) continue;
                int end = min(right, j + length);
                for (int k = j + 1; k <= end; ++k)
                    if (exchange(i, j, j, k)) return true;
            }
        }
    } else {
        int bound = min(length, i - j - 1);
        for (int t = 1; t <= bound; ++t) {
            int k = reverse ? j + t : i - t;
            if (exchange(j, k, k, i)) return true;
            k = reverse ? i - t : j + t;
            if (2 * t < i - j && exchange(j, k, k, i)) return true;
        }
    }
    return false;
}

// 弱边锦标赛选择切口，随后用一至两条优质新边引导重连。
inline void guidedMove() {
    bool forward = random32() & 1;
    int x = active[rnd(activeCount)];
    if (rnd(10) < 6) {
        double worst = weakness(pos[x] - int(!forward));
        int trials = 1 + rnd(3);
        for (int t = 0; t < trials; ++t) {
            int y = active[rnd(activeCount)];
            double w = weakness(pos[y] - int(!forward));
            if (w > worst) {
                worst = w;
                x = y;
            }
        }
    }

    int i, j;
    if (forward) {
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
    int mode = rnd(12);
    if (mode < 3) {
        scanRotation(i, j);
        return;
    }

    if (mode < 10) {
        int k = -1;
        if (mode < 5 && j > left) {
            int z = outGuide[cur.v[j]].pick();
            if (z) k = pos[z] - 1;
        } else if (mode < 7 && i < right) {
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

// 混合候选引导、单点交换、插入、旋转及非相邻块交换。
inline void propose() {
    int type = rnd(100);
    if (!costOnly && type < 33) {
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
    if (type < 49) {
        int j = right ? i + distance : i - distance;
        int l = min(i, j), r = max(i, j);
        exchange(l - 1, l, r - 1, r);
        return;
    }

    int a, b, c, d;
    if (right) {
        b = i;
        d = i + distance;
        int x = type < 70 ? 1 : blockSize(i - regionL + 1);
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
        int z = type < 70 ? 1 : blockSize(regionR - i + 1);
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

// 从真实可行移动中取损失中位数，自适应标定温度。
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

// 在两个排列具有相同前缀集合的分界处独立吸收改善。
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

namespace Chain {

unsigned locked[N], stamp;

// 从若干活动切口中选出替代损失最大的连接。
inline int pivotCut() {
    int offset = rnd(2);
    int p = pos[active[rnd(activeCount)]] - offset;
    double maximum = weakness(p);
    int trials = rnd(7);
    while (trials--) {
        int q = pos[active[rnd(activeCount)]] - offset;
        double w = weakness(q);
        if (w > maximum) {
            maximum = w;
            p = q;
        }
    }
    return p;
}

// 从切口左端选择希望连接的后继切口。
inline int outgoing(int p, int rank) {
    if (p >= regionL) {
        int x = outGuide[cur.v[p]].pick(rank);
        if (x) return pos[x] - 1;
    }
    return regionL - 1 + rnd(regionR - regionL + 2);
}

// 从切口右端选择希望连接的前驱切口。
inline int incoming(int p, int rank) {
    if (p < regionR) {
        int x = inGuide[cur.v[p + 1]].pick(rank);
        if (x) return pos[x];
    }
    return regionL - 1 + rnd(regionR - regionL + 2);
}

// 连续修复重连产生的弱边，整条链共用一个接受阈值。
// 每步只保留一个待修复切口，防止后续移动破坏已建立的优质边。
void attempt(double typical) {
    int l = regionL - 1, r = regionR;
    int pivot = pivotCut();
    int depth = 2 + rnd(5);
    if (!temperature && !rnd(4)) depth += 2;
    double target = cur.value - temperature * 0.63 *
                    logarithms[random32() & 16383] + 1e-8;
    double floorValue = target - typical * (0.015 + 0.090 * uniform());
    double noise = typical * (0.004 + 0.032 * uniform());
    double recovery = 0.86 + 0.24 * uniform();
    Route original = cur;
    int first = r, last = l;
    ++stamp;

    for (int step = 0; step < depth; ++step) {
        int* v = cur.v;
        Change finish{}, next{};
        int open = 0;
        double bestEnd = target, bestRank = floorValue;

        auto consider = [&](int a, int b, int c, int d) {
            if (locked[v[a]] == stamp || locked[v[b]] == stamp ||
                locked[v[c]] == stamp || locked[v[d]] == stamp) return;
            Change m;
            if (!inspect(m, a, b, c, d)) return;
            i64 nc = cur.cost + m.dc;
            double upper = cur.value + gainWeight * m.dg
                         - riskWeight * m.dr - costWeight * m.dc;
            bool checked = false;
            if (nc <= budget && upper > bestEnd) {
                if (!legalExchange(a, b, c, d)) return;
                checked = true;
                double exact = scale * log(max(1e-8, double(cur.gain + m.dg)))
                             - riskWeight * (cur.risk + m.dr) - costWeight * nc;
                if (exact > bestEnd) {
                    bestEnd = exact;
                    finish = m;
                    return;
                }
            }
            if (finish.d || step + 1 == depth) return;

            int broken = v[a];
            double worst = edgeLoss(v[a], v[c + 1]);
            auto inspectEdge = [&](int x, int y) {
                double w = edgeLoss(x, y);
                if (w > worst) {
                    worst = w;
                    broken = x;
                }
            };
            inspectEdge(v[b], v[d + 1]);
            if (b == c) inspectEdge(v[d], v[a + 1]);
            else {
                inspectEdge(v[d], v[b + 1]);
                inspectEdge(v[c], v[a + 1]);
            }
            double rank = upper + recovery * worst
                        - costWeight * min(15.0, penalty) * excess(nc);
            if (rank + noise <= bestRank) return;
            rank += noise * uniform();
            if (rank <= bestRank || (!checked && !legalExchange(a, b, c, d)))
                return;
            bestRank = rank;
            next = m;
            open = broken;
        };

        auto rotate = [&](int j, int k) {
            if (pivot < j && j < k) consider(pivot, j, j, k);
            else if (j < k && k < pivot) consider(j, k, k, pivot);
            else if (k < pivot && pivot < j) consider(k, pivot, pivot, j);
        };

        int fan = 4 + rnd(4);
        int out[8], in[8];
        for (int h = 0; h < fan; ++h) {
            out[h] = outgoing(pivot, h < 3 ? h : -1);
            in[h] = incoming(pivot, h < 3 ? h : -1);
        }
        for (int h = 0; h < fan; ++h) {
            int j = out[h], k = in[h];
            if (j != pivot && locked[v[j]] != stamp) {
                for (int t = 0; t < fan; ++t) rotate(j, in[t]);
                rotate(j, outgoing(j, 0));
                rotate(j, outgoing(j, -1));
                if (pivot < j) {
                    if (j < r) rotate(j, j + 1);
                    if (pivot > l) rotate(j, pivot - 1);
                } else if (j + 1 < pivot) {
                    rotate(j, j + 1);
                    rotate(j, pivot - 1);
                }
                int a = min(j, pivot), c = max(j, pivot);
                if (c < r) {
                    int len = min({1 + rnd(3), c - a, r - c});
                    consider(a, a + len, c, c + len);
                }
                if (a > l) consider(a - 1, a, c - 1, c);
            }
            if (k != pivot && locked[v[k]] != stamp) {
                rotate(incoming(k, 0), k);
                rotate(incoming(k, -1), k);
                if (k < pivot) {
                    if (pivot < r) rotate(pivot + 1, k);
                    if (k > l) rotate(k - 1, k);
                } else if (pivot + 1 < k) {
                    rotate(pivot + 1, k);
                    rotate(k - 1, k);
                }
            }
        }
        if (finish.d) {
            perform(finish);
            return;
        }
        if (!next.d) break;
        first = min(first, next.a);
        last = max(last, next.d);
        locked[v[next.a]] = locked[v[next.b]] = stamp;
        locked[v[next.c]] = locked[v[next.d]] = stamp;
        locked[open] = 0;
        perform(next);
        pivot = pos[open];
    }
    if (first < last) {
        cur = original;
        synchronize(first + 1, last);
    }
}

} // namespace Chain

// 按实测耗时分配普通移动与连续重连，动态调节温度和预算惩罚。
void anneal(double stop, double typical, double factor, double* adaptive = nullptr) {
    double begin = elapsed();
    if (!activeCount || begin >= stop) return;

    double endFactor = costOnly ? 0.004 : min(0.014, factor * 0.32);
    double cooling = log(endFactor / factor);
    double startT = typical * factor;
    int initialNext[N]{};
    if (adaptive)
        for (int i = regionL - 1; i <= regionR; ++i)
            initialNext[cur.v[i]] = cur.v[i + 1];

    int stranded = 0, batches = 0;
    bool measured = false, recovered = false;
    double now = begin, chainTime = 0;
    while (now < stop) {
        double progress = (now - begin) / (stop - begin);
        temperature = startT * exp(cooling * progress);
        if (progress > 0.87)
            temperature *= max(0.0, (1.0 - progress) / 0.13);

        if (adaptive && !measured && progress >= 0.23) {
            int changed = 0;
            for (int i = regionL - 1; i <= regionR; ++i)
                changed += initialNext[cur.v[i]] != cur.v[i + 1];
            double ratio = double(changed) / (regionR - regionL + 2);
            *adaptive = clamp(*adaptive * exp(0.35 * (0.40 - ratio)),
                              0.024, 0.16);
            measured = true;
        }

        if (!costOnly && !recovered && progress > 0.76) {
            recovered = true;
            combineRegions();
            if (cur.cost > budget || cur.value < best.value - typical * 0.72)
                restore(best);
        }

        if (!costOnly && activeCount >= 6 && cur.cost <= budget &&
            progress > 0.13) {
            double allocation = (progress - 0.13) * (stop - begin)
                              * (adaptive ? 0.25 : 0.34);
            if (chainTime < allocation) {
                double mark = elapsed();
                int count = progress < 0.43 ? 3 : 6;
                for (int h = 0; h < count; ++h) {
                    if (h && elapsed() >= stop) break;
                    Chain::attempt(typical);
                }
                now = elapsed();
                chainTime += now - mark;
                if (now >= stop) break;
            }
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

// 零温度按距离递增扫描常见邻域。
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
            if (d >= 4 && d <= 60) {
                exchange(i - 1, i + 1, i + 1, j);
                exchange(i - 1, j - 2, j - 2, j);
                exchange(i - 1, i + 1, j - 2, j);
            }
            if (d >= 6 && d <= 24) {
                exchange(i - 1, i + 2, i + 2, j);
                exchange(i - 1, j - 3, j - 3, j);
            }
        }
    }
}

// 选择弱连接附近的区间，并保留一定的均匀采样概率。
int chooseLeft(int length) {
    if (length >= n) return 1;
    if (costOnly || rnd(10) < 4) return 1 + rnd(n - length + 1);
    if (!rnd(9)) return rnd(2) ? 1 : n - length + 1;
    int pivot = 1 + rnd(n - 1);
    double worst = weakness(pivot);
    int trials = 3 + rnd(8);
    for (int i = 0; i < trials; ++i) {
        int p = 1 + rnd(n - 1);
        double w = weakness(p);
        if (w > worst) {
            worst = w;
            pivot = p;
        }
    }
    return clamp(pivot - length / 4 - rnd(max(1, length / 2)),
                 1, n - length + 1);
}

namespace Local {

constexpr int K = 48;
constexpr int HASH_BITS = 18;
constexpr int HASH_SIZE = 1 << HASH_BITS;
constexpr double FORBIDDEN = 1e50;

struct Unit {
    int l, r, head, tail, length;
    int out, pay, oldOut, earliest, latest;
    u64 required, after;
};

struct Memo {
    u64 key;
    double value;
    i64 cost;
    unsigned tag;
};

Unit unit[K + 2];
Memo memo[HASH_SIZE];

int m, leftEnd, rightEnd, span;
bool backwards;
double cw, stopTime;
int visits, visitLimit;
bool interrupted;
unsigned tag;
u64 full, late[N];

double reduced[K + 2][K + 2];
double floorCost[K + 2][K + 2];
double inversion[K + 2][K + 2];
u64 positive[K + 2];

int rowMatch[K + 2], colMatch[K + 2];
double rowSecond[K + 2], colSecond[K + 2];
int choices[K + 2][K + 2], choiceCount[K + 2];
int path[K + 2], answer[K + 2];

double improvement;
bool changed;
int arcGain[K + 2][K + 2], oldGain;
double repair[K + 2][K + 2];

// 返回任务对应的位掩码。
inline u64 bit(int i) {
    return u64(1) << i;
}

// 反向搜索时同时交换边的两个端点。
inline double connection(int i, int j) {
    if (costOnly) return 0;
    int x = i == m ? cur.v[backwards ? rightEnd + 1 : leftEnd - 1]
                   : unit[i].tail;
    int y = j == m ? cur.v[backwards ? leftEnd - 1 : rightEnd + 1]
                   : unit[j].head;
    Edge e = backwards ? edges[y][x] : edges[x][y];
    arcGain[i][j] = e.gain;
    return gainWeight * e.gain - riskWeight * e.risk;
}

// 估计当前块放在剩余块之前产生的全部额外费用。
inline double orderLoss(int i, u64 remaining) {
    double value = 0;
    u64 bits = positive[i] & remaining;
    while (bits) {
        int j = int(countr_zero(bits));
        bits &= bits - 1;
        value += inversion[i][j];
    }
    return value;
}

// 将区间分成可整体移动的任务块，并计算块级窗口及依赖闭包。
void prepareUnits(int count, int length, double typical) {
    m = count;
    span = length;
    leftEnd = chooseLeft(span);
    rightEnd = leftEnd + span - 1;
    backwards = random32() & 1;
    full = bit(m) - 1;

    int cuts[K + 2];
    cuts[0] = leftEnd - 1;
    cuts[m] = rightEnd;

    if (span == m) {
        for (int j = 1; j < m; ++j) cuts[j] = cuts[0] + j;
    } else {
        pair<double, int> rank[N];
        double noise = max(1e-7, typical) *
            (rnd(4) ? 0.10 + 0.52 * uniform() : 0.022 + 0.085 * uniform());
        for (int p = leftEnd; p < rightEnd; ++p) {
            double w = costOnly ? 0.0 : -weakness(p);
            rank[p - leftEnd] = {w + noise * uniform(), p};
        }
        nth_element(rank, rank + m - 1, rank + span - 1);
        for (int j = 1; j < m; ++j) cuts[j] = rank[j - 1].second;
        sort(cuts + 1, cuts + m);
    }

    int owner[N];
    int accumulated = 0;
    for (int j = 0; j < m; ++j) {
        int k = backwards ? m - 1 - j : j;
        Unit& u = unit[j];
        u.l = cuts[k] + 1;
        u.r = cuts[k + 1];
        u.length = u.r - u.l + 1;
        u.head = cur.v[backwards ? u.r : u.l];
        u.tail = cur.v[backwards ? u.l : u.r];
        u.out = prefixO[u.r] - prefixO[u.l - 1];
        u.pay = prefixP[u.r] - prefixP[u.l - 1];
        if (backwards) swap(u.out, u.pay);
        u.oldOut = accumulated;
        accumulated += u.out;
        u.earliest = 0;
        u.latest = span - u.length;
        u.required = u.after = 0;
        for (int p = u.l; p <= u.r; ++p) owner[p] = j;
    }

    for (int j = 0; j < m; ++j) {
        Unit& u = unit[j];
        for (int p = u.l; p <= u.r; ++p) {
            int x = cur.v[p];
            int offset = backwards ? u.r - p : p - u.l;
            int lo = backwards ? rightEnd - high[x] : low[x] - leftEnd;
            int hi = backwards ? rightEnd - low[x] : high[x] - leftEnd;
            u.earliest = max(u.earliest, lo - offset);
            u.latest = min(u.latest, hi - offset);
            for (int y : (backwards ? succ[x] : pred[x])) {
                int q = pos[y];
                if (q >= leftEnd && q <= rightEnd && owner[q] != j)
                    u.required |= bit(owner[q]);
            }
        }
        for (int i = 0; i < j; ++i) {
            if (u.earliest + u.length > unit[i].latest)
                u.required |= bit(i);
        }

        u64 req = u.required;
        while (req) {
            int i = int(countr_zero(req));
            req &= req - 1;
            u.required |= unit[i].required;
            u.earliest = max(u.earliest, unit[i].earliest + unit[i].length);
        }
        int total = 0;
        req = u.required;
        while (req) {
            int i = int(countr_zero(req));
            req &= req - 1;
            unit[i].after |= bit(j);
            total += unit[i].length;
        }
        u.earliest = max(u.earliest, total);
    }

    fill(late, late + span + 1, u64(0));
    for (int i = m - 1; i >= 0; --i) {
        Unit& u = unit[i];
        int total = 0;
        u64 after = u.after;
        while (after) {
            int j = int(countr_zero(after));
            after &= after - 1;
            total += unit[j].length;
            u.latest = min(u.latest, unit[j].latest - u.length);
        }
        u.latest = min(u.latest, span - u.length - total);
        if (u.latest + 1 <= span)
            late[max(0, u.latest + 1)] |= bit(i);
    }
    for (int t = 1; t <= span; ++t) late[t] |= late[t - 1];
}

// 用匈牙利算法求连接分配松弛的对偶变量和最优匹配。
void assignmentBound() {
    int size = m + 1;
    double a[K + 3]{}, b[K + 3]{}, dist[K + 3];
    int match[K + 3]{}, from[K + 3];
    bool seen[K + 3];

    for (int root = 1; root <= size; ++root) {
        match[0] = root;
        int col = 0;
        fill(dist, dist + size + 1, INF);
        fill(seen, seen + size + 1, false);
        do {
            seen[col] = true;
            int row = match[col], next = 0;
            double delta = INF;
            for (int j = 1; j <= size; ++j) {
                if (seen[j]) continue;
                double value = reduced[row - 1][j - 1] - a[row] - b[j];
                if (value < dist[j]) {
                    dist[j] = value;
                    from[j] = col;
                }
                if (dist[j] < delta) {
                    delta = dist[j];
                    next = j;
                }
            }
            for (int j = 0; j <= size; ++j) {
                if (seen[j]) {
                    a[match[j]] += delta;
                    b[j] -= delta;
                } else dist[j] -= delta;
            }
            col = next;
        } while (match[col]);

        do {
            int prev = from[col];
            match[col] = match[prev];
            col = prev;
        } while (col);
    }

    for (int j = 0; j <= m; ++j) {
        int i = match[j + 1] - 1;
        rowMatch[i] = j;
        colMatch[j] = i;
    }
    for (int i = 0; i <= m; ++i)
        for (int j = 0; j <= m; ++j)
            reduced[i][j] = max(0.0, reduced[i][j] - a[i + 1] - b[j + 1]);

    // 在匹配边两侧平衡对偶松弛量，增强部分路径的下界。
    for (int pass = 0; pass < 2; ++pass) {
        for (int i = 0; i <= m; ++i) {
            int j = rowMatch[i];
            double r = INF, c = INF;
            for (int k = 0; k <= m; ++k) {
                if (k != j) r = min(r, reduced[i][k]);
                if (k != i) c = min(c, reduced[k][j]);
            }
            if (r > 1e30 || c > 1e30) continue;
            double shift = (r - c) * 0.5;
            for (int k = 0; k <= m; ++k) {
                if (k != j) reduced[i][k] -= shift;
                if (k != i) reduced[k][j] += shift;
            }
        }
    }
    for (int i = 0; i <= m; ++i) {
        rowSecond[i] = colSecond[i] = INF;
        for (int j = 0; j <= m; ++j) {
            if (rowMatch[i] != j)
                rowSecond[i] = min(rowSecond[i], reduced[i][j]);
            if (colMatch[i] != j)
                colSecond[i] = min(colSecond[i], reduced[j][i]);
        }
        rowSecond[i] = min(1e15, max(0.0, rowSecond[i]));
        colSecond[i] = min(1e15, max(0.0, colSecond[i]));
    }

    // 收缩匹配边，最短交替路给出断开匹配后的必要修复费用。
    for (int i = 0; i <= m; ++i)
        for (int j = 0; j <= m; ++j)
            repair[i][j] = i == j ? 0.0 : max(0.0, reduced[i][rowMatch[j]]);
    for (int k = 0; k <= m; ++k) {
        for (int i = 0; i <= m; ++i) {
            double base = repair[i][k];
            if (i == k || base > 1e30) continue;
            for (int j = 0; j <= m; ++j)
                repair[i][j] = min(repair[i][j], base + repair[k][j]);
        }
    }
}

// 对断开的匹配计算交替路下界，两对端点时枚举两种配对方式。
inline double repairBound(u64 broken, u64 rows) {
    u64 starts = broken & rows, ends = broken & ~rows;
    if (!starts || !ends) return 0;
    int a = int(countr_zero(starts)), b = int(countr_zero(ends));
    u64 otherStarts = starts & (starts - 1);
    u64 otherEnds = ends & (ends - 1);
    if (!otherStarts || !otherEnds) return repair[a][b];
    if (!(otherStarts & (otherStarts - 1))) {
        int c = int(countr_zero(otherStarts));
        int d = int(countr_zero(otherEnds));
        return min(repair[a][b] + repair[c][d],
                   repair[a][d] + repair[c][b]);
    }
    double total = 0;
    while (starts) {
        int i = int(countr_zero(starts));
        starts &= starts - 1;
        double minimum = INF;
        for (u64 q = ends; q; q &= q - 1)
            minimum = min(minimum, repair[i][countr_zero(q)]);
        total += minimum;
    }
    return total;
}

// 将费用分解为固定项和逆序损失，并把必付损失计入连接下界。
double prepareBound() {
    cw = costWeight;
    if (!costOnly && costWeight * (budget - cur.cost) < 18.0 && !rnd(3))
        cw *= 1.0 + min(5.0, penalty) * uniform();

    for (int i = 0; i <= m; ++i) {
        positive[i] = 0;
        for (int j = 0; j <= m; ++j) {
            inversion[i][j] = 0;
            if (i == m || j == m || i == j) continue;
            if ((unit[i].required | unit[i].after) & bit(j)) continue;
            i64 delta = i64(unit[i].out) * unit[j].pay
                      - i64(unit[j].out) * unit[i].pay;
            if (delta > 0) {
                positive[i] |= bit(j);
                inversion[i][j] = cw * double(delta);
            }
        }
    }

    for (int i = 0; i <= m; ++i) {
        for (int j = 0; j <= m; ++j) {
            bool legal = i != j;
            if (i == m && j < m) {
                legal = !unit[j].required && unit[j].earliest == 0;
            } else if (j == m && i < m) {
                legal = !unit[i].after &&
                        unit[i].latest >= span - unit[i].length;
            } else if (i < m && j < m) {
                legal = legal && !(unit[i].required & bit(j))
                     && !(unit[i].after & unit[j].required)
                     && unit[i].earliest + unit[i].length <= unit[j].latest
                     && unit[i].latest + unit[i].length >= unit[j].earliest;
            }
            double base = 0;
            if (!costOnly && legal && i < m && j < m)
                base = inversion[i][j] + orderLoss(i, unit[j].after);
            floorCost[i][j] = base;
            reduced[i][j] = legal ? base - connection(i, j) : FORBIDDEN;
        }
    }

    if (!costOnly) assignmentBound();

    for (int i = 0; i <= m; ++i) {
        choiceCount[i] = 0;
        for (int j = 0; j <= m; ++j) {
            if (reduced[i][j] > 1e30) continue;
            reduced[i][j] -= floorCost[i][j];
            if (j < m) choices[i][choiceCount[i]++] = j;
        }
        sort(choices[i], choices[i] + choiceCount[i], [&](int x, int y) {
            if (costOnly) {
                i64 a = i64(unit[x].out) * unit[y].pay;
                i64 b = i64(unit[y].out) * unit[x].pay;
                return a != b ? a < b : x < y;
            }
            return reduced[i][x] < reduced[i][y];
        });
    }

    double allowance = reduced[m][0];
    oldGain = costOnly ? 0 : arcGain[m][0];
    u64 remaining = full;
    for (int i = 0; i < m; ++i) {
        remaining ^= bit(i);
        allowance += orderLoss(i, remaining) + reduced[i][i + 1];
        if (!costOnly) oldGain += arcGain[i][i + 1];
    }
    allowance += (cw - costWeight) * max<i64>(0, budget - cur.cost);
    return max(0.0, allowance);
}

// 深搜块排列，以对偶下界、窗口、依赖及同状态支配关系剪枝。
// 匹配端点被拆开时，额外计入它们必需使用替代边的最低损失。
void dfs(int last, u64 remaining, int position, int accumulated,
         i64 dc, double allowance, double rowDebt, double colDebt,
         int depth, u64 broken) {
    if (++visits >= visitLimit ||
        ((visits & 511) == 0 && elapsed() >= stopTime)) {
        interrupted = true;
        return;
    }

    if (!remaining) {
        i64 cost = cur.cost + dc;
        if (!costOnly && cost > budget) return;
        double delta = allowance - reduced[last][m];
        if (!costOnly) delta -= (cw - costWeight) * (budget - cost);
        if (delta <= improvement + 1e-8) return;
        if (!costOnly) {
            int g = arcGain[m][path[0]] + arcGain[last][m];
            for (int t = 1; t < m; ++t)
                g += arcGain[path[t - 1]][path[t]];
            int dg = g - oldGain;
            delta += scale * log(max(1e-8, double(cur.gain + dg)) /
                                 max(1e-8, double(cur.gain))) - gainWeight * dg;
        }
        if (delta > improvement + 1e-8) {
            improvement = delta;
            memcpy(answer, path, sizeof(int) * m);
            changed = true;
            if (costOnly && cost <= budget) interrupted = true;
        }
        return;
    }

    if ((late[position] & remaining) ||
        allowance <= improvement + max(rowDebt, colDebt) + 1e-9) return;

    double available = allowance - orderLoss(last, remaining);
    u64 key = remaining | (u64(costOnly ? 0 : last + 1) << 50);
    unsigned index = unsigned((key * 0x9e3779b97f4a7c15ULL) >> (64 - HASH_BITS));
    Memo& cell = memo[index];
    double stateValue = costOnly ? available : allowance;
    if (cell.tag == tag && cell.key == key &&
        cell.value >= stateValue - 1e-9 &&
        (costOnly || cell.cost <= dc || cur.cost < budget * 0.95))
        return;
    cell = {key, stateValue, dc, tag};

    u64 rows = remaining | bit(last);
    u64 cols = remaining | bit(m);
    if (!costOnly && broken &&
        allowance <= improvement + repairBound(broken, rows) + 1e-9)
        return;
    for (int h = 0; h < choiceCount[last]; ++h) {
        int j = choices[last][h];
        double nextValue = available - reduced[last][j];
        if (!costOnly && nextValue <= improvement + 1e-9) break;
        if (!(remaining & bit(j))) continue;
        const Unit& u = unit[j];
        if (u.required & remaining) continue;
        if (position < u.earliest || position > u.latest) continue;
        u64 rest = remaining ^ bit(j);
        if (late[position + u.length] & rest) continue;

        double rd = rowDebt, cd = colDebt;
        if (!costOnly && rowMatch[last] != j) {
            int partnerCol = rowMatch[last];
            int partnerRow = colMatch[j];
            if (cols & bit(partnerCol)) cd += colSecond[partnerCol];
            else rd -= rowSecond[last];
            if (rows & bit(partnerRow)) rd += rowSecond[partnerRow];
            else cd -= colSecond[j];
            rd = max(0.0, rd);
            cd = max(0.0, cd);
            if (nextValue <= improvement + max(rd, cd) + 1e-9) continue;
        }

        path[depth] = j;
        i64 nextCost = dc + i64(accumulated - u.oldOut) * u.pay;
        u64 nextBroken = costOnly ? 0 :
            broken ^ bit(last) ^ bit(colMatch[j]);
        dfs(j, rest, position + u.length, accumulated + u.out,
            nextCost, nextValue, rd, cd, depth + 1, nextBroken);
        if (interrupted) return;
    }
}

// 在选定区间运行限量分支定界，结果使用原始非线性目标复核。
bool optimize(double stop, int count, int length, double typical, int limit) {
    if (elapsed() >= stop || count < 2) return false;
    prepareUnits(count, length, typical);
    double allowance = prepareBound();
    if (elapsed() >= stop) return false;

    visits = 0;
    visitLimit = limit;
    stopTime = stop;
    interrupted = changed = false;
    improvement = 0;
    ++tag;

    if (allowance > 1e-8)
        dfs(m, full, 0, 0, 0, allowance, 0, 0, 0, 0);

    if (changed) {
        Route old = cur;
        int destination = leftEnd;
        for (int t = 0; t < m; ++t) {
            int j = answer[backwards ? m - 1 - t : t];
            const Unit& u = unit[j];
            memcpy(cur.v + destination, old.v + u.l, sizeof(int) * u.length);
            destination += u.length;
        }
        rebuild();
        remember();
        if (costOnly ? cur.cost > old.cost
                     : (cur.cost > budget || cur.value < old.value))
            restore(old);
    }
    return !interrupted;
}

// 根据上一次搜索是否完成，自适应改变区间宽度和保留块比例。
void search(double stop, double typical, int round) {
    static int widths[2] = {20, 17};
    int iteration = 0;
    while (elapsed() + 0.12 < stop) {
        int mode = rnd(10) < 4;
        int count = min(n, clamp(widths[mode] + rnd(5) - 2, 8, K));
        int length = count;
        if (mode && n > count)
            length += 1 + rnd(min(n - count, count * 2));
        int limit = 9000 + rnd(19000);
        if (!iteration && round % 3 == 0) limit *= 3;
        if (costOnly) limit *= 2;

        bool completed = optimize(stop, count, length, typical, limit);
        if (costOnly && haveBest) return;
        if (completed && visits < limit / 3)
            widths[mode] = min(K, widths[mode] + 2);
        else if (!completed)
            widths[mode] = max(10, widths[mode] - 2);
        ++iteration;
        if (n <= 10 && completed && count == n) break;
    }
}

} // namespace Local

// 零温度反复尝试连续重连，交替覆盖全局和薄弱区域。
void chainPolish(double stop, double typical) {
    if (n < 6 || elapsed() + 0.3 >= stop) return;
    temperature = 0;
    int failures = 0;
    while (elapsed() + 0.18 < stop) {
        restore(best);
        int length = min(n, rnd(4) ? 40 + rnd(145) : n);
        int l = chooseLeft(length);
        setRegion(l, l + length - 1, typical);
        if (activeCount < 4) {
            if (++failures >= 8) return;
            continue;
        }
        failures = 0;
        int attempts = 72 + rnd(80);
        if (length == n) attempts += 120;
        while (attempts-- && elapsed() < stop)
            Chain::attempt(typical);
    }
}

// 预算不可行时优先降低费用，并用大邻域搜索突破局部费用极小值。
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
        anneal(begin + length * 0.70, typical, round % 2 ? 1.25 : 0.48);
        if (haveBest) break;

        restore(cheapest);
        Local::search(stop, typical, round);
        ++round;
    }
}

// 局部重热固定外部结构，优先选择仍存在弱连接的区域。
void regionalSearch(double stop, double typical, double& heat) {
    int failed = 0;
    while (elapsed() + 0.45 < stop) {
        restore(best);
        int mode = rnd(12);
        int length = mode < 4 ? 20 + rnd(38)
                   : mode < 10 ? 52 + rnd(77) : 118 + rnd(116);
        length = min(n, length);
        int left = chooseLeft(length);
        setRegion(left, left + length - 1, typical);
        if (activeCount < 2) {
            if (++failed >= 12) break;
            continue;
        }
        failed = 0;
        double now = elapsed();
        double duration = (0.055 + 0.102 * uniform()) * length;
        double end = min(stop, now + max(1.0, duration));
        double factor = heat * (0.66 + 0.78 * uniform());
        anneal(end, typical, factor, &heat);
    }
}

// 交替执行全局退火、区域重热、分支定界与连续重连。
void search() {
    if (n <= 1 || !flexibleCount || elapsed() >= deadline) return;

    if (n <= 22) {
        costOnly = !haveBest;
        restore(haveBest ? best : cheapest);
        double stop = min(deadline, elapsed() + 0.12 * (deadline - elapsed()));
        Local::optimize(stop, n, n, 100.0, 1800000);
    }
    if (!haveBest) findFeasible();
    if (!haveBest || elapsed() >= deadline) return;

    costOnly = false;
    restore(best);
    prepareCandidates();
    setRegion(1, n);
    double begin = elapsed();
    double remaining = deadline - begin;
    double initialEnd = begin + remaining * (n >= 160 ? 0.225 : 0.165);

    temperature = 0;
    for (int batch = 0; batch < max(3, n / 12); ++batch) {
        if (elapsed() >= begin + remaining * 0.025) break;
        for (int i = 0; i < 1536; ++i) propose();
    }
    double typical = calibrate();
    anneal(initialEnd, typical, 0.111);
    if (elapsed() + 3.0 < deadline) prepareCandidates();

    double heat = 0.057;
    int rounds = n >= 350 ? 7 : (n >= 180 ? 9 : (n >= 80 ? 12 : 18));
    static constexpr double factors[] = {
        0.064, 0.039, 0.082, 0.047, 0.031, 0.070,
        0.044, 0.093, 0.036, 0.056, 0.027, 0.072
    };

    for (int round = 0; round < rounds && elapsed() + 1.0 < deadline; ++round) {
        begin = elapsed();
        double stop = begin + (deadline - begin) / (rounds - round);
        double length = stop - begin;

        restore(best);
        if (round % 2 == 0) typical = calibrate();
        if (round && round % 4 == 0 &&
            abs(double(best.gain) - expectedGain) > 0.015 * expectedGain)
            prepareCandidates();
        if (round % 9 == 5 && cheapest.cost <= budget) restore(cheapest);
        setRegion(1, n, typical);
        anneal(begin + length * 0.345, typical, factors[round % 12]);

        regionalSearch(begin + length * 0.695, typical, heat);

        restore(best);
        double localEnd = begin + length * 0.733;
        if (elapsed() < localEnd) polish(localEnd, round % 2 ? 75 : n);

        restore(best);
        double branchEnd = begin + length * 0.949;
        Local::search(branchEnd, typical, round);
        if (elapsed() < stop) chainPolish(stop, typical);
    }
}

// 最终独立复核排列完整性、全部依赖、位置窗口和整数费用。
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

// 初始化所有搜索阶段，输出历史最高分合法排列。
int run() {
    deadline = max(0.0, double(SEARCH_MS) - 12.0);
    readInput();
    prepareConstraints();

    for (int i = 0; i < 16384; ++i)
        logarithms[i] = -log((i + 0.5) / 16384.0);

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