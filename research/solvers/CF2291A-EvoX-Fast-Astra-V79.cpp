#include <algorithm>
#include <bitset>
#include <chrono>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <limits>
#include <vector>

#ifndef SEARCH_MS
#define SEARCH_MS 2250
#endif

namespace routing {
using namespace std;
using i64 = long long;
using Clock = chrono::steady_clock;

constexpr int N = 505;
constexpr int LOG_N = 16384;
constexpr double DEADLINE = SEARCH_MS - 4.0;
constexpr double NEG = -1e80;
const auto startup = Clock::now();

/** 从启动时计算耗时，包含输入与预处理。 */
inline double elapsed() {
    return chrono::duration<double, milli>(Clock::now() - startup).count();
}

unsigned char buffer[65536];
int cursor, bytes;

/** 缓冲读取一个字符。 */
inline int readChar() {
    if (cursor == bytes) {
        bytes = int(fread(buffer, 1, sizeof(buffer), stdin));
        cursor = 0;
        if (!bytes) return -1;
    }
    return buffer[cursor++];
}

/** 将非负十进制输入精确转换为指定倍率的整数。 */
i64 number(int scale = 1) {
    int c = readChar();
    while (c >= 0 && c <= 32) c = readChar();
    i64 x = 0;
    while (c >= '0' && c <= '9') {
        x = 10 * x + c - '0';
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

uint64_t seed = 0x9e3779b97f4a7c15ULL;
double logTable[LOG_N];

/** 生成均匀的32位伪随机整数。 */
inline uint32_t word() {
    seed ^= seed >> 12;
    seed ^= seed << 25;
    seed ^= seed >> 27;
    return uint32_t((seed * 2685821657736338717ULL) >> 32);
}

/** 用乘法高位生成半开区间内的整数。 */
inline int rnd(int limit) {
    return int((uint64_t(word()) * unsigned(limit)) >> 32);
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

struct Delta {
    i64 cost;
    int gain, risk;
};

int n, quality, output[N], price[N], low[N], high[N];
i64 budget, fixedCost;
double inverseBudget, riskWeight, density[N];
Edge edge[N][N];
bitset<N> before[N], after[N];
vector<int> pred[N], succ[N], incoming[N], outgoing[N], mobile;
bool unrestricted = true, found = false;
State current, best, cheapest;
double bestScore = NEG;

int pos[N], sumO[N], sumP[N], slackL[N], slackR[N], temp[N];

/** 读取实例，分离与排列无关的费用。 */
void readInstance() {
    n = int(number());
    int initial = int(number());
    budget = number();
    inverseBudget = 1.0 / budget;
    i64 totalO = 0, totalP = 0;
    for (int i = 1; i <= n; ++i) {
        quality += int(number(1000));
        output[i] = int(number());
        price[i] = int(number());
        int q = int(number());
        fixedCost += i64(initial) * price[i] + i64(q) * output[i];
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
    unrestricted = m == 0;
    while (m--) {
        int u = int(number()), v = int(number());
        after[u].set(v);
    }
    for (int i = 1; i <= n; ++i) {
        low[i] = int(number());
        high[i] = int(number());
        if (low[i] != 1 || high[i] != n) unrestricted = false;
    }
    riskWeight = 2e-6 * (quality + 82000.0 * (n - 1));
    cheapest.cost = numeric_limits<i64>::max();
}

/** 按祖先最早可执行时间推导更紧的位置下界。 */
void tighten(bitset<N>* ancestors, int* bound) {
    vector<int> jobs;
    int degree[N]{};
    for (int i = 1; i <= n; ++i) {
        jobs.push_back(i);
        degree[i] = int(ancestors[i].count());
    }
    sort(jobs.begin(), jobs.end(), [&](int x, int y) {
        return degree[x] < degree[y];
    });
    for (int x : jobs) {
        int count[N]{};
        for (int y = 1; y <= n; ++y)
            if (ancestors[x][y]) ++count[bound[y]];
        int last = 0;
        for (int t = 1; t <= n; ++t)
            if (count[t]) last = max(last, t - 1) + count[t];
        bound[x] = max(bound[x], last + 1);
    }
}

/** 估计有向边对对数得分的边际贡献。 */
inline double affinity(int x, int y) {
    return edge[x][y].gain - riskWeight * edge[x][y].risk;
}

/** 建立传递闭包、约简依赖和按边价值排序的候选表。 */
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
        }
    }
    for (int i = 1; i <= n; ++i) {
        sort(outgoing[i].begin(), outgoing[i].end(), [&](int x, int y) {
            return affinity(i, x) > affinity(i, y);
        });
        sort(incoming[i].begin(), incoming[i].end(), [&](int x, int y) {
            return affinity(x, i) > affinity(y, i);
        });
    }
    for (int i = 0; i < LOG_N; ++i)
        logTable[i] = -log((i + 0.5) / LOG_N);
}

/** 独立保存最低费用排列和预算内真实得分最高的排列。 */
inline void remember() {
    if (current.cost < cheapest.cost) cheapest = current;
    if (current.cost > budget) return;
    double score = current.gain > 0
        ? log(double(current.gain)) - current.cost * inverseBudget
          - 2e-6 * current.risk
        : NEG;
    if (!found || score > bestScore) {
        found = true;
        bestScore = score;
        best = current;
    }
}

/** 精确重算排列的费用、收益及风险。 */
void evaluate() {
    current.cost = fixedCost;
    current.gain = quality;
    current.risk = 0;
    i64 length = 0;
    for (int i = 1; i <= n; ++i) {
        int x = current.order[i];
        current.cost += length * price[x];
        length += output[x];
        Edge e = edge[current.order[i - 1]][x];
        current.gain += e.gain;
        current.risk += e.risk;
    }
    remember();
}

/** 在最早饱和截止期内选择就绪任务，兼顾费用和相邻收益。 */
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
        current.order[reverse ? n + 1 - t : t] = chosen;
        used[chosen] = true;
        --count[deadline[chosen]];
        for (int y : reverse ? pred[chosen] : succ[chosen]) --degree[y];
        previous = chosen;
    }
    evaluate();
}

/** 增量维护逆排列、前缀和及窗口余量。 */
inline void refresh(int first, int last) {
    for (int i = first; i <= last; ++i) {
        int x = current.order[i];
        pos[x] = i;
        sumO[i] = sumO[i - 1] + output[x];
        sumP[i] = sumP[i - 1] + price[x];
        slackL[i] = i - low[x];
        slackR[i] = high[x] - i;
    }
}

/** 计算区块在指定方向上不会跨越依赖或窗口的距离。 */
inline int room(int a, int b, bool left) {
    int result = left ? a : n - b;
    if (unrestricted) return result;
    for (int i = a + 1; i <= b && result; ++i) {
        int x = current.order[i];
        if (left) {
            result = min(result, slackL[i]);
            for (int y : pred[x])
                if (pos[y] <= a) result = min(result, a - pos[y]);
        } else {
            result = min(result, slackR[i]);
            for (int y : succ[x])
                if (pos[y] > b) result = min(result, pos[y] - b - 1);
        }
    }
    return result;
}

/** 检查一段任务同时平移后的窗口合法性。 */
inline bool fits(int a, int b, int shift) {
    if (!shift) return true;
    const int* slack = shift > 0 ? slackR : slackL;
    int need = abs(shift);
    for (int i = a + 1; i <= b; ++i)
        if (slack[i] < need) return false;
    return true;
}

/** 对三个连续区块的首尾交换检查所有改变的依赖关系。 */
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

/** 从可移动任务出发，混合短块插入、等长交换和不等长交换。 */
inline bool randomMove(Move& m) {
    int x = pos[mobile[rnd(int(mobile.size()))]];
    bool left = word() & 1;
    int roll = rnd(100);
    int k = roll < 54 ? 1 : roll < 72 ? 2 :
            roll < 87 ? 3 + rnd(3) :
            roll < 96 ? 6 + rnd(10) : 1 + rnd(max(1, n / 4));
    int a = left ? x - k : x - 1, b = a + k;
    if (a < 0 || b > n) return false;
    int limit = room(a, b, left);
    if (!limit) return false;
    int step = 1 + rnd(limit);
    if (rnd(100) < 36) step = 1 + rnd(step);
    int h = step, type = rnd(100);
    if (type < 39 && k <= step) h = k;
    else if (type < 55) h = 1 + rnd(min(step, 6));
    if (left) m = {a - step, a - step + h, a, b, -1};
    else m = {a, b, b + step - h, b + step, 1};
    return true;
}

/** 偏向高排名候选边，同时保留较宽的探索范围。 */
inline int pick(const vector<int>& list) {
    if (list.empty()) return 0;
    int width = min(int(list.size()), 4 + rnd(43));
    return list[rnd(1 + rnd(width))];
}

/** 优先同时建立两条优质边，失败时围绕其中一条构造短块移动。 */
inline bool guidedMove(Move& m) {
    int y = 1 + rnd(n - 1);
    int u = pick(incoming[current.order[y + 1]]);
    int v = pick(outgoing[current.order[y]]);
    int x = u ? pos[u] : -1;
    int z = v ? pos[v] - 1 : -1;

    if (x >= 0 && z >= 0 && rnd(100) < 73) {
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
    int k = rnd(100) < 57 ? 1 : 2 + rnd(5);
    if (rnd(100) < 43) {
        k = min(k, r - l);
        int h = rnd(100) < 76 ? k : 1 + rnd(5);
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

/** 由区块输出量与单价总和精确计算费用差，仅重算切口边。 */
inline Delta difference(const Move& m) {
    int a = m.a, b = m.b, c = m.c, d = m.d;
    i64 ox = sumO[b] - sumO[a], px = sumP[b] - sumP[a];
    i64 oz = sumO[c] - sumO[b], pz = sumP[c] - sumP[b];
    i64 oy = sumO[d] - sumO[c], py = sumP[d] - sumP[c];

    Delta delta{px * (oz + oy) - ox * (pz + py) + oy * pz - oz * py,
                0, 0};
    const int* o = current.order;
    auto replace = [&](int from, int to) {
        Edge old = edge[o[from]][o[from + 1]];
        Edge add = edge[o[from]][o[to]];
        delta.gain += add.gain - old.gain;
        delta.risk += add.risk - old.risk;
    };
    replace(a, c + 1);
    replace(b, d + 1);
    if (b == c) replace(d, a + 1);
    else {
        replace(c, a + 1);
        replace(d, b + 1);
    }
    return delta;
}

/** 执行区块交换，并更新受影响区间的统计信息。 */
inline void apply(const Move& m, const Delta& delta) {
    int* o = current.order;
    int* next = copy(o + m.c + 1, o + m.d + 1, temp);
    next = copy(o + m.b + 1, o + m.c + 1, next);
    next = copy(o + m.a + 1, o + m.b + 1, next);
    copy(temp, next, o + m.a + 1);
    current.cost += delta.cost;
    current.gain += delta.gain;
    current.risk += delta.risk;
    refresh(m.a + 1, m.d);
    remember();
}

/** 用中点导数估计对数得分差，并施加动态超预算罚项。 */
inline double improvement(const Delta& d, bool cheap, double penalty) {
    if (cheap) return -double(d.cost);
    double cost = double(d.cost);
    if (current.cost > budget || current.cost + d.cost > budget) {
        i64 old = max<i64>(0, current.cost - budget);
        i64 now = max<i64>(0, current.cost + d.cost - budget);
        cost += penalty * double(now - old);
    }
    return d.gain - max(1.0, current.gain + 0.5 * d.gain) *
        (cost * inverseBudget + 2e-6 * d.risk);
}

/** 先爬山，再利用合法移动损失的分位数标定温度。 */
double calibrate(bool cheap, double end) {
    double sample[768];
    int count = 0;
    for (int it = 0; it < 18 * n + 5000; ++it) {
        if ((it & 511) == 0 && elapsed() >= end) break;
        Move m;
        if (!randomMove(m)) continue;
        Delta d = difference(m);
        double value = improvement(d, cheap, 0);
        if (it < 18 * n) {
            if (value > 0 && (cheap || current.cost + d.cost <= budget)
                && legal(m)) {
                apply(m, d);
                if (cheap && found) return 1;
            }
        } else if (abs(value) > 1e-9 && legal(m)) {
            sample[count++] = abs(value);
            if (count == 768) break;
        }
    }
    if (!count) return 1;
    int index = count * 42 / 100;
    nth_element(sample, sample + index, sample + count);
    return sample[index];
}

/** 多轮几何退火，按候选移动可行率及超预算比例自动调节。 */
void anneal(double end, int round, bool cheap) {
    current = cheap ? cheapest : best;
    refresh(1, n);
    double scale = calibrate(cheap, end);
    if ((cheap && found) || elapsed() >= end) return;

    int hits = 0;
    if (!cheap) {
        for (int i = 0; i < 640; ++i) {
            Move m;
            if (guidedMove(m) && legal(m)) ++hits;
        }
    }
    double guide = min(0.74, 1.12 * sqrt(hits / 640.0));
    double start = cheap ? 0.30 :
        round == 0 ? 0.145 : round % 3 == 1 ? 0.063 :
        round % 3 == 2 ? 0.034 : 0.047;
    double finish = cheap ? 0.00015 : 0.008;
    double cooling = log(finish / start);
    double begin = elapsed(), duration = end - begin;
    double penalty = 2.0;
    if (duration <= 0) return;

    for (;;) {
        double now = elapsed();
        if (now >= end) break;
        double t = (now - begin) / duration;
        double temperature = scale * start * exp(cooling * t);
        if (t > 0.94) {
            double tail = (1 - t) / 0.06;
            temperature *= tail * tail;
        }
        int threshold = int(10000 * guide * (0.42 + 0.58 * min(1.0, 1.7 * t)));
        int over = 0;
        constexpr int batch = 384;
        for (int it = 0; it < batch; ++it) {
            over += current.cost > budget;
            Move m;
            bool ok = threshold && rnd(10000) < threshold
                ? guidedMove(m) : randomMove(m);
            if (!ok) continue;
            Delta d = difference(m);
            double value = improvement(d, cheap, penalty);
            if (value < 0 && -value >
                temperature * logTable[word() & (LOG_N - 1)]) continue;
            if (!legal(m)) continue;
            apply(m, d);
            if (cheap && found) return;
        }
        if (!cheap) {
            double target = t < 0.84 ? 0.095 : 0.012;
            penalty *= exp(min(0.65, 1.8 * (double(over) / batch - target)));
            penalty = clamp(penalty, 1.0, 1e8);
        }
    }
}

struct Cell {
    double value[4];
    unsigned char parent[4];
};

Cell dp[26000];

/**
 * 将区间拆成若干保序队列，用混合进制状态枚举所有合法交织。
 * 各队列已取的前缀决定累计输出长度，因此费用转移可以精确计算。
 * 用当前得分的一阶近似选择路径，完整排列再按真实目标评价。
 */
template<int K>
void mergeSearch(bool cheap) {
    current = cheap ? cheapest : best;
    int* o = current.order;
    for (int i = 1; i <= n; ++i) pos[o[i]] = i;

    int left, right, color[N]{};
    if (K == 3 && rnd(100) < 40) {
        // 抽取两个短段，允许它们跨越较长的主序列重新插入。
        int x = mobile[rnd(int(mobile.size()))];
        int a = pos[x], y = pick(outgoing[x]);
        int b = y && rnd(100) < 68 ? pos[y] : 1 + rnd(n);
        left = max(1, min(a, b) - 8 - rnd(65));
        right = min(n, max(a, b) + 8 + rnd(65));
        for (int h = 1; h <= 2; ++h) {
            int len = 1 + rnd(6);
            int start = (h == 1 ? a : b) - rnd(len);
            for (int i = max(left, start); i <= min(right, start + len - 1); ++i)
                color[i] = h;
        }
    } else {
        // 随机连续分组，保留部分优质相邻边并共同调整其余切口。
        int width = min(n, K == 3 ? 18 + rnd(37) : 13 + rnd(19));
        left = 1 + rnd(n - width + 1);
        right = left + width - 1;
        int run = 1 << rnd(4), h = rnd(K);
        for (int i = left; i <= right; ++i) {
            if (rnd(run) == 0) h = (h + 1 + rnd(K - 1)) % K;
            color[i] = h;
        }
    }

    int jobs[K][N], length[K]{}, total[K]{}, rank[N]{};
    int need[N][K]{}, stride[K], count[K]{};
    for (int h = 0; h < K; ++h) jobs[h][0] = o[left - 1];
    for (int i = left; i <= right; ++i) {
        int x = o[i], h = color[i];
        rank[x] = ++length[h];
        jobs[h][length[h]] = x;
        total[h] += output[x];
        for (int y : pred[x]) {
            if (pos[y] < left) continue;
            int j = color[pos[y]];
            need[x][j] = max(need[x][j], rank[y]);
        }
    }

    int states = 1;
    for (int h = 0; h < K; ++h) {
        stride[h] = states;
        states *= length[h] + 1;
        dp[0].value[h] = 0;
    }
    if (states > 26000) return;

    double weight = max(1, current.gain);
    double costWeight = cheap ? 1.0 : weight * inverseBudget;
    if (!cheap && current.cost > 0.975 * budget && rnd(100) < 55)
        costWeight *= 1.0 + 0.0001 * rnd(35000);
    double risk = 2e-6 * weight;
    auto value = [&](int x, int y) {
        return cheap ? 0.0 : edge[x][y].gain - risk * edge[x][y].risk;
    };

    int location = left - 1, produced = 0;
    for (int s = 1; s < states; ++s) {
        // 混合进制加一，同时维护位置与累计输出量。
        for (int h = 0; h < K; ++h) {
            if (count[h] < length[h]) {
                produced += output[jobs[h][++count[h]]];
                ++location;
                break;
            }
            count[h] = 0;
            location -= length[h];
            produced -= total[h];
        }
        for (int h = 0; h < K; ++h) {
            dp[s].value[h] = NEG;
            if (!count[h]) continue;
            int x = jobs[h][count[h]];
            if (location < low[x] || location > high[x]) continue;
            bool valid = true;
            for (int j = 0; j < K; ++j)
                if (count[j] < need[x][j]) valid = false;
            if (!valid) continue;

            const Cell& previous = dp[s - stride[h]];
            double top = NEG;
            int choice = 0;
            for (int j = 0; j < K; ++j) {
                if (previous.value[j] <= NEG / 2) continue;
                int y = jobs[j][count[j] - (j == h)];
                double candidate = previous.value[j] + value(y, x);
                if (candidate > top) {
                    top = candidate;
                    choice = j;
                }
            }
            if (top <= NEG / 2) continue;
            dp[s].value[h] = top -
                costWeight * double(produced - output[x]) * price[x];
            dp[s].parent[h] = static_cast<unsigned char>(choice);
        }
    }

    int s = states - 1, last = -1;
    double top = NEG;
    for (int h = 0; h < K; ++h) {
        if (!count[h] || dp[s].value[h] <= NEG / 2) continue;
        double candidate = dp[s].value[h] +
            value(jobs[h][count[h]], o[right + 1]);
        if (candidate > top) {
            top = candidate;
            last = h;
        }
    }
    if (last < 0) return;
    for (int i = right; i >= left; --i) {
        o[i] = jobs[last][count[last]--];
        int previous = dp[s].parent[last];
        s -= stride[last];
        last = previous;
    }
    evaluate();
}

/** 交替执行三队列远距离重排和四队列局部精修。 */
void refine(double end, bool cheap) {
    while (elapsed() + 1.5 < end) {
        if (rnd(100) < 64) mergeSearch<3>(cheap);
        else mergeSearch<4>(cheap);
        if (cheap && found) return;
    }
}

/** 多起点构造，先寻求预算可行解，再交替退火与大邻域精修。 */
void solve() {
    readInstance();
    preprocess();

    for (double weight : {-1.0, 0.0, 50000.0, 160000.0, 350000.0}) {
        construct(false, weight, 0);
        construct(true, weight, 0);
    }
    for (int i = 0; i < 6 && elapsed() < DEADLINE; ++i)
        construct(i & 1, i < 2 ? 20000.0 : 110000.0, 26000.0);

    if (mobile.size() >= 2) {
        int attempts = 0;
        while (!found && elapsed() < DEADLINE) {
            if (attempts++) construct(attempts & 1, -1.0, 0.07);
            if (found) break;
            double begin = elapsed();
            double end = min(DEADLINE, begin + SEARCH_MS * 0.145);
            anneal(begin + 0.82 * (end - begin), attempts, true);
            if (!found) refine(end, true);
        }

        if (found) {
            int rounds = clamp(1400 / n, 3, 11);
            double begin = elapsed();
            double unit = (DEADLINE - begin) / (rounds + 1);
            for (int r = 0; r < rounds && elapsed() < DEADLINE; ++r) {
                double start = elapsed();
                double end = r + 1 == rounds ?
                    DEADLINE : begin + (r + 2) * unit;
                double share = r == 0 ? 0.86 : r + 1 == rounds ? 0.74 : 0.81;
                anneal(start + share * (end - start), r, false);
                refine(end, false);
            }
        }
    }

    const State& answer = found ? best : cheapest;
    for (int i = 1; i <= n; ++i)
        printf("%d%c", answer.order[i], i == n ? '\n' : ' ');
}

} // namespace routing

/** 从标准输入读取单个实例并输出任务排列。 */
int main() {
    routing::solve();
    return 0;
}