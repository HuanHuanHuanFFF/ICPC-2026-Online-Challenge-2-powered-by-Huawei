#include <algorithm>
#include <array>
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

namespace current {
using namespace std;
using I = long long;
using U = uint64_t;
using Clock = chrono::steady_clock;

const auto startup = Clock::now();
constexpr int N = 505;
constexpr int WIDTH = 720;
constexpr int ARM = 18;
constexpr I INF = 1LL << 60;
using Order = array<short, N>;

/*
 全局费用预测建立在偏序的最大密度初始集上。

 对每个任务 x，在其自身和全部后继构成的偏序中，寻找输出量与
 输入单价之比最小的非空初始集。通过参数化最大权闭包求出这个
 比值，作为 x 连同其潜在解锁收益的内在优先级。

 给定任意已执行理想集，剩余任务 y 的实际优先级取所有未完成祖先
 和自身的最大内在优先级。按实际优先级排序，相等时按参考拓扑序
 排列，得到一个完整的费用预测序。独立链情形对应密度分块合并。

 抽取一个可用任务 x 时，只有最大优先级来自 x 的任务需要重新排序。
 这些任务的新优先级恰为原来的第二大优先级。利用两次桶扫描，
 可以同时算出所有候选的完整预测费用变化，包括重新解锁的后继。

 搜索还维护满足窗口的参考序费用势及邻接保留势。多种势函数在
 搜索终点都给出真实目标的变化，最终按原始目标独立保留合法解。
*/

int n, baseQuality, mobility, relationCount;
I budget, fixedCost;
U randomState = 0x87159bd20a47ce63ULL;
U salt[N], endSalt[N];

/** 从程序启动时刻统一计算剩余搜索时间。 */
inline bool expired() {
    constexpr int limit = SEARCH_MS > 12 ? SEARCH_MS - 9 : SEARCH_MS;
    return Clock::now() - startup >= chrono::milliseconds(limit);
}

/** 生成搜索使用的伪随机位。 */
inline U bits() {
    randomState ^= randomState << 7;
    randomState ^= randomState >> 9;
    return randomState *= 0x9e3779b97f4a7c15ULL;
}

/** 生成半开单位区间上的随机实数。 */
inline double unit() {
    return (bits() >> 11) * 0x1.0p-53;
}

/** 从标准输入缓冲区取得下一个字符。 */
inline int readByte() {
    static unsigned char buffer[65536];
    static int position = 0, length = 0;
    if (position == length) {
        length = int(fread(buffer, 1, sizeof(buffer), stdin));
        position = 0;
        if (!length) return -1;
    }
    return buffer[position++];
}

/** 以整数倍率读取十进制数，保留全部输入精度。 */
I number(int scale = 1) {
    int c = readByte();
    while (c >= 0 && c <= 32) c = readByte();
    I value = 0;
    while (c >= '0' && c <= '9') {
        value = value * 10 + c - '0';
        c = readByte();
    }
    if (c == '.') {
        c = readByte();
        while (c >= '0' && c <= '9') {
            value = value * 10 + c - '0';
            scale /= 10;
            c = readByte();
        }
    }
    return value * scale;
}

struct Vec {
    I o, p;

    /** 计算两个集合的向量和。 */
    inline Vec operator+(Vec b) const {
        return {o + b.o, p + b.p};
    }

    /** 计算两个集合的向量差。 */
    inline Vec operator-(Vec b) const {
        return {o - b.o, p - b.p};
    }
};

/** 求两个任务集合交换先后顺序的有向费用差。 */
inline I det(Vec a, Vec b) {
    return a.o * b.p - a.p * b.o;
}

struct Edge {
    int gain, risk;
};

struct Graph {
    Vec v[N], density[N];
    Edge edge[N][N];
    int lo[N], hi[N], topo[N];
    vector<int> in[N], out[N];
    bitset<N> anc[N];
    double port[N];
};

Graph graph[2];

/** 按拓扑顺序计算传递闭包和祖先最早完工时间。 */
void propagate(Graph &g) {
    int degree[N]{};
    int head = 1, tail = 0;
    for (int x = 1; x <= n; ++x) {
        degree[x] = int(g.in[x].size());
        if (!degree[x]) g.topo[++tail] = x;
    }
    while (head <= tail) {
        int x = g.topo[head++];
        for (int y : g.in[x]) {
            g.anc[x] |= g.anc[y];
            g.anc[x].set(y);
        }
        int release[N]{};
        for (int y = 1; y <= n; ++y)
            if (g.anc[x][y]) ++release[g.lo[y]];
        int t = 1;
        for (int j = 1; j <= n; ++j)
            if (release[j]) t = max(t, j) + release[j];
        g.lo[x] = max(g.lo[x], t);
        for (int y : g.out[x])
            if (!--degree[y]) g.topo[++tail] = y;
    }
}

/** 删除可由其他路径推出的偏序边，减少每层更新开销。 */
void reduceGraph(Graph &g, const Graph &r) {
    for (int x = 1; x <= n; ++x) g.in[x].clear();
    for (int x = 1; x <= n; ++x) {
        auto &a = g.out[x];
        int count = 0;
        for (int y : a) {
            if ((g.anc[y] & r.anc[x]).any()) continue;
            a[count++] = y;
            g.in[y].push_back(x);
        }
        a.resize(count);
    }
}

/** 估计各端点在窗口和偏序允许范围内的优质连接价值。 */
void preparePorts(int dir) {
    Graph &g = graph[dir], &r = graph[dir ^ 1];
    double alpha = 0.000002 * (baseQuality + 80000.0 * (n - 1));
    vector<double> values;
    for (int x = 1; x <= n; ++x) {
        values.clear();
        for (int y = 1; y <= n; ++y) {
            if (x == y || g.anc[x][y]) continue;
            if (g.lo[x] + 1 > g.hi[y] || g.lo[y] > g.hi[x] + 1)
                continue;
            if ((g.anc[y] & r.anc[x]).any()) continue;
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

/** 读取单例并构造交换费用坐标的反向等价实例。 */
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
        g.density[x] = g.v[x];
        r.density[x] = r.v[x];
        salt[x] = bits();
        endSalt[x] = bits();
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
        relationCount += int(g.anc[x].count());
    }
    reduceGraph(g, r);
    reduceGraph(r, g);
    preparePorts(0);
    preparePorts(1);
}

struct ClosureFlow {
    static constexpr int E = 12000;
    int head[N], next[E], to[E], level[N], work[N], queue[N];
    I capacity[E];
    int edges, sink;

    /** 建立一条带反向残量边的有向边。 */
    inline void add(int x, int y, I c) {
        to[edges] = y;
        capacity[edges] = c;
        next[edges] = head[x];
        head[x] = edges++;
        to[edges] = x;
        capacity[edges] = 0;
        next[edges] = head[y];
        head[y] = edges++;
    }

    /** 在残量网络上计算分层，同时得到最终最小割的源侧。 */
    bool layers() {
        fill(level, level + n + 2, -1);
        int l = 0, r = 0;
        queue[r++] = 0;
        level[0] = 0;
        while (l < r) {
            int x = queue[l++];
            for (int i = head[x]; i >= 0; i = next[i]) {
                int y = to[i];
                if (capacity[i] && level[y] < 0) {
                    level[y] = level[x] + 1;
                    queue[r++] = y;
                }
            }
        }
        return level[sink] >= 0;
    }

    /** 沿分层网络发送阻塞流。 */
    I send(int x, I amount) {
        if (x == sink) return amount;
        I sent = 0;
        for (int &i = work[x]; i >= 0; i = next[i]) {
            int y = to[i];
            if (!capacity[i] || level[y] != level[x] + 1) continue;
            I f = send(y, min(amount - sent, capacity[i]));
            capacity[i] -= f;
            capacity[i ^ 1] += f;
            sent += f;
            if (sent == amount) break;
        }
        if (!sent) level[x] = -1;
        return sent;
    }

    /** 对后继偏序求最小密度初始集，链形区域直接扫描前缀。 */
    Vec density(Graph &g, const Graph &r, int root) {
        const bitset<N> &desc = r.anc[root];
        Vec answer = g.v[root];
        if (desc.none() || !answer.o) return answer;

        int member[N], count = 0;
        bool chain = true;
        Vec prefix{0, 0};
        for (int i = 1; i <= n; ++i) {
            int x = g.topo[i];
            if (x != root && !desc[x]) continue;
            if (count && !g.anc[x][member[count - 1]]) chain = false;
            member[count++] = x;
            prefix = prefix + g.v[x];
            if (det(prefix, answer) < 0) answer = prefix;
        }
        if (chain) return answer;

        // 比值为 a/b 时，最大化 a*P-b*O。正收益闭包给出更小比值。
        sink = n + 1;
        for (int round = 0; round < count && !expired(); ++round) {
            fill(head, head + n + 2, -1);
            edges = 0;
            I positive = 0;
            for (int j = 0; j < count; ++j) {
                int x = member[j];
                I w = det(answer, g.v[x]);
                if (w > 0) {
                    add(0, x, w);
                    positive += w;
                } else if (w < 0) {
                    add(x, sink, -w);
                }
                for (int y : g.in[x])
                    if (y == root || desc[y]) add(x, y, INF);
            }
            if (!positive) break;

            while (layers()) {
                copy(head, head + n + 2, work);
                while (send(0, INF)) {}
            }
            Vec selected{0, 0};
            for (int j = 0; j < count; ++j) {
                int x = member[j];
                if (level[x] >= 0) selected = selected + g.v[x];
            }
            if (det(selected, answer) >= 0) break;
            answer = selected;
        }
        return answer;
    }
};

ClosureFlow flow;

/** 在两个搜索方向独立计算解锁后继所对应的密度。 */
void prepareDensity() {
    for (int dir = 0; dir < 2; ++dir) {
        Graph &g = graph[dir];
        for (int x = 1; x <= n && !expired(); ++x)
            g.density[x] = flow.density(g, graph[dir ^ 1], x);
    }
}

struct Solution {
    Order a{};
    I cost = INF;
    int quality = 0, risk = 0;
    double value = -1e100;
};

Solution best, cheapest;

/** 将原排列转换到当前搜索方向。 */
inline Order oriented(Order a, int dir) {
    if (dir) reverse(a.begin() + 1, a.begin() + n + 1);
    return a;
}

/** 计算去掉常数分母后的精确对数目标。 */
inline double objective(int q, int risk, I cost) {
    return (q ? log(double(q)) : -1e6)
         - double(cost) / budget - 0.000002 * risk;
}

/** 完整核算排列，分别保存最低费用和合法最高分解。 */
Solution evaluate(const Order &a, int dir = 0) {
    Solution s;
    s.a = oriented(a, dir);
    const Graph &g = graph[0];
    s.cost = fixedCost;
    s.quality = baseQuality;
    I length = 0;
    for (int i = 1; i <= n; ++i) {
        int x = s.a[i];
        s.cost += length * g.v[x].p;
        length += g.v[x].o;
        Edge e = g.edge[s.a[i - 1]][x];
        s.quality += e.gain;
        s.risk += e.risk;
    }
    s.value = objective(s.quality, s.risk, s.cost);
    if (s.cost < cheapest.cost ||
        (s.cost == cheapest.cost && s.value > cheapest.value))
        cheapest = s;
    if (s.cost <= budget && s.value > best.value) best = s;
    return s;
}

/** 初始化尚未执行的入度和各截止期前缀的剩余容量。 */
void initialize(const Graph &g, Order &degree, Order &slack) {
    int counts[N]{};
    for (int x = 1; x <= n; ++x) {
        degree[x] = short(g.in[x].size());
        ++counts[g.hi[x]];
    }
    int used = 0;
    for (int i = 1; i <= n; ++i) {
        used += counts[i];
        slack[i] = short(i - used);
    }
}

/** 找到允许当前任务进入的第一个饱和截止期。 */
inline int boundAt(const Order &slack, int t) {
    while (t < n && slack[t] > 0) ++t;
    return t;
}

/** 删除已执行的任务并更新剩余可用容量。 */
inline void removeTask(const Graph &g, Order &degree, Order &slack,
                       int t, int x) {
    degree[x] = -1;
    for (int y : g.out[x]) --degree[y];
    for (int j = t + 1; j < g.hi[x]; ++j) --slack[j];
}

/*
 窗口已沿偏序严格传播。区间匹配中倒置的先后对可以交换，
 因此存在区间匹配就存在拓扑可行匹配。删除最早位置时，
 只有包含该位置的容量约束可能变紧，检查首个饱和截止期即可。
*/

/** 分别按自身密度、后继闭包密度和剩余祖先密度构造初始解。 */
Solution seed(int dir, int mode) {
    Graph &g = graph[dir];
    Order a{}, degree{}, slack{};
    Vec sum[N]{}, key[N]{};
    initialize(g, degree, slack);
    for (int x = 1; x <= n; ++x) {
        sum[x] = g.v[x];
        if (mode == 2)
            for (int y = 1; y <= n; ++y)
                if (g.anc[x][y]) sum[x] = sum[x] + g.v[y];
    }

    for (int t = 1; t <= n; ++t) {
        int bound = boundAt(slack, t), chosen = 0;
        for (int j = n; j >= 1; --j) {
            int x = g.topo[j];
            if (degree[x] < 0) continue;
            key[x] = mode == 1 ? g.density[x] : sum[x];
            if (mode == 2)
                for (int y : g.out[x])
                    if (degree[y] >= 0 && det(key[y], key[x]) < 0)
                        key[x] = key[y];
            if (degree[x] || g.lo[x] > t || g.hi[x] > bound) continue;
            if (!chosen || det(key[x], key[chosen]) < 0 ||
                (det(key[x], key[chosen]) == 0 &&
                 det(g.v[x], g.v[chosen]) < 0))
                chosen = x;
        }
        a[t] = short(chosen);
        removeTask(g, degree, slack, t, chosen);
        if (mode == 2)
            for (int x = 1; x <= n; ++x)
                if (degree[x] >= 0 && g.anc[x][chosen])
                    sum[x] = sum[x] - g.v[chosen];
    }
    return evaluate(a, dir);
}

struct State {
    Order a, degree, slack;
    I cost, forecast;
    double arcs;
    U hash;
    int quality, risk;
};

struct Forecast {
    int rank[N], id[N], first[N], second[N];
    int head[N], next[N];
    Vec group[N], before[N], cursor[N];
    I internal[N];
    I cache[64][N];
    U tag[64];
    int stamp[64];

    /** 将闭包密度排序，并可向参考位置连续调整优先级。 */
    void prepare(const Graph &g, const Order &a, double blend) {
        int position[N]{};
        double score[N]{};
        for (int i = 1; i <= n; ++i) {
            id[i] = a[i];
            position[a[i]] = i;
        }
        sort(id + 1, id + n + 1, [&](int x, int y) {
            I d = det(g.density[x], g.density[y]);
            return d ? d < 0 : position[x] < position[y];
        });
        if (blend > 0) {
            for (int i = 1; i <= n; ++i) {
                int x = id[i];
                double target = 0.65 * i +
                    0.35 * clamp(i, g.lo[x], g.hi[x]);
                score[x] = (1 - blend) * target + blend * position[x];
            }
            sort(id + 1, id + n + 1, [&](int x, int y) {
                return score[x] != score[y] ? score[x] < score[y]
                                            : position[x] < position[y];
            });
        }
        for (int j = 1; j <= n; ++j) rank[id[j]] = j;
        fill(stamp, stamp + 64, -1);
    }

    /*
     设每个任务未完成祖先含自身的前两大优先级为 b,c。
     当编号为 id[b] 的可用任务被抽取，桶 b 的其他任务转入桶 c。
     对每个任务，跨桶变化为其向量与越过集合向量的行列式。
     同桶重排另外减去旧内部费用，再按 c 的稳定顺序加入新费用。
    */

    /** 一次拓扑扫描和两次桶扫描同时计算全部可用任务的预测变化。 */
    const I *changes(const Graph &g, const State &s, int t) {
        unsigned slot = unsigned(s.hash >> 32) & 63;
        if (stamp[slot] == t && tag[slot] == s.hash) return cache[slot];
        stamp[slot] = t;
        tag[slot] = s.hash;
        I *delta = cache[slot];

        fill(group + 1, group + n + 1, Vec{0, 0});
        for (int j = t; j <= n; ++j) {
            int x = s.a[j];
            int b = rank[x], c = 0;
            for (int y : g.in[x]) {
                if (s.degree[y] < 0) continue;
                int u = first[y];
                if (u > b) {
                    c = max(b, second[y]);
                    b = u;
                } else if (u == b) {
                    c = max(c, second[y]);
                } else {
                    c = max(c, u);
                }
            }
            first[x] = b;
            second[x] = c;
            group[b] = group[b] + g.v[x];
        }

        Vec total{0, 0};
        for (int b = 1; b <= n; ++b) {
            before[b] = total;
            delta[id[b]] = det(g.v[id[b]], total);
            total = total + group[b];
            cursor[b] = total;
            head[b] = 0;
            internal[b] = 0;
        }

        for (int j = n; j >= t; --j) {
            int x = s.a[j], b = first[x], root = id[b];
            Vec v = g.v[x];
            cursor[b] = cursor[b] - v;
            if (root == x || s.degree[root] != 0) continue;
            int c = second[x];
            delta[root] += det(v, before[b] - cursor[c]);
            delta[root] -= (cursor[b].o - before[b].o - g.v[root].o) * v.p;
            next[x] = head[c];
            head[c] = x;
        }
        for (int c = 1; c <= n; ++c) {
            for (int x = head[c]; x; x = next[x]) {
                int b = first[x];
                delta[id[b]] += internal[b] * g.v[x].p;
                internal[b] += g.v[x].o;
            }
        }
        return delta;
    }
};

struct Link {
    double reward, reserve;
};

struct Candidate {
    double key, arcs;
    I cost, forecast;
    int parent, index;

    /** 按联合预测目标从大到小比较候选。 */
    bool operator<(const Candidate &o) const {
        return key > o.key;
    }
};

struct GlobalSearch {
    State layer[2][WIDTH + 2];
    Forecast predictor;
    Link link[N][N];
    int suffixGain[N], suffixRisk[N];
    vector<Candidate> pool;

    /** 计算端点归一化收益以及断开参考边需要支付的保留价值。 */
    void links(const Graph &g, const Graph &r, const Order &a,
               const Order &donor, double scale, bool early, bool focused) {
        int successor[N]{};
        for (int i = 1; i <= n + 1; ++i)
            successor[donor[i - 1]] = donor[i];

        double alpha = 0.000002 * scale;
        double norm = early ? 1.0 : 0.58 + 0.60 * unit();
        double bonus = early ? 0 : 23000 * unit() * unit();
        double retain = early ? 0.065 :
                        (focused ? 0.67 + 0.33 * unit()
                                 : 0.13 + 0.84 * unit());
        double mean = 0;
        for (int i = 1; i < n; ++i) {
            int x = a[i], y = a[i + 1];
            Edge e = g.edge[x][y];
            mean += e.gain - alpha * e.risk
                  - 0.5 * norm * (g.port[x] + r.port[y]);
        }
        mean /= max(1, n - 1);
        double floorValue = 5000 + 29000 * unit()
                          - min(0.0, mean * 0.65);
        for (int x = 0; x <= n; ++x) {
            for (int y = 0; y <= n; ++y) {
                Edge e = g.edge[x][y];
                double w = e.gain - alpha * e.risk
                         - 0.5 * norm * (g.port[x] + r.port[y]);
                if (successor[x] == y) w += bonus;
                link[x][y] = {w, x && y ?
                    retain * max(0.0, w + floorValue) : 0.0};
            }
        }
    }

    /** 从剩余参考序抽取一个任务，更新真实前缀和两种费用势。 */
    void extend(const Graph &g, State &d, const State &s,
                const Candidate &e, int t) {
        size_t bytes = size_t(n + 2) * sizeof(short);
        memcpy(d.a.data(), s.a.data(), bytes);
        memcpy(d.degree.data(), s.degree.data(), bytes);
        memcpy(d.slack.data(), s.slack.data(), bytes);
        int x = s.a[e.index];
        if (e.index > t)
            memmove(d.a.data() + t + 1, s.a.data() + t,
                    size_t(e.index - t) * sizeof(short));
        d.a[t] = short(x);
        removeTask(g, d.degree, d.slack, t, x);
        d.hash = s.hash ^ salt[x];
        d.cost = e.cost;
        d.forecast = e.forecast;
        d.arcs = e.arcs;
        Edge edge = g.edge[s.a[t - 1]][x];
        d.quality = s.quality + edge.gain;
        d.risk = s.risk + edge.risk;
    }

    /** 在整个偏序理想格上进行带条件费用预测和精确回接的集合搜索。 */
    Solution run(const Solution &ref, const Solution &donor, int dir,
                 bool pure, double price, int generation,
                 bool dynamic, bool focused, int width) {
        Graph &g = graph[dir];
        State *cur = layer[0], *nextLayer = layer[1];
        Order a = oriented(ref.a, dir);
        width = clamp(width, 4, WIDTH);
        double scale = max(1.0, 0.72 * max(best.quality, ref.quality)
                         + 0.28 * (baseQuality + 81000.0 * (n - 1)));
        bool early = generation < 3;
        double mix = dynamic ? (early ? 0.85 : 0.42 + 0.58 * unit()) : 0;
        if (pure && dynamic) mix = 0.68 + 0.32 * unit();
        if (dynamic)
            predictor.prepare(g, a, early ? 0 : 0.48 * unit() * unit());
        if (!pure)
            links(g, graph[dir ^ 1], a, oriented(donor.a, dir),
                  scale, early, focused);

        double beta = pure ? 1.0 : price * scale / double(budget);
        double pairCost = max(1.0, 2.0 * (ref.cost - fixedCost)
                                   / max(1, n * (n - 1)));
        double jitter = pure ? pairCost * (0.12 + 6.0 * unit()) :
                        (early ? 0 : 14000 * unit() * unit());
        double heal = early ? 0 : 0.7 * unit();
        int span = focused ? min(n, 6 + int(35 * unit())) : n;

        cur[0].a = a;
        initialize(g, cur[0].degree, cur[0].slack);
        cur[0].cost = ref.cost;
        cur[0].forecast = 0;
        cur[0].arcs = 0;
        cur[0].hash = 0;
        cur[0].quality = baseQuality;
        cur[0].risk = 0;
        int count = 1;

        suffixGain[n] = suffixRisk[n] = 0;
        for (int i = n - 1; i >= 1; --i) {
            Edge e = g.edge[a[i]][a[i + 1]];
            suffixGain[i] = suffixGain[i + 1] + e.gain;
            suffixRisk[i] = suffixRisk[i + 1] + e.risk;
        }
        U referenceHash = 0;
        pool.reserve(6 * width + 10);

        for (int t = 1; t <= n; ++t) {
            if (expired()) return evaluate(cur[0].a, dir);
            pool.clear();
            double threshold = -1e100;
            double allowance = max<I>(0, budget - ref.cost)
                             * (0.065 + 0.935 * t / n);
            Candidate anchor{-1e100, 0, 0, 0, -1, 0};
            double anchorValue = -1e100;
            int lastIndex = min(n, t + span - 1);

            for (int h = 0; h < count; ++h) {
                const State &s = cur[h];
                int bound = boundAt(s.slack, t);
                int last = s.a[t - 1];
                const I *delta = dynamic ? predictor.changes(g, s, t)
                                         : nullptr;
                Vec crossed{0, 0};
                for (int i = t; i <= lastIndex; ++i) {
                    int x = s.a[i];
                    if (!s.degree[x] && g.lo[x] <= t && g.hi[x] <= bound) {
                        I cost = s.cost + det(g.v[x], crossed);
                        I forecast = dynamic ? s.forecast + delta[x] : 0;
                        double dc = double(cost - ref.cost);
                        double predicted = dc + mix * (forecast - dc);
                        double arcs = s.arcs, key;
                        if (pure) {
                            key = -predicted;
                        } else {
                            int u = i == t ? 0 : s.a[i - 1];
                            int v = s.a[i + 1];
                            arcs += link[last][x].reward + link[u][v].reserve
                                  - link[u][x].reserve - link[x][v].reserve;
                            if (t == n) arcs += link[x][0].reward;
                            double extra = max(0.0, dc - allowance);
                            key = arcs - beta * (predicted + 2.6 * extra);
                            if (heal && t < n) {
                                int front = i == t ? v : s.a[t];
                                key += heal * link[x][front].reserve;
                            }
                        }
                        if (jitter) key += jitter * unit();

                        // 回到参考集合时，精确比较完整排列并保留最佳接续。
                        if (i == t && s.hash == referenceHash) {
                            Edge e = g.edge[last][x];
                            double value = pure || cost > budget ?
                                -1e9 - double(cost) :
                                objective(s.quality + e.gain + suffixGain[t],
                                          s.risk + e.risk + suffixRisk[t],
                                          cost);
                            if (value > anchorValue) {
                                anchorValue = value;
                                anchor = {key, arcs, cost, forecast, h, i};
                            }
                        }
                        if (key > threshold) {
                            pool.push_back({key, arcs, cost, forecast, h, i});
                            if (int(pool.size()) >= 6 * width) {
                                auto mid = pool.begin() + 2 * width;
                                nth_element(pool.begin(), mid, pool.end());
                                threshold = mid->key;
                                pool.resize(2 * width);
                            }
                        }
                    }
                    crossed = crossed + g.v[x];
                }
            }

            if (anchor.parent < 0) return ref;
            if (int(pool.size()) > 3 * width) {
                auto mid = pool.begin() + 3 * width;
                nth_element(pool.begin(), mid, pool.end());
                pool.resize(3 * width);
            }
            sort(pool.begin(), pool.end());

            U seen[2048]{};
            int made = 0;
            auto accept = [&](const Candidate &e) {
                const State &s = cur[e.parent];
                int x = s.a[e.index];
                U key = (s.hash ^ (pure ? salt[x] : endSalt[x])) | 1ULL;
                unsigned slot = unsigned(key >> 32) & 2047;
                while (seen[slot] && seen[slot] != key)
                    slot = (slot + 1) & 2047;
                if (seen[slot]) return;
                seen[slot] = key;
                extend(g, nextLayer[made++], s, e, t);
            };
            accept(anchor);
            for (const Candidate &e : pool) {
                accept(e);
                if (made == width) break;
            }
            referenceHash ^= salt[a[t]];
            count = made;
            swap(cur, nextLayer);
        }

        Solution result;
        double highest = -1e100;
        for (int h = 0; h < count; ++h) {
            Solution s = evaluate(cur[h].a, dir);
            double key = pure ? -double(s.cost) :
                s.value - (3 * price + 1) *
                    max(0.0, double(s.cost - budget) / budget);
            if (key > highest) {
                highest = key;
                result = s;
            }
        }
        return result;
    }
};

GlobalSearch globalSearch;

struct Move {
    double value = 0;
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
    bool pure, limited;
    I room;
    Move choice[2 * N];
    int selected[2 * N], count;

    /** 将邻接收益转换为当前对数目标的边际价值。 */
    inline double weight(int x, int y) const {
        if (pure) return 0;
        Edge e = g->edge[x][y];
        return e.gain - alpha * e.risk;
    }

    /** 计算两个切口重新连接的收益变化。 */
    inline double connect(int i, int j) const {
        return weight(a[i - 1], a[j]) - old[i];
    }

    /** 通过区间向量计算 A,H,B 变为 B,H,A 的费用变化。 */
    inline I changeCost(int i, int j, int k, int l) const {
        return det(prefix[l] - prefix[j], prefix[k] - prefix[i]);
    }

    /** 分别保留每个中心附近的短距离和长距离最佳重排。 */
    inline void offer(int center, int i, int j, int k, int l,
                      double edges, I dc) {
        double value = edges - beta * dc;
        Move &v = choice[2 * center + (l - i > 12)];
        if (value > v.value + 1e-7 && (!limited || dc <= room))
            v = {value, dc, i, j, k, l};
    }

    /** 计算短片段向两侧平移时受窗口和偏序约束的最远切口。 */
    void ranges(int cap) {
        int previous[N]{}, following[N];
        fill(following, following + n + 2, n + 1);
        fill(reach, reach + n + 2, 0);
        for (int j = 1; j <= n + 1; ++j) {
            for (int y : g->out[a[j - 1]]) previous[pos[y]] = j - 1;
            int low = 1;
            lc[j] = 0;
            left[j][1] = j;
            for (int z = j; z <= n && z < j + cap; ++z) {
                low = max(low, max(previous[z] + 1, j + g->lo[a[z]] - z));
                if (low >= j) break;
                left[j][++lc[j]] = low;
            }
            if (lc[j]) reach[left[j][1]] = j;
        }
        for (int j = 1; j <= n + 1; ++j)
            reach[j] = max(reach[j], reach[j - 1]);

        for (int j = n + 1; j >= 1; --j) {
            for (int y : g->in[a[j]]) following[pos[y]] = j;
            int high = n + 1;
            rc[j] = 0;
            right[j][1] = j;
            for (int z = j - 1; z >= 1 && z >= j - cap; --z) {
                high = min(high, min(following[z], j + g->hi[a[z]] - z));
                if (high <= j) break;
                right[j][++rc[j]] = high;
            }
        }
    }

    /** 提前执行目标任务及必要祖先，按截止期扩展必须同行的集合。 */
    void pull(int end) {
        int root = a[end - 1];
        bitset<N> need = g->anc[root];
        int firstA = root, firstB = 0, lastB = 0, size = 1;
        int slack = end - 1 - g->lo[root];
        Vec mass = g->v[root];
        I dc = 0;
        double inner = 0;
        for (int i = end - 2; i >= 1 && slack > 0; --i) {
            int x = a[i];
            inner -= old[i + 1];
            if (need[x] || g->hi[x] - i < size) {
                inner += weight(x, firstA);
                firstA = x;
                need |= g->anc[x];
                mass = mass + g->v[x];
                ++size;
                slack = min(slack, i - g->lo[x]);
            } else {
                --slack;
                dc += det(mass, g->v[x]);
                if (firstB) inner += weight(x, firstB);
                else lastB = x;
                firstB = x;
                double value = inner + weight(a[i - 1], firstA)
                             + weight(root, firstB) + weight(lastB, a[end])
                             - old[i] - old[end];
                offer(end, i, 0, 0, end, value, dc);
            }
        }
    }

    /** 稳定分离一个选中的祖先闭包，保持两部分内部顺序。 */
    void applyPull(Order &out, int i, int end) const {
        bitset<N> need;
        need.set(a[end - 1]);
        int size = 0, at = i;
        for (int j = end - 1; j >= i; --j) {
            int x = a[j];
            if (need[x] || g->hi[x] - j < size) {
                need.set(x);
                need |= g->anc[x];
                ++size;
            }
        }
        for (int j = i; j < end; ++j)
            if (need[a[j]]) out[at++] = a[j];
        for (int j = i; j < end; ++j)
            if (!need[a[j]]) out[at++] = a[j];
    }

    /** 搜索任意长度中段两侧的片段交换，同时覆盖单侧插入。 */
    void enumerate(int j, int cap) {
        int rightLimit = right[j][1];
        int limit = max(rightLimit, reach[j]);
        int gapLeft = n, gapRight = n;

        for (int k = j + 1; k <= limit; ++k) {
            int x = a[k - 1];
            gapLeft = min(gapLeft, k - 1 - g->lo[x]);
            gapRight = min(gapRight, g->hi[x] - k + 1);
            if (k > rightLimit && (!gapRight || k > reach[j])) break;
            bool canA = k <= rightLimit;
            bool canB = lc[k] && left[k][1] <= j;
            if (!canA && !canB) continue;

            if (cap == 1) {
                if (canA && gapLeft)
                    offer(j, j - 1, j, k, k,
                          connect(j - 1, j) + connect(j, k)
                          + connect(k, j - 1),
                          changeCost(j - 1, j, k, k));
                if (canB && gapRight)
                    offer(j, j, j, k, k + 1,
                          connect(j, k) + connect(k, k + 1)
                          + connect(k + 1, j),
                          changeCost(j, j, k, k + 1));
                if (canA && canB && rightLimit > k && left[k][1] < j)
                    offer(j, j - 1, j, k, k + 1,
                          connect(j - 1, k) + connect(k, j - 1)
                          + connect(j, k + 1) + connect(k + 1, j),
                          changeCost(j - 1, j, k, k + 1));
                continue;
            }

            if (canB && gapRight) {
                int high = min(gapRight, lc[k]);
                double first = connect(j, k);
                for (int b = 1; b <= high && left[k][b] <= j; ++b) {
                    int l = k + b;
                    offer(j, j, j, k, l,
                          first + connect(k, l) + connect(l, j),
                          changeCost(j, j, k, l));
                }
            }
            for (int d = 1; d <= rc[j]; ++d) {
                int bound = right[j][d] - k;
                if (bound < 0) break;
                int i = j - d;
                if (d <= gapLeft)
                    offer(j, i, j, k, k,
                          connect(i, j) + connect(j, k) + connect(k, i),
                          changeCost(i, j, k, k));
                if (!bound || !lc[k] || left[k][1] > i) continue;
                int low = max(1, d - gapLeft);
                int high = min({bound, lc[k], d + gapRight});
                if (low > high) continue;
                double first = connect(i, k) + connect(k, i);
                for (int b = low; b <= high && left[k][b] <= i; ++b) {
                    int l = k + b;
                    offer(j, i, j, k, l,
                          first + connect(j, l) + connect(l, j),
                          changeCost(i, j, k, l));
                }
            }
        }
    }

    /** 按收益选取切口互不相交的改动，累加准确费用并联合提交。 */
    bool commit(Solution &s, int dir, bool shaking) {
        count = 0;
        for (int j = 2; j <= 2 * (n + 1) + 1; ++j)
            if (choice[j].i) selected[count++] = j;
        if (!count) return false;
        sort(selected, selected + count, [&](int x, int y) {
            return choice[x].value > choice[y].value;
        });
        bool occupied[N]{};
        Order out = a;
        I remaining = room;
        int changed = 0;
        for (int h = 0; h < count; ++h) {
            const Move &m = choice[selected[h]];
            if (limited && m.cost > remaining) continue;
            bool ok = true;
            for (int z = m.i; z <= m.l; ++z) {
                if (occupied[z]) {
                    ok = false;
                    break;
                }
            }
            if (!ok) continue;
            for (int z = m.i; z <= m.l; ++z) occupied[z] = true;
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
        Solution result = evaluate(out, dir);
        if (!shaking && limited && result.value <= s.value + 1e-13)
            return false;
        s = result;
        return true;
    }

    /** 用精确费用和边际邻接收益执行一轮批量改进或定向扰动。 */
    bool run(Solution &s, int dir, int cap, bool onlyCost, double price,
             double density = 0, double amplitude = 0) {
        g = &graph[dir];
        a = oriented(s.a, dir);
        pure = onlyCost;
        limited = !pure && !density && s.cost <= budget;
        room = budget - s.cost;
        alpha = 0.000002 * max(1, s.quality);
        beta = pure ? 1 : price * max(1, s.quality) / double(budget);
        cap = min(cap, ARM);
        prefix[1] = {0, 0};
        for (int i = 1; i <= n; ++i) {
            pos[a[i]] = i;
            prefix[i + 1] = prefix[i] + g->v[a[i]];
        }
        for (int j = 1; j <= n + 1; ++j) {
            old[j] = weight(a[j - 1], a[j]);
            if (density && unit() < density)
                old[j] -= amplitude * (0.5 + unit());
        }
        fill(choice, choice + 2 * (n + 2), Move{});
        ranges(cap);
        for (int j = 1; j <= n + 1; ++j) {
            if ((j & 7) == 0 && expired()) return false;
            if (cap > 1 && j >= 3 && !density) pull(j);
            enumerate(j, cap);
        }
        return commit(s, dir, density > 0);
    }
};

Improvement improvement;

/** 从便宜的小范围改进逐步扩展，超预算时提高费用权重进行修复。 */
void refine(Solution &s, bool costOnly, bool deep, double price) {
    int dir = int(bits() & 1);
    int quiet = 0, widePasses = 0;
    int typical = mobility > 85000 ? 2 : (mobility > 20000 ? 3 : 5);
    int wide = min(ARM, 5 + 125000 / (mobility + 6000));
    double repair = max(price, 1.65);
    int rounds = n >= 300 ? 25 : 34;

    for (int iter = 0; iter < rounds && !expired(); ++iter) {
        bool over = s.cost > budget;
        bool pure = costOnly || (over && repair >= 160);
        int cap = quiet == 0 ? 1 : (quiet <= 2 ? typical : wide);
        if (quiet >= 3) {
            if (!deep || widePasses >= 2) break;
            ++widePasses;
        }
        I oldCost = s.cost;
        bool changed = improvement.run(s, dir, cap, pure, over ? repair : 1.0);
        dir ^= 1;
        if (over && !pure) {
            if (s.cost > budget)
                repair *= changed && s.cost < oldCost ? 1.65 : 3.1;
            quiet = 0;
            continue;
        }
        quiet = changed ? 0 : quiet + 1;
        if (quiet >= (deep ? 5 : 3)) break;
    }
}

/** 降低随机旧连接的临时价值，使多个独立区域同时改变顺序。 */
void perturb(Solution &s, bool pure, double price, int stagnant) {
    double meanPair = max(1.0, 2.0 * (s.cost - fixedCost)
                                / max(1, n * (n - 1)));
    double density = 0.009 + 0.087 * unit() * unit() + 3.0 / n;
    if (stagnant > 11) density *= 1.45;
    density = min(0.58, density);
    double amplitude = pure ? meanPair * (3 + 55 * unit())
                            : 55000 + 125000 * unit();
    int rounds = 1 + int(bits() % 3);
    for (int k = 0; k < rounds && !expired(); ++k) {
        bool changed = improvement.run(
            s, int(bits() & 1), k ? 2 : 1, pure, price, density, amplitude);
        if (!changed) density = min(0.75, density * 2);
    }
}

/** 协调密度闭包构造、条件预测搜索、参考回接和费用修复。 */
void optimize() {
    seed(0, 0);
    seed(1, 0);
    if (n <= 1 || !mobility || expired()) return;
    seed(0, 2);
    seed(1, 2);
    prepareDensity();
    seed(0, 1);
    seed(1, 1);

    Solution low = cheapest;
    refine(low, true, true, 1.0);
    if (expired()) return;

    array<Solution, 10> archive;
    int stored = 0, replace = 0, stagnant = 0;
    int baseWidth = clamp(23500 / n, 32, WIDTH);
    bool coupled = relationCount >= 2 * n && mobility > 5 * n;
    double price = 1.0;
    int sweeps = 0;

    for (int gen = 0; !expired(); ++gen) {
        bool difficult = best.cost > budget;
        I previousCost = cheapest.cost;
        double previousValue = best.value;
        Solution champion = difficult ? cheapest : best;
        Solution other = stored ? archive[bits() % stored] : champion;
        Solution s;

        bool global = gen < 3 || gen % 4 == 0 ||
                      (difficult && gen % 2 == 0) || stagnant % 13 == 12;
        bool focused = !global && !difficult && gen % 7 == 3;

        if (global || focused) {
            Solution ref = champion;
            if (!focused && (gen < 3 || unit() < 0.24)) ref = cheapest;
            else if (stored && unit() < 0.30) ref = other;
            Solution donor = unit() < 0.62 ? champion : other;
            int dir = gen < 3 ? (gen == 1) : int(bits() & 1);

            bool dynamic = !focused && coupled &&
                (gen == 1 || gen == 2 ||
                 (gen >= 3 && (sweeps % 4 == 1 ||
                               (difficult && unit() < 0.45))));
            double breadth = gen < 3 ? 0.93 : 0.55 + 1.38 * unit();
            if (dynamic) breadth *= 0.78;
            if (focused) breadth *= 1.32;
            if (stagnant > 12) breadth *= 1.20;
            int width = clamp(int(baseWidth * breadth), 14, WIDTH);
            double searchPrice = gen < 3 ? 1.0 :
                max(0.48, price * (0.68 + 0.74 * unit()));

            s = globalSearch.run(ref, donor, dir, difficult, searchPrice,
                                 gen, dynamic, focused, width);
            if (global) ++sweeps;
            if (!difficult) {
                if (s.cost > budget) price = min(95.0, price * 1.45);
                else if (budget - s.cost > max<I>(1, budget / 300))
                    price = max(1.0, price * 0.81);
                else price = max(1.0, price * 0.985);
            }
        } else {
            s = unit() < 0.70 ? champion : other;
            if (!difficult && gen % 11 == 3 && price > 1.08)
                improvement.run(s, int(bits() & 1), 2, false,
                                price * (1.1 + unit()));
            perturb(s, difficult, price, stagnant);
        }
        if (expired()) break;
        bool deep = gen < 3 || gen % 7 == 5 || stagnant % 10 == 9;
        refine(s, difficult, deep, price);

        if (difficult && best.cost <= budget) {
            stored = replace = stagnant = 0;
            price = 1.0;
            continue;
        }

        if (difficult || s.cost <= budget) {
            if (stored < int(archive.size())) {
                archive[stored++] = s;
            } else {
                archive[replace] = s;
                replace = (replace + 1) % int(archive.size());
            }
        }

        bool improved = difficult ? cheapest.cost < previousCost :
                                    best.value > previousValue + 1e-11;
        stagnant = improved ? 0 : stagnant + 1;
    }
}

/** 读取单个实例并输出搜索中保存的最佳完整排列。 */
int solve() {
    readInstance();
    optimize();
    const Solution &answer = best.cost <= budget ? best : cheapest;
    for (int i = 1; i <= n; ++i)
        printf("%d%c", int(answer.a[i]), i == n ? '\n' : ' ');
    return 0;
}

} // namespace current

/** 单实例标准输入输出入口。 */
int main() {
    return current::solve();
}