#include <algorithm>
#include <bitset>
#include <chrono>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <vector>

#ifndef SEARCH_MS
#define SEARCH_MS 2250
#endif

namespace routing {
using namespace std;
using i64 = long long;
using Clock = chrono::steady_clock;

constexpr int N = 512;
constexpr int W = 11;
constexpr int MASKS = 1 << W;
constexpr double LIMIT = SEARCH_MS - 4.0;
constexpr double NEG = -1e90;
const auto startup = Clock::now();

/** 从启动时刻计时，读入和预处理均计入预算。 */
inline double elapsed() {
    return chrono::duration<double, milli>(Clock::now() - startup).count();
}

unsigned char buffer[65536];
int cursor, bytes;

/** 使用固定大小缓冲区读取标准输入。 */
inline int readChar() {
    if (cursor == bytes) {
        bytes = int(fread(buffer, 1, sizeof(buffer), stdin));
        cursor = 0;
        if (!bytes) return -1;
    }
    return buffer[cursor++];
}

/** 按指定倍率精确读取非负十进制数。 */
i64 number(int scale = 1) {
    int c = readChar();
    while (c >= 0 && c <= 32) c = readChar();
    i64 x = 0;
    while (c >= '0' && c <= '9') {
        x = x * 10 + c - '0';
        c = readChar();
    }
    x *= scale;
    if (c == '.') {
        c = readChar();
        while (c >= '0' && c <= '9') {
            scale /= 10;
            x += scale * (c - '0');
            c = readChar();
        }
    }
    return x;
}

uint64_t seed = 0x38a731ae594df267ULL;
double logTable[16384];

/** 生成均匀的32位随机数。 */
inline uint32_t word() {
    seed ^= seed >> 12;
    seed ^= seed << 25;
    seed ^= seed >> 27;
    return uint32_t((seed * 2685821657736338717ULL) >> 32);
}

/** 用乘法高位映射到半开整数区间。 */
inline int rnd(int bound) {
    return int((uint64_t(word()) * unsigned(bound)) >> 32);
}

struct Edge {
    int gain, risk;
};

struct State {
    int order[N]{};
    i64 cost = 0;
    int gain = 0, risk = 0;
};

struct Move {
    int a, b, c, d;
    int checked = 0;
};

int n, quality, output[N], price[N], low[N], high[N];
i64 budget, baseCost;
double invBudget, riskWeight, density[N];
Edge edge[N][N];
bitset<N> before[N], after[N];
vector<int> pred[N], succ[N], incoming[N], outgoing[N], mobile;
bool unrestricted = true;
State cur, best, cheapest;
double bestScore = NEG;

int pos[N], sumO[N], sumP[N], slackL[N], slackR[N], temp[N];

/** 分离固定费用，并计算单位输出长度对应的费用优先级。 */
void readInstance() {
    n = int(number());
    int initial = int(number());
    budget = number();
    invBudget = 1.0 / budget;
    i64 totalO = 0, totalP = 0;
    for (int i = 1; i <= n; ++i) {
        quality += int(number(1000));
        output[i] = int(number());
        price[i] = int(number());
        int q = int(number());
        baseCost += i64(initial) * price[i] + i64(q) * output[i];
        totalO += output[i];
        totalP += price[i];
    }
    for (int i = 1; i <= n; ++i) {
        double x = double(price[i]) * max<i64>(1, totalO);
        density[i] = x / (x + double(output[i]) * totalP);
    }
    for (int i = 1; i <= n; ++i)
        for (int j = 1; j <= n; ++j)
            edge[i][j].gain = int(number(1000));
    for (int i = 1; i <= n; ++i)
        for (int j = 1; j <= n; ++j)
            edge[i][j].risk = int(number(1000));

    int m = int(number());
    unrestricted = !m;
    while (m--) {
        int u = int(number()), v = int(number());
        after[u].set(v);
    }
    for (int i = 1; i <= n; ++i) {
        low[i] = int(number());
        high[i] = int(number());
        if (low[i] != 1 || high[i] != n) unrestricted = false;
    }
    riskWeight = 2e-6 * (quality + 85000.0 * (n - 1));
}

/** 依据全部祖先的最早位置及互斥占位收紧窗口。 */
void tighten(bitset<N>* ancestors, int* bound) {
    vector<int> ids;
    int degree[N]{};
    for (int i = 1; i <= n; ++i) {
        ids.push_back(i);
        degree[i] = int(ancestors[i].count());
    }
    sort(ids.begin(), ids.end(), [&](int x, int y) {
        return degree[x] < degree[y];
    });
    for (int x : ids) {
        int count[N]{};
        for (int y = 1; y <= n; ++y)
            if (ancestors[x][y]) ++count[bound[y]];
        int last = 0;
        for (int t = 1; t <= n; ++t)
            if (count[t]) last = max(last, t - 1) + count[t];
        bound[x] = max(bound[x], last + 1);
    }
}

/** 使用对数得分的一阶导数估计边价值。 */
inline double affinity(int x, int y) {
    return edge[x][y].gain - riskWeight * edge[x][y].risk;
}

/** 计算传递闭包与约简，利用端点替代收益修正候选边排名。 */
void preprocess() {
    for (int k = 1; k <= n; ++k)
        for (int i = 1; i <= n; ++i)
            if (after[i][k]) after[i] |= after[k];

    int reversed[N]{};
    for (int i = 1; i <= n; ++i) {
        reversed[i] = n + 1 - high[i];
        for (int j = 1; j <= n; ++j)
            if (after[i][j]) before[j].set(i);
    }
    tighten(before, low);
    tighten(after, reversed);
    for (int i = 1; i <= n; ++i) {
        high[i] = n + 1 - reversed[i];
        if (low[i] < high[i]) mobile.push_back(i);
    }

    double row[N]{}, col[N]{};
    for (int i = 1; i <= n; ++i) {
        for (int j = 1; j <= n; ++j) {
            if (i == j || after[j][i]) continue;
            if ((after[i] & before[j]).any()) continue;
            if (after[i][j]) {
                succ[i].push_back(j);
                pred[j].push_back(i);
            }
            if (low[i] + 1 > high[j] || low[j] > high[i] + 1)
                continue;
            outgoing[i].push_back(j);
            incoming[j].push_back(i);
            row[i] = max(row[i], affinity(i, j));
            col[j] = max(col[j], affinity(i, j));
        }
    }
    for (int i = 1; i <= n; ++i) {
        sort(outgoing[i].begin(), outgoing[i].end(), [&](int x, int y) {
            return affinity(i, x) - 0.55 * col[x] >
                   affinity(i, y) - 0.55 * col[y];
        });
        sort(incoming[i].begin(), incoming[i].end(), [&](int x, int y) {
            return affinity(x, i) - 0.55 * row[x] >
                   affinity(y, i) - 0.55 * row[y];
        });
    }
    for (int i = 0; i < 16384; ++i)
        logTable[i] = -log((i + 0.5) / 16384);
}

/** 独立保存最低费用解和预算内真实得分最高的解。 */
inline void remember() {
    if (!cheapest.cost || cur.cost < cheapest.cost) cheapest = cur;
    if (cur.cost > budget) return;
    double score = log(max(0.01, double(cur.gain))) -
                   cur.cost * invBudget - 2e-6 * cur.risk;
    if (score > bestScore) {
        bestScore = score;
        best = cur;
    }
}

/** 从排列完整重算目标值，避免近似目标影响最终答案。 */
void evaluate() {
    cur.cost = baseCost;
    cur.gain = quality;
    cur.risk = 0;
    i64 length = 0;
    for (int i = 1; i <= n; ++i) {
        int x = cur.order[i];
        cur.cost += length * price[x];
        length += output[x];
        Edge e = edge[cur.order[i - 1]][x];
        cur.gain += e.gain;
        cur.risk += e.risk;
    }
    remember();
}

/** 在最早饱和截止期内选择就绪任务，支持正反双向构造。 */
void construct(bool reverse, double weight, double noise) {
    int release[N], deadline[N], degree[N], count[N]{};
    bool used[N]{};
    for (int i = 1; i <= n; ++i) {
        release[i] = reverse ? n + 1 - high[i] : low[i];
        deadline[i] = reverse ? n + 1 - low[i] : high[i];
        degree[i] = int((reverse ? succ[i] : pred[i]).size());
        ++count[deadline[i]];
    }
    int previous = 0;
    for (int t = 1; t <= n; ++t) {
        int limit = t, total = 0;
        for (; limit <= n; ++limit) {
            total += count[limit];
            if (total == limit - t + 1) break;
        }
        int chosen = 0;
        double top = NEG;
        for (int x = 1; x <= n; ++x) {
            if (used[x] || degree[x] || release[x] > t ||
                deadline[x] > limit) continue;
            double priority = reverse ? 1 - density[x] : density[x];
            double value = weight < 0 ? priority :
                weight * priority + (reverse ? affinity(x, previous)
                                             : affinity(previous, x));
            if (noise) value += noise * rnd(10000) * 0.0001;
            if (value > top) {
                top = value;
                chosen = x;
            }
        }
        if (!chosen) return;
        cur.order[reverse ? n + 1 - t : t] = chosen;
        used[chosen] = true;
        --count[deadline[chosen]];
        for (int y : reverse ? pred[chosen] : succ[chosen]) --degree[y];
        previous = chosen;
    }
    evaluate();
}

/** 更新逆排列、费用前缀和以及位置窗口余量。 */
inline void refresh(int first, int last) {
    for (int i = first; i <= last; ++i) {
        int x = cur.order[i];
        pos[x] = i;
        sumO[i] = sumO[i - 1] + output[x];
        sumP[i] = sumP[i - 1] + price[x];
        slackL[i] = i - low[x];
        slackR[i] = high[x] - i;
    }
}

/** 计算连续块在指定方向可移动的最大距离。 */
inline int room(int a, int b, bool left) {
    int limit = left ? a : n - b;
    if (unrestricted) return limit;
    for (int i = a + 1; i <= b && limit; ++i) {
        int x = cur.order[i];
        if (left) {
            limit = min(limit, slackL[i]);
            for (int y : pred[x])
                if (pos[y] <= a) limit = min(limit, a - pos[y]);
        } else {
            limit = min(limit, slackR[i]);
            for (int y : succ[x])
                if (pos[y] > b) limit = min(limit, pos[y] - b - 1);
        }
    }
    return limit;
}

/** 检查整段平移后的窗口约束。 */
inline bool fits(int a, int b, int shift) {
    if (!shift) return true;
    const int* slack = shift > 0 ? slackR : slackL;
    int need = abs(shift);
    for (int i = a + 1; i <= b; ++i)
        if (slack[i] < need) return false;
    return true;
}

/** 检查三个连续区块首尾互换后的全部跨块约束。 */
inline bool legal(const Move& m) {
    if (unrestricted) return true;
    int a = m.a, b = m.b, c = m.c, d = m.d;
    if (b == c) {
        if (m.checked == 1) return fits(c, d, a - c);
        if (m.checked == -1) return fits(a, b, d - b);
        if (b - a <= d - c)
            return room(a, b, false) >= d - b && fits(c, d, a - c);
        return room(c, d, true) >= c - a && fits(a, b, d - b);
    }
    if (m.checked != 1 && room(a, b, false) < d - b) return false;
    if (m.checked != -1 && room(c, d, true) < c - a) return false;
    return fits(b, c, d - c - (b - a));
}

/** 从可移动任务出发生成插入、旋转以及不等长区块交换。 */
inline bool randomMove(Move& m) {
    int x = pos[mobile[rnd(int(mobile.size()))]];
    bool left = word() & 1;
    int roll = rnd(100);
    int k = roll < 55 ? 1 : roll < 74 ? 2 :
            roll < 89 ? 3 + rnd(3) :
            roll < 97 ? 6 + rnd(10) : 1 + rnd(max(1, n / 4));
    int a = left ? x - k : x - 1, b = a + k;
    if (a < 0 || b > n) return false;
    int limit = room(a, b, left);
    if (!limit) return false;
    int step = 1 + rnd(limit);
    if (rnd(100) < 40) step = 1 + rnd(step);
    int h = step, type = rnd(100);
    if (type < 39 && k <= step) h = k;
    else if (type < 55) h = 1 + rnd(min(step, 6));
    if (left) m = {a - step, a - step + h, a, b, -1};
    else m = {a, b, b + step - h, b + step, 1};
    return true;
}

/** 在高排名候选边中进行偏向前列的随机抽样。 */
inline int pick(const vector<int>& list) {
    if (list.empty()) return 0;
    int width = min(int(list.size()), 4 + rnd(40));
    return list[rnd(1 + rnd(width))];
}

/** 利用两条优质边决定三个切口，失败时改用单边引导。 */
inline bool guidedMove(Move& m) {
    int y = 1 + rnd(n - 1);
    int u = pick(incoming[cur.order[y + 1]]);
    int v = pick(outgoing[cur.order[y]]);
    int x = u ? pos[u] : -1;
    int z = v ? pos[v] - 1 : -1;

    if (x >= 0 && z >= 0 && rnd(100) < 76) {
        if (x < y && y < z) m = {x, y, y, z};
        else if (y < z && z < x) m = {y, z, z, x};
        else if (z < x && x < y) m = {z, x, x, y};
        else goto single;
        return true;
    }

single:
    int p = y, q = z;
    if (z < 0 || z == y || (x >= 0 && x != y && (word() & 1))) {
        p = x;
        q = y;
    }
    if (p < 0 || q < 0 || p == q) return false;
    int l = min(p, q), r = max(p, q);
    int k = rnd(100) < 58 ? 1 : 2 + rnd(5);
    if (rnd(100) < 40) {
        k = min(k, r - l);
        int h = rnd(100) < 78 ? k : 1 + rnd(5);
        if ((word() & 1) && r + h <= n)
            m = {l, l + k, r, r + h};
        else if (l >= h)
            m = {l - h, l, r - k, r};
        else return false;
    } else if (p < q) {
        if ((word() & 1) && l >= k) m = {l - k, l, l, r};
        else if (r + k <= n) m = {l, r, r, r + k};
        else return false;
    } else {
        if (r - l < 2) return false;
        k = min(k, r - l - 1);
        int mid = (word() & 1) ? l + k : r - k;
        m = {l, mid, mid, r};
    }
    return true;
}

/**
 * 由三个区块的输出量和单价总和计算精确费用差。
 * 仅重算切口边，先进行退火筛选，再检查较昂贵的依赖约束。
 */
inline double trial(const Move& m, bool cheap, double temperature,
                    double penalty) {
    int a = m.a, b = m.b, c = m.c, d = m.d;
    i64 ox = sumO[b] - sumO[a], px = sumP[b] - sumP[a];
    i64 oz = sumO[c] - sumO[b], pz = sumP[c] - sumP[b];
    i64 oy = sumO[d] - sumO[c], py = sumP[d] - sumP[c];
    i64 dc = px * (oz + oy) - ox * (pz + py) + oy * pz - oz * py;

    int* o = cur.order;
    int dg = 0, dr = 0;
    auto replace = [&](int from, int to) {
        Edge old = edge[o[from]][o[from + 1]];
        Edge add = edge[o[from]][o[to]];
        dg += add.gain - old.gain;
        dr += add.risk - old.risk;
    };
    replace(a, c + 1);
    replace(b, d + 1);
    if (b == c) replace(d, a + 1);
    else {
        replace(c, a + 1);
        replace(d, b + 1);
    }

    double value = -double(dc);
    if (!cheap) {
        double cost = double(dc);
        if (cur.cost > budget || cur.cost + dc > budget) {
            i64 old = max<i64>(0, cur.cost - budget);
            i64 now = max<i64>(0, cur.cost + dc - budget);
            cost += penalty * double(now - old);
        }
        value = dg - max(1.0, cur.gain + 0.5 * dg) *
                     (cost * invBudget + 2e-6 * dr);
    }
    if (temperature < 0) return legal(m) ? abs(value) : 0;
    if (!temperature && (value <= 0 || (!cheap && cur.cost + dc > budget)))
        return 0;
    if (value < 0 && -value > temperature * logTable[word() & 16383])
        return 0;
    if (!legal(m)) return 0;

    int* dest = copy(o + c + 1, o + d + 1, temp);
    dest = copy(o + b + 1, o + c + 1, dest);
    dest = copy(o + a + 1, o + b + 1, dest);
    copy(temp, dest, o + a + 1);
    cur.cost += dc;
    cur.gain += dg;
    cur.risk += dr;
    refresh(a + 1, d);
    remember();
    return 1;
}

double lossScale = 100000;

/** 以合法移动损失的分位数标定温度，并反馈调节超预算罚项。 */
void anneal(double end, int round, bool cheap) {
    cur = cheap ? cheapest : best;
    refresh(1, n);

    double sample[640];
    int count = 0;
    for (int i = -16 * n; i < 4500 && count < 640; ++i) {
        if ((i & 511) == 0 && elapsed() >= end) return;
        Move m;
        if (!randomMove(m)) continue;
        double value = trial(m, cheap, i < 0 ? 0 : -1, 0);
        if (i >= 0 && value > 1e-10) sample[count++] = value;
        if (cheap && best.cost) return;
    }
    double scale = 1;
    if (count) {
        int index = count * 42 / 100;
        nth_element(sample, sample + index, sample + count);
        scale = sample[index];
    }
    if (!cheap) lossScale = scale;

    int hits = 0;
    if (!cheap) {
        for (int i = 0; i < 512; ++i) {
            Move m;
            if (guidedMove(m) && legal(m)) ++hits;
        }
    }
    double guide = min(0.76, 1.18 * sqrt(hits / 512.0));
    double start = cheap ? 0.29 : round == 0 ? 0.135 :
                   round % 3 == 1 ? 0.059 :
                   round % 3 == 2 ? 0.033 : 0.046;
    double cooling = log((cheap ? 0.00015 : 0.010) / start);
    double begin = elapsed(), duration = end - begin;
    if (duration <= 0) return;

    double penalty = 2.0;
    for (;;) {
        double now = elapsed();
        if (now >= end) break;
        double t = (now - begin) / duration;
        double temperature = scale * start * exp(cooling * t);
        if (t > 0.93) {
            double tail = (1 - t) / 0.07;
            temperature *= tail * tail;
        }
        int threshold = int(10000 * guide *
                            (0.4 + 0.6 * min(1.0, t * 1.8)));
        int over = 0;
        for (int i = 0; i < 384; ++i) {
            over += cur.cost > budget;
            Move m;
            bool ok = threshold && rnd(10000) < threshold ?
                      guidedMove(m) : randomMove(m);
            if (!ok) continue;
            trial(m, cheap, temperature, penalty);
            if (cheap && best.cost) return;
        }
        if (!cheap) {
            double target = t < 0.83 ? 0.09 : 0.012;
            penalty *= exp(min(0.65, 1.8 * (over / 384.0 - target)));
            penalty = clamp(penalty, 1.0, 1e8);
        }
    }
}

struct Block {
    int start = 0, len = 0;
    int out = 0, price = 0;
    int lo = 0, hi = N;
    int wait = 0;
    bitset<N> need;
};

struct Cell {
    double value[W];
    int last, length, produced;
};

Cell dp[2][MASKS];
unsigned char parent[N][MASKS][W];
int history[N][W], removed[N], queueMask[2][MASKS];

/**
 * 滑动窗口动态规划。每步引入一个新区块，同时要求一个旧区块已执行。
 * 两个方向的随机冒泡允许远距离移动，并保证原排列始终在搜索空间内。
 * 状态记录活动块的已执行集合及末块，集合唯一确定位置和累计输出量。
 */
void windowSearch(bool cheap, double multiplier, double kick) {
    int* o = cur.order;
    int d = rnd(100) < 25 ? 5 : rnd(100) < 72 ? 4 : 3;
    int width = n;
    if (rnd(100) < 53) width = min(n, 24 + rnd(105));
    int left = 1 + rnd(n - width + 1), right = left + width - 1;

    Block block[N];
    int group[N]{}, early[N]{}, late[N]{}, release[N]{};
    int m = 0, roll = rnd(100);
    int run = roll < 40 ? 1 : roll < 67 ? 2 :
              roll < 85 ? 3 : 4 + rnd(5);
    for (int i = left; i <= right; ++i) {
        if (i == left || !rnd(run)) {
            ++m;
            block[m].start = i;
            early[m] = late[m] = m;
        }
        Block& b = block[m];
        int x = o[i];
        group[x] = m;
        b.lo = max(b.lo, low[x] - 1 - b.len);
        b.hi = min(b.hi, high[x] - 1 - b.len);
        b.out += output[x];
        b.price += price[x];
        ++b.len;
    }
    if (m < 2) return;
    d = min(d, m - 1);
    int slots = 2 * d + 1;

    int passes = rnd(d + 1);
    int rate = 65 + rnd(35);
    for (int k = 0; k < passes; ++k) {
        for (int i = m; i > 1; --i)
            if (rnd(100) < rate) swap(early[i], early[i - 1]);
        for (int i = 1; i < m; ++i)
            if (rnd(100) < rate) swap(late[i], late[i + 1]);
    }
    for (int i = 1; i <= m; ++i) release[early[i]] = i;
    for (int i = left; i <= right; ++i) {
        int x = o[i], h = group[x];
        for (int y : pred[x]) {
            int j = group[y];
            if (!j || j == h) continue;
            block[h].need.set(j);
            block[h].wait = max(block[h].wait, release[j]);
        }
    }

    double gainWeight = max(1, cur.gain);
    double costWeight = cheap ? 1.0 : gainWeight * invBudget * multiplier;
    double risk = 2e-6 * gainWeight;
    auto value = [&](int x, int y) {
        return cheap ? 0.0 : edge[x][y].gain - risk * edge[x][y].risk;
    };

    int active[W]{}, slot[N]{}, ends[W]{};
    int initial = (1 << d) - 1;
    for (int j = d; j < slots; ++j) {
        active[j] = early[j - d + 1];
        slot[active[j]] = j;
    }
    ends[0] = o[left - 1];
    Cell& root = dp[0][initial];
    root.last = 1;
    root.length = left - 1;
    root.produced = 0;
    root.value[0] = 0;
    queueMask[0][0] = initial;
    int count = 1;

    for (int t = 1; t <= m; ++t) {
        if ((t & 31) == 0 && elapsed() >= LIMIT) return;
        int from = (t - 1) & 1, to = t & 1;
        if (t > 1) {
            int j = removed[t - 1];
            active[j] = early[t + d];
            slot[active[j]] = j;
        }
        int drop = t <= d ? t - 1 : slot[late[t - d]];
        removed[t] = drop;
        int dropBit = 1 << drop;
        int available = 0, need[W]{};
        double arc[W][W];

        for (int j = 0; j < slots; ++j) {
            int h = active[j];
            history[t][j] = h;
            if (!h || block[h].wait > t + d) continue;
            available |= 1 << j;
            int first = o[block[h].start];
            for (int k = 0; k < slots; ++k) {
                if (block[h].need[active[k]]) need[j] |= 1 << k;
                arc[j][k] = value(ends[k], first);
                if (kick && ends[k] == o[block[h].start - 1])
                    arc[j][k] -= kick;
            }
        }

        int nextCount = 0;
        for (int i = 0; i < count; ++i) {
            int mask = queueMask[from][i];
            Cell& prev = dp[from][mask];
            int candidates = available & ~mask;
            if (!(mask & dropBit)) candidates &= dropBit;
            while (candidates) {
                int j = __builtin_ctz(unsigned(candidates));
                candidates &= candidates - 1;
                Block& b = block[active[j]];
                if ((need[j] & ~mask) || prev.length < b.lo ||
                    prev.length > b.hi) continue;

                double top = NEG;
                int choice = 0;
                for (int bits = prev.last; bits; bits &= bits - 1) {
                    int k = __builtin_ctz(unsigned(bits));
                    double score = prev.value[k] + arc[j][k];
                    if (score > top) {
                        top = score;
                        choice = k;
                    }
                }
                int nextMask = (mask | (1 << j)) ^ dropBit;
                Cell& next = dp[to][nextMask];
                if (!next.last) {
                    queueMask[to][nextCount++] = nextMask;
                    next.length = prev.length + b.len;
                    next.produced = prev.produced + b.out;
                }
                next.last |= 1 << j;
                next.value[j] = top - costWeight * prev.produced * b.price;
                parent[t][nextMask][j] = static_cast<unsigned char>(choice);
            }
            prev.last = 0;
        }
        if (!nextCount) return;
        count = nextCount;
        for (int j = 0; j < slots; ++j) {
            Block& b = block[active[j]];
            ends[j] = active[j] ? o[b.start + b.len - 1] : 0;
        }
    }

    int mask = queueMask[m & 1][0], last = -1;
    double top = NEG;
    for (int i = 0; i < count; ++i) {
        int state = queueMask[m & 1][i];
        Cell& cell = dp[m & 1][state];
        for (int bits = cell.last; bits; bits &= bits - 1) {
            int j = __builtin_ctz(unsigned(bits));
            double score = cell.value[j] + value(ends[j], o[right + 1]);
            if (score > top) {
                top = score;
                mask = state;
                last = j;
            }
        }
        cell.last = 0;
    }
    if (last < 0) return;

    int write = right;
    for (int t = m; t >= 1; --t) {
        Block& b = block[history[t][last]];
        for (int i = b.start + b.len - 1; i >= b.start; --i)
            temp[write--] = o[i];
        int previous = parent[t][mask][last];
        mask = (mask | (1 << removed[t])) ^ (1 << last);
        last = previous;
    }
    copy(temp + left, temp + right + 1, o + left);
    evaluate();
}

/** 交替使用扰动和精确窗口优化，动态调整费用的拉格朗日权重。 */
void refine(double end, bool cheap) {
    double multiplier = 1;
    for (int it = 0; elapsed() + 0.6 < end; ++it) {
        if (cheap || it % 9 == 0) cur = cheap ? cheapest : best;
        double kick = !cheap && it % 9 == 1 ?
                      lossScale * (0.025 + 0.0005 * rnd(100)) : 0;
        if (!cheap) {
            if (cur.cost > budget) multiplier = min(1e5, multiplier * 2.5);
            else if (cur.cost < 0.98 * budget) multiplier = 1;
            else multiplier = max(1.0, multiplier * 0.72);
        }
        windowSearch(cheap, multiplier, kick);
        if (cheap && best.cost) return;
        if (!cheap && cur.cost > budget && it % 3 == 2) cur = best;
    }
}

/** 先解决预算可行性，再交替进行多轮退火和滑动窗口重排。 */
void solve() {
    readInstance();
    preprocess();

    for (double weight : {-1.0, 0.0, 50000.0, 160000.0, 350000.0}) {
        construct(false, weight, 0);
        construct(true, weight, 0);
    }
    for (int i = 0; i < 6 && elapsed() < LIMIT; ++i)
        construct(i & 1, i < 2 ? 20000.0 : 110000.0, 26000.0);

    if (mobile.size() >= 2) {
        int attempts = 0;
        while (!best.cost && elapsed() < LIMIT) {
            if (attempts++) construct(attempts & 1, -1, 0.07);
            if (best.cost) break;
            double begin = elapsed();
            double end = min(LIMIT, begin + SEARCH_MS * 0.14);
            anneal(begin + 0.78 * (end - begin), attempts, true);
            if (!best.cost) refine(end, true);
        }

        if (best.cost) {
            int rounds = clamp(1250 / n, 3, 11);
            double begin = elapsed();
            double unit = (LIMIT - begin) / (rounds + 1);
            for (int r = 0; r < rounds && elapsed() < LIMIT; ++r) {
                double start = elapsed();
                double end = r + 1 == rounds ? LIMIT : begin + (r + 2) * unit;
                double share = r == 0 ? 0.82 : r + 1 == rounds ? 0.62 : 0.73;
                anneal(start + share * (end - start), r, false);
                refine(end, false);
            }
        }
    }

    const State& answer = best.cost ? best : cheapest;
    for (int i = 1; i <= n; ++i)
        printf("%d%c", answer.order[i], i == n ? '\n' : ' ');
}

} // namespace routing

/** 求解单个实例并输出任务编号排列。 */
int main() {
    routing::solve();
    return 0;
}