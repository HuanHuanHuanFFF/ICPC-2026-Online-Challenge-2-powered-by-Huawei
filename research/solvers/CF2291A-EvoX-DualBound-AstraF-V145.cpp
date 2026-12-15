#include <algorithm>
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

constexpr int N = 505, G = 22;
constexpr double INF = 1e90;
const auto started = Clock::now();
double deadline;
u64 seed = 0x8b78952ca478bd31ULL;
double logs[16384];

// 计时从程序启动开始，包含输入和预处理。
inline double elapsed() {
    return chrono::duration<double, milli>(Clock::now() - started).count();
}

// 生成快速均匀随机数。
inline uint32_t random32() {
    seed ^= seed >> 12;
    seed ^= seed << 25;
    seed ^= seed >> 27;
    return uint32_t((seed * 2685821657736338717ULL) >> 32);
}

// 乘法高位映射到整数区间。
inline int rnd(int n) {
    return int((u64(random32()) * unsigned(n)) >> 32);
}

// 返回开区间内的均匀实数。
inline double uniform() {
    return (random32() + 0.5) / 4294967296.0;
}

// 缓冲读取标准输入。
inline int nextChar() {
    static unsigned char buf[65536];
    static int at = 0, size = 0;
    if (at == size) {
        size = int(fread(buf, 1, sizeof(buf), stdin));
        at = 0;
        if (!size) return 0;
    }
    return buf[at++];
}

// 小数按千分之一精确读取。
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
            int f = 100;
            c = nextChar();
            while (c >= '0' && c <= '9') {
                x += (c - '0') * f;
                f /= 10;
                c = nextChar();
            }
        }
    }
    return x;
}

struct Edge {
    int g, r;
};

struct Route {
    int v[N]{};
    int gain = 0, risk = 0;
    i64 cost = 0;
    double value = -INF;
};

int n, quality, edgeCount, flexible;
int output[N], price[N], low[N], high[N];
int topo[N], smith[N], pos[N], sumO[N], sumP[N], work[N];
i64 budget, fixedCost;
Edge edge[N][N], used[N];
vector<int> pred[N], succ[N];
bitset<N> ancestors[N], descendants[N];
bool possible[N][N];

Route cur, best, cheap;
bool haveBest, haveCheap, costOnly;
double scale, cw, rw, gw, expected;
double temperature, penalty = 1.0;
double merit[N][N], rowBest[N], colBest[N];

// 分离固定费用与排列相关的输出价格交叉项。
void readInput() {
    n = int(readNumber());
    int initial = int(readNumber());
    budget = readNumber();
    for (int i = 1; i <= n; ++i) {
        quality += int(readNumber(true));
        output[i] = int(readNumber());
        price[i] = int(readNumber());
        int q = int(readNumber());
        fixedCost += i64(initial) * price[i] + i64(q) * output[i];
    }
    double sumMax = 0;
    for (int i = 1; i <= n; ++i) {
        int mx = 0;
        for (int j = 1; j <= n; ++j) {
            edge[i][j].g = int(readNumber(true));
            mx = max(mx, edge[i][j].g);
        }
        sumMax += mx;
    }
    for (int i = 1; i <= n; ++i)
        for (int j = 1; j <= n; ++j)
            edge[i][j].r = int(readNumber(true));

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
    cw = scale / budget;
    rw = scale * 0.000002;
    expected = max(1.0, quality + 0.89 * sumMax);
}

// 传播传递闭包，利用祖先及后继占用的位置收紧窗口。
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
            if (!--degree[y]) topo[tail++] = y;
        }
    }
    for (int i = n - 1; i >= 0; --i) {
        int x = topo[i];
        for (int y : succ[x]) {
            descendants[x] |= descendants[y];
            descendants[x].set(y);
        }
    }

    int buf[N];
    for (int i = 0; i < n; ++i) {
        int x = topo[i], count = 0;
        for (int y = 1; y <= n; ++y)
            if (ancestors[x][y]) buf[count++] = low[y];
        sort(buf, buf + count);
        int t = 0;
        for (int j = 0; j < count; ++j) t = max(t + 1, buf[j]);
        low[x] = max(low[x], t + 1);
    }
    for (int i = n - 1; i >= 0; --i) {
        int x = topo[i], count = 0;
        for (int y = 1; y <= n; ++y)
            if (descendants[x][y]) buf[count++] = high[y];
        sort(buf, buf + count, greater<int>());
        int t = n + 1;
        for (int j = 0; j < count; ++j) t = min(t - 1, buf[j]);
        high[x] = min(high[x], t - 1);
    }

    iota(buf, buf + n, 1);
    sort(buf, buf + n, [](int a, int b) {
        i64 x = i64(output[a]) * price[b];
        i64 y = i64(output[b]) * price[a];
        return x != y ? x < y : a < b;
    });
    for (int i = 0; i < n; ++i) smith[buf[i]] = i;

    for (int x = 1; x <= n; ++x) {
        flexible += low[x] < high[x];
        for (int y = 1; y <= n; ++y) {
            possible[x][y] = x != y && !ancestors[x][y]
                && low[x] < high[y] && high[x] + 1 >= low[y]
                && !(descendants[x] & ancestors[y]).any();
        }
    }
}

// 依据当前优质解重新估计收益边际和端点替代价值。
void updateMerit() {
    if (haveBest && best.gain > 0) expected = best.gain;
    double weight = scale / expected;
    fill(rowBest, rowBest + N, -INF);
    fill(colBest, colBest + N, -INF);
    for (int x = 1; x <= n; ++x) {
        for (int y = 1; y <= n; ++y) {
            if (!possible[x][y]) continue;
            Edge e = edge[x][y];
            double w = weight * e.g - rw * e.r;
            merit[x][y] = w;
            rowBest[x] = max(rowBest[x], w);
            colBest[y] = max(colBest[y], w);
        }
    }
    for (int i = 0; i <= n; ++i) {
        if (rowBest[i] < -INF / 2) rowBest[i] = 0;
        if (colBest[i] < -INF / 2) colBest[i] = 0;
    }
}

// 去掉固定分母，对官方得分取对数。
inline double value(int g, int r, i64 c) {
    return scale * log(max(1e-8, double(g))) - rw * r - cw * c;
}

// 计算相邻边的当前线性化收益。
inline double link(int x, int y) {
    Edge e = edge[x][y];
    return gw * e.g - rw * e.r;
}

// 计算预算超额。
inline i64 excess(i64 c) {
    return max<i64>(0, c - budget);
}

// 保留最低费用解和最高分预算内解。
inline void remember() {
    if (!haveCheap || cur.cost < cheap.cost ||
        (cur.cost == cheap.cost && cur.value > cheap.value)) {
        cheap = cur;
        haveCheap = true;
    }
    if (cur.cost <= budget && (!haveBest || cur.value > best.value)) {
        best = cur;
        haveBest = true;
    }
}

// 仅维护变动区间内的前缀和、反向位置及边界连接。
inline void sync(int l, int r) {
    for (int i = l; i <= r; ++i) {
        int x = cur.v[i];
        pos[x] = i;
        sumO[i] = sumO[i - 1] + output[x];
        sumP[i] = sumP[i - 1] + price[x];
    }
    for (int i = l - 1; i <= r; ++i)
        used[i] = edge[cur.v[i]][cur.v[i + 1]];
    gw = scale / max(1e-8, double(cur.gain));
}

// 用整数重新计算完整排列的各项指标。
void rebuild() {
    sync(1, n);
    cur.cost = fixedCost;
    cur.gain = quality;
    cur.risk = 0;
    for (int i = 1; i <= n; ++i) {
        cur.cost += i64(sumO[i - 1]) * price[cur.v[i]];
        cur.gain += used[i].g;
        cur.risk += used[i].r;
    }
    gw = scale / max(1e-8, double(cur.gain));
    cur.value = value(cur.gain, cur.risk, cur.cost);
}

// 恢复一个完整搜索状态。
inline void restore(const Route& r) {
    cur = r;
    sync(1, n);
}

// 每步优先满足最早饱和的截止期，正反方向构造可行拓扑序。
bool construct(int trial) {
    bool rev = trial & 1;
    int l[N], r[N], degree[N], count[N]{};
    bool taken[N]{};
    double priority[N];
    for (int x = 1; x <= n; ++x) {
        l[x] = rev ? n + 1 - high[x] : low[x];
        r[x] = rev ? n + 1 - low[x] : high[x];
        degree[x] = int(rev ? succ[x].size() : pred[x].size());
        ++count[r[x]];
        priority[x] = double(rev ? smith[x] : n - smith[x]) / n;
    }
    if (trial >= 2 && trial % 4 < 2) {
        for (int i = 0; i < n; ++i) {
            int x = topo[rev ? i : n - 1 - i];
            double base = priority[x];
            for (int y : (rev ? pred[x] : succ[x]))
                priority[x] = max(priority[x], 0.31 * base + 0.69 * priority[y]);
        }
    }
    double affinity = trial < 4 ? 0.0 : (trial % 3 ? 0.48 : 1.8);
    double noise = trial < 4 ? 0.0 : 0.04 + 0.18 * uniform();
    bool multiple = false;
    int last = 0;
    for (int t = 1; t <= n; ++t) {
        int limit = t, forced = 0;
        for (; limit <= n; ++limit) {
            forced += count[limit];
            if (forced == limit - t + 1) break;
        }
        int chosen = 0, options = 0;
        double maximum = -INF;
        for (int x = 1; x <= n; ++x) {
            if (taken[x] || degree[x] || l[x] > t || r[x] > limit) continue;
            ++options;
            Edge e = rev ? edge[x][last] : edge[last][x];
            double w = priority[x] + noise * uniform()
                + affinity * (e.g - expected * 0.000002 * e.r) / 100000.0;
            if (trial == 2 || trial == 3) w -= 4.0 * r[x] / n;
            if (w > maximum) {
                maximum = w;
                chosen = x;
            }
        }
        if (!chosen) return false;
        multiple |= options > 1;
        taken[chosen] = true;
        cur.v[rev ? n + 1 - t : t] = chosen;
        last = chosen;
        --count[r[chosen]];
        for (int y : (rev ? pred[chosen] : succ[chosen])) --degree[y];
    }
    rebuild();
    remember();
    return multiple;
}

struct Move {
    int a, b, c, d;
    int dg, dr;
    i64 dc;
};

// 连续三块 XYZ 改为 ZYX，交叉费用可化简为两个乘积。
inline i64 exchangeCost(int a, int b, int c, int d) {
    return i64(sumO[d] - sumO[b]) * (sumP[c] - sumP[a])
         - i64(sumP[d] - sumP[b]) * (sumO[c] - sumO[a]);
}

// 计算切口重连的精确整数增量，先筛掉端点窗口冲突。
inline bool measure(Move& m, int a, int b, int c, int d) {
    const int* v = cur.v;
    if (high[v[b]] < d || low[v[c + 1]] > a + 1) return false;
    if (high[v[a + 1]] < a + 1 + d - b ||
        low[v[d]] > d - c + a) return false;

    Edge e = edge[v[a]][v[c + 1]], f = edge[v[b]][v[d + 1]];
    int dg = e.g + f.g - used[a].g - used[d].g;
    int dr = e.r + f.r - used[a].r - used[d].r;
    if (b == c) {
        Edge h = edge[v[d]][v[a + 1]];
        dg += h.g - used[b].g;
        dr += h.r - used[b].r;
    } else {
        Edge h = edge[v[d]][v[b + 1]], k = edge[v[c]][v[a + 1]];
        dg += h.g + k.g - used[b].g - used[c].g;
        dr += h.r + k.r - used[b].r - used[c].r;
    }
    m = {a, b, c, d, dg, dr, exchangeCost(a, b, c, d)};
    return true;
}

// 检验各块的平移窗口与所有被跨越的直接依赖。
inline bool legal(const Move& m) {
    int a = m.a, b = m.b, c = m.c, d = m.d;
    int sx = d - b, sz = c - a, sy = d - c - (b - a);
    const int* v = cur.v;
    for (int i = a + 2; i < b; ++i)
        if (i + sx > high[v[i]]) return false;
    for (int i = c + 2; i < d; ++i)
        if (i - sz < low[v[i]]) return false;
    if (sy > 0) {
        for (int i = b + 1; i <= c; ++i)
            if (i + sy > high[v[i]]) return false;
    } else if (sy < 0) {
        for (int i = b + 1; i <= c; ++i)
            if (i + sy < low[v[i]]) return false;
    }
    if (!edgeCount) return true;
    if (b != c || b - a <= d - c) {
        for (int i = a + 1; i <= b; ++i)
            for (int y : succ[v[i]])
                if (pos[y] > b && pos[y] <= d) return false;
    }
    if (b != c || b - a > d - c) {
        for (int i = c + 1; i <= d; ++i)
            for (int y : pred[v[i]])
                if (pos[y] > a && pos[y] <= c) return false;
    }
    return true;
}

// 执行已验证的交换并增量维护状态。
inline void applyMove(const Move& m) {
    int a = m.a, b = m.b, c = m.c, d = m.d;
    int x = b - a, y = c - b, z = d - c;
    int* v = cur.v;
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
    cur.cost += m.dc;
    cur.gain += m.dg;
    cur.risk += m.dr;
    sync(a + 1, d);
    cur.value = value(cur.gain, cur.risk, cur.cost);
    remember();
}

// 先用对数切线上界快速拒绝，再按真实目标执行退火判定。
inline bool exchange(int a, int b, int c, int d) {
    Move m;
    if (!measure(m, a, b, c, d)) return false;
    double threshold = temperature > 0
        ? -temperature * logs[random32() & 16383] : 0.0;
    double delta = -cw * m.dc;
    if (!costOnly) {
        delta -= rw * m.dr;
        if (cur.cost > budget || cur.cost + m.dc > budget) {
            if (!temperature && cur.cost <= budget) return false;
            delta -= cw * penalty * (excess(cur.cost + m.dc) - excess(cur.cost));
        }
        if (delta + gw * m.dg < threshold) return false;
    } else if (delta < threshold) return false;
    if (!legal(m)) return false;
    if (!costOnly && m.dg)
        delta += scale * log(max(1e-8, double(cur.gain + m.dg)) /
                             max(1e-8, double(cur.gain)));
    if (delta < threshold || (delta == 0 && (!temperature || rnd(4))))
        return false;
    applyMove(m);
    return true;
}

struct Guide {
    int count, v[G];

    // 优先抽取排名靠前的邻居。
    inline int pick(int rank = -1) const {
        if (!count) return 0;
        if (rank >= 0 && rank < count) return v[rank];
        int k = rnd(10);
        return v[rnd(min(count, k < 4 ? 4 : (k < 8 ? 10 : G)))];
    }

    // 只排序需要保留的候选前缀。
    void build(pair<double, int>* list, int size) {
        count = min(G, size);
        if (size > G) nth_element(list, list + G, list + size);
        sort(list, list + count);
        for (int i = 0; i < count; ++i) v[i] = list[i].second;
    }
};

Guide outGuide[N], inGuide[N];
int regionL, regionR, active[N], activeCount;

// 用端点替代损失衡量连接的薄弱程度。
inline double loss(int x, int y) {
    return x && y ? 0.5 * (rowBest[x] + colBest[y]) - merit[x][y] : 0;
}

// 返回当前切口的连接损失。
inline double weakness(int p) {
    return loss(cur.v[p], cur.v[p + 1]);
}

// 固定区域外的排列，按边际收益、替代价值与迁移距离重建候选表。
void setRegion(int l, int r, double typical = 100) {
    regionL = l;
    regionR = r;
    activeCount = 0;
    pair<double, int> out[N], in[N];
    double distance = typical * (0.00022 + 0.00082 * uniform());
    if (!costOnly && rnd(5) < 2) {
        double travel = cw * (double(sumO[n]) / n) * (double(sumP[n]) / n);
        distance = min(typical * 0.004,
            typical * 0.00015 + travel * (0.12 + 0.65 * uniform()));
    }
    for (int i = l; i <= r; ++i) {
        int x = cur.v[i];
        if (low[x] < high[x]) active[activeCount++] = x;
        if (costOnly) continue;
        int a = 0, b = 0;
        for (int j = l; j <= r; ++j) {
            int y = cur.v[j];
            double d = distance * min(160, abs(i - j));
            if (possible[x][y])
                out[a++] = {d - merit[x][y] + 0.46 * colBest[y], y};
            if (possible[y][x])
                in[b++] = {d - merit[y][x] + 0.46 * rowBest[y], y};
        }
        outGuide[x].build(out, a);
        inGuide[x].build(in, b);
    }
}

// 用直接依赖和窗口计算单任务的可移动距离。
inline int mobility(int i, bool right) {
    int x = cur.v[i];
    if (right) {
        int t = min(regionR, high[x]);
        for (int y : succ[x]) t = min(t, pos[y] - 1);
        return t - i;
    }
    int t = max(regionL, low[x]);
    for (int y : pred[x]) t = max(t, pos[y] + 1);
    return i - t;
}

// 混合短距离、中距离及全范围迁移。
inline int distanceSample(int bound) {
    int k = rnd(9);
    if (k < 3) bound = min(bound, 6);
    else if (k < 6) bound = min(bound, 29);
    return 1 + rnd(bound);
}

// 几何分布偏向短块，偶尔选择长块。
inline int blockSize(int bound) {
    if (bound <= 1) return 1;
    if (!rnd(7)) return 1 + rnd(bound);
    return min(bound, 2 + int(countr_zero(random32() | (1u << 12))));
}

// 锦标赛抽取弱连接，保留均匀选择的机会。
inline int weakPivot(bool forward, int trials) {
    int p = pos[active[rnd(activeCount)]] - int(!forward);
    double worst = weakness(p);
    while (trials--) {
        int q = pos[active[rnd(activeCount)]] - int(!forward);
        double w = weakness(q);
        if (w > worst) {
            worst = w;
            p = q;
        }
    }
    return p;
}

// 给定希望新增的有向连接，枚举附近的第三个切口。
inline void scanRotation(int i, int j) {
    int l = regionL - 1, r = regionR;
    int length = 2 + rnd(6);
    bool reverse = random32() & 1;
    for (int t = 1; t <= length; ++t) {
        if (i < j) {
            if (reverse && i - t >= l && exchange(i - t, i, i, j)) return;
            if (j + t <= r && exchange(i, j, j, j + t)) return;
            if (!reverse && i - t >= l && exchange(i - t, i, i, j)) return;
        } else {
            if (2 * t > i - j) break;
            int k = reverse ? j + t : i - t;
            if (exchange(j, k, k, i)) return;
            k = reverse ? i - t : j + t;
            if (2 * t < i - j && exchange(j, k, k, i)) return;
        }
    }
}

// 由一至两条高价值边引导旋转和非相邻交换。
inline void guidedMove() {
    bool forward = random32() & 1;
    int p = weakPivot(forward, rnd(10) < 6 ? 1 + rnd(3) : 0);
    int i, j;
    if (forward) {
        int y = outGuide[cur.v[p]].pick();
        if (!y) return;
        i = p;
        j = pos[y] - 1;
    } else {
        int x = inGuide[cur.v[p + 1]].pick();
        if (!x) return;
        i = pos[x];
        j = p;
    }
    if (i == j) return;
    int l = regionL - 1, r = regionR;
    int mode = rnd(12);
    if (mode < 3) {
        scanRotation(i, j);
        return;
    }
    if (mode < 10) {
        int k = -1;
        if (mode < 5 && j > l) {
            int z = outGuide[cur.v[j]].pick();
            if (z) k = pos[z] - 1;
        } else if (mode < 7 && i < r) {
            int z = inGuide[cur.v[i + 1]].pick();
            if (z) k = pos[z];
        }
        if (i < j) {
            if (k < l || (k >= i && k <= j)) {
                if (i > l && (j == r || rnd(2)))
                    k = i - (rnd(3) ? 1 : blockSize(i - l));
                else if (j < r)
                    k = j + (rnd(3) ? 1 : blockSize(r - j));
                else return;
            }
            if (k < i) exchange(k, i, i, j);
            else if (k > j) exchange(i, j, j, k);
        } else if (i - j >= 2) {
            if (k <= j || k >= i) {
                int d = distanceSample(i - j - 1);
                k = rnd(2) ? j + d : i - d;
            }
            exchange(j, k, k, i);
        }
    } else {
        int a = min(i, j), c = max(i, j);
        if (a == l || (c < r && rnd(2))) {
            if (c == r) return;
            int x = rnd(3) ? 1 : blockSize(c - a);
            int z = rnd(3) ? 1 : blockSize(r - c);
            exchange(a, a + x, c, c + z);
        } else {
            int x = rnd(3) ? 1 : blockSize(a - l);
            int z = rnd(3) ? 1 : blockSize(c - a);
            exchange(a - x, a, c - z, c);
        }
    }
}

// 在可移动任务附近生成交换、插入和多尺度块重排。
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
        b = c = i;
        d = i + distance;
        int x = type < 70 ? 1 : blockSize(i - regionL + 1);
        a = b - x;
        if (type >= 85) {
            int z = rnd(3) ? blockSize(distance) : 1;
            if (!rnd(3)) z = min(x, distance);
            c = d - z;
            if (!rnd(4)) a = b - 1;
        }
    } else {
        a = i - distance - 1;
        b = c = i - 1;
        int z = type < 70 ? 1 : blockSize(regionR - i + 1);
        d = c + z;
        if (type >= 85) {
            int x = rnd(3) ? blockSize(distance) : 1;
            if (!rnd(3)) x = min(z, distance);
            b = a + x;
            if (!rnd(4)) d = c + 1;
        }
    }
    exchange(a, b, c, d);
}

// 从实际可行移动中提取典型损失，适应不同矩阵尺度。
double calibrate() {
    static vector<double> samples;
    samples.clear();
    auto probe = [&](int a, int b, int c, int d) {
        Move m;
        if (!measure(m, a, b, c, d) || !legal(m)) return;
        double delta = -cw * m.dc;
        if (!costOnly)
            delta += scale * log(max(1e-8, double(cur.gain + m.dg)) /
                                max(1e-8, double(cur.gain))) - rw * m.dr;
        if (abs(delta) > 1e-10) samples.push_back(abs(delta));
    };
    for (int d = 1; d <= min(9, n - 1); ++d) {
        for (int i = 1, j = i + d; j <= n; ++i, ++j) {
            probe(i - 1, i, j - 1, j);
            if (d > 1) {
                probe(i - 1, i, i, j);
                probe(i - 1, j - 1, j - 1, j);
            }
        }
    }
    if (samples.empty()) return costOnly ? 0.1 : 50.0;
    auto mid = samples.begin() + samples.size() / 2;
    nth_element(samples.begin(), mid, samples.end());
    return max(1e-10, *mid);
}

namespace Chain {

int locked[N], stamp;

// 找到一条优质出边对应的目标切口。
inline int outgoing(int p, int h) {
    if (p >= regionL) {
        int y = outGuide[cur.v[p]].pick(h);
        if (y) return pos[y] - 1;
    }
    return regionL - 1 + rnd(regionR - regionL + 2);
}

// 找到一条优质入边对应的来源切口。
inline int incoming(int p, int h) {
    if (p < regionR) {
        int x = inGuide[cur.v[p + 1]].pick(h);
        if (x) return pos[x];
    }
    return regionL - 1 + rnd(regionR - regionL + 2);
}

// 连续修复重连后留下的最弱边，允许中间步骤暂时损失得分。
// 每层锁定其余新边，整条链共享退火阈值，失败时整体回滚。
void attempt(double typical) {
    int pivot = weakPivot(rnd(2), rnd(6));
    int l = regionL - 1, r = regionR;
    int depth = 2 + rnd(4);
    double target = cur.value - temperature * 0.65 * logs[random32() & 16383]
                  + 1e-8;
    double lower = target - typical * (0.012 + 0.085 * uniform());
    double noise = typical * (0.006 + 0.038 * uniform());
    Route original = cur;
    ++stamp;

    for (int step = 0; step < depth; ++step) {
        int* v = cur.v;
        Move finish{}, next{};
        int open = 0;
        double bestEnd = target, bestRank = lower;

        auto consider = [&](int a, int b, int c, int d) {
            if (locked[v[a]] == stamp || locked[v[b]] == stamp ||
                locked[v[c]] == stamp || locked[v[d]] == stamp) return;
            Move m;
            if (!measure(m, a, b, c, d)) return;
            i64 nc = cur.cost + m.dc;
            double upper = cur.value + gw * m.dg - rw * m.dr - cw * m.dc;
            bool checked = false;

            if (nc <= budget && upper > bestEnd) {
                if (!legal(m)) return;
                checked = true;
                double exact = value(cur.gain + m.dg, cur.risk + m.dr, nc);
                if (exact > bestEnd) {
                    bestEnd = exact;
                    finish = m;
                    return;
                }
            }
            if (finish.d || step + 1 == depth) return;
            int broken = v[a];
            double worst = loss(v[a], v[c + 1]);
            auto test = [&](int x, int y) {
                double w = loss(x, y);
                if (w > worst) {
                    worst = w;
                    broken = x;
                }
            };
            test(v[b], v[d + 1]);
            if (b == c) test(v[d], v[a + 1]);
            else {
                test(v[d], v[b + 1]);
                test(v[c], v[a + 1]);
            }
            double rank = upper + worst - cw * min(15.0, penalty) * excess(nc);
            if (rank + noise <= bestRank) return;
            rank += noise * uniform();
            if (rank <= bestRank || (!checked && !legal(m))) return;
            next = m;
            open = broken;
            bestRank = rank;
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
            applyMove(finish);
            return;
        }
        if (!next.d) break;
        locked[v[next.a]] = locked[v[next.b]] = stamp;
        locked[v[next.c]] = locked[v[next.d]] = stamp;
        locked[open] = 0;
        applyMove(next);
        pivot = pos[open];
    }
    restore(original);
}

} // namespace Chain

// 利用两个排列的相同前缀集合，独立合并互不冲突的区域改善。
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
        int dg = 0, dr = 0, oldO = 0, newO = 0;
        int oldLast = best.v[a], newLast = oldLast;
        for (int i = a + 1; i <= d; ++i) {
            int x = best.v[i], y = cur.v[i];
            dc += i64(newO) * price[y] - i64(oldO) * price[x];
            oldO += output[x];
            newO += output[y];
            Edge e = edge[newLast][y], f = edge[oldLast][x];
            dg += e.g - f.g;
            dr += e.r - f.r;
            oldLast = x;
            newLast = y;
        }
        int z = best.v[d + 1];
        dg += edge[newLast][z].g - edge[oldLast][z].g;
        dr += edge[newLast][z].r - edge[oldLast][z].r;
        if (best.cost + dc <= budget) {
            double score = value(best.gain + dg, best.risk + dr, best.cost + dc);
            if (score > best.value + 1e-8) {
                memcpy(best.v + a + 1, cur.v + a + 1, sizeof(int) * (d - a));
                best.cost += dc;
                best.gain += dg;
                best.risk += dr;
                best.value = score;
                if (best.cost < cheap.cost) cheap = best;
            }
        }
        a = d;
    }
}

// 指数降温，按越界比例调整预算惩罚，并按实测耗时分配复合移动。
void anneal(double stop, double typical, double factor, double* adaptive = nullptr) {
    double begin = elapsed();
    if (!activeCount || begin >= stop) return;
    double endFactor = costOnly ? 0.004 : min(0.014, factor * 0.32);
    double cooling = log(endFactor / factor);
    int oldNext[N]{};
    if (adaptive)
        for (int i = regionL - 1; i <= regionR; ++i)
            oldNext[cur.v[i]] = cur.v[i + 1];

    int stranded = 0, batches = 0;
    bool measured = false, recovered = false;
    double now = begin, chainTime = 0;
    while (now < stop) {
        double progress = (now - begin) / (stop - begin);
        temperature = typical * factor * exp(cooling * progress);
        if (progress > 0.87)
            temperature *= max(0.0, (1.0 - progress) / 0.13);

        if (adaptive && !measured && progress >= 0.23) {
            int changed = 0;
            for (int i = regionL - 1; i <= regionR; ++i)
                changed += oldNext[cur.v[i]] != cur.v[i + 1];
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
            progress > 0.15) {
            double allocation = (progress - 0.15) * (stop - begin)
                              * (adaptive ? 0.22 : 0.30);
            if (chainTime < allocation) {
                double mark = elapsed();
                int count = progress < 0.45 ? 3 : 6;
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
            if ((++batches & 63) == 0 && !adaptive) combineRegions();
        }
        now = elapsed();
    }
    if (!costOnly) combineRegions();
}

// 零温度扫描交换、插入和短块旋转。
void polish(double stop, int radius) {
    temperature = 0;
    for (int d = 1; d <= min(radius, n - 1); ++d) {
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

// 在弱连接周围选择搜索区域，同时覆盖首尾和随机位置。
int chooseLeft(int length) {
    if (length >= n) return 1;
    if (costOnly || rnd(10) < 4) return 1 + rnd(n - length + 1);
    if (!rnd(9)) return rnd(2) ? 1 : n - length + 1;
    int pivot = 1 + rnd(n - 1);
    double worst = weakness(pivot);
    int trials = 3 + rnd(8);
    while (trials--) {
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

constexpr int K = 48, H = 18;
constexpr double FORBIDDEN = 1e50;
struct Unit {
    int l, r, head, tail, len, out, pay, oldOut, lo, hi;
    u64 before, after;
};
struct Memo {
    u64 key;
    double score;
    i64 cost;
    unsigned tag;
};

Unit u[K + 2];
Memo memo[1 << H];
int m, left, right, span, visits, limit;
bool rev, interrupted, changed;
unsigned tag;
double stopTime, weight, improvement;
u64 full, late[N], positive[K + 2];
double reduced[K + 2][K + 2], floorCost[K + 2][K + 2];
double inversion[K + 2][K + 2];
int rowMatch[K + 2], colMatch[K + 2];
double rowSecond[K + 2], colSecond[K + 2];
int choices[K + 2][K + 2], counts[K + 2];
int path[K + 2], answer[K + 2];
int oldGain;

// 任务块位掩码。
inline u64 bit(int i) {
    return u64(1) << i;
}

// 统一处理正向与反向搜索的连接端点。
inline Edge connection(int i, int j) {
    int x = i == m ? cur.v[rev ? right + 1 : left - 1] : u[i].tail;
    int y = j == m ? cur.v[rev ? left - 1 : right + 1] : u[j].head;
    return rev ? edge[y][x] : edge[x][y];
}

// 累计当前块先于剩余块所产生的逆序损失。
inline double orderLoss(int i, u64 remaining) {
    double sum = 0;
    u64 bits = positive[i] & remaining;
    while (bits) {
        int j = int(countr_zero(bits));
        bits &= bits - 1;
        sum += inversion[i][j];
    }
    return sum;
}

// 优先切开薄弱连接，并建立块级窗口、依赖及传递闭包。
void prepareUnits(int count, int length, double typical) {
    m = count;
    span = length;
    left = chooseLeft(span);
    right = left + span - 1;
    rev = random32() & 1;
    full = bit(m) - 1;

    int cuts[K + 2], owner[N];
    cuts[0] = left - 1;
    cuts[m] = right;
    if (m == span) {
        for (int i = 1; i < m; ++i) cuts[i] = cuts[0] + i;
    } else {
        pair<double, int> rank[N];
        double noise = max(1e-7, typical) *
            (rnd(4) ? 0.10 + 0.54 * uniform() : 0.025 + 0.09 * uniform());
        for (int i = left; i < right; ++i)
            rank[i - left] = {(costOnly ? 0.0 : -weakness(i))
                                + noise * uniform(), i};
        nth_element(rank, rank + m - 1, rank + span - 1);
        for (int i = 1; i < m; ++i) cuts[i] = rank[i - 1].second;
        sort(cuts + 1, cuts + m);
    }

    int accumulated = 0;
    for (int i = 0; i < m; ++i) {
        int k = rev ? m - 1 - i : i;
        Unit& a = u[i];
        a.l = cuts[k] + 1;
        a.r = cuts[k + 1];
        a.len = a.r - a.l + 1;
        a.head = cur.v[rev ? a.r : a.l];
        a.tail = cur.v[rev ? a.l : a.r];
        a.out = sumO[a.r] - sumO[a.l - 1];
        a.pay = sumP[a.r] - sumP[a.l - 1];
        if (rev) swap(a.out, a.pay);
        a.oldOut = accumulated;
        accumulated += a.out;
        a.lo = 0;
        a.hi = span - a.len;
        a.before = a.after = 0;
        for (int p = a.l; p <= a.r; ++p) owner[p] = i;
    }

    for (int i = 0; i < m; ++i) {
        Unit& a = u[i];
        for (int p = a.l; p <= a.r; ++p) {
            int x = cur.v[p], off = rev ? a.r - p : p - a.l;
            a.lo = max(a.lo, (rev ? right - high[x] : low[x] - left) - off);
            a.hi = min(a.hi, (rev ? right - low[x] : high[x] - left) - off);
            for (int y : (rev ? succ[x] : pred[x])) {
                int q = pos[y];
                if (q >= left && q <= right && owner[q] != i)
                    a.before |= bit(owner[q]);
            }
        }
        for (int j = 0; j < i; ++j)
            if (a.lo + a.len > u[j].hi) a.before |= bit(j);

        u64 bits = a.before;
        while (bits) {
            int j = int(countr_zero(bits));
            bits &= bits - 1;
            a.before |= u[j].before;
            a.lo = max(a.lo, u[j].lo + u[j].len);
        }
        int total = 0;
        bits = a.before;
        while (bits) {
            int j = int(countr_zero(bits));
            bits &= bits - 1;
            u[j].after |= bit(i);
            total += u[j].len;
        }
        a.lo = max(a.lo, total);
    }

    fill(late, late + span + 1, u64(0));
    for (int i = m - 1; i >= 0; --i) {
        Unit& a = u[i];
        int total = 0;
        u64 bits = a.after;
        while (bits) {
            int j = int(countr_zero(bits));
            bits &= bits - 1;
            total += u[j].len;
            a.hi = min(a.hi, u[j].hi - a.len);
        }
        a.hi = min(a.hi, span - a.len - total);
        if (a.hi < span) late[max(0, a.hi + 1)] |= bit(i);
    }
    for (int t = 1; t <= span; ++t) late[t] |= late[t - 1];
}

// 匈牙利算法求连接分配松弛，平衡匹配两侧的对偶余量。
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
                double v = reduced[row - 1][j - 1] - a[row] - b[j];
                if (v < dist[j]) {
                    dist[j] = v;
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
        rowSecond[i] = colSecond[i] = 1e15;
        for (int j = 0; j <= m; ++j) {
            if (rowMatch[i] != j)
                rowSecond[i] = min(rowSecond[i], reduced[i][j]);
            if (colMatch[i] != j)
                colSecond[i] = min(colSecond[i], reduced[j][i]);
        }
        rowSecond[i] = max(0.0, rowSecond[i]);
        colSecond[i] = max(0.0, colSecond[i]);
    }
}

// 将费用分解为逆序损失，把邻接所强制的损失计入分配下界。
double prepareBound() {
    weight = cw;
    if (!costOnly && cur.cost > budget * 0.985 && !rnd(3))
        weight *= 1.0 + min(5.0, penalty) * uniform();

    for (int i = 0; i <= m; ++i) {
        positive[i] = 0;
        for (int j = 0; j <= m; ++j) {
            inversion[i][j] = 0;
            if (i == m || j == m || i == j) continue;
            if ((u[i].before | u[i].after) & bit(j)) continue;
            i64 delta = i64(u[i].out) * u[j].pay - i64(u[j].out) * u[i].pay;
            if (delta > 0) {
                positive[i] |= bit(j);
                inversion[i][j] = weight * delta;
            }
        }
    }

    for (int i = 0; i <= m; ++i) {
        for (int j = 0; j <= m; ++j) {
            bool legal = i != j;
            if (i == m && j < m)
                legal = !u[j].before && u[j].lo == 0;
            else if (j == m && i < m)
                legal = !u[i].after && u[i].hi >= span - u[i].len;
            else if (i < m && j < m)
                legal = legal && !(u[i].before & bit(j))
                    && !(u[i].after & u[j].before)
                    && u[i].lo + u[i].len <= u[j].hi
                    && u[i].hi + u[i].len >= u[j].lo;

            double base = 0;
            if (legal && !costOnly && i < m && j < m)
                base = inversion[i][j] + orderLoss(i, u[j].after);
            floorCost[i][j] = base;
            if (!legal) reduced[i][j] = FORBIDDEN;
            else if (costOnly) reduced[i][j] = 0;
            else {
                Edge e = connection(i, j);
                reduced[i][j] = base - gw * e.g + rw * e.r;
            }
        }
    }
    if (!costOnly) assignmentBound();

    for (int i = 0; i <= m; ++i) {
        counts[i] = 0;
        for (int j = 0; j <= m; ++j) {
            if (reduced[i][j] > 1e30) continue;
            reduced[i][j] -= floorCost[i][j];
            if (j < m) choices[i][counts[i]++] = j;
        }
        sort(choices[i], choices[i] + counts[i], [&](int x, int y) {
            if (costOnly) {
                i64 a = i64(u[x].out) * u[y].pay;
                i64 b = i64(u[y].out) * u[x].pay;
                return a != b ? a < b : x < y;
            }
            return reduced[i][x] < reduced[i][y];
        });
    }

    oldGain = connection(m, 0).g;
    double allowance = reduced[m][0];
    u64 remaining = full;
    for (int i = 0; i < m; ++i) {
        remaining ^= bit(i);
        int j = i + 1;
        allowance += orderLoss(i, remaining) + reduced[i][j];
        oldGain += connection(i, j).g;
    }
    allowance += (weight - cw) * max<i64>(0, budget - cur.cost);
    return max(0.0, allowance);
}

// 搜索块排列，通过对偶余量、截止期和同状态支配关系剪枝。
// 完整路径恢复真实对数增量，避免线性化误差覆盖更优合法解。
void dfs(int last, u64 remaining, int position, int accumulated,
         i64 dc, double allowance, double rd, double cd, int depth) {
    if (++visits >= limit ||
        ((visits & 511) == 0 && elapsed() >= stopTime)) {
        interrupted = true;
        return;
    }

    if (!remaining) {
        i64 cost = cur.cost + dc;
        if (!costOnly && cost > budget) return;
        double delta = allowance - reduced[last][m];
        if (!costOnly) delta -= (weight - cw) * (budget - cost);
        if (delta <= improvement + 1e-8) return;
        if (!costOnly) {
            int g = connection(m, path[0]).g + connection(last, m).g;
            for (int i = 1; i < m; ++i)
                g += connection(path[i - 1], path[i]).g;
            int dg = g - oldGain;
            delta += scale * log(max(1e-8, double(cur.gain + dg)) /
                                 max(1e-8, double(cur.gain))) - gw * dg;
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
        allowance <= improvement + max(rd, cd) + 1e-9) return;
    double available = allowance - orderLoss(last, remaining);

    u64 key = (remaining << 6) | u64(costOnly ? 0 : last + 1);
    unsigned index = unsigned((key * 0x9e3779b97f4a7c15ULL) >> (64 - H));
    Memo& cell = memo[index];
    double state = costOnly ? available : allowance;
    if (cell.tag == tag && cell.key == key && cell.score >= state - 1e-9 &&
        (costOnly || cell.cost <= dc || cur.cost < budget * 0.95)) return;
    cell = {key, state, dc, tag};

    u64 rows = remaining | bit(last);
    u64 cols = remaining | bit(m);
    for (int h = 0; h < counts[last]; ++h) {
        int j = choices[last][h];
        double next = available - reduced[last][j];
        if (!costOnly && next <= improvement + 1e-9) break;
        if (!(remaining & bit(j))) continue;
        const Unit& a = u[j];
        if ((a.before & remaining) || position < a.lo || position > a.hi)
            continue;
        u64 rest = remaining ^ bit(j);
        if (late[position + a.len] & rest) continue;

        double r = rd, c = cd;
        if (!costOnly && rowMatch[last] != j) {
            int col = rowMatch[last], row = colMatch[j];
            if (cols & bit(col)) c += colSecond[col];
            else r -= rowSecond[last];
            if (rows & bit(row)) r += rowSecond[row];
            else c -= colSecond[j];
            r = max(0.0, r);
            c = max(0.0, c);
            if (next <= improvement + max(r, c) + 1e-9) continue;
        }
        path[depth] = j;
        dfs(j, rest, position + a.len, accumulated + a.out,
            dc + i64(accumulated - a.oldOut) * a.pay,
            next, r, c, depth + 1);
        if (interrupted) return;
    }
}

// 在给定区间运行限量分支定界，并复核重建结果。
bool optimize(double stop, int count, int length, double typical, int nodes) {
    if (count < 2 || elapsed() >= stop) return false;
    prepareUnits(count, length, typical);
    double allowance = prepareBound();
    if (elapsed() >= stop) return false;
    visits = 0;
    limit = nodes;
    stopTime = stop;
    interrupted = changed = false;
    improvement = 0;
    ++tag;
    if (allowance > 1e-8)
        dfs(m, full, 0, 0, 0, allowance, 0, 0, 0);

    if (changed) {
        Route old = cur;
        int p = left;
        for (int i = 0; i < m; ++i) {
            int j = answer[rev ? m - 1 - i : i];
            memcpy(cur.v + p, old.v + u[j].l, sizeof(int) * u[j].len);
            p += u[j].len;
        }
        rebuild();
        remember();
        if (costOnly ? cur.cost > old.cost :
            (cur.cost > budget || cur.value < old.value))
            restore(old);
    }
    return !interrupted;
}

// 根据搜索完成率调节窗口宽度，交替优化单任务和保留连接的块。
void search(double stop, double typical, int round) {
    static int widths[2] = {20, 17};
    int iteration = 0;
    while (elapsed() + 0.15 < stop) {
        int mode = rnd(10) < 4;
        int count = min(n, clamp(widths[mode] + rnd(5) - 2, 8, K));
        int length = count;
        if (mode && n > count)
            length += 1 + rnd(min(n - count, count * 2));
        int nodes = 9000 + rnd(19000);
        if (!iteration && round % 3 == 0) nodes *= 3;
        if (costOnly) nodes *= 2;
        bool done = optimize(stop, count, length, typical, nodes);
        if (costOnly && haveBest) return;
        if (done && visits < nodes / 3)
            widths[mode] = min(K, widths[mode] + 2);
        else if (!done)
            widths[mode] = max(10, widths[mode] - 2);
        ++iteration;
        if (n <= 10 && count == n && done) break;
    }
}

} // namespace Local

// 预算不可行时专门搜索低费用排列，交替使用退火与块级分支定界。
void findFeasible() {
    costOnly = true;
    int round = 0;
    while (!haveBest && elapsed() + 0.5 < deadline) {
        restore(cheap);
        setRegion(1, n);
        double begin = elapsed();
        double length = max(4.0, (deadline - begin) * (round ? 0.21 : 0.09));
        double stop = min(deadline, begin + length);
        length = stop - begin;
        polish(begin + length * 0.10, n);
        if (haveBest) break;

        restore(cheap);
        double typical = calibrate();
        anneal(begin + length * 0.69, typical, round % 2 ? 1.25 : 0.48);
        if (haveBest) break;
        restore(cheap);
        Local::search(stop, typical, round++);
    }
}

// 局部重热固定外部结构，按连接变化率调整下一轮探索强度。
void regionalSearch(double stop, double typical, double& heat) {
    int failed = 0;
    while (elapsed() + 0.45 < stop) {
        restore(best);
        int mode = rnd(12);
        int length = mode < 4 ? 20 + rnd(38)
                   : mode < 10 ? 52 + rnd(77) : 118 + rnd(116);
        length = min(length, n);
        int left = chooseLeft(length);
        setRegion(left, left + length - 1, typical);
        if (activeCount < 2) {
            if (++failed >= 12) break;
            continue;
        }
        failed = 0;
        double duration = (0.055 + 0.102 * uniform()) * length;
        double end = min(stop, elapsed() + max(1.0, duration));
        anneal(end, typical, heat * (0.66 + 0.78 * uniform()), &heat);
    }
}

// 末段集中搜索需要连续重连才能获得的改善。
void chainPolish(double stop, double typical) {
    if (n < 6 || elapsed() + 0.3 >= stop) return;
    restore(best);
    int length = min(n, rnd(3) ? 60 + rnd(110) : n);
    int l = chooseLeft(length);
    setRegion(l, l + length - 1, typical);
    if (activeCount < 4) return;
    temperature = 0;
    int attempts = 0;
    while (elapsed() < stop) {
        Chain::attempt(typical);
        if (++attempts % 96 == 0 && length < n) {
            restore(best);
            l = chooseLeft(length);
            setRegion(l, l + length - 1, typical);
            if (activeCount < 4) return;
        }
    }
}

// 统一分配全局退火、局部重热、精修及分支定界的时间。
void search() {
    if (n <= 1 || !flexible || elapsed() >= deadline) return;
    if (n <= 22) {
        costOnly = !haveBest;
        restore(haveBest ? best : cheap);
        double t = elapsed();
        Local::optimize(t + 0.12 * (deadline - t), n, n, 100, 1800000);
    }
    if (!haveBest) findFeasible();
    if (!haveBest || elapsed() >= deadline) return;

    costOnly = false;
    restore(best);
    updateMerit();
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
    if (elapsed() + 3.0 < deadline) updateMerit();

    double heat = 0.057;
    int rounds = n >= 350 ? 7 : (n >= 180 ? 9 : (n >= 80 ? 12 : 18));
    constexpr double factors[] = {
        0.064, 0.039, 0.082, 0.047, 0.031, 0.070,
        0.044, 0.093, 0.036, 0.056, 0.027, 0.072
    };
    for (int round = 0; round < rounds && elapsed() + 1.0 < deadline; ++round) {
        begin = elapsed();
        double stop = begin + (deadline - begin) / (rounds - round);
        double length = stop - begin;

        restore(best);
        if (!(round & 1)) typical = calibrate();
        if (round && round % 4 == 0 &&
            abs(double(best.gain) - expected) > 0.018 * expected)
            updateMerit();
        if (round % 9 == 5 && cheap.cost <= budget) restore(cheap);
        setRegion(1, n, typical);
        anneal(begin + length * 0.345, typical, factors[round % 12]);

        regionalSearch(begin + length * 0.70, typical, heat);
        restore(best);
        double localEnd = begin + length * 0.739;
        if (elapsed() < localEnd) polish(localEnd, round % 2 ? 75 : n);

        double branchEnd = begin + length * 0.953;
        restore(best);
        Local::search(branchEnd, typical, round);
        if (elapsed() < stop) chainPolish(stop, typical);
    }
}

// 输出前独立验算排列、位置、依赖及整数费用。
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

// 初始化多起点搜索，输出历史最高分合法排列。
int run() {
    deadline = max(0.0, double(SEARCH_MS) - 12.0);
    readInput();
    prepareConstraints();
    for (int i = 0; i < 16384; ++i)
        logs[i] = -log((i + 0.5) / 16384.0);

    bool multiple = construct(0);
    if (multiple && flexible && elapsed() < deadline) {
        int trials = n >= 300 ? 20 : 30;
        for (int trial = 1; trial < trials; ++trial) {
            if (elapsed() >= deadline * 0.12) break;
            construct(trial);
        }
        updateMerit();
        search();
    }
    const Route& answer = haveBest && valid(best) ? best : cheap;
    for (int i = 1; i <= n; ++i)
        printf("%d%c", answer.v[i], i == n ? '\n' : ' ');
    return 0;
}

} // namespace Routing

// 标准输入输出入口。
int main() {
    return Routing::run();
}