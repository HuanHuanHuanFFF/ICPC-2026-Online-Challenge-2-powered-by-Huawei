#include <algorithm>
#include <bit>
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
using U64 = uint64_t;
using Clock = chrono::steady_clock;

constexpr int N = 512;
constexpr int WIDTH = 64;
constexpr double LIMIT = SEARCH_MS - 4.0;
constexpr double NEG = -1e90;
const auto startup = Clock::now();

/** 从启动时刻计时，包含输入和预处理。 */
inline double elapsed() {
    return chrono::duration<double, milli>(Clock::now() - startup).count();
}

unsigned char buffer[65536];
int cursor, bytes;

/** 使用固定大小的缓冲区读取字符。 */
inline int readChar() {
    if (cursor == bytes) {
        bytes = int(fread(buffer, 1, sizeof(buffer), stdin));
        cursor = 0;
        if (!bytes) return -1;
    }
    return buffer[cursor++];
}

/** 精确读取整数或指定倍率的非负定点数。 */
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

U64 seed = 0x8ad725fc91e364b7ULL;
double logTable[16384];

/** 生成均匀的32位伪随机数。 */
inline uint32_t word() {
    seed ^= seed >> 12;
    seed ^= seed << 25;
    seed ^= seed >> 27;
    return uint32_t((seed * 2685821657736338717ULL) >> 32);
}

/** 使用乘法高位生成半开区间内的整数。 */
inline int rnd(int bound) {
    return int((U64(word()) * unsigned(bound)) >> 32);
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

/** 分离固定费用，计算按费用排序的任务优先级。 */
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
        double a = double(price[i]) * max<i64>(1, totalO);
        density[i] = a / (a + double(output[i]) * totalP);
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

/** 按祖先数量排序，利用互斥占位递推最早执行位置。 */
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

/** 用对数得分的一阶导数估计有向边价值。 */
inline double affinity(int x, int y) {
    return edge[x][y].gain - riskWeight * edge[x][y].risk;
}

/** 计算传递闭包和约简，按端点的替代收益修正候选边排名。 */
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
            if (i == j || after[j][i] || (after[i] & before[j]).any())
                continue;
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

/** 分别保留最低费用排列和预算内真实得分最高的排列。 */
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

/** 由完整排列精确重算费用、收益及风险。 */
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

/** 在最早饱和的截止期前缀中选择就绪任务，支持双向构造。 */
void construct(bool rev, double weight, double noise) {
    int release[N], deadline[N], degree[N], count[N]{};
    bool used[N]{};
    for (int i = 1; i <= n; ++i) {
        release[i] = rev ? n + 1 - high[i] : low[i];
        deadline[i] = rev ? n + 1 - low[i] : high[i];
        degree[i] = int((rev ? succ[i] : pred[i]).size());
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
            double priority = rev ? 1 - density[x] : density[x];
            double value = weight < 0 ? priority :
                weight * priority + (rev ? affinity(x, previous)
                                         : affinity(previous, x));
            if (noise) value += noise * rnd(10000) * 0.0001;
            if (value > top) {
                top = value;
                chosen = x;
            }
        }
        if (!chosen) return;
        cur.order[rev ? n + 1 - t : t] = chosen;
        used[chosen] = true;
        --count[deadline[chosen]];
        for (int y : rev ? pred[chosen] : succ[chosen]) --degree[y];
        previous = chosen;
    }
    evaluate();
}

/** 增量维护逆排列、费用前缀和及窗口余量。 */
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

/** 计算区块不跨越外部依赖和位置窗口的最大位移。 */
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

/** 检查区块平移后的全部位置窗口。 */
inline bool fits(int a, int b, int shift) {
    if (!shift) return true;
    const int* slack = shift > 0 ? slackR : slackL;
    int need = abs(shift);
    for (int i = a + 1; i <= b; ++i)
        if (slack[i] < need) return false;
    return true;
}

/** 将三个连续区块 XZY 改为 YZX，检查跨块约束。 */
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

/** 混合单点插入、短块旋转、等长交换及不等长交换。 */
inline bool randomMove(Move& m) {
    int x = pos[mobile[rnd(int(mobile.size()))]];
    bool left = word() & 1;
    int roll = rnd(100);
    int k = roll < 54 ? 1 : roll < 73 ? 2 :
            roll < 88 ? 3 + rnd(3) :
            roll < 97 ? 6 + rnd(10) : 1 + rnd(max(1, n / 4));
    int a = left ? x - k : x - 1, b = a + k;
    if (a < 0 || b > n) return false;
    int limit = room(a, b, left);
    if (!limit) return false;
    int step = 1 + rnd(limit);
    if (rnd(100) < 43) step = 1 + rnd(step);
    int h = step, type = rnd(100);
    if (type < 40 && k <= step) h = k;
    else if (type < 55) h = 1 + rnd(min(step, 6));
    if (left) m = {a - step, a - step + h, a, b, -1};
    else m = {a, b, b + step - h, b + step, 1};
    return true;
}

/** 从高排名候选中抽样，部分尝试优先选择当前位置较近的任务。 */
inline int pick(const vector<int>& list, int anchor) {
    if (list.empty()) return 0;
    int width = min(int(list.size()), 4 + rnd(42));
    int x = list[rnd(1 + rnd(width))];
    if (word() & 1) {
        int y = list[rnd(1 + rnd(width))];
        if (abs(pos[y] - anchor) < abs(pos[x] - anchor)) x = y;
    }
    return x;
}

/** 对较弱切口提高抽样概率，优先同时建立两条高价值边。 */
inline bool guidedMove(Move& m) {
    int* o = cur.order;
    int y = 1 + rnd(n - 1);
    if (rnd(4) == 0) {
        int w = 1 + rnd(n - 1);
        if (affinity(o[w], o[w + 1]) < affinity(o[y], o[y + 1]))
            y = w;
    }
    int u = pick(incoming[o[y + 1]], y);
    int v = pick(outgoing[o[y]], y + 1);
    int x = u ? pos[u] : -1;
    int z = v ? pos[v] - 1 : -1;
    if (x >= 0 && z >= 0 && rnd(100) < 78) {
        if (x < y && y < z) {
            m = {x, y, y, z};
            return true;
        }
        if (y < z && z < x) {
            m = {y, z, z, x};
            return true;
        }
        if (z < x && x < y) {
            m = {z, x, x, y};
            return true;
        }
    }
    int p = y, q = z;
    if (z < 0 || z == y || (x >= 0 && x != y && (word() & 1))) {
        p = x;
        q = y;
    }
    if (p < 0 || q < 0 || p == q) return false;
    int l = min(p, q), r = max(p, q);
    int k = rnd(100) < 55 ? 1 : 2 + rnd(6);
    if (rnd(100) < 37) {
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
 * 精确计算区块间费用差，仅重算切口边。
 * 负温度用于采样，零温度用于爬山，正温度用于退火。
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

/** 用合法移动损失分位数标定温度，反馈调节超预算罚项。 */
void anneal(double end, int round, bool cheap) {
    cur = cheap ? cheapest : best;
    refresh(1, n);
    double sample[640];
    int count = 0;
    for (int i = -18 * n; i < 4800 && count < 640; ++i) {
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

    int hits = 0;
    if (!cheap) {
        for (int i = 0; i < 512; ++i) {
            Move m;
            if (guidedMove(m) && legal(m)) ++hits;
        }
    }
    double guide = min(0.72, 1.12 * sqrt(hits / 512.0));
    double start = cheap ? 0.30 : round == 0 ? 0.132 :
                   round % 3 == 1 ? 0.057 :
                   round % 3 == 2 ? 0.030 : 0.044;
    double cooling = log((cheap ? 0.00012 : 0.008) / start);
    double begin = elapsed(), duration = end - begin;
    if (duration <= 0) return;

    double penalty = 2;
    for (;;) {
        double now = elapsed();
        if (now >= end) break;
        double t = (now - begin) / duration;
        double temperature = scale * start * exp(cooling * t);
        if (t > 0.94) {
            double tail = (1 - t) / 0.06;
            temperature *= tail * tail;
        }
        int threshold = int(10000 * guide *
                            (0.40 + 0.60 * min(1.0, t * 1.7)));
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
            double target = t < 0.84 ? 0.09 : 0.010;
            penalty *= exp(min(0.65, 1.8 * (over / 384.0 - target)));
            penalty = clamp(penalty, 1.0, 1e8);
        }
    }
}

struct Block {
    int l = 0, r = 0, lo = 0, hi = N;
    int out = 0, price = 0;
    U64 need = 0;
};

struct Node {
    U64 rest;
    double value;
    int time, last, parent;
};

Node layer[64][WIDTH];
double arc[64][64];

/**
 * 随机切分连续区间，对最多60个保序块进行束搜索。
 * 状态记录剩余集合、末块和当前位置，哈希分桶保留多样化路径。
 * 每次选择新区块时，精确累计它与被跳过区块的费用差。
 * 通过扣除原切口的两端价值，使不同部分路径具有可比的评分。
 */
void beamSearch(bool cheap) {
    cur = cheap ? cheapest : best;
    int* o = cur.order;
    int k = min(n, 14 + rnd(47));
    int run = 1 << max(0, rnd(6) - 2);
    int len = min(n, k * run);
    int left = 1 + rnd(n - len + 1);
    if (rnd(8) == 0) left = (word() & 1) ? 1 : n - len + 1;
    int right = left + len - 1;

    Block block[64];
    U64 group[N]{}, expired[N]{};
    int j = 0;
    block[0].l = left;
    for (int i = left; i <= right; ++i) {
        Block& b = block[j];
        int x = o[i], offset = i - b.l;
        b.out += output[x];
        b.price += price[x];
        b.lo = max(b.lo, low[x] - offset);
        b.hi = min(b.hi, high[x] - offset);
        group[x] = U64(1) << j;
        for (int y : pred[x]) b.need |= group[y];

        // 按剩余切口数进行无放回抽样。
        if (i == right || rnd(right - i) < k - 1 - j) {
            b.r = i;
            b.need &= ~(U64(1) << j);
            expired[b.hi + 1] |= U64(1) << j;
            block[++j].l = i + 1;
        }
    }
    if (j != k) return;
    block[k].r = left - 1;
    block[k].l = right + 1;
    for (int i = 1; i <= right + 1; ++i)
        expired[i] |= expired[i - 1];

    double weight = max(1, cur.gain);
    double factor = cheap ? 1.0 : weight * invBudget;
    if (!cheap && cur.cost > 0.975 * budget && rnd(100) < 45)
        factor *= 1.0 + rnd(3000) * 0.001;

    double risk = 2e-6 * weight;
    double share = 0.1 + rnd(801) * 0.001;
    auto value = [&](int a, int b) {
        return cheap ? 0.0 : edge[a][b].gain - risk * edge[a][b].risk;
    };
    for (int a = 0; a <= k; ++a) {
        int x = block[a].r;
        double old = share * value(o[x], o[x + 1]);
        for (int b = 0; b <= k; ++b) {
            int y = block[b].l;
            arc[a][b] = value(o[x], o[y]) - old -
                        (1 - share) * value(o[y - 1], o[y]);
        }
    }

    U64 full = (U64(1) << k) - 1;
    U64 salt = (U64(word()) << 32) | (word() | 1U);
    layer[0][0] = {full, 0, left, k, -1};

    for (int depth = 0; depth < k; ++depth) {
        if ((depth & 7) == 0 && elapsed() >= LIMIT) return;
        Node* next = layer[depth + 1];
        for (int h = 0; h < WIDTH; ++h) next[h].value = NEG;
        bool any = false;
        int width = depth ? WIDTH : 1;
        for (int h = 0; h < width; ++h) {
            const Node& s = layer[depth][h];
            if (s.value == NEG) continue;
            int hash = int((s.rest * salt) >> 58);
            i64 skippedO = 0, skippedP = 0;
            for (U64 bits = s.rest; bits; bits &= bits - 1) {
                int id = countr_zero(bits);
                const Block& b = block[id];
                U64 rest = s.rest ^ (U64(1) << id);
                int t = s.time + b.r - b.l + 1;

                if (!(b.need & s.rest) && s.time >= b.lo &&
                    s.time <= b.hi && !(expired[t] & rest)) {
                    i64 saving = skippedO * b.price - skippedP * b.out;
                    double score = s.value + arc[s.last][id] +
                                   factor * double(saving);
                    int bucket = hash ^ id;
                    if (!rest) {
                        score += arc[id][k];
                        bucket = 0;
                    }
                    Node& target = next[bucket];
                    if (score > target.value) {
                        target = {rest, score, t, id, h};
                        any = true;
                    }
                }
                skippedO += b.out;
                skippedP += b.price;
            }
        }
        if (!any) return;
    }

    // 回溯完整路径后按真实非线性目标重新评价。
    int write = right, index = 0;
    for (int depth = k; depth > 0; --depth) {
        const Node& s = layer[depth][index];
        const Block& b = block[s.last];
        for (int i = b.r; i >= b.l; --i) temp[write--] = o[i];
        index = s.parent;
    }
    copy(temp + left, temp + right + 1, o + left);
    evaluate();
}

/** 在不同区间和分块尺度上反复联合优化多个切口。 */
void refine(double end, bool cheap) {
    while (elapsed() + 0.8 < end) {
        beamSearch(cheap);
        if (cheap && best.cost) return;
    }
}

/** 多起点构造后优先寻求预算可行解，再交替退火与束搜索。 */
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
            double start = elapsed();
            double end = min(LIMIT, start + SEARCH_MS * 0.145);
            anneal(start + 0.78 * (end - start), attempts, true);
            if (!best.cost) refine(end, true);
        }

        if (best.cost) {
            int rounds = clamp(1250 / n, 3, 11);
            double begin = elapsed();
            double unit = (LIMIT - begin) / (rounds + 1);
            for (int r = 0; r < rounds && elapsed() < LIMIT; ++r) {
                double start = elapsed();
                double end = r + 1 == rounds ? LIMIT : begin + (r + 2) * unit;
                double share = r == 0 ? 0.84 : r + 1 == rounds ? 0.64 : 0.75;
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

/** 从标准输入读取单个实例并输出任务执行顺序。 */
int main() {
    routing::solve();
    return 0;
}