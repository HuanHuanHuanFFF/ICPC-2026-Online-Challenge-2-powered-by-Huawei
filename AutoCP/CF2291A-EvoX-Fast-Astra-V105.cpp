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
using Mask = uint64_t;
using Clock = chrono::steady_clock;

const auto startup = Clock::now();
constexpr int N = 512, W = 256;
constexpr double LIMIT = SEARCH_MS - 5.0;
constexpr double NEG = -1e80;

/** 从程序启动时刻计时，包含读入和预处理。 */
inline double elapsed() {
    return chrono::duration<double, milli>(Clock::now() - startup).count();
}

unsigned char buffer[65536];
int cursor, bytes;

/** 使用固定缓冲区读取标准输入。 */
inline int readChar() {
    if (cursor == bytes) {
        bytes = int(fread(buffer, 1, sizeof(buffer), stdin));
        cursor = 0;
        if (!bytes) return -1;
    }
    return buffer[cursor++];
}

/** 将非负十进制数精确转换为定点整数。 */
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

Mask seed = 0x93cf71ab8d2e64f5ULL;
double logTable[16384];

/** 生成均匀的32位伪随机数。 */
inline uint32_t word() {
    seed ^= seed >> 12;
    seed ^= seed << 25;
    seed ^= seed >> 27;
    return uint32_t((seed * 2685821657736338717ULL) >> 32);
}

/** 用乘法高位映射到半开整数区间。 */
inline int rnd(int bound) {
    return int((Mask(word()) * unsigned(bound)) >> 32);
}

struct Edge {
    int gain, risk;
};

struct Plan {
    int order[N]{};
    i64 cost = 0;
    int gain = 0, risk = 0;
};

struct Move {
    int a, b, c, d, checked = 0;
};

int n, quality, output[N], price[N], low[N], high[N];
i64 budget, baseCost;
double invBudget, riskWeight, density[N], lossScale = 100000;
Edge edge[N][N];
bitset<N> before[N], after[N];
vector<int> pred[N], succ[N], candidates[N], mobile;
bool unrestricted = true;

Plan cur, best, cheapest;
double bestScore = NEG;
int pos[N], sumO[N], sumP[N], temp[N];

/** 分离固定费用，计算费用排序优先级。 */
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
        baseCost += i64(initial) * price[i] + number() * output[i];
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

/** 按祖先的最早执行时间和互斥占位收紧窗口。 */
void tighten(bitset<N>* ancestors, int* bound) {
    int ids[N], degree[N];
    for (int i = 1; i <= n; ++i) {
        ids[i] = i;
        degree[i] = int(ancestors[i].count());
    }
    sort(ids + 1, ids + n + 1, [&](int x, int y) {
        return degree[x] < degree[y];
    });
    for (int i = 1; i <= n; ++i) {
        int x = ids[i], count[N]{}, last = 0;
        for (int y = 1; y <= n; ++y)
            if (ancestors[x][y]) ++count[bound[y]];
        for (int t = 1; t <= n; ++t)
            if (count[t]) last = max(last, t - 1) + count[t];
        bound[x] = max(bound[x], last + 1);
    }
}

/** 用对数目标的一阶导数估计相邻边价值。 */
inline double affinity(int x, int y) {
    return edge[x][y].gain - riskWeight * edge[x][y].risk;
}

/** 求传递闭包和约简，按端点替代收益筛选候选边。 */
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

    double col[N]{};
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
            candidates[i].push_back(j);
            col[j] = max(col[j], affinity(i, j));
        }
    }
    for (int i = 1; i <= n; ++i) {
        auto& v = candidates[i];
        int k = min(40, int(v.size()));
        partial_sort(v.begin(), v.begin() + k, v.end(), [&](int x, int y) {
            return affinity(i, x) - 0.55 * col[x] >
                   affinity(i, y) - 0.55 * col[y];
        });
        v.resize(k);
    }
    for (int i = 0; i < 16384; ++i)
        logTable[i] = -log((i + 0.5) / 16384);
}

/** 独立保存最低费用排列和预算内真实得分最高的排列。 */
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

/** 完整重算费用、收益和风险，校正搜索目标的近似。 */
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

/** 在最早饱和截止期内选择就绪任务，支持双向构造。 */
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

/** 增量维护逆排列和费用前缀和。 */
inline void refresh(int first, int last) {
    for (int i = first; i <= last; ++i) {
        int x = cur.order[i];
        pos[x] = i;
        sumO[i] = sumO[i - 1] + output[x];
        sumP[i] = sumP[i - 1] + price[x];
    }
}

/** 求连续块不跨越外部依赖和位置窗口的最大位移。 */
inline int room(int a, int b, bool left) {
    int limit = left ? a : n - b;
    if (unrestricted) return limit;
    for (int i = a + 1; i <= b && limit; ++i) {
        int x = cur.order[i];
        if (left) {
            limit = min(limit, i - low[x]);
            for (int y : pred[x])
                if (pos[y] <= a) limit = min(limit, a - pos[y]);
        } else {
            limit = min(limit, high[x] - i);
            for (int y : succ[x])
                if (pos[y] > b) limit = min(limit, pos[y] - b - 1);
        }
    }
    return limit;
}

/** 检查首尾区块互换后所有跨块约束。 */
inline bool legal(const Move& m) {
    if (unrestricted) return true;
    int a = m.a, b = m.b, c = m.c, d = m.d;
    if (m.checked != 1 && room(a, b, false) < d - b) return false;
    if (m.checked != -1 && room(c, d, true) < c - a) return false;
    int shift = d - c - (b - a);
    if (shift) {
        for (int i = b + 1; i <= c; ++i) {
            int x = cur.order[i];
            if (i + shift < low[x] || i + shift > high[x]) return false;
        }
    }
    return true;
}

/** 用高价值出边决定下一切口，尽量避开原相邻边。 */
inline int nextCut(int i) {
    const auto& v = candidates[cur.order[i]];
    if (v.empty()) return i;
    int k = min(int(v.size()), 4 + rnd(37));
    int j = pos[v[rnd(1 + rnd(k))]] - 1;
    if (j == i) j = pos[v[rnd(k)]] - 1;
    return j;
}

/** 混合候选边旋转、短块插入和不等长区块交换。 */
inline bool generate(Move& m, int lo, int hi, bool guided) {
    if (guided) {
        int x = 1 + rnd(n - 1);
        int y = nextCut(x), z = nextCut(y);
        if (x < y && y < z) m = {x, y, y, z};
        else if (y < z && z < x) m = {y, z, z, x};
        else if (z < x && x < y) m = {z, x, x, y};
        else return false;
        return true;
    }
    int x = lo == 1 && hi == n ?
        pos[mobile[rnd(int(mobile.size()))]] : lo + rnd(hi - lo + 1);
    bool left = word() & 1;
    int roll = rnd(100);
    int k = roll < 54 ? 1 : roll < 73 ? 2 :
            roll < 89 ? 3 + rnd(3) :
            roll < 97 ? 6 + rnd(10) : 1 + rnd(max(1, n / 5));
    int a = left ? x - k : x - 1, b = a + k;
    if (a < lo - 1 || b > hi) return false;
    int limit = min(room(a, b, left), left ? a - lo + 1 : hi - b);
    if (!limit) return false;

    int step = 1 + rnd(limit);
    if (rnd(100) < 42) step = 1 + rnd(step);
    int h = step, type = rnd(100);
    if (type < 39 && k <= step) h = k;
    else if (type < 55) h = 1 + rnd(min(step, 6));
    if (left) m = {a - step, a - step + h, a, b, -1};
    else m = {a, b, b + step - h, b + step, 1};
    return true;
}

/** 仅重算切口边和区块间费用，先退火筛选再验证约束。 */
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

/** 用合法移动损失标定温度，支持全局退火和局部再加热。 */
void anneal(double end, bool cheap, int lo, int hi, double start) {
    cur = cheap ? cheapest : best;
    refresh(1, n);
    double sample[512];
    int count = 0;
    bool global = lo == 1 && hi == n;
    int warm = global ? 18 * n : 300;
    for (int i = -warm; i < 3600 && count < 512; ++i) {
        if (!(i & 511) && elapsed() >= end) return;
        Move m;
        if (!generate(m, lo, hi, false)) continue;
        double v = trial(m, cheap, i < 0 ? 0 : -1, 0);
        if (i >= 0 && v > 1e-10) sample[count++] = v;
        if (cheap && best.cost) return;
    }

    double scale = cheap ? 1 : lossScale;
    if (count) {
        int k = count * 42 / 100;
        nth_element(sample, sample + k, sample + count);
        scale = sample[k];
    }
    if (!cheap && global) lossScale = scale;

    int hits = 0;
    if (!cheap && global) {
        for (int i = 0; i < 256; ++i) {
            Move m;
            if (generate(m, lo, hi, true) && legal(m)) ++hits;
        }
    }
    double guide = min(0.62, 1.02 * sqrt(hits / 256.0));
    double cooling = log((cheap ? 0.00012 : 0.008) / start);
    double begin = elapsed(), duration = end - begin;
    if (duration <= 0) return;

    double penalty = 2;
    for (;;) {
        double now = elapsed();
        if (now >= end) break;
        double t = (now - begin) / duration;
        double temperature = scale * start * exp(cooling * t);
        if (t > 0.93) {
            double tail = (1 - t) / 0.07;
            temperature *= tail * tail;
        }
        int threshold = int(10000 * guide * (0.4 + 0.6 * t));
        int over = 0;
        for (int i = 0; i < 384; ++i) {
            over += cur.cost > budget;
            Move m;
            if (!generate(m, lo, hi, threshold && rnd(10000) < threshold))
                continue;
            trial(m, cheap, temperature, penalty);
            if (cheap && best.cost) return;
        }
        if (!cheap) {
            double target = t < 0.84 ? 0.09 : 0.012;
            penalty *= exp(min(0.65, 1.8 * (over / 384.0 - target)));
            penalty = clamp(penalty, 1.0, 1e8);
        }
    }
}

struct Block {
    int l = 0, r = 0, lo = 0, hi = N;
    int out = 0, price = 0, oldO = 0, oldP = 0;
    Mask need = 0;
};

struct Node {
    Mask rest;
    double value, rank;
    i64 saving;
    int time, out, price;
    short last, parent;
};

Node layer[64][W + 1];
double arc[64][64];

/**
 * 双向分块束搜索，位集预筛选窗口和候选边。
 * 每个逆序块对分别在两个端点累计费用差，完整排列恰好累计两次。
 * 对无法延续原边的状态提前扣除替代损失，减少无效分支。
 */
int beamSearch(bool cheap, int focus, double bonus) {
    bool rev = word() & 1;
    int o[N]{};
    for (int i = 1; i <= n; ++i)
        o[i] = cur.order[rev ? n + 1 - i : i];

    int k = min(n, 22 + rnd(40));
    int run = 1 << max(0, rnd(7) - 3);
    int len = min(n, k * run);
    if (run > 1) k = min(k, max(2, len * 2 / 3));

    int left = 1 + rnd(n - len + 1);
    if (focus && rnd(100) < 76) {
        int center = rev ? n + 1 - focus : focus;
        left = clamp(center - rnd(len), 1, n - len + 1);
    } else if (!rnd(8)) {
        left = (word() & 1) ? 1 : n - len + 1;
    }
    int right = left + len - 1;

    Block block[64];
    Mask group[N]{}, expired[N]{}, available[N]{}, choices[64]{};
    int j = 1, totalO = 0, totalP = 0;
    block[j].l = left;
    for (int i = left; i <= right; ++i) {
        Block& b = block[j];
        int x = o[i], offset = i - b.l;
        b.out += rev ? price[x] : output[x];
        b.price += rev ? output[x] : price[x];
        b.lo = max(b.lo, (rev ? n + 1 - high[x] : low[x]) - offset);
        b.hi = min(b.hi, (rev ? n + 1 - low[x] : high[x]) - offset);
        Mask bit = Mask(1) << j;
        group[x] = bit;
        for (int y : rev ? succ[x] : pred[x]) b.need |= group[y];

        if (i == right || rnd(right - i) < k - j) {
            b.r = i;
            b.need &= ~bit;
            b.oldO = totalO;
            b.oldP = totalP;
            totalO += b.out;
            totalP += b.price;
            expired[b.hi + 1] |= bit;
            available[b.lo] |= bit;
            block[++j].l = i + 1;
        }
    }
    if (j != k + 1) return 0;
    block[0].r = left - 1;
    Mask released = 0;
    for (int i = 1; i <= right + 1; ++i) {
        expired[i] |= expired[i - 1];
        released |= available[i];
        available[i] = released & ~expired[i];
    }

    double weight = max(1, cur.gain);
    double base = cheap ? 0.5 : 0.5 * weight * invBudget;
    double factor = base;
    if (!cheap && cur.cost > 0.975 * budget && rnd(100) < 48)
        factor *= 1.0 + rnd(3200) * 0.001;

    double risk = 2e-6 * weight;
    double boundary = (cur.gain - quality - risk * cur.risk) /
                      max(1, n - 1);
    auto value = [&](int x, int y) {
        if (cheap) return 0.0;
        if (!x || !y) return boundary;
        Edge e = rev ? edge[y][x] : edge[x][y];
        return e.gain - risk * e.risk;
    };

    double share = 0.15 + rnd(701) * 0.001;
    double old[64]{}, outLoss[64]{}, inLoss[64]{}, debt[64]{};
    double cutoff = cheap || !rnd(3) ? 1e60 :
                    lossScale * (0.12 + rnd(280) * 0.001);

    for (int b = 1; b <= k + 1; ++b) {
        old[b] = value(o[block[b].l - 1], o[block[b].l]);
        outLoss[b] = inLoss[b] = NEG;
    }
    for (int a = 0; a <= k; ++a) {
        int x = o[block[a].r];
        for (int b = 1; b <= k + 1; ++b) {
            if (a == b) continue;
            if (a + 1 == b) {
                choices[a] |= Mask(1) << b;
                continue;
            }
            int y = o[block[b].l];
            double v = value(x, y) - share * old[a + 1]
                       - (1 - share) * old[b];
            arc[a][b] = v + bonus;
            if (x && y && (rev ? after[x][y] : after[y][x])) continue;
            if (v >= -cutoff) choices[a] |= Mask(1) << b;
            outLoss[a + 1] = max(outLoss[a + 1], v);
            inLoss[b] = max(inLoss[b], v);
        }
    }

    double strength = cheap || !rnd(5) ? 0 : 0.22 + rnd(581) * 0.001;
    double bias = lossScale * (0.012 + rnd(76) * 0.001);
    for (int i = 1; i <= k + 1; ++i) {
        outLoss[i] = strength * clamp(bias - outLoss[i], 0.0,
                                      0.24 * lossScale);
        inLoss[i] = strength * clamp(bias - inLoss[i], 0.0,
                                     0.24 * lossScale);
        debt[i] = outLoss[i] + inLoss[i];
    }
    for (int a = 0; a <= k; ++a) {
        for (int b = 1; b <= k + 1; ++b) {
            if (a + 1 == b) arc[a][b] = debt[b];
            else arc[a][b] += outLoss[a + 1] + inLoss[b];
        }
    }

    Mask terminal = Mask(1) << (k + 1);
    Mask salt = Mask(word()) << 32;
    salt |= word() | 1U;
    int width = 64 << max(0, rnd(5) - 2);
    double top = 0;
    int take = 0, last = 0, parent = 0;

    for (int depth = 0; depth < k; ++depth) {
        if (!(depth & 3) && elapsed() >= LIMIT) return 0;
        Node* next = layer[depth + 1];
        for (int h = 0; h < width; ++h) next[h].rank = NEG;

        Mask suffix = terminal - (Mask(2) << depth);
        Mask remaining = terminal - (Mask(4) << depth);
        Block& first = block[depth + 1];
        layer[depth][width] = {
            suffix, -debt[depth + 1], 0, 0, first.l,
            first.oldO, first.oldP, short(depth), short(width)
        };

        for (int h = depth ? 0 : width; h <= width; ++h) {
            const Node& s = layer[depth][h];
            if (s.rank == NEG) continue;

            Mask options = s.rest & available[s.time] & choices[s.last];
            Mask urgent = s.rest & expired[s.time + 1];
            if (urgent) options &= urgent;
            int hash = int((s.rest * salt) >> 56);

            while (options) {
                int id = countr_zero(options);
                options &= options - 1;
                const Block& b = block[id];
                if (b.need & s.rest) continue;
                Mask bit = Mask(1) << id;
                Mask rest = s.rest ^ bit;
                int t = s.time + b.r - b.l + 1;
                if (expired[t] & rest) continue;

                // 两端对称计费，避免逐个扫描被跳过的区块。
                i64 delta = i64(b.oldO - s.out) * b.price
                          - i64(b.oldP - s.price) * b.out;
                i64 saving = s.saving + delta;
                double v = s.value + arc[s.last][id] + factor * delta;
                if (s.rest & (bit >> 1)) v -= debt[id];

                Mask successor = bit << 1;
                bool open = (rest | terminal) & successor;
                double stored = v - (open ? debt[id + 1] : 0);

                // 原前缀集合完整时，立即尝试接回未修改的后缀。
                if (rest == remaining &&
                    (cheap || 2 * (cur.cost - budget) <= saving)) {
                    double complete = stored + arc[id][depth + 2]
                                    + (base - factor) * saving;
                    if (complete > top + 1e-7) {
                        top = complete;
                        take = depth + 1;
                        last = id;
                        parent = h;
                    }
                }

                double rank = stored;
                if ((rest & successor) && (available[t] & successor) &&
                    !(block[id + 1].need & rest))
                    rank = v;

                int bucket = (hash ^ (id * 53)) & (width - 1);
                Node& dest = next[bucket];
                if (rank > dest.rank) {
                    dest = {rest, stored, rank, saving, t,
                            s.out + b.out, s.price + b.price,
                            short(id), short(h)};
                }
            }
        }
    }

    if (!take) return 0;
    int write = block[take].r;
    int center = (left + write) / 2;
    for (int d = take; d > 0; --d) {
        const Block& b = block[last];
        for (int i = b.r; i >= b.l; --i) {
            cur.order[rev ? n + 1 - write : write] = o[i];
            --write;
        }
        const Node& previous = layer[d - 1][parent];
        last = previous.last;
        parent = previous.parent;
    }
    evaluate();
    return rev ? n + 1 - center : center;
}

/** 交替执行扰动与精修，优先重新优化刚发生改变的区间。 */
void refine(double end, bool cheap, int focus) {
    for (int it = 0; elapsed() + 0.5 < end; ++it) {
        if (cheap || it % 7 == 0) {
            cur = cheap ? cheapest : best;
            if (it) focus = 0;
        }
        double bonus = !cheap && it % 7 == 2 ?
            lossScale * (0.019 + rnd(49) * 0.001) : 0;
        int changed = beamSearch(cheap, focus, bonus);
        if (changed) focus = changed;
        else if (!rnd(3)) focus = 0;
        if (cheap && best.cost) return;
    }
}

/** 先寻找预算可行解，再交替全局退火、局部再加热和束搜索。 */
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
            if (attempts++) construct(attempts & 1, -1, 0.08);
            if (best.cost) break;
            double begin = elapsed();
            double end = min(LIMIT, begin + SEARCH_MS * 0.14);
            anneal(begin + 0.75 * (end - begin), true, 1, n, 0.30);
            if (!best.cost) refine(end, true, 0);
        }

        if (best.cost && elapsed() < LIMIT) {
            double begin = elapsed();
            double duration = LIMIT - begin;
            anneal(begin + 0.31 * duration, false, 1, n, 0.128);
            refine(begin + 0.43 * duration, false, 0);

            int rounds = clamp(6000 / n, 12, 30);
            for (int r = 0; r < rounds && elapsed() < LIMIT; ++r) {
                double start = elapsed();
                double end = begin + duration *
                    (0.43 + 0.57 * (r + 1) / rounds);
                if (end <= start) continue;
                int len = min(n, 38 + rnd(115));
                if (r % 6 == 0) len = n;
                int left = 1 + rnd(n - len + 1);
                double heat = 0.032 + rnd(46) * 0.001;
                if (len == n) heat = r ? 0.037 : 0.057;
                double share = r + 1 == rounds ? 0.10 :
                               len == n ? 0.48 : 0.28;
                anneal(start + share * (end - start), false,
                       left, left + len - 1, heat);
                refine(end, false, left + len / 2);
            }
        }
    }

    const Plan& answer = best.cost ? best : cheapest;
    for (int i = 1; i <= n; ++i)
        printf("%d%c", answer.order[i], i == n ? '\n' : ' ');
}

} // namespace routing

/** 从标准输入求解单个实例，输出任务执行顺序。 */
int main() {
    routing::solve();
    return 0;
}