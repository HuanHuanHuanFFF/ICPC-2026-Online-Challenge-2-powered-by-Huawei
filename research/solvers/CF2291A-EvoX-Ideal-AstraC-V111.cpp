#include <algorithm>
#include <array>
#include <bitset>
#include <chrono>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <functional>
#include <utility>
#include <vector>

#ifndef SEARCH_MS
#define SEARCH_MS 4500
#endif

namespace routing {
using namespace std;
using i64 = long long;
using u64 = uint64_t;
using Clock = chrono::steady_clock;

const auto startup = Clock::now();
constexpr int N = 505;
constexpr int MAX_WIDTH = 640;
constexpr i64 INF = (1LL << 61);
using Order = array<short, N>;

/*
 全局搜索在偏序理想的格上进行。对每个前缀，把未选任务按参考排列
 接在后面，得到一个完整排列的费用势函数。选取新任务时，只需计算
 它跨过的集合的两个总量，就能精确更新全部点对费用。
 同时维护剩余参考边的价值势函数，估计破坏已有优质连接的代价。
 两个势函数在终点均还原为真实目标，搜索中不限制任务来自哪条链。

 另一种全局决策把排列切成若干区间。交叉切口的费用变化是两个
 区间总量向量的行列式，可同时选择多组互不干扰的重排。
 搜索为启发式，始终单独保存最优合法解及最低费用解。
*/

int n;
i64 budget, fixedCost;
int totalQuality;
u64 randomState = 0x8795c1aeb362d47bULL;

/** 使用包含输入时间的统一截止时刻。 */
inline bool expired() {
    return Clock::now() - startup >=
           chrono::milliseconds(SEARCH_MS > 5 ? SEARCH_MS - 5 : SEARCH_MS);
}

/** 生成可复现的随机数，用于改变全局搜索方向和参考排列。 */
inline u64 randomBits() {
    randomState ^= randomState << 7;
    randomState ^= randomState >> 9;
    return randomState *= 0x9e3779b97f4a7c15ULL;
}

/** 返回半开区间 [0,1) 内的随机数。 */
inline double uniform01() {
    return (randomBits() >> 11) * 0x1.0p-53;
}

/** 从标准输入分块读取字符。 */
inline int nextByte() {
    static unsigned char buffer[1 << 16];
    static int at = 0, len = 0;
    if (at == len) {
        len = int(fread(buffer, 1, sizeof(buffer), stdin));
        at = 0;
        if (!len) return -1;
    }
    return buffer[at++];
}

/** 按指定十进制倍率读取非负数，避免浮点舍入误差。 */
i64 number(int scale = 1) {
    int c = nextByte();
    while (c >= 0 && c <= 32) c = nextByte();
    i64 v = 0;
    while (c >= '0' && c <= '9') {
        v = 10 * v + c - '0';
        c = nextByte();
    }
    if (c == '.') {
        c = nextByte();
        while (c >= '0' && c <= '9') {
            v = 10 * v + c - '0';
            scale /= 10;
            c = nextByte();
        }
    }
    return v * scale;
}

struct Edge {
    int gain, risk;
};

struct Graph {
    int o[N], p[N], lo[N], hi[N], topo[N];
    vector<int> in[N], out[N];
    bitset<N> ancestors[N];
    Edge edge[N][N];
    double port[N];
};

Graph graph[2];
u64 vertexSalt[N], tailSalt[N];

/** 计算拓扑序、传递祖先集合，并传播位置下界。 */
void prepareGraph(Graph &g) {
    int degree[N]{};
    int head = 1, tail = 0;
    for (int x = 1; x <= n; ++x) {
        degree[x] = int(g.in[x].size());
        if (!degree[x]) g.topo[++tail] = x;
    }
    while (head <= tail) {
        int x = g.topo[head++];
        for (int y : g.in[x]) {
            g.ancestors[x] |= g.ancestors[y];
            g.ancestors[x].set(y);
            g.lo[x] = max(g.lo[x], g.lo[y] + 1);
        }
        g.lo[x] = max(g.lo[x], int(g.ancestors[x].count()) + 1);
        for (int y : g.out[x])
            if (!--degree[y]) g.topo[++tail] = y;
    }

    // 所有祖先都必须排在当前任务前，按释放时间求最早完工位置。
    vector<pair<int, int>> releases;
    for (int x = 1; x <= n; ++x)
        releases.emplace_back(g.lo[x], x);
    sort(releases.begin(), releases.end());
    for (int k = 1; k <= n; ++k) {
        int x = g.topo[k], t = 1;
        for (auto [release, y] : releases)
            if (g.ancestors[x][y]) t = max(t, release) + 1;
        for (int y : g.in[x]) t = max(t, g.lo[y] + 1);
        g.lo[x] = max(g.lo[x], t);
    }
}

/** 估计每个任务的优质出边价值，排除必然不可能相邻的边。 */
void preparePorts(int dir) {
    Graph &g = graph[dir];
    Graph &r = graph[dir ^ 1];
    double alpha = 0.000002 * (totalQuality + 76000.0 * (n - 1));
    vector<double> values;
    for (int x = 1; x <= n; ++x) {
        values.clear();
        for (int y = 1; y <= n; ++y) {
            if (x == y || g.ancestors[x][y]) continue;
            if (g.lo[x] + 1 > g.hi[y] || g.lo[y] > g.hi[x] + 1)
                continue;
            if ((g.ancestors[y] & r.ancestors[x]).any()) continue;
            Edge e = g.edge[x][y];
            values.push_back(e.gain - alpha * e.risk);
        }
        if (values.empty()) {
            g.port[x] = -50000;
            continue;
        }
        int take = min(14, max(1, int(sqrt(double(values.size())))));
        partial_sort(values.begin(), values.begin() + take, values.end(),
                     greater<double>());
        double sum = 0;
        for (int i = 0; i < take; ++i) sum += values[i];
        g.port[x] = sum / take;
    }
}

/** 建立正反两个等价实例，反向时交换输出量和输入单价。 */
void readInstance() {
    n = int(number());
    i64 initial = number();
    budget = number();
    Graph &g = graph[0], &r = graph[1];

    for (int i = 1; i <= n; ++i) {
        totalQuality += int(number(1000));
        g.o[i] = int(number());
        g.p[i] = int(number());
        i64 q = number();
        fixedCost += initial * g.p[i] + q * g.o[i];
        r.o[i] = g.p[i];
        r.p[i] = g.o[i];
        vertexSalt[i] = randomBits();
        tailSalt[i] = randomBits();
    }
    for (int i = 1; i <= n; ++i)
        for (int j = 1; j <= n; ++j)
            g.edge[i][j].gain = r.edge[j][i].gain = int(number(1000));
    for (int i = 1; i <= n; ++i)
        for (int j = 1; j <= n; ++j)
            g.edge[i][j].risk = r.edge[j][i].risk = int(number(1000));

    int m = int(number());
    while (m--) {
        int u = int(number()), v = int(number());
        g.out[u].push_back(v);
        g.in[v].push_back(u);
        r.out[v].push_back(u);
        r.in[u].push_back(v);
    }
    for (int i = 1; i <= n; ++i) {
        g.lo[i] = int(number());
        g.hi[i] = int(number());
        r.lo[i] = n + 1 - g.hi[i];
        r.hi[i] = n + 1 - g.lo[i];
    }
    prepareGraph(g);
    prepareGraph(r);
    for (int i = 1; i <= n; ++i) {
        g.hi[i] = n + 1 - r.lo[i];
        r.hi[i] = n + 1 - g.lo[i];
    }
    preparePorts(0);
    preparePorts(1);
}

struct Solution {
    Order a{};
    i64 cost = INF;
    int quality = 0, risk = 0;
    double value = -1e100;
};

Solution best, cheapest;

/** 将排列转换到指定搜索方向，保留两端的虚拟节点。 */
Order oriented(Order a, int dir) {
    if (dir) reverse(a.begin() + 1, a.begin() + n + 1);
    return a;
}

/** 精确重算费用和对数目标，更新合法最优解与最低费用解。 */
Solution evaluate(Order a, int dir = 0) {
    Solution s;
    s.a = oriented(a, dir);
    s.cost = fixedCost;
    s.quality = totalQuality;
    i64 length = 0;
    const Graph &g = graph[0];
    for (int i = 1; i <= n; ++i) {
        int x = s.a[i];
        s.cost += length * g.p[x];
        length += g.o[x];
        Edge e = g.edge[s.a[i - 1]][x];
        s.quality += e.gain;
        s.risk += e.risk;
    }
    s.value = (s.quality ? log(double(s.quality)) : -1e6)
              - double(s.cost) / budget - 0.000002 * s.risk;
    if (s.cost < cheapest.cost ||
        (s.cost == cheapest.cost && s.value > cheapest.value))
        cheapest = s;
    if (s.cost <= budget && s.value > best.value) best = s;
    return s;
}

/** 初始化入度和截止期前缀的空余位置数。 */
void initializeCuts(const Graph &g, Order &degree, Order &slack) {
    int counts[N]{};
    for (int x = 1; x <= n; ++x) {
        degree[x] = short(g.in[x].size());
        ++counts[g.hi[x]];
    }
    int used = 0;
    for (int t = 1; t <= n; ++t) {
        used += counts[t];
        slack[t] = short(t - used);
    }
}

/** 找出第一个饱和截止期，其外的任务当前均不能选择。 */
inline int tightCut(const Order &slack, int t) {
    int d = t;
    while (d < n && slack[d] > 0) ++d;
    return d;
}

/** 删除已执行任务，精确更新剩余偏序与截止期容量。 */
inline void consume(const Graph &g, Order &degree, Order &slack,
                    int t, int x) {
    degree[x] = -1;
    for (int y : g.out[x]) --degree[y];
    for (int d = t + 1; d < g.hi[x]; ++d) --slack[d];
}

/*
 位置上下界已沿偏序严格传播。忽略偏序的区间匹配中，倒置的先后对
 可以交换而不越界，故剩余区间可匹配就有拓扑可行解。
 删除首位置时，仅含首位置的容量约束可能变紧，检查首个饱和截止期
 即可保证扩展存在。
*/

/** 用未完成祖先闭包的费用密度向前驱传递优先级，构造可行参考序。 */
Solution densitySeed(int dir, bool inherited) {
    Graph &g = graph[dir];
    Order degree{}, slack{}, a{};
    initializeCuts(g, degree, slack);
    i64 sumO[N]{}, sumP[N]{};
    double key[N]{};

    for (int x = 1; x <= n; ++x) {
        sumO[x] = g.o[x];
        sumP[x] = g.p[x];
        for (int y = 1; y <= n; ++y) {
            if (!g.ancestors[x][y]) continue;
            sumO[x] += g.o[y];
            sumP[x] += g.p[y];
        }
    }
    for (int t = 1; t <= n; ++t) {
        int bound = tightCut(slack, t);
        int chosen = 0;
        double minKey = 1e100, tie = 1e100;

        for (int k = n; k; --k) {
            int x = g.topo[k];
            if (degree[x] < 0) continue;
            double own = double(g.o[x]) / (g.p[x] + 1e-10);
            key[x] = inherited ? double(sumO[x]) / (sumP[x] + 1e-10)
                               : own;
            if (inherited)
                for (int y : g.out[x])
                    if (degree[y] >= 0) key[x] = min(key[x], key[y]);
            if (degree[x] || g.lo[x] > t || g.hi[x] > bound) continue;
            if (key[x] < minKey || (key[x] == minKey && own < tie)) {
                minKey = key[x];
                tie = own;
                chosen = x;
            }
        }
        a[t] = short(chosen);
        consume(g, degree, slack, t, chosen);
        for (int x = 1; x <= n; ++x) {
            if (degree[x] >= 0 && g.ancestors[x][chosen]) {
                sumO[x] -= g.o[chosen];
                sumP[x] -= g.p[chosen];
            }
        }
    }
    return evaluate(a, dir);
}

// a 的前缀为已选顺序，后缀为参考序删除已选集合后的结果。
struct BeamState {
    Order a, degree, slack;
    i64 cost;
    double arc;
    u64 hash;
};

struct Candidate {
    double key, arc;
    i64 cost;
    int parent, index;

    /** 以联合势函数的较大值优先扩展。 */
    bool operator<(const Candidate &b) const {
        return key > b.key;
    }
};

BeamState layers[2][MAX_WIDTH];
double merit[N][N], reserveEdge[N][N];

/** 计算顶点归一化边收益和剩余参考连接的保留价值。 */
void prepareMerit(int dir, double scale, double retention,
                  double floorValue, const Solution &donor, double bonus) {
    Graph &g = graph[dir];
    Graph &r = graph[dir ^ 1];
    double alpha = scale * 0.000002;
    for (int x = 0; x <= n; ++x) {
        for (int y = 0; y <= n; ++y) {
            Edge e = g.edge[x][y];
            double v = e.gain - alpha * e.risk
                       - 0.5 * (g.port[x] + r.port[y]);
            merit[x][y] = v;
            reserveEdge[x][y] = (x && y) ?
                retention * max(0.0, v + floorValue) : 0.0;
        }
    }
    if (bonus > 0 && donor.cost < INF) {
        Order b = oriented(donor.a, dir);
        for (int i = 1; i <= n + 1; ++i)
            merit[b[i - 1]][b[i]] += bonus;
    }
}

/** 以集合和末任务压缩等价前缀，双向搜索完整偏序理想格。 */
Solution globalSearch(const Solution &reference, const Solution &donor,
                      int dir, int width, bool onlyCost, double price,
                      int generation) {
    Graph &g = graph[dir];
    width = clamp(width, 2, MAX_WIDTH);
    BeamState *cur = layers[0], *next = layers[1];
    cur[0].a = oriented(reference.a, dir);
    initializeCuts(g, cur[0].degree, cur[0].slack);
    cur[0].cost = reference.cost;
    cur[0].arc = 0;
    cur[0].hash = 0;
    int count = 1;

    double scale = max(1.0, 0.65 * max(reference.quality, best.quality)
                               + 0.35 * (totalQuality + 80000.0 * (n - 1)));
    double retention = generation < 2 ? 0.08 : 0.18 + 0.80 * uniform01();
    double floorValue = 7000 + 35000 * uniform01();
    double bonus = generation < 2 ? 0 : 26000 * uniform01() * uniform01();

    if (!onlyCost)
        prepareMerit(dir, scale, retention, floorValue, donor, bonus);

    double pairCost = max(1.0, 2.0 * (reference.cost - fixedCost)
                               / max(1, n * (n - 1)));
    double jitter = onlyCost ? pairCost * (0.2 + 7.0 * uniform01())
                             : (generation < 2 ? 0 : 15000 * uniform01());
    double beta = price * scale / double(budget);
    vector<Candidate> pool;
    pool.reserve(6 * width + 10);

    for (int t = 1; t <= n; ++t) {
        if (expired()) return reference;
        pool.clear();
        double threshold = -1e100;
        double allowance = max<i64>(0, budget - reference.cost)
                           * (0.08 + 0.92 * t / n);

        for (int h = 0; h < count; ++h) {
            const BeamState &s = cur[h];
            int bound = tightCut(s.slack, t);
            int last = s.a[t - 1];
            i64 prefixO = 0, prefixP = 0;

            for (int i = t; i <= n; ++i) {
                int x = s.a[i];
                if (s.degree[x] == 0 && g.lo[x] <= t && g.hi[x] <= bound) {
                    // 把 x 提到剩余序列开头，跨越的点对费用可完全求和。
                    i64 c = s.cost + i64(g.o[x]) * prefixP
                                  - i64(g.p[x]) * prefixO;
                    double arc = s.arc;
                    double key;
                    if (onlyCost) {
                        key = double(reference.cost - c);
                    } else {
                        int u = i == t ? 0 : s.a[i - 1];
                        int v = s.a[i + 1];
                        arc += merit[last][x] + reserveEdge[u][v]
                               - reserveEdge[u][x] - reserveEdge[x][v];
                        if (t == n) arc += merit[x][0];

                        double delta = double(c - reference.cost);
                        double excess = max(0.0, delta - allowance);
                        key = arc - beta * (delta + 2.5 * excess);
                    }
                    if (jitter > 0) key += jitter * uniform01();
                    if (key > threshold) {
                        pool.push_back({key, arc, c, h, i});
                        if (int(pool.size()) >= 6 * width) {
                            auto middle = pool.begin() + 2 * width;
                            nth_element(pool.begin(), middle, pool.end());
                            threshold = middle->key;
                            pool.resize(2 * width);
                        }
                    }
                }
                prefixO += g.o[x];
                prefixP += g.p[x];
            }
        }
        if (pool.empty()) return reference;
        sort(pool.begin(), pool.end());

        u64 seen[2048]{};
        int made = 0;
        for (const Candidate &c : pool) {
            const BeamState &parent = cur[c.parent];
            int x = parent.a[c.index];
            u64 key = (parent.hash ^ tailSalt[x]) | 1ULL;
            unsigned slot = unsigned(key >> 32) & 2047;
            while (seen[slot] && seen[slot] != key)
                slot = (slot + 1) & 2047;
            if (seen[slot]) continue;
            seen[slot] = key;

            BeamState &child = next[made++];
            child = parent;
            child.hash ^= vertexSalt[x];
            child.cost = c.cost;
            child.arc = c.arc;
            move_backward(child.a.begin() + t, child.a.begin() + c.index,
                          child.a.begin() + c.index + 1);
            child.a[t] = short(x);
            consume(g, child.degree, child.slack, t, x);
            if (made == width) break;
        }
        count = made;
        swap(cur, next);
    }

    Solution answer;
    double answerKey = -1e100;
    for (int i = 0; i < count; ++i) {
        Solution s = evaluate(cur[i].a, dir);
        double key = onlyCost ? -double(s.cost)
            : s.value - (3.0 * price + 1.0) *
                        max(0.0, double(s.cost - budget) / budget);
        if (key > answerKey) {
            answerKey = key;
            answer = s;
        }
    }
    return answer;
}

struct Decision {
    double value = 0;
    i64 cost = 0;
    int i = 0, j = 0, k = 0, l = 0, back = 0;
};

/*
 切口 i<j<=k<l 划出 A,H,B，重排为 B,H,A。
 令 V(s,t) 为 [s,t) 的输出量及单价和。
 点对费用变化恰为 det(V(j,l),V(i,k))。
 这使区间长度不再影响单次费用计算的复杂度。
*/
struct ExchangeSearch {
    Graph *g;
    Order a;
    int pos[N];
    int leftBound[N][N], rightBound[N][N];
    int leftCount[N], rightCount[N];
    i64 sumO[N], sumP[N];
    double oldEdge[N];
    Decision dp[N];
    double alpha, beta;
    i64 room;
    bool pure, limited;

    /** 将邻接收益和风险合并为当前对数目标的一阶变化量。 */
    inline double weight(int x, int y) const {
        if (pure) return 0;
        const Edge &e = g->edge[x][y];
        return e.gain - alpha * e.risk;
    }

    /** 计算一个切口接至另一切口后继的收益变化。 */
    inline double connect(int i, int j) const {
        return weight(a[i - 1], a[j]) - oldEdge[i];
    }

    /** 用两个区间向量的行列式计算交叉换段费用。 */
    inline i64 determinant(int i, int j, int k, int l) const {
        return (sumO[l] - sumO[j]) * (sumP[k] - sumP[i])
             - (sumP[l] - sumP[j]) * (sumO[k] - sumO[i]);
    }

    /** 对每个区间求允许左右平移的最远切口，合并偏序与位置限制。 */
    int buildBounds() {
        int previous[N]{}, following[N];
        fill(following, following + N, n + 1);
        int area = 0;
        for (int j = 1; j <= n; ++j) {
            for (int y : g->out[a[j - 1]]) previous[pos[y]] = j - 1;
            int low = 1;
            leftCount[j] = 0;
            for (int z = j; z <= n; ++z) {
                low = max(low, max(previous[z] + 1, j + g->lo[a[z]] - z));
                if (low >= j) break;
                leftBound[j][++leftCount[j]] = low;
            }
        }
        for (int j = n; j >= 2; --j) {
            for (int y : g->in[a[j]]) following[pos[y]] = j;
            int high = n + 1;
            rightCount[j] = 0;
            for (int z = j - 1; z >= 1; --z) {
                high = min(high, min(following[z], j + g->hi[a[z]] - z));
                if (high <= j) break;
                rightBound[j][++rightCount[j]] = high;
            }
            if (rightCount[j]) area += rightBound[j][1] - j;
        }
        return area;
    }

    /** 在整个序列上组合互不共享边界的改动，同时检查组合费用。 */
    inline void offer(int i, int j, int k, int l, double gain, i64 dc) {
        if (gain <= 1e-7) return;
        const Decision &prefix = dp[i - 1];
        double v = prefix.value + gain;
        if (v <= dp[l].value + 1e-7) return;
        i64 c = prefix.cost + dc;
        int back = i - 1;
        if (limited && c > room) {
            if (dc > room || gain <= dp[l].value + 1e-7) return;
            v = gain;
            c = dc;
            back = 0;
        }
        dp[l] = {v, c, i, j, k, l, back};
    }

    /** 向左拉动任务及其必要祖先，遇到截止期阻挡时扩张闭包。 */
    void closureMoves(int end) {
        int root = a[end - 1];
        bitset<N> need = g->ancestors[root];
        int firstA = root, firstB = 0, lastB = 0;
        int count = 1;
        int slack = end - 1 - g->lo[root];
        i64 o = g->o[root], p = g->p[root], dc = 0;
        double internal = 0;

        for (int i = end - 2; i >= 1 && slack > 0; --i) {
            int x = a[i];
            internal -= weight(x, a[i + 1]);
            if (need[x] || g->hi[x] - i < count) {
                internal += weight(x, firstA);
                firstA = x;
                need |= g->ancestors[x];
                o += g->o[x];
                p += g->p[x];
                ++count;
                slack = min(slack, i - g->lo[x]);
                continue;
            }

            --slack;
            dc += o * g->p[x] - p * g->o[x];
            if (firstB) internal += weight(x, firstB);
            else lastB = x;
            firstB = x;

            double change = internal + weight(a[i - 1], firstA)
                            + weight(root, firstB) + weight(lastB, a[end])
                            - oldEdge[i] - oldEdge[end];
            offer(i, 0, 0, end, change - beta * dc, dc);
        }
    }

    /** 重新构建被选中的闭包，将其稳定分离到区间左端。 */
    void applyClosure(Order &out, int i, int end) const {
        bitset<N> need;
        need.set(a[end - 1]);
        int count = 0;
        for (int z = end - 1; z >= i; --z) {
            int x = a[z];
            if (need[x] || g->hi[x] - z < count) {
                need.set(x);
                need |= g->ancestors[x];
                ++count;
            }
        }
        int at = i;
        for (int z = i; z < end; ++z)
            if (need[a[z]]) out[at++] = a[z];
        for (int z = i; z < end; ++z)
            if (!need[a[z]]) out[at++] = a[z];
    }

    /** 枚举相邻区间旋转，深入搜索时允许两侧均为长区间。 */
    void rotations(int j, int shortLimit, bool deep, int area) {
        if (!leftCount[j] || !rightCount[j]) return;
        for (int lenA = 1; lenA <= rightCount[j]; ++lenA) {
            int i = j - lenA;
            if (leftBound[j][1] > i) break;
            int last = min(leftCount[j], rightBound[j][lenA] - j);
            double first = connect(i, j);
            if (lenA > shortLimit &&
                (!deep || (area > 30000 && first < -22000)))
                last = min(last, shortLimit);

            for (int lenB = 1; lenB <= last; ++lenB) {
                if (leftBound[j][lenB] > i) break;
                int l = j + lenB;
                i64 dc = determinant(i, j, j, l);
                double gain = first + connect(j, l) + connect(l, i)
                              - beta * dc;
                offer(i, j, j, l, gain, dc);
            }
        }
    }

    /** 交换两个不相接的区间，中央区间可依长度差整体平移。 */
    void separated(int j, int armLimit) {
        if (!rightCount[j]) return;
        int gapLeft = n, gapRight = n;
        int maxA = min(armLimit, rightCount[j]);

        for (int k = j + 1; k < rightBound[j][1]; ++k) {
            int x = a[k - 1];
            gapLeft = min(gapLeft, k - 1 - g->lo[x]);
            gapRight = min(gapRight, g->hi[x] - k + 1);
            if (!leftCount[k]) continue;

            for (int lenA = 1; lenA <= maxA; ++lenA) {
                int i = j - lenA;
                int bound = rightBound[j][lenA] - k;
                if (bound <= 0 || leftBound[k][1] > i) break;
                int low = max(1, lenA - gapLeft);
                int high = min(min(armLimit, leftCount[k]),
                               min(bound, lenA + gapRight));
                if (low > high) continue;

                double first = connect(i, k) + connect(k, i);
                for (int lenB = low; lenB <= high; ++lenB) {
                    if (leftBound[k][lenB] > i) break;
                    int l = k + lenB;
                    i64 dc = determinant(i, j, k, l);
                    double gain = first + connect(j, l) + connect(l, j)
                                  - beta * dc;
                    offer(i, j, k, l, gain, dc);
                }
            }
        }
    }

    /** 同时执行选出的全部不相交重排，最后重新计算真实目标。 */
    bool execute(Solution &s, int dir) {
        if (!dp[n + 1].i) return false;
        Order out = a;
        int where = n + 1;
        while (dp[where].i) {
            Decision d = dp[where];
            if (!d.j) {
                applyClosure(out, d.i, d.l);
            } else {
                int at = d.i;
                for (int z = d.k; z < d.l; ++z) out[at++] = a[z];
                for (int z = d.j; z < d.k; ++z) out[at++] = a[z];
                for (int z = d.i; z < d.j; ++z) out[at++] = a[z];
            }
            where = d.back;
        }
        s = evaluate(out, dir);
        return true;
    }

    /** 根据可移动范围自适应分配搜索规模，扰动时随机降低部分旧边价值。 */
    bool run(Solution &s, int dir, int level, bool onlyCost, double price,
             double shakeDensity = 0, double shakeSize = 0) {
        g = &graph[dir];
        a = oriented(s.a, dir);
        pure = onlyCost;
        limited = !pure && !shakeDensity && s.cost <= budget;
        room = budget - s.cost;
        double scale = max(1, s.quality);
        alpha = scale * 0.000002;
        beta = pure ? 1.0 : price * scale / double(budget);

        sumO[1] = sumP[1] = 0;
        for (int i = 1; i <= n; ++i) {
            pos[a[i]] = i;
            sumO[i + 1] = sumO[i] + g->o[a[i]];
            sumP[i + 1] = sumP[i] + g->p[a[i]];
        }
        for (int i = 1; i <= n + 1; ++i) {
            oldEdge[i] = weight(a[i - 1], a[i]);
            if (shakeDensity && uniform01() < shakeDensity)
                oldEdge[i] -= shakeSize * (0.5 + uniform01());
        }
        fill(dp, dp + n + 2, Decision{});
        int area = buildBounds();
        int shortLimit = 1, armLimit = 1;
        if (level == 1) {
            shortLimit = 3 + min(8, 32000 / (area + 1));
            armLimit = 2 + min(5, 14000 / (area + 1));
        } else if (level >= 2) {
            shortLimit = 10 + min(n, 130000 / (area + 1));
            armLimit = 4 + min(18, 65000 / (area + 1));
        }

        for (int j = 2; j <= n + 1; ++j) {
            if ((j & 7) == 0 && expired()) return false;
            if (dp[j - 1].value > dp[j].value) dp[j] = dp[j - 1];
            if (level && !shakeDensity && j >= 3) closureMoves(j);
            if (j <= n) {
                rotations(j, shortLimit, level >= 2, area);
                separated(j, armLimit);
            }
        }
        return execute(s, dir);
    }
};

ExchangeSearch exchangeSearch;

/** 逐级扩大重排范围，超预算时提高费用权重，必要时转为纯费用修复。 */
void refine(Solution &s, bool onlyCost, bool deep, double initialPrice) {
    int dir = int(randomBits() & 1);
    int quiet = 0;
    int limit = n >= 300 ? 26 : 36;
    double repairPrice = max(1.5, initialPrice);
    int deepPasses = 0;

    for (int iter = 0; iter < limit && !expired(); ++iter) {
        bool over = s.cost > budget;
        bool pure = onlyCost || (over && repairPrice > 180);
        int level = quiet == 0 ? 0 : (quiet <= 2 ? 1 : 2);
        if (level == 2 && (!deep || deepPasses >= 2)) break;
        if (level == 2) ++deepPasses;

        Solution before = s;
        bool changed = exchangeSearch.run(
            s, dir, level, pure, over ? repairPrice : 1.0);
        dir ^= 1;

        if (over && !pure) {
            if (s.cost > budget) {
                repairPrice *= changed && s.cost < before.cost ? 1.65 : 3.1;
            }
            quiet = 0;
            continue;
        }

        if (changed && !pure && !over && s.value <= before.value + 1e-13) {
            s = before;
            changed = false;
        }
        if (changed) quiet = 0;
        else ++quiet;
        if (quiet >= (deep ? 4 : 3)) break;
    }
}

/** 在精英排列的少量切口施加扰动，通过联合重排跨越局部最优。 */
void perturb(Solution &s, bool onlyCost, double price) {
    double pairCost = max(1.0, 2.0 * (s.cost - fixedCost)
                               / max(1, n * (n - 1)));
    double density = min(0.55, 0.016 + 0.11 * uniform01()
                                      + 3.0 / max(1, n));
    double amplitude = onlyCost ?
        pairCost * (2.0 + 50.0 * uniform01()) :
        55000 + 118000 * uniform01();

    int rounds = 1 + int(randomBits() % 3);
    for (int k = 0; k < rounds && !expired(); ++k) {
        int dir = int(randomBits() & 1);
        bool changed = exchangeSearch.run(
            s, dir, k == 0 ? 0 : 1, onlyCost, price, density, amplitude);
        if (!changed)
            density = min(0.72, density * 2.0);
    }
}

/** 交替进行全局集合搜索、精英重组和联合换段优化。 */
void optimize() {
    densitySeed(0, true);
    densitySeed(1, true);
    densitySeed(0, false);
    densitySeed(1, false);

    if (n <= 1 || expired()) return;
    bool fixed = true;
    for (int x = 1; x <= n; ++x)
        if (graph[0].lo[x] != graph[0].hi[x]) fixed = false;
    if (fixed) return;

    Solution seed = cheapest;
    refine(seed, true, false, 1.0);
    if (expired()) return;

    array<Solution, 10> archive;
    int stored = 0, replace = 0;
    double price = 1.0;
    int stagnant = 0;
    int baseWidth = clamp(20000 / n, 28, MAX_WIDTH);

    for (int gen = 0; !expired(); ++gen) {
        bool hard = best.cost > budget;
        double previousBest = best.value;
        i64 previousCost = cheapest.cost;
        Solution champion = hard ? cheapest : best;
        Solution other = champion;
        if (stored)
            other = archive[randomBits() % stored];

        bool global = gen < 2 || gen % 4 == 0 ||
                      (hard && gen % 2 == 0) || stagnant % 13 == 12;
        Solution s;

        if (global) {
            Solution ref = champion;
            if (gen < 2 || uniform01() < 0.28) ref = cheapest;
            else if (stored && uniform01() < 0.36) ref = other;

            Solution donor = uniform01() < 0.65 ? champion : other;
            int dir = gen < 2 ? gen : int(randomBits() & 1);
            double breadth = gen < 2 ? 0.7 : 0.55 + 1.42 * uniform01();
            if (stagnant > 10) breadth *= 1.3;
            int width = clamp(int(baseWidth * breadth), 12, MAX_WIDTH);

            double searchPrice = gen < 2 ? 1.0 :
                max(0.45, price * (0.68 + 0.70 * uniform01()));
            s = globalSearch(ref, donor, dir, width, hard, searchPrice, gen);

            if (!hard) {
                if (s.cost > budget) price = min(90.0, price * 1.48);
                else if (budget - s.cost > max<i64>(1, budget / 300))
                    price = max(1.0, price * 0.79);
                else price = max(1.0, price * 0.98);
            }
        } else {
            s = uniform01() < 0.70 ? champion : other;
            if (!hard && gen % 11 == 3 && price > 1.05) {
                exchangeSearch.run(s, int(randomBits() & 1), 1, false,
                                   price * (1.15 + uniform01()));
            }
            perturb(s, hard, price);
        }

        if (expired()) break;
        bool deep = gen == 1 || gen % 6 == 5 || stagnant % 9 == 8;
        refine(s, hard, deep, price);

        if (s.cost <= budget || best.cost > budget) {
            if (stored < int(archive.size())) {
                archive[stored++] = s;
            } else {
                archive[replace] = s;
                replace = (replace + 1) % int(archive.size());
            }
        }

        bool improved = hard ? cheapest.cost < previousCost :
                               best.value > previousBest + 1e-11;
        stagnant = improved ? 0 : stagnant + 1;

        if (hard && best.cost <= budget) {
            stored = replace = stagnant = 0;
            price = 1.0;
        }
    }
}

/** 输出费用合法的最高分排列，未找到时保留费用最低的可行排列。 */
int solve() {
    readInstance();
    optimize();
    const Solution &answer = best.cost <= budget ? best : cheapest;
    for (int i = 1; i <= n; ++i)
        printf("%d%c", int(answer.a[i]), i == n ? '\n' : ' ');
    return 0;
}
} // namespace routing

/** 从标准输入读取单个实例并输出执行顺序。 */
int main() {
    return routing::solve();
}