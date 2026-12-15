#include <algorithm>
#include <array>
#include <bit>
#include <bitset>
#include <chrono>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <functional>
#include <utility>
#include <vector>

#ifndef SEARCH_MS
#define SEARCH_MS 4500
#endif

namespace transport {
using namespace std;
using I = long long;
using U = uint64_t;
using Clock = chrono::steady_clock;

const auto started = Clock::now();
constexpr int N = 504;
constexpr int W = 768;
constexpr int K = 8;
constexpr int ARM = 18;
constexpr I INF = 1LL << 61;
using Order = array<short, N>;
using Mask = array<U, K>;

/*
 全局费用分解

 对不可比任务 i,j，记 d(i,j)=O_i P_j-P_i O_j。
 选择 i 在 j 前的基础损失为 max(0,d(i,j))。

 若 a<=x，z<=b，则 a 在 b 前、z 在 x 前至少有一个成立。
 因而两项损失可以配对，提取一个与排列无关的公共下界。
 剩余损失恰好在两个区间 [a,x] 和 [z,b] 同时打开时产生。

 在偏序的有序点对乘积上进行容量输送，按拓扑顺序扫描需求，
 优先消耗最靠近需求的供应。对于两个链之间的比较，这对应
 二维支配关系上的容量匹配。镜像需求也参与计算，最后除以二。

 窗口还给出了每个任务之前不可比任务的数量上下界。
 利用这些界调整比较系数，再进行容量输送。调整产生的线性项
 转回逐步费用，因此完整排列之间的费用差始终精确。

 将所得点对势与多个参考排列的费用势插值，在完整偏序理想格上
 搜索。每次扩展同时考虑剩余费用、相邻收益、即将解锁的任务和
 下一步最优连接。反向搜索使用同一批输送的另一端作为收费位置。
*/

int n, baseQuality, mobility, relations;
I budget, fixedCost;
U randomState = 0x7528eaf917c643bdULL;
U itemHash[N], tailHash[N];

/** 从启动时刻计算统一搜索期限。 */
inline bool expired() {
    constexpr int limit = SEARCH_MS > 15 ? SEARCH_MS - 10 : SEARCH_MS;
    return Clock::now() - started >= chrono::milliseconds(limit);
}

/** 生成可复现的随机位。 */
inline U bits() {
    randomState ^= randomState << 7;
    randomState ^= randomState >> 9;
    return randomState *= 0x9e3779b97f4a7c15ULL;
}

/** 生成半开单位区间内的随机实数。 */
inline double unit() {
    return (bits() >> 11) * 0x1.0p-53;
}

/** 从标准输入分块读取字符。 */
inline int getByte() {
    static unsigned char buffer[65536];
    static int at = 0, size = 0;
    if (at == size) {
        size = int(fread(buffer, 1, sizeof(buffer), stdin));
        at = 0;
        if (!size) return -1;
    }
    return buffer[at++];
}

/** 按指定整数倍率精确读取十进制字段。 */
I number(int scale = 1) {
    int c = getByte();
    while (c >= 0 && c <= 32) c = getByte();
    I value = 0;
    while (c >= '0' && c <= '9') {
        value = value * 10 + c - '0';
        c = getByte();
    }
    if (c == '.') {
        c = getByte();
        while (c >= '0' && c <= '9') {
            if (scale > 1) {
                value = value * 10 + c - '0';
                scale /= 10;
            }
            c = getByte();
        }
    }
    return value * scale;
}

struct Vec {
    I o, p;

    /** 合并两个任务集合的费用坐标。 */
    Vec operator+(Vec b) const {
        return {o + b.o, p + b.p};
    }

    /** 通过前缀坐标求区间坐标。 */
    Vec operator-(Vec b) const {
        return {o - b.o, p - b.p};
    }
};

/** 计算两个集合改变先后次序产生的费用差。 */
inline I det(Vec a, Vec b) {
    return a.o * b.p - a.p * b.o;
}

/** 在压缩集合中加入一个任务。 */
inline void addBit(Mask &m, int x) {
    m[x >> 6] |= U(1) << (x & 63);
}

/** 从压缩集合中删除一个任务。 */
inline void eraseBit(Mask &m, int x) {
    m[x >> 6] &= ~(U(1) << (x & 63));
}

/** 找到非空集合中编号最大的任务。 */
inline int lastBit(const Mask &m) {
    for (int k = K - 1; k >= 0; --k)
        if (m[k]) return k * 64 + 63 - countl_zero(m[k]);
    return 0;
}

struct Edge {
    int gain, risk;
};

struct Graph {
    Vec v[N];
    Edge edge[N][N];
    vector<int> in[N], out[N];
    bitset<N> before[N];
    int lo[N], hi[N], topo[N];
    double port[N];
    I charge[N][N], offset[N];
};

Graph graph[2];

/** 求祖先闭包并按全部祖先的释放期收紧位置下界。 */
void propagate(Graph &g) {
    int degree[N]{};
    int tail = 0;
    for (int x = 1; x <= n; ++x) {
        degree[x] = int(g.in[x].size());
        if (!degree[x]) g.topo[++tail] = x;
    }
    for (int i = 1; i <= tail; ++i) {
        int x = g.topo[i];
        for (int y : g.in[x]) {
            g.before[x] |= g.before[y];
            g.before[x].set(y);
        }
        int release[N]{};
        for (int y = 1; y <= n; ++y)
            if (g.before[x][y]) ++release[g.lo[y]];
        int t = 1;
        for (int j = 1; j <= n; ++j)
            if (release[j]) t = max(t, j) + release[j];
        g.lo[x] = max(g.lo[x], t);
        for (int y : g.out[x])
            if (!--degree[y]) g.topo[++tail] = y;
    }
}

/** 删除传递冗余边，降低搜索时的解锁开销。 */
void reduce(Graph &g, const Graph &r) {
    for (int x = 1; x <= n; ++x) g.in[x].clear();
    for (int x = 1; x <= n; ++x) {
        int size = 0;
        for (int y : g.out[x]) {
            if ((g.before[y] & r.before[x]).any()) continue;
            g.out[x][size++] = y;
            g.in[y].push_back(x);
        }
        g.out[x].resize(size);
    }
}

/** 在可能相邻的任务中估计端点的优质连接价值。 */
void preparePorts(int dir) {
    Graph &g = graph[dir], &r = graph[dir ^ 1];
    double alpha = 0.000002 * (baseQuality + 80000.0 * (n - 1));
    vector<double> values;
    for (int x = 1; x <= n; ++x) {
        values.clear();
        for (int y = 1; y <= n; ++y) {
            if (x == y || g.before[x][y]) continue;
            if (g.lo[x] + 1 > g.hi[y] || g.lo[y] > g.hi[x] + 1)
                continue;
            if ((g.before[y] & r.before[x]).any()) continue;
            Edge e = g.edge[x][y];
            values.push_back(e.gain - alpha * e.risk);
        }
        if (values.empty()) {
            g.port[x] = -35000;
            continue;
        }
        int k = min(14, max(1, int(sqrt(double(values.size())))));
        partial_sort(values.begin(), values.begin() + k, values.end(),
                     greater<double>());
        double sum = 0;
        for (int j = 0; j < k; ++j) sum += values[j];
        g.port[x] = sum / k;
    }
}

/** 读取单例，建立交换费用坐标后的反向等价问题。 */
void readInstance() {
    n = int(number());
    I initial = number();
    budget = number();
    Graph &g = graph[0], &r = graph[1];
    for (int x = 1; x <= n; ++x) {
        baseQuality += int(number(1000));
        g.v[x].o = number();
        g.v[x].p = number();
        I q = number();
        fixedCost += initial * g.v[x].p + q * g.v[x].o;
        r.v[x] = {g.v[x].p, g.v[x].o};
        itemHash[x] = bits();
        tailHash[x] = bits();
    }
    for (int i = 1; i <= n; ++i)
        for (int j = 1; j <= n; ++j)
            g.edge[i][j].gain = r.edge[j][i].gain = int(number(1000));
    for (int i = 1; i <= n; ++i)
        for (int j = 1; j <= n; ++j)
            g.edge[i][j].risk = r.edge[j][i].risk = int(number(1000));

    int m = int(number());
    while (m--) {
        int x = int(number()), y = int(number());
        g.out[x].push_back(y);
        g.in[y].push_back(x);
        r.out[y].push_back(x);
        r.in[x].push_back(y);
    }
    for (int x = 1; x <= n; ++x) {
        g.lo[x] = int(number());
        g.hi[x] = int(number());
        r.lo[x] = n + 1 - g.hi[x];
        r.hi[x] = n + 1 - g.lo[x];
    }
    propagate(g);
    propagate(r);
    for (int x = 1; x <= n; ++x) {
        g.hi[x] = n + 1 - r.lo[x];
        r.hi[x] = n + 1 - g.lo[x];
        mobility += g.hi[x] - g.lo[x];
        relations += int(g.before[x].count());
    }
    reduce(g, r);
    reduce(r, g);

    // 不相交的窗口也给出确定的点对方向。
    for (int x = 1; x <= n; ++x)
        for (int y = 1; y <= n; ++y)
            if (x != y && g.hi[x] <= g.lo[y]) {
                g.before[y].set(x);
                r.before[x].set(y);
            }
    preparePorts(0);
    preparePorts(1);
}

struct Solution {
    Order a{};
    I cost = INF;
    int quality = 0, risk = 0;
    double value = -1e100;
};

Solution best, cheapest;

/** 将完整排列转换到指定搜索方向。 */
Order orient(Order a, int dir) {
    if (dir) reverse(a.begin() + 1, a.begin() + n + 1);
    return a;
}

/** 核验排列并按真实对数目标独立保存最优解和最低费用解。 */
Solution evaluate(Order a, int dir = 0) {
    Solution s;
    s.a = orient(a, dir);
    const Graph &g = graph[0];
    bitset<N> used;
    I length = 0;
    s.cost = fixedCost;
    s.quality = baseQuality;
    for (int t = 1; t <= n; ++t) {
        int x = s.a[t];
        if (!x || used[x] || g.lo[x] > t || g.hi[x] < t ||
            (graph[1].before[x] & used).any())
            return Solution{};
        used.set(x);
        s.cost += length * g.v[x].p;
        length += g.v[x].o;
        Edge e = g.edge[s.a[t - 1]][x];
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

/** 初始化截止期前缀中的额外可用容量。 */
void initialSlack(const int *hi, Order &slack) {
    int count[N]{};
    for (int x = 1; x <= n; ++x) ++count[hi[x]];
    int sum = 0;
    for (int t = 1; t <= n; ++t) {
        sum += count[t];
        slack[t] = short(t - sum);
    }
}

/*
 窗口端点已经沿偏序严格递增。
 任意窗口匹配中的倒置先后对交换后仍满足窗口。
 删除最早位置时，只有包含它的容量约束可能收紧。
 因而选择截止期不超过首个饱和切口的可用任务即可保持可扩展性。
*/

/** 根据自身密度或未完成祖先集合的密度构造初始排列。 */
Solution seed(int dir, bool inherited) {
    Graph &g = graph[dir];
    Order a{}, slack{};
    int degree[N]{};
    Vec sum[N]{}, key[N]{};
    initialSlack(g.hi, slack);
    for (int x = 1; x <= n; ++x) {
        degree[x] = int(g.in[x].size());
        sum[x] = g.v[x];
        if (inherited)
            for (int y = 1; y <= n; ++y)
                if (g.before[x][y]) sum[x] = sum[x] + g.v[y];
    }
    for (int t = 1; t <= n; ++t) {
        int limit = t;
        while (limit < n && slack[limit]) ++limit;
        int chosen = 0;
        for (int j = n; j >= 1; --j) {
            int x = g.topo[j];
            if (degree[x] < 0) continue;
            key[x] = sum[x];
            if (inherited)
                for (int y : g.out[x])
                    if (degree[y] >= 0 && det(key[y], key[x]) < 0)
                        key[x] = key[y];
            if (degree[x] || g.lo[x] > t || g.hi[x] > limit) continue;
            if (!chosen || det(key[x], key[chosen]) < 0 ||
                (det(key[x], key[chosen]) == 0 &&
                 det(g.v[x], g.v[chosen]) < 0))
                chosen = x;
        }
        a[t] = short(chosen);
        degree[chosen] = -1;
        for (int y : g.out[chosen]) --degree[y];
        for (int j = t + 1; j < g.hi[chosen]; ++j) --slack[j];
        if (inherited)
            for (int x = 1; x <= n; ++x)
                if (degree[x] >= 0 && g.before[x][chosen])
                    sum[x] = sum[x] - g.v[chosen];
    }
    return evaluate(a, dir);
}

struct PairTransport {
    I residual[N][N], potential[N];
    Mask ancestor[N], descendant[N], supply[N], available[N];
    int low[N], high[N];
    Order id;

    /** 根据窗口要求的不可比前驱数量，逐坐标优化比较偏移量。 */
    void balance() {
        const Graph &g = graph[0];
        for (int i = 1; i <= n; ++i) {
            int x = id[i];
            int fixed = int(g.before[x].count());
            low[i] = max(0, g.lo[x] - 1 - fixed);
            high[i] = max(0, g.hi[x] - 1 - fixed);
        }
        I values[N];
        for (int pass = 0; pass < 7; ++pass) {
            bool changed = false;
            for (int k = 1; k <= n; ++k) {
                int i = pass & 1 ? n + 1 - k : k;
                int x = id[i], count = 0, positive = 0, nonnegative = 0;
                for (int j = 1; j <= n; ++j) {
                    int y = id[j];
                    if (i == j || g.before[x][y] || g.before[y][x])
                        continue;
                    I d = det(g.v[x], g.v[y]) - potential[j];
                    values[count++] = d;
                    positive += d > 0;
                    nonnegative += d >= 0;
                }
                I next = 0;
                int index = -1;
                if (nonnegative < low[i]) index = low[i] - 1;
                else if (positive > high[i]) index = high[i];
                if (index >= 0 && index < count) {
                    nth_element(values, values + index, values + count,
                                greater<I>());
                    next = -values[index];
                }
                changed |= next != potential[i];
                potential[i] = next;
            }
            if (!changed) break;
        }
    }

    /** 建立正反方向的基础损失和按窗口补偿的线性项。 */
    void initialize(const Order &order) {
        id = order;
        const Graph &g = graph[0];
        balance();
        for (int i = 1; i <= n; ++i) {
            int x = id[i];
            for (int dir = 0; dir < 2; ++dir) {
                Graph &h = graph[dir];
                I p = dir ? -potential[i] : potential[i];
                h.offset[x] = 2 * min<I>(0, p) * (n - h.hi[x]);
            }
            for (int j = 1; j <= n; ++j) {
                int y = id[j];
                if (i == j || g.before[x][y]) addBit(ancestor[i], j);
                if (i == j || g.before[y][x]) addBit(descendant[i], j);
                if (i == j) continue;
                I d = 0;
                if (!g.before[x][y] && !g.before[y][x])
                    d = det(g.v[x], g.v[y]) + potential[i] - potential[j];
                residual[i][j] = d;
                if (d > 0) addBit(supply[j], i);

                graph[0].charge[x][y] = 2 * (max<I>(0, d)
                    + max<I>(0, potential[j]) - min<I>(0, potential[i]));
                graph[1].charge[y][x] = 2 * (max<I>(0, d)
                    + max<I>(0, -potential[i]) - min<I>(0, -potential[j]));
            }
        }
    }

    /** 对匹配的两个比较提取公共费用，将剩余损失移到第二个起点。 */
    inline void transfer(int a, int b, int x, int z, I amount) {
        residual[a][b] -= amount;
        residual[x][z] += amount;
        int u = id[a], v = id[z];
        graph[0].charge[u][v] -= amount;
        graph[0].charge[v][u] -= amount;
        u = id[x];
        v = id[b];
        graph[1].charge[u][v] -= amount;
        graph[1].charge[v][u] -= amount;
    }

    /*
     对需求 (x,z)，供应 (a,b) 必须满足 a<=x 且 z<=b。
     每行先用位集筛出所有可用列，然后从最近的列和最晚的行取量。
     每次输送至少清空一个供应或一个需求，成功输送总数为 O(n²)。
    */

    /** 在偏序乘积上扫描全部容量需求，构造两套全局收费矩阵。 */
    void build(const Order &order) {
        initialize(order);
        for (int x = 1; x <= n; ++x) {
            Mask active{};
            for (int b = 1; b <= n; ++b) {
                U any = 0;
                for (int k = 0; k < K; ++k) {
                    available[b][k] = supply[b][k] & ancestor[x][k];
                    any |= available[b][k];
                }
                if (any) addBit(active, b);
            }
            for (int z = n; z >= 1; --z) {
                if (residual[x][z] >= 0) continue;
                for (int k = z >> 6; k < K && residual[x][z] < 0; ++k) {
                    U columns = active[k] & descendant[z][k];
                    while (columns && residual[x][z] < 0) {
                        int b = k * 64 + countr_zero(columns);
                        int a = lastBit(available[b]);
                        if (!a) {
                            eraseBit(active, b);
                            columns &= columns - 1;
                            continue;
                        }
                        I amount = min(residual[a][b], -residual[x][z]);
                        transfer(a, b, x, z, amount);
                        if (!residual[a][b]) {
                            eraseBit(available[b], a);
                            eraseBit(supply[b], a);
                        }
                    }
                }
            }
        }
    }
};

PairTransport transportPlan;

struct Label {
    double loss[N];
    Order degree, slack;
    Mask ready;
    double cost, reward;
    U hash;
    int last, zero, one;
};

struct Candidate {
    double value;
    int parent, task;

    /** 根据预测联合目标降序排列。 */
    bool operator<(const Candidate &b) const {
        return value > b.value;
    }
};

struct Trace {
    short parent, task;
};

struct LatticeSearch {
    Graph *g;
    Label layers[2][W + 1];
    Trace trace[N][W + 1];
    double removal[N][N], link[N][N], held[N];
    double referenceCost[N], allowance[N];
    int lo[N], hi[N], previous[N], following[N];
    Mask released[N], due[N];
    Order a;
    vector<Candidate> pool, selected;
    double beta, look, noise;
    bool pure;

    /** 在参考序和供体序之间建立可变宽度的全局位置走廊。 */
    int domain(const Order &donor, int radius, bool cross) {
        int position[N]{}, other[N]{};
        for (int t = 1; t <= n; ++t) {
            position[a[t]] = t;
            other[donor[t]] = t;
            released[t].fill(0);
            due[t].fill(0);
        }
        int area = 0;
        for (int x = 1; x <= n; ++x) {
            int p = position[x], q = cross ? other[x] : p;
            lo[x] = max(g->lo[x], min(p, q) - radius);
            hi[x] = min(g->hi[x], max(p, q) + radius);
            addBit(released[lo[x]], x);
            addBit(due[hi[x]], x);
            int first = lo[x];
            for (int y : g->in[x]) first = max(first, position[y] + 1);
            area += p - first + 1;
        }
        for (int t = 2; t <= n; ++t)
            for (int k = 0; k < K; ++k) {
                released[t][k] |= released[t - 1][k];
                due[t][k] |= due[t - 1][k];
            }
        return area;
    }

    /*
     removal[y][x] 是删除 y 后任务 x 不再承担的费用。
     比较势和参考序势在每个不可比点对上的反对称部分完全相同，
     故任意插值在终点给出的费用差都等于真实费用差。
    */

    /** 初始化混合收费矩阵，并计算参考排列的逐层基准费用。 */
    void prepareCost(Label &s, const Solution &ref, double mix) {
        int position[N]{};
        for (int t = 1; t <= n; ++t) position[a[t]] = t;
        referenceCost[0] = 0;
        for (int t = 1; t <= n; ++t) {
            int x = a[t];
            double total = 0.5 * mix * g->offset[x];
            double base = total;
            for (int j = 1; j <= n; ++j) {
                int y = a[j];
                double charge = 0.5 * mix * g->charge[x][y];
                if (position[y] < t)
                    charge += (1 - mix) * det(g->v[x], g->v[y]);
                removal[y][x] = charge;
                total += charge;
                if (j > t) base += charge;
            }
            s.loss[x] = total;
            referenceCost[t] = referenceCost[t - 1] + base;
            allowance[t] = max<I>(0, budget - ref.cost)
                         * (0.055 + 0.945 * t / n);
        }
    }

    /** 估计邻接边收益以及破坏参考序优质连接的机会损失。 */
    void prepareLinks(const Order &donor, int dir, double scale,
                      bool early, bool focused) {
        int next[N]{};
        for (int t = 1; t <= n + 1; ++t) {
            next[donor[t - 1]] = donor[t];
            if (t <= n) {
                previous[a[t]] = a[t - 1];
                following[a[t]] = a[t + 1];
            }
        }
        double alpha = 0.000002 * scale;
        double normalize = early ? 1.0 : 0.58 + 0.62 * unit();
        double bonus = early ? 0 : 21000 * unit() * unit();
        double keep = early ? 0.055 :
                      (focused ? 0.62 + 0.38 * unit()
                               : 0.12 + 0.83 * unit());
        Graph &r = graph[dir ^ 1];
        for (int x = 0; x <= n; ++x) {
            for (int y = 0; y <= n; ++y) {
                Edge e = g->edge[x][y];
                double w = e.gain - alpha * e.risk
                         - 0.5 * normalize * (g->port[x] + r.port[y]);
                if (x && y && next[x] == y) w += bonus;
                link[x][y] = w;
            }
        }
        double mean = 0;
        for (int t = 1; t < n; ++t)
            mean += link[a[t]][a[t + 1]];
        mean /= max(1, n - 1);
        double opening = 4500 + 29500 * unit() - min(0.0, 0.72 * mean);
        held[0] = 0;
        for (int x = 1; x <= n; ++x)
            held[x] = following[x] ?
                keep * max(0.0, link[x][following[x]] + opening) : 0;
    }

    /** 计算选择 y 后消耗的连接势，忽略已确定的端点。 */
    inline double reward(const Label &s, int x, int y) const {
        int p = previous[y], q = following[y];
        double w = link[x][y];
        if (p != x && s.degree[p] >= 0) w -= held[p];
        if (q != x && s.degree[q] >= 0) w -= held[y];
        return w;
    }

    /** 同时确定当前饱和切口及下一步可能出现的新饱和切口。 */
    inline int cuts(Label &s, int t) const {
        int z = t + 1;
        while (z < n && s.slack[z] > 0) ++z;
        s.zero = z;
        if (look) {
            int u = t + 1;
            while (u < z && s.slack[u] > 1) ++u;
            s.one = u;
        }
        return s.slack[t] == 0 ? t : z;
    }

    /** 计算候选任务解锁后的最佳下一步，包含新增可用任务。 */
    double continuation(const Label &s, int x, int t) const {
        int limit = s.one < hi[x] ? s.one : s.zero;
        double high = -1e100;
        auto consider = [&](int y) {
            double value = -beta * (s.loss[y] - removal[x][y]);
            if (!pure) {
                value += reward(s, x, y);
                if (t + 1 == n) value += link[y][0];
            }
            high = max(high, value);
        };
        for (int k = 0; k < K; ++k) {
            U mask = s.ready[k] & released[t + 1][k] & due[limit][k];
            while (mask) {
                int y = 64 * k + countr_zero(mask);
                mask &= mask - 1;
                if (y != x) consider(y);
            }
        }
        for (int y : g->out[x])
            if (s.degree[y] == 1 && lo[y] <= t + 1 && hi[y] <= limit)
                consider(y);
        return high < -1e90 ? -1e80 : high;
    }

    /** 从父标签继承可用集合、窗口容量和所有候选的剩余收费。 */
    void extend(Label &d, const Label &s, int x, int t) {
        d.hash = s.hash ^ itemHash[x];
        d.last = x;
        d.cost = s.cost + s.loss[x];
        d.reward = pure ? 0 : s.reward + reward(s, s.last, x);
        d.ready = s.ready;
        eraseBit(d.ready, x);
        memcpy(d.degree.data(), s.degree.data(), (n + 1) * sizeof(short));
        d.degree[x] = -1;
        for (int y : g->out[x])
            if (!--d.degree[y]) addBit(d.ready, y);

        int end = hi[x];
        for (int j = t + 1; j < end; ++j)
            d.slack[j] = short(s.slack[j] - 1);
        if (end <= n)
            memcpy(d.slack.data() + end, s.slack.data() + end,
                   (n + 1 - end) * sizeof(short));

        const double *row = removal[x];
        for (int j = 1; j <= n; ++j)
            d.loss[j] = s.loss[j] - row[j];
    }

    /** 通过逐层父指针恢复完整排列，未搜索部分接回参考序。 */
    Solution recover(int depth, int index, int dir) const {
        Order out = a;
        for (int t = depth; t >= 1; --t) {
            Trace e = trace[t][index];
            out[t] = e.task;
            index = e.parent;
        }
        return evaluate(out, dir);
    }

    /** 在全局前缀集合上执行费用输送势引导的多标签搜索。 */
    Solution run(const Solution &ref, const Solution &donor, int dir,
                 bool onlyCost, double price, int generation,
                 bool focused, double mix, double breadth) {
        g = &graph[dir];
        pure = onlyCost;
        a = orient(ref.a, dir);
        Order other = orient(donor.a, dir);
        bool early = generation < 2;
        int radius = focused ? 3 + int(32 * unit() * unit()) : n;
        int area = domain(other, radius, focused && unit() < 0.55);
        bool narrow = area < 28 * n;
        int width = clamp(int(breadth * (narrow ? 49000.0 : 23500.0)
                              / max(20, n)), 16, W);
        look = narrow && (early || unit() < 0.80) ?
               (early ? 0.68 : 0.28 + 0.72 * unit()) : 0;

        double scale = max(1.0, 0.73 * max(best.quality, ref.quality)
                          + 0.27 * (baseQuality + 81000.0 * (n - 1)));
        beta = pure ? 1.0 : scale * price / double(budget);
        double typical = max(1.0, 2.0 * (ref.cost - fixedCost)
                                    / max(1, n * (n - 1)));
        noise = pure ? typical * (early ? 0.008 : 0.03 + 4.0 * unit())
                     : (early ? 0 : 14500 * unit() * unit());

        Label *cur = layers[0], *next = layers[1];
        Label &root = cur[0];
        root.ready.fill(0);
        root.degree[0] = -1;
        root.hash = 0;
        root.last = 0;
        root.cost = root.reward = 0;
        for (int x = 1; x <= n; ++x) {
            root.degree[x] = short(g->in[x].size());
            if (!root.degree[x]) addBit(root.ready, x);
        }
        initialSlack(hi, root.slack);
        prepareCost(root, ref, mix);
        if (!pure) prepareLinks(other, dir, scale, early, focused);
        pool.reserve(6 * width + 8);
        selected.reserve(3 * width + 8);

        int count = 1;
        U refHash = 0;
        for (int t = 1; t <= n; ++t) {
            if (expired()) {
                if (t > 1) recover(t - 1, 0, dir);
                return ref;
            }
            pool.clear();
            refHash ^= itemHash[a[t]];
            Candidate anchor{-1e100, -1, 0};
            double anchorKey = -1e100, threshold = -1e100;

            for (int h = 0; h < count; ++h) {
                Label &s = cur[h];
                int limit = cuts(s, t);
                double past = s.cost - referenceCost[t];
                for (int k = 0; k < K; ++k) {
                    U mask = s.ready[k] & released[t][k] & due[limit][k];
                    while (mask) {
                        int x = k * 64 + countr_zero(mask);
                        mask &= mask - 1;
                        double dc = past + s.loss[x];
                        double value = -dc;
                        if (!pure) {
                            double edge = reward(s, s.last, x);
                            if (t == n) edge += link[x][0];
                            value = s.reward + edge
                                  - beta * (dc + 2.8 * max(0.0, dc - allowance[t]));
                        }
                        if ((s.hash ^ itemHash[x]) == refHash) {
                            double key = value;
                            if (!pure && t < n) key += link[x][a[t + 1]];
                            if (!pure && ref.cost <= budget &&
                                dc > double(budget - ref.cost) + 0.25)
                                key -= 1e15;
                            if (key > anchorKey) {
                                anchorKey = key;
                                anchor = {value, h, x};
                            }
                        }
                        if (noise) value += noise * unit();
                        if (value <= threshold) continue;
                        pool.push_back({value, h, x});
                        if (int(pool.size()) >= 6 * width) {
                            auto mid = pool.begin() + 3 * width;
                            nth_element(pool.begin(), mid, pool.end());
                            threshold = mid->value;
                            pool.resize(3 * width);
                        }
                    }
                }
            }
            if (anchor.parent < 0) return ref;

            if (int(pool.size()) > 4 * width) {
                auto mid = pool.begin() + 4 * width;
                nth_element(pool.begin(), mid, pool.end());
                pool.resize(4 * width);
            }
            sort(pool.begin(), pool.end());
            selected.clear();
            U seen[8192]{};

            // 等价前缀只保留一个标签，纯费用搜索无需区分末任务。
            auto fresh = [&](const Candidate &e) {
                const Label &s = cur[e.parent];
                U key = (s.hash ^ (pure ? itemHash[e.task]
                                      : tailHash[e.task])) | 1ULL;
                unsigned slot = unsigned(key >> 32) & 8191;
                while (seen[slot] && seen[slot] != key)
                    slot = (slot + 1) & 8191;
                if (seen[slot]) return false;
                seen[slot] = key;
                return true;
            };
            fresh(anchor);
            int shortlist = look && t < n ? 2 * width : width - 1;
            for (Candidate e : pool) {
                if (!fresh(e)) continue;
                if (look && t < n)
                    e.value += look * continuation(cur[e.parent], e.task, t);
                selected.push_back(e);
                if (int(selected.size()) >= shortlist) break;
            }
            if (int(selected.size()) >= width) {
                auto mid = selected.begin() + width - 1;
                nth_element(selected.begin(), mid, selected.end());
                selected.resize(width - 1);
            }

            // 每层保留一个能接回参考后缀的标签。
            int made = 0;
            auto accept = [&](const Candidate &e) {
                trace[t][made] = {short(e.parent), short(e.task)};
                extend(next[made++], cur[e.parent], e.task, t);
            };
            accept(anchor);
            for (const Candidate &e : selected) accept(e);
            swap(cur, next);
            count = made;
        }

        Solution result = ref;
        double high = -1e100;
        for (int h = 0; h < count; ++h) {
            Solution s = recover(n, h, dir);
            double key = pure ? -double(s.cost) :
                s.value - (3.0 * price + 1.0) *
                          max(0.0, double(s.cost - budget) / budget);
            if (key > high) {
                high = key;
                result = s;
            }
        }
        return result;
    }
};

LatticeSearch lattice;

struct Move {
    double gain = 0;
    I cost = 0;
    int i = 0, j = 0, k = 0, l = 0;
};

struct Improvement {
    Graph *g;
    Order a;
    Vec sum[N];
    int pos[N];
    int left[N][ARM + 1], right[N][ARM + 1];
    int lc[N], rc[N], reach[N];
    double old[N], alpha, beta;
    bool pure, limited;
    I room;
    Move moves[2 * N];

    /** 用当前质量对应的对数目标边际收益评价相邻边。 */
    inline double weight(int x, int y) const {
        if (pure) return 0;
        Edge e = g->edge[x][y];
        return e.gain - alpha * e.risk;
    }

    /** 求切口 i 的前端连接切口 j 的后端所产生的收益变化。 */
    inline double connect(int i, int j) const {
        return weight(a[i - 1], a[j]) - old[i];
    }

    /** 用区间向量行列式求精确的跨片段费用变化。 */
    inline I displacement(int i, int j, int k, int l) const {
        return det(sum[l] - sum[j], sum[k] - sum[i]);
    }

    /** 分别记录每个中心的近距离和远距离最佳移动。 */
    inline void offer(int center, int i, int j, int k, int l,
                      double arcs, I dc) {
        double gain = arcs - beta * dc;
        Move &m = moves[2 * center + (l - i > 12)];
        if (gain > m.gain + 1e-7 && (!limited || dc <= room))
            m = {gain, dc, i, j, k, l};
    }

    /** 用外部前驱、后继和窗口计算各短片段允许移动的极限。 */
    void bounds(int cap) {
        int pred[N]{}, succ[N];
        fill(succ, succ + N, n + 1);
        fill(reach, reach + n + 2, 0);
        for (int j = 1; j <= n + 1; ++j) {
            for (int y : g->out[a[j - 1]]) pred[pos[y]] = j - 1;
            int low = 1;
            lc[j] = 0;
            left[j][1] = j;
            for (int z = j; z <= n && z < j + cap; ++z) {
                low = max({low, pred[z] + 1, j + g->lo[a[z]] - z});
                if (low >= j) break;
                left[j][++lc[j]] = low;
            }
            if (lc[j]) reach[left[j][1]] = j;
        }
        for (int j = 1; j <= n + 1; ++j)
            reach[j] = max(reach[j], reach[j - 1]);

        for (int j = n + 1; j >= 1; --j) {
            for (int y : g->in[a[j]]) succ[pos[y]] = j;
            int high = n + 1;
            rc[j] = 0;
            right[j][1] = j;
            for (int z = j - 1; z >= 1 && z >= j - cap; --z) {
                high = min({high, succ[z], j + g->hi[a[z]] - z});
                if (high <= j) break;
                right[j][++rc[j]] = high;
            }
        }
    }

    /** 提前执行目标任务，沿祖先和截止期扩张必须同行的集合。 */
    void pull(int end) {
        int root = a[end - 1];
        bitset<N> need = g->before[root];
        Vec mass = g->v[root];
        int headA = root, headB = 0, tailB = 0;
        int count = 1, slack = end - 1 - g->lo[root];
        I dc = 0;
        double internal = 0;

        for (int i = end - 2; i >= 1 && slack > 0; --i) {
            int x = a[i];
            internal -= old[i + 1];
            if (need[x] || g->hi[x] - i < count) {
                internal += weight(x, headA);
                headA = x;
                need |= g->before[x];
                mass = mass + g->v[x];
                ++count;
                slack = min(slack, i - g->lo[x]);
            } else {
                --slack;
                dc += det(mass, g->v[x]);
                if (headB) internal += weight(x, headB);
                else tailB = x;
                headB = x;
                double change = internal + weight(a[i - 1], headA)
                              + weight(root, headB) + weight(tailB, a[end])
                              - old[i] - old[end];
                offer(end, i, 0, 0, end, change, dc);
            }
        }
    }

    /** 恢复祖先闭包并稳定分离同行任务。 */
    void applyPull(Order &out, int begin, int end) const {
        bitset<N> need;
        need.set(a[end - 1]);
        int count = 0;
        for (int i = end - 1; i >= begin; --i) {
            int x = a[i];
            if (need[x] || g->hi[x] - i < count) {
                need.set(x);
                need |= g->before[x];
                ++count;
            }
        }
        int at = begin;
        for (int i = begin; i < end; ++i)
            if (need[a[i]]) out[at++] = a[i];
        for (int i = begin; i < end; ++i)
            if (!need[a[i]]) out[at++] = a[i];
    }

    /*
     切口 i<=j<k<=l 将区间分成 A,H,B，重排为 B,H,A。
     跨集合费用变化等于 det(H+B,A+H)。
     中段 H 的窗口只需检查统一位移 |B|-|A|。
    */

    /** 枚举两端可为空的短片段交换，覆盖单点插入和远距离交换。 */
    void enumerate(int j, int cap) {
        int end = max(right[j][1], reach[j]);
        int backward = n, forward = n;
        for (int k = j + 1; k <= end; ++k) {
            int x = a[k - 1];
            backward = min(backward, k - 1 - g->lo[x]);
            forward = min(forward, g->hi[x] - k + 1);
            bool canA = k <= right[j][1];
            if (!canA && (!forward || k > reach[j])) break;
            bool canB = lc[k] && left[k][1] <= j;
            if (!canA && !canB) continue;

            if (cap == 1) {
                if (canA && backward)
                    offer(j, j - 1, j, k, k,
                          connect(j - 1, j) + connect(j, k)
                          + connect(k, j - 1),
                          displacement(j - 1, j, k, k));
                if (canB && forward)
                    offer(j, j, j, k, k + 1,
                          connect(j, k) + connect(k, k + 1)
                          + connect(k + 1, j),
                          displacement(j, j, k, k + 1));
                if (canA && canB && right[j][1] > k &&
                    left[k][1] < j)
                    offer(j, j - 1, j, k, k + 1,
                          connect(j - 1, k) + connect(k, j - 1)
                          + connect(j, k + 1) + connect(k + 1, j),
                          displacement(j - 1, j, k, k + 1));
                continue;
            }

            if (canB && forward) {
                int high = min(forward, lc[k]);
                double first = connect(j, k);
                for (int b = 1; b <= high && left[k][b] <= j; ++b) {
                    int l = k + b;
                    offer(j, j, j, k, l,
                          first + connect(k, l) + connect(l, j),
                          displacement(j, j, k, l));
                }
            }
            for (int d = 1; d <= rc[j]; ++d) {
                int limit = right[j][d] - k;
                if (limit < 0) break;
                int i = j - d;
                if (d <= backward)
                    offer(j, i, j, k, k,
                          connect(i, j) + connect(j, k) + connect(k, i),
                          displacement(i, j, k, k));
                if (!limit || !lc[k] || left[k][1] > i) continue;
                int low = max(1, d - backward);
                int high = min({limit, lc[k], d + forward});
                if (low > high) continue;
                double first = connect(i, k) + connect(k, i);
                for (int b = low; b <= high && left[k][b] <= i; ++b) {
                    int l = k + b;
                    offer(j, i, j, k, l,
                          first + connect(j, l) + connect(l, j),
                          displacement(i, j, k, l));
                }
            }
        }
    }

    /** 按收益选择互不共享切口的移动，并联合核算预算。 */
    bool commit(Solution &s, int dir, bool shaking) {
        int ids[2 * N], count = 0;
        for (int i = 2; i <= 2 * (n + 1) + 1; ++i)
            if (moves[i].i) ids[count++] = i;
        if (!count) return false;
        sort(ids, ids + count, [&](int x, int y) {
            return moves[x].gain > moves[y].gain;
        });
        bool occupied[N]{};
        Order out = a;
        I remaining = room;
        int changed = 0;
        for (int h = 0; h < count; ++h) {
            const Move &m = moves[ids[h]];
            if (limited && m.cost > remaining) continue;
            bool legal = true;
            for (int t = m.i; t <= m.l; ++t)
                if (occupied[t]) {
                    legal = false;
                    break;
                }
            if (!legal) continue;
            for (int t = m.i; t <= m.l; ++t) occupied[t] = true;
            if (!m.j) {
                applyPull(out, m.i, m.l);
            } else {
                int at = m.i;
                for (int z = m.k; z < m.l; ++z) out[at++] = a[z];
                for (int z = m.j; z < m.k; ++z) out[at++] = a[z];
                for (int z = m.i; z < m.j; ++z) out[at++] = a[z];
            }
            remaining -= m.cost;
            ++changed;
        }
        if (!changed) return false;
        Solution next = evaluate(out, dir);
        if (next.cost == INF) return false;
        if (!shaking && limited && next.value <= s.value + 1e-13)
            return false;
        if (!shaking && pure && next.cost >= s.cost) return false;
        s = next;
        return true;
    }

    /** 执行一次批量改进，扰动时临时降低少量已有连接的价值。 */
    bool run(Solution &s, int dir, int cap, bool onlyCost, double price,
             double density = 0, double amplitude = 0) {
        g = &graph[dir];
        a = orient(s.a, dir);
        pure = onlyCost;
        limited = !pure && !density && s.cost <= budget;
        room = budget - s.cost;
        alpha = max(1, s.quality) * 0.000002;
        beta = pure ? 1.0 : price * max(1, s.quality) / double(budget);
        cap = min(cap, ARM);
        sum[1] = {0, 0};
        for (int i = 1; i <= n; ++i) {
            pos[a[i]] = i;
            sum[i + 1] = sum[i] + g->v[a[i]];
        }
        for (int i = 1; i <= n + 1; ++i) {
            old[i] = weight(a[i - 1], a[i]);
            if (density && unit() < density)
                old[i] -= amplitude * (0.5 + unit());
        }
        fill(moves, moves + 2 * (n + 2), Move{});
        bounds(cap);
        for (int j = 1; j <= n + 1; ++j) {
            if ((j & 7) == 0 && expired()) return false;
            if (cap > 1 && !density && j >= 3) pull(j);
            enumerate(j, cap);
        }
        return commit(s, dir, density > 0);
    }
};

Improvement improve;

/** 从廉价改进逐步扩大范围，超预算时提高费用权重进行修复。 */
void polish(Solution &s, bool costOnly, bool deep, double initialPrice) {
    int dir = int(bits() & 1);
    int quiet = 0, widePasses = 0;
    int typical = mobility > 85000 ? 2 : (mobility > 20000 ? 3 : 5);
    int wide = min(ARM, 5 + 120000 / (mobility + 6000));
    double price = max(initialPrice, 1.65);
    int rounds = n >= 300 ? 25 : 35;

    for (int iter = 0; iter < rounds && !expired(); ++iter) {
        bool over = s.cost > budget;
        bool pure = costOnly || (over && price > 150);
        int cap = quiet == 0 ? 1 : (quiet <= 2 ? typical : wide);
        if (quiet >= 3) {
            if (!deep || widePasses >= 2) break;
            ++widePasses;
        }
        I before = s.cost;
        bool changed = improve.run(s, dir, cap, pure, over ? price : 1.0);
        dir ^= 1;
        if (over && !pure) {
            if (s.cost > budget)
                price *= changed && s.cost < before ? 1.65 : 3.0;
            quiet = 0;
            continue;
        }
        quiet = changed ? 0 : quiet + 1;
        if (quiet >= (deep ? 5 : 3)) break;
    }
}

/** 通过少量旧边惩罚同时改变多个区域，随后恢复真实评价。 */
void perturb(Solution &s, bool pure, double price, int stagnant) {
    double pairCost = max(1.0, 2.0 * (s.cost - fixedCost)
                                  / max(1, n * (n - 1)));
    double density = 0.009 + 0.085 * unit() * unit() + 3.0 / n;
    if (stagnant > 11) density *= 1.5;
    density = min(0.62, density);
    double amount = pure ? pairCost * (3 + 58 * unit())
                         : 56000 + 128000 * unit();
    int rounds = 1 + int(bits() % 3);
    for (int k = 0; k < rounds && !expired(); ++k) {
        if (!improve.run(s, int(bits() & 1), k ? 2 : 1,
                         pure, price, density, amount))
            density = min(0.75, density * 2);
    }
}

struct Archive {
    Solution entry[10];
    int size = 0, cursor = 0;

    /** 保存不同费用和连接结构的近期搜索终点。 */
    void add(const Solution &s) {
        if (size < 10) entry[size++] = s;
        else {
            entry[cursor] = s;
            cursor = (cursor + 1) % 10;
        }
    }

    /** 随机抽取一个参考排列作为重组供体。 */
    Solution sample(const Solution &fallback) const {
        return size ? entry[bits() % size] : fallback;
    }
};

/** 协调费用输送、正反全局搜索、参考序重组和预算修复。 */
void optimize() {
    seed(0, false);
    seed(1, false);
    if (n <= 1 || !mobility || expired()) return;
    seed(0, true);
    seed(1, true);

    Solution low = cheapest;
    polish(low, true, true, 1.0);
    if (expired()) return;
    transportPlan.build(cheapest.a);
    if (expired()) return;

    bool coupled = relations >= n && mobility > 5 * n;
    if (coupled || cheapest.cost > budget) {
        for (int dir = 0; dir < 2 && !expired(); ++dir) {
            Solution ref = cheapest;
            Solution s = lattice.run(ref, ref, dir, true, 1.0, dir,
                                     false, dir ? 0.88 : 1.0, 1.30);
            polish(s, true, dir == 1, 1.0);
        }
    }

    Archive archive;
    double price = 1.0;
    int stagnant = 0, sweeps = 0;

    for (int gen = 0; !expired(); ++gen) {
        bool hard = best.cost > budget;
        Solution champion = hard ? cheapest : best;
        Solution other = archive.sample(champion);
        I previousCost = cheapest.cost;
        double previousValue = best.value;
        Solution s;

        bool global = gen < 3 || gen % (coupled ? 3 : 4) == 0 ||
                      (hard && gen % 2 == 0) || stagnant % 13 == 12;
        bool focused = !global && !hard &&
                       (gen % 7 == 3 || (coupled && gen % 6 == 5));

        if (global || focused) {
            Solution ref = champion;
            if (gen < 2 || (!focused && unit() < 0.27)) ref = cheapest;
            else if (archive.size && unit() < 0.31) ref = other;
            Solution donor = unit() < 0.63 ? champion : other;
            int dir = gen < 2 ? gen : int(bits() & 1);
            double mix;
            if (gen < 2) mix = dir ? 0.65 : 0.94;
            else if (focused) mix = 0.05 + 0.52 * unit();
            else if (hard) mix = 0.54 + 0.46 * unit();
            else {
                int mode = sweeps % 5;
                mix = mode == 0 ? 0.0 :
                      (mode == 1 ? 1.0 : 0.18 + 0.78 * unit());
            }

            double breadth = gen < 2 ? 1.02 : 0.55 + 1.31 * unit();
            if (focused) breadth *= 0.86;
            if (stagnant > 12) breadth *= 1.18;
            double searchPrice = gen < 2 ? 1.0 :
                max(0.50, price * (0.68 + 0.75 * unit()));

            s = lattice.run(ref, donor, dir, hard, searchPrice,
                            gen, focused, mix, breadth);
            ++sweeps;
            if (!hard) {
                if (s.cost > budget) price = min(100.0, price * 1.47);
                else if (budget - s.cost > max<I>(1, budget / 320))
                    price = max(1.0, price * 0.81);
                else price = max(1.0, price * 0.985);
            }
        } else {
            s = unit() < 0.70 ? champion : other;
            if (!hard && price > 1.08 && unit() < 0.23)
                improve.run(s, int(bits() & 1), 2, false,
                            price * (1.1 + unit()));
            perturb(s, hard, price, stagnant);
        }

        if (expired()) break;
        bool deep = gen < 3 || gen % 7 == 5 || stagnant % 10 == 9;
        polish(s, hard, deep, price);

        if (hard && best.cost <= budget) {
            archive.size = archive.cursor = stagnant = 0;
            price = 1.0;
            continue;
        }
        if (hard || s.cost <= budget) archive.add(s);

        bool improved = hard ? cheapest.cost < previousCost :
                               best.value > previousValue + 1e-11;
        stagnant = improved ? 0 : stagnant + 1;

        // 偏序较强时周期性重新寻找费用更低的全局参考序。
        if (coupled && !hard && gen > 3 && gen % 19 == 11 && !expired()) {
            Solution ref = cheapest;
            Solution candidate = lattice.run(ref, champion, int(bits() & 1),
                true, 1.0, gen, false, 0.42 + 0.58 * unit(), 1.05);
            polish(candidate, true, false, 1.0);
        }
    }
}

/** 输出搜索期间保存的最高分合法排列。 */
int solve() {
    readInstance();
    optimize();
    const Solution &answer = best.cost <= budget ? best : cheapest;
    for (int i = 1; i <= n; ++i)
        printf("%d%c", int(answer.a[i]), i == n ? '\n' : ' ');
    return 0;
}

} // namespace transport

/** 单实例标准输入输出入口。 */
int main() {
    return transport::solve();
}