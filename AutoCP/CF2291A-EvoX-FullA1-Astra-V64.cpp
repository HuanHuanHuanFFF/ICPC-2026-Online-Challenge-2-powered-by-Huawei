/*
CF2291A  Multi-Agent Collaboration Routing
GNU C++23

算法说明

1. 可行排列
   在先后关系的 DAG 上传播最早位置和最晚位置，并利用祖先、后继
   的数量进一步收紧位置区间。按最早截止时间安排任务可以得到满足
   位置和先后关系的排列。

   为了降低初始费用，构造过程中还计算剩余任务的截止时间容量。
   到达第一个饱和截止时间之前，可以从安全候选中按费用、相邻收益、
   解锁后继的价值等不同优先级选择任务，同时进行正向和反向构造。

2. 目标函数
   设 A = Q + G。由于分母是常数，优化目标等价于最大化

       log(A) - C / B - 0.002 E

   相邻收益和风险均使用放大 1000 倍的整数存储。
   费用及其增量全部使用 64 位整数计算。
   搜索时使用上述对数目标的局部增量，保存答案时比较完整目标。

3. 快速邻域
   维护排列、逆排列、输出长度前缀和、输入单价前缀和。
   将连续区间 A B C 改排为 C B A，内部顺序保持不变。
   这种操作同时覆盖单点插入、连续块移动、两点交换和连续块交换。

   如果两个区间 X、Y 的输出长度和、输入单价和分别为 O_X、P_X
   和 O_Y、P_Y，交换它们的先后顺序产生的费用变化为

       O_Y P_X - O_X P_Y

   因而整个块交换的费用增量只需常数时间。
   收益和风险也只需计算发生改变的边。
   位置和先后约束只检查发生移动或相对顺序改变的任务。

4. 全局搜索
   采用多轮带自适应温度的模拟退火，结合随机局部移动、较远距离
   的块交换以及高价值相邻边引导的定向移动。
   搜索中允许暂时超预算，并动态调整超预算惩罚。
   始终单独保留费用最低的排列和得分最高的合法排列。

5. 强化搜索
   周期性执行较完整的块移动下降搜索。
   同时使用子集动态规划优化一段排列，将若干连续块视为自由块，
   其余任务保持相对顺序。动态规划状态包含已使用自由块的集合、
   已使用固定任务的数量，以及最后放置的块。
   该方法既能精确优化小区间，也能同时重新插入多个远距离任务。
   对数目标在当前解处线性化后，动态规划可以精确优化这个线性目标。
   候选结果再使用完整目标进行比较。

6. 预算和时间
   若初始解全部超预算，优先进行费用搜索。规模较小时额外使用
   精确子集动态规划求最低费用。
   所有主要搜索过程共享从程序启动开始计时的截止时间。

   这是限时启发式算法。一般规模下不能证明全局最优，也不能保证
   在任意极端紧预算实例上及时找到合法解。
   本实现未经过实际编译或官方数据测试。
*/

#ifndef SEARCH_MS
#define SEARCH_MS 4500
#endif

#include <bits/stdc++.h>
using namespace std;

using i64 = long long;
using u64 = unsigned long long;
using Clock = chrono::steady_clock;

static const auto programStart = Clock::now();

constexpr int MAXN = 505;
constexpr int MAXK = 17;
constexpr int MAXCELLS = 2650000;
constexpr double NEG = -1e290;
constexpr double RISK_FACTOR = 0.000002;

using Permutation = array<int, MAXN>;

int n, initialLength, edgeCount;
i64 budget;
double inverseBudget;
double deadlineMS;

int outputLength[MAXN];
int inputPrice[MAXN];
int outputPrice[MAXN];
int qualitySum;
i64 fixedCost;

int lowerBoundPos[MAXN], upperBoundPos[MAXN];
int originalLower[MAXN], originalUpper[MAXN];

vector<int> successors[MAXN], predecessors[MAXN];
bitset<MAXN> ancestors[MAXN], descendants[MAXN];
vector<int> topologicalOrder;
vector<int> movablePositions;

struct Edge {
    int gain;
    int risk;
};

Edge edges[MAXN][MAXN];
double edgeValue[MAXN][MAXN];

int preferredNext[MAXN][MAXN];
int preferredPrev[MAXN][MAXN];
int nextCount[MAXN], prevCount[MAXN];

double edgeDeviation = 1.0;
double costNormalization = 1.0;
double normalizedPairDeviation = 1.0;
double typicalPairCost = 1.0;
double smithRank[MAXN];
double forwardRank[MAXN], backwardRank[MAXN];

/** 返回从程序启动至今经过的毫秒数。 */
inline double elapsedMS() {
    return chrono::duration<double, milli>(
        Clock::now() - programStart
    ).count();
}

/** 使用 xorshift64* 产生低开销随机数。 */
struct RandomGenerator {
    u64 state = 0x9e3779b97f4a7c15ULL;

    /** 生成一个 32 位无符号随机整数。 */
    inline uint32_t next() {
        u64 x = state;
        x ^= x >> 12;
        x ^= x << 25;
        x ^= x >> 27;
        state = x;
        return uint32_t((x * 2685821657736338717ULL) >> 32);
    }

    /** 使用乘法高位映射到半开整数区间。 */
    inline int pick(int count) {
        return int((u64(next()) * uint32_t(count)) >> 32);
    }

    /** 生成严格位于零和一之间的随机实数。 */
    inline double real() {
        return (double(next()) + 0.5) * (1.0 / 4294967296.0);
    }
};

RandomGenerator rng;

/** 将至多三位小数的非负输入转换为千分位整数。 */
inline int readScaled() {
    double value;
    cin >> value;
    return int(value * 1000.0 + 0.5);
}

/** 读入实例并分离与排列无关的固定费用。 */
void readInput() {
    cin >> n >> initialLength >> budget;
    inverseBudget = 1.0 / double(budget);

    qualitySum = 0;
    fixedCost = 0;

    for (int i = 0; i < n; ++i) {
        qualitySum += readScaled();

        cin >> outputLength[i] >> inputPrice[i] >> outputPrice[i];

        fixedCost += i64(inputPrice[i]) * initialLength;
        fixedCost += i64(outputLength[i]) * outputPrice[i];

        rng.state ^= u64(outputLength[i] + 1)
                     * (0x9e3779b97f4a7c15ULL + 2ULL * i);
        rng.next();
    }

    if (rng.state == 0)
        rng.state = 0x243f6a8885a308d3ULL;

    for (int i = 0; i < n; ++i)
        for (int j = 0; j < n; ++j)
            edges[i][j].gain = readScaled();

    for (int i = 0; i < n; ++i)
        for (int j = 0; j < n; ++j)
            edges[i][j].risk = readScaled();

    cin >> edgeCount;

    for (int i = 0; i < edgeCount; ++i) {
        int u, v;
        cin >> u >> v;
        --u;
        --v;
        successors[u].push_back(v);
        predecessors[v].push_back(u);
    }

    for (int i = 0; i < n; ++i) {
        int l, r;
        cin >> l >> r;
        originalLower[i] = lowerBoundPos[i] = l - 1;
        originalUpper[i] = upperBoundPos[i] = r - 1;
    }
}

/** 计算拓扑序、传递闭包，并根据祖先和后继的容量收紧区间。 */
void propagateConstraints() {
    int indegree[MAXN] = {};
    queue<int> available;

    for (int i = 0; i < n; ++i) {
        indegree[i] = int(predecessors[i].size());
        if (indegree[i] == 0)
            available.push(i);
    }

    while (!available.empty()) {
        int u = available.front();
        available.pop();
        topologicalOrder.push_back(u);

        for (int v : successors[u]) {
            ancestors[v] |= ancestors[u];
            ancestors[v].set(u);

            if (--indegree[v] == 0)
                available.push(v);
        }
    }

    for (int k = n - 1; k >= 0; --k) {
        int u = topologicalOrder[k];

        for (int v : successors[u]) {
            descendants[u] |= descendants[v];
            descendants[u].set(v);
        }
    }

    for (int u : topologicalOrder) {
        int frequency[MAXN] = {};

        for (int v = 0; v < n; ++v)
            if (ancestors[u][v])
                ++frequency[lowerBoundPos[v]];

        int count = 0;

        for (int t = n - 1; t >= 0; --t) {
            count += frequency[t];
            if (count)
                lowerBoundPos[u] = max(lowerBoundPos[u], t + count);
        }
    }

    for (int k = n - 1; k >= 0; --k) {
        int u = topologicalOrder[k];
        int frequency[MAXN] = {};

        for (int v = 0; v < n; ++v)
            if (descendants[u][v])
                ++frequency[upperBoundPos[v]];

        int count = 0;

        for (int t = 0; t < n; ++t) {
            count += frequency[t];
            if (count)
                upperBoundPos[u] = min(upperBoundPos[u], t - count);
        }
    }

    bool fixed[MAXN] = {};

    for (int i = 0; i < n; ++i)
        if (lowerBoundPos[i] == upperBoundPos[i])
            fixed[lowerBoundPos[i]] = true;

    for (int i = 0; i < n; ++i)
        if (!fixed[i])
            movablePositions.push_back(i);
}

/** 判断两个任务是否可能在某个合法排列中按指定顺序相邻。 */
inline bool possibleAdjacent(int u, int v) {
    if (u == v || descendants[v][u])
        return false;

    if (lowerBoundPos[u] + 1 > upperBoundPos[v])
        return false;

    if (upperBoundPos[u] + 1 < lowerBoundPos[v])
        return false;

    if ((descendants[u] & ancestors[v]).any())
        return false;

    return true;
}

/** 建立费用排序、相邻候选表和退火温度所需的统计量。 */
void prepareHeuristics() {
    vector<int> order(n);
    iota(order.begin(), order.end(), 0);

    sort(order.begin(), order.end(), [](int a, int b) {
        i64 x = i64(outputLength[a]) * inputPrice[b];
        i64 y = i64(outputLength[b]) * inputPrice[a];
        return x != y ? x < y : a < b;
    });

    for (int i = 0; i < n; ++i)
        smithRank[order[i]] = double(i) / max(1, n - 1);

    for (int i = 0; i < n; ++i) {
        double sf = 0.0, sb = 0.0;
        int nf = 0, nb = 0;

        for (int v : successors[i]) {
            sf += smithRank[v];
            ++nf;
        }

        for (int v : predecessors[i]) {
            sb += smithRank[v];
            ++nb;
        }

        forwardRank[i] = nf
            ? 0.78 * smithRank[i] + 0.22 * sf / nf
            : smithRank[i];

        backwardRank[i] = nb
            ? 0.78 * smithRank[i] + 0.22 * sb / nb
            : smithRank[i];
    }

    double averageOutput = 0.0, averagePrice = 0.0;
    double maxGainSum = 0.0;

    for (int i = 0; i < n; ++i) {
        averageOutput += outputLength[i];
        averagePrice += inputPrice[i];

        int maximum = 0;

        for (int j = 0; j < n; ++j)
            if (i != j)
                maximum = max(maximum, edges[i][j].gain);

        maxGainSum += maximum;
    }

    averageOutput /= n;
    averagePrice /= n;

    typicalPairCost = max(1.0, averageOutput * averagePrice);
    costNormalization = 1.0 / typicalPairCost;

    double estimatedGain =
        qualitySum + 0.88 * maxGainSum * (n - 1.0) / n;

    double sum = 0.0, squareSum = 0.0;
    double pairSquare = 0.0;
    int count = 0;

    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            const Edge &e = edges[i][j];

            edgeValue[i][j] =
                (e.gain - estimatedGain * RISK_FACTOR * e.risk)
                * 0.001;

            if (i == j)
                continue;

            double difference =
                (double(outputLength[i]) * inputPrice[j]
                 - double(outputLength[j]) * inputPrice[i])
                * costNormalization;

            pairSquare += difference * difference;

            if (!possibleAdjacent(i, j))
                continue;

            preferredNext[i][nextCount[i]++] = j;
            preferredPrev[j][prevCount[j]++] = i;

            double w = edgeValue[i][j];
            sum += w;
            squareSum += w * w;
            ++count;
        }
    }

    if (count) {
        double mean = sum / count;
        edgeDeviation = sqrt(max(0.0, squareSum / count - mean * mean));
    }

    normalizedPairDeviation = sqrt(
        pairSquare / max(1, n * (n - 1))
    );

    for (int i = 0; i < n; ++i) {
        sort(preferredNext[i], preferredNext[i] + nextCount[i],
             [i](int a, int b) {
                 return edgeValue[i][a] > edgeValue[i][b];
             });

        sort(preferredPrev[i], preferredPrev[i] + prevCount[i],
             [i](int a, int b) {
                 return edgeValue[a][i] > edgeValue[b][i];
             });
    }
}

struct Route {
    Permutation task{};
    int position[MAXN] = {};
    int prefixOutput[MAXN] = {};
    int prefixPrice[MAXN] = {};

    i64 cost = 0;
    int gain = 0;
    int risk = 0;

    /** 重新维护受影响区间的逆排列及两个前缀和。 */
    inline void refresh(int left, int right) {
        int os = prefixOutput[left];
        int ps = prefixPrice[left];

        for (int i = left; i < right; ++i) {
            int u = task[i];
            position[u] = i;
            os += outputLength[u];
            ps += inputPrice[u];
            prefixOutput[i + 1] = os;
            prefixPrice[i + 1] = ps;
        }
    }

    /** 从排列重新计算所有累计统计量。 */
    void load(const Permutation &permutation) {
        task = permutation;
        task[n] = n;
        position[n] = n;

        prefixOutput[0] = prefixPrice[0] = 0;
        refresh(0, n);

        cost = fixedCost;
        gain = qualitySum;
        risk = 0;

        for (int i = 0; i < n; ++i) {
            int u = task[i];
            cost += i64(prefixOutput[i]) * inputPrice[u];

            if (i) {
                const Edge &e = edges[task[i - 1]][u];
                gain += e.gain;
                risk += e.risk;
            }
        }
    }

    /** 返回去掉公共常量后的完整对数得分。 */
    inline double score() const {
        if (gain == 0)
            return -1e100;

        return log(double(gain))
             - double(cost) * inverseBudget
             - RISK_FACTOR * risk;
    }
};

Permutation bestPermutation{};
Permutation cheapestPermutation{};
Permutation roundBestPermutation{};

i64 cheapestCost = LLONG_MAX;
double bestScore = NEG;
double roundBestScore = NEG;
bool foundFeasible = false;

/** 分别记录最低费用解、全局合法最优解及本轮合法最优解。 */
inline void remember(const Route &route) {
    if (route.cost < cheapestCost) {
        cheapestCost = route.cost;
        cheapestPermutation = route.task;
    }

    if (route.cost > budget)
        return;

    double score = route.score();

    if (!foundFeasible || score > bestScore + 1e-14) {
        foundFeasible = true;
        bestScore = score;
        bestPermutation = route.task;
    }

    if (score > roundBestScore + 1e-14) {
        roundBestScore = score;
        roundBestPermutation = route.task;
    }
}

/** 独立验证排列、原始时间窗、先后关系和完整费用。 */
bool validate(const Permutation &permutation, bool checkBudget) {
    bool seen[MAXN] = {};
    int pos[MAXN] = {};

    i64 length = initialLength;
    i64 cost = 0;

    for (int i = 0; i < n; ++i) {
        int u = permutation[i];

        if (u < 0 || u >= n || seen[u])
            return false;

        if (i < originalLower[u] || i > originalUpper[u])
            return false;

        seen[u] = true;
        pos[u] = i;

        cost += length * inputPrice[u]
              + i64(outputLength[u]) * outputPrice[u];

        length += outputLength[u];
    }

    for (int u = 0; u < n; ++u)
        for (int v : successors[u])
            if (pos[u] >= pos[v])
                return false;

    return !checkBudget || cost <= budget;
}

/** 使用截止时间饱和条件构造带费用和收益偏好的安全拓扑排列。 */
bool constructRoute(
    Route &route,
    bool backward,
    int mode,
    double adjacencyWeight,
    double noise
) {
    int release[MAXN], due[MAXN], degree[MAXN];
    int deadlineCount[MAXN] = {};
    bool used[MAXN] = {};

    for (int i = 0; i < n; ++i) {
        release[i] = backward
            ? n - 1 - upperBoundPos[i]
            : lowerBoundPos[i];

        due[i] = backward
            ? n - 1 - lowerBoundPos[i]
            : upperBoundPos[i];

        degree[i] = backward
            ? int(successors[i].size())
            : int(predecessors[i].size());

        ++deadlineCount[due[i]];
    }

    Permutation permutation{};
    int previous = n;

    for (int t = 0; t < n; ++t) {
        int limit = n - 1;
        int remaining = 0;

        for (int d = t; d < n; ++d) {
            remaining += deadlineCount[d];

            if (remaining >= d - t + 1) {
                limit = d;
                break;
            }
        }

        int chosen = -1;
        double bestPriority = NEG;

        for (int u = 0; u < n; ++u) {
            if (used[u] || degree[u] != 0 ||
                release[u] > t || due[u] > limit)
                continue;

            double priority;

            if (mode == 0) {
                priority = -double(due[u]);
            } else {
                double rank = mode == 1
                    ? smithRank[u]
                    : (backward ? backwardRank[u] : forwardRank[u]);

                priority = backward ? rank : -rank;

                if (previous != n) {
                    double link = backward
                        ? edgeValue[u][previous]
                        : edgeValue[previous][u];

                    priority += adjacencyWeight * link
                              / max(15.0, edgeDeviation);
                }

                if (mode >= 3) {
                    priority -= 0.12 * double(due[u] - t) / n;
                    int unlock = backward
                        ? int(predecessors[u].size())
                        : int(successors[u].size());

                    priority += 0.018 * log1p(double(unlock));
                }

                if (noise > 0)
                    priority += noise * rng.real();
            }

            if (priority > bestPriority) {
                bestPriority = priority;
                chosen = u;
            }
        }

        if (chosen < 0)
            return false;

        used[chosen] = true;
        --deadlineCount[due[chosen]];

        permutation[backward ? n - 1 - t : t] = chosen;

        if (backward) {
            for (int v : predecessors[chosen])
                --degree[v];
        } else {
            for (int v : successors[chosen])
                --degree[v];
        }

        previous = chosen;
    }

    route.load(permutation);
    remember(route);
    return true;
}

struct Move {
    int a, b, c, d;
};

struct Change {
    i64 cost;
    int gain;
    int risk;
};

/** 判断半开位置区间是否能整体平移指定距离。 */
inline bool windowAllows(
    const Route &route, int left, int right, int shift
) {
    if (shift > 0) {
        for (int i = left; i < right; ++i)
            if (upperBoundPos[route.task[i]] < i + shift)
                return false;
    } else if (shift < 0) {
        for (int i = right - 1; i >= left; --i)
            if (lowerBoundPos[route.task[i]] > i + shift)
                return false;
    }

    return true;
}

/** 检查块交换中发生方向翻转的所有先后关系。 */
inline bool legalMove(const Route &route, const Move &move) {
    int a = move.a, b = move.b, c = move.c, d = move.d;
    int lenA = b - a, lenC = d - c;

    if (upperBoundPos[route.task[a]] < a + d - b ||
        lowerBoundPos[route.task[d - 1]] > d - 1 + a - c)
        return false;

    if (!windowAllows(route, a, b, d - b) ||
        !windowAllows(route, c, d, a - c))
        return false;

    if (b < c && lenA != lenC &&
        !windowAllows(route, b, c, lenC - lenA))
        return false;

    if (edgeCount == 0)
        return true;

    if (b == c) {
        if (lenA <= lenC) {
            for (int i = a; i < b; ++i) {
                for (int v : successors[route.task[i]]) {
                    int p = route.position[v];
                    if (p >= b && p < d)
                        return false;
                }
            }
        } else {
            for (int i = c; i < d; ++i) {
                for (int v : predecessors[route.task[i]]) {
                    int p = route.position[v];
                    if (p >= a && p < b)
                        return false;
                }
            }
        }
    } else {
        for (int i = a; i < b; ++i) {
            for (int v : successors[route.task[i]]) {
                int p = route.position[v];
                if (p >= b && p < d)
                    return false;
            }
        }

        for (int i = c; i < d; ++i) {
            for (int v : predecessors[route.task[i]]) {
                int p = route.position[v];
                if (p >= a && p < c)
                    return false;
            }
        }
    }

    return true;
}

/** 计算一个切口改变连接目标之后产生的相邻边增量。 */
inline void reconnect(
    const Route &route, int cut, int target, Change &change
) {
    int u = cut == 0 ? n : route.task[cut - 1];

    const Edge &oldEdge = edges[u][route.task[cut]];
    const Edge &newEdge = edges[u][route.task[target]];

    change.gain += newEdge.gain - oldEdge.gain;
    change.risk += newEdge.risk - oldEdge.risk;
}

/** 使用区间前缀和及三条或四条边计算精确移动增量。 */
inline Change evaluateMove(const Route &route, const Move &move) {
    int a = move.a, b = move.b, c = move.c, d = move.d;

    i64 oa = route.prefixOutput[b] - route.prefixOutput[a];
    i64 pa = route.prefixPrice[b] - route.prefixPrice[a];
    i64 oc = route.prefixOutput[d] - route.prefixOutput[c];
    i64 pc = route.prefixPrice[d] - route.prefixPrice[c];

    Change change{oc * pa - oa * pc, 0, 0};

    if (b == c) {
        reconnect(route, a, b, change);
        reconnect(route, b, d, change);
        reconnect(route, d, a, change);
    } else {
        i64 ob = route.prefixOutput[c] - route.prefixOutput[b];
        i64 pb = route.prefixPrice[c] - route.prefixPrice[b];

        change.cost += ob * pa - oa * pb + oc * pb - ob * pc;

        reconnect(route, a, c, change);
        reconnect(route, c, a, change);
        reconnect(route, b, d, change);
        reconnect(route, d, b, change);
    }

    return change;
}

/** 执行块交换并增量修复排列状态。 */
inline void applyMove(
    Route &route, const Move &move, const Change &change
) {
    int a = move.a, b = move.b, c = move.c, d = move.d;
    int lenA = b - a, lenB = c - b, lenC = d - c;

    int *p = route.task.data();

    if (lenA == lenC) {
        for (int i = 0; i < lenA; ++i)
            swap(p[a + i], p[c + i]);
    } else {
        int buffer[MAXN];

        memcpy(buffer, p + c, sizeof(int) * lenC);

        if (lenB)
            memcpy(buffer + lenC, p + b, sizeof(int) * lenB);

        memcpy(buffer + lenC + lenB, p + a, sizeof(int) * lenA);
        memcpy(p + a, buffer, sizeof(int) * (d - a));
    }

    route.refresh(a, d);
    route.cost += change.cost;
    route.gain += change.gain;
    route.risk += change.risk;
}

/** 在收益单位下计算对数得分变化及超预算惩罚。 */
inline double objectiveChange(
    const Route &route,
    const Change &change,
    bool costOnly,
    double penalty
) {
    if (costOnly)
        return -double(change.cost) * costNormalization;

    double oldGain = max(0.001, double(route.gain));
    double newGain = max(0.001, double(route.gain + change.gain));
    double middleGain = 0.5 * (oldGain + newGain);

    double difference = newGain - oldGain;
    double relative = difference / middleGain;

    double gainTerm;

    if (abs(relative) < 0.04) {
        double square = relative * relative;
        gainTerm = difference
                 * (1.0 + square / 12.0 + square * square / 80.0);
    } else {
        gainTerm = middleGain * log(newGain / oldGain);
    }

    double effectiveCost = double(change.cost);

    if (penalty > 0.0) {
        i64 oldExcess = max<i64>(0, route.cost - budget);
        i64 newExcess =
            max<i64>(0, route.cost + change.cost - budget);

        effectiveCost += penalty * double(newExcess - oldExcess);
    }

    return 0.001 * (
        gainTerm
        - middleGain * (
            effectiveCost * inverseBudget
            + change.risk * RISK_FACTOR
        )
    );
}

/** 按多个距离尺度采样移动半径。 */
inline int randomDistance(int maximum) {
    int type = rng.pick(100);
    int cap;

    if (type < 14)
        cap = 3;
    else if (type < 32)
        cap = 8;
    else if (type < 52)
        cap = 20;
    else if (type < 70)
        cap = 48;
    else if (type < 84)
        cap = 105;
    else
        cap = maximum;

    return 1 + rng.pick(min(maximum, cap));
}

/** 偏向短块，同时保留较长连续块移动的机会。 */
inline int randomBlockLength() {
    int type = rng.pick(100);

    if (type < 45)
        return 1;
    if (type < 65)
        return 2;
    if (type < 80)
        return 3 + rng.pick(3);
    if (type < 92)
        return 6 + rng.pick(6);

    return 12 + rng.pick(25);
}

/** 从未被固定任务占用的位置中均匀选择一个位置。 */
inline int randomMovablePosition() {
    return movablePositions[rng.pick(int(movablePositions.size()))];
}

/** 通过弱相邻边锦标赛选取值得重新连接的切口。 */
inline int selectWeakCut(const Route &route) {
    int i = 1 + rng.pick(n - 1);

    double weight = edgeValue[route.task[i - 1]][route.task[i]];

    int trials = 1 + rng.pick(5);

    for (int k = 0; k < trials; ++k) {
        int j = 1 + rng.pick(n - 1);
        double candidate = edgeValue[route.task[j - 1]][route.task[j]];

        if (candidate < weight) {
            i = j;
            weight = candidate;
        }
    }

    return i;
}

/** 构造随机插入、单点交换和不等长块交换。 */
inline bool randomMove(const Route &route, Move &move) {
    int i = randomMovablePosition();
    int u = route.task[i];

    bool right = (rng.next() & 1) != 0;

    int rightRoom = upperBoundPos[u] - i;
    int leftRoom = i - lowerBoundPos[u];

    if ((right && rightRoom == 0) || (!right && leftRoom == 0))
        right = !right;

    int room = right ? rightRoom : leftRoom;

    if (room <= 0)
        return false;

    int distance = randomDistance(room);
    int type = rng.pick(100);

    if (type < 23) {
        int j = right ? i + distance : i - distance;
        int a = min(i, j), c = max(i, j);
        move = {a, a + 1, c, c + 1};
        return true;
    }

    int roomForBlock = right ? n - i - distance : i + 1 - distance;
    int length = min(randomBlockLength(), roomForBlock);

    if (length <= 0)
        return false;

    int oppositeLength = distance;

    if (type >= 78) {
        if (type < 91) {
            length = min(length, distance);
            oppositeLength = length;
        } else {
            oppositeLength = min(distance, randomBlockLength());
        }
    }

    if (right) {
        int a = i;
        int b = a + length;
        int d = b + distance;
        move = {a, b, d - oppositeLength, d};
    } else {
        int d = i + 1;
        int c = d - length;
        int a = c - distance;
        move = {a, a + oppositeLength, c, d};
    }

    return true;
}

/** 根据高价值有向边构造能够生成该边的三切口移动或交换。 */
inline bool guidedMove(const Route &route, Move &move) {
    int cut;

    if (rng.pick(100) < 55)
        cut = selectWeakCut(route);
    else
        cut = randomMovablePosition() + rng.pick(2);

    bool outgoing = (rng.next() & 1) != 0;

    if (cut == 0)
        outgoing = false;
    if (cut == n)
        outgoing = true;

    int x = -1, y = -1;

    for (int trial = 0; trial < 3; ++trial) {
        int source = outgoing
            ? route.task[cut - 1]
            : route.task[cut];

        int count = outgoing ? nextCount[source] : prevCount[source];

        if (!count)
            return false;

        int cap = min(count, rng.pick(100) < 70 ? 12 : 48);
        int index = rng.pick(cap);

        if (rng.next() & 1)
            index = min(index, rng.pick(cap));

        if (outgoing) {
            int v = preferredNext[source][index];
            x = cut;
            y = route.position[v];
        } else {
            int u = preferredPrev[source][index];
            x = route.position[u] + 1;
            y = cut;
        }

        if (x != y)
            break;
    }

    if (x == y || x < 0 || y < 0)
        return false;

    if (rng.pick(100) < 28) {
        bool swapRight = (rng.next() & 1) != 0;

        int i = swapRight ? x : x - 1;
        int j = swapRight ? y : y - 1;

        if (i >= 0 && j >= 0 && i < n && j < n && i != j) {
            int a = min(i, j), c = max(i, j);
            move = {a, a + 1, c, c + 1};
            return true;
        }
    }

    if (x > y) {
        int room = x - y - 1;

        if (room <= 0)
            return false;

        int offset = randomDistance(room);
        int z = (rng.next() & 1) ? y + offset : x - offset;

        move = {y, z, z, x};
    } else {
        bool extendLeft = (rng.next() & 1) != 0;

        if (x == 0)
            extendLeft = false;
        if (y == n)
            extendLeft = true;

        if (extendLeft) {
            if (x == 0)
                return false;

            int z = x - randomDistance(x);
            move = {z, x, x, y};
        } else {
            if (y == n)
                return false;

            int z = y + randomDistance(n - y);
            move = {x, y, y, z};
        }
    }

    return true;
}

/** 使用精确的 Metropolis 判据接受改善或有限度的下降移动。 */
inline bool metropolis(double delta, double temperature) {
    if (delta >= 0.0)
        return true;

    if (delta < -23.0 * temperature)
        return false;

    return rng.real() < exp(delta / temperature);
}

/** 检查并评价一个短区间翻转，适合近对称的相邻权重。 */
bool tryReverse(
    Route &route,
    bool costOnly,
    double penalty,
    double temperature,
    int &valid,
    int &accepted
) {
    if (n < 3)
        return false;

    int length = min(n, 3 + rng.pick(10));

    if (rng.pick(100) < 10)
        length = min(n, 10 + rng.pick(35));

    int a = rng.pick(n - length + 1);
    int d = a + length;

    Change change{0, 0, 0};

    i64 os = 0, ps = 0;

    for (int i = a; i < d; ++i) {
        int u = route.task[i];
        int target = a + d - 1 - i;

        if (target < lowerBoundPos[u] || target > upperBoundPos[u])
            return false;

        for (int v : successors[u])
            if (route.position[v] < d)
                return false;

        change.cost += i64(outputLength[u]) * ps
                     - os * inputPrice[u];

        os += outputLength[u];
        ps += inputPrice[u];

        if (i > a) {
            int v = route.task[i - 1];

            change.gain += edges[u][v].gain - edges[v][u].gain;
            change.risk += edges[u][v].risk - edges[v][u].risk;
        }
    }

    int left = a ? route.task[a - 1] : n;
    int right = route.task[d];
    int first = route.task[a];
    int last = route.task[d - 1];

    change.gain += edges[left][last].gain + edges[first][right].gain
                 - edges[left][first].gain - edges[last][right].gain;

    change.risk += edges[left][last].risk + edges[first][right].risk
                 - edges[left][first].risk - edges[last][right].risk;

    ++valid;

    double delta = objectiveChange(route, change, costOnly, penalty);

    if (!metropolis(delta, temperature))
        return false;

    reverse(route.task.begin() + a, route.task.begin() + d);
    route.refresh(a, d);

    route.cost += change.cost;
    route.gain += change.gain;
    route.risk += change.risk;

    if (abs(delta) > 1e-10)
        ++accepted;

    remember(route);
    return true;
}

/** 多尺度模拟退火，根据接受率和超预算频率动态修正温度及惩罚。 */
void anneal(
    Route &route,
    double stop,
    bool costOnly,
    double heat,
    double &penalty
) {
    double start = elapsedMS();
    double duration = stop - start;

    if (duration <= 0.05 || movablePositions.empty())
        return;

    double costScale = typicalPairCost * inverseBudget
                     * max(1.0, route.gain * 0.001)
                     * normalizedPairDeviation;

    double highTemperature = costOnly
        ? max(0.005, 2.8 * normalizedPairDeviation)
        : max({0.0005, 0.53 * edgeDeviation, 2.3 * costScale});

    highTemperature *= heat;

    double logarithmicCooling = costOnly ? -6.8 : -3.65;
    double adjustment = 0.0;

    int valid = 0, accepted = 0;
    int overBudget = 0, observations = 0;
    int batch = 0;

    for (;;) {
        double now = elapsedMS();

        if (now >= stop)
            break;

        double progress = (now - start) / duration;

        double temperature = highTemperature
            * exp(logarithmicCooling * progress + adjustment);

        temperature = max(1e-11, temperature);

        for (int iteration = 0; iteration < 512; ++iteration) {
            int type = rng.pick(100);

            if (type < 3) {
                tryReverse(
                    route, costOnly, penalty, temperature,
                    valid, accepted
                );
                continue;
            }

            Move move;

            bool generated = type < 30
                ? guidedMove(route, move)
                : randomMove(route, move);

            if (!generated || !legalMove(route, move))
                continue;

            Change change = evaluateMove(route, move);

            double delta =
                objectiveChange(route, change, costOnly, penalty);

            ++valid;

            if (!metropolis(delta, temperature))
                continue;

            if (abs(delta) > 1e-10)
                ++accepted;

            applyMove(route, move, change);
            remember(route);
        }

        ++batch;
        ++observations;

        if (route.cost > budget)
            ++overBudget;

        if (costOnly && foundFeasible)
            return;

        if ((batch & 7) == 0) {
            if (valid >= 100 && progress < 0.86) {
                double rate = double(accepted + 1) / (valid + 10.0);

                double target = costOnly
                    ? 0.115 * exp(-4.5 * progress)
                    : 0.070 * exp(-4.7 * progress);

                if (heat < 0.8)
                    target *= 0.60;

                double correction =
                    clamp(0.085 * log(target / rate), -0.18, 0.18);

                adjustment = clamp(
                    adjustment + correction, -1.65, 1.35
                );
            }

            if (!costOnly && observations) {
                double excessRate = double(overBudget) / observations;

                if (excessRate > 0.70)
                    penalty = (penalty + 1.0) * 1.28 - 1.0;
                else if (excessRate > 0.35)
                    penalty = (penalty + 1.0) * 1.09 - 1.0;
                else if (excessRate < 0.08)
                    penalty *= 0.86;

                if (progress > 0.88 && route.cost > budget)
                    penalty = max(2.0, penalty * 1.15);

                penalty = clamp(penalty, 0.03, 1e10);
            }

            valid = accepted = 0;
            observations = overBudget = 0;
        }
    }
}

/** 在硬预算下比较候选移动，费用搜索阶段只比较费用。 */
inline double descentValue(
    const Route &route, const Change &change, bool costOnly
) {
    if (costOnly)
        return -double(change.cost) * costNormalization;

    if (route.cost + change.cost > budget)
        return NEG;

    return objectiveChange(route, change, false, 0.0);
}

/** 枚举一个切口两侧的可行连续块，执行该切口最佳改善移动。 */
bool rotationDescent(
    Route &route, double stop, bool costOnly, int shortLimit
) {
    if (n <= 1)
        return false;

    bool improved = false;
    int start = rng.pick(n - 1);

    for (int step = 0; step < n - 1; ++step) {
        if (elapsedMS() >= stop)
            break;

        int b = 1 + (start + step) % (n - 1);
        int maxEnd = n;

        double best = 1e-11;
        Move bestMove{};
        Change bestChange{};

        for (int a = b - 1; a >= 0; --a) {
            int u = route.task[a];

            maxEnd = min(maxEnd, b + upperBoundPos[u] - a);

            for (int v : successors[u]) {
                int p = route.position[v];

                if (p >= b)
                    maxEnd = min(maxEnd, p);
            }

            if (maxEnd <= b)
                break;

            int leftLength = b - a;

            if (b - lowerBoundPos[route.task[b]] < leftLength)
                break;

            int end = maxEnd;

            if (leftLength > shortLimit)
                end = min(end, b + shortLimit);

            for (int z = b; z < end; ++z) {
                if (z - lowerBoundPos[route.task[z]] < leftLength)
                    break;

                Move candidate{a, b, b, z + 1};
                Change change = evaluateMove(route, candidate);

                double value = descentValue(route, change, costOnly);

                if (value > best) {
                    best = value;
                    bestMove = candidate;
                    bestChange = change;
                }
            }
        }

        if (best > 1e-11) {
            applyMove(route, bestMove, bestChange);
            remember(route);
            improved = true;

            if (costOnly && foundFeasible)
                return true;
        }
    }

    return improved;
}

/** 使用直接前驱和后继的位置界枚举所有合法的单点交换。 */
bool swapDescent(Route &route, double stop, bool costOnly) {
    if (n <= 1)
        return false;

    bool improved = false;
    int start = rng.pick(n - 1);

    for (int step = 0; step < n - 1; ++step) {
        if ((step & 15) == 0 && elapsedMS() >= stop)
            break;

        int i = (start + step) % (n - 1);
        int u = route.task[i];

        int last = upperBoundPos[u];

        for (int v : successors[u])
            last = min(last, route.position[v] - 1);

        double best = 1e-11;
        Move bestMove{};
        Change bestChange{};

        for (int j = i + 1; j <= last; ++j) {
            int v = route.task[j];

            if (lowerBoundPos[v] > i)
                continue;

            bool possible = true;

            for (int p : predecessors[v]) {
                if (route.position[p] >= i) {
                    possible = false;
                    break;
                }
            }

            if (!possible)
                continue;

            Move candidate{i, i + 1, j, j + 1};
            Change change = evaluateMove(route, candidate);

            double value = descentValue(route, change, costOnly);

            if (value > best) {
                best = value;
                bestMove = candidate;
                bestChange = change;
            }
        }

        if (best > 1e-11) {
            applyMove(route, bestMove, bestChange);
            remember(route);
            improved = true;

            if (costOnly && foundFeasible)
                return true;
        }
    }

    return improved;
}

/** 交替执行交换和块旋转下降，直到局部稳定或到达时限。 */
void localDescent(
    Route &route, double stop, bool costOnly, int shortLimit
) {
    int passes = 0;

    while (elapsedMS() < stop && passes < 8) {
        bool changed = swapDescent(route, stop, costOnly);

        if (costOnly && foundFeasible)
            break;

        changed |= rotationDescent(route, stop, costOnly, shortLimit);

        if (!changed || (costOnly && foundFeasible))
            break;

        ++passes;
    }
}

/** 小规模实例中，用任务集合动态规划精确求最低费用排列。 */
void exactMinimumCost(double stop) {
    if (n > 22 || elapsedMS() >= stop)
        return;

    int states = 1 << n;
    int full = states - 1;

    vector<i64> dp(states, LLONG_MAX);
    vector<int> totalOutput(states, 0);
    vector<unsigned char> parent(states, 255);

    int need[23] = {};
    int allowed[23] = {};

    for (int i = 0; i < n; ++i) {
        for (int v : predecessors[i])
            need[i] |= 1 << v;

        for (int t = lowerBoundPos[i]; t <= upperBoundPos[i]; ++t)
            allowed[t] |= 1 << i;
    }

    dp[0] = fixedCost;

    for (int mask = 0; mask < full; ++mask) {
        if ((mask & 8191) == 0 && elapsedMS() >= stop)
            return;

        if (mask) {
            int bit = mask & -mask;
            int i = __builtin_ctz(unsigned(bit));

            totalOutput[mask] =
                totalOutput[mask ^ bit] + outputLength[i];
        }

        if (dp[mask] == LLONG_MAX)
            continue;

        int t = __builtin_popcount(unsigned(mask));
        int choices = allowed[t] & (full ^ mask);

        while (choices) {
            int bit = choices & -choices;
            choices ^= bit;

            int u = __builtin_ctz(unsigned(bit));

            if ((mask & need[u]) != need[u])
                continue;

            int next = mask | bit;

            i64 value = dp[mask]
                      + i64(totalOutput[mask]) * inputPrice[u];

            if (value < dp[next]) {
                dp[next] = value;
                parent[next] = static_cast<unsigned char>(u);
            }
        }
    }

    if (dp[full] == LLONG_MAX)
        return;

    Permutation permutation{};
    int mask = full;

    for (int t = n - 1; t >= 0; --t) {
        int u = parent[mask];

        if (u >= n)
            return;

        permutation[t] = u;
        mask ^= 1 << u;
    }

    Route candidate;
    candidate.load(permutation);
    remember(candidate);
}

struct Block {
    int left, right;
    int first, last;
    int length;
    int output, price;
    int earliest, latest;
    int needMask, needFixed;
};

static double dpValue[MAXCELLS];
static unsigned char dpParent[MAXCELLS];
static int dpEnds[MAXCELLS];
static int subsetLength[1 << MAXK];
static int subsetOutput[1 << MAXK];

using Interval = pair<int, int>;

/** 将连续任务压缩为一个具有统一起点约束的有向块。 */
inline Block makeBlock(const Route &route, int l, int r) {
    Block block{};

    block.left = l;
    block.right = r;
    block.length = r - l;
    block.first = route.task[l];
    block.last = route.task[r - 1];

    block.output = route.prefixOutput[r] - route.prefixOutput[l];
    block.price = route.prefixPrice[r] - route.prefixPrice[l];

    block.earliest = 0;
    block.latest = n - block.length;

    for (int i = l; i < r; ++i) {
        int u = route.task[i];

        block.earliest =
            max(block.earliest, lowerBoundPos[u] - (i - l));

        block.latest =
            min(block.latest, upperBoundPos[u] - (i - l));
    }

    return block;
}

/** 计算线性化目标中的单条相邻边价值。 */
inline double linearEdge(
    int u, int v, bool costOnly, double referenceGain
) {
    if (costOnly)
        return 0.0;

    return edges[u][v].gain
         - referenceGain * RISK_FACTOR * edges[u][v].risk;
}

/*
对自由块和固定链进行联合子集动态规划。
状态为已使用自由块集合、固定链前缀长度以及最后一个块。
每个候选放置位置由集合总长度唯一确定。
*/
bool blockDP(
    const Route &source,
    Route &result,
    int left,
    int right,
    const vector<Interval> &pieces,
    bool costOnly,
    double multiplier,
    double stop
) {
    int k = int(pieces.size());

    if (k < 1 || k > MAXK || elapsedMS() >= stop)
        return false;

    Block blocks[MAXN];
    int owner[MAXN];

    fill(owner, owner + n, -1);

    int fixedCount = 0;
    int index = 0;

    for (int i = left; i < right;) {
        int id, end;

        if (index < k && pieces[index].first == i) {
            id = index;
            end = pieces[index].second;
            ++index;
        } else {
            id = k + fixedCount++;
            end = i + 1;
        }

        blocks[id] = makeBlock(source, i, end);

        for (int p = i; p < end; ++p)
            owner[source.task[p]] = id;

        i = end;
    }

    if (index != k)
        return false;

    int masks = 1 << k;
    int full = masks - 1;
    int stride = k + 1;

    i64 stateCount64 = i64(fixedCount + 1) * masks;

    if (stateCount64 * stride > MAXCELLS)
        return false;

    int stateCount = int(stateCount64);

    for (int i = 0; i < k + fixedCount; ++i) {
        Block &block = blocks[i];

        for (int p = block.left; p < block.right; ++p) {
            int u = source.task[p];

            for (int v : predecessors[u]) {
                int j = owner[v];

                if (j < 0 || j == i)
                    continue;

                if (j < k)
                    block.needMask |= 1 << j;
                else
                    block.needFixed = max(block.needFixed, j - k + 1);
            }
        }
    }

    subsetLength[0] = 0;
    subsetOutput[0] = 0;

    for (int mask = 1; mask < masks; ++mask) {
        int bit = mask & -mask;
        int j = __builtin_ctz(unsigned(bit));

        subsetLength[mask] =
            subsetLength[mask ^ bit] + blocks[j].length;

        subsetOutput[mask] =
            subsetOutput[mask ^ bit] + blocks[j].output;
    }

    fill(dpEnds, dpEnds + stateCount, 0);

    dpEnds[0] = 1 << k;
    dpValue[k] = 0.0;

    int leftTask = left ? source.task[left - 1] : n;
    int rightTask = source.task[right];

    double reference = max(0.001, double(source.gain));

    double costWeight = costOnly
        ? 1.0
        : reference * inverseBudget * multiplier;

    double transition[MAXK + 1][MAXK + 1];

    int fixedOutput = 0;

    for (int t = 0; t <= fixedCount; ++t) {
        if (t)
            fixedOutput += blocks[k + t - 1].output;

        for (int i = 0; i <= k; ++i) {
            int u = i == k
                ? (t ? blocks[k + t - 1].last : leftTask)
                : blocks[i].last;

            for (int j = 0; j <= k; ++j) {
                int v = j == k
                    ? (t < fixedCount ? blocks[k + t].first : rightTask)
                    : blocks[j].first;

                transition[i][j] =
                    linearEdge(u, v, costOnly, reference);
            }
        }

        for (int mask = 0; mask < masks; ++mask) {
            int state = t * masks + mask;

            if ((state & 4095) == 0 && elapsedMS() >= stop)
                return false;

            int endings = dpEnds[state];

            if (!endings)
                continue;

            int position = left + t + subsetLength[mask];
            int accumulatedOutput = fixedOutput + subsetOutput[mask];

            int choices = full ^ mask;

            if (t < fixedCount)
                choices |= 1 << k;

            const double *current = dpValue + state * stride;

            while (choices) {
                int bit = choices & -choices;
                choices ^= bit;

                int j = __builtin_ctz(unsigned(bit));

                const Block &block =
                    blocks[j == k ? k + t : j];

                if (position < block.earliest ||
                    position > block.latest ||
                    t < block.needFixed ||
                    (mask & block.needMask) != block.needMask)
                    continue;

                int nextState = state + (j == k ? masks : bit);

                double maximum = NEG;
                int previous = -1;

                int previousChoices = endings;

                while (previousChoices) {
                    int oldBit = previousChoices & -previousChoices;
                    previousChoices ^= oldBit;

                    int i = __builtin_ctz(unsigned(oldBit));

                    double candidate =
                        current[i] + transition[i][j];

                    if (candidate > maximum) {
                        maximum = candidate;
                        previous = i;
                    }
                }

                if (previous < 0)
                    continue;

                int cell = nextState * stride + j;

                dpValue[cell] = maximum
                    - costWeight * double(accumulatedOutput) * block.price;

                dpParent[cell] = static_cast<unsigned char>(previous);
                dpEnds[nextState] |= bit;
            }
        }
    }

    int finalState = stateCount - 1;
    int endings = dpEnds[finalState];

    double maximum = NEG;
    int last = -1;

    while (endings) {
        int bit = endings & -endings;
        endings ^= bit;

        int j = __builtin_ctz(unsigned(bit));

        int u = j == k
            ? (fixedCount ? blocks[k + fixedCount - 1].last : leftTask)
            : blocks[j].last;

        double value =
            dpValue[finalState * stride + j]
            + linearEdge(u, rightTask, costOnly, reference);

        if (value > maximum) {
            maximum = value;
            last = j;
        }
    }

    if (last < 0)
        return false;

    Permutation permutation = source.task;

    int t = fixedCount;
    int mask = full;
    int position = right;

    while (mask || t) {
        int state = t * masks + mask;
        int previous = dpParent[state * stride + last];

        int id;

        if (last == k) {
            if (t <= 0)
                return false;

            --t;
            id = k + t;
        } else {
            if (!(mask & (1 << last)))
                return false;

            mask ^= 1 << last;
            id = last;
        }

        const Block &block = blocks[id];

        position -= block.length;

        if (position < left)
            return false;

        memcpy(
            permutation.data() + position,
            source.task.data() + block.left,
            sizeof(int) * block.length
        );

        last = previous;
    }

    if (position != left)
        return false;

    result.load(permutation);
    return true;
}

/** 对较小实例使用完整子集目标优化，并尝试不同预算乘子。 */
void fullSmallDP(double stop) {
    vector<Interval> pieces;

    if (n <= MAXK) {
        for (int i = 0; i < n; ++i)
            pieces.emplace_back(i, i + 1);
    } else if (!movablePositions.empty() &&
               movablePositions.size() <= MAXK) {
        for (int i : movablePositions)
            pieces.emplace_back(i, i + 1);
    } else {
        return;
    }

    int k = int(pieces.size());

    if (!k)
        return;

    if (i64(n - k + 1) * (1 << k) * (k + 1) > MAXCELLS)
        return;

    Route current;
    current.load(foundFeasible ? bestPermutation : cheapestPermutation);

    double low = 1.0, high = 1.0;
    double multiplier = 1.0;

    for (int iteration = 0; iteration < 15; ++iteration) {
        if (elapsedMS() >= stop)
            break;

        Route candidate;

        if (!blockDP(
                current, candidate, 0, n, pieces,
                false, multiplier, stop))
            break;

        remember(candidate);

        if (candidate.cost > budget) {
            low = multiplier;

            if (high <= low)
                high = min(1e12, low * 4.0);

            multiplier = high;
        } else {
            if (multiplier == 1.0 &&
                candidate.gain == current.gain)
                break;

            if (multiplier > 1.0) {
                high = multiplier;
                multiplier = sqrt(low * high);
            }

            current = candidate;
        }
    }
}

/** 为连续区间动态规划优先选择价值较低的连接边作为切口。 */
void chooseContiguousBlocks(
    const Route &route,
    int &left,
    int &right,
    vector<Interval> &pieces
) {
    int k = min(n, 8 + rng.pick(5));

    int span = k;
    int type = rng.pick(100);

    if (type >= 30 && type < 62)
        span += rng.pick(k + 1);
    else if (type >= 62 && type < 88)
        span += rng.pick(4 * k + 1);
    else if (type >= 88)
        span += rng.pick(10 * k + 1);

    span = min(span, n);

    if (rng.pick(100) < 58) {
        int center = selectWeakCut(route);

        left = clamp(
            center - rng.pick(span),
            0, n - span
        );
    } else {
        left = rng.pick(n - span + 1);
    }

    right = left + span;

    int cuts[MAXN];
    int count = 0;

    for (int i = left + 1; i < right; ++i)
        cuts[count++] = i;

    vector<int> selected;
    selected.reserve(k + 1);
    selected.push_back(left);

    int tournament = 1 + rng.pick(5);

    for (int i = 0; i < k - 1; ++i) {
        int bestIndex = rng.pick(count);

        for (int trial = 1; trial < tournament; ++trial) {
            int other = rng.pick(count);
            int x = cuts[bestIndex], y = cuts[other];

            if (edgeValue[route.task[y - 1]][route.task[y]] <
                edgeValue[route.task[x - 1]][route.task[x]])
                bestIndex = other;
        }

        selected.push_back(cuts[bestIndex]);
        cuts[bestIndex] = cuts[--count];
    }

    selected.push_back(right);
    sort(selected.begin(), selected.end());

    for (int i = 0; i < k; ++i)
        pieces.emplace_back(selected[i], selected[i + 1]);
}

/** 选择若干分散的小块，允许动态规划同时寻找其最佳重新插入位置。 */
void chooseScatteredBlocks(
    const Route &route,
    int &left,
    int &right,
    vector<Interval> &pieces
) {
    int span;

    switch (rng.pick(5)) {
        case 0:
            span = 12 + rng.pick(21);
            break;
        case 1:
        case 2:
            span = 30 + rng.pick(71);
            break;
        case 3:
            span = 80 + rng.pick(151);
            break;
        default:
            span = n;
            break;
    }

    span = min(n, span);

    int center = rng.pick(100) < 55
        ? selectWeakCut(route)
        : randomMovablePosition();

    left = clamp(center - rng.pick(span), 0, n - span);
    right = left + span;

    int candidates[MAXN];
    int count = 0;

    for (int i = left; i < right; ++i) {
        int u = route.task[i];

        if (lowerBoundPos[u] < upperBoundPos[u])
            candidates[count++] = i;
    }

    if (!count)
        return;

    int k = span > 200
        ? 4 + rng.pick(3)
        : (span > 65 ? 5 + rng.pick(3) : 6 + rng.pick(3));

    k = min(k, count);

    int selected[MAXK];
    int tournament = 1 + rng.pick(5);

    for (int i = 0; i < k; ++i) {
        int bestIndex = rng.pick(count);
        double best = 1e200;

        for (int trial = 0; trial < tournament; ++trial) {
            int id = rng.pick(count);
            int p = candidates[id];
            int u = route.task[p];

            double value = 0.0;

            if (p > 0)
                value += edgeValue[route.task[p - 1]][u];

            if (p + 1 < n)
                value += edgeValue[u][route.task[p + 1]];

            if (value < best) {
                best = value;
                bestIndex = id;
            }
        }

        selected[i] = candidates[bestIndex];
        candidates[bestIndex] = candidates[--count];
    }

    sort(selected, selected + k);

    for (int i = 0; i < k; ++i) {
        int p = selected[i];
        int limit = i + 1 < k ? selected[i + 1] : right;

        int length = rng.pick(100) < 65
            ? 1
            : min(6, randomBlockLength());

        pieces.emplace_back(p, min(limit, p + length));
    }
}

/** 反复执行精确块邻域搜索，并按真实得分接受改进。 */
void dynamicPolish(
    Route &route, double stop, bool costOnly, double penalty
) {
    int failures = 0;

    while (elapsedMS() < stop) {
        vector<Interval> pieces;
        pieces.reserve(MAXK);

        int left = 0, right = n;

        if (rng.pick(100) < 63)
            chooseContiguousBlocks(route, left, right, pieces);
        else
            chooseScatteredBlocks(route, left, right, pieces);

        if (pieces.empty())
            continue;

        double multiplier = 1.0;

        if (!costOnly) {
            double slack = double(budget - route.cost) * inverseBudget;

            if (slack < 0.003 && rng.pick(100) < 45)
                multiplier += min(1e8, penalty) * rng.real();
            else if (rng.pick(100) < 18)
                multiplier = exp(0.7 * (rng.real() - 0.5));
        }

        Route candidate;

        if (!blockDP(
                route, candidate, left, right,
                pieces, costOnly, multiplier, stop))
            continue;

        remember(candidate);

        if (costOnly && foundFeasible) {
            route.load(bestPermutation);
            return;
        }

        if (!costOnly && candidate.cost > budget &&
            elapsedMS() < stop && rng.pick(100) < 70) {

            double extra = max(1.0, penalty);

            if (candidate.cost > route.cost) {
                Change difference{
                    candidate.cost - route.cost,
                    candidate.gain - route.gain,
                    candidate.risk - route.risk
                };

                double advantage =
                    objectiveChange(route, difference, false, 0.0);

                double costUnit =
                    double(difference.cost) * inverseBudget
                    * max(0.001, route.gain * 0.001);

                if (advantage > 0.0 && costUnit > 0.0)
                    extra = max(0.1, 1.1 * advantage / costUnit);
            }

            Route alternative;

            if (blockDP(
                    route, alternative, left, right, pieces,
                    false, multiplier + extra, stop)) {
                remember(alternative);

                if (alternative.cost <= budget)
                    candidate = alternative;
            }
        }

        bool better;

        if (costOnly) {
            better = candidate.cost < route.cost;
        } else {
            better = candidate.cost <= budget &&
                     candidate.score() > route.score() + 1e-13;
        }

        if (better) {
            route = candidate;
            failures = 0;
        } else {
            ++failures;
        }

        if (failures >= 90) {
            if (costOnly)
                route.load(cheapestPermutation);
            else if (foundFeasible)
                route.load(bestPermutation);

            failures = 0;
        }
    }
}

/** 生成多种费用主导和相邻收益主导的初始排列。 */
void initializeSolutions(double stop) {
    Route route;

    constructRoute(route, false, 0, 0.0, 0.0);

    for (int pass = 0; pass < 24 && elapsedMS() < stop; ++pass) {
        bool backward = pass & 1;

        int mode;
        double adjacency, noise;

        if (pass < 2) {
            mode = 1;
            adjacency = 0.0;
            noise = 0.0;
        } else if (pass < 4) {
            mode = 2;
            adjacency = 0.0;
            noise = 0.0;
        } else if (pass < 6) {
            mode = 3;
            adjacency = 0.04;
            noise = 0.01;
        } else {
            mode = 2 + rng.pick(2);

            static constexpr double weights[] = {
                0.015, 0.035, 0.07, 0.14,
                0.27, 0.50, 1.0, 2.0, 4.0
            };

            adjacency = weights[(pass - 6) / 2];
            noise = 0.025 + rng.real() * 0.075;
        }

        constructRoute(route, backward, mode, adjacency, noise);
    }
}

/** 从精英排列、低费用排列和随机化安全构造之间选择本轮起点。 */
void chooseRoundStart(Route &route, int round, bool costOnly) {
    if (costOnly) {
        if (round > 0 && round % 4 == 3) {
            if (constructRoute(
                    route, rng.next() & 1,
                    1 + rng.pick(3), 0.0, 0.10 * rng.real()))
                return;
        }

        route.load(cheapestPermutation);
        remember(route);
        return;
    }

    if (round > 0 && round % 6 == 3) {
        double preference = exp(-3.5 + 4.0 * rng.real());

        if (constructRoute(
                route, rng.next() & 1, 3,
                preference, 0.045 + 0.13 * rng.real()))
            return;
    }

    if (round > 0 && round % 6 == 5 &&
        cheapestCost <= budget && rng.pick(100) < 65)
        route.load(cheapestPermutation);
    else
        route.load(bestPermutation);

    remember(route);
}

/** 统一分配构造、退火、下降和动态规划的运行时间。 */
void solve() {
    propagateConstraints();
    prepareHeuristics();

    double availableTime = max(0.0, deadlineMS - elapsedMS());

    initializeSolutions(
        min(deadlineMS, elapsedMS() + min(120.0, availableTime * 0.04))
    );

    if (n <= 1 || movablePositions.size() < 2)
        return;

    if (!foundFeasible && n <= 22) {
        double remaining = max(0.0, deadlineMS - elapsedMS());

        exactMinimumCost(
            min(deadlineMS, elapsedMS() + remaining * 0.30)
        );
    }

    if (n <= MAXK || movablePositions.size() <= MAXK) {
        double remaining = max(0.0, deadlineMS - elapsedMS());

        fullSmallDP(
            min(deadlineMS, elapsedMS() + remaining * 0.22)
        );
    }

    if (elapsedMS() >= deadlineMS)
        return;

    {
        Route initial;
        bool costOnly = !foundFeasible;

        initial.load(costOnly ? cheapestPermutation : bestPermutation);

        double remaining = deadlineMS - elapsedMS();

        double duration = costOnly
            ? min(240.0, 0.12 * remaining)
            : min(105.0, 0.045 * remaining);

        localDescent(
            initial, elapsedMS() + duration, costOnly,
            n <= 130 ? n : 6
        );
    }

    double penalty = 2.0;
    int round = 0;

    double totalSearchStart = elapsedMS();
    double totalRemaining = max(1.0, deadlineMS - totalSearchStart);

    while (elapsedMS() + 0.1 < deadlineMS) {
        double start = elapsedMS();
        double remaining = deadlineMS - start;

        bool costOnly = !foundFeasible;

        double nominalDuration = 38.0 + 1.04 * n;

        if (round == 0)
            nominalDuration *= 1.70;
        else if (round % 5 == 2)
            nominalDuration *= 1.22;
        else if (round % 5 == 4)
            nominalDuration *= 0.75;

        if (costOnly)
            nominalDuration *= 0.80;

        if (n < 50)
            nominalDuration = max(26.0, nominalDuration);

        double duration = min(remaining, nominalDuration);

        if (remaining < 1.35 * nominalDuration)
            duration = remaining;

        double roundEnd = min(deadlineMS, start + duration);
        double annealEnd = start + duration * (costOnly ? 0.62 : 0.72);
        double descentEnd = start + duration * (costOnly ? 0.84 : 0.855);

        roundBestScore = NEG;

        Route route;
        chooseRoundStart(route, round, costOnly);

        if (costOnly && foundFeasible) {
            ++round;
            continue;
        }

        double progress =
            (start - totalSearchStart) / totalRemaining;

        double heat;

        if (round == 0)
            heat = 1.10;
        else {
            static constexpr double heats[] = {
                0.80, 0.58, 1.18, 0.94, 0.44, 0.72
            };

            heat = heats[round % 6];
        }

        if (progress > 0.83)
            heat *= 0.66;

        if (costOnly)
            heat = 0.75 + rng.real() * 0.60;

        anneal(route, annealEnd, costOnly, heat, penalty);

        if (costOnly && foundFeasible) {
            ++round;
            continue;
        }

        if (costOnly) {
            route.load(cheapestPermutation);
        } else if (roundBestScore > NEG / 2 &&
                   (round % 3 != 1 || roundBestScore >= bestScore)) {
            route.load(roundBestPermutation);
        } else {
            route.load(bestPermutation);
        }

        int shortLimit;

        if (n < 130)
            shortLimit = n;
        else if (round % 4 == 2)
            shortLimit = 24;
        else
            shortLimit = 6 + rng.pick(7);

        localDescent(route, descentEnd, costOnly, shortLimit);

        if (costOnly && foundFeasible) {
            ++round;
            continue;
        }

        if (!costOnly && foundFeasible &&
            route.score() + 0.001 < bestScore)
            route.load(bestPermutation);

        dynamicPolish(route, roundEnd, costOnly, penalty);

        ++round;
    }
}

/** 从启动时刻计算共享截止时间，最后独立检查并输出一条排列。 */
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    double reservedTime = min(
        18.0, max(1.0, double(SEARCH_MS) * 0.004)
    );

    deadlineMS = max(0.0, double(SEARCH_MS) - reservedTime);

    readInput();

    if (n == 1) {
        cout << 1 << '\n';
        return 0;
    }

    solve();

    Permutation answer = cheapestPermutation;

    if (foundFeasible && validate(bestPermutation, true))
        answer = bestPermutation;
    else if (validate(cheapestPermutation, true))
        answer = cheapestPermutation;
    else if (!validate(answer, false)) {
        Route fallback;

        if (constructRoute(fallback, false, 0, 0.0, 0.0))
            answer = fallback.task;
    }

    for (int i = 0; i < n; ++i) {
        if (i)
            cout << ' ';

        cout << answer[i] + 1;
    }

    cout << '\n';
    return 0;
}