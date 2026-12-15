// CF2291A  多智能体协作路由
// 先收紧时间窗，再用带饱和截止区间检查的拓扑贪心构造初解。
// 搜索使用对数目标，区间交换只需计算边界收益及前缀和费用差。
// 模拟退火负责跨越局部最优，区间交换动态规划和滑动子集动态规划负责精修。
// 费用超限时先搜索低费用排列，始终单独保存已找到的最优合法解。

#include <bits/stdc++.h>
using namespace std;

#ifndef SEARCH_MS
#define SEARCH_MS 4500
#endif

using i64 = long long;
using u64 = unsigned long long;
using Clock = chrono::steady_clock;

constexpr int N = 505;
constexpr int MAXW = 10;
constexpr double INF = 1e100;
constexpr double NEG = -1e90;

Clock::time_point startTime;
double deadline;

/** 返回包含输入处理时间的累计毫秒数。 */
inline double elapsed() {
    return chrono::duration<double, milli>(
        Clock::now() - startTime
    ).count();
}

struct Random {
    u64 state = 0x8b8b8b8b23571113ULL;

    /** 用异或移位生成随机整数。 */
    inline unsigned next() {
        u64 x = state;
        x ^= x << 13;
        x ^= x >> 7;
        x ^= x << 17;
        state = x;
        return unsigned(x >> 16);
    }

    /** 返回区间 [0,k) 内的随机数。 */
    inline int operator()(int k) {
        return int((u64(next()) * unsigned(k)) >> 32);
    }

    /** 生成开区间内的均匀随机实数。 */
    inline double real() {
        return (next() + 0.5) * (1.0 / 4294967296.0);
    }
} rng;

double expTable[65536];

int n, initialLength;
i64 budget;
int outLen[N], price[N], outPrice[N];
int lowPos[N], highPos[N];
int quality;
i64 fixedCost;
i64 totalOut, totalPrice;

struct Edge {
    int g, e;

    /** 合并两组相邻边的收益和风险。 */
    inline Edge operator+(Edge b) const {
        return {g + b.g, e + b.e};
    }

    /** 计算两组相邻边的收益和风险差。 */
    inline Edge operator-(Edge b) const {
        return {g - b.g, e - b.e};
    }
};

Edge edgeVal[N][N];
vector<int> rawNext[N], succ[N], pred[N];
bitset<N> reach[N];
int topo[N], topoRank[N];

int candidates[N][N];
int candidateCount[N];

int active[N], activeCount;
bool restrictedWindows;

struct Value {
    i64 c;
    int g, e;
};

struct Solution {
    int a[N];
    Value v;
    double score = NEG;
    bool exists = false;
};

Solution best, cheapest;

int path[N], pos[N];
int prefO[N], prefP[N];
int slackL[N], slackR[N];
int work[N], trial[N], extraBuf[N];
Value cur;

double scale;
double riskWeight, costWeight, pureWeight;
double edgeSigma;
double temperature;
double excessWeight;
bool pureMode;
double linearGain, linearCost, linearRisk;

struct Delta {
    i64 c;
    int g, e;
};

/** 将最多三位小数精确转换为整数千分单位。 */
int readMilli() {
    string s;
    cin >> s;
    int result = 0, decimals = -1;
    for (char c : s) {
        if (c == '.') {
            decimals = 0;
        } else {
            result = result * 10 + c - '0';
            if (decimals >= 0) ++decimals;
        }
    }
    if (decimals < 0) decimals = 0;
    while (decimals++ < 3) result *= 10;
    return result;
}

/** 读取实例并预先分离与执行顺序无关的费用。 */
void readInput() {
    cin >> n >> initialLength >> budget;
    for (int i = 1; i <= n; ++i) {
        quality += readMilli();
        cin >> outLen[i] >> price[i] >> outPrice[i];
        fixedCost += i64(initialLength) * price[i]
                   + i64(outLen[i]) * outPrice[i];
        totalOut += outLen[i];
        totalPrice += price[i];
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

/** 计算拓扑序、传递闭包以及等价的传递约简。 */
void buildGraph() {
    int degree[N] = {};
    for (int i = 1; i <= n; ++i)
        for (int v : rawNext[i])
            ++degree[v];

    int head = 0, tail = 0;
    for (int i = 1; i <= n; ++i)
        if (!degree[i]) topo[tail++] = i;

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

/** 在指定方向利用祖先数量和饱和时间区间收紧最早位置。 */
bool tightenDirection(bool reverseOrder) {
    int lo[N], hi[N], nextLo[N], ids[N];
    for (int i = 1; i <= n; ++i) {
        lo[i] = reverseOrder ? n + 1 - highPos[i] : lowPos[i];
        hi[i] = reverseOrder ? n + 1 - lowPos[i] : highPos[i];
        nextLo[i] = lo[i];
        ids[i] = i;
    }

    sort(ids + 1, ids + n + 1, [&](int a, int b) {
        return lo[a] < lo[b];
    });

    // 所有祖先都必须能在该任务之前排完。
    for (int v = 1; v <= n; ++v) {
        int finish = 0;
        for (int k = 1; k <= n; ++k) {
            int u = ids[k];
            bool before = reverseOrder ? reach[v][u] : reach[u][v];
            if (before) finish = max(finish + 1, lo[u]);
        }
        nextLo[v] = max(nextLo[v], finish + 1);
    }

    // 若 [a,b] 已被内部任务占满，外部任务不能占用其中位置。
    int count[N] = {};
    for (int a = n; a >= 1; --a) {
        for (int u = 1; u <= n; ++u)
            if (lo[u] == a) ++count[hi[u]];

        int sum = 0;
        int nearest[N];
        nearest[n + 1] = n + 1;
        for (int b = a; b <= n; ++b) {
            sum += count[b];
            nearest[b] = (sum == b - a + 1) ? b : n + 1;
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
        if (nextLo[u] > lo[u]) changed = true;
        if (reverseOrder)
            highPos[u] = n + 1 - nextLo[u];
        else
            lowPos[u] = nextLo[u];
    }
    return changed;
}

/** 反复传播安全的位置界，并确保所有先后边两端的界严格递增。 */
void tightenWindows() {
    for (int round = 0; round < 10; ++round) {
        bool changed = tightenDirection(false);
        changed |= tightenDirection(true);
        if (!changed) break;
    }

    for (int k = 0; k < n; ++k) {
        int u = topo[k];
        for (int v : succ[u])
            lowPos[v] = max(lowPos[v], lowPos[u] + 1);
    }
    for (int k = n - 1; k >= 0; --k) {
        int u = topo[k];
        for (int v : succ[u])
            highPos[u] = min(highPos[u], highPos[v] - 1);
    }

    int span = 0;
    for (int u = 1; u <= n; ++u) {
        span += highPos[u] - lowPos[u];
        if (lowPos[u] < highPos[u])
            active[activeCount++] = u;
    }
    restrictedWindows = span < 0.78 * n * (n - 1);
}

/** 按相邻边的近似对数贡献建立定向候选表，估计退火温度尺度。 */
void prepareObjective() {
    double typicalGain = max(1.0, quality + 82000.0 * (n - 1));
    scale = 1.0 / hypot(100000.0 / typicalGain, 0.002);
    riskWeight = scale * 0.000002;
    costWeight = scale / double(budget);
    pureWeight = double(n) * n /
                 max(1.0, double(totalOut) * totalPrice);

    double sum = 0, square = 0;
    int count = 0;

    for (int u = 1; u <= n; ++u) {
        vector<pair<double, int>> order;
        for (int v = 1; v <= n; ++v) {
            if (u == v || reach[v][u]) continue;
            if (lowPos[u] + 1 > highPos[v]) continue;
            if (highPos[u] + 1 < lowPos[v]) continue;
            Edge e = edgeVal[u][v];
            double s = scale * e.g / typicalGain - riskWeight * e.e;
            order.push_back({-s, v});
            sum += s;
            square += s * s;
            ++count;
        }
        sort(order.begin(), order.end());
        for (auto [s, v] : order)
            candidates[u][candidateCount[u]++] = v;
    }

    double variance = 0;
    if (count) {
        sum /= count;
        variance = max(0.0, square / count - sum * sum);
    }
    double costScale = double(totalOut) * totalPrice *
                       costWeight / max(1, n);
    edgeSigma = max({sqrt(variance), 0.025 * costScale, 1e-10});

    for (int i = 0; i < 65536; ++i)
        expTable[i] = -log((i + 0.5) / 65536.0);
}

/** 计算完整排列的精确整数费用、收益及风险。 */
Value evaluate(const int *a) {
    Value v{fixedCost, quality, 0};
    i64 length = 0;
    for (int i = 1; i <= n; ++i) {
        int u = a[i];
        v.c += length * price[u];
        length += outLen[u];
        Edge e = edgeVal[a[i - 1]][u];
        v.g += e.g;
        v.e += e.e;
    }
    return v;
}

/** 对完整候选检查所有位置、唯一性及约简后的先后边。 */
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

/** 省略实例常数后计算与官方目标同序的对数分数。 */
inline double objective(Value v) {
    return scale * log(max(1e-12, double(v.g)))
         - costWeight * v.c - riskWeight * v.e;
}

/** 同时保存最低费用排列和最高分的预算内排列。 */
inline void remember(const int *a, Value v) {
    if (!cheapest.exists || v.c < cheapest.v.c) {
        cheapest.exists = true;
        cheapest.v = v;
        memcpy(cheapest.a, a, sizeof(int) * (n + 2));
    }
    if (v.c > budget) return;

    if (best.exists && best.v.g > 0) {
        double upper = scale * (double(v.g) - best.v.g) / best.v.g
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

/** 更新发生变化的区间内的逆排列、前缀和以及时间窗余量。 */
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

/** 从存档恢复当前排列及所有派生数据。 */
void loadSolution(const Solution &s) {
    memcpy(path, s.a, sizeof(int) * (n + 2));
    cur = s.v;
    refresh(1, n + 1);
}

/** 构造满足时间窗的拓扑序，在饱和截止区间内选择优先级最高的任务。 */
void construct(int mode) {
    int degree[N], histogram[N] = {};
    bool used[N] = {};
    double priority[N];

    for (int u = 1; u <= n; ++u) {
        degree[u] = int(pred[u].size());
        ++histogram[highPos[u]];
        priority[u] = log((outLen[u] + 1.0) / price[u]);
        if (mode >= 4)
            priority[u] += (rng.real() - 0.5) * (0.2 + mode % 5);
    }

    if (mode % 3 == 1) {
        for (int k = n - 1; k >= 0; --k) {
            int u = topo[k];
            for (int v : succ[u])
                priority[u] = min(priority[u], priority[v] + 0.45);
        }
    }

    trial[0] = trial[n + 1] = 0;
    for (int i = 1; i <= n; ++i) {
        int sum = 0, limit = n;
        for (int j = i; j <= n; ++j) {
            sum += histogram[j];
            if (sum == j - i + 1) {
                limit = j;
                break;
            }
        }

        int selected = 0;
        double bestKey = INF;
        int last = trial[i - 1];
        for (int u = 1; u <= n; ++u) {
            if (used[u] || degree[u] || lowPos[u] > i ||
                highPos[u] > limit) continue;

            double key = priority[u];
            if (mode == 2)
                key = highPos[u] + priority[u] * 0.001;
            else if (mode == 3)
                key += 2.0 * highPos[u] / n;
            else if (mode >= 5) {
                Edge e = edgeVal[last][u];
                double bonus = e.g * 0.00001 - e.e * 0.001;
                key -= bonus * (0.4 + (mode % 6) * 0.8);
            }
            if (key < bestKey) {
                bestKey = key;
                selected = u;
            }
        }

        if (!selected) return;
        trial[i] = selected;
        used[selected] = true;
        --histogram[highPos[selected]];
        for (int v : succ[selected]) --degree[v];
    }
    remember(trial, evaluate(trial));
}

int dfsDegree[N];
bool dfsUsed[N];
unsigned dfsCalls;
bool dfsStopped;

/** 小规模实例枚举全部合法拓扑排列，并用费用下界提前剪枝。 */
void exactDfs(int depth, i64 length, Value v) {
    if ((++dfsCalls & 16383u) == 0 && elapsed() >= deadline) {
        dfsStopped = true;
        return;
    }
    if (depth > n) {
        remember(trial, v);
        return;
    }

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
        if (forced && u != forced) continue;

        Value nv = v;
        nv.c += length * price[u];
        if (nv.c > budget) continue;
        Edge e = edgeVal[trial[depth - 1]][u];
        nv.g += e.g;
        nv.e += e.e;

        trial[depth] = u;
        dfsUsed[u] = true;
        for (int vtx : succ[u]) --dfsDegree[vtx];
        exactDfs(depth + 1, length + outLen[u], nv);
        for (int vtx : succ[u]) ++dfsDegree[vtx];
        dfsUsed[u] = false;
        if (dfsStopped) return;
    }
}

/** 精确计算区间 [l,u)、[u,v)、[v,r) 逆序交换后的变化。 */
inline Delta exchangeDelta(int l, int u, int v, int r) {
    i64 oa = prefO[u - 1] - prefO[l - 1];
    i64 pa = prefP[u - 1] - prefP[l - 1];
    i64 ob = prefO[r - 1] - prefO[u - 1];
    i64 pb = prefP[r - 1] - prefP[u - 1];

    i64 dc = ob * pa - oa * pb;
    Edge d;

    if (u == v) {
        // 两个相邻块交换，只改变三个接缝。
        d = edgeVal[path[l - 1]][path[u]]
          + edgeVal[path[r - 1]][path[l]]
          + edgeVal[path[u - 1]][path[r]]
          - edgeVal[path[l - 1]][path[l]]
          - edgeVal[path[u - 1]][path[u]]
          - edgeVal[path[r - 1]][path[r]];
    } else {
        i64 oc = prefO[r - 1] - prefO[v - 1];
        i64 pc = prefP[r - 1] - prefP[v - 1];
        dc += oc * pb - ob * pc;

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

/** 判断左侧块向右移动是否跨越后继或超过最晚位置。 */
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

/** 判断右侧块向左移动是否跨越前驱或早于最早位置。 */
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

/** 检查三块交换中全部受影响任务的时间窗和跨块先后边。 */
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

/** 将三个区间按 C、B、A 的顺序写入目标排列。 */
inline void writeExchange(int *dst, int l, int u, int v, int r) {
    int c = r - v, b = v - u;
    memcpy(dst + l, path + v, sizeof(int) * c);
    if (b) memcpy(dst + l + c, path + u, sizeof(int) * b);
    memcpy(dst + l + c + b, path + l, sizeof(int) * (u - l));
}

/** 使用精确对数收益和动态超预算罚项进行退火判定。 */
inline bool acceptDelta(Delta d) {
    double margin = temperature * expTable[rng.next() & 65535u];
    if (pureMode)
        return margin >= pureWeight * d.c;

    margin -= costWeight * d.c + riskWeight * d.e;
    if (cur.c > budget || cur.c + d.c > budget) {
        i64 oldExcess = max<i64>(0, cur.c - budget);
        i64 newExcess = max<i64>(0, cur.c + d.c - budget);
        margin -= excessWeight * (newExcess - oldExcess);
    }

    if (!d.g) return margin >= 0;
    if (cur.g > 0 && cur.g + d.g > 0) {
        double x = double(d.g) / cur.g;
        // 对数切线给出上界，可快速拒绝绝大部分坏移动。
        if (margin + scale * x < 0) return false;
        if (abs(x) < 0.015) {
            double correction = x * x *
                (-0.5 + x * (1.0 / 3 + x * (-0.25 + x * 0.2)));
            return margin + scale * (x + correction) >= 0;
        }
        return margin + scale * log1p(x) >= 0;
    }

    return margin + scale *
        log(max(1e-12, double(cur.g + d.g)) /
            max(1e-12, double(cur.g))) >= 0;
}

/** 提交已通过检查的区间修改并更新最优存档。 */
inline void commit(int l, int r, Delta d) {
    memcpy(path + l, work + l, sizeof(int) * (r - l));
    refresh(l, r);
    cur.c += d.c;
    cur.g += d.g;
    cur.e += d.e;
    remember(path, cur);
}

/** 在廉价的边界检查和退火判定后验证交换的完整合法性。 */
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

/** 对短块给予较高概率，同时保留长块迁移机会。 */
inline int randomBlock(int maximum) {
    if (maximum <= 1) return 1;
    unsigned t = rng.next() & 255u;
    if (t < 132) return 1;
    if (t < 179) return 2;
    int cap = t < 218 ? 4 : t < 245 ? 9 : 35;
    return 1 + rng(min(cap, maximum));
}

/** 从一个可移动任务出发，生成定向插入或两端块交换。 */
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

    unsigned kind = rng.next() & 255u;
    if (kind < 50) {
        len = 1;
        other = 1;
    } else if (kind < 99) {
        other = (rng.next() & 1) ? len : randomBlock(cap);
    }
    if (other >= cap) other = 0;

    // 调整长块的可移动范围，内部边无需检查。
    if (len > 1) {
        for (int j = 1; j < len; ++j) {
            int p = x - D * j;
            cap = min(cap, D == 1 ? slackR[p] : slackL[p]);
            if (cap <= 0) return false;
        }
        if (other >= cap) other = 0;
    }

    unsigned range = rng.next() & 255u;
    if (range < 38) cap = min(cap, 5);
    else if (range < 85) cap = min(cap, 19);
    else if (range < 112) cap = min(cap, 65);
    if (other >= cap) other = 0;

    int distance = other + 1 + rng(cap - other);

    // 遇到不能整体平移的任务时，缩短插入距离。
    if (!other && restrictedWindows) {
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

/** 主动连接高质量候选边，并随机决定保留两端的块长度。 */
inline bool guidedMove() {
    int a = 1 + rng(n);
    int u = path[a];
    int count = candidateCount[u];
    if (!count) return false;

    unsigned t = rng.next() & 255u;
    int k = t < 92 ? 5 : t < 191 ? 18 : 55;
    int v = candidates[u][rng(min(count, k))];
    int b = pos[v];
    if (a + 1 == b) return false;

    if (a < b) {
        if (rng.next() & 1) {
            int len = randomBlock(n + 1 - b);
            return attemptExchange(a + 1, b, b, b + len);
        } else {
            int len = randomBlock(a);
            return attemptExchange(a + 1 - len, a + 1, a + 1, b);
        }
    }

    int length = a - b + 1;
    if (length < 2) return false;
    int cut;
    if ((rng.next() & 3) == 0)
        cut = b + 1 + rng(length - 1);
    else if (rng.next() & 1)
        cut = b + randomBlock(length - 1);
    else
        cut = a + 1 - randomBlock(length - 1);

    return attemptExchange(b, cut, cut, a + 1);
}

int marked[N], markId;

/** 精确核算任意局部重排，并按新顺序检查其全部前驱。 */
inline bool arbitraryMove(int l, int r) {
    if (r - l <= 1) return false;
    ++markId;
    int newO = 0, oldO = 0;
    i64 dc = 0;
    Edge d{0, 0};
    int previous = path[l - 1];

    for (int i = l; i < r; ++i) {
        int u = work[i], v = path[i];
        if (i < lowPos[u] || i > highPos[u]) return false;

        for (int p : pred[u]) {
            if (pos[p] >= l && marked[p] != markId)
                return false;
        }
        marked[u] = markId;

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

/** 将受先后关系阻挡的任务一起推动，构造两个稳定子序列。 */
template<int D>
bool pushMove() {
    int u = active[rng(activeCount)];
    int x = pos[u];
    int room = D == 1 ? slackR[x] : slackL[x];
    if (!room) return false;

    int available = D == 1 ? n - x : x - 1;
    int stop = min(available, (rng.next() & 3) ? 28 : n);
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
            if constexpr (D == 1) {
                for (int p : pred[v])
                    if (marked[p] == markId) {
                        join = true;
                        break;
                    }
            } else {
                for (int p : succ[v])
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

/** 尝试短区间翻转或三个分散位置的循环置换。 */
inline bool irregularMove() {
    int x = pos[active[rng(activeCount)]];
    int width = min(n, 3 + rng((rng.next() & 3) ? 12 : 45));
    int l = max(1, min(n + 1 - width, x - rng(width)));
    int r = l + width;
    if (width < 3) return false;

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

/** 按几何温度表退火，并依据超预算频率调整惩罚系数。 */
void anneal(double until, double hot, double cold) {
    double begin = elapsed();
    if (until <= begin || !activeCount) return;

    double logRatio = log(cold / hot);
    double multiplier = 2.0;
    excessWeight = multiplier * costWeight;
    int above = 0, batches = 0;

    while (true) {
        double now = elapsed();
        if (now >= until) break;
        double fraction = (now - begin) / (until - begin);
        temperature = hot * exp(logRatio * fraction);

        for (int i = 0; i < 768; ++i) {
            unsigned t = rng.next() & 1023u;
            if (t < (pureMode ? 874u : 736u)) {
                if (rng.next() & 1) ordinaryMove<1>();
                else ordinaryMove<-1>();
            } else if (!pureMode && t < 941) {
                guidedMove();
            } else if (t < 1000) {
                if (rng.next() & 1) pushMove<1>();
                else pushMove<-1>();
            } else {
                irregularMove();
            }
            if ((i & 31) == 0) above += cur.c > budget;
        }

        if (pureMode && best.exists) return;
        if (++batches == 4) {
            if (!pureMode) {
                if (above > 50) multiplier *= 1.32;
                else if (above > 25) multiplier *= 1.10;
                else if (above < 4) multiplier *= 0.84;
                else if (above < 12) multiplier *= 0.96;

                multiplier = clamp(multiplier, 0.15, 30000.0);
                double finishPressure = 1.0;
                if (fraction > 0.85)
                    finishPressure += 30.0 * (fraction - 0.85);
                excessWeight = costWeight * multiplier * finishPressure;
            }
            above = batches = 0;
        }
    }
}

/** 以当前收益处的切线构造可加的局部目标。 */
void setLinearWeights(double extraCost) {
    if (pureMode) {
        linearGain = linearRisk = 0;
        linearCost = pureWeight;
    } else {
        linearGain = scale / max(1, cur.g);
        linearRisk = riskWeight;
        linearCost = costWeight * extraCost;
    }
}

/** 计算区间修改在局部线性目标下的改善量。 */
inline double linearDelta(Delta d) {
    return d.g * linearGain - d.e * linearRisk - d.c * linearCost;
}

/** 对精修得到的完整排列重新精确评分，保留有价值的候选。 */
bool adoptTrial() {
    if (!validOrder(trial)) return false;
    Value v = evaluate(trial);
    remember(trial, v);

    bool take;
    if (pureMode) {
        take = v.c < cur.c;
    } else if (v.c <= budget) {
        take = cur.c > budget || objective(v) > objective(cur) + 1e-12;
    } else {
        take = false;
    }

    if (take) {
        memcpy(path, trial, sizeof(int) * (n + 2));
        cur = v;
        refresh(1, n + 1);
    }
    return take;
}

short maxRight[N][N], minLeft[N][N];
short minSlackLeft[N][N], minSlackRight[N][N];

/** 预处理所有连续块的可交换边界及区间最小位置余量。 */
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
Choice takeMove[N];

/** 枚举三切口和四切口操作，用区间动态规划组合互不干扰的改善。 */
bool intervalDescent(int width, double until, double penalty) {
    if (elapsed() >= until) return false;
    setLinearWeights(penalty);
    buildMoveTables();

    suffixDP[n] = suffixDP[n + 1] = suffixDP[n + 2] = 0;
    takeMove[n] = {};
    int first = n;
    int checks = 0;

    for (int l = n - 1; l >= 1; --l) {
        if ((l & 3) == 0 && elapsed() >= until) break;
        double bestHere = suffixDP[l + 1];
        Choice chosen{};

        // 枚举全部合法的相邻块旋转。
        for (int u = l + 1; u <= n; ++u) {
            int limit = maxRight[l][u];
            for (int r = u + 1; r <= limit; ++r) {
                if (minLeft[u][r] > l) continue;
                Delta d = exchangeDelta(l, u, u, r);
                double gain = linearDelta(d);
                if (gain <= 1e-11) continue;

                if (!pureMode && cur.c + d.c > budget) {
                    double over = double(cur.c + d.c - budget);
                    gain -= over * costWeight * 8;
                }
                double s = gain + suffixDP[r + 1];
                if (s > bestHere + 1e-11) {
                    bestHere = s;
                    chosen = {u, u, r};
                }
            }
        }

        // 两端块交换，中间块只需检查平移余量。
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

                    Delta d = exchangeDelta(l, u, v, r);
                    double gain = linearDelta(d);
                    if (gain <= 1e-11) continue;
                    if (!pureMode && cur.c + d.c > budget) {
                        gain -= double(cur.c + d.c - budget)
                              * costWeight * 8;
                    }
                    double s = gain + suffixDP[r + 1];
                    if (s > bestHere + 1e-11) {
                        bestHere = s;
                        chosen = {u, v, r};
                    }
                }
                if ((++checks & 16383) == 0 && elapsed() >= until)
                    break;
            }
        }

        suffixDP[l] = bestHere;
        takeMove[l] = chosen;
        first = l;
    }

    if (first >= n || suffixDP[first] <= 1e-11) return false;

    memcpy(trial, path, sizeof(int) * (n + 2));
    int l = first;
    while (l < n) {
        Choice c = takeMove[l];
        if (!c.r) {
            ++l;
            continue;
        }
        writeExchange(trial, l, c.u, c.v, c.r);
        l = c.r + 1;
    }

    if (adoptTrial()) return true;

    // 多个独立改善合并后可能超预算，回退到最佳单次可行操作。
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

Block blocks[N];
int blockOf[N];
int blockOut[N], blockLen[N];

constexpr int MAX_STATES =
    N * (1 << (MAXW - 1)) * (2 * MAXW);

static double bandValue[MAX_STATES];
static int bandParent[MAX_STATES];

/** 将当前排列划分成连续块，并汇总块的位置、成本和依赖信息。 */
int makeBlocks(int width, int grouping) {
    int m = 0;
    int l = 1;
    blockOut[0] = blockLen[0] = 0;

    while (l <= n) {
        int len = 1;
        if (grouping && l < n) {
            int cap = min(n - l + 1, grouping);
            while (len < cap) {
                Edge e = edgeVal[path[l + len - 1]][path[l + len]];
                double strength = e.g * 0.00001 - e.e * 0.001;
                double chance = clamp(0.37 + 0.29 * strength, 0.12, 0.78);
                if (rng.real() >= chance) break;
                ++len;
            }
        }

        int r = l + len;
        Block b{};
        b.l = l;
        b.r = r;
        b.len = len;
        b.first = path[l];
        b.last = path[r - 1];
        b.out = prefO[r - 1] - prefO[l - 1];
        b.p = prefP[r - 1] - prefP[l - 1];
        b.earliest = 1;
        b.latest = n + 1 - len;

        for (int i = l; i < r; ++i) {
            int u = path[i];
            blockOf[u] = m;
            b.earliest = max(b.earliest, lowPos[u] - (i - l));
            b.latest = min(b.latest, highPos[u] - (i - l));
        }
        blocks[m] = b;
        blockOut[m + 1] = blockOut[m] + b.out;
        blockLen[m + 1] = blockLen[m] + b.len;
        ++m;
        l = r;
    }

    for (int y = 0; y < m; ++y) {
        unsigned need = 0;
        for (int j = blocks[y].l; j < blocks[y].r; ++j) {
            for (int u : pred[path[j]]) {
                int distance = y - blockOf[u];
                if (distance > 0 && distance < width)
                    need |= 1u << (width - 1 - distance);
            }
        }
        blocks[y].need = need;
    }
    return m;
}

struct Transition {
    int target;
    int first;
    double cost;
};

/** 在最早未选块后保留有限前沿，精确优化该邻域中的线性化目标。 */
bool bandOptimize(int width, int grouping, double until,
                  double penalty) {
    if (elapsed() >= until) return false;
    width = min(width, min(MAXW, n));
    if (width < 2) return false;

    setLinearWeights(penalty);
    int m = makeBlocks(width, grouping);
    if (m < 2) return false;

    int masks = 1 << (width - 1);
    int stride = 2 * width;
    int row = masks * stride;
    int states = (m + 1) * row;

    fill(bandValue, bandValue + states, NEG);
    bandValue[width - 1] = 0;
    bandParent[width - 1] = -1;

    // 状态 (t,mask,last) 中 t 是最早未执行块。
    // mask 表示 t 后 width-1 个块中已执行的块。
    for (int t = 0; t < m; ++t) {
        if ((t & 7) == 0 && elapsed() >= until) return false;

        int available = min(width, m - t);
        int maxMask = 1 << (available - 1);
        unsigned all = (1u << available) - 1;

        for (int mask = 0; mask < maxMask; ++mask) {
            int base = t * row + mask * stride;
            int earliestLast = max(0, width - t - 1);
            int endLast = width + available;

            bool reachable = false;
            for (int z = earliestLast; z < endLast; ++z) {
                if (bandValue[base + z] > NEG / 2) {
                    reachable = true;
                    break;
                }
            }
            if (!reachable) continue;

            int usedLen = blockLen[t];
            int usedOut = blockOut[t];
            unsigned bits = unsigned(mask);
            while (bits) {
                int j = __builtin_ctz(bits);
                bits &= bits - 1;
                const Block &b = blocks[t + j + 1];
                usedLen += b.len;
                usedOut += b.out;
            }

            int start = usedLen + 1;
            unsigned pending = all ^ (unsigned(mask) << 1);
            unsigned choices = pending;
            Transition trans[MAXW];
            int count = 0;

            while (choices) {
                int d = __builtin_ctz(choices);
                choices &= choices - 1;
                int y = t + d;
                const Block &b = blocks[y];

                if (start < b.earliest || start > b.latest) continue;
                if ((b.need >> (width - 1 - d)) & pending)
                    continue;

                int nt, nm;
                if (d == 0) {
                    int step = 1 + __builtin_ctz(~unsigned(mask));
                    nt = t + step;
                    nm = mask >> step;
                } else {
                    nt = t;
                    nm = mask | (1 << (d - 1));
                }

                int lastCode = y - nt + width;
                int target = nt * row + nm * stride + lastCode;
                trans[count++] = {
                    target, b.first, -linearCost * double(usedOut) * b.p
                };
            }

            if (!count) continue;

            for (int z = earliestLast; z < endLast; ++z) {
                int id = base + z;
                double before = bandValue[id];
                if (before < NEG / 2) continue;

                int last = t - width + z;
                int from = last < 0 ? 0 : blocks[last].last;

                for (int j = 0; j < count; ++j) {
                    const Transition &tr = trans[j];
                    Edge e = edgeVal[from][tr.first];
                    double score = before + tr.cost
                                 + linearGain * e.g - linearRisk * e.e;
                    if (score > bandValue[tr.target] + 1e-13) {
                        bandValue[tr.target] = score;
                        bandParent[tr.target] = id;
                    }
                }
            }
        }
    }

    int finalState = -1;
    double finalValue = NEG;
    for (int z = 0; z < width; ++z) {
        int id = m * row + z;
        if (bandValue[id] > finalValue) {
            finalValue = bandValue[id];
            finalState = id;
        }
    }
    if (finalState < 0) return false;

    int end = n + 1, state = finalState;
    trial[0] = trial[n + 1] = 0;
    for (int k = 0; k < m; ++k) {
        int t = state / row;
        int z = state % stride;
        int y = t - width + z;
        if (y < 0 || y >= m) return false;

        const Block &b = blocks[y];
        end -= b.len;
        if (end < 1) return false;
        memcpy(trial + end, path + b.l, sizeof(int) * b.len);
        state = bandParent[state];
        if (state < 0 && k + 1 < m) return false;
    }
    if (end != 1) return false;
    return adoptTrial();
}

/** 优先搜索满足预算的排列，交替使用费用退火和精确邻域优化。 */
void seekFeasibility() {
    pureMode = true;
    int round = 0;
    while (!best.exists && elapsed() < deadline) {
        loadSolution(cheapest);
        double now = elapsed();
        int width = round == 0 ? 5 : 8 + rng(6);

        intervalDescent(width, min(deadline, now + 100.0), 1.0);
        if (best.exists || elapsed() >= deadline) break;

        loadSolution(cheapest);
        int w = (round % 3 == 0 ? 8 : 9);
        bandOptimize(w, round % 2 ? 5 : 0,
                     min(deadline, elapsed() + 125.0), 1.0);
        if (best.exists || elapsed() >= deadline) break;

        loadSolution(cheapest);
        double duration = min(550.0, 100.0 + round * 53.0);
        double hot = (round % 3 == 0 ? 2.5 : round % 3 == 1 ? 0.6 : 6.0);
        anneal(min(deadline, elapsed() + duration), hot, 0.004);
        ++round;
    }
}

/** 根据预算余量选择局部优化时对费用的额外权重。 */
double choosePenalty(int round) {
    if (round % 3 == 0) return 1.0;
    double slack = double(budget - best.v.c) / budget;
    if (slack > 0.025) return 1.0;
    if (slack > 0.002) return 1.0 + rng.real() * 0.6;
    if (round % 3 == 1) return 1.5 + 2.5 * rng.real();
    return 1.0 + 15.0 * rng.real();
}

/** 从最优存档反复升温搜索，并穿插两类动态规划精修。 */
void optimizeScore() {
    pureMode = false;
    double origin = elapsed();
    double total = deadline - origin;
    if (total <= 0 || !activeCount) return;

    loadSolution(best);
    double firstFraction = n >= 200 ? 0.31 : 0.23;
    anneal(min(deadline, origin + firstFraction * total),
           edgeSigma * 0.57, edgeSigma * 0.046);

    int round = 0;
    int stagnant = 0;

    while (elapsed() < deadline) {
        double before = best.score;
        double left = deadline - elapsed();
        if (left <= 1.0) break;

        loadSolution(best);
        int width = n < 100 ? 16 + rng(22) : 6 + rng(8);
        double polishTime = min(left * 0.37,
                                max(18.0, total * 0.047));
        double penalty = choosePenalty(round);

        bool improved = intervalDescent(
            width, min(deadline, elapsed() + polishTime), penalty);

        if (improved && elapsed() + 8 < deadline) {
            loadSolution(best);
            intervalDescent(5, min(deadline, elapsed() + polishTime * 0.65),
                            1.0);
        }

        left = deadline - elapsed();
        if (left <= 1.0) break;

        if (left > 10.0) {
            loadSolution(best);
            int w = 8 + (round % 3 != 0);
            if (n <= 160 || (stagnant >= 2 && round % 4 == 0))
                w = 10;

            int grouping = round % 3 == 0 ? 0 : 3 + rng(6);
            double dpTime = min(left * 0.39, max(22.0, total * 0.055));

            bandOptimize(w, grouping,
                         min(deadline, elapsed() + dpTime),
                         choosePenalty(round + 1));
        }

        left = deadline - elapsed();
        if (left <= 1.0) break;

        loadSolution(best);
        double duration = total * (0.075 + 0.055 * rng.real());
        if (n < 100) duration *= 0.62;
        duration = max(8.0, duration);
        if (left < duration * 1.55) duration = left;

        double hot = 0.18 + 0.20 * rng.real();
        if (round % 5 == 3 || stagnant >= 3)
            hot = 0.39 + 0.23 * rng.real();
        if (duration >= left - 0.1) hot = min(hot, 0.23);

        double cold = 0.026 + 0.040 * rng.real();
        anneal(min(deadline, elapsed() + duration),
               edgeSigma * hot, edgeSigma * cold);

        if (best.score > before + 1e-8)
            stagnant = 0;
        else
            ++stagnant;
        ++round;
    }
}

/** 按统一的启动计时预算执行构造、可行性搜索和分数优化。 */
int main() {
    startTime = Clock::now();
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    deadline = max(1.0, double(SEARCH_MS) - 9.0);
    readInput();

    rng.state ^= u64(n) * 0x9e3779b97f4a7c15ULL;
    rng.state ^= u64(budget) * 0xbf58476d1ce4e5b9ULL;
    rng.state ^= u64(quality) << 19;
    if (!rng.state) rng.state = 1;

    buildGraph();
    tightenWindows();
    prepareObjective();

    construct(0);
    construct(2);

    int seedCount = n >= 300 ? 15 : 28;
    for (int mode = 1; mode <= seedCount; ++mode) {
        if (mode == 2) continue;
        if (elapsed() >= deadline) break;
        construct(mode);
    }

    if (n <= 10 && elapsed() < deadline) {
        trial[0] = trial[n + 1] = 0;
        for (int u = 1; u <= n; ++u)
            dfsDegree[u] = int(pred[u].size());
        exactDfs(1, 0, {fixedCost, quality, 0});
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