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

namespace prism {
using namespace std;
using I = long long;
using U = uint64_t;
using Clock = chrono::steady_clock;

const auto startup = Clock::now();
constexpr int N = 504;
constexpr int K = 8;
constexpr int WIDTH = 1152;
constexpr int ARM = 20;
constexpr int TABLE = 32768;
constexpr I INF = 1LL << 61;
using Order = array<short, N>;
using Mask = array<U, K>;

/*
 全局决策采用偏序上的反向费用消元。

 对不可比任务 x,y，令 d(x,y)=O_x P_y-P_x O_y。
 初始时 x 在 y 之前的损失为 max(0,d(x,y))。
 若 x 早于 y，则 x 必然早于 y 的所有后继。因此可以从
 x 对这些后继的尚未使用的损失中，提取一笔费用作为 x<y
 的保证金。反方向也能提取保证金，两者较小值必定支付，
 可以从两个方向同时扣除。按逆拓扑顺序消元，使后面的
 选择先为前面的选择提供费用信息。

 对两条独立链，消元后的累计损失满足后缀最优费用的递推。
 对一般偏序，每笔保证金只使用一次，得到可计算的费用下界。
 窗口通过任务位置的线性对偶项参与消元。

 高价值连接 x->y 还要求 y 的其他前驱早于 x，x 的其他
 后继晚于 y。将部分连接收益分配给这些必要比较，参与同一
 消元过程，再在相关任务执行时精确补偿。整个构造过程因此
 同时考虑远期费用和未来可能获得的连接。
*/

int n, baseQuality, mobility, relations;
I budget, fixedCost;
U randomState = 0x276459c18bdae37dULL;
U itemSalt[N], tailSalt[N];

/** 使用包含输入时间的统一搜索期限。 */
inline bool expired() {
    constexpr int limit = SEARCH_MS > 15 ? SEARCH_MS - 11 : SEARCH_MS;
    return Clock::now() - startup >= chrono::milliseconds(limit);
}

/** 生成搜索所用的伪随机位。 */
inline U bits() {
    randomState ^= randomState << 7;
    randomState ^= randomState >> 9;
    return randomState *= 0x9e3779b97f4a7c15ULL;
}

/** 返回半开单位区间内的随机实数。 */
inline double unit() {
    return (bits() >> 11) * 0x1.0p-53;
}

/** 从标准输入的分块缓冲区读取字符。 */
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

/** 按给定整数倍率读取十进制数，避免浮点输入误差。 */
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

/** 向压缩集合添加一个元素。 */
inline void include(Mask &a, int x) {
    a[x >> 6] |= U(1) << (x & 63);
}

/** 从压缩集合移除一个元素。 */
inline void exclude(Mask &a, int x) {
    a[x >> 6] &= ~(U(1) << (x & 63));
}

struct Vec {
    I o, p;

    /** 合并两个集合的费用向量。 */
    Vec operator+(Vec b) const {
        return {o + b.o, p + b.p};
    }

    /** 从前缀费用向量中分离区间。 */
    Vec operator-(Vec b) const {
        return {o - b.o, p - b.p};
    }
};

/** 计算两个集合交换次序产生的交叉费用。 */
inline I det(Vec a, Vec b) {
    return a.o * b.p - a.p * b.o;
}

struct Edge {
    int gain, risk;
};

struct Graph {
    Vec v[N];
    Edge e[N][N];
    int lo[N], hi[N], topo[N];
    vector<int> in[N], out[N];
    bitset<N> before[N];
    bool possible[N][N];
    double port[N];
    I tilt[N];
};

Graph graph[2];

/** 建立拓扑闭包，用全部祖先的释放时间收紧窗口。 */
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
        int count[N]{};
        for (int y = 1; y <= n; ++y)
            if (g.before[x][y]) ++count[g.lo[y]];
        int t = 1;
        for (int j = 1; j <= n; ++j)
            if (count[j]) t = max(t, j) + count[j];
        g.lo[x] = max(g.lo[x], t);
        for (int y : g.out[x])
            if (!--degree[y]) g.topo[++tail] = y;
    }
}

/** 去除存在其他路径的冗余偏序边。 */
void reduce(Graph &g, const Graph &r) {
    for (int x = 1; x <= n; ++x) g.in[x].clear();
    for (int x = 1; x <= n; ++x) {
        int count = 0;
        for (int y : g.out[x]) {
            if ((g.before[y] & r.before[x]).any()) continue;
            g.out[x][count++] = y;
            g.in[y].push_back(x);
        }
        g.out[x].resize(count);
    }
}

/** 估计窗口与偏序允许的优质邻接端点价值。 */
void preparePorts(int dir) {
    Graph &g = graph[dir], &r = graph[dir ^ 1];
    double alpha = 0.000002 * (baseQuality + 79000.0 * (n - 1));
    vector<double> values;
    for (int x = 1; x <= n; ++x) {
        values.clear();
        for (int y = 1; y <= n; ++y) {
            if (x == y || g.before[x][y]) continue;
            if (g.lo[x] + 1 > g.hi[y] || g.lo[y] > g.hi[x] + 1)
                continue;
            if ((g.before[y] & r.before[x]).any()) continue;
            g.possible[x][y] = true;
            Edge e = g.e[x][y];
            values.push_back(e.gain - alpha * e.risk);
        }
        if (values.empty()) {
            g.port[x] = -35000;
            continue;
        }
        int take = min(13, max(1, int(sqrt(double(values.size())))));
        partial_sort(values.begin(), values.begin() + take, values.end(),
                     greater<double>());
        double sum = 0;
        for (int i = 0; i < take; ++i) sum += values[i];
        g.port[x] = sum / take;
    }
}

/*
 位置乘子使比较系数变为 d(x,y)+p_x-p_y。
 固定其余乘子时，关于 p_x 的对偶函数分段线性，
 最优折点由允许的不可比前驱数量确定。
*/

/** 通过比较系数的分位数逐坐标调整窗口乘子。 */
void balanceWindows() {
    Graph &g = graph[0];
    I values[N];
    for (int pass = 0; pass < 10; ++pass) {
        bool changed = false;
        for (int k = 1; k <= n; ++k) {
            int x = g.topo[pass & 1 ? n + 1 - k : k];
            int fixed = int(g.before[x].count());
            int low = max(0, g.lo[x] - 1 - fixed);
            int high = max(0, g.hi[x] - 1 - fixed);
            int count = 0, positive = 0, nonnegative = 0;
            for (int y = 1; y <= n; ++y) {
                if (x == y || g.before[x][y] || g.before[y][x])
                    continue;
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
    for (int x = 1; x <= n; ++x)
        graph[1].tilt[x] = -g.tilt[x];
}

/** 读入任务并建立交换费用坐标的反向等价实例。 */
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
        itemSalt[x] = bits();
        tailSalt[x] = bits();
    }
    for (int x = 1; x <= n; ++x)
        for (int y = 1; y <= n; ++y)
            g.e[x][y].gain = r.e[y][x].gain = int(number(1000));
    for (int x = 1; x <= n; ++x)
        for (int y = 1; y <= n; ++y)
            g.e[x][y].risk = r.e[y][x].risk = int(number(1000));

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
    reduce(g, r);
    reduce(r, g);
    for (int x = 1; x <= n; ++x) {
        g.hi[x] = n + 1 - r.lo[x];
        r.hi[x] = n + 1 - g.lo[x];
        relations += int(g.before[x].count());
        mobility += g.hi[x] - g.lo[x];
    }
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

/** 将排列转换到指定方向并保留两端虚拟任务。 */
Order orient(Order a, int dir) {
    if (dir) reverse(a.begin() + 1, a.begin() + n + 1);
    return a;
}

/** 核验完整排列，用真实费用和对数目标更新两个最优解。 */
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
        Edge e = g.e[s.a[t - 1]][x];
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

/** 初始化每个截止期前缀尚可容纳的额外任务数。 */
void initialSlack(Order &slack, const int *hi) {
    int count[N]{};
    for (int x = 1; x <= n; ++x) ++count[hi[x]];
    int sum = 0;
    for (int t = 1; t <= n; ++t) {
        sum += count[t];
        slack[t] = short(t - sum);
    }
}

/*
 窗口端点沿偏序严格递增，任意窗口匹配中的逆序先后对
 均可交换。删除首位置时，只会收紧包含该位置的容量约束。
 因此当前任务的截止期不能超过第一个饱和切口。
*/

/** 按自身密度或剩余祖先集合密度构造拓扑可行的初始排列。 */
void seed(int dir, bool inherited) {
    Graph &g = graph[dir];
    Order a{}, slack{};
    int degree[N]{};
    Vec mass[N]{}, priority[N]{};
    initialSlack(slack, g.hi);
    for (int x = 1; x <= n; ++x) {
        degree[x] = int(g.in[x].size());
        mass[x] = g.v[x];
        if (inherited)
            for (int y = 1; y <= n; ++y)
                if (g.before[x][y]) mass[x] = mass[x] + g.v[y];
    }
    for (int t = 1; t <= n; ++t) {
        int bound = t;
        while (bound < n && slack[bound]) ++bound;
        int chosen = 0;
        for (int k = n; k >= 1; --k) {
            int x = g.topo[k];
            if (degree[x] < 0) continue;
            priority[x] = mass[x];
            if (inherited)
                for (int y : g.out[x])
                    if (degree[y] >= 0 && det(priority[y], priority[x]) < 0)
                        priority[x] = priority[y];
            if (degree[x] || g.lo[x] > t || g.hi[x] > bound) continue;
            if (!chosen || det(priority[x], priority[chosen]) < 0 ||
                (det(priority[x], priority[chosen]) == 0 &&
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
                    mass[x] = mass[x] - g.v[chosen];
    }
    evaluate(a, dir);
}

struct Fee {
    float joint, projected;
};

struct State {
    Fee loss[N];
    Order degree, slack;
    Mask ready;
    double score, projected;
    U hash;
    int last, zero, one;
};

struct Candidate {
    double key, score, projected;
    int parent, x;

    /** 以综合预测收益降序排列扩展。 */
    bool operator<(const Candidate &b) const {
        return key > b.key;
    }
};

struct Trace {
    short parent, x;
};

struct GlobalSearch {
    Graph *g;
    Order a;
    int pos[N], lo[N], hi[N];
    int latestPred[N], firstSucc[N];
    Mask released[N], due[N], descendants[N], stock[N];

    double link[N][N], raw[N][N], pay[N][N], flat[N], tilt[N];
    Fee remove[N][N];
    double beta, mix, look, jitter, room;
    bool pure;

    State layer[2][WIDTH + 1];
    Trace trace[N][WIDTH + 1];
    Candidate pool[6 * WIDTH + 16];
    U keys[TABLE];
    int stamp[TABLE], location[TABLE], epoch = 0;
    int size, width;
    double threshold;

    /** 构造全局搜索域，允许两个参考排列之间的宽范围重组。 */
    int domain(const Order &other, bool focused, bool early) {
        int donorPos[N]{};
        for (int t = 1; t <= n; ++t) {
            pos[a[t]] = t;
            donorPos[other[t]] = t;
            released[t].fill(0);
            due[t].fill(0);
        }
        int radius = focused ? 3 + int(39 * unit() * unit()) : n;
        bool cross = focused && unit() < 0.58;
        double pin = focused && !early && unit() < 0.30 ?
                     0.04 + 0.31 * unit() : 0;
        for (int x = 1; x <= n; ++x) {
            int p = pos[x], q = cross ? donorPos[x] : p;
            int span = pin && unit() < pin ? 0 : radius;
            lo[x] = max(g->lo[x], min(p, q) - span);
            hi[x] = min(g->hi[x], max(p, q) + span);
            latestPred[x] = firstSucc[x] = 0;
            for (int y : g->in[x])
                if (!latestPred[x] || pos[y] > pos[latestPred[x]])
                    latestPred[x] = y;
            for (int y : g->out[x])
                if (!firstSucc[x] || pos[y] < pos[firstSucc[x]])
                    firstSucc[x] = y;
        }
        int area = 0;
        for (int t = 1; t <= n; ++t) {
            int x = a[t];
            for (int y : g->in[x])
                lo[x] = max(lo[x], lo[y] + 1);
            area += t + 1 - max(lo[x], pos[latestPred[x]] + 1);
        }
        for (int t = n; t >= 1; --t) {
            int x = a[t];
            for (int y : g->out[x])
                hi[x] = min(hi[x], hi[y] - 1);
            include(released[lo[x]], x);
            include(due[hi[x]], x);
        }
        for (int t = 2; t <= n; ++t)
            for (int k = 0; k < K; ++k) {
                released[t][k] |= released[t - 1][k];
                due[t][k] |= due[t - 1][k];
            }
        return area;
    }

    /** 将连接的一部分价值分配给必要比较，指定补偿发生的端点。 */
    void predict(int x, int y, double amount, bool atFirst) {
        if (amount <= 0 || x == y) return;
        raw[x][y] -= amount;
        raw[y][x] += amount;
        if (atFirst) {
            pay[x][y] += mix * amount;
        } else {
            flat[y] += mix * amount;
            pay[y][x] -= mix * amount;
        }
        double reserve = (1 - mix) * amount;
        pay[x][y] += reserve;
        pay[y][x] += reserve;
    }

    /** 把高收益连接分解为直接次序和两侧解锁条件。 */
    void signal(int x, int y, double amount, double share) {
        if (amount <= 0) return;
        int p = latestPred[y], q = firstSucc[x];
        bool left = p && p != x && !g->before[x][p] &&
                    !g->before[p][x];
        bool right = q && q != y && !g->before[q][y] &&
                     !g->before[y][q];
        double part = share * amount;
        if (left) predict(p, x, part, false);
        if (right) predict(y, q, part, true);
        predict(x, y, amount - part * (int(left) + int(right)), true);
    }

    /** 计算边际连接收益，向消元矩阵注入参考连接和潜在优质连接。 */
    void prepareLinks(const Order &other, int dir, double scale,
                      bool early, bool focused) {
        Graph &r = graph[dir ^ 1];
        int next[N]{};
        for (int t = 1; t <= n + 1; ++t)
            next[other[t - 1]] = other[t];
        double alpha = 0.000002 * scale;
        double norm = early ? 1.0 : 0.61 + 0.58 * unit();
        double bonus = early ? 0 : 18000 * unit() * unit();
        double retain = early ? 0.055 :
                        (focused ? 0.63 + 0.37 * unit()
                                 : 0.13 + 0.83 * unit());
        double share = early ? 0.18 : 0.33 * unit();
        double alternatives = early ? 0.24 : 0.42 * unit() * unit();

        for (int x = 0; x <= n; ++x)
            for (int y = 0; y <= n; ++y) {
                Edge e = g->e[x][y];
                link[x][y] = e.gain - alpha * e.risk
                    - 0.5 * norm * (g->port[x] + r.port[y])
                    + (x && y && next[x] == y ? bonus : 0);
            }

        double mean = 0;
        for (int i = 1; i < n; ++i)
            mean += link[a[i]][a[i + 1]];
        mean /= max(1, n - 1);
        double opening = 5000 + 28000 * unit() - min(0.0, 0.72 * mean);
        for (int i = 1; i < n; ++i) {
            int x = a[i], y = a[i + 1];
            double b = retain * clamp(link[x][y] + opening, 0.0, 82000.0);
            signal(x, y, b, share);
        }

        if (alternatives < 0.025 || mix < 0.15) return;
        double radius = 9 + 0.14 * n;
        for (int x = 1; x <= n; ++x) {
            int chosen = 0;
            double highest = 0;
            for (int y = 1; y <= n; ++y) {
                if (!g->possible[x][y] || pos[y] == pos[x] + 1) continue;
                double distance = abs(pos[x] - pos[y]) / radius;
                double gain = link[x][y] + 4500
                            - 5300 * distance - 2900 * distance * distance;
                if (gain > highest) {
                    highest = gain;
                    chosen = y;
                }
            }
            if (chosen)
                signal(x, chosen, alternatives * min(highest, 44000.0), 0.29);
        }
    }

    /** 查找指定后继集合中仍有保证金的最早任务。 */
    inline int source(int x, int y) const {
        for (int k = pos[y] >> 6; k < K; ++k) {
            U m = stock[x][k] & descendants[y][k];
            if (m) return a[64 * k + countr_zero(m)];
        }
        return 0;
    }

    /*
     当 x 先于 y 时，所有 z>=y 仍在剩余集合内。
     从 raw[x][z] 扣出的保证金可以记在比较 (x,y) 上。
     两个方向共同扣除相同的金额不改变完整排列间的费用差。
     每次循环至少清空一笔存量，成功消元次数至多 n²。
    */

    /** 按逆拓扑顺序同时消去两个方向必然支付的费用。 */
    void eliminate() {
        for (int i = n; i >= 1; --i) {
            int x = a[i];
            for (int j = n; j > i; --j) {
                int y = a[j];
                if (g->before[y][x]) continue;
                double total = 0;
                for (;;) {
                    int u = source(x, y);
                    if (!u) break;
                    int v = source(y, x);
                    if (!v) break;
                    double amount = min(raw[x][u], raw[y][v]);
                    total += amount;
                    raw[x][u] -= amount;
                    raw[y][v] -= amount;
                    if (raw[x][u] <= 1e-9) exclude(stock[x], pos[u]);
                    if (raw[y][v] <= 1e-9) exclude(stock[y], pos[v]);
                }
                pay[x][y] -= mix * total;
                pay[y][x] -= mix * total;
            }
        }
    }

    /** 建立联合损失矩阵和独立的完整参考序费用预测矩阵。 */
    void prepareFees(State &root, const Order &other, int dir,
                     double scale, bool early, bool focused) {
        double tiltFactor = early ? 1.0 :
                            (unit() < 0.18 ? 0 : 0.45 + 0.85 * unit());
        for (int x = 1; x <= n; ++x) {
            tilt[x] = beta * tiltFactor * g->tilt[x];
            flat[x] = mix * min(0.0, tilt[x]) * (n - g->hi[x]);
            descendants[x].fill(0);
            stock[x].fill(0);
            include(descendants[x], pos[x]);
        }

        for (int x = 1; x <= n; ++x)
            for (int y = 1; y <= n; ++y) {
                pay[x][y] = 0;
                raw[x][y] = beta * det(g->v[x], g->v[y])
                          + tilt[x] - tilt[y];
                if (g->before[y][x]) include(descendants[x], pos[y]);
            }

        if (!pure) prepareLinks(other, dir, scale, early, focused);

        for (int x = 1; x <= n; ++x)
            for (int y = 1; y <= n; ++y) {
                if (x == y) continue;
                double loss = 0;
                if (!g->before[x][y] && !g->before[y][x])
                    loss = max(0.0, raw[x][y]);
                raw[x][y] = loss;
                if (loss > 1e-9) include(stock[x], pos[y]);
                pay[x][y] += mix * (loss + max(0.0, tilt[y])
                                         - min(0.0, tilt[x]));
            }

        if (mix > 0 && relations) eliminate();

        for (int x = 1; x <= n; ++x) {
            double joint = flat[x], projected = 0;
            for (int y = 1; y <= n; ++y) {
                double c = pos[y] < pos[x] ?
                    beta * det(g->v[x], g->v[y]) : 0;
                double f = pay[x][y] + (1 - mix) * c;
                remove[y][x] = {float(f), float(c)};
                joint += f;
                projected += c;
            }
            root.loss[x] = {float(joint), float(projected)};
        }
    }

    /** 找到当前饱和切口和下一步可能出现的饱和切口。 */
    inline int cuts(State &s, int t) const {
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

    /** 在下一层的真实可用任务中计算最优接续，包含新解锁任务。 */
    double continuation(const State &s, int x, int t) const {
        int limit = s.one < hi[x] ? s.one : s.zero;
        double high = -1e100;
        auto inspect = [&](int y) {
            double value = double(remove[x][y].joint) - s.loss[y].joint;
            if (!pure) {
                value += link[x][y];
                if (t + 1 == n) value += link[y][0];
            }
            high = max(high, value);
        };
        for (int k = 0; k < K; ++k) {
            U mask = s.ready[k] & released[t + 1][k] & due[limit][k];
            while (mask) {
                int y = 64 * k + countr_zero(mask);
                mask &= mask - 1;
                if (y != x) inspect(y);
            }
        }
        for (int y : g->out[x])
            if (s.degree[y] == 1 && lo[y] <= t + 1 && hi[y] <= limit)
                inspect(y);
        return high < -1e90 ? -1e70 : high;
    }

    /** 将父标签的剩余费用、偏序和窗口容量同步更新至子标签。 */
    void extend(State &d, const State &s, const Candidate &e, int t) {
        int x = e.x;
        d.last = x;
        d.hash = s.hash ^ itemSalt[x];
        d.score = e.score;
        d.projected = e.projected;
        d.ready = s.ready;
        exclude(d.ready, x);

        memcpy(d.degree.data(), s.degree.data(), (n + 1) * sizeof(short));
        d.degree[x] = -1;
        for (int y : g->out[x])
            if (!--d.degree[y]) include(d.ready, y);

        int end = hi[x];
        for (int j = t + 1; j < end; ++j)
            d.slack[j] = short(s.slack[j] - 1);
        memcpy(d.slack.data() + end, s.slack.data() + end,
               (n + 1 - end) * sizeof(short));

        const Fee *row = remove[x];
        for (int y = 1; y <= n; ++y) {
            d.loss[y].joint = s.loss[y].joint - row[y].joint;
            d.loss[y].projected = s.loss[y].projected - row[y].projected;
        }
    }

    /** 计算扩展后的状态标识，纯费用搜索合并不同末任务。 */
    inline U identity(const State *cur, const Candidate &e) const {
        return cur[e.parent].hash ^ (pure ? itemSalt[e.x] : tailSalt[e.x]);
    }

    /** 在线合并等价前缀，避免重复标签占用搜索宽度。 */
    inline void insert(const State *cur, const Candidate &e) {
        U key = identity(cur, e);
        unsigned index = unsigned(key >> 32) & (TABLE - 1);
        while (stamp[index] == epoch && keys[index] != key)
            index = (index + 1) & (TABLE - 1);
        if (stamp[index] == epoch) {
            Candidate &old = pool[location[index]];
            if (e.key > old.key) old = e;
        } else {
            stamp[index] = epoch;
            keys[index] = key;
            location[index] = size;
            pool[size++] = e;
        }
    }

    /** 截取高收益候选并重建本层的状态散列表。 */
    void compact(const State *cur) {
        int keep = 3 * width;
        nth_element(pool, pool + keep, pool + size);
        threshold = pool[keep].key;
        size = 0;
        ++epoch;
        for (int i = 0; i < keep; ++i) {
            Candidate e = pool[i];
            insert(cur, e);
        }
    }

    /** 通过父指针恢复搜索路径，剩余位置使用参考排列。 */
    Solution recover(int depth, int index, int dir) const {
        Order out = a;
        for (int t = depth; t >= 1; --t) {
            Trace e = trace[t][index];
            out[t] = e.x;
            index = e.parent;
        }
        return evaluate(out, dir);
    }

    /** 在全部偏序理想上执行联合费用消元引导的多标签构造。 */
    Solution run(const Solution &ref, const Solution &donor, int dir,
                 bool onlyCost, double price, int generation,
                 bool focused, double blend, double breadth) {
        g = &graph[dir];
        pure = onlyCost;
        mix = blend;
        a = orient(ref.a, dir);
        Order other = orient(donor.a, dir);
        bool early = generation < 2;
        int area = domain(other, focused, early);
        bool narrow = area <= 32 * n;
        double work = narrow ? 59500.0 : 25000.0;
        if (pure) work *= 1.23;
        width = clamp(int(work * breadth / max(n, 24)), 18, WIDTH);
        look = narrow || (!pure && unit() < 0.18) ?
               (early ? 0.68 : 0.26 + 0.70 * unit()) : 0;
        if (!early && unit() < 0.18) look = 0;

        double scale = max(1.0, 0.72 * max(best.quality, ref.quality)
                         + 0.28 * (baseQuality + 81000.0 * (n - 1)));
        beta = price * scale / double(budget);
        double typical = max(1.0, 2.0 * (ref.cost - fixedCost)
                                    / max(1, n * (n - 1)));
        if (pure) beta = 1000.0 / typical;
        room = beta * double(budget - ref.cost);
        jitter = pure ? (early ? 0.01 : 40 + 4700 * unit() * unit())
                      : (early ? 0 : 13500 * unit() * unit());

        State *cur = layer[0], *next = layer[1];
        State &root = cur[0];
        root.hash = 0;
        root.score = root.projected = 0;
        root.last = 0;
        root.ready.fill(0);
        root.degree[0] = -1;
        for (int x = 1; x <= n; ++x) {
            root.degree[x] = short(g->in[x].size());
            if (!root.degree[x]) include(root.ready, x);
        }
        initialSlack(root.slack, hi);
        prepareFees(root, other, dir, scale, early, focused);

        U referenceHash = 0;
        int count = 1;
        for (int t = 1; t <= n; ++t) {
            if (expired()) {
                if (t > 1) recover(t - 1, 0, dir);
                return ref;
            }
            size = 0;
            ++epoch;
            threshold = -1e100;
            referenceHash ^= itemSalt[a[t]];
            Candidate anchor{-1e100, 0, 0, -1, 0};
            double anchorValue = -1e100;
            double allowance = max(0.0, room) * (0.065 + 0.935 * t / n);

            for (int h = 0; h < count; ++h) {
                State &s = cur[h];
                int bound = cuts(s, t);
                for (int k = 0; k < K; ++k) {
                    U mask = s.ready[k] & released[t][k] & due[bound][k];
                    while (mask) {
                        int x = 64 * k + countr_zero(mask);
                        mask &= mask - 1;
                        double c = s.projected + s.loss[x].projected;
                        double score = s.score - s.loss[x].joint;
                        if (!pure) {
                            score += link[s.last][x];
                            if (t == n) score += link[x][0];
                        }
                        double key = score;
                        if (!pure) key -= 2.65 * max(0.0, c - allowance);

                        // 每层保留一个可精确回接参考后缀的前缀。
                        if ((s.hash ^ itemSalt[x]) == referenceHash) {
                            double v = key;
                            if (!pure && t < n) v += link[x][a[t + 1]];
                            if (!pure && room >= 0 && c > room + 4)
                                v -= 1e12;
                            if (v > anchorValue) {
                                anchorValue = v;
                                anchor = {key, score, c, h, x};
                            }
                        }

                        if (jitter) key += jitter * unit();
                        if (key <= threshold) continue;
                        insert(cur, {key, score, c, h, x});
                        if (size >= 6 * width) compact(cur);
                    }
                }
            }
            if (anchor.parent < 0) return ref;

            int shortlist = look && t < n ? 3 * width : width;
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

            U anchorKey = identity(cur, anchor);
            accept(anchor);
            for (int i = 0; i < size; ++i)
                if (identity(cur, pool[i]) != anchorKey)
                    accept(pool[i]);
            swap(cur, next);
            count = made;
        }

        double high = -1e100;
        Solution result = ref;
        for (int i = 0; i < count; ++i) {
            Solution s = recover(n, i, dir);
            if (s.cost == INF) continue;
            double v = pure ? -double(s.cost) :
                s.value - (3.0 * price + 1.0) *
                          max(0.0, double(s.cost - budget) / budget);
            if (v > high) {
                high = v;
                result = s;
            }
        }
        return result;
    }
};

GlobalSearch search;

struct Move {
    double gain = 0;
    I cost = 0;
    int i = 0, j = 0, k = 0, l = 0;
};

struct Improvement {
    Graph *g;
    Order a;
    int pos[N], left[N][ARM + 1], right[N][ARM + 1];
    int lc[N], rc[N], reach[N];
    Vec prefix[N];
    double old[N], alpha, beta;
    I room;
    bool pure, limited;
    Move moves[2 * N];

    /** 计算当前对数目标下邻接边的边际价值。 */
    inline double weight(int x, int y) const {
        if (pure) return 0;
        Edge e = g->e[x][y];
        return e.gain - alpha * e.risk;
    }

    /** 计算一个切口改接到另一切口的收益变化。 */
    inline double connect(int i, int j) const {
        return weight(a[i - 1], a[j]) - old[i];
    }

    /** 用向量行列式精确计算 A,H,B 重排为 B,H,A 的费用差。 */
    inline I change(int i, int j, int k, int l) const {
        return det(prefix[l] - prefix[j], prefix[k] - prefix[i]);
    }

    /** 分别保存各中心的近距离和远距离最佳移动。 */
    inline void offer(int center, int i, int j, int k, int l,
                      double edges, I dc) {
        double gain = edges - beta * dc;
        Move &m = moves[2 * center + (l - i > 12)];
        if (gain > m.gain + 1e-7 && (!limited || dc <= room))
            m = {gain, dc, i, j, k, l};
    }

    /** 通过外部前驱、后继及窗口求各短片段的可移动边界。 */
    void bounds(int cap) {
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

    /** 提前执行目标任务及必要祖先，按截止期扩张同行集合。 */
    void pull(int end) {
        int root = a[end - 1];
        bitset<N> need = g->before[root];
        Vec selected = g->v[root];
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
                selected = selected + g->v[x];
                ++count;
                slack = min(slack, i - g->lo[x]);
            } else {
                --slack;
                dc += det(selected, g->v[x]);
                if (headB) internal += weight(x, headB);
                else tailB = x;
                headB = x;
                double edges = internal + weight(a[i - 1], headA)
                             + weight(root, headB) + weight(tailB, a[end])
                             - old[i] - old[end];
                offer(end, i, 0, 0, end, edges, dc);
            }
        }
    }

    /** 恢复同行集合并稳定分离，保持两部分原有内部顺序。 */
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

    /** 枚举两端短片段与任意长度中段的交换，包含双向插入。 */
    void enumerate(int j, int cap) {
        int last = max(right[j][1], reach[j]);
        int gapLeft = n, gapRight = n;
        for (int k = j + 1; k <= last; ++k) {
            int x = a[k - 1];
            gapLeft = min(gapLeft, k - 1 - g->lo[x]);
            gapRight = min(gapRight, g->hi[x] - k + 1);
            bool canA = k <= right[j][1];
            if (!canA && (!gapRight || k > reach[j])) break;
            bool canB = lc[k] && left[k][1] <= j;
            if (!canA && !canB) continue;

            if (cap == 1) {
                if (canA && gapLeft)
                    offer(j, j - 1, j, k, k,
                          connect(j - 1, j) + connect(j, k)
                          + connect(k, j - 1),
                          change(j - 1, j, k, k));
                if (canB && gapRight)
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

            if (canB && gapRight) {
                double first = connect(j, k);
                int high = min(lc[k], gapRight);
                for (int b = 1; b <= high && left[k][b] <= j; ++b) {
                    int l = k + b;
                    offer(j, j, j, k, l,
                          first + connect(k, l) + connect(l, j),
                          change(j, j, k, l));
                }
            }
            for (int d = 1; d <= rc[j]; ++d) {
                int bound = right[j][d] - k;
                if (bound < 0) break;
                int i = j - d;
                if (d <= gapLeft)
                    offer(j, i, j, k, k,
                          connect(i, j) + connect(j, k) + connect(k, i),
                          change(i, j, k, k));
                if (!bound || !lc[k] || left[k][1] > i) continue;
                int low = max(1, d - gapLeft);
                int high = min({bound, lc[k], d + gapRight});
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

    /** 联合执行互不共享切口的高收益移动，精确核算总预算。 */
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

    /** 执行批量改进，扰动阶段临时降低部分原有连接的价值。 */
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

/** 从单任务移动逐步扩大范围，超预算时连续提高费用权重。 */
void polish(Solution &s, bool costOnly, bool deep, double initialPrice) {
    int dir = int(bits() & 1);
    int quiet = 0, widePasses = 0;
    int typical = mobility > 85000 ? 2 : (mobility > 20000 ? 3 : 5);
    int wide = min(ARM, 5 + 120000 / (mobility + 6000));
    double price = max(1.65, initialPrice);
    int rounds = n >= 300 ? 24 : 35;

    for (int iter = 0; iter < rounds && !expired(); ++iter) {
        bool over = s.cost > budget;
        bool pure = costOnly || (over && price > 150);
        int cap = quiet == 0 ? 1 : (quiet <= 2 ? typical : wide);
        if (quiet >= 3) {
            if (!deep || widePasses >= 2) break;
            ++widePasses;
        }
        I oldCost = s.cost;
        bool changed = improve.run(s, dir, cap, pure, over ? price : 1.0);
        dir ^= 1;
        if (over && !pure) {
            if (s.cost > budget)
                price *= changed && s.cost < oldCost ? 1.62 : 3.0;
            quiet = 0;
            continue;
        }
        quiet = changed ? 0 : quiet + 1;
        if (quiet >= (deep ? 5 : 3)) break;
    }
}

/** 对少量旧边施加一次性惩罚，使多个独立位置同时改变。 */
void perturb(Solution &s, bool pure, double price, int stagnant) {
    double meanPair = max(1.0, 2.0 * (s.cost - fixedCost)
                                / max(1, n * (n - 1)));
    double density = 0.008 + 0.086 * unit() * unit() + 3.0 / n;
    if (stagnant > 11) density *= 1.5;
    density = min(0.61, density);
    double amount = pure ? meanPair * (3 + 59 * unit())
                         : 56000 + 125000 * unit();
    int rounds = 1 + int(bits() % 3);
    for (int i = 0; i < rounds && !expired(); ++i) {
        if (!improve.run(s, int(bits() & 1), i ? 2 : 1,
                         pure, price, density, amount))
            density = min(0.75, density * 2);
    }
}

struct Archive {
    Solution history[12];
    int size = 0, cursor = 0;

    /** 保存近期终点，并用相邻差异限制重复排列。 */
    void add(const Solution &s, bool pure) {
        int next[N]{};
        for (int i = 1; i <= n + 1; ++i) next[s.a[i - 1]] = s.a[i];
        for (int j = 0; j < size; ++j) {
            int different = 0;
            for (int i = 1; i <= n + 1; ++i) {
                different += next[history[j].a[i - 1]] != history[j].a[i];
                if (different > max(2, n / 36)) break;
            }
            if (different <= max(2, n / 36)) {
                if (pure ? s.cost < history[j].cost : s.value > history[j].value)
                    history[j] = s;
                return;
            }
        }
        if (size < 12) history[size++] = s;
        else {
            history[cursor] = s;
            cursor = (cursor + 1) % 12;
        }
    }

    /** 选取一个独立搜索终点作为重组供体。 */
    Solution sample(const Solution &fallback) const {
        return size ? history[bits() % size] : fallback;
    }
};

/** 交替执行费用骨架构造、联合消元搜索、全局重组和局部修复。 */
void optimize() {
    seed(0, false);
    seed(1, false);
    if (n <= 1 || !mobility || expired()) return;
    seed(0, true);
    seed(1, true);

    Solution low = cheapest;
    polish(low, true, true, 1.0);
    if (expired()) return;
    balanceWindows();

    bool coupled = relations >= n && mobility > 5 * n;
    if (coupled || cheapest.cost > budget) {
        for (int dir = 0; dir < 2 && !expired(); ++dir) {
            Solution ref = cheapest;
            Solution s = search.run(ref, ref, dir, true, 1.0, dir,
                                    false, dir ? 0.92 : 1.0, 1.18);
            polish(s, true, dir == 1, 1.0);
        }
    }

    Archive archive;
    double price = 1.0;
    int stagnant = 0, sweeps = 0;
    int costSweeps = 0;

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
                       (gen % 7 == 3 || (coupled && gen % 6 == 5));

        if (broad || focused) {
            Solution ref = champion;
            if (gen < 2 || (!focused && unit() < 0.26)) ref = cheapest;
            else if (archive.size && unit() < 0.30) ref = other;
            Solution donor = unit() < 0.62 ? champion : other;
            int dir = gen < 2 ? gen : int(bits() & 1);

            double blend;
            if (gen < 2) blend = dir ? 0.68 : 0.97;
            else if (focused) blend = 0.04 + 0.53 * unit();
            else if (hard) blend = 0.52 + 0.48 * unit();
            else {
                int mode = sweeps % 6;
                blend = mode == 0 ? 0.0 :
                        (mode == 1 ? 1.0 : 0.16 + 0.82 * unit());
            }

            double breadth = gen < 2 ? 1.0 : 0.53 + 1.27 * unit();
            if (focused) breadth *= 0.85;
            if (stagnant > 12) breadth *= 1.19;
            if (hard && stagnant > 8)
                breadth *= 1.0 + min(1.6, stagnant / 24.0);
            double searchPrice = gen < 2 ? 1.0 :
                max(0.48, price * (0.66 + 0.77 * unit()));

            s = search.run(ref, donor, dir, hard, searchPrice,
                           gen, focused, blend, breadth);
            ++sweeps;
            if (!hard) {
                if (s.cost > budget) price = min(105.0, price * 1.46);
                else if (budget - s.cost > max<I>(1, budget / 320))
                    price = max(1.0, price * 0.81);
                else price = max(1.0, price * 0.986);
            }
        } else {
            s = unit() < 0.71 ? champion : other;
            if (!hard && price > 1.08 && unit() < 0.24)
                improve.run(s, int(bits() & 1), 2, false,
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

        // 偏序较强时，独立扩大纯费用搜索宽度，更新全局参考序。
        if (coupled && !hard && gen > 3 && gen % 17 == 11 && !expired()) {
            Solution ref = cheapest;
            int dir = costSweeps++ & 1;
            double breadth = 0.90 + 1.25 * unit();
            double blend = costSweeps % 3 == 1 ? 1.0 : 0.48 + 0.52 * unit();
            Solution candidate = search.run(ref, champion, dir, true, 1.0,
                                             gen, false, blend, breadth);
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

} // namespace prism

/** 单实例标准输入输出入口。 */
int main() {
    return prism::solve();
}