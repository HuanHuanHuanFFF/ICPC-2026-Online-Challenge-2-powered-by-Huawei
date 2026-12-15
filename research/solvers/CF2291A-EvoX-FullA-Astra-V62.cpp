/*
CF2291A - Multi-Agent Collaboration Routing
GNU C++23

算法说明

1. 可行性构造
   沿拓扑序传播所有祖先带来的最早执行位置限制，反向传播所有后代
   带来的最晚执行位置限制。收紧以后，每条依赖边的两个端点都有
   严格递增的释放时间和截止时间。
   此时按最早截止时间优先调度，可以同时满足时间窗和拓扑约束。
   再利用区间匹配的交替环收紧时间窗，识别固定位置。

2. 费用优化
   将费用拆为固定部分和所有有序任务对的贡献
       C = sum(p[i]*L0 + q[i]*O[i]) + sum_{i before j} O[i]*p[j]。
   对两个连续块 A、B，交换产生的费用变化为
       O(B)*P(A) - O(A)*P(B)。
   利用前缀和可以常数时间计算块交换、搬移的费用变化。

3. 目标函数
   由于分母 U 对所有排列相同，优化目标的对数即可
       log(Q+G) - C/B - 0.002*E。
   收益和风险均保存为千分整数，费用使用 64 位整数。
   搜索时对超预算部分施加动态惩罚，独立保存最优合法解。

4. 搜索
   使用多种带截止时间保护的贪心构造作为初始解。
   若尚未满足预算，先运行专门的费用优化。
   随后进行多轮自适应温度模拟退火，混合单点交换、连续块搬移、
   双块交换、区间反转以及优质有向边引导的三切和四切重连。

5. 大邻域优化
   使用有限位移的滑动窗口动态规划。状态记录窗口内已执行的任务
   集合和上一个任务。已选集合决定当前累计输出长度，因此可以
   精确计算费用增量，并计算新增的相邻收益及风险。
   动态规划还支持固定部分位置、只重排抽样任务，以及连续块重排。
   使用当前目标函数的局部线性化进行规划，完成后重新评价真实目标。

6. 时间与内存
   从程序启动开始计时，读入时间包含在 SEARCH_MS 内。
   最大动态规划回溯表约 26 MiB，整体内存低于 256 MiB。
   本程序是限时启发式求解器。极端紧预算实例不能保证在有限时间
   内找到合法解，此时保留已找到的最低费用排列。
   代码按题目要求独立编写，未通过外部工具编译或实测。
*/

#pragma GCC optimize("O3")

#include <bits/stdc++.h>
using namespace std;

#ifndef SEARCH_MS
#define SEARCH_MS 4500
#endif

using i64 = long long;
using u64 = uint64_t;
using Clock = chrono::steady_clock;

static const auto programStart = Clock::now();

constexpr int N = 512;
constexpr int MAX_D = 7;
constexpr int MAX_W = 2 * MAX_D;
constexpr int MAX_MASKS = 3432;
constexpr int MAX_STATES = MAX_MASKS * (MAX_W + 1);
constexpr int CANDIDATES = 40;
constexpr double NEG = -1e100;
constexpr double RISK_SCALE = 0.000002;

const double TIME_LIMIT = max(0.0, double(SEARCH_MS) - 7.0);

using Order = array<int, N>;

/** 返回从程序启动到现在经过的毫秒数。 */
static inline double elapsed() {
    return chrono::duration<double, milli>(
        Clock::now() - programStart
    ).count();
}

struct FastInput {
    static constexpr int BUFFER = 1 << 16;
    unsigned char data[BUFFER];
    int at = 0, size = 0;

    /** 从标准输入缓冲区读取一个字节。 */
    inline int get() {
        if (at >= size) {
            size = int(fread(data, 1, BUFFER, stdin));
            at = 0;
            if (!size) return -1;
        }
        return data[at++];
    }

    /** 跳过空白并读取非负整数。 */
    inline i64 integer() {
        int c = get();
        while (c >= 0 && c <= 32) c = get();
        i64 value = 0;
        while (c >= '0' && c <= '9') {
            value = value * 10 + c - '0';
            c = get();
        }
        return value;
    }

    /** 精确读取最多三位小数的非负数并放大一千倍。 */
    inline int milli() {
        int c = get();
        while (c >= 0 && c <= 32) c = get();
        int whole = 0;
        while (c >= '0' && c <= '9') {
            whole = whole * 10 + c - '0';
            c = get();
        }
        int fraction = 0;
        int factor = 100;
        if (c == '.') {
            c = get();
            while (c >= '0' && c <= '9') {
                if (factor) fraction += (c - '0') * factor;
                factor /= 10;
                c = get();
            }
        }
        return whole * 1000 + fraction;
    }
};

struct Random {
    u64 state = 0x9e3779b97f4a7c15ULL;

    /** 使用 xorshift64* 生成随机的 32 位整数。 */
    inline uint32_t next() {
        u64 x = state;
        x ^= x >> 12;
        x ^= x << 25;
        x ^= x >> 27;
        state = x;
        return uint32_t((x * 2685821657736338717ULL) >> 32);
    }

    /** 通过乘法高位映射到半开区间 [0,bound)。 */
    inline int below(int bound) {
        return int((u64(next()) * uint32_t(bound)) >> 32);
    }

    /** 在闭区间 [lo,hi] 中均匀取样。 */
    inline int between(int lo, int hi) {
        return lo + below(hi - lo + 1);
    }

    /** 生成开区间内的均匀随机实数。 */
    inline double real() {
        return (double(next()) + 0.5) * (1.0 / 4294967296.0);
    }
};

struct Edge {
    int gain = 0, risk = 0;

    /** 分量相加，得到多条有向边的总贡献。 */
    inline Edge operator+(const Edge &other) const {
        return {gain + other.gain, risk + other.risk};
    }

    /** 分量相减，计算替换有向边产生的变化。 */
    inline Edge operator-(const Edge &other) const {
        return {gain - other.gain, risk - other.risk};
    }

    /** 将一条有向边的贡献累加到当前值。 */
    inline Edge &operator+=(const Edge &other) {
        gain += other.gain;
        risk += other.risk;
        return *this;
    }
};

static FastInput input;
static Random rng;

static int n, initialLength;
static i64 budget, baseCost;
static double inverseBudget;
static int quality;

static int outputLength[N], inputPrice[N];
static int lowerBoundPos[N], upperBoundPos[N];

static Edge edgeValue[N][N];

static vector<int> predecessors[N], successors[N];
static vector<int> topo;
static bitset<N> ancestors[N], descendants[N];

static vector<int> flexible;
static int freeRank[N], freePosition[N];
static bool hasPrecedence, unrestrictedWindows;

static Order route, bestRoute, cheapestRoute;
static int positionOf[N];
static int prefixOutput[N], prefixPrice[N];

static int leftRoom[N], rightRoom[N];
static int blockLeft[N / 16 + 2], blockRight[N / 16 + 2];

static i64 currentCost;
static int currentGain, currentRisk;
static i64 lowestCost = LLONG_MAX;
static double lowestCostValue = NEG;
static double bestValue = NEG;
static bool hasFeasible = false;

static double negativeLog[65536];

static double temperature;
static double penalty;
static bool pureCostMode, hardBudget, measureMove;
static int measuredMoves, acceptedMoves;

static double estimatedMass;
static double edgeDeviation = 10000.0;

struct CandidateList {
    int count = 0;
    int id[CANDIDATES];

    /** 偏向排名靠前的邻居，同时保留较低排名的取样机会。 */
    inline int pick() const {
        if (!count) return 0;
        int rank;
        if ((rng.next() & 3U) == 0) {
            rank = rng.below(min(count, 4));
        } else {
            rank = rng.below(1 + rng.below(count));
        }
        return id[rank];
    }
};

static CandidateList outgoing[2][N], incoming[2][N];
static float approximateEdge[N][N];

/** 读取完整实例，预计算费用中与排列无关的部分。 */
static void readInstance() {
    n = int(input.integer());
    initialLength = int(input.integer());
    budget = input.integer();
    inverseBudget = 1.0 / double(budget);

    quality = 0;
    baseCost = 0;

    for (int x = 1; x <= n; ++x) {
        quality += input.milli();
        outputLength[x] = int(input.integer());
        inputPrice[x] = int(input.integer());
        int outputPrice = int(input.integer());

        baseCost += i64(initialLength) * inputPrice[x]
                  + i64(outputLength[x]) * outputPrice;

        rng.state ^= u64(outputLength[x] + 1)
                   * u64(100003 + inputPrice[x])
                   * u64(x + 1031);
        rng.next();
    }

    for (int i = 1; i <= n; ++i)
        for (int j = 1; j <= n; ++j)
            edgeValue[i][j].gain = input.milli();

    for (int i = 1; i <= n; ++i)
        for (int j = 1; j <= n; ++j)
            edgeValue[i][j].risk = input.milli();

    int m = int(input.integer());
    hasPrecedence = m != 0;
    for (int i = 0; i < m; ++i) {
        int u = int(input.integer());
        int v = int(input.integer());
        successors[u].push_back(v);
        predecessors[v].push_back(u);
    }

    for (int x = 1; x <= n; ++x) {
        lowerBoundPos[x] = int(input.integer());
        upperBoundPos[x] = int(input.integer());
    }

    if (!rng.state) rng.state = 123456789ULL;

    estimatedMass = max(1000.0, quality + 72000.0 * (n - 1));

    for (int i = 0; i < 65536; ++i)
        negativeLog[i] = -log((i + 0.5) / 65536.0);
}

/** 计算拓扑序和传递闭包，删除可由其他路径推出的冗余依赖。 */
static void buildPrecedence() {
    int degree[N] = {};
    for (int x = 1; x <= n; ++x) {
        degree[x] = int(predecessors[x].size());
        if (!degree[x]) topo.push_back(x);
    }

    for (int at = 0; at < int(topo.size()); ++at) {
        int x = topo[at];
        for (int y : successors[x]) {
            ancestors[y] |= ancestors[x];
            ancestors[y].set(x);
            if (--degree[y] == 0) topo.push_back(y);
        }
    }

    for (int t = n - 1; t >= 0; --t) {
        int x = topo[t];
        for (int y : successors[x]) {
            descendants[x] |= descendants[y];
            descendants[x].set(y);
        }
    }

    for (int x = 1; x <= n; ++x) predecessors[x].clear();

    for (int x = 1; x <= n; ++x) {
        vector<int> reduced;
        for (int y : successors[x]) {
            if ((descendants[x] & ancestors[y]).none()) {
                reduced.push_back(y);
                predecessors[y].push_back(x);
            }
        }
        successors[x].swap(reduced);
    }
}

/** 将祖先和后代分别按最早可用时间排序，推导更紧的位置界。 */
static void propagateBounds() {
    int values[N];

    for (int x : topo) {
        int count = 0;
        for (int y = 1; y <= n; ++y)
            if (ancestors[x][y])
                values[count++] = lowerBoundPos[y];

        sort(values, values + count);

        int last = 0;
        for (int i = 0; i < count; ++i)
            last = max(last + 1, values[i]);

        lowerBoundPos[x] = max(lowerBoundPos[x], last + 1);
    }

    for (int t = n - 1; t >= 0; --t) {
        int x = topo[t];
        int count = 0;
        for (int y = 1; y <= n; ++y)
            if (descendants[x][y])
                values[count++] = n + 1 - upperBoundPos[y];

        sort(values, values + count);

        int last = 0;
        for (int i = 0; i < count; ++i)
            last = max(last + 1, values[i]);

        upperBoundPos[x] = min(upperBoundPos[x], n - last);
    }
}

/** 在收紧后的区间上执行最早截止时间优先的可行调度。 */
static Order earliestDeadlineOrder() {
    Order result{};
    bool used[N] = {};

    for (int t = 1; t <= n; ++t) {
        int chosen = 0;

        for (int x = 1; x <= n; ++x) {
            if (used[x] || lowerBoundPos[x] > t) continue;

            if (!chosen ||
                upperBoundPos[x] < upperBoundPos[chosen] ||
                (upperBoundPos[x] == upperBoundPos[chosen] &&
                 i64(outputLength[x]) * inputPrice[chosen] <
                 i64(outputLength[chosen]) * inputPrice[x])) {
                chosen = x;
            }
        }

        result[t] = chosen;
        used[chosen] = true;
    }

    return result;
}

/** 利用一个完整匹配的交替环可达性，去除不可能使用的区间端点。 */
static bool tightenByMatching(const Order &matching) {
    static bitset<N> reach[N];

    for (int i = 1; i <= n; ++i) {
        reach[i].reset();
        int x = matching[i];
        for (int j = lowerBoundPos[x]; j <= upperBoundPos[x]; ++j)
            reach[i].set(j);
    }

    for (int k = 1; k <= n; ++k)
        for (int i = 1; i <= n; ++i)
            if (reach[i][k]) reach[i] |= reach[k];

    bool changed = false;

    for (int i = 1; i <= n; ++i) {
        int x = matching[i];
        int lo = lowerBoundPos[x], hi = upperBoundPos[x];

        while (lo < i && !reach[lo][i]) ++lo;
        while (hi > i && !reach[hi][i]) --hi;

        if (lo != lowerBoundPos[x] || hi != upperBoundPos[x]) {
            lowerBoundPos[x] = lo;
            upperBoundPos[x] = hi;
            changed = true;
        }
    }

    return changed;
}

/** 交替执行依赖传播和匹配收紧，建立可动任务及可动位置索引。 */
static Order prepareConstraints() {
    buildPrecedence();

    for (int pass = 0; pass < 3; ++pass) {
        propagateBounds();
        Order matching = earliestDeadlineOrder();
        if (!tightenByMatching(matching)) break;
    }

    propagateBounds();
    Order initial = earliestDeadlineOrder();

    bool fixedSlot[N] = {};
    unrestrictedWindows = true;

    for (int x = 1; x <= n; ++x) {
        if (lowerBoundPos[x] == upperBoundPos[x])
            fixedSlot[lowerBoundPos[x]] = true;
        else
            flexible.push_back(x);

        if (lowerBoundPos[x] != 1 || upperBoundPos[x] != n)
            unrestrictedWindows = false;
    }

    for (int t = 1; t <= n; ++t) {
        freeRank[t] = freeRank[t - 1] + int(!fixedSlot[t]);
        if (!fixedSlot[t]) freePosition[freeRank[t]] = t;
    }

    return initial;
}

/** 返回与官方得分严格同序的对数目标值。 */
static inline double objective(i64 cost, int gain, int risk) {
    double mass = double(quality) + gain;
    return log(max(1e-30, mass))
         - double(cost) * inverseBudget
         - double(risk) * RISK_SCALE;
}

/** 分别保存最低费用解和真实目标最好的预算内解。 */
static inline void remember(const Order &order, i64 cost,
                            int gain, int risk) {
    double value = objective(cost, gain, risk);

    if (cost < lowestCost ||
        (cost == lowestCost && value > lowestCostValue)) {
        lowestCost = cost;
        lowestCostValue = value;
        cheapestRoute = order;
    }

    if (cost <= budget && (!hasFeasible || value > bestValue + 1e-14)) {
        hasFeasible = true;
        bestValue = value;
        bestRoute = order;
    }
}

/** 更新发生变化的连续位置内的逆排列、前缀和及区间余量。 */
static inline void rebuildRange(int first, int last) {
    int sumO = prefixOutput[first - 1];
    int sumP = prefixPrice[first - 1];

    for (int i = first; i <= last; ++i) {
        int x = route[i];
        positionOf[x] = i;

        sumO += outputLength[x];
        sumP += inputPrice[x];

        prefixOutput[i] = sumO;
        prefixPrice[i] = sumP;

        if (!unrestrictedWindows) {
            leftRoom[i] = i - lowerBoundPos[x];
            rightRoom[i] = upperBoundPos[x] - i;
        }
    }

    if (!unrestrictedWindows) {
        for (int b = first >> 4; b <= (last >> 4); ++b) {
            int low = N, high = N;
            int stop = min(n, 16 * b + 15);
            for (int i = max(1, 16 * b); i <= stop; ++i) {
                low = min(low, leftRoom[i]);
                high = min(high, rightRoom[i]);
            }
            blockLeft[b] = low;
            blockRight[b] = high;
        }
    }
}

/** 从完整排列重新计算全部费用、收益和风险，消除增量状态误差。 */
static void install(const Order &order) {
    route = order;
    route[0] = route[n + 1] = 0;
    prefixOutput[0] = prefixPrice[0] = 0;

    rebuildRange(1, n);

    currentCost = baseCost;
    currentGain = currentRisk = 0;

    for (int i = 1; i <= n; ++i) {
        int x = route[i];
        currentCost += i64(prefixOutput[i - 1]) * inputPrice[x];

        const Edge &e = edgeValue[route[i - 1]][x];
        currentGain += e.gain;
        currentRisk += e.risk;
    }

    remember(route, currentCost, currentGain, currentRisk);
}

/** 验证完整排列的唯一性、时间窗和全部直接依赖。 */
static bool validOrder(const Order &order) {
    int where[N] = {};

    for (int i = 1; i <= n; ++i) {
        int x = order[i];
        if (x < 1 || x > n || where[x]) return false;
        if (i < lowerBoundPos[x] || i > upperBoundPos[x]) return false;
        where[x] = i;
    }

    for (int x = 1; x <= n; ++x)
        for (int y : successors[x])
            if (where[x] >= where[y]) return false;

    return true;
}

/** 用最早饱和截止时间保护剩余可行性，并按不同费用和边权策略选点。 */
static Order greedyConstruct(int kind, bool reverseDirection) {
    Order result{};
    int release[N], deadline[N], degree[N];
    int deadlineCount[N] = {};
    bool used[N] = {};

    i64 remainingO = 0, remainingP = 0;

    for (int x = 1; x <= n; ++x) {
        release[x] = reverseDirection
                   ? n + 1 - upperBoundPos[x] : lowerBoundPos[x];
        deadline[x] = reverseDirection
                    ? n + 1 - lowerBoundPos[x] : upperBoundPos[x];

        degree[x] = reverseDirection
                  ? int(successors[x].size())
                  : int(predecessors[x].size());

        ++deadlineCount[deadline[x]];
        remainingO += outputLength[x];
        remainingP += inputPrice[x];
    }

    int previous = 0;
    double riskWeight = estimatedMass * RISK_SCALE;

    for (int t = 1; t <= n; ++t) {
        int cutoff = n, count = 0;
        for (int b = t; b <= n; ++b) {
            count += deadlineCount[b];
            if (count >= b - t + 1) {
                cutoff = b;
                break;
            }
        }

        int chosen = 0;
        double selectedValue = NEG;

        for (int x = 1; x <= n; ++x) {
            if (used[x] || degree[x] || release[x] > t ||
                deadline[x] > cutoff) continue;

            double sign = reverseDirection ? -1.0 : 1.0;

            double pairEffect =
                double(outputLength[x]) * remainingP
              - double(inputPrice[x]) * remainingO;

            double costEffect =
                -sign * pairEffect * estimatedMass * inverseBudget;

            double value;

            if (kind == 0) {
                value = -sign * double(outputLength[x]) / inputPrice[x];
            } else if (kind == 1) {
                value = costEffect;
            } else {
                const Edge &e = reverseDirection
                              ? edgeValue[x][previous]
                              : edgeValue[previous][x];

                double adjacency = e.gain - riskWeight * e.risk;

                double weight = kind == 2 ? 0.14 :
                                kind == 3 ? 0.45 :
                                kind == 4 ? 0.035 : 0.24;

                value = adjacency + weight * costEffect;

                if (kind == 5)
                    value += (rng.real() - 0.5) * 32000.0;

                value += 2500.0 / (deadline[x] - t + 1.0);
            }

            if (!chosen || value > selectedValue) {
                chosen = x;
                selectedValue = value;
            }
        }

        if (!chosen) return earliestDeadlineOrder();

        result[reverseDirection ? n + 1 - t : t] = chosen;
        used[chosen] = true;
        --deadlineCount[deadline[chosen]];

        remainingO -= outputLength[chosen];
        remainingP -= inputPrice[chosen];

        const auto &nextNodes = reverseDirection
                              ? predecessors[chosen]
                              : successors[chosen];

        for (int v : nextNodes) --degree[v];
        previous = chosen;
    }

    return result;
}

/** 构造原始边权与兼顾费用相容性的两套有向候选邻居表。 */
static void buildCandidates() {
    double maxOut[N], maxIn[N];
    fill(maxOut, maxOut + N, NEG);
    fill(maxIn, maxIn + N, NEG);

    double mass = estimatedMass;
    double weight = mass * RISK_SCALE;
    double sum = 0, sumSquare = 0;
    int count = 0;

    for (int x = 1; x <= n; ++x) {
        for (int y = 1; y <= n; ++y) {
            if (x == y) continue;

            double v = edgeValue[x][y].gain
                     - weight * edgeValue[x][y].risk;

            approximateEdge[x][y] = float(v);
            maxOut[x] = max(maxOut[x], v);
            maxIn[y] = max(maxIn[y], v);

            sum += v;
            sumSquare += v * v;
            ++count;
        }
    }

    if (count) {
        double mean = sum / count;
        edgeDeviation = max(1.0, sqrt(max(
            0.0, sumSquare / count - mean * mean
        )));
    }

    static vector<pair<double, int>> outList[2][N];
    static vector<pair<double, int>> inList[2][N];

    for (int x = 1; x <= n; ++x) {
        for (int y = 1; y <= n; ++y) {
            if (x == y) continue;
            if (lowerBoundPos[x] >= upperBoundPos[y]) continue;
            if (lowerBoundPos[y] > upperBoundPos[x] + 1) continue;
            if (ancestors[x][y]) continue;
            if ((descendants[x] & ancestors[y]).any()) continue;

            double raw = approximateEdge[x][y];

            i64 difference = llabs(
                i64(outputLength[x]) * inputPrice[y]
              - i64(outputLength[y]) * inputPrice[x]
            );

            double adjusted = raw
                - 0.30 * (maxOut[x] + maxIn[y])
                - 0.15 * mass * inverseBudget * n * double(difference);

            outList[0][x].emplace_back(raw, y);
            inList[0][y].emplace_back(raw, x);
            outList[1][x].emplace_back(adjusted, y);
            inList[1][y].emplace_back(adjusted, x);
        }
    }

    auto put = [](vector<pair<double, int>> &items, CandidateList &dest) {
        int size = min(CANDIDATES, int(items.size()));

        partial_sort(items.begin(), items.begin() + size, items.end(),
                     greater<pair<double, int>>());

        dest.count = size;
        for (int j = 0; j < size; ++j) dest.id[j] = items[j].second;

        vector<pair<double, int>>().swap(items);
    };

    for (int type = 0; type < 2; ++type) {
        for (int x = 1; x <= n; ++x) {
            put(outList[type][x], outgoing[type][x]);
            put(inList[type][x], incoming[type][x]);
        }
    }
}

/** 检查半开区间内所有任务整体平移后是否仍在各自时间窗内。 */
static inline bool fitsShift(int first, int last, int shift) {
    if (unrestrictedWindows || !shift || first >= last) return true;

    const int *room = shift < 0 ? leftRoom : rightRoom;
    const int *blocks = shift < 0 ? blockLeft : blockRight;
    int need = abs(shift);

    while (first < last && (first & 15)) {
        if (room[first++] < need) return false;
    }

    while (first + 16 <= last) {
        if (blocks[first >> 4] < need) return false;
        first += 16;
    }

    while (first < last) {
        if (room[first++] < need) return false;
    }

    return true;
}

/** 检查左块向右跨越后方区间时是否会越过自己的后继。 */
static inline bool clearForward(int first, int middle, int last) {
    if (!hasPrecedence) return true;

    for (int i = first; i < middle; ++i) {
        for (int y : successors[route[i]]) {
            int p = positionOf[y];
            if (p >= middle && p < last) return false;
        }
    }

    return true;
}

/** 检查右块向左跨越前方区间时是否会越过自己的前驱。 */
static inline bool clearBackward(int first, int middle, int last) {
    if (!hasPrecedence) return true;

    for (int i = middle; i < last; ++i) {
        for (int y : predecessors[route[i]]) {
            int p = positionOf[y];
            if (p >= first && p < middle) return false;
        }
    }

    return true;
}

/** 计算缩放后的对数得分变化，近零处使用高精度多项式。 */
static inline double scoreDifference(i64 costDelta, Edge change) {
    double oldMass = double(quality) + currentGain;
    double scale = max(1.0, oldMass);
    double newMass = oldMass + change.gain;

    double gainEffect = 0;

    if (change.gain) {
        if (oldMass > 0 && abs(double(change.gain)) < 0.02 * oldMass) {
            double z = change.gain / oldMass;
            gainEffect = change.gain *
                (1.0 + z * (-0.5 + z *
                (1.0 / 3.0 + z * (-0.25 + z * 0.2))));
        } else {
            gainEffect = scale * (
                log(max(1e-30, newMass))
              - log(max(1e-30, oldMass))
            );
        }
    }

    double effectiveCost = double(costDelta);

    if (!hardBudget) {
        i64 excessBefore = max<i64>(0, currentCost - budget);
        i64 excessAfter = max<i64>(0, currentCost + costDelta - budget);
        effectiveCost += penalty * double(excessAfter - excessBefore);
    }

    return gainEffect
         - scale * (effectiveCost * inverseBudget
                    + change.risk * RISK_SCALE);
}

/** 按当前退火温度决定是否接受合法移动，并收集温度反馈。 */
static inline bool acceptMove(i64 costDelta, Edge change) {
    if (hardBudget && currentCost + costDelta > budget) return false;

    double delta = pureCostMode
                 ? -double(costDelta)
                 : scoreDifference(costDelta, change);

    if (delta == 0.0)
        return temperature > 0 && ((rng.next() & 3U) != 0);

    if (measureMove) ++measuredMoves;

    bool take = delta > 0 ||
                (temperature > 0 &&
                 delta + temperature * negativeLog[rng.next() >> 16] > 0);

    if (take && measureMove) ++acceptedMoves;
    return take;
}

/** 在已完成的排列移动后同步增量指标并登记当前结果。 */
static inline void finishMove(int first, int last,
                              i64 costDelta, Edge change) {
    currentCost += costDelta;
    currentGain += change.gain;
    currentRisk += change.risk;

    rebuildRange(first, last);

    if (currentCost <= budget || currentCost <= lowestCost)
        remember(route, currentCost, currentGain, currentRisk);
}

/**
 * 将 A M B 改排为 B M A。
 * 四个参数为连续半开区间的边界，M 可以为空。
 */
static inline bool exchangeBlocks(int i, int j, int k, int h) {
    if (i < 1 || i >= j || j > k || k >= h || h > n + 1)
        return false;

    int lengthA = j - i;
    int lengthB = h - k;

    if (!fitsShift(i, j, h - j)) return false;
    if (!fitsShift(k, h, i - k)) return false;

    if (j == k) {
        if (lengthA <= lengthB) {
            if (!clearForward(i, j, h)) return false;
        } else {
            if (!clearBackward(i, k, h)) return false;
        }
    } else {
        if (!fitsShift(j, k, lengthB - lengthA)) return false;
        if (!clearForward(i, j, h)) return false;
        if (!clearBackward(i, k, h)) return false;
    }

    i64 oa = prefixOutput[j - 1] - prefixOutput[i - 1];
    i64 pa = prefixPrice[j - 1] - prefixPrice[i - 1];
    i64 ob = prefixOutput[h - 1] - prefixOutput[k - 1];
    i64 pb = prefixPrice[h - 1] - prefixPrice[k - 1];

    i64 costDelta = ob * pa - oa * pb;
    Edge change;

    if (j == k) {
        change = edgeValue[route[i - 1]][route[j]]
               + edgeValue[route[h - 1]][route[i]]
               + edgeValue[route[j - 1]][route[h]]
               - edgeValue[route[i - 1]][route[i]]
               - edgeValue[route[j - 1]][route[j]]
               - edgeValue[route[h - 1]][route[h]];
    } else {
        i64 om = prefixOutput[k - 1] - prefixOutput[j - 1];
        i64 pm = prefixPrice[k - 1] - prefixPrice[j - 1];

        costDelta += om * pa - oa * pm + ob * pm - om * pb;

        change = edgeValue[route[i - 1]][route[k]]
               + edgeValue[route[h - 1]][route[j]]
               + edgeValue[route[k - 1]][route[i]]
               + edgeValue[route[j - 1]][route[h]]
               - edgeValue[route[i - 1]][route[i]]
               - edgeValue[route[j - 1]][route[j]]
               - edgeValue[route[k - 1]][route[k]]
               - edgeValue[route[h - 1]][route[h]];
    }

    if (!acceptMove(costDelta, change)) return false;

    if (lengthA == lengthB) {
        for (int t = 0; t < lengthA; ++t)
            swap(route[i + t], route[k + t]);
    } else if (j == k && lengthA == 1) {
        int x = route[i];
        memmove(route.data() + i, route.data() + j,
                sizeof(int) * lengthB);
        route[h - 1] = x;
    } else if (j == k && lengthB == 1) {
        int x = route[k];
        memmove(route.data() + i + 1, route.data() + i,
                sizeof(int) * lengthA);
        route[i] = x;
    } else {
        int temp[N];
        memcpy(temp, route.data() + k, sizeof(int) * lengthB);

        if (k > j)
            memcpy(temp + lengthB, route.data() + j,
                   sizeof(int) * (k - j));

        memcpy(temp + lengthB + k - j, route.data() + i,
               sizeof(int) * lengthA);

        memcpy(route.data() + i, temp, sizeof(int) * (h - i));
    }

    finishMove(i, h - 1, costDelta, change);
    return true;
}

/** 交换任意两个位置上的单个任务。 */
static inline bool swapPositions(int i, int j) {
    if (i == j || i < 1 || j < 1 || i > n || j > n) return false;
    if (i > j) swap(i, j);
    return exchangeBlocks(i, i + 1, j, j + 1);
}

/** 将长度为 len 的连续块搬移到给定的新起点。 */
static inline bool relocateBlock(int first, int len, int destination) {
    if (first == destination || first < 1 || destination < 1 ||
        first + len > n + 1 || destination + len > n + 1)
        return false;

    if (destination < first)
        return exchangeBlocks(destination, first, first, first + len);

    return exchangeBlocks(first, first + len, first + len,
                          destination + len);
}

/** 逐项计算反转区间内的有向边变化和所有逆序对费用变化。 */
static inline bool reverseInterval(int first, int last) {
    if (first < 1 || last > n || first >= last) return false;

    Edge change = edgeValue[route[first - 1]][route[last]]
                + edgeValue[route[first]][route[last + 1]]
                - edgeValue[route[first - 1]][route[first]]
                - edgeValue[route[last]][route[last + 1]];

    i64 sumO = 0, sumP = 0, costDelta = 0;

    for (int t = first; t <= last; ++t) {
        int x = route[t];
        int target = first + last - t;

        if (target < lowerBoundPos[x] || target > upperBoundPos[x])
            return false;

        if (hasPrecedence) {
            for (int y : successors[x])
                if (positionOf[y] <= last) return false;
        }

        costDelta += i64(outputLength[x]) * sumP
                   - i64(inputPrice[x]) * sumO;

        sumO += outputLength[x];
        sumP += inputPrice[x];

        if (t > first) {
            change += edgeValue[x][route[t - 1]]
                    - edgeValue[route[t - 1]][x];
        }
    }

    if (!acceptMove(costDelta, change)) return false;

    reverse(route.begin() + first, route.begin() + last + 1);
    finishMove(first, last, costDelta, change);
    return true;
}

/** 在允许范围内选择不同于当前位置的目标，混合近距离和全范围取样。 */
static inline int otherPosition(int current, int lo, int hi,
                                bool local) {
    if (lo >= hi) return current;

    if (local) {
        int radius = 1 + rng.below(4);
        if (rng.next() & 1U) radius += rng.below(13);
        lo = max(lo, current - radius);
        hi = min(hi, current + radius);
    }

    if (lo >= hi) return current;
    int r = lo + rng.below(hi - lo);
    return r + int(r >= current);
}

/** 根据直接前驱和后继的当前位置，计算单任务的可移动区间。 */
static inline void dynamicBounds(int x, int &lo, int &hi) {
    lo = lowerBoundPos[x];
    hi = upperBoundPos[x];

    for (int y : predecessors[x])
        lo = max(lo, positionOf[y] + 1);

    for (int y : successors[x])
        hi = min(hi, positionOf[y] - 1);
}

/** 产生不依赖候选边的随机邻域移动。 */
static inline void ordinaryProposal() {
    int x = flexible[rng.below(int(flexible.size()))];
    int i = positionOf[x];
    int kind = rng.below(100);

    if (kind < 61) {
        int lo, hi;
        dynamicBounds(x, lo, hi);
        if (lo >= hi) return;

        bool local = (rng.next() & 3U) == 0;

        if (kind < 33) {
            int a = freeRank[lo - 1] + 1;
            int b = freeRank[hi];
            if (a >= b) return;

            int target = otherPosition(freeRank[i], a, b, local);
            swapPositions(i, freePosition[target]);
        } else {
            int target = otherPosition(i, lo, hi, local);
            relocateBlock(i, 1, target);
        }
        return;
    }

    if (kind < 81) {
        int maximumLength = min(n - i + 1,
                                (rng.next() & 3U) ? 5 : 14);
        if (maximumLength < 2) return;

        int len = rng.between(2, maximumLength);
        int lo = max(1, lowerBoundPos[x]);
        int hi = min(n - len + 1, upperBoundPos[x]);

        int target = otherPosition(i, lo, hi, rng.below(3) == 0);
        relocateBlock(i, len, target);
        return;
    }

    if (kind < 94) {
        int y = flexible[rng.below(int(flexible.size()))];
        int j = positionOf[y];

        if (i == j) return;
        if (i > j) swap(i, j);

        int limit = (rng.next() & 3U) ? 5 : 18;
        int lenA = rng.between(1, min(j - i, limit));
        int lenB;

        if (rng.next() & 1U)
            lenB = min(lenA, n - j + 1);
        else
            lenB = rng.between(1, min(n - j + 1, limit));

        exchangeBlocks(i, i + lenA, j, j + lenB);
        return;
    }

    if (kind < 98) {
        int length = 3 + rng.below((rng.next() & 7U) ? 7 : 40);
        int first = max(1, i - rng.below(length));
        reverseInterval(first, min(n, first + length - 1));
        return;
    }

    int a = rng.below(n + 1);
    int b = rng.below(n + 1);
    int c = rng.below(n + 1);

    if (a > b) swap(a, b);
    if (b > c) swap(b, c);
    if (a > b) swap(a, b);

    if (a < b && b < c)
        exchangeBlocks(a + 1, b + 1, b + 1, c + 1);
}

/** 从指定区间之外的切口中等概率选择一个切口。 */
static inline int outsideCut(int lo, int hi) {
    int count = lo + n - hi;
    if (count <= 0) return -1;
    int t = rng.below(count);
    return t < lo ? t : hi + 1 + t - lo;
}

/** 以高价值有向边为目标，生成交换、搬移或三切四切重连。 */
static inline void guidedProposal() {
    int type = int((rng.next() & 3U) == 0);
    int anchor = flexible[rng.below(int(flexible.size()))];
    bool forward = (rng.next() & 1U) != 0;

    if ((rng.next() & 3U) == 0) {
        int alternative = flexible[rng.below(int(flexible.size()))];

        int p = positionOf[anchor];
        int q = positionOf[alternative];

        float a = forward
                ? approximateEdge[anchor][route[p + 1]]
                : approximateEdge[route[p - 1]][anchor];

        float b = forward
                ? approximateEdge[alternative][route[q + 1]]
                : approximateEdge[route[q - 1]][alternative];

        if (b < a) anchor = alternative;
    }

    int x, y;

    if (forward) {
        x = anchor;
        y = outgoing[type][x].pick();
    } else {
        y = anchor;
        x = incoming[type][y].pick();
    }

    if (!x || !y) return;

    int f = positionOf[x];
    int g = positionOf[y] - 1;

    if (f == g) return;

    int kind = rng.below(100);

    if (kind < 20) {
        if (f < n && (g == 0 || (rng.next() & 1U)))
            swapPositions(f + 1, g + 1);
        else if (g > 0)
            swapPositions(f, g);
        return;
    }

    if (kind < 54) {
        bool moveRightPart = (rng.next() & 1U) != 0;
        int len = (rng.next() & 1U) ? 1 : 2 + rng.below(6);

        if (f < g) {
            if (moveRightPart) {
                len = min(len, n - g);
                exchangeBlocks(f + 1, g + 1, g + 1, g + 1 + len);
            } else {
                len = min(len, f);
                exchangeBlocks(f - len + 1, f + 1, f + 1, g + 1);
            }
        } else {
            len = min(len, f - g - 1);
            if (len < 1) return;

            int middle = moveRightPart ? g + 1 + len : f + 1 - len;
            exchangeBlocks(g + 1, middle, middle, f + 1);
        }
        return;
    }

    int lo = min(f, g), hi = max(f, g);

    if (kind < 87) {
        int third = -1;

        for (int attempt = 0; attempt < 3; ++attempt) {
            int t = -1;

            if ((rng.next() & 1U) && g > 0) {
                int z = outgoing[type][route[g]].pick();
                if (z) t = positionOf[z] - 1;
            } else if (f < n) {
                int z = incoming[type][route[f + 1]].pick();
                if (z) t = positionOf[z];
            }

            if (t < 0 || t > n) continue;

            bool usable = f < g ? (t < f || t > g)
                                : (g < t && t < f);

            if (usable) {
                third = t;
                break;
            }
        }

        if (third < 0) {
            if (f < g)
                third = outsideCut(f, g);
            else if (f > g + 1)
                third = rng.between(g + 1, f - 1);
        }

        if (third < 0) return;

        int a = lo, b = hi, c = third;
        if (b > c) swap(b, c);
        if (a > b) swap(a, b);

        if (a < b && b < c)
            exchangeBlocks(a + 1, b + 1, b + 1, c + 1);

        return;
    }

    if (hi - lo < 2) return;

    int middle = rng.between(lo + 1, hi - 1);
    int outside = -1;

    for (int attempt = 0; attempt < 3; ++attempt) {
        int z = outgoing[type][route[middle]].pick();
        if (!z) break;

        int t = positionOf[z] - 1;
        if (t < lo || t > hi) {
            outside = t;
            break;
        }
    }

    if (outside < 0) outside = outsideCut(lo, hi);
    if (outside < 0) return;

    if (outside < lo)
        exchangeBlocks(outside + 1, lo + 1, middle + 1, hi + 1);
    else
        exchangeBlocks(lo + 1, middle + 1, hi + 1, outside + 1);
}

/** 对全部位置对扫描交换和双向搬移，直到无改进或到达截止时间。 */
static void greedySweep(bool costOnly, double deadline, int passes) {
    pureCostMode = costOnly;
    hardBudget = !costOnly;
    temperature = 0;
    penalty = 0;
    measureMove = false;

    for (int pass = 0; pass < passes; ++pass) {
        bool changed = false;

        for (int i = 1; i < n; ++i) {
            if ((i & 3) == 1 && elapsed() >= deadline) return;

            for (int j = i + 1; j <= n; ++j) {
                changed |= swapPositions(i, j);

                if (j > i + 1) {
                    changed |= relocateBlock(i, 1, j);
                    changed |= relocateBlock(j, 1, i);
                }

                if (costOnly && hasFeasible) return;
            }
        }

        if (!changed) break;
    }
}

struct WindowShape {
    int index[1 << MAX_W];
    vector<int> masks;

    /** 枚举恰有 d 个已选任务的窗口掩码，并建立紧凑状态编号。 */
    void prepare(int d) {
        if (!masks.empty()) return;
        int limit = 1 << (2 * d);

        for (int s = 0; s < limit; ++s) {
            if (__builtin_popcount(unsigned(s)) == d) {
                index[s] = int(masks.size());
                masks.push_back(s);
            }
        }
    }
};

struct Unit {
    int start = 0, length = 0;
    int first = 0, last = 0;
    int sumO = 0, sumP = 0;
    int lo = 1, hi = N;
    unsigned dependency = 0;
};

static WindowShape shapes[MAX_D + 1];
static unsigned char historyTable[N][MAX_STATES];
static double dpBuffer[2][MAX_STATES];

/** 根据当前排列构造单任务、抽样任务或连续块三种动态规划单元。 */
static int makeUnits(Unit *units, int *unitOf, int layout) {
    int count = 0;

    if (layout == 2) {
        int i = 1;

        while (i <= n) {
            int length = 1;

            while (i + length <= n && length < 5) {
                int x = route[i + length - 1];
                int y = route[i + length];

                if (lowerBoundPos[x] == upperBoundPos[x] ||
                    lowerBoundPos[y] == upperBoundPos[y]) break;

                double edge = approximateEdge[x][y];
                int probability = edge > 35000 ? 72 : 44;
                if (rng.below(100) >= probability) break;

                ++length;
            }

            ++count;
            Unit &u = units[count];

            u.start = i;
            u.length = length;
            u.first = route[i];
            u.last = route[i + length - 1];
            u.lo = 1;
            u.hi = n - length + 1;

            for (int k = 0; k < length; ++k) {
                int x = route[i + k];

                unitOf[x] = count;
                u.sumO += outputLength[x];
                u.sumP += inputPrice[x];

                u.lo = max(u.lo, lowerBoundPos[x] - k);
                u.hi = min(u.hi, upperBoundPos[x] - k);
            }

            i += length;
        }
    } else {
        int probability = 30 + rng.below(39);

        for (int i = 1; i <= n; ++i) {
            int x = route[i];

            if (lowerBoundPos[x] == upperBoundPos[x]) continue;
            if (layout == 1 && rng.below(100) >= probability) continue;

            ++count;
            Unit &u = units[count];

            unitOf[x] = count;
            u.start = i;
            u.length = 1;
            u.first = u.last = x;

            u.sumO = outputLength[x];
            u.sumP = inputPrice[x];
            u.lo = lowerBoundPos[x];
            u.hi = upperBoundPos[x];
        }
    }

    return count;
}

/**
 * 滑动窗口动态规划。
 * Pure 为真时只最小化费用，其余情况优化线性化后的完整目标。
 * layout 依次表示全部可动任务、抽样位置和连续块。
 */
template<bool Pure>
static bool windowOptimize(int d, int layout,
                           double costMultiplier, double deadline) {
    if (elapsed() >= deadline) return false;

    Unit units[N]{};
    int unitOf[N] = {};

    int m = makeUnits(units, unitOf, layout);
    if (m <= 1) return false;

    d = min({d, m - 1, MAX_D});
    if (d <= 0) return false;

    int w = 2 * d;
    int stride = Pure ? 1 : w + 1;

    WindowShape &shape = shapes[d];
    shape.prepare(d);

    int stateCount = int(shape.masks.size());
    int totalStates = stateCount * stride;
    int initialMask = (1 << d) - 1;
    int initialId = shape.index[initialMask];

    int sumOutput[N] = {};
    int sumPrice[N] = {};
    int sumLength[N] = {};

    for (int u = 1; u <= m; ++u) {
        sumOutput[u] = sumOutput[u - 1] + units[u].sumO;
        sumPrice[u] = sumPrice[u - 1] + units[u].sumP;
        sumLength[u] = sumLength[u - 1] + units[u].length;

        for (int k = 0; k < units[u].length; ++k) {
            int x = route[units[u].start + k];

            for (int y : predecessors[x]) {
                int v = unitOf[y];

                if (!v) {
                    units[u].lo = max(units[u].lo,
                                      positionOf[y] + 1 - k);
                } else if (v < u && u - v <= w) {
                    units[u].dependency |= 1U << (w - (u - v));
                }
            }

            for (int y : successors[x]) {
                if (!unitOf[y])
                    units[u].hi = min(units[u].hi,
                                      positionOf[y] - 1 - k);
            }
        }
    }

    const bool blocks = layout == 2;

    double mass = max(1.0, double(quality) + currentGain);
    double riskWeight = mass * RISK_SCALE;
    double priceWeight = Pure ? 1.0
                              : mass * inverseBudget * costMultiplier;

    auto reward = [riskWeight](int a, int b) -> double {
        const Edge &e = edgeValue[a][b];
        return e.gain - riskWeight * e.risk;
    };

    double *oldDP = dpBuffer[0];
    double *newDP = dpBuffer[1];

    fill(oldDP, oldDP + totalStates, NEG);

    if constexpr (Pure)
        oldDP[initialId] = 0;
    else
        oldDP[initialId * stride + d] = 0;

    for (int t = 1; t <= m; ++t) {
        if ((t & 7) == 1 && elapsed() >= deadline) return false;

        fill(newDP, newDP + totalStates, NEG);

        int base = t - d;
        int settled = max(0, base - 1);

        int fixedBeforeO = 0, fixedAfterP = 0;
        int slot = units[t].start;

        bool previousAdjacent = false;
        bool nextAdjacent = false;

        if (!blocks) {
            fixedBeforeO = prefixOutput[slot - 1] - sumOutput[t - 1];
            fixedAfterP = prefixPrice[n] - prefixPrice[slot]
                        - (sumPrice[m] - sumPrice[t]);

            previousAdjacent = t > 1 && units[t - 1].start + 1 == slot;
            nextAdjacent = t < m && slot + 1 == units[t + 1].start;
        }

        double transition[MAX_W + 1][MAX_W + 1]{};
        unsigned required[MAX_W + 1]{};
        unsigned available = 0;

        for (int j = 0; j <= w; ++j) {
            int u = base + j;
            if (u < 1 || u > m) continue;

            if (!blocks &&
                (slot < units[u].lo || slot > units[u].hi)) continue;

            available |= 1U << j;
            required[j] = units[u].dependency >> (w - j);

            if constexpr (!Pure) {
                for (int v = 0; v <= w; ++v) {
                    int lastUnit = base - 1 + v;

                    int lastTask =
                        lastUnit >= 1 && lastUnit <= m
                        ? units[lastUnit].last : 0;

                    double value;

                    if (blocks) {
                        value = reward(lastTask, units[u].first);
                    } else {
                        int previousTask = previousAdjacent
                                         ? lastTask : route[slot - 1];

                        value = reward(previousTask, units[u].first);

                        if (!nextAdjacent)
                            value += reward(units[u].last, route[slot + 1]);
                    }

                    transition[j][v] = value;
                }
            }
        }

        for (int index = 0; index < stateCount; ++index) {
            unsigned mask = unsigned(shape.masks[index]);

            if constexpr (Pure) {
                if (oldDP[index] < NEG / 2) continue;
            }

            unsigned options = available & ~mask;

            // 最左任务尚未执行时，必须在本步执行。
            if (!(mask & 1U)) options &= 1U;
            if (!options) continue;

            int currentOutput = sumOutput[settled] + fixedBeforeO;
            int currentLength = blocks ? sumLength[settled] : 0;

            unsigned chosen = mask;

            while (chosen) {
                int bit = __builtin_ctz(chosen);
                chosen &= chosen - 1;

                int u = base + bit;
                if (u >= 1 && u <= m) {
                    currentOutput += units[u].sumO;
                    if (blocks) currentLength += units[u].length;
                }
            }

            while (options) {
                int j = __builtin_ctz(options);
                options &= options - 1;

                if (required[j] & ~mask) continue;

                int u = base + j;
                const Unit &job = units[u];

                if (blocks) {
                    int start = currentLength + 1;
                    if (start < job.lo || start > job.hi) continue;
                }

                unsigned nextMask = (mask | (1U << j)) >> 1;
                int nextId = shape.index[nextMask];

                i64 incrementalCost = i64(currentOutput) * job.sumP;

                if (!blocks)
                    incrementalCost += i64(fixedAfterP) * job.sumO;

                double contribution = -priceWeight * double(incrementalCost);

                if constexpr (Pure) {
                    double value = oldDP[index] + contribution;

                    if (value > newDP[nextId]) {
                        newDP[nextId] = value;
                        historyTable[t][nextId] = (unsigned char)j;
                    }
                } else {
                    const double *source = oldDP + index * stride;

                    double best = NEG;
                    int previous = 0;

                    unsigned possibleLast = (mask << 1) | 1U;

                    while (possibleLast) {
                        int v = __builtin_ctz(possibleLast);
                        possibleLast &= possibleLast - 1;

                        double value = source[v] + transition[j][v];

                        if (value > best) {
                            best = value;
                            previous = v;
                        }
                    }

                    if (best < NEG / 2) continue;

                    int destination = nextId * stride + j;
                    newDP[destination] = best + contribution;
                    historyTable[t][destination] = (unsigned char)previous;
                }
            }
        }

        swap(oldDP, newDP);
    }

    int last = 0;

    if constexpr (Pure) {
        if (oldDP[initialId] < NEG / 2) return false;
    } else {
        const double *finalValues = oldDP + initialId * stride;

        last = int(max_element(finalValues, finalValues + stride)
                 - finalValues);

        if (finalValues[last] < NEG / 2) return false;
    }

    int arrangement[N] = {};
    int id = initialId;

    for (int t = m; t >= 1; --t) {
        int j;

        if constexpr (Pure) {
            j = historyTable[t][id];
        } else {
            j = last;
            last = historyTable[t][id * stride + j];
        }

        int u = t - d + j;
        if (u < 1 || u > m) return false;

        arrangement[t] = u;

        unsigned mask = unsigned(shape.masks[id]);
        unsigned previousMask = ((mask << 1) | 1U) ^ (1U << j);

        if (previousMask >= (1U << w) ||
            __builtin_popcount(previousMask) != d)
            return false;

        id = shape.index[previousMask];
    }

    Order candidate = route;

    if (blocks) {
        int at = 1;

        for (int t = 1; t <= m; ++t) {
            const Unit &u = units[arrangement[t]];

            for (int k = 0; k < u.length; ++k)
                candidate[at++] = route[u.start + k];
        }
    } else {
        for (int t = 1; t <= m; ++t)
            candidate[units[t].start] = units[arrangement[t]].first;
    }

    if (candidate == route || !validOrder(candidate)) return false;

    install(candidate);
    return true;
}

/**
 * 多温度阶段退火。
 * 通过普通合法移动的实测接受率调整温度，候选边移动独立取样。
 */
static void anneal(bool costOnly, int style, double deadline) {
    double start = elapsed();
    double duration = deadline - start;

    if (duration <= 0 || flexible.size() <= 1) return;

    pureCostMode = costOnly;
    hardBudget = false;
    penalty = 6.0;

    double initialRate = style == 0 ? 0.115 :
                         style == 1 ? 0.032 :
                         style == 2 ? 0.009 :
                         style == 3 ? 0.055 : 0.018;

    if (costOnly) initialRate = style == 0 ? 0.10 : 0.035;

    double finalRate = costOnly ? 0.00045 : 0.00034;

    if (costOnly) {
        temperature = max(
            1.0, double(prefixOutput[n]) * prefixPrice[n]
               / max(1, n) * (style == 0 ? 0.035 : 0.009)
        );
    } else {
        double scale = style == 0 ? 0.40 :
                       style == 1 ? 0.21 :
                       style == 2 ? 0.105 : 0.28;

        temperature = max(0.1, edgeDeviation * scale);
    }

    measuredMoves = acceptedMoves = 0;

    int batches = 0;
    bool greedyEnding = false;

    for (;;) {
        double now = elapsed();
        if (now >= deadline) break;

        double progress = (now - start) / duration;
        progress = clamp(progress, 0.0, 1.0);

        if (!greedyEnding && progress >= 0.947) {
            greedyEnding = true;
            temperature = 0;

            if (costOnly) {
                install(cheapestRoute);
            } else if (hasFeasible) {
                install(bestRoute);
                hardBudget = true;
            }
        }

        int guidedPercentage = costOnly ? 0 :
            int(27 + 35 * progress + (style == 2 ? 8 : 0));

        int outsideCount = 0;

        for (int iteration = 0; iteration < 1024; ++iteration) {
            bool guided = !costOnly && rng.below(100) < guidedPercentage;

            measureMove = !guided && !greedyEnding;

            if (guided)
                guidedProposal();
            else
                ordinaryProposal();

            if (costOnly && hasFeasible) return;

            if ((iteration & 15) == 0 && currentCost > budget)
                ++outsideCount;
        }

        ++batches;

        if (greedyEnding) continue;

        if (!costOnly) {
            if (outsideCount > 29)
                penalty = min(1e8, penalty * 1.17);
            else if (outsideCount < 5)
                penalty = max(1.5, penalty * 0.975);
        }

        if (measuredMoves >= 2400 || batches >= 20) {
            if (measuredMoves > 0) {
                double fraction = min(1.0, progress / 0.93);

                double target = initialRate * exp(
                    log(finalRate / initialRate) * fraction
                );

                double correction = log(
                    (target * measuredMoves + 0.45)
                    / (acceptedMoves + 0.45)
                );

                double adjustment = clamp(
                    0.31 * correction, -0.62, 0.50
                );

                temperature *= exp(adjustment);
                temperature = clamp(temperature, 1e-8, 1e16);
            }

            measuredMoves = acceptedMoves = 0;
            batches = 0;
        }
    }
}

static Order enumerationOrder;
static bool enumerated[N];
static int enumerationDegree[N];
static uint64_t enumerationNodes;
static double enumerationDeadline;
static bool enumerationStopped;

/** 深度优先枚举小实例的合法前缀，使用费用单调性与截止时间剪枝。 */
static void enumerateSmall(int t, int sumO, i64 cost,
                           int gain, int risk) {
    if (enumerationStopped || cost > budget) return;

    if ((++enumerationNodes & 1023ULL) == 0 &&
        elapsed() >= enumerationDeadline) {
        enumerationStopped = true;
        return;
    }

    if (t > n) {
        remember(enumerationOrder, cost, gain, risk);
        return;
    }

    int forced = 0;

    for (int x = 1; x <= n; ++x) {
        if (enumerated[x]) continue;

        if (upperBoundPos[x] < t) return;

        if (upperBoundPos[x] == t) {
            if (forced) return;
            forced = x;
        }
    }

    int first = forced ? forced : 1;
    int last = forced ? forced : n;

    for (int x = first; x <= last; ++x) {
        if (enumerated[x] || enumerationDegree[x] ||
            lowerBoundPos[x] > t) continue;

        i64 nextCost = cost + i64(sumO) * inputPrice[x];
        if (nextCost > budget) continue;

        const Edge &change = edgeValue[enumerationOrder[t - 1]][x];

        enumerationOrder[t] = x;
        enumerated[x] = true;

        for (int y : successors[x]) --enumerationDegree[y];

        enumerateSmall(t + 1, sumO + outputLength[x], nextCost,
                       gain + change.gain, risk + change.risk);

        for (int y : successors[x]) ++enumerationDegree[y];

        enumerated[x] = false;

        if (enumerationStopped) return;
    }
}

/** 为小规模或可动任务很少的实例尝试完整枚举。 */
static bool tryExactEnumeration() {
    if (n > 24 && flexible.size() > 9) return false;

    double remaining = TIME_LIMIT - elapsed();
    if (remaining < 2) return false;

    double allowance = n <= 10 ? min(remaining * 0.45, 500.0)
                               : min(remaining * 0.055, 155.0);

    if (flexible.size() <= 7)
        allowance = min(remaining * 0.25, 300.0);

    enumerationDeadline = elapsed() + allowance;
    enumerationStopped = false;
    enumerationNodes = 0;

    for (int x = 1; x <= n; ++x)
        enumerationDegree[x] = int(predecessors[x].size());

    enumerateSmall(1, 0, baseCost, 0, 0);

    return !enumerationStopped && hasFeasible;
}

/** 在没有预算内解时，交替使用费用动态规划与专门的费用退火。 */
static void repairBudget() {
    if (hasFeasible) return;

    install(cheapestRoute);

    double firstDeadline = min(
        TIME_LIMIT,
        elapsed() + min(50.0, 0.045 * max(0.0, TIME_LIMIT - elapsed()))
    );

    greedySweep(true, firstDeadline, 2);

    if (hasFeasible) return;

    int round = 0;

    while (!hasFeasible && elapsed() < TIME_LIMIT) {
        install(cheapestRoute);

        double remaining = TIME_LIMIT - elapsed();
        if (remaining <= 0) break;

        int layout = round == 0 ? 0 :
                     round % 4 == 1 ? 1 :
                     round % 4 == 2 ? 2 : 0;

        int width = remaining > 220 ? 7 : 5;

        windowOptimize<true>(
            width, layout, 1.0,
            min(TIME_LIMIT, elapsed() + min(180.0, remaining * 0.36))
        );

        if (hasFeasible) break;

        install(cheapestRoute);

        remaining = TIME_LIMIT - elapsed();
        if (remaining <= 0) break;

        double length = min(
            remaining,
            max(25.0, min(360.0, remaining * 0.24))
        );

        anneal(true, round % 3 == 0 ? 0 : 1, elapsed() + length);
        ++round;
    }
}

/** 从最优解出发执行一次大邻域重排，并保留真实得分更好的结果。 */
static void polishWindow(int layout, int width, double deadline,
                         double multiplier = 1.0) {
    if (!hasFeasible || elapsed() >= deadline) return;

    install(bestRoute);

    windowOptimize<false>(width, layout, multiplier, deadline);

    install(bestRoute);
}

/** 分配多轮退火、大邻域重排和最终确定性改进的时间。 */
static void optimizeScore() {
    if (!hasFeasible || flexible.size() <= 1) return;
    if (elapsed() >= TIME_LIMIT) return;

    install(bestRoute);
    buildCandidates();

    double start = elapsed();
    double available = TIME_LIMIT - start;
    if (available <= 0) return;

    int movableCount = int(flexible.size());

    double reserved = min(65.0, available * 0.035);
    double mainEnd = TIME_LIMIT - reserved;
    double searchDuration = mainEnd - start;

    if (searchDuration > 25) {
        int runs = int(sqrt(
            searchDuration / 175.0
            * 320.0 / max(40, movableCount)
        )) + 2;

        runs = clamp(runs, 2, 13);

        if (searchDuration < 400) runs = 2;
        if (searchDuration < 120) runs = 1;

        for (int round = 0; round < runs; ++round) {
            double fraction;

            if (runs == 1) {
                fraction = 1.0;
            } else if (round == 0) {
                fraction = 0.345;
            } else {
                fraction = 0.345
                         + 0.655 * double(round) / (runs - 1);
            }

            double roundEnd = start + searchDuration * fraction;
            double now = elapsed();
            if (now >= roundEnd) continue;

            double duration = roundEnd - now;

            int width = movableCount > 250 ? 5 : 6;
            if (movableCount <= 65 && duration > 180) width = 7;

            int layout;
            if (round == 0) layout = 0;
            else if (round % 4 == 1) layout = 1;
            else if (round % 4 == 2) layout = 2;
            else layout = 0;

            double planningEnd = now + min(
                duration * (round == 0 ? 0.10 : 0.16),
                movableCount > 220 ? 100.0 : 65.0
            );

            double multiplier = 1.0;

            if (round % 5 == 3) multiplier = 1.22;
            if (round % 5 == 4) multiplier = 0.86;

            if (duration > 15)
                polishWindow(layout, width, planningEnd, multiplier);

            int style;

            if (round == 0)
                style = 0;
            else {
                static constexpr int styles[] = {1, 2, 3, 1, 2, 4};
                style = styles[(round - 1) % 6];
            }

            if (round && round % 6 == 3 &&
                objective(lowestCost, 0, 0) > NEG / 2 &&
                lowestCost <= budget &&
                lowestCostValue > bestValue - 0.18) {
                install(cheapestRoute);
            } else {
                install(bestRoute);
            }

            double afterSearch = min(
                40.0, max(0.0, roundEnd - elapsed()) * 0.065
            );

            anneal(false, style, roundEnd - afterSearch);

            if (elapsed() < roundEnd) {
                int postLayout = round % 3 == 0 ? 0 :
                                 round % 3 == 1 ? 2 : 1;

                int postWidth = movableCount > 260 ? 4 : 5;

                polishWindow(postLayout, postWidth, roundEnd);
            }
        }
    }

    if (elapsed() < TIME_LIMIT) {
        install(bestRoute);
        greedySweep(false, TIME_LIMIT, 4);
    }

    if (elapsed() + 1.0 < TIME_LIMIT) {
        int iteration = 0;

        while (elapsed() + 0.5 < TIME_LIMIT) {
            install(bestRoute);

            double now = elapsed();
            double remaining = TIME_LIMIT - now;

            if (remaining <= 0.5) break;

            if ((iteration & 3) == 0 && remaining > 4) {
                polishWindow(
                    iteration % 3, 4,
                    min(TIME_LIMIT, now + remaining * 0.60)
                );
            } else {
                temperature = 0;
                hardBudget = true;
                pureCostMode = false;
                measureMove = false;
                penalty = 0;

                for (int t = 0; t < 512; ++t) {
                    if (rng.next() & 1U)
                        guidedProposal();
                    else
                        ordinaryProposal();
                }
            }

            ++iteration;
        }
    }
}

/** 依次完成可行构造、费用修复和得分优化，只输出最终排列。 */
int main() {
    readInstance();

    if (n == 1) {
        puts("1");
        return 0;
    }

    Order initial = prepareConstraints();
    install(initial);

    if (flexible.size() > 1) {
        for (int kind = 0; kind < 6; ++kind) {
            if (elapsed() >= TIME_LIMIT) break;

            for (int direction = 0; direction < 2; ++direction) {
                Order candidate = greedyConstruct(kind, direction != 0);

                if (validOrder(candidate))
                    install(candidate);
            }
        }

        bool finished = tryExactEnumeration();

        if (!finished && elapsed() < TIME_LIMIT) {
            repairBudget();

            if (hasFeasible && elapsed() < TIME_LIMIT)
                optimizeScore();
        }
    }

    const Order &answer = hasFeasible ? bestRoute : cheapestRoute;

    for (int i = 1; i <= n; ++i)
        printf("%d%c", answer[i], i == n ? '\n' : ' ');

    return 0;
}