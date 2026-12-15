// CF2291A  多智能体协作路由
//
// 优化思路：
// 1. 传播先后约束及饱和时间窗，双向构造低费用和高收益初解。
// 2. 使用精确整数费用差，对官方分数取对数进行模拟退火。
// 3. 同时维护入边、出边候选表，优先修复较差的接缝。
// 4. 引入五切口、七切口定向重连，允许一次改变多个相隔较远的块。
// 5. 根据实际接受率校准再升温尺度，减少无效的高温和低温搜索。
// 6. 用区间动态规划组合独立改善，用子集动态规划重排自适应长度的块。
// 7. 单独保存最低费用解和最高分合法解，所有最终评价均使用原始目标。
//
// 本程序为独立改写的启发式方案，实际官方分数需由评测确认。

#include <bits/stdc++.h>
using namespace std;

#ifndef SEARCH_MS
#define SEARCH_MS 4500
#endif

using i64 = long long;
using u64 = unsigned long long;
using Clock = chrono::steady_clock;

constexpr int N = 505;
constexpr int MAXK = 18;
constexpr int MASKS = 1 << MAXK;
constexpr double NEG = -1e90;
constexpr double INF = 1e90;

Clock::time_point startTime;
double deadline;

/** 从程序启动时刻计算已消耗的毫秒数。 */
inline double elapsed() {
    return chrono::duration<double, milli>(
        Clock::now() - startTime
    ).count();
}

struct Random {
    u64 state = 0x726f7574696e6731ULL;

    /** 生成高位混合的伪随机整数。 */
    inline unsigned next() {
        u64 x = state;
        x ^= x << 13;
        x ^= x >> 7;
        x ^= x << 17;
        state = x;
        return unsigned(x >> 16);
    }

    /** 使用乘法取高位生成区间随机整数。 */
    inline int operator()(int bound) {
        return int((u64(next()) * unsigned(bound)) >> 32);
    }

    /** 生成开区间内的均匀随机实数。 */
    inline double real() {
        return (next() + 0.5) / 4294967296.0;
    }
} rng;

double logTable[65536];

int n, initialLength;
i64 budget;
int outLen[N], price[N], lowPos[N], highPos[N];
int quality;
i64 fixedCost, totalOut, totalPrice;

struct Edge {
    int g, e;

    /** 累加收益和风险的整数千分值。 */
    inline Edge operator+(Edge b) const {
        return {g + b.g, e + b.e};
    }

    /** 计算两组相邻边的差值。 */
    inline Edge operator-(Edge b) const {
        return {g - b.g, e - b.e};
    }
};

struct Value {
    i64 c;
    int g, e;
};

using Delta = Value;

struct Solution {
    int a[N];
    Value v;
    double score = NEG;
    bool exists = false;
};

Edge edgeVal[N][N];
double edgeMerit[N][N];
double rowBest[N], colBest[N];

vector<int> rawNext[N], pred[N], succ[N];
bitset<N> reach[N];
int topo[N], topoRank[N];

int outgoing[N][N], incoming[N][N];
int outCount[N], inCount[N];
int active[N], activeCount;
double windowDensity;
bool constrained;

Solution best, cheapest;
int path[N], pos[N];
int prefO[N], prefP[N];
int slackL[N], slackR[N];
int work[N], trial[N], extraBuf[N];
Value cur;

double scale, costWeight, riskWeight, pureWeight;
double edgeSigma, temperature, excessWeight;
double linearGain, linearRisk, linearCost;
double learnedHot;
bool pureMode;
int meaningfulMoves;

/** 精确读取至多三位小数的非负数。 */
int readMilli() {
    string s;
    cin >> s;
    int value = 0, decimals = -1;
    for (char c : s) {
        if (c == '.') {
            decimals = 0;
        } else {
            value = value * 10 + c - '0';
            if (decimals >= 0) ++decimals;
        }
    }
    if (decimals < 0) decimals = 0;
    while (decimals++ < 3) value *= 10;
    return value;
}

/** 分离固定费用并读取有向收益、风险及约束。 */
void readInput() {
    cin >> n >> initialLength >> budget;
    for (int u = 1; u <= n; ++u) {
        quality += readMilli();
        int q;
        cin >> outLen[u] >> price[u] >> q;
        fixedCost += i64(initialLength) * price[u]
                   + i64(outLen[u]) * q;
        totalOut += outLen[u];
        totalPrice += price[u];
    }

    for (int i = 1; i <= n; ++i)
        for (int j = 1; j <= n; ++j)
            edgeVal[i][j].g = readMilli();

    for (int i = 1; i <= n; ++i)
        for (int j = 1; j <= n; ++j)
            edgeVal[i][j].e = readMilli();

    int m;
    cin >> m;
    while (m--) {
        int u, v;
        cin >> u >> v;
        rawNext[u].push_back(v);
    }

    for (int i = 1; i <= n; ++i)
        cin >> lowPos[i] >> highPos[i];
}

/** 按逆拓扑顺序同时建立传递闭包和传递约简。 */
void buildGraph() {
    int degree[N] = {};
    for (int u = 1; u <= n; ++u)
        for (int v : rawNext[u])
            ++degree[v];

    int head = 0, tail = 0;
    for (int u = 1; u <= n; ++u)
        if (!degree[u]) topo[tail++] = u;

    while (head < tail) {
        int u = topo[head++];
        for (int v : rawNext[u])
            if (!--degree[v]) topo[tail++] = v;
    }

    for (int i = 0; i < n; ++i)
        topoRank[topo[i]] = i;

    for (int i = n - 1; i >= 0; --i) {
        int u = topo[i];
        sort(rawNext[u].begin(), rawNext[u].end(),
             [](int a, int b) {
                 return topoRank[a] < topoRank[b];
             });

        for (int v : rawNext[u]) {
            if (reach[u][v]) continue;
            succ[u].push_back(v);
            pred[v].push_back(u);
            reach[u].set(v);
            reach[u] |= reach[v];
        }
    }
}

/** 结合全部祖先的释放位置和饱和区间收紧单向位置界。 */
bool tightenDirection(bool rev) {
    int lo[N], hi[N], nextLo[N], ids[N];

    for (int u = 1; u <= n; ++u) {
        lo[u] = rev ? n + 1 - highPos[u] : lowPos[u];
        hi[u] = rev ? n + 1 - lowPos[u] : highPos[u];
        nextLo[u] = lo[u];
        ids[u] = u;
    }

    sort(ids + 1, ids + n + 1, [&](int a, int b) {
        return lo[a] < lo[b];
    });

    for (int v = 1; v <= n; ++v) {
        int finish = 0;
        for (int j = 1; j <= n; ++j) {
            int u = ids[j];
            bool before = rev ? reach[v][u] : reach[u][v];
            if (before)
                finish = max(finish + 1, lo[u]);
        }
        nextLo[v] = max(nextLo[v], finish + 1);
    }

    int hist[N] = {};
    for (int a = n; a >= 1; --a) {
        for (int u = 1; u <= n; ++u)
            if (lo[u] == a) ++hist[hi[u]];

        int nearest[N];
        nearest[n + 1] = n + 1;
        int sum = 0;

        for (int b = a; b <= n; ++b) {
            sum += hist[b];
            nearest[b] = sum == b - a + 1 ? b : n + 1;
        }

        for (int b = n - 1; b >= a; --b)
            nearest[b] = min(nearest[b], nearest[b + 1]);

        for (int u = 1; u <= n; ++u) {
            if (lo[u] < a) continue;
            int b = nearest[lo[u]];
            if (b < hi[u])
                nextLo[u] = max(nextLo[u], b + 1);
        }
    }

    bool changed = false;
    for (int u = 1; u <= n; ++u) {
        changed |= nextLo[u] > lo[u];
        if (rev) highPos[u] = n + 1 - nextLo[u];
        else lowPos[u] = nextLo[u];
    }
    return changed;
}

/** 双向传播安全位置界并统计仍可移动的任务比例。 */
void tightenWindows() {
    for (int round = 0; round < 10; ++round) {
        bool changed = tightenDirection(false);
        changed |= tightenDirection(true);
        if (!changed) break;
    }

    for (int i = 0; i < n; ++i) {
        int u = topo[i];
        for (int v : succ[u])
            lowPos[v] = max(lowPos[v], lowPos[u] + 1);
    }

    for (int i = n - 1; i >= 0; --i) {
        int u = topo[i];
        for (int v : succ[u])
            highPos[u] = min(highPos[u], highPos[v] - 1);
    }

    int span = 0, precedence = 0;
    for (int u = 1; u <= n; ++u) {
        span += highPos[u] - lowPos[u];
        precedence += int(succ[u].size());
        if (lowPos[u] < highPos[u])
            active[activeCount++] = u;
    }

    windowDensity = double(span) / max(1, n * (n - 1));
    constrained = windowDensity < 0.76 || precedence > 2 * n;
}

/** 排除不可能相邻的有向任务对。 */
inline bool possibleEdge(int u, int v) {
    if (u == v || reach[v][u]) return false;
    if (lowPos[u] + 1 > highPos[v]) return false;
    if (highPos[u] + 1 < lowPos[v]) return false;

    if (reach[u][v]) {
        for (int x : succ[u])
            if (x == v) return true;
        return false;
    }
    return true;
}

/** 建立双向候选表，并利用行列竞争强度修正边的排序。 */
void prepareObjective() {
    double estimate = max(1.0, quality + 84000.0 * (n - 1));
    scale = 1.0 / hypot(100000.0 / estimate, 0.002);
    costWeight = scale / double(budget);
    riskWeight = scale * 0.000002;
    pureWeight = double(n) * n /
                 max(1.0, double(totalOut) * totalPrice);

    double sum = 0, square = 0;
    int count = 0;

    for (int u = 1; u <= n; ++u)
        rowBest[u] = colBest[u] = NEG;

    for (int u = 1; u <= n; ++u) {
        for (int v = 1; v <= n; ++v) {
            if (!possibleEdge(u, v)) {
                edgeMerit[u][v] = NEG;
                continue;
            }

            Edge e = edgeVal[u][v];
            double s = scale * e.g / estimate - riskWeight * e.e;
            edgeMerit[u][v] = s;
            rowBest[u] = max(rowBest[u], s);
            colBest[v] = max(colBest[v], s);
            sum += s;
            square += s * s;
            ++count;

            outgoing[u][outCount[u]++] = v;
            incoming[v][inCount[v]++] = u;
        }
    }

    for (int u = 1; u <= n; ++u) {
        if (rowBest[u] < NEG / 2) rowBest[u] = 0;
        if (colBest[u] < NEG / 2) colBest[u] = 0;
    }

    for (int u = 1; u <= n; ++u) {
        sort(outgoing[u], outgoing[u] + outCount[u],
             [&](int a, int b) {
                 return edgeMerit[u][a] - 0.38 * colBest[a]
                      > edgeMerit[u][b] - 0.38 * colBest[b];
             });

        sort(incoming[u], incoming[u] + inCount[u],
             [&](int a, int b) {
                 return edgeMerit[a][u] - 0.38 * rowBest[a]
                      > edgeMerit[b][u] - 0.38 * rowBest[b];
             });
    }

    double variance = 0;
    if (count) {
        sum /= count;
        variance = max(0.0, square / count - sum * sum);
    }

    double costScale = double(totalOut) * totalPrice *
                       costWeight / max(1, n);

    edgeSigma = max({sqrt(variance), 0.024 * costScale, 1e-10});
    learnedHot = 0.26 * edgeSigma;

    for (int i = 0; i < 65536; ++i)
        logTable[i] = -log((i + 0.5) / 65536.0);
}

/** 直接计算完整排列的原始整数费用、收益和风险。 */
Value evaluate(const int *a) {
    Value result{fixedCost, quality, 0};
    i64 length = 0;

    for (int i = 1; i <= n; ++i) {
        int u = a[i];
        result.c += length * price[u];
        length += outLen[u];
        Edge e = edgeVal[a[i - 1]][u];
        result.g += e.g;
        result.e += e.e;
    }

    return result;
}

/** 完整检查排列、位置约束及约简后的先后约束。 */
bool validOrder(const int *a) {
    int where[N] = {};
    for (int i = 1; i <= n; ++i) {
        int u = a[i];
        if (u < 1 || u > n || where[u]) return false;
        if (i < lowPos[u] || i > highPos[u]) return false;
        where[u] = i;
    }

    for (int u = 1; u <= n; ++u)
        for (int v : succ[u])
            if (where[u] >= where[v]) return false;

    return true;
}

/** 计算省略实例常数的官方对数目标。 */
inline double objective(Value v) {
    return scale * log(max(1e-15, double(v.g)))
         - costWeight * v.c - riskWeight * v.e;
}

/** 将当前排列独立归档到最低费用解和最高分合法解。 */
inline void remember(const int *a, Value v) {
    if (!cheapest.exists || v.c < cheapest.v.c) {
        cheapest.exists = true;
        cheapest.v = v;
        memcpy(cheapest.a, a, sizeof(int) * (n + 2));
    }

    if (v.c > budget) return;

    if (best.exists && best.v.g > 0) {
        double upper = scale * double(v.g - best.v.g) / best.v.g
                     - costWeight * (v.c - best.v.c)
                     - riskWeight * (v.e - best.v.e);
        if (upper <= 0) return;
    }

    double score = objective(v);
    if (!best.exists || score > best.score) {
        best.exists = true;
        best.v = v;
        best.score = score;
        memcpy(best.a, a, sizeof(int) * (n + 2));
    }
}

/** 增量更新修改区间的逆排列、费用前缀和及时间窗余量。 */
inline void refresh(int l, int r) {
    int so = prefO[l - 1], sp = prefP[l - 1];

    for (int i = l; i < r; ++i) {
        int u = path[i];
        pos[u] = i;
        so += outLen[u];
        sp += price[u];
        prefO[i] = so;
        prefP[i] = sp;
        slackL[i] = i - lowPos[u];
        slackR[i] = highPos[u] - i;
    }
}

/** 恢复存档解及所有依赖当前顺序的数据。 */
void loadSolution(const Solution &s) {
    memcpy(path, s.a, sizeof(int) * (n + 2));
    cur = s.v;
    refresh(1, n + 1);
}

/** 从两个方向构造拓扑序，优先保护即将饱和的截止区间。 */
void construct(int mode, bool rev) {
    int degree[N], hist[N] = {}, lo[N], hi[N];
    bool used[N] = {};
    double priority[N];

    for (int u = 1; u <= n; ++u) {
        degree[u] = rev ? int(succ[u].size()) : int(pred[u].size());
        lo[u] = rev ? n + 1 - highPos[u] : lowPos[u];
        hi[u] = rev ? n + 1 - lowPos[u] : highPos[u];
        ++hist[hi[u]];

        priority[u] = log((outLen[u] + 1.0) / price[u]);
        if (rev) priority[u] = -priority[u];
        if (mode >= 4)
            priority[u] += (rng.real() - 0.5) *
                           (0.25 + 0.65 * (mode % 5));
    }

    if (mode % 4 == 1) {
        for (int k = n - 1; k >= 0; --k) {
            int u = topo[rev ? n - 1 - k : k];
            const auto &next = rev ? pred[u] : succ[u];
            for (int v : next)
                priority[u] = min(priority[u], priority[v] + 0.42);
        }
    }

    int last = 0;
    trial[0] = trial[n + 1] = 0;

    for (int i = 1; i <= n; ++i) {
        int sum = 0, limit = n;
        for (int j = i; j <= n; ++j) {
            sum += hist[j];
            if (sum == j - i + 1) {
                limit = j;
                break;
            }
        }

        int selected = 0;
        double bestKey = INF;

        for (int u = 1; u <= n; ++u) {
            if (used[u] || degree[u] || lo[u] > i ||
                hi[u] > limit) continue;

            double key = priority[u];
            if (mode == 2)
                key = hi[u] + 0.001 * priority[u];
            else if (mode == 3)
                key += 2.2 * hi[u] / n;
            else if (mode >= 5 && last) {
                double s = rev ? edgeMerit[u][last]
                               : edgeMerit[last][u];

                if (s > NEG / 2) {
                    double potential = rev ? rowBest[u] : colBest[u];
                    double bonus = (s - 0.38 * potential) /
                                   max(edgeSigma, 1e-8);
                    key -= bonus * (0.16 + 0.28 * (mode % 7));
                }
                key += 0.35 * hi[u] / n;
            }

            if (key < bestKey) {
                bestKey = key;
                selected = u;
            }
        }

        if (!selected) return;

        trial[rev ? n + 1 - i : i] = selected;
        last = selected;
        used[selected] = true;
        --hist[hi[selected]];

        const auto &next = rev ? pred[selected] : succ[selected];
        for (int v : next) --degree[v];
    }

    remember(trial, evaluate(trial));
}

/** 利用两个前缀向量的叉积计算三块逆序交换的费用差。 */
inline Delta exchangeDelta(int l, int u, int v, int r) {
    i64 xO = prefO[v - 1] - prefO[l - 1];
    i64 xP = prefP[v - 1] - prefP[l - 1];
    i64 yO = prefO[r - 1] - prefO[u - 1];
    i64 yP = prefP[r - 1] - prefP[u - 1];

    i64 dc = yO * xP - xO * yP;
    Edge d;

    if (u == v) {
        d = edgeVal[path[l - 1]][path[u]]
          + edgeVal[path[r - 1]][path[l]]
          + edgeVal[path[u - 1]][path[r]]
          - edgeVal[path[l - 1]][path[l]]
          - edgeVal[path[u - 1]][path[u]]
          - edgeVal[path[r - 1]][path[r]];
    } else {
        d = edgeVal[path[l - 1]][path[v]]
          + edgeVal[path[r - 1]][path[u]]
          + edgeVal[path[v - 1]][path[l]]
          + edgeVal[path[u - 1]][path[r]]
          - edgeVal[path[l - 1]][path[l]]
          - edgeVal[path[u - 1]][path[u]]
          - edgeVal[path[v - 1]][path[v]]
          - edgeVal[path[r - 1]][path[r]];
    }

    return {dc, d.g, d.e};
}

/** 检查左块向右跨越的全部后继和位置上界。 */
inline bool canRight(int l, int u, int r) {
    int shift = r - u;

    for (int i = l; i < u; ++i) {
        if (slackR[i] < shift) return false;
        for (int v : succ[path[i]]) {
            int p = pos[v];
            if (p >= u && p < r) return false;
        }
    }
    return true;
}

/** 检查右块向左跨越的全部前驱和位置下界。 */
inline bool canLeft(int l, int v, int r) {
    int shift = v - l;

    for (int i = v; i < r; ++i) {
        if (slackL[i] < shift) return false;
        for (int u : pred[path[i]]) {
            int p = pos[u];
            if (p >= l && p < v) return false;
        }
    }
    return true;
}

/** 按块长选择检查方向，降低相邻块交换的合法性检查成本。 */
inline bool canExchange(int l, int u, int v, int r) {
    if (u == v) {
        if (u - l <= r - u) {
            if (!canRight(l, u, r)) return false;
            int shift = u - l;
            for (int i = u; i < r; ++i)
                if (slackL[i] < shift) return false;
        } else {
            if (!canLeft(l, u, r)) return false;
            int shift = r - u;
            for (int i = l; i < u; ++i)
                if (slackR[i] < shift) return false;
        }
        return true;
    }

    if (!canRight(l, u, r) || !canLeft(l, v, r))
        return false;

    int shift = (r - v) - (u - l);

    if (shift > 0) {
        for (int i = u; i < v; ++i)
            if (slackR[i] < shift) return false;
    } else if (shift < 0) {
        for (int i = u; i < v; ++i)
            if (slackL[i] < -shift) return false;
    }

    return true;
}

/** 把三个连续区间按右、中、左的顺序写入目标缓冲区。 */
inline void writeExchange(int *dst, int l, int u, int v, int r) {
    int c = r - v, b = v - u;

    memcpy(dst + l, path + v, sizeof(int) * c);
    if (b) memcpy(dst + l + c, path + u, sizeof(int) * b);
    memcpy(dst + l + c + b, path + l, sizeof(int) * (u - l));
}

/** 使用对数切线上界和小量展开快速执行退火判定。 */
inline bool acceptDelta(Delta d) {
    if (pureMode) {
        if (d.c <= 0) return true;
        return temperature * logTable[rng.next() & 65535u]
             >= pureWeight * d.c;
    }

    double loss = costWeight * d.c + riskWeight * d.e;

    if (cur.c > budget || cur.c + d.c > budget) {
        i64 oldOver = max<i64>(0, cur.c - budget);
        i64 newOver = max<i64>(0, cur.c + d.c - budget);
        loss += excessWeight * (newOver - oldOver);
    }

    if (d.g && cur.g > 0 && cur.g + d.g > 0) {
        double x = double(d.g) / cur.g;
        double margin = temperature * logTable[rng.next() & 65535u];

        if (margin + scale * x < loss) return false;

        if (abs(x) < 0.013) {
            double correction = x * x *
                (-0.5 + x * (1.0 / 3.0 + x * (-0.25 + 0.2 * x)));
            return margin + scale * (x + correction) >= loss;
        }

        return margin + scale * log1p(x) >= loss;
    }

    if (d.g) {
        loss -= scale * log(
            max(1e-15, double(cur.g + d.g)) /
            max(1e-15, double(cur.g))
        );
    }

    return loss <= 0 ||
           temperature * logTable[rng.next() & 65535u] >= loss;
}

/** 提交局部修改，同时统计有实际目标变化的接受次数。 */
inline void commit(int l, int r, Delta d) {
    memcpy(path + l, work + l, sizeof(int) * (r - l));
    refresh(l, r);
    cur.c += d.c;
    cur.g += d.g;
    cur.e += d.e;

    if (d.c || d.g || d.e) ++meaningfulMoves;
    remember(path, cur);
}

/** 依次进行端点检查、目标判定和完整合法性检查。 */
inline bool attemptExchange(int l, int u, int v, int r) {
    if (l < 1 || r > n + 1 || l >= u || u > v || v >= r)
        return false;

    if (slackR[l] < r - u || slackL[r - 1] < v - l)
        return false;

    Delta d = exchangeDelta(l, u, v, r);
    if (!acceptDelta(d)) return false;
    if (!canExchange(l, u, v, r)) return false;

    writeExchange(work, l, u, v, r);
    commit(l, r, d);
    return true;
}

/** 使用偏向短块的混合分布抽取区间长度。 */
inline int randomBlock(int maximum) {
    if (maximum <= 1) return 1;
    unsigned t = rng.next() & 255u;

    if (t < 126) return 1;
    if (t < 172) return 2;

    int cap = t < 213 ? 4 : t < 242 ? 10 : 38;
    return 1 + rng(min(cap, maximum));
}

/** 按移动方向计算可达距离，生成插入、交换和等长块迁移。 */
template<int D>
inline bool ordinaryMove() {
    int id = active[rng(activeCount)];
    int x = pos[id];
    int cap = D == 1 ? slackR[x] : slackL[x];

    if (cap <= 0) return false;

    if constexpr (D == 1) {
        for (int v : succ[id])
            cap = min(cap, pos[v] - x - 1);
    } else {
        for (int v : pred[id])
            cap = min(cap, x - pos[v] - 1);
    }

    if (cap <= 0) return false;

    int room = D == 1 ? x : n + 1 - x;
    int len = randomBlock(room);
    int other = 0;

    unsigned type = rng.next() & 255u;
    if (type < 49) {
        len = other = 1;
    } else if (type < 108) {
        other = (rng.next() & 3) ? len : randomBlock(cap);
    }

    if (len > 1) {
        for (int j = 1; j < len; ++j) {
            int p = x - D * j;
            cap = min(cap, D == 1 ? slackR[p] : slackL[p]);
            if (cap <= 0) return false;
        }
    }

    unsigned range = rng.next() & 255u;
    if (range < 36) cap = min(cap, 5);
    else if (range < 84) cap = min(cap, 21);
    else if (range < 113) cap = min(cap, 75);

    if (other >= cap) other = 0;
    int distance = other + 1 + rng(cap - other);

    if (!other && constrained) {
        for (int j = 1; j <= distance; ++j) {
            int p = x + D * j;
            int available = D == 1 ? slackL[p] : slackR[p];
            if (available < len) {
                if (j == 1) return false;
                distance = 1 + rng(j - 1);
                break;
            }
        }
    }

    if constexpr (D == 1) {
        int l = x - len + 1;
        int r = x + distance + 1;
        int u = x + 1;
        int v = other ? r - other : u;
        return attemptExchange(l, u, v, r);
    } else {
        int l = x - distance;
        int r = x + len;
        int v = x;
        int u = other ? l + other : v;
        return attemptExchange(l, u, v, r);
    }
}

/** 估计删除当前接缝后可获得的潜在收益。 */
inline double seamWeakness(int cut) {
    int a = path[cut], b = path[cut + 1];
    return 0.5 * (rowBest[a] + colBest[b]) - edgeMerit[a][b];
}

/** 通过小规模锦标赛抽取有改善空间的内部接缝。 */
inline int weakCut(int rounds) {
    int cut = 1 + rng(n - 1);
    double weakness = seamWeakness(cut);

    while (--rounds > 0) {
        int other = 1 + rng(n - 1);
        double candidate = seamWeakness(other);
        if (candidate > weakness) {
            weakness = candidate;
            cut = other;
        }
    }

    return cut;
}

/** 混合不同候选深度，兼顾最高质量边和候选多样性。 */
inline int candidateRank(int count) {
    unsigned t = rng.next() & 255u;
    int k = t < 77 ? 4 : t < 153 ? 12 : t < 224 ? 34 : 95;
    return rng(min(count, k));
}

/** 选取一条高质量入边或出边，并返回需要连接的两个切口。 */
inline bool chooseLink(int &x, int &y) {
    int cut = (rng.next() & 3) ? weakCut(2 + rng(3))
                               : 1 + rng(n - 1);

    if (rng.next() & 1) {
        int u = path[cut];
        if (!outCount[u]) return false;
        int v = outgoing[u][candidateRank(outCount[u])];
        x = cut;
        y = pos[v] - 1;
    } else {
        int v = path[cut + 1];
        if (!inCount[v]) return false;
        int u = incoming[v][candidateRank(inCount[v])];
        x = pos[u];
        y = cut;
    }

    return x != y;
}

/** 选取第三切口，使指定的候选边出现在相邻块旋转中。 */
inline bool guidedMove() {
    int x, y;
    if (!chooseLink(x, y)) return false;

    if (x < y) {
        if (rng.next() & 1) {
            if (y >= n) return false;
            int length = randomBlock(n - y);
            return attemptExchange(x + 1, y + 1, y + 1,
                                   y + length + 1);
        } else {
            if (!x) return false;
            int length = randomBlock(x);
            return attemptExchange(x - length + 1, x + 1, x + 1,
                                   y + 1);
        }
    }

    if (x - y < 2) return false;

    int gap = x - y - 1;
    int z;

    if ((rng.next() & 3) == 0)
        z = y + 1 + rng(gap);
    else if (rng.next() & 1)
        z = y + randomBlock(gap);
    else
        z = x - randomBlock(gap);

    return attemptExchange(y + 1, z + 1, z + 1, x + 1);
}

/** 固定一对候选切口，连续测试不同长度的三切口和四切口重连。 */
inline bool linkedFan() {
    int x, y;
    if (!chooseLink(x, y)) return false;
    if (x > y) swap(x, y);

    int gap = y - x;
    if (gap <= 0) return false;

    unsigned type = rng.next() & 3u;

    if (type == 0 && y < n) {
        int cap = min(n - y, 3 + rng(8));
        for (int k = 1; k <= cap; ++k)
            if (attemptExchange(x + 1, y + 1, y + 1, y + k + 1))
                return true;
    } else if (type == 1 && x > 0) {
        int cap = min(x, 3 + rng(8));
        for (int k = 1; k <= cap; ++k)
            if (attemptExchange(x - k + 1, x + 1, x + 1, y + 1))
                return true;
    } else if (gap >= 2) {
        if (rng.next() & 1) {
            if (y >= n) return false;

            int a = randomBlock(gap - 1);
            int cap = min(n - y, 2 + rng(7));

            for (int b = 1; b <= cap; ++b) {
                if (attemptExchange(x + 1, x + a + 1,
                                    y + 1, y + b + 1))
                    return true;
            }
        } else {
            if (!x) return false;

            int b = randomBlock(gap - 1);
            int cap = min(x, 2 + rng(7));

            for (int a = 1; a <= cap; ++a) {
                if (attemptExchange(x - a + 1, x + 1,
                                    y - b + 1, y + 1))
                    return true;
            }
        }
    }

    return false;
}

unsigned marked[N], markId;

/** 顺序扫描新排列，检查新位置及所有发生变化的先后关系。 */
inline bool checkWork(int l, int r) {
    ++markId;

    for (int i = l; i < r; ++i) {
        int u = work[i];
        if (i < lowPos[u] || i > highPos[u]) return false;

        for (int p : pred[u])
            if (pos[p] >= l && marked[p] != markId)
                return false;

        marked[u] = markId;
    }
    return true;
}

/** 对任意局部重排逐项核算费用、收益和风险增量。 */
inline bool arbitraryMove(int l, int r) {
    if (r - l <= 1) return false;
    if (!checkWork(l, r)) return false;

    int newO = 0, oldO = 0;
    i64 dc = 0;
    Edge d{0, 0};
    int previous = path[l - 1];

    for (int i = l; i < r; ++i) {
        int u = work[i], v = path[i];
        dc += i64(newO) * price[u] - i64(oldO) * price[v];
        newO += outLen[u];
        oldO += outLen[v];

        d = d + edgeVal[previous][u] - edgeVal[path[i - 1]][v];
        previous = u;
    }

    d = d + edgeVal[previous][path[r]]
          - edgeVal[path[r - 1]][path[r]];

    Delta change{dc, d.g, d.e};
    if (!acceptDelta(change)) return false;

    commit(l, r, change);
    return true;
}

/** 遇到先后约束或位置阻挡时把相关任务加入同一移动序列。 */
template<int D>
bool pushMove() {
    int u = active[rng(activeCount)];
    int x = pos[u];
    int room = D == 1 ? slackR[x] : slackL[x];

    if (!room) return false;

    int available = D == 1 ? n - x : x - 1;
    int stop = min(available, (rng.next() & 3) ? 30 : n);
    if (stop < 2) return false;
    stop = 2 + rng(stop - 1);

    ++markId;
    marked[u] = markId;
    extraBuf[0] = u;
    int moved = 1, passed = 0;

    for (int step = 1; step <= stop && room; ++step) {
        int at = x + D * step;
        int v = path[at];
        bool join = (D == 1 ? slackL[at] : slackR[at]) < moved;

        if (!join) {
            const auto &links = D == 1 ? pred[v] : succ[v];
            for (int p : links) {
                if (marked[p] == markId) {
                    join = true;
                    break;
                }
            }
        }

        if (join) {
            room = min(room, D == 1 ? slackR[at] : slackL[at]);
            marked[v] = markId;
            extraBuf[moved++] = v;
        } else {
            work[x + D * passed++] = v;
            --room;
        }
    }

    if (!passed) return false;

    for (int j = 0; j < moved; ++j)
        work[x + D * (passed + j)] = extraBuf[j];

    int end = x + D * (passed + moved - 1);
    return arbitraryMove(min(x, end), max(x, end) + 1);
}

/** 对短区间执行翻转或三个位置的循环置换。 */
inline bool irregularMove() {
    int x = pos[active[rng(activeCount)]];
    int width = min(n, 3 + rng((rng.next() & 3) ? 13 : 52));
    if (width < 3) return false;

    int l = max(1, min(n + 1 - width, x - rng(width)));
    int r = l + width;

    memcpy(work + l, path + l, sizeof(int) * width);

    if (rng.next() & 1) {
        reverse(work + l, work + r);
    } else {
        int a = l, b = l + 1 + rng(width - 2), c = r - 1;
        if (rng.next() & 1) swap(a, c);
        int tmp = work[a];
        work[a] = work[b];
        work[b] = work[c];
        work[c] = tmp;
    }

    return arbitraryMove(l, r);
}

/** 追踪有向切口环，排除子环并用块费用差评价五至七切口重连。 */
inline bool tryCutCycle(const int *cut, int k) {
    int nextHigher[7], first = 0;
    Edge d{0, 0};

    for (int i = 0; i < k; ++i) {
        int a = cut[i];
        int b = cut[(i + 1) % k];

        if (a < cut[first]) first = i;

        d = d + edgeVal[path[a]][path[b + 1]]
              - edgeVal[path[a]][path[a + 1]];

        int next = -1;
        for (int j = 0; j < k; ++j) {
            if (cut[j] > a &&
                (next < 0 || cut[j] < cut[next]))
                next = j;
        }
        nextHigher[i] = next;
    }

    int left[7], right[7], blocks = 0;
    int l = cut[first] + 1, r = l;
    int now = first;
    int so = prefO[l - 1];
    i64 dc = 0;
    unsigned seen = 0;

    for (int step = 0; step < k; ++step) {
        if (seen & (1u << now)) return false;
        seen |= 1u << now;

        int target = (now + 1) % k;
        int end = nextHigher[target];

        if (end < 0) {
            if (step != k - 1) return false;
            r = cut[target] + 1;
            break;
        }

        if (step == k - 1) return false;

        int a = cut[target] + 1;
        int b = cut[end] + 1;
        left[blocks] = a;
        right[blocks++] = b;

        int blockPrice = prefP[b - 1] - prefP[a - 1];
        dc += i64(so - prefO[a - 1]) * blockPrice;
        so += prefO[b - 1] - prefO[a - 1];
        now = end;
    }

    if (blocks != k - 1 || r <= l) return false;

    Delta change{dc, d.g, d.e};
    if (!acceptDelta(change)) return false;

    int at = l;
    for (int i = 0; i < blocks; ++i) {
        int length = right[i] - left[i];
        memcpy(work + at, path + left[i], sizeof(int) * length);
        at += length;
    }

    if (at != r || !checkWork(l, r)) return false;
    commit(l, r, change);
    return true;
}

/** 沿优质有向边扩展切口链，并从反向候选表寻找闭合边。 */
bool directedChain() {
    if (n < 7) return false;

    int k = (rng.next() & 7) ? 5 : 7;
    if (n < k + 1) return false;

    int cut[7];
    cut[0] = weakCut(3 + rng(4));

    int radius = n;
    unsigned range = rng.next() & 7u;
    if (range < 3) radius = 15 + rng(35);
    else if (range < 6) radius = 50 + rng(95);

    for (int i = 1; i < k - 1; ++i) {
        int u = path[cut[i - 1]];
        int count = outCount[u];
        if (!count) return false;

        int chosen = -1;
        for (int attempt = 0; attempt < 4; ++attempt) {
            int v = outgoing[u][rng(min(count, 5 + rng(19)))];
            int p = pos[v] - 1;
            if (p < 1 || p >= n ||
                abs(p - cut[0]) > radius) continue;

            bool duplicate = false;
            for (int j = 0; j < i; ++j)
                duplicate |= cut[j] == p;
            if (duplicate) continue;

            chosen = p;
            break;
        }

        if (chosen < 0) return false;
        cut[i] = chosen;
    }

    int head = path[cut[0] + 1];
    int tail = path[cut[k - 2]];
    int count = inCount[head];

    if (!count || !outCount[tail]) return false;

    for (int attempt = 0; attempt < 6; ++attempt) {
        int p;

        if (attempt & 1) {
            int v = outgoing[tail][rng(min(outCount[tail], 22))];
            p = pos[v] - 1;
        } else {
            int u = incoming[head][rng(min(count, 22))];
            p = pos[u];
        }

        if (p < 1 || p >= n ||
            abs(p - cut[0]) > radius) continue;

        bool duplicate = false;
        for (int j = 0; j < k - 1; ++j)
            duplicate |= cut[j] == p;

        if (duplicate) continue;

        cut[k - 1] = p;
        if (tryCutCycle(cut, k)) return true;
    }
    return false;
}

/** 采用几何降温，按超预算比例调整罚项并学习有效再升温尺度。 */
void anneal(double until, double hot, double cold, bool learn = false) {
    double begin = elapsed();
    if (until <= begin || !activeCount) return;

    double logRatio = log(cold / hot);
    double multiplier = 2.2;
    excessWeight = multiplier * costWeight;
    int above = 0, batches = 0;
    int attempts = 0;
    meaningfulMoves = 0;
    bool calibrated = false;

    while (true) {
        double now = elapsed();
        if (now >= until) break;

        double fraction = (now - begin) / (until - begin);
        temperature = hot * exp(logRatio * fraction);

        for (int i = 0; i < 512; ++i) {
            unsigned t = rng.next() & 1023u;

            if (pureMode) {
                if (t < 854) {
                    if (rng.next() & 1) ordinaryMove<1>();
                    else ordinaryMove<-1>();
                } else if (t < 995) {
                    if (rng.next() & 1) pushMove<1>();
                    else pushMove<-1>();
                } else {
                    irregularMove();
                }
            } else if (t < (constrained ? 664u : 584u)) {
                if (rng.next() & 1) ordinaryMove<1>();
                else ordinaryMove<-1>();
            } else if (t < 853) {
                guidedMove();
            } else if (t < 914) {
                linkedFan();
            } else if (t < (constrained ? 987u : 960u)) {
                if (rng.next() & 1) pushMove<1>();
                else pushMove<-1>();
            } else if (t < (constrained ? 1012u : 986u)) {
                irregularMove();
            } else {
                directedChain();
            }

            if ((i & 31) == 0) above += cur.c > budget;
        }

        if (pureMode && best.exists) return;

        attempts += 512;

        if (++batches == 6) {
            if (!pureMode) {
                if (above > 52) multiplier *= 1.34;
                else if (above > 26) multiplier *= 1.11;
                else if (above < 4) multiplier *= 0.83;
                else if (above < 12) multiplier *= 0.96;

                multiplier = clamp(multiplier, 0.10, 50000.0);
                double pressure = 1.0;
                if (fraction > 0.83)
                    pressure += 32.0 * (fraction - 0.83);

                excessWeight = costWeight * multiplier * pressure;
            }
            batches = above = 0;
        }

        if (attempts >= 24576) {
            if (learn && !calibrated && fraction > 0.12) {
                double rate = double(meaningfulMoves) / attempts;
                double target = constrained ? 0.0022 : 0.0045;

                if (rate < target) {
                    learnedHot = clamp(temperature * 1.55,
                                       0.115 * edgeSigma,
                                       0.43 * edgeSigma);
                    calibrated = true;
                }
            }

            meaningfulMoves = 0;
            attempts = 0;
        }
    }
}

/** 在当前收益处建立局部线性目标，给费用保留可调权重。 */
void setLinearWeights(double penalty) {
    if (pureMode) {
        linearGain = linearRisk = 0;
        linearCost = pureWeight;
    } else {
        linearGain = scale / max(1, cur.g);
        linearRisk = riskWeight;
        linearCost = costWeight * penalty;
    }
}

/** 计算局部变化在线性化目标下的增益。 */
inline double linearDelta(Delta d) {
    return d.g * linearGain - d.e * linearRisk - d.c * linearCost;
}

/** 完整复核动态规划结果，并依据原始目标决定是否采用。 */
bool adoptTrial() {
    if (!validOrder(trial)) return false;

    Value v = evaluate(trial);
    remember(trial, v);

    bool take = pureMode ? v.c < cur.c :
        v.c <= budget &&
        (cur.c > budget || objective(v) > objective(cur) + 1e-12);

    if (take) {
        memcpy(path, trial, sizeof(int) * (n + 2));
        cur = v;
        refresh(1, n + 1);
    }
    return take;
}

short maxRight[N][N], minLeft[N][N];
short minSlackLeft[N][N], minSlackRight[N][N];

/** 预计算每个连续块的跨越边界和最小左右平移余量。 */
void buildMoveTables() {
    for (int u = 2; u <= n; ++u) {
        int bound = n + 1, slack = n;

        for (int l = u - 1; l >= 1; --l) {
            slack = min(slack, slackR[l]);
            for (int v : succ[path[l]]) {
                int j = pos[v];
                if (j >= u) bound = min(bound, j);
            }

            maxRight[l][u] = short(min(bound, u + slack));
            minSlackRight[l][u] = short(slack);
        }
    }

    for (int v = 2; v <= n; ++v) {
        int bound = 1, slack = n;

        for (int r = v + 1; r <= n + 1; ++r) {
            slack = min(slack, slackL[r - 1]);
            for (int u : pred[path[r - 1]]) {
                int j = pos[u];
                if (j < v) bound = max(bound, j + 1);
            }

            minLeft[v][r] = short(max(bound, v - slack));
            minSlackLeft[v][r] = short(slack);
        }
    }
}

struct Choice {
    int u, v, r;
};

double suffixDP[N];
i64 suffixCost[N];
Choice takeMove[N];

/** 尝试将一个可行交换与后方互不相邻的改进组合。 */
inline void considerInterval(int l, int u, int v, int r,
                             double &value, i64 &cost, Choice &choice) {
    Delta d = exchangeDelta(l, u, v, r);
    double gain = linearDelta(d);
    if (gain <= 1e-12) return;

    i64 dc = d.c + suffixCost[r + 1];
    double combined = gain + suffixDP[r + 1];

    if (!pureMode && cur.c + dc > budget) return;

    if (combined > value + 1e-12) {
        value = combined;
        cost = dc;
        choice = {u, v, r};
    }
}

/** 枚举块旋转及四切口交换，用后缀动态规划组合独立改进。 */
bool intervalDescent(int width, double until, double penalty) {
    if (elapsed() >= until) return false;

    setLinearWeights(penalty);
    buildMoveTables();

    for (int i = n; i <= n + 2; ++i) {
        suffixDP[i] = 0;
        suffixCost[i] = 0;
        takeMove[i] = {};
    }

    int first = n;
    int checks = 0;

    for (int l = n - 1; l >= 1; --l) {
        if ((l & 3) == 0 && elapsed() >= until) break;

        double value = suffixDP[l + 1];
        i64 cost = suffixCost[l + 1];
        Choice chosen{};

        for (int u = l + 1; u <= n; ++u) {
            int limit = maxRight[l][u];

            for (int r = u + 1; r <= limit; ++r) {
                if (minLeft[u][r] > l) break;
                considerInterval(l, u, u, r, value, cost, chosen);
            }
        }

        for (int u = l + 1; u <= min(n - 1, l + width); ++u) {
            int a = u - l;
            int limit = maxRight[l][u];

            for (int r = u + 2; r <= limit; ++r) {
                int start = max(u + 1, r - width);

                for (int v = start; v < r; ++v) {
                    if (minLeft[v][r] > l) continue;
                    int shift = (r - v) - a;

                    if (shift > 0 && minSlackRight[u][v] < shift)
                        continue;
                    if (shift < 0 && minSlackLeft[u][v] < -shift)
                        continue;

                    considerInterval(l, u, v, r, value, cost, chosen);
                }

                if ((++checks & 8191) == 0 && elapsed() >= until)
                    break;
            }
        }

        suffixDP[l] = value;
        suffixCost[l] = cost;
        takeMove[l] = chosen;
        first = l;
    }

    if (first >= n || suffixDP[first] <= 1e-12) return false;

    memcpy(trial, path, sizeof(int) * (n + 2));

    for (int l = first; l < n;) {
        Choice c = takeMove[l];
        if (!c.r) {
            ++l;
        } else {
            writeExchange(trial, l, c.u, c.v, c.r);
            l = c.r + 1;
        }
    }

    if (adoptTrial()) return true;

    double bestGain = 0;
    Choice single{};
    int at = 0;

    for (int i = first; i < n; ++i) {
        Choice c = takeMove[i];
        if (!c.r) continue;

        Delta d = exchangeDelta(i, c.u, c.v, c.r);
        if (!pureMode && cur.c + d.c > budget) continue;

        double gain = pureMode ? -double(d.c) :
            objective({cur.c + d.c, cur.g + d.g, cur.e + d.e})
            - objective(cur);

        if (gain > bestGain) {
            bestGain = gain;
            single = c;
            at = i;
        }
    }

    if (!at) return false;

    memcpy(trial, path, sizeof(int) * (n + 2));
    writeExchange(trial, at, single.u, single.v, single.r);
    return adoptTrial();
}

struct Block {
    int l, r, len;
    int out, p;
    int earliest, latest;
    int first, last;
    unsigned need;
};

Block blocks[MAXK];
int blockOf[N], blockCount;
int dpLeft, dpRight;
unsigned fullMask;
double blockEdge[MAXK + 1][MAXK + 1];
double blockEnd[MAXK + 1];
unsigned allowedAt[N];

static double memo[MASKS][MAXK];
static unsigned memoTag[MASKS][MAXK];
static signed char memoChoice[MASKS][MAXK];

unsigned dpGeneration;
int dpVisits, dpLimit;
double dpUntil;
bool dpStopped;

/** 从选定切口建立块的属性、先后掩码及各起始位置可选集合。 */
void buildBlocks(const int *cuts, int k) {
    blockCount = k;
    dpLeft = cuts[0];
    dpRight = cuts[k];
    fullMask = (1u << k) - 1;

    fill(allowedAt + dpLeft, allowedAt + dpRight + 1, 0u);

    for (int j = 0; j < k; ++j) {
        int l = cuts[j], r = cuts[j + 1];
        Block b{};

        b.l = l;
        b.r = r;
        b.len = r - l;
        b.out = prefO[r - 1] - prefO[l - 1];
        b.p = prefP[r - 1] - prefP[l - 1];
        b.first = path[l];
        b.last = path[r - 1];
        b.earliest = dpLeft;
        b.latest = dpRight - b.len;

        for (int i = l; i < r; ++i) {
            int u = path[i];
            blockOf[u] = j;
            b.earliest = max(b.earliest, lowPos[u] - (i - l));
            b.latest = min(b.latest, highPos[u] - (i - l));
        }

        for (int t = b.earliest; t <= b.latest; ++t)
            allowedAt[t] |= 1u << j;

        blocks[j] = b;
    }

    for (int j = 0; j < k; ++j) {
        Block &b = blocks[j];

        for (int i = b.l; i < b.r; ++i) {
            for (int p : pred[path[i]]) {
                if (pos[p] < dpLeft) continue;
                int t = blockOf[p];
                if (t != j) b.need |= 1u << t;
            }
        }
    }

    for (int i = 0; i <= k; ++i) {
        int from = i == k ? path[dpLeft - 1] : blocks[i].last;

        for (int j = 0; j < k; ++j) {
            Edge e = edgeVal[from][blocks[j].first];
            blockEdge[i][j] = linearGain * e.g - linearRisk * e.e;
        }

        Edge e = edgeVal[from][path[dpRight]];
        blockEnd[i] = linearGain * e.g - linearRisk * e.e;
    }
}

/** 记忆化求解已选块集合和末块确定后的最优剩余线性收益。 */
double subsetDP(unsigned mask, int last, int start, int usedOut) {
    if (mask == fullMask) return blockEnd[last];

    int key = pureMode ? 0 : last;
    if (mask && memoTag[mask][key] == dpGeneration)
        return memo[mask][key];

    if ((++dpVisits & 2047) == 0) {
        if (dpVisits >= dpLimit || elapsed() >= dpUntil) {
            dpStopped = true;
            return NEG;
        }
    }

    unsigned pending = fullMask ^ mask;
    unsigned choices = pending & allowedAt[start];
    double result = NEG;
    int chosen = -1;

    // 已经过期的块意味着该状态不可能完成。
    unsigned scan = pending;
    while (scan) {
        int j = __builtin_ctz(scan);
        scan &= scan - 1;
        if (blocks[j].latest < start) {
            choices = 0;
            break;
        }
    }

    while (choices) {
        int j = __builtin_ctz(choices);
        choices &= choices - 1;

        const Block &b = blocks[j];
        if (b.need & pending) continue;

        double tail = subsetDP(mask | (1u << j), j,
                               start + b.len, usedOut + b.out);
        if (dpStopped) return NEG;
        if (tail < NEG / 2) continue;

        double value = tail + blockEdge[last][j]
                     - linearCost * double(usedOut) * b.p;

        if (value > result + 1e-13) {
            result = value;
            chosen = j;
        }
    }

    if (mask) {
        memoTag[mask][key] = dpGeneration;
        memo[mask][key] = result;
        memoChoice[mask][key] = static_cast<signed char>(chosen);
    } else {
        memoChoice[0][0] = static_cast<signed char>(chosen);
    }

    return result;
}

/** 精确重排给定连续块，并用原始非线性目标复核结果。 */
bool optimizeBlocks(const int *cuts, int k, double until,
                    double penalty, int limit) {
    if (k < 2 || k > MAXK || elapsed() >= until) return false;

    setLinearWeights(penalty);
    buildBlocks(cuts, k);

    ++dpGeneration;
    dpVisits = 0;
    dpLimit = limit;
    dpUntil = until;
    dpStopped = false;

    double result = subsetDP(0, k, dpLeft, 0);
    if (dpStopped || result < NEG / 2) return false;

    memcpy(trial, path, sizeof(int) * (n + 2));

    unsigned mask = 0;
    int last = k;
    int at = dpLeft;

    for (int step = 0; step < k; ++step) {
        int key = mask && !pureMode ? last : 0;
        int j = memoChoice[mask][key];

        if (j < 0 || j >= k || (mask & (1u << j))) return false;

        const Block &b = blocks[j];
        memcpy(trial + at, path + b.l, sizeof(int) * b.len);
        at += b.len;
        last = j;
        mask |= 1u << j;
    }

    if (at != dpRight) return false;
    return adoptTrial();
}

/** 根据当前预算余量选择子问题费用的拉格朗日权重。 */
double choosePenalty(int round) {
    if (pureMode || round % 3 == 0) return 1.0;

    double slack = double(budget - cur.c) / budget;

    if (slack > 0.025) return 1.0;
    if (slack > 0.002) return 1.0 + 0.65 * rng.real();
    if (round % 3 == 1) return 1.25 + 2.8 * rng.real();

    return 1.0 + 12.0 * rng.real();
}

/** 在弱接缝附近选择切口，保留一部分优质相邻边作为不可分割块。 */
void selectCuts(int *cuts, int k, int mode) {
    int width = k;

    if (mode == 1)
        width = min(n, k + rng(k + 1));
    else if (mode == 2)
        width = min(n, k + rng(4 * k + 1));
    else if (mode == 3)
        width = min(n, k + rng(max(1, n - k + 1)));

    int center = n >= 2 && !pureMode ? weakCut(3) : 1 + rng(n);
    int l = clamp(center - rng(width), 1, n + 1 - width);
    int r = l + width;

    cuts[0] = l;
    cuts[k] = r;

    if (width == k) {
        for (int i = 1; i < k; ++i)
            cuts[i] = l + i;
        return;
    }

    bool selected[N] = {};

    for (int j = 1; j < k; ++j) {
        int chosen = 0;
        double key = NEG;

        int rounds = pureMode ? 1 : 2 + rng(4);
        for (int t = 0; t < rounds; ++t) {
            int p = l + rng(width - 1);

            if (selected[p]) {
                int origin = p;
                do {
                    ++p;
                    if (p == r - 1) p = l;
                } while (selected[p] && p != origin);

                if (selected[p]) continue;
            }

            double score = pureMode ? rng.real() :
                seamWeakness(p) + edgeSigma * 0.23 * rng.real();

            if (!chosen || score > key) {
                chosen = p;
                key = score;
            }
        }

        if (!chosen) {
            for (int p = l; p < r - 1; ++p) {
                if (!selected[p]) {
                    chosen = p;
                    break;
                }
            }
        }

        selected[chosen] = true;
        cuts[j] = chosen + 1;
    }

    sort(cuts + 1, cuts + k);
}

/** 根据实际访问状态数调整子集规模，交替优化单点和长块窗口。 */
void blockPolish(double until, int round) {
    int k = min(n, constrained ? 14 : 12);
    int iteration = 0;
    int cuts[MAXK + 1];

    while (elapsed() < until && k >= 2) {
        int mode = iteration % 5;
        if (mode == 4) mode = rng(4);

        int use = min(k, n);
        if (mode >= 2) use = max(2, use - 1);

        selectCuts(cuts, use, mode);

        int limit = pureMode ? 280000 : 145000;
        bool changed = optimizeBlocks(
            cuts, use, until, choosePenalty(round + iteration), limit
        );

        if (dpStopped || dpVisits > 115000) {
            k = max(8, k - 1);
        } else if (dpVisits < 16000 && k < MAXK) {
            ++k;
        }

        k = min(k, n);

        if (changed && !pureMode && best.exists &&
            best.score > objective(cur) + 1e-10)
            loadSolution(best);

        if (pureMode && best.exists) return;

        ++iteration;
        if (n <= 12 && iteration >= 3) return;
        if (iteration >= 180 && dpVisits < 200) return;
    }
}

int dfsDegree[N];
bool dfsUsed[N];
unsigned dfsCalls;
bool dfsStopped;

/** 小实例枚举合法拓扑序，并用剩余任务必付费用提前剪枝。 */
void exactDfs(int depth, i64 length, i64 remainingP, Value v) {
    if ((++dfsCalls & 8191u) == 0 && elapsed() >= deadline) {
        dfsStopped = true;
        return;
    }

    if (depth > n) {
        remember(trial, v);
        return;
    }

    if (v.c + length * remainingP > budget) return;

    int forced = 0;

    for (int u = 1; u <= n; ++u) {
        if (dfsUsed[u]) continue;

        if (highPos[u] < depth) return;
        if (highPos[u] == depth) {
            if (forced) return;
            forced = u;
        }
    }

    for (int u = 1; u <= n; ++u) {
        if (dfsUsed[u] || dfsDegree[u] || lowPos[u] > depth)
            continue;
        if (forced && forced != u) continue;

        Value nv = v;
        nv.c += length * price[u];

        Edge e = edgeVal[trial[depth - 1]][u];
        nv.g += e.g;
        nv.e += e.e;

        trial[depth] = u;
        dfsUsed[u] = true;
        for (int x : succ[u]) --dfsDegree[x];

        exactDfs(depth + 1, length + outLen[u],
                 remainingP - price[u], nv);

        for (int x : succ[u]) ++dfsDegree[x];
        dfsUsed[u] = false;
        if (dfsStopped) return;
    }
}

/** 超预算时优先执行纯费用优化，穿插精确子问题和多尺度退火。 */
void seekFeasibility() {
    pureMode = true;
    int round = 0;

    if (n <= MAXK && elapsed() < deadline) {
        loadSolution(cheapest);

        int cuts[MAXK + 1];
        for (int i = 0; i <= n; ++i) cuts[i] = i + 1;

        optimizeBlocks(cuts, n, deadline, 1.0, 1000000);
    }

    while (!best.exists && elapsed() < deadline) {
        loadSolution(cheapest);
        int width = round == 0 ? 5 : 7 + rng(7);

        intervalDescent(width, min(deadline, elapsed() + 105.0), 1.0);
        if (best.exists || elapsed() >= deadline) break;

        loadSolution(cheapest);
        blockPolish(min(deadline, elapsed() + 70.0), round);
        if (best.exists || elapsed() >= deadline) break;

        loadSolution(cheapest);
        double duration = min(530.0, 105.0 + round * 48.0);
        double hot = round % 3 == 0 ? 2.2 :
                     round % 3 == 1 ? 0.55 : 6.0;

        anneal(min(deadline, elapsed() + duration), hot, 0.0035);
        ++round;
    }
}

/** 通过长退火建立初始结构，再以自适应升温和精确邻域交替改进。 */
void optimizeScore() {
    pureMode = false;
    double origin = elapsed();
    double total = deadline - origin;

    if (total <= 0 || activeCount < 2) return;

    loadSolution(best);

    if (n <= 16 && total > 50) {
        int cuts[MAXK + 1];
        for (int i = 0; i <= n; ++i) cuts[i] = i + 1;

        optimizeBlocks(cuts, n, min(deadline, elapsed() + total * 0.15),
                       1.0, 1100000);
    }

    loadSolution(best);

    double firstFraction = n >= 200 ? 0.295 : 0.245;
    anneal(min(deadline, origin + total * firstFraction),
           edgeSigma * 0.59, edgeSigma * 0.052, true);

    int round = 0, stagnant = 0;

    while (elapsed() + 2.0 < deadline) {
        double before = best.score;
        double left = deadline - elapsed();

        loadSolution(best);

        int width = n < 100 ? 14 + rng(22) : 5 + rng(8);
        double polish = min(left * 0.34, max(14.0, total * 0.037));

        bool improved = intervalDescent(
            width, min(deadline, elapsed() + polish),
            choosePenalty(round)
        );

        if (improved && elapsed() + 12.0 < deadline) {
            loadSolution(best);
            intervalDescent(5, min(deadline, elapsed() + polish * 0.55),
                            1.0);
        }

        left = deadline - elapsed();
        if (left <= 2.0) break;

        if (left > 12.0) {
            loadSolution(best);

            double dpFraction = constrained ? 0.029 : 0.020;
            double dpTime = min(left * 0.29, max(10.0, total * dpFraction));

            blockPolish(min(deadline, elapsed() + dpTime), round);
        }

        left = deadline - elapsed();
        if (left <= 2.0) break;

        loadSolution(best);

        double duration = total * (0.065 + 0.043 * rng.real());
        if (n < 100) duration *= 0.72;
        duration = max(8.0, duration);

        if (left < duration * 1.36) duration = left;

        double hot = learnedHot * (0.73 + 0.54 * rng.real());

        if (round % 5 == 3 || stagnant >= 3)
            hot = max(hot, edgeSigma * (0.36 + 0.20 * rng.real()));

        if (round % 4 == 1)
            hot *= 0.74;

        if (duration >= left - 0.1)
            hot = min(hot, 0.21 * edgeSigma);

        double cold = min(hot * 0.37,
                          edgeSigma * (0.029 + 0.035 * rng.real()));

        anneal(min(deadline, elapsed() + duration), hot, cold);

        if (best.score > before + 1e-9) stagnant = 0;
        else ++stagnant;

        ++round;
    }
}

/** 在统一启动计时预算内完成构造、费用修复、评分搜索和输出。 */
int main() {
    startTime = Clock::now();
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    deadline = max(1.0, double(SEARCH_MS) - 10.0);

    readInput();

    rng.state ^= u64(n) * 0x9e3779b97f4a7c15ULL;
    rng.state ^= u64(budget) * 0xbf58476d1ce4e5b9ULL;
    rng.state ^= u64(quality) << 21;
    rng.state ^= u64(totalOut) * 0x94d049bb133111ebULL;
    if (!rng.state) rng.state = 1;

    buildGraph();
    tightenWindows();
    prepareObjective();

    construct(0, false);
    construct(0, true);
    construct(2, false);

    int seeds = n >= 300 ? 19 : 32;

    for (int mode = 1; mode <= seeds; ++mode) {
        if (elapsed() >= deadline) break;
        construct(mode, mode & 1);
    }

    if (n <= 10 && elapsed() < deadline) {
        trial[0] = trial[n + 1] = 0;

        for (int u = 1; u <= n; ++u)
            dfsDegree[u] = int(pred[u].size());

        exactDfs(1, 0, totalPrice, {fixedCost, quality, 0});
    } else if (activeCount >= 2 && cheapest.exists) {
        if (!best.exists) seekFeasibility();
        if (best.exists && elapsed() < deadline) optimizeScore();
    }

    const int *answer = best.exists ? best.a : cheapest.a;

    for (int i = 1; i <= n; ++i) {
        if (i > 1) cout << ' ';
        cout << answer[i];
    }
    cout << '\n';

    return 0;
}