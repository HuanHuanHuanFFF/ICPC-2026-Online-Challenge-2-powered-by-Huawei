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

namespace orbit {
using namespace std;
using I = long long;
using U = uint64_t;
using Clock = chrono::steady_clock;

const auto startup = Clock::now();
constexpr int N = 504;
constexpr int K = 8;
constexpr int W = 1024;
constexpr int TABLE = 16384;
constexpr int ARM = 18;
constexpr I INF = 1LL << 61;
using Order = array<short, N>;
using Mask = array<U, K>;

/*
 全局搜索采用双向费用势和三元连接势。

 交换两个集合的费用差是其输出量、单价向量的行列式。
 对不可比任务，先用位置乘子调整行列式，再把两个方向
 必然支付的费用沿后继闭包抵消，得到前向和反向剩余费用。

 对每个可能的连接 x->y，把两者收缩为一个连续事件。
 强制其全部外部祖先在事件之前，全部后继在事件之后，
 扫描其余任务形成的理想集，求双向费用势的最小总变化。
 这个量估计兑现该连接需要牺牲的全局排序价值。

 每个端点选取两个有竞争力的连接。若剩余集合为 D，
 两种机会的价值为 max(a*[u属于D], b*[v属于D])。
 乘以端点仍在 D 的指示量后，恰好分解为两个二次项
 和一个负三次项。执行任务时维护这个多项式的边际变化，
 使一个备选消失后，另一个备选的相对价值自动增加。

 在完整偏序理想格上联合搜索这些势函数，最终以真实费用、
 收益和风险重新核算排列。搜索同时保存最低费用和最高分解。
*/

int n, quality0, mobility, relations;
I budget, fixedCost;
U randomState = 0x4bde720a981f53c7ULL;
U itemSalt[N], tailSalt[N];

/** 从启动时刻计算统一的搜索期限。 */
inline bool expired() {
    constexpr int limit = SEARCH_MS > 15 ? SEARCH_MS - 10 : SEARCH_MS;
    return Clock::now() - startup >= chrono::milliseconds(limit);
}

/** 生成搜索使用的可复现随机位。 */
inline U bits() {
    randomState ^= randomState << 7;
    randomState ^= randomState >> 9;
    return randomState *= 0x9e3779b97f4a7c15ULL;
}

/** 返回半开单位区间内的随机数。 */
inline double unit() {
    return (bits() >> 11) * 0x1.0p-53;
}

/** 从标准输入分块读取字符。 */
inline int getByte() {
    static unsigned char buf[65536];
    static int at = 0, len = 0;
    if (at == len) {
        len = int(fread(buf, 1, sizeof(buf), stdin));
        at = 0;
        if (!len) return -1;
    }
    return buf[at++];
}

/** 使用整数倍率读取十进制字段。 */
I number(int scale = 1) {
    int c = getByte();
    while (c >= 0 && c <= 32) c = getByte();
    I v = 0;
    while (c >= '0' && c <= '9') {
        v = v * 10 + c - '0';
        c = getByte();
    }
    if (c == '.') {
        c = getByte();
        while (c >= '0' && c <= '9') {
            if (scale > 1) {
                v = v * 10 + c - '0';
                scale /= 10;
            }
            c = getByte();
        }
    }
    return v * scale;
}

/** 向压缩集合加入一个元素。 */
inline void put(Mask &a, int x) {
    a[x >> 6] |= U(1) << (x & 63);
}

/** 从压缩集合删除一个元素。 */
inline void eraseBit(Mask &a, int x) {
    a[x >> 6] &= ~(U(1) << (x & 63));
}

/** 判断压缩集合中是否包含指定元素。 */
inline bool has(const Mask &a, int x) {
    return (a[x >> 6] >> (x & 63)) & 1;
}

struct Vec {
    I o, p;

    /** 合并两个集合的费用向量。 */
    Vec operator+(Vec b) const {
        return {o + b.o, p + b.p};
    }

    /** 利用前缀向量求区间向量。 */
    Vec operator-(Vec b) const {
        return {o - b.o, p - b.p};
    }
};

/** 求交换两个有序集合所产生的费用差。 */
inline I det(Vec a, Vec b) {
    return a.o * b.p - a.p * b.o;
}

struct Edge {
    int gain, risk;
};

struct Port {
    int first = 0, second = 0;
    double value = 0, a = 0, b = 0;
};

struct Graph {
    Vec v[N];
    Edge edge[N][N];
    vector<int> in[N], out[N];
    bitset<N> anc[N];
    int lo[N], hi[N], topo[N];
    I tilt[N], pay[N][N], total[N];
    float energy[N][N];
    Port port[N];
};

Graph graph[2];

/** 求拓扑闭包，并按全部祖先的释放时间收紧位置下界。 */
void propagate(Graph &g) {
    int degree[N]{}, tail = 0;
    for (int x = 1; x <= n; ++x) {
        degree[x] = int(g.in[x].size());
        if (!degree[x]) g.topo[++tail] = x;
    }
    for (int i = 1; i <= tail; ++i) {
        int x = g.topo[i];
        for (int y : g.in[x]) {
            g.anc[x] |= g.anc[y];
            g.anc[x].set(y);
        }
        int count[N]{};
        for (int y = 1; y <= n; ++y)
            if (g.anc[x][y]) ++count[g.lo[y]];
        int t = 1;
        for (int j = 1; j <= n; ++j)
            if (count[j]) t = max(t, j) + count[j];
        g.lo[x] = max(g.lo[x], t);
        for (int y : g.out[x])
            if (!--degree[y]) g.topo[++tail] = y;
    }
}

/** 去除传递冗余边，降低搜索时的解锁开销。 */
void reduceEdges(Graph &g, const Graph &r) {
    for (int x = 1; x <= n; ++x) g.in[x].clear();
    for (int x = 1; x <= n; ++x) {
        int size = 0;
        for (int y : g.out[x]) {
            if ((g.anc[y] & r.anc[x]).any()) continue;
            g.out[x][size++] = y;
            g.in[y].push_back(x);
        }
        g.out[x].resize(size);
    }
}

/** 读入单例并建立交换费用坐标的反向等价实例。 */
void readInstance() {
    n = int(number());
    I initial = number();
    budget = number();
    Graph &g = graph[0], &r = graph[1];
    for (int x = 1; x <= n; ++x) {
        quality0 += int(number(1000));
        g.v[x].o = number();
        g.v[x].p = number();
        I q = number();
        fixedCost += initial * g.v[x].p + q * g.v[x].o;
        r.v[x] = {g.v[x].p, g.v[x].o};
        itemSalt[x] = bits();
        tailSalt[x] = bits();
    }
    for (int x = 1; x <= n; ++x)
        for (int y = 1; y <= n; ++y)
            g.edge[x][y].gain = r.edge[y][x].gain = int(number(1000));
    for (int x = 1; x <= n; ++x)
        for (int y = 1; y <= n; ++y)
            g.edge[x][y].risk = r.edge[y][x].risk = int(number(1000));

    int m = int(number());
    while (m--) {
        int x = int(number()), y = int(number());
        g.in[y].push_back(x);
        g.out[x].push_back(y);
        r.in[x].push_back(y);
        r.out[y].push_back(x);
    }
    for (int x = 1; x <= n; ++x) {
        g.lo[x] = int(number());
        g.hi[x] = int(number());
        r.lo[x] = n + 1 - g.hi[x];
        r.hi[x] = n + 1 - g.lo[x];
    }
    propagate(g);
    propagate(r);
    reduceEdges(g, r);
    reduceEdges(r, g);
    for (int x = 1; x <= n; ++x) {
        g.hi[x] = n + 1 - r.lo[x];
        r.hi[x] = n + 1 - g.lo[x];
        mobility += g.hi[x] - g.lo[x];
        relations += int(g.anc[x].count());
    }
}

struct Solution {
    Order a{};
    I cost = INF;
    int quality = 0, risk = 0;
    double value = -1e100;
};

Solution best, cheapest;

/** 将原排列转换到指定方向，保留虚拟首尾节点。 */
Order orient(Order a, int dir) {
    if (dir) reverse(a.begin() + 1, a.begin() + n + 1);
    return a;
}

/** 核验完整排列并用原始目标更新合法最优解。 */
Solution evaluate(Order a, int dir = 0) {
    Solution s;
    s.a = orient(a, dir);
    const Graph &g = graph[0];
    bitset<N> seen;
    I length = 0;
    s.cost = fixedCost;
    s.quality = quality0;
    for (int t = 1; t <= n; ++t) {
        int x = s.a[t];
        if (!x || x > n || seen[x] || t < g.lo[x] || t > g.hi[x] ||
            (graph[1].anc[x] & seen).any())
            return Solution{};
        seen.set(x);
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

/** 初始化每个截止期前缀的剩余容量。 */
void initialSlack(const int *hi, Order &slack) {
    int count[N]{};
    for (int x = 1; x <= n; ++x) ++count[hi[x]];
    int used = 0;
    for (int i = 1; i <= n; ++i) {
        used += count[i];
        slack[i] = short(i - used);
    }
}

/*
 窗口端点沿偏序严格递增，区间匹配中倒置的先后对可以交换。
 删除首位置只会收紧包含首位置的容量限制，所以选择截止期
 不超过首个饱和切口的可用任务可以保持可扩展性。
*/

/** 按自身或剩余祖先集合的费用密度构造初始拓扑排列。 */
void seed(int dir, bool inherit) {
    Graph &g = graph[dir];
    Order a{}, slack{};
    Vec mass[N]{}, key[N]{};
    int degree[N]{};
    initialSlack(g.hi, slack);
    for (int x = 1; x <= n; ++x) {
        degree[x] = int(g.in[x].size());
        mass[x] = g.v[x];
        if (inherit)
            for (int y = 1; y <= n; ++y)
                if (g.anc[x][y]) mass[x] = mass[x] + g.v[y];
    }

    for (int t = 1; t <= n; ++t) {
        int bound = t;
        while (bound < n && slack[bound]) ++bound;
        int chosen = 0;
        for (int k = n; k >= 1; --k) {
            int x = g.topo[k];
            if (degree[x] < 0) continue;
            key[x] = mass[x];
            if (inherit)
                for (int y : g.out[x])
                    if (degree[y] >= 0 && det(key[y], key[x]) < 0)
                        key[x] = key[y];
            if (degree[x] || g.lo[x] > t || g.hi[x] > bound) continue;
            if (!chosen || det(key[x], key[chosen]) < 0 ||
                (det(key[x], key[chosen]) == 0 &&
                 det(g.v[x], g.v[chosen]) < 0))
                chosen = x;
        }
        if (!chosen) return;
        a[t] = short(chosen);
        degree[chosen] = -1;
        for (int y : g.out[chosen]) --degree[y];
        for (int j = t + 1; j < g.hi[chosen]; ++j) --slack[j];
        if (inherit)
            for (int x = 1; x <= n; ++x)
                if (degree[x] >= 0 && g.anc[x][chosen])
                    mass[x] = mass[x] - g.v[chosen];
    }
    evaluate(a, dir);
}

struct Dual {
    I stock[N][N];
    Mask available[N], descendants[N];

    /** 用不可比前驱数量的允许区间逐坐标优化位置乘子。 */
    void balance() {
        Graph &g = graph[0], &r = graph[1];
        for (int x = 1; x <= n; ++x)
            for (int y = 1; y <= n; ++y)
                if (x != y && g.hi[x] <= g.lo[y]) {
                    g.anc[y].set(x);
                    r.anc[x].set(y);
                }

        I values[N];
        for (int pass = 0; pass < 9; ++pass) {
            bool changed = false;
            for (int k = 1; k <= n; ++k) {
                int x = g.topo[pass & 1 ? n + 1 - k : k];
                int fixed = int(g.anc[x].count());
                int low = max(0, g.lo[x] - 1 - fixed);
                int high = max(0, g.hi[x] - 1 - fixed);
                int count = 0, positive = 0, nonnegative = 0;
                for (int y = 1; y <= n; ++y) {
                    if (x == y || g.anc[x][y] || g.anc[y][x]) continue;
                    I d = det(g.v[x], g.v[y]) - g.tilt[y];
                    values[count++] = d;
                    positive += d > 0;
                    nonnegative += d >= 0;
                }
                int index = -1;
                if (positive > high) index = high;
                else if (nonnegative < low) index = low - 1;
                I next = 0;
                if (index >= 0 && index < count) {
                    nth_element(values, values + index, values + count,
                                greater<I>());
                    next = -values[index];
                }
                changed |= next != g.tilt[x];
                g.tilt[x] = next;
            }
            if (!changed) break;
        }
        for (int x = 1; x <= n; ++x) r.tilt[x] = -g.tilt[x];
    }

    /** 寻找指定后继闭包中尚有容量的最早任务。 */
    inline int source(int x, int y, int start, const Order &a) const {
        for (int k = start >> 6; k < K; ++k) {
            U b = available[x][k] & descendants[y][k];
            if (b) return a[k * 64 + countr_zero(b)];
        }
        return 0;
    }

    /*
     x 先于 y 时，y 的所有后继仍未执行。
     若两种选择分别必然支付一笔费用，取共同部分对称扣除。
     逆拓扑扫描让后续竞争先得到处理，并保持完整排列费用差。
    */

    /** 在两个方向分别构造不可比点对的剩余费用矩阵。 */
    void eliminate(int dir, const Order &reference) {
        Graph &g = graph[dir];
        Order a = orient(reference, dir);
        int pos[N]{};
        for (int i = 1; i <= n; ++i) pos[a[i]] = i;

        for (int x = 1; x <= n; ++x) {
            available[x].fill(0);
            descendants[x].fill(0);
            for (int y = 1; y <= n; ++y) {
                if (x == y || g.anc[y][x]) put(descendants[x], pos[y]);
                I d = 0;
                if (x != y && !g.anc[x][y] && !g.anc[y][x])
                    d = max<I>(0, det(g.v[x], g.v[y])
                                  + g.tilt[x] - g.tilt[y]);
                stock[x][y] = g.pay[x][y] = d;
                if (d) put(available[x], pos[y]);
            }
        }

        for (int i = n; i >= 1; --i) {
            int x = a[i];
            for (int j = n; j > i; --j) {
                int y = a[j];
                if (g.anc[y][x]) continue;
                I common = 0;
                for (;;) {
                    int u = source(x, y, j, a);
                    if (!u) break;
                    int v = source(y, x, i, a);
                    if (!v) break;
                    I d = min(stock[x][u], stock[y][v]);
                    common += d;
                    if (!(stock[x][u] -= d)) eraseBit(available[x], pos[u]);
                    if (!(stock[y][v] -= d)) eraseBit(available[y], pos[v]);
                }
                g.pay[x][y] -= common;
                g.pay[y][x] -= common;
            }
        }
    }

    /** 将位置乘子的补偿转成逐步收费，保持真实费用差。 */
    void finalize() {
        for (Graph &g : graph) {
            for (int x = 1; x <= n; ++x) {
                I sum = min<I>(0, g.tilt[x]) * (n - g.hi[x]);
                for (int y = 1; y <= n; ++y) {
                    if (x == y) continue;
                    g.pay[x][y] += max<I>(0, g.tilt[y])
                                 - min<I>(0, g.tilt[x]);
                    sum += g.pay[x][y];
                }
                g.total[x] = sum;
            }
        }
    }

    /*
     收缩相邻事件后，每个外部任务只有前、后两种状态。
     从全部可选任务置于事件之后的状态开始扫描。
     每越过一个任务，两种方向的费用变化和位置补偿均为常数。
     一次扫描即可计算两种连接方向的最低联合代价。
    */

    /** 计算全部可能邻接边的双向收缩费用。 */
    void contractions(const Order &a) {
        Graph &g = graph[0], &r = graph[1];
        double factor = (quality0 + 80000.0 * (n - 1))
                      / (4.0 * budget);
        for (int x = 1; x <= n; ++x) {
            fill(g.energy[x], g.energy[x] + n + 1, 1e20f);
            fill(r.energy[x], r.energy[x] + n + 1, 1e20f);
        }
        I delta[N];
        for (int x = 1; x <= n; ++x) {
            if ((x & 7) == 0 && expired()) return;
            for (int y = x + 1; y <= n; ++y) {
                int l1 = max(g.lo[x], g.lo[y] - 1);
                int h1 = min(g.hi[x], g.hi[y] - 1);
                int l2 = max(g.lo[y], g.lo[x] - 1);
                int h2 = min(g.hi[y], g.hi[x] - 1);
                if (g.anc[x][y] || (g.anc[y] & r.anc[x]).any()) h1 = 0;
                if (g.anc[y][x] || (g.anc[x] & r.anc[y]).any()) h2 = 0;
                if (l1 > h1 && l2 > h2) continue;

                I sum = 0, slope = 2 * (g.tilt[x] + g.tilt[y]);
                int before = 0, count = 0;
                for (int k = 1; k <= n; ++k) {
                    int z = a[k];
                    if (z == x || z == y) continue;
                    I f = g.pay[x][z] + g.pay[y][z];
                    I b = r.pay[x][z] + r.pay[y][z];
                    if (g.anc[x][z] || g.anc[y][z]) {
                        ++before;
                        sum += b;
                    } else {
                        sum += f;
                        if (!r.anc[x][z] && !r.anc[y][z])
                            delta[count++] = b - f + slope;
                    }
                }
                int t = before + 1;
                int ax = g.tilt[x] >= 0 ? g.lo[x] : g.hi[x];
                int ay = g.tilt[y] >= 0 ? g.lo[y] : g.hi[y];
                sum += 2 * (g.tilt[x] * (t - ax) + g.tilt[y] * (t - ay));
                I m1 = INF, m2 = INF;
                for (int j = 0; j <= count; ++j, ++t) {
                    if (t >= l1 && t <= h1) m1 = min(m1, sum);
                    if (t >= l2 && t <= h2) m2 = min(m2, sum);
                    if (j < count) sum += delta[j];
                }
                if (m1 < INF) {
                    I c = m1 + g.pay[x][y] + r.pay[y][x] + 2 * g.tilt[y];
                    g.energy[x][y] = r.energy[y][x] =
                        float(factor * max<I>(0, c));
                }
                if (m2 < INF) {
                    I c = m2 + g.pay[y][x] + r.pay[x][y] + 2 * g.tilt[x];
                    g.energy[y][x] = r.energy[x][y] =
                        float(factor * max<I>(0, c));
                }
            }
        }
    }

    /** 从扣除收缩费用后的连接中提取两个替代机会及其保留价值。 */
    void ports() {
        double alpha = 0.000002 * (quality0 + 80000.0 * (n - 1));
        vector<pair<double, int>> v;
        v.reserve(n);
        for (int pass = 0; pass < 2; ++pass) {
            double old[2][N]{};
            for (int d = 0; d < 2; ++d)
                for (int x = 1; x <= n; ++x)
                    old[d][x] = graph[d].port[x].value;

            for (int d = 0; d < 2; ++d) {
                Graph &g = graph[d];
                for (int x = 1; x <= n; ++x) {
                    v.clear();
                    for (int y = 1; y <= n; ++y) {
                        if (g.energy[x][y] > 1e15f) continue;
                        Edge e = g.edge[x][y];
                        double w = e.gain - alpha * e.risk
                                 - 0.95 * g.energy[x][y];
                        if (pass) w -= 0.42 * old[d ^ 1][y];
                        v.emplace_back(w, y);
                    }
                    Port &p = g.port[x];
                    if (v.empty()) {
                        p.value = -40000;
                        continue;
                    }
                    int take = min(int(v.size()),
                                   clamp(int(sqrt(double(v.size()))), 3, 12));
                    partial_sort(v.begin(), v.begin() + take, v.end(),
                                 greater<pair<double, int>>());
                    double mean = 0;
                    for (int j = 0; j < take; ++j) mean += v[j].first;
                    mean /= take;
                    if (!pass) {
                        p.value = clamp(mean, -90000.0, 100000.0);
                    } else {
                        p.first = v[0].second;
                        p.second = take > 1 ? v[1].second : 0;
                        double floor = mean - 4200;
                        p.a = clamp(v[0].first - floor, 0.0, 52000.0);
                        p.b = take > 1 ?
                              clamp(v[1].first - floor, 0.0, p.a) : 0;
                    }
                }
            }
        }
    }
};

Dual dual;

struct Fee {
    float joint, reference;
};

struct Triple {
    short a, b;
    float amount;
};

struct State {
    Fee loss[N];
    Order slack;
    Mask ready, pending;
    double score, cost;
    U hash;
    int last, zero, one;
};

struct Candidate {
    double key, score, cost;
    int parent, x;

    /** 按预测联合目标降序比较扩展。 */
    bool operator<(const Candidate &other) const {
        return key > other.key;
    }
};

struct Trace {
    short parent, x;
};

struct GlobalSearch {
    Graph *g;
    Order a, initial;
    int pos[N], lo[N], hi[N];
    Mask released[N], due[N], parents[N];
    vector<int> children[N];
    vector<Triple> triples[N];
    Fee remove[N][N], base[N];
    float link[N][N], correction[N];
    State layer[2][W + 2];
    Trace trace[N][W + 2];
    Candidate pool[6 * W + 16];
    U keys[TABLE];
    int stamp[TABLE], place[TABLE], epoch = 0;
    int size, width, radius;
    double threshold, beta, mix, look, noise, room;
    bool pure;

    /** 按参考位置编号，构造受偏序传播约束的全局搜索域。 */
    int domain(const Order &donor, bool focused) {
        int other[N]{};
        for (int i = 1; i <= n; ++i) {
            pos[a[i]] = i;
            other[donor[i]] = i;
            children[i].clear();
            triples[i].clear();
            parents[i].fill(0);
            released[i].fill(0);
            due[i].fill(0);
        }
        int span = focused ? 3 + int(35 * unit() * unit()) : n;
        bool cross = focused && unit() < 0.36;
        double pin = focused && unit() < 0.32 ? 0.05 + 0.3 * unit() : 0;
        radius = 1;
        int area = 0;

        for (int i = 1; i <= n; ++i) {
            int x = a[i], q = cross ? other[x] : i;
            int range = pin && unit() < pin ? 0 : span;
            lo[i] = max(g->lo[x], min(i, q) - range);
            hi[i] = min(g->hi[x], max(i, q) + range);
            int earliest = lo[i];
            for (int y : g->in[x]) {
                int j = pos[y];
                put(parents[i], j);
                children[j].push_back(i);
                lo[i] = max(lo[i], lo[j] + 1);
                earliest = max(earliest, j + 1);
            }
            area += i - earliest + 1;
        }
        for (int i = n; i >= 1; --i) {
            for (int j : children[i]) hi[i] = min(hi[i], hi[j] - 1);
            radius = max({radius, i - lo[i], hi[i] - i});
            put(released[lo[i]], i);
            put(due[hi[i]], i);
        }
        for (int t = 2; t <= n; ++t)
            for (int k = 0; k < K; ++k) {
                released[t][k] |= released[t - 1][k];
                due[t][k] |= due[t - 1][k];
            }
        initialSlack(hi, initial);
        return area;
    }

    /** 加入一个二次机会项，固定次序时直接归入较早端点。 */
    void pairTerm(int i, int j, double amount) {
        if (!i || !j || i == j || amount == 0) return;
        if (i > j) swap(i, j);
        float v = float(amount);
        base[i].joint += v;
        if (j - i > 2 * radius || hi[i] <= lo[j]) return;
        base[j].joint += v;
        remove[i][j].joint += v;
        remove[j][i].joint += v;
    }

    /** 加入负三次项，使两个替代机会只计算其中较优者。 */
    void tripleTerm(int i, int j, int k, double amount) {
        if (!i || !j || !k || amount <= 0) return;
        if (i > j) swap(i, j);
        if (j > k) swap(j, k);
        if (i > j) swap(i, j);
        if (i == j || j == k) return;
        if (k - i > 2 * radius || hi[i] <= lo[k] || hi[j] <= lo[k]) {
            pairTerm(i, j, -amount);
            return;
        }
        if (hi[i] <= lo[j]) {
            pairTerm(i, k, -amount);
            return;
        }
        float v = float(amount);
        base[i].joint -= v;
        base[j].joint -= v;
        base[k].joint -= v;
        triples[i].push_back({short(j), short(k), v});
        triples[j].push_back({short(i), short(k), v});
        triples[k].push_back({short(i), short(j), v});
    }

    /** 将端点的两个可替代连接编译成剩余集合多项式。 */
    void opportunity(int i, const Port &p, double factor) {
        if (!p.first) return;
        int j = pos[p.first], k = pos[p.second];
        double u = factor * p.a, v = factor * p.b;
        base[i].joint -= float(u);
        pairTerm(i, j, u);
        if (k && v > 0) {
            pairTerm(i, k, v);
            tripleTerm(i, j, k, v);
        }
    }

    /** 预计算混合费用势和精确参考排列的删除费用差。 */
    void prepareFees() {
        int span = 2 * radius;
        for (int i = 1; i <= n; ++i) {
            int x = a[i];
            int l = max(1, i - span), h = min(n, i + span);
            I sum = g->total[x];
            for (int j = 1; j < l; ++j) sum -= g->pay[x][a[j]];
            double ref = 0;
            for (int j = l; j <= h; ++j) {
                int y = a[j];
                double c = j < i ? beta * det(g->v[x], g->v[y]) : 0;
                double f = mix * beta * g->pay[x][y] + (1 - mix) * c;
                remove[j][i] = {float(f), float(c)};
                ref += c;
            }
            base[i] = {float(mix * beta * sum + (1 - mix) * ref),
                       float(ref)};
        }
    }

    /** 按真实边际收益定价，并加入参考连接及替代机会。 */
    void prepareLinks(const Order &other, int dir, double scale,
                      bool early, bool focused) {
        Graph &r = graph[dir ^ 1];
        int next[N]{};
        for (int i = 1; i <= n + 1; ++i) next[other[i - 1]] = other[i];

        double alpha = 0.000002 * scale;
        double norm = early ? 0.96 : 0.57 + 0.64 * unit();
        double bonus = early ? 0 : 16500 * unit() * unit();
        double reserve = early ? 0.06 :
                         (focused ? 0.58 + 0.42 * unit()
                                  : 0.10 + 0.82 * unit());
        double strength = early ? 0.36 : 0.06 + 0.56 * unit();
        if (!early && unit() < 0.14) strength = 0;

        auto value = [&](int i, int j) {
            int x = a[i], y = a[j];
            Edge e = g->edge[x][y];
            return float(e.gain - alpha * e.risk
                - 0.5 * norm * (g->port[x].value + r.port[y].value)
                + (x && y && next[x] == y ? bonus : 0));
        };

        for (int i = 1; i <= n; ++i) {
            link[0][i] = value(0, i);
            link[i][0] = value(i, 0);
            int l = max(1, i - 2 * radius - 1);
            int h = min(n, i + 2 * radius + 1);
            for (int j = l; j <= h; ++j) link[i][j] = value(i, j);
            if (strength) {
                opportunity(i, g->port[a[i]], strength);
                opportunity(i, r.port[a[i]], strength);
            }
        }

        double mean = 0;
        for (int i = 1; i < n; ++i) mean += link[i][i + 1];
        mean /= max(1, n - 1);
        double opening = 4000 + 28000 * unit() - min(0.0, 0.72 * mean);
        for (int i = 1; i < n; ++i) {
            double w = clamp(link[i][i + 1] + opening, 0.0, 82000.0);
            pairTerm(i, i + 1, reserve * w);
        }
    }

    /** 检查某个任务的全部直接前驱是否已执行。 */
    inline bool unlocked(int x, const Mask &pending) const {
        for (int k = 0; k < K; ++k)
            if (parents[x][k] & pending[k]) return false;
        return true;
    }

    /** 计算当前饱和切口及删除一个任务后的候选切口。 */
    inline int cuts(State &s, int t) const {
        int end = min(n, t + 2 * radius + 1);
        int z = t + 1;
        while (z < end && s.slack[z]) ++z;
        s.zero = z;
        if (look) {
            int u = t + 1;
            while (u < z && s.slack[u] > 1) ++u;
            s.one = u;
        }
        return s.slack[t] ? z : t;
    }

    /** 在真实解锁集合中计算下一步的最佳联合边际收益。 */
    double continuation(const State &s, int x, int t) {
        int bound = s.one < hi[x] ? s.one : s.zero;
        Mask pending = s.pending, ready = s.ready;
        eraseBit(pending, x);
        eraseBit(ready, x);
        for (int y : children[x])
            if (unlocked(y, pending)) put(ready, y);

        for (const Triple &v : triples[x]) {
            if (has(pending, v.a) && has(pending, v.b)) {
                correction[v.a] += v.amount;
                correction[v.b] += v.amount;
            }
        }
        double high = -1e100;
        int start = max(1, t + 1 - radius) >> 6;
        int end = min(n, t + 1 + radius) >> 6;
        for (int k = start; k <= end; ++k) {
            U mask = ready[k] & released[t + 1][k] & due[bound][k];
            while (mask) {
                int y = k * 64 + countr_zero(mask);
                mask &= mask - 1;
                double w = -double(s.loss[y].joint) - correction[y];
                if (abs(x - y) <= 2 * radius) w += remove[x][y].joint;
                if (!pure) {
                    w += link[x][y];
                    if (t + 1 == n) w += link[y][0];
                }
                high = max(high, w);
            }
        }
        for (const Triple &v : triples[x])
            correction[v.a] = correction[v.b] = 0;
        return high < -1e90 ? -1e70 : high;
    }

    /*
     位置半径为 r 时，本层只能执行参考位置在 t±r 内的任务。
     距离超过 2r 的点对次序固定。因此只需更新到 t+3r，
     更远的任务直到进入活动区间时仍保持初始边际费用。
    */

    /** 更新活动范围内的费用、窗口余量和三次项的边际值。 */
    void extend(State &d, const State &s, const Candidate &e, int t) {
        int x = e.x;
        d.hash = s.hash ^ itemSalt[x];
        d.score = e.score;
        d.cost = e.cost;
        d.last = x;
        d.pending = s.pending;
        d.ready = s.ready;
        eraseBit(d.pending, x);
        eraseBit(d.ready, x);
        for (int y : children[x])
            if (unlocked(y, d.pending)) put(d.ready, y);

        int end = min(n, t + 2 * radius + 1);
        int h = hi[x];
        for (int j = t + 1; j < h; ++j)
            d.slack[j] = short(s.slack[j] - 1);
        memcpy(d.slack.data() + h, s.slack.data() + h,
               size_t(end - h + 1) * sizeof(short));
        if (end < n) d.slack[end + 1] = initial[end + 1];

        int l = max(1, t + 1 - radius);
        end = min(n, t + 3 * radius);
        h = min(end, x + 2 * radius);
        const Fee *row = remove[x];
        for (int j = l; j <= h; ++j) {
            d.loss[j].joint = s.loss[j].joint - row[j].joint;
            d.loss[j].reference = s.loss[j].reference - row[j].reference;
        }
        if (h < end)
            memcpy(d.loss + h + 1, s.loss + h + 1,
                   size_t(end - h) * sizeof(Fee));
        if (end < n) d.loss[end + 1] = base[end + 1];

        for (const Triple &v : triples[x]) {
            if (has(d.pending, v.a) && has(d.pending, v.b)) {
                d.loss[v.a].joint += v.amount;
                d.loss[v.b].joint += v.amount;
            }
        }
    }

    /** 以已选集合和末任务构造等价状态标识。 */
    inline U identity(const State *cur, const Candidate &e) const {
        return cur[e.parent].hash ^ (pure ? itemSalt[e.x] : tailSalt[e.x]);
    }

    /** 在线合并等价前缀，只保留预测值最高的标签。 */
    inline void insert(const State *cur, const Candidate &e) {
        U key = identity(cur, e);
        unsigned slot = unsigned(key >> 32) & (TABLE - 1);
        while (stamp[slot] == epoch && keys[slot] != key)
            slot = (slot + 1) & (TABLE - 1);
        if (stamp[slot] == epoch) {
            Candidate &old = pool[place[slot]];
            if (e.key > old.key) old = e;
        } else {
            stamp[slot] = epoch;
            keys[slot] = key;
            place[slot] = size;
            pool[size++] = e;
        }
    }

    /** 截取领先候选并重建本层散列表。 */
    void compact(const State *cur) {
        int keep = 3 * width;
        nth_element(pool, pool + keep, pool + size);
        threshold = pool[keep].key;
        ++epoch;
        size = 0;
        for (int i = 0; i < keep; ++i) {
            Candidate e = pool[i];
            insert(cur, e);
        }
    }

    /** 利用父指针恢复搜索路径，未搜索部分接回参考排列。 */
    Solution recover(int depth, int index, int dir) const {
        Order out = a;
        for (int t = depth; t >= 1; --t) {
            Trace e = trace[t][index];
            out[t] = a[e.x];
            index = e.parent;
        }
        return evaluate(out, dir);
    }

    /** 在偏序理想格上联合搜索费用、连接和窗口约束。 */
    Solution run(const Solution &ref, const Solution &donor, int dir,
                 bool onlyCost, double price, int generation,
                 bool focused, double blend, double breadth) {
        g = &graph[dir];
        pure = onlyCost;
        mix = blend;
        a = orient(ref.a, dir);
        Order other = orient(donor.a, dir);
        bool early = generation < 2;
        int area = domain(other, focused);
        bool narrow = area < 30 * n;
        double work = narrow ? 58000.0 : 25500.0;
        if (pure) work *= 1.32;
        if (focused && radius < 20) work *= 1.12;
        width = clamp(int(work * breadth / max(24, n)), 16, W);
        look = narrow || (!pure && (early || unit() < 0.28)) ?
               (early ? 0.69 : 0.28 + 0.70 * unit()) : 0;
        if (!early && unit() < 0.17) look = 0;

        double scale = max(1.0, 0.75 * max(best.quality, ref.quality)
                           + 0.25 * (quality0 + 80000.0 * (n - 1)));
        double typical = max(1.0, 2.0 * (ref.cost - fixedCost)
                                    / max(1, n * (n - 1)));
        beta = pure ? 1000.0 / typical : price * scale / double(budget);
        room = beta * double(budget - ref.cost);
        noise = pure ? (early ? 0.005 : 20 + 4300 * unit() * unit())
                     : (early ? 0 : 14500 * unit() * unit());

        prepareFees();
        if (!pure) prepareLinks(other, dir, scale, early, focused);

        State *cur = layer[0], *next = layer[1];
        State &root = cur[0];
        root.ready.fill(0);
        root.pending.fill(0);
        root.slack = initial;
        root.last = 0;
        root.hash = 0;
        root.score = root.cost = 0;
        for (int i = 1; i <= n; ++i) {
            put(root.pending, i);
            if (g->in[a[i]].empty()) put(root.ready, i);
            root.loss[i] = base[i];
        }

        int count = 1;
        U referenceHash = 0;
        for (int t = 1; t <= n; ++t) {
            if (expired()) {
                if (t > 1) recover(t - 1, 0, dir);
                return ref;
            }
            referenceHash ^= itemSalt[t];
            ++epoch;
            size = 0;
            threshold = -1e100;
            Candidate anchor{-1e100, 0, 0, -1, 0};
            double anchorKey = -1e100;
            double allowance = max(0.0, room) * (0.06 + 0.94 * t / n);
            int first = max(1, t - radius) >> 6;
            int last = min(n, t + radius) >> 6;

            for (int h = 0; h < count; ++h) {
                State &s = cur[h];
                int bound = cuts(s, t);
                for (int k = first; k <= last; ++k) {
                    U mask = s.ready[k] & released[t][k] & due[bound][k];
                    while (mask) {
                        int x = k * 64 + countr_zero(mask);
                        mask &= mask - 1;
                        double c = s.cost + s.loss[x].reference;
                        double score = s.score - s.loss[x].joint;
                        if (!pure) {
                            score += link[s.last][x];
                            if (t == n) score += link[x][0];
                        }
                        double key = score;
                        if (!pure) key -= 2.65 * max(0.0, c - allowance);

                        // 每层保留能够回接完整参考后缀的最佳前缀。
                        if ((s.hash ^ itemSalt[x]) == referenceHash) {
                            double v = key;
                            if (!pure && t < n) v += link[x][t + 1];
                            if (!pure && room >= 0 && c > room + 3)
                                v -= 1e14;
                            if (v > anchorKey) {
                                anchorKey = v;
                                anchor = {key, score, c, h, x};
                            }
                        }
                        if (noise) key += noise * unit();
                        if (key <= threshold) continue;
                        insert(cur, {key, score, c, h, x});
                        if (size >= 6 * width) compact(cur);
                    }
                }
            }
            if (anchor.parent < 0) return ref;

            int shortlist = look && t < n ?
                            (narrow ? 3 * width : 2 * width) : width;
            if (size > shortlist) {
                nth_element(pool, pool + shortlist, pool + size);
                size = shortlist;
            }
            if (look && t < n)
                for (int i = 0; i < size; ++i) {
                    Candidate &e = pool[i];
                    e.key += look * continuation(cur[e.parent], e.x, t);
                }
            if (size > width) {
                nth_element(pool, pool + width, pool + size);
                size = width;
            }

            int made = 0;
            auto accept = [&](const Candidate &e) {
                trace[t][made] = {short(e.parent), short(e.x)};
                extend(next[made++], cur[e.parent], e, t);
            };
            U anchorId = identity(cur, anchor);
            accept(anchor);
            for (int i = 0; i < size; ++i)
                if (identity(cur, pool[i]) != anchorId)
                    accept(pool[i]);
            count = made;
            swap(cur, next);
        }

        Solution result = ref;
        double high = -1e100;
        for (int h = 0; h < count; ++h) {
            Solution s = recover(n, h, dir);
            if (s.cost == INF) continue;
            double key = pure ? -double(s.cost) :
                s.value - (3 * price + 1) *
                          max(0.0, double(s.cost - budget) / budget);
            if (key > high) {
                high = key;
                result = s;
            }
        }
        return result;
    }
};

GlobalSearch globalSearch;

struct Move {
    double gain = 0;
    I cost = 0;
    int i = 0, j = 0, k = 0, l = 0;
};

struct Refinement {
    Graph *g;
    Order a;
    int pos[N], left[N][ARM + 1], right[N][ARM + 1];
    int lc[N], rc[N], reach[N];
    Vec prefix[N];
    double old[N], alpha, beta;
    I room;
    bool pure, limited;
    Move moves[2 * N];

    /** 计算当前对数目标下相邻连接的边际价值。 */
    inline double weight(int x, int y) const {
        if (pure) return 0;
        Edge e = g->edge[x][y];
        return e.gain - alpha * e.risk;
    }

    /** 求切口 i 改接到切口 j 后继的收益差。 */
    inline double connect(int i, int j) const {
        return weight(a[i - 1], a[j]) - old[i];
    }

    /** 以两个区间向量计算三段重排的完整点对费用差。 */
    inline I change(int i, int j, int k, int l) const {
        return det(prefix[l] - prefix[j], prefix[k] - prefix[i]);
    }

    /** 分别保存每个中心的短距离和长距离最佳改动。 */
    inline void offer(int center, int i, int j, int k, int l,
                      double arcs, I dc) {
        double gain = arcs - beta * dc;
        Move &m = moves[2 * center + (l - i > 12)];
        if (gain > m.gain + 1e-7 && (!limited || dc <= room))
            m = {gain, dc, i, j, k, l};
    }

    /** 通过外部前驱、后继及窗口求短片段可移动的最远边界。 */
    void ranges(int cap) {
        int pred[N]{}, succ[N];
        fill(succ, succ + n + 2, n + 1);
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

    /** 提前执行一个任务，沿祖先和截止期扩张必须同行的集合。 */
    void pull(int end) {
        int root = a[end - 1];
        bitset<N> need = g->anc[root];
        Vec mass = g->v[root];
        int firstA = root, firstB = 0, lastB = 0;
        int count = 1, slack = end - 1 - g->lo[root];
        I dc = 0;
        double inner = 0;
        for (int i = end - 2; i >= 1 && slack > 0; --i) {
            int x = a[i];
            inner -= old[i + 1];
            if (need[x] || g->hi[x] - i < count) {
                inner += weight(x, firstA);
                firstA = x;
                need |= g->anc[x];
                mass = mass + g->v[x];
                ++count;
                slack = min(slack, i - g->lo[x]);
            } else {
                --slack;
                dc += det(mass, g->v[x]);
                if (firstB) inner += weight(x, firstB);
                else lastB = x;
                firstB = x;
                double arcs = inner + weight(a[i - 1], firstA)
                            + weight(root, firstB) + weight(lastB, a[end])
                            - old[i] - old[end];
                offer(end, i, 0, 0, end, arcs, dc);
            }
        }
    }

    /** 稳定分离选中的祖先闭包，保留两部分内部顺序。 */
    void applyPull(Order &out, int begin, int end) const {
        bitset<N> need;
        need.set(a[end - 1]);
        int count = 0;
        for (int i = end - 1; i >= begin; --i) {
            int x = a[i];
            if (need[x] || g->hi[x] - i < count) {
                need.set(x);
                need |= g->anc[x];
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
     切口 i<=j<k<=l 划分出 A,H,B，重排成 B,H,A。
     中段 H 整体移动 |B|-|A|，因此只需维护两个最小窗口余量。
     允许一侧为空即可同时覆盖双向插入。
    */

    /** 枚举可移动的两端片段及任意长度的中间片段。 */
    void enumerate(int j, int cap) {
        int last = max(right[j][1], reach[j]);
        int back = n, forward = n;
        for (int k = j + 1; k <= last; ++k) {
            int x = a[k - 1];
            back = min(back, k - 1 - g->lo[x]);
            forward = min(forward, g->hi[x] - k + 1);
            bool canA = k <= right[j][1];
            if (!canA && (!forward || k > reach[j])) break;
            bool canB = lc[k] && left[k][1] <= j;
            if (!canA && !canB) continue;

            if (cap == 1) {
                if (canA && back)
                    offer(j, j - 1, j, k, k,
                          connect(j - 1, j) + connect(j, k)
                          + connect(k, j - 1),
                          change(j - 1, j, k, k));
                if (canB && forward)
                    offer(j, j, j, k, k + 1,
                          connect(j, k) + connect(k, k + 1)
                          + connect(k + 1, j),
                          change(j, j, k, k + 1));
                if (canA && canB && right[j][1] > k && left[k][1] < j)
                    offer(j, j - 1, j, k, k + 1,
                          connect(j - 1, k) + connect(k, j - 1)
                          + connect(j, k + 1) + connect(k + 1, j),
                          change(j - 1, j, k, k + 1));
                continue;
            }

            if (canB && forward) {
                double first = connect(j, k);
                int high = min(forward, lc[k]);
                for (int b = 1; b <= high && left[k][b] <= j; ++b) {
                    int l = k + b;
                    offer(j, j, j, k, l,
                          first + connect(k, l) + connect(l, j),
                          change(j, j, k, l));
                }
            }

            for (int d = 1; d <= rc[j]; ++d) {
                int limit = right[j][d] - k;
                if (limit < 0) break;
                int i = j - d;
                if (d <= back)
                    offer(j, i, j, k, k,
                          connect(i, j) + connect(j, k) + connect(k, i),
                          change(i, j, k, k));
                if (!limit || !lc[k] || left[k][1] > i) continue;
                int low = max(1, d - back);
                int high = min({limit, lc[k], d + forward});
                if (low > high) continue;
                double first = connect(i, k) + connect(k, i);
                for (int b = low; b <= high && left[k][b] <= i; ++b) {
                    int l = k + b;
                    offer(j, i, j, k, l,
                          first + connect(j, l) + connect(l, j),
                          change(i, j, k, l));
                }
            }
        }
    }

    /** 按联合收益选择互不共享切口的改动，并核算总费用。 */
    bool commit(Solution &s, int dir, bool shaking) {
        int id[2 * N], count = 0;
        for (int j = 2; j <= 2 * (n + 1) + 1; ++j)
            if (moves[j].i) id[count++] = j;
        if (!count) return false;
        sort(id, id + count, [&](int x, int y) {
            return moves[x].gain > moves[y].gain;
        });
        bool used[N]{};
        Order out = a;
        I available = room;
        int changed = 0;
        for (int h = 0; h < count; ++h) {
            const Move &m = moves[id[h]];
            if (limited && m.cost > available) continue;
            bool legal = true;
            for (int j = m.i; j <= m.l; ++j)
                if (used[j]) {
                    legal = false;
                    break;
                }
            if (!legal) continue;
            for (int j = m.i; j <= m.l; ++j) used[j] = true;

            if (!m.j) {
                applyPull(out, m.i, m.l);
            } else {
                int at = m.i;
                for (int z = m.k; z < m.l; ++z) out[at++] = a[z];
                for (int z = m.j; z < m.k; ++z) out[at++] = a[z];
                for (int z = m.i; z < m.j; ++z) out[at++] = a[z];
            }
            available -= m.cost;
            ++changed;
        }
        if (!changed) return false;
        Solution next = evaluate(out, dir);
        if (next.cost == INF) return false;
        if (!shaking && pure && next.cost >= s.cost) return false;
        if (!shaking && limited && next.value <= s.value + 1e-13)
            return false;
        s = next;
        return true;
    }

    /** 执行一次批量重排，扰动时降低少量旧连接的临时价值。 */
    bool run(Solution &s, int dir, int cap, bool onlyCost, double price,
             double density = 0, double amplitude = 0) {
        g = &graph[dir];
        a = orient(s.a, dir);
        pure = onlyCost;
        limited = !pure && !density && s.cost <= budget;
        room = budget - s.cost;
        alpha = 0.000002 * max(1, s.quality);
        beta = pure ? 1.0 : price * max(1, s.quality) / double(budget);
        cap = min(cap, ARM);
        prefix[1] = {0, 0};
        for (int i = 1; i <= n; ++i) {
            pos[a[i]] = i;
            prefix[i + 1] = prefix[i] + g->v[a[i]];
        }
        for (int i = 1; i <= n + 1; ++i) {
            old[i] = weight(a[i - 1], a[i]);
            if (density && unit() < density)
                old[i] -= amplitude * (0.5 + unit());
        }
        fill(moves, moves + 2 * (n + 2), Move{});
        ranges(cap);
        for (int j = 1; j <= n + 1; ++j) {
            if ((j & 7) == 0 && expired()) return false;
            if (cap > 1 && !density && j >= 3) pull(j);
            enumerate(j, cap);
        }
        return commit(s, dir, density > 0);
    }
};

Refinement refinement;

/** 逐步扩大重排范围，超出预算时连续提高费用权重。 */
void polish(Solution &s, bool costOnly, bool deep, double initialPrice) {
    int dir = int(bits() & 1);
    int quiet = 0, widePasses = 0;
    int typical = mobility > 85000 ? 2 : (mobility > 20000 ? 3 : 5);
    int wide = min(ARM, 5 + 120000 / (mobility + 6000));
    int rounds = n >= 300 ? 24 : 35;
    double price = max(initialPrice, 1.65);

    for (int iter = 0; iter < rounds && !expired(); ++iter) {
        bool over = s.cost > budget;
        bool pure = costOnly || (over && price >= 155);
        int cap = quiet == 0 ? 1 : (quiet <= 2 ? typical : wide);
        if (quiet >= 3) {
            if (!deep || widePasses >= 2) break;
            ++widePasses;
        }
        I before = s.cost;
        bool changed = refinement.run(s, dir, cap, pure, over ? price : 1.0);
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

/** 对多个分散切口施加一次性惩罚，再恢复真实目标进行改进。 */
void perturb(Solution &s, bool pure, double price, int stagnant) {
    double pairCost = max(1.0, 2.0 * (s.cost - fixedCost)
                                  / max(1, n * (n - 1)));
    double density = 0.008 + 0.081 * unit() * unit() + 3.0 / n;
    if (stagnant > 10) density *= 1.5;
    density = min(0.62, density);
    double amount = pure ? pairCost * (3 + 57 * unit())
                         : 55000 + 128000 * unit();
    int rounds = 1 + int(bits() % 3);
    for (int k = 0; k < rounds && !expired(); ++k)
        if (!refinement.run(s, int(bits() & 1), k ? 2 : 1,
                            pure, price, density, amount))
            density = min(0.75, density * 2);
}

struct Archive {
    static constexpr int LIMIT = 12;
    Solution entry[LIMIT];
    int size = 0, cursor = 0;

    /** 保留具有不同连接结构的近期搜索终点。 */
    void add(const Solution &s, bool pure) {
        int next[N]{};
        for (int i = 1; i <= n + 1; ++i) next[s.a[i - 1]] = s.a[i];
        int limit = max(2, n / 38);
        for (int j = 0; j < size; ++j) {
            int different = 0;
            for (int i = 1; i <= n + 1; ++i) {
                different += next[entry[j].a[i - 1]] != entry[j].a[i];
                if (different > limit) break;
            }
            if (different <= limit) {
                if (pure ? s.cost < entry[j].cost : s.value > entry[j].value)
                    entry[j] = s;
                return;
            }
        }
        if (size < LIMIT) entry[size++] = s;
        else {
            entry[cursor] = s;
            cursor = (cursor + 1) % LIMIT;
        }
    }

    /** 随机抽取独立搜索终点作为重组供体。 */
    Solution sample(const Solution &fallback) const {
        return size ? entry[bits() % size] : fallback;
    }
};

/** 协调双向费用构造、全局连接搜索、重组和预算修复。 */
void optimize() {
    seed(0, false);
    seed(1, false);
    if (n <= 1 || !mobility || expired()) return;
    seed(0, true);
    seed(1, true);

    Solution low = cheapest;
    polish(low, true, true, 1.0);
    if (expired()) return;

    dual.balance();
    dual.eliminate(0, cheapest.a);
    dual.eliminate(1, cheapest.a);
    if (expired()) return;
    dual.contractions(cheapest.a);
    if (expired()) return;
    dual.finalize();
    dual.ports();

    bool coupled = relations >= n && mobility > 5 * n;
    if (coupled || cheapest.cost > budget) {
        for (int dir = 0; dir < 2 && !expired(); ++dir) {
            Solution ref = cheapest;
            Solution s = globalSearch.run(ref, ref, dir, true, 1.0, dir,
                                           false, dir ? 0.94 : 1.0, 1.32);
            polish(s, true, dir == 1, 1.0);
        }
    }

    Archive archive;
    double price = 1.0;
    int stagnant = 0, sweeps = 0, costSweeps = 0;

    for (int gen = 0; !expired(); ++gen) {
        bool hard = best.cost > budget;
        Solution champion = hard ? cheapest : best;
        Solution other = archive.sample(champion);
        I previousCost = cheapest.cost;
        double previousValue = best.value;
        Solution s;

        bool broad = gen < 3 || gen % (coupled ? 3 : 4) == 0 ||
                     (hard && gen % 2 == 0) || stagnant % 13 == 12;
        bool focused = !broad && !hard &&
                       (gen % 7 == 3 || (coupled && gen % 6 == 5) ||
                        (stagnant > 8 && unit() < 0.24));

        if (broad || focused) {
            Solution ref = champion;
            if (gen < 2 || (!focused && unit() < (coupled ? 0.31 : 0.21)))
                ref = cheapest;
            else if (archive.size && unit() < 0.29) ref = other;
            Solution donor = unit() < 0.63 ? champion : other;
            int dir = gen < 2 ? gen : int(bits() & 1);

            double blend;
            if (gen < 2) blend = dir ? 0.73 : 0.98;
            else if (focused) blend = 0.04 + 0.56 * unit();
            else if (hard) blend = 0.58 + 0.42 * unit();
            else {
                int mode = sweeps % 6;
                blend = mode == 0 ? 0.0 :
                        (mode == 1 ? 1.0 : 0.17 + 0.82 * unit());
            }

            double breadth = gen < 2 ? 1.02 : 0.54 + 1.27 * unit();
            if (focused) breadth *= 0.85;
            if (stagnant > 12) breadth *= 1.19;
            if (hard && stagnant > 8)
                breadth *= 1.0 + min(1.65, stagnant / 24.0);

            double searchPrice = gen < 2 ? 1.0 :
                max(0.48, price * (0.68 + 0.76 * unit()));
            if (coupled && !hard && !focused && sweeps % 8 == 5)
                searchPrice *= 1.35 + 0.55 * unit();

            s = globalSearch.run(ref, donor, dir, hard, searchPrice,
                                 gen, focused, blend, breadth);
            ++sweeps;
            if (!hard) {
                if (s.cost > budget) price = min(105.0, price * 1.47);
                else if (budget - s.cost > max<I>(1, budget / 320))
                    price = max(1.0, price * 0.81);
                else price = max(1.0, price * 0.986);
            }
        } else {
            s = unit() < 0.71 ? champion : other;
            if (!hard && price > 1.08 && unit() < 0.24)
                refinement.run(s, int(bits() & 1), 2, false,
                               price * (1.08 + unit()));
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
        if (hard || s.cost <= budget) archive.add(s, hard);

        bool improved = hard ? cheapest.cost < previousCost :
                               best.value > previousValue + 1e-11;
        stagnant = improved ? 0 : stagnant + 1;

        // 偏序较强时独立拓宽纯费用搜索，持续更新低费用参考序。
        if (coupled && !hard && gen > 3 && gen % 16 == 11 && !expired()) {
            Solution ref = cheapest;
            int dir = costSweeps++ & 1;
            double breadth = 0.98 + 1.35 * unit();
            double blend = costSweeps % 3 == 1 ? 1.0 : 0.54 + 0.46 * unit();
            Solution candidate = globalSearch.run(
                ref, champion, dir, true, 1.0, gen, false, blend, breadth);
            polish(candidate, true, costSweeps % 3 == 0, 1.0);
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

} // namespace orbit

/** 单实例标准输入输出入口。 */
int main() {
    return orbit::solve();
}