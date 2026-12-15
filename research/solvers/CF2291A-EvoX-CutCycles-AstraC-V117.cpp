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

namespace weave {
using namespace std;
using i64 = long long;
using u64 = uint64_t;
using Clock = chrono::steady_clock;

const auto startup = Clock::now();
constexpr int N = 505;
constexpr int WIDTH = 512;
constexpr int ARM = 24;
constexpr i64 INF = 1LL << 61;
using Order = array<short, N>;

/*
 费用的可变部分是有向点对和。把任意连续片段压缩为向量 (O,P)，
 两片段交换次序的费用差恰为向量行列式，内部费用保持不变。

 全局搜索随机切开当前排列，把不同长度的片段视为带工期的任务。
 在片段偏序的理想格上搜索，同时保留未破坏的边、截止期容量和
 精确的完整排列费用。每层保留可回到参考排列的标签，避免死路。

 进一步把相邻边视为切口。在切口图中寻找交替环及相交的双换位，
 一次重接多个相距很远的片段。用区间窗口、偏序矩形计数和向量
 面积验证整个重接方案。不同改动可以交叠，提交时重新验证真实变化。
*/

int n, totalQuality;
i64 budget, fixedCost;
u64 rngState = 0x7b859aefd8c42631ULL;
u64 setSalt[N], endSalt[N];

/** 检查从程序启动时刻起的统一时间额度。 */
inline bool expired() {
    constexpr int limit = SEARCH_MS > 15 ? SEARCH_MS - 12 : SEARCH_MS;
    return Clock::now() - startup >= chrono::milliseconds(limit);
}

/** 生成搜索所用的可复现伪随机数。 */
inline u64 bits() {
    rngState ^= rngState << 7;
    rngState ^= rngState >> 9;
    return rngState *= 0x9e3779b97f4a7c15ULL;
}

/** 生成半开单位区间内的实数。 */
inline double unit() {
    return (bits() >> 11) * 0x1.0p-53;
}

/** 从标准输入缓冲区取得下一个字节。 */
inline int readByte() {
    static unsigned char buf[65536];
    static int at = 0, size = 0;
    if (at == size) {
        size = int(fread(buf, 1, sizeof(buf), stdin));
        at = 0;
        if (!size) return -1;
    }
    return buf[at++];
}

/** 使用整数倍率精确读取最多三位小数的输入。 */
i64 number(int scale = 1) {
    int c = readByte();
    while (c >= 0 && c <= 32) c = readByte();
    i64 value = 0;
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

struct Edge {
    int gain, risk;
};

struct Graph {
    int o[N], p[N], lo[N], hi[N], topo[N];
    vector<int> in[N], out[N];
    bitset<N> ancestors[N];
    Edge edge[N][N];
    bool adjacent[N][N];
    double port[N];
};

Graph graph[2];
int mobility;

/** 求拓扑序与祖先闭包，再用所有祖先的释放时间收紧下界。 */
void prepare(Graph &g) {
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
        int releases[N]{};
        for (int y = 1; y <= n; ++y)
            if (g.ancestors[x][y]) ++releases[g.lo[y]];
        int t = 1;
        for (int j = 1; j <= n; ++j)
            if (releases[j]) t = max(t, j) + releases[j];
        g.lo[x] = max(g.lo[x], t);
        for (int y : g.out[x])
            if (!--degree[y]) g.topo[++tail] = y;
    }
}

/** 排除不可能相邻的任务，并估计每个出端点的优质连接价值。 */
void prepareEdges(int dir) {
    Graph &g = graph[dir], &r = graph[dir ^ 1];
    double alpha = 0.000002 * (totalQuality + 78000.0 * (n - 1));
    vector<double> values;
    for (int x = 1; x <= n; ++x) {
        g.adjacent[0][x] = g.lo[x] == 1;
        g.adjacent[x][0] = g.hi[x] == n;
        values.clear();
        for (int y = 1; y <= n; ++y) {
            if (x == y || g.ancestors[x][y]) continue;
            if (g.lo[x] + 1 > g.hi[y] || g.lo[y] > g.hi[x] + 1)
                continue;
            if ((g.ancestors[y] & r.ancestors[x]).any()) continue;
            g.adjacent[x][y] = true;
            Edge e = g.edge[x][y];
            values.push_back(e.gain - alpha * e.risk);
        }
        if (values.empty()) {
            g.port[x] = -40000;
            continue;
        }
        int take = min(12, max(1, int(sqrt(double(values.size())))));
        partial_sort(values.begin(), values.begin() + take, values.end(),
                     greater<double>());
        double sum = 0;
        for (int j = 0; j < take; ++j) sum += values[j];
        g.port[x] = sum / take;
    }
}

/** 构建正反两个等价实例，逆向执行时交换输出量与输入单价。 */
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
        setSalt[i] = bits();
        endSalt[i] = bits();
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
    for (int x = 1; x <= n; ++x) {
        g.lo[x] = int(number());
        g.hi[x] = int(number());
        r.lo[x] = n + 1 - g.hi[x];
        r.hi[x] = n + 1 - g.lo[x];
    }
    prepare(g);
    prepare(r);
    for (int x = 1; x <= n; ++x) {
        g.hi[x] = n + 1 - r.lo[x];
        r.hi[x] = n + 1 - g.lo[x];
        mobility += g.hi[x] - g.lo[x];
    }
    prepareEdges(0);
    prepareEdges(1);
}

struct Solution {
    Order a{};
    i64 cost = INF;
    int quality = 0, risk = 0;
    double value = -1e100;
};

Solution best, cheapest;

/** 把完整排列转换到搜索方向，保留两端虚拟节点。 */
Order orient(Order a, int dir) {
    if (dir) reverse(a.begin() + 1, a.begin() + n + 1);
    return a;
}

/** 精确重算原目标，独立保存最高合法得分和最低费用排列。 */
Solution evaluate(const Order &a, int dir = 0) {
    Solution s;
    s.a = orient(a, dir);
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

/*
 上下界沿偏序严格递增。任意区间匹配中的逆序先后对可交换，
 直到成为拓扑排列。当前只删除最早位置，可能新增的容量冲突
 必然涉及该位置，因此第一个饱和截止期给出了精确的选择限制。
*/

/** 用祖先集合的费用密度传播优先级，在饱和截止期内选择任务。 */
Solution seed(int dir, bool inherit) {
    Graph &g = graph[dir];
    int degree[N]{}, slack[N]{};
    i64 sumO[N]{}, sumP[N]{};
    double priority[N]{};
    Order a{};
    for (int x = 1; x <= n; ++x) {
        degree[x] = int(g.in[x].size());
        ++slack[g.hi[x]];
        sumO[x] = g.o[x];
        sumP[x] = g.p[x];
        for (int y = 1; y <= n; ++y) {
            if (!g.ancestors[x][y]) continue;
            sumO[x] += g.o[y];
            sumP[x] += g.p[y];
        }
    }
    int count = 0;
    for (int t = 1; t <= n; ++t) {
        count += slack[t];
        slack[t] = t - count;
    }

    for (int t = 1; t <= n; ++t) {
        int bound = t;
        while (bound < n && slack[bound]) ++bound;
        int chosen = 0;
        double first = 1e100, second = 1e100;
        for (int k = n; k; --k) {
            int x = g.topo[k];
            if (degree[x] < 0) continue;
            double own = double(g.o[x]) / (g.p[x] + 1e-9);
            priority[x] = inherit ? double(sumO[x]) / (sumP[x] + 1e-9)
                                  : own;
            if (inherit) {
                for (int y : g.out[x])
                    if (degree[y] >= 0)
                        priority[x] = min(priority[x], priority[y]);
            }
            if (degree[x] || g.lo[x] > t || g.hi[x] > bound) continue;
            if (priority[x] < first || (priority[x] == first && own < second)) {
                chosen = x;
                first = priority[x];
                second = own;
            }
        }
        a[t] = short(chosen);
        degree[chosen] = -1;
        for (int y : g.out[chosen]) --degree[y];
        for (int j = t + 1; j < g.hi[chosen]; ++j) --slack[j];
        if (inherit) {
            for (int x = 1; x <= n; ++x) {
                if (degree[x] >= 0 && g.ancestors[x][chosen]) {
                    sumO[x] -= g.o[chosen];
                    sumP[x] -= g.p[chosen];
                }
            }
        }
    }
    return evaluate(a, dir);
}

struct Tile {
    int start, length, first, last;
    int release, due, rank;
    i64 o, p;
    vector<int> out;
};

struct Label {
    Order order, degree, slack;
    int used;
    u64 hash;
    i64 cost;
    double arcs;
};

struct Extension {
    double key, arcs;
    i64 cost;
    int parent, index;

    /** 按完整费用势与连接势之和降序排列。 */
    bool operator<(const Extension &other) const {
        return key > other.key;
    }
};

struct Reassembly {
    Graph *g;
    Order a;
    Tile tile[N];
    int m;
    int owner[N], donorNext[N];
    double link[N][N], reserve[N];
    Label layers[2][WIDTH + 2];

    /** 从弱边、分散切口和连续切口群中选取本轮自由边界。 */
    void partition(const Solution &ref, const Solution &donor,
                   int dir, int generation, bool pure) {
        g = &graph[dir];
        a = orient(ref.a, dir);
        Order b = orient(donor.a, dir);
        for (int t = 1; t <= n + 1; ++t)
            donorNext[b[t - 1]] = b[t];

        bool cut[N]{};
        cut[n] = true;
        bool full = generation < 2 || n <= 36 ||
                    unit() < (pure ? 0.44 : 0.16);
        if (full) {
            fill(cut + 1, cut + n + 1, true);
        } else {
            int target = min(n - 1, int(30 + unit() * min(155, n)));
            if (unit() < 0.32) target = min(n - 1, n / 2 + target / 3);
            double alpha = max(1, ref.quality) * 0.000002;
            double bias = pure ? 0 : 0.2 + 1.2 * unit();
            double favor = 0.3 * unit();
            vector<pair<double, int>> ranks;
            ranks.reserve(n);
            for (int i = 1; i < n; ++i) {
                Edge e = g->edge[a[i]][a[i + 1]];
                double w = e.gain - alpha * e.risk;
                double key = unit() - bias * w / 100000.0;
                if (donorNext[a[i]] != a[i + 1]) key += favor;
                ranks.emplace_back(key, i);
            }
            sort(ranks.begin(), ranks.end(), greater<pair<double, int>>());
            int total = 0;
            int spread = unit() < 0.50 ? 1 : 2 + int(bits() % 9);
            for (auto [key, i] : ranks) {
                if (total >= target) break;
                int left = i - int(bits() % spread);
                for (int j = max(1, left); j < n && j < left + spread; ++j) {
                    if (!cut[j]) {
                        cut[j] = true;
                        ++total;
                    }
                }
                if (unit() < 0.35 && i > 1 && !cut[i - 1]) {
                    cut[i - 1] = true;
                    ++total;
                }
            }
        }

        m = 0;
        int start = 1;
        for (int i = 1; i <= n; ++i) {
            if (!cut[i]) continue;
            Tile &z = tile[++m];
            z.start = start;
            z.length = i - start + 1;
            z.first = a[start];
            z.last = a[i];
            z.release = 1;
            z.due = n;
            z.o = z.p = 0;
            z.out.clear();
            for (int j = start; j <= i; ++j) {
                int x = a[j];
                owner[x] = m;
                z.release = max(z.release, g->lo[x] - (j - start));
                z.due = min(z.due, g->hi[x] + i - j);
                z.o += g->o[x];
                z.p += g->p[x];
            }
            start = i + 1;
        }
    }

    /** 建立片段偏序，用截止期排序后的剩余容量初始化首标签。 */
    void initialize(const Solution &ref) {
        Label &s = layers[0][0];
        s.degree.fill(0);
        s.degree[0] = -1;
        s.order[0] = 0;
        s.used = 0;
        s.cost = ref.cost;
        s.hash = 0;
        s.arcs = 0;
        for (int x = 1; x <= n; ++x) {
            int u = owner[x];
            for (int y : g->out[x]) {
                int v = owner[y];
                if (u != v) tile[u].out.push_back(v);
            }
        }
        int byDue[N];
        for (int u = 1; u <= m; ++u) {
            auto &out = tile[u].out;
            sort(out.begin(), out.end());
            out.erase(unique(out.begin(), out.end()), out.end());
            for (int v : out) {
                ++s.degree[v];
                tile[v].release = max(tile[v].release,
                                      tile[u].release + tile[u].length);
            }
            s.order[u] = short(u);
            byDue[u] = u;
        }
        for (int u = m; u; --u)
            for (int v : tile[u].out)
                tile[u].due = min(tile[u].due, tile[v].due - tile[v].length);

        sort(byDue + 1, byDue + m + 1, [&](int x, int y) {
            return tile[x].due != tile[y].due ? tile[x].due < tile[y].due
                                              : x < y;
        });
        int used = 0;
        for (int k = 1; k <= m; ++k) {
            Tile &z = tile[byDue[k]];
            z.rank = k;
            used += z.length;
            s.slack[k] = short(z.due - used);
        }
    }

    /** 给未断开的参考边保留价值，端点归一化避免偏爱容易连接的任务。 */
    void priceLinks(int dir, double scale, int generation) {
        Graph &r = graph[dir ^ 1];
        double alpha = scale * 0.000002;
        double normalization = generation < 2 ? 0.85 : 0.45 + 0.65 * unit();
        double crossover = generation < 2 ? 0 : 17500 * unit() * unit();
        double retained = generation < 2 ? 0.04 : 0.72 + 0.28 * unit();
        double opening = 1500 + 23000 * unit();
        if (unit() < 0.18) opening *= 0.15;

        for (int i = 0; i <= m; ++i) {
            int x = i ? tile[i].last : 0;
            for (int j = 0; j <= m; ++j) {
                int y = j ? tile[j].first : 0;
                Edge e = g->edge[x][y];
                link[i][j] = e.gain - alpha * e.risk
                    - 0.5 * normalization * (g->port[x] + r.port[y])
                    + (donorNext[x] == y ? crossover : 0);
            }
        }

        double mean = 0;
        for (int i = 1; i < m; ++i) mean += link[i][i + 1];
        mean /= max(1, m - 1);
        for (int i = 1; i <= m; ++i) {
            double w = link[i][i == m ? 0 : i + 1];
            reserve[i] = retained * clamp(w - mean + opening, -35000.0, 75000.0);
        }
    }

    /** 执行一次片段抽取，精确更新偏序、工期、费用和截止容量。 */
    void extend(Label &d, const Label &s, const Extension &e, int t) {
        int x = s.order[e.index];
        const Tile &z = tile[x];
        size_t bytes = size_t(m + 2) * sizeof(short);
        memcpy(d.order.data(), s.order.data(), bytes);
        memcpy(d.degree.data(), s.degree.data(), bytes);
        memcpy(d.slack.data(), s.slack.data(), bytes);
        if (e.index > t)
            memmove(d.order.data() + t + 1, s.order.data() + t,
                    size_t(e.index - t) * sizeof(short));
        d.order[t] = short(x);
        d.degree[x] = -1;
        for (int y : z.out) --d.degree[y];
        for (int j = 1; j < z.rank; ++j) d.slack[j] -= short(z.length);
        d.slack[z.rank] = short(3 * N);
        d.used = s.used + z.length;
        d.hash = s.hash ^ setSalt[x];
        d.cost = e.cost;
        d.arcs = e.arcs;
    }

    /** 在变长片段集合上搜索，保留同集合同末片段的最优标签。 */
    Solution run(const Solution &ref, const Solution &donor, int dir,
                 bool pure, double price, int generation) {
        partition(ref, donor, dir, generation, pure);
        initialize(ref);
        int width = clamp(int((generation < 2 ? 20500.0 :
                               11000.0 + 17000.0 * unit()) / max(m, 22)),
                          18, WIDTH);
        if (m < 180 && generation >= 2)
            width = min(width, 42 + int(bits() % 94));

        double scale = max(1.0, 0.73 * max(ref.quality, best.quality)
                         + 0.27 * (totalQuality + 80000.0 * (n - 1)));
        double beta = price * scale / double(budget);
        double pairCost = max(1.0, 2.0 * (ref.cost - fixedCost)
                                      / max(1, n * (n - 1)));
        double jitter = pure ? pairCost * (0.12 + 8 * unit())
                             : (generation < 2 ? 0 : 11500 * unit() * unit());
        if (!pure) priceLinks(dir, scale, generation);

        Label *cur = layers[0], *next = layers[1];
        int count = 1;
        u64 referenceHash = 0;
        vector<Extension> pool;
        pool.reserve(6 * width + 4);

        for (int t = 1; t <= m; ++t) {
            if (expired()) return ref;
            pool.clear();
            double threshold = -1e100;
            Extension anchor{-1e100, 0, 0, -1, 0};
            double allowance = max<i64>(0, budget - ref.cost)
                             * (0.12 + 0.88 * t / m);

            for (int h = 0; h < count; ++h) {
                const Label &s = cur[h];
                int last = s.order[t - 1];
                short capacity[N];
                int remaining = N;
                for (int k = 1; k <= m; ++k) {
                    capacity[k] = short(remaining);
                    remaining = min(remaining, int(s.slack[k]));
                }

                i64 o = 0, p = 0;
                for (int i = t; i <= m; ++i) {
                    int x = s.order[i];
                    const Tile &z = tile[x];
                    if (!s.degree[x] && z.release <= s.used + 1 &&
                        s.used + z.length <= z.due &&
                        capacity[z.rank] >= z.length) {
                        i64 cost = s.cost + z.o * p - z.p * o;
                        double arc = s.arcs, key;
                        if (pure) {
                            key = double(ref.cost - cost);
                        } else {
                            arc += link[last][x];
                            if (s.degree[x - 1] >= 0) arc -= reserve[x - 1];
                            if (s.degree[x + 1] >= 0) arc -= reserve[x];
                            if (t == m) arc += link[x][0];
                            double delta = double(cost - ref.cost);
                            double extra = max(0.0, delta - allowance);
                            key = arc - beta * (delta + 2.8 * extra);
                        }
                        if (jitter > 0) key += jitter * unit();

                        if (x == t && s.hash == referenceHash && key > anchor.key)
                            anchor = {key, arc, cost, h, i};

                        if (key > threshold) {
                            pool.push_back({key, arc, cost, h, i});
                            if (int(pool.size()) >= 6 * width) {
                                auto at = pool.begin() + 2 * width;
                                nth_element(pool.begin(), at, pool.end());
                                threshold = at->key;
                                pool.resize(2 * width);
                            }
                        }
                    }
                    o += z.o;
                    p += z.p;
                }
            }

            if (pool.empty()) return ref;
            sort(pool.begin(), pool.end());
            u64 seen[2048]{};
            bool anchored = false;
            int made = 0;
            for (const Extension &e : pool) {
                const Label &s = cur[e.parent];
                int x = s.order[e.index];
                u64 key = (s.hash ^ endSalt[x]) | 1ULL;
                unsigned slot = unsigned(key >> 32) & 2047;
                while (seen[slot] && seen[slot] != key)
                    slot = (slot + 1) & 2047;
                if (seen[slot]) continue;
                seen[slot] = key;
                if (x == t && s.hash == referenceHash) anchored = true;
                extend(next[made++], s, e, t);
                if (made == width) break;
            }
            if (!anchored && anchor.parent >= 0)
                extend(next[made++], cur[anchor.parent], anchor, t);
            referenceHash ^= setSalt[t];
            count = made;
            swap(cur, next);
        }

        Solution result;
        double high = -1e100;
        for (int h = 0; h < count; ++h) {
            Order out{};
            int at = 1;
            for (int j = 1; j <= m; ++j) {
                const Tile &z = tile[cur[h].order[j]];
                for (int k = 0; k < z.length; ++k)
                    out[at++] = a[z.start + k];
            }
            Solution s = evaluate(out, dir);
            double key = pure ? -double(s.cost) :
                s.value - (2.5 * price + 1) *
                          max(0.0, double(s.cost - budget) / budget);
            if (key > high) {
                high = key;
                result = s;
            }
        }
        return result.cost == INF ? ref : result;
    }
};

Reassembly reassembly;

struct Move {
    double gain = 0;
    int i = 0, j = 0, k = 0, l = 0;
};

struct Patch {
    double gain;
    int l, r;
    Order source;
};

struct Surgery {
    Graph *g, *reverseGraph;
    Order a;
    int pos[N];
    i64 sumO[N], sumP[N];
    int left[N][ARM + 1], right[N][ARM + 1];
    int lc[N], rc[N], farthest[N];
    double old[N], penalty[N];
    int oldNext[N];
    double alpha, beta;
    i64 room;
    bool pure, limited;

    Patch patches[2 * N];
    int patchCount, priority[2 * N];

    short down[N][N], up[N][N];
    int rectangle[N][N];
    int choices[N][6], pairs[N][4];
    int path[10], jump[N], following[N];
    bool used[N];
    int depthLimit;

    /** 计算边的边际对数收益，扰动阶段仅降低指定旧边的价值。 */
    inline double weight(int x, int y) const {
        double w = 0;
        if (!pure) {
            Edge e = g->edge[x][y];
            w = e.gain - alpha * e.risk;
        }
        return w - (oldNext[x] == y ? penalty[x] : 0);
    }

    /** 计算切口 i 改接到切口 j 后继的边收益变化。 */
    inline double connect(int i, int j) const {
        return weight(a[i - 1], a[j]) - old[i];
    }

    /** 初始化当前排列的向量前缀、边权和精确预算余量。 */
    void setup(const Solution &s, int dir, bool onlyCost, double price,
               double density, double amplitude) {
        g = &graph[dir];
        reverseGraph = &graph[dir ^ 1];
        a = orient(s.a, dir);
        pure = onlyCost;
        limited = !pure && density == 0 && s.cost <= budget;
        room = budget - s.cost;
        alpha = max(1, s.quality) * 0.000002;
        beta = pure ? 1.0 : price * max(1, s.quality) / double(budget);
        patchCount = 0;
        sumO[1] = sumP[1] = 0;
        for (int t = 1; t <= n; ++t) {
            int x = a[t];
            pos[x] = t;
            sumO[t + 1] = sumO[t] + g->o[x];
            sumP[t + 1] = sumP[t] + g->p[x];
        }
        for (int t = 1; t <= n + 1; ++t) {
            int x = a[t - 1];
            oldNext[x] = a[t];
            penalty[x] = density && unit() < density ?
                         amplitude * (0.55 + unit()) : 0;
        }
        for (int t = 1; t <= n + 1; ++t)
            old[t] = weight(a[t - 1], a[t]);
    }

    /** 计算每个短片段可整体越过的最远切口，合并偏序和窗口限制。 */
    void bounds(int cap) {
        int previous[N]{}, next[N];
        fill(next, next + N, n + 1);
        fill(farthest, farthest + n + 2, 0);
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
            if (lc[j]) farthest[left[j][1]] = j;
        }
        for (int j = 1; j <= n; ++j)
            farthest[j] = max(farthest[j], farthest[j - 1]);

        for (int j = n + 1; j >= 1; --j) {
            for (int y : g->in[a[j]]) next[pos[y]] = j;
            int high = n + 1;
            rc[j] = 0;
            right[j][1] = j;
            for (int z = j - 1; z >= 1 && z >= j - cap; --z) {
                high = min(high, min(next[z], j + g->hi[a[z]] - z));
                if (high <= j) break;
                right[j][++rc[j]] = high;
            }
        }
    }

    /** 用两个区间向量的行列式计算 A,H,B 变成 B,H,A 的费用差。 */
    inline i64 area(int i, int j, int k, int l) const {
        return (sumO[l] - sumO[j]) * (sumP[k] - sumP[i])
             - (sumP[l] - sumP[j]) * (sumO[k] - sumO[i]);
    }

    /** 分别保留短距离和长距离的最佳可接受改动。 */
    inline void offer(Move *bestMove, int i, int j, int k, int l,
                      double edges, i64 dc) {
        double gain = edges - beta * dc;
        Move &q = bestMove[l - i > 12];
        if (gain > q.gain + 1e-7 && (!limited || dc <= room))
            q = {gain, i, j, k, l};
    }

    /** 向左拉动任务及其祖先，遇到截止期阻挡时扩展必须同行的集合。 */
    void closure(int end, Move *moves) {
        int root = a[end - 1];
        bitset<N> need = g->ancestors[root];
        int firstA = root, firstB = 0, lastB = 0;
        int count = 1, slack = end - 1 - g->lo[root];
        i64 o = g->o[root], p = g->p[root], dc = 0;
        double interior = 0;
        for (int i = end - 2; i >= 1 && slack > 0; --i) {
            int x = a[i];
            interior -= old[i + 1];
            if (need[x] || g->hi[x] - i < count) {
                interior += weight(x, firstA);
                firstA = x;
                need |= g->ancestors[x];
                o += g->o[x];
                p += g->p[x];
                ++count;
                slack = min(slack, i - g->lo[x]);
            } else {
                --slack;
                dc += o * g->p[x] - p * g->o[x];
                if (firstB) interior += weight(x, firstB);
                else lastB = x;
                firstB = x;
                double edges = interior + weight(a[i - 1], firstA)
                    + weight(root, firstB) + weight(lastB, a[end])
                    - old[i] - old[end];
                offer(moves, i, 0, 0, end, edges, dc);
            }
        }
    }

    /** 把区间交换或祖先分离转换为统一的位置置换。 */
    void save(const Move &v) {
        if (!v.i) return;
        Patch &q = patches[patchCount++];
        q.l = v.i;
        q.r = v.l;
        q.gain = v.gain;
        int at = v.i;
        if (v.j) {
            for (int z = v.k; z < v.l; ++z) q.source[at++] = short(z);
            for (int z = v.j; z < v.k; ++z) q.source[at++] = short(z);
            for (int z = v.i; z < v.j; ++z) q.source[at++] = short(z);
        } else {
            bitset<N> need;
            need.set(a[v.l - 1]);
            int count = 0;
            for (int z = v.l - 1; z >= v.i; --z) {
                int x = a[z];
                if (need[x] || g->hi[x] - z < count) {
                    need.set(x);
                    need |= g->ancestors[x];
                    ++count;
                }
            }
            for (int z = v.i; z < v.l; ++z)
                if (need[a[z]]) q.source[at++] = short(z);
            for (int z = v.i; z < v.l; ++z)
                if (!need[a[z]]) q.source[at++] = short(z);
        }
    }

    /** 在当前排列上重新校验各置换，允许区间交叠而不重复计算旧收益。 */
    bool commit(Solution &s, int dir) {
        if (!patchCount) return false;
        for (int i = 0; i < patchCount; ++i) priority[i] = i;
        sort(priority, priority + patchCount, [&](int x, int y) {
            return patches[x].gain > patches[y].gain;
        });

        Order out = a, tmp{};
        i64 available = room;
        int changed = 0;
        for (int z = 0; z < patchCount; ++z) {
            const Patch &q = patches[priority[z]];
            int l = q.l, r = q.r;
            if (out[l - 1] != a[l - 1] || out[r] != a[r] ||
                out[l] != a[l] || out[r - 1] != a[r - 1]) continue;

            bitset<N> seen;
            bool legal = true;
            i64 oldO = 0, newO = 0, dc = 0;
            double gain = 0;
            int prev = out[l - 1];
            for (int i = l; i < r; ++i) {
                int x = out[q.source[i]], y = out[i];
                if (g->lo[x] > i || g->hi[x] < i ||
                    (reverseGraph->ancestors[x] & seen).any()) {
                    legal = false;
                    break;
                }
                seen.set(x);
                tmp[i] = short(x);
                dc += newO * g->p[x] - oldO * g->p[y];
                newO += g->o[x];
                oldO += g->o[y];
                gain += weight(prev, x) - weight(out[i - 1], y);
                prev = x;
            }
            if (!legal || (limited && dc > available)) continue;
            gain += weight(prev, out[r]) - weight(out[r - 1], out[r]);
            if (gain - beta * dc <= 1e-7) continue;

            copy(tmp.begin() + l, tmp.begin() + r, out.begin() + l);
            available -= dc;
            ++changed;
        }
        if (!changed) return false;
        s = evaluate(out, dir);
        return true;
    }

    /** 枚举两个可为空的短臂和中间长段的交换，同时处理单点插入。 */
    bool transfers(Solution &s, int dir, int cap, bool onlyCost, double price,
                   double density = 0, double amplitude = 0) {
        setup(s, dir, onlyCost, price, density, amplitude);
        cap = min(cap, ARM);
        bounds(cap);

        for (int j = 1; j <= n + 1; ++j) {
            if ((j & 15) == 0 && expired()) return false;
            Move moves[2];
            if (cap > 1 && j >= 3 && !density) closure(j, moves);

            int rightLimit = right[j][1];
            int limit = max(rightLimit, farthest[j]);
            int gapLeft = n, gapRight = n;

            for (int k = j + 1; k <= limit; ++k) {
                int x = a[k - 1];
                gapLeft = min(gapLeft, k - 1 - g->lo[x]);
                gapRight = min(gapRight, g->hi[x] - k + 1);
                if (k > rightLimit && (!gapRight || k > farthest[j])) break;

                bool canA = k <= rightLimit;
                bool canB = left[k][1] <= j && lc[k] > 0;
                if (!canA && !canB) continue;

                if (cap == 1) {
                    if (canA && gapLeft) {
                        double delta = connect(j - 1, j) + connect(j, k)
                                     + connect(k, j - 1);
                        offer(moves, j - 1, j, k, k, delta,
                              area(j - 1, j, k, k));
                    }
                    if (canB && gapRight) {
                        double delta = connect(j, k) + connect(k, k + 1)
                                     + connect(k + 1, j);
                        offer(moves, j, j, k, k + 1, delta,
                              area(j, j, k, k + 1));
                    }
                    if (canA && canB && rightLimit > k &&
                        left[k][1] < j) {
                        double delta = connect(j - 1, k) + connect(k, j - 1)
                                     + connect(j, k + 1) + connect(k + 1, j);
                        offer(moves, j - 1, j, k, k + 1, delta,
                              area(j - 1, j, k, k + 1));
                    }
                    continue;
                }

                if (canB && gapRight) {
                    int high = min(lc[k], gapRight);
                    double first = connect(j, k);
                    for (int b = 1; b <= high && left[k][b] <= j; ++b) {
                        int l = k + b;
                        offer(moves, j, j, k, l,
                              first + connect(k, l) + connect(l, j),
                              area(j, j, k, l));
                    }
                }

                for (int d = 1; d <= rc[j]; ++d) {
                    int bound = right[j][d] - k;
                    if (bound < 0) break;
                    int i = j - d;
                    if (d <= gapLeft) {
                        offer(moves, i, j, k, k,
                              connect(i, j) + connect(j, k) + connect(k, i),
                              area(i, j, k, k));
                    }
                    if (!bound || !lc[k] || left[k][1] > i) continue;
                    int low = max(1, d - gapLeft);
                    int high = min({bound, lc[k], d + gapRight});
                    if (low > high) continue;
                    double first = connect(i, k) + connect(k, i);
                    for (int b = low; b <= high && left[k][b] <= i; ++b) {
                        int l = k + b;
                        offer(moves, i, j, k, l,
                              first + connect(j, l) + connect(l, j),
                              area(i, j, k, l));
                    }
                }
            }
            save(moves[0]);
            save(moves[1]);
        }
        return commit(s, dir);
    }

    /** 预处理任意连续片段的平移余量和偏序边二维前缀和。 */
    void intervalData() {
        fill(rectangle[1], rectangle[1] + n + 2, 0);
        for (int i = 1; i <= n; ++i) {
            int l = n, r = n;
            for (int j = i; j <= n; ++j) {
                l = min(l, j - g->lo[a[j]]);
                r = min(r, g->hi[a[j]] - j);
                down[i][j + 1] = short(l);
                up[i][j + 1] = short(r);
            }
            int row[N]{};
            for (int x : g->out[a[i]]) ++row[pos[x] + 1];
            int sum = 0;
            for (int j = 1; j <= n + 1; ++j) {
                sum += row[j];
                rectangle[i + 1][j] = rectangle[i][j] + sum;
            }
        }
    }

    /** 判断两个区间间是否存在禁止颠倒次序的先后约束。 */
    inline bool crosses(int x, int y, int l, int r) const {
        return rectangle[y][r] - rectangle[x][r]
             - rectangle[y][l] + rectangle[x][l] != 0;
    }

    /*
     对切口置换 jump，沿重接后的路径依次访问原连续片段。
     如提前抵达右端，说明存在子环。每接一段就计算其前缀输出量差，
     乘以该段单价和，故任意阶重接的全部点对费用都能精确求出。
    */

    /** 校验多切口重接的连通性、窗口、偏序和费用，并记录最佳方案。 */
    void inspect(int count, double delta, Patch &q) {
        if (delta < q.gain - 45000) return;
        int sorted[10];
        for (int i = 0; i < count; ++i) {
            int j = i;
            while (j && sorted[j - 1] > path[i]) {
                sorted[j] = sorted[j - 1];
                --j;
            }
            sorted[j] = path[i];
        }
        for (int i = 1; i < count; ++i)
            following[sorted[i - 1]] = sorted[i];

        int l = sorted[0], r = sorted[count - 1];
        int cursor = l, at = l;
        int begin[10], end[10];
        i64 prefix = sumO[l], dc = 0;
        for (int i = 0; i + 1 < count; ++i) {
            int x = jump[cursor];
            if (x == r) return;
            int y = following[x];
            int shift = at - x;
            if (shift < -down[x][y] || shift > up[x][y]) return;
            for (int j = 0; j < i; ++j)
                if (begin[j] > x && crosses(x, y, begin[j], end[j]))
                    return;
            begin[i] = x;
            end[i] = y;
            dc += (prefix - sumO[x]) * (sumP[y] - sumP[x]);
            prefix += sumO[y] - sumO[x];
            at += y - x;
            cursor = y;
        }
        if (jump[cursor] != r || at != r) return;
        if (limited && dc > room) return;
        double gain = delta - beta * dc;
        if (gain <= q.gain + 1e-7) return;

        q.gain = gain;
        q.l = l;
        q.r = r;
        at = l;
        for (int i = 0; i + 1 < count; ++i)
            for (int j = begin[i]; j < end[i]; ++j)
                q.source[at++] = short(j);
    }

    /** 维护按候选连接潜力排序的固定长度表。 */
    template<int K>
    static inline void insertTop(int (&ids)[K], double (&values)[K],
                                 int x, double value) {
        if (value <= values[K - 1]) return;
        int i = K - 1;
        while (i && value > values[i - 1]) {
            ids[i] = ids[i - 1];
            values[i] = values[i - 1];
            --i;
        }
        ids[i] = x;
        values[i] = value;
    }

    /** 在有向切口图中延伸简单环，闭合奇数阶环后验证完整路径。 */
    void walk(int root, int u, int depth, double gain, Patch &q) {
        if (depth >= 3 && (depth & 1) &&
            g->adjacent[a[u - 1]][a[root]]) {
            jump[u] = root;
            inspect(depth, gain + connect(u, root), q);
        }
        if (depth >= depthLimit) return;
        int branches = depth <= 2 ? 5 : (depth <= 4 ? 3 : 2);
        for (int j = 0; j < branches; ++j) {
            int v = choices[u][j];
            if (!v) break;
            if (used[v]) continue;
            double value = gain + connect(u, v);
            if (depth >= 3 && value < -90000) continue;
            used[v] = true;
            path[depth] = v;
            jump[u] = v;
            walk(root, v, depth + 1, value, q);
            used[v] = false;
        }
    }

    /** 联合搜索高阶交替环及相交双换位，允许远距离多个片段同步重接。 */
    bool reconnect(Solution &s, int dir, double price, bool deep) {
        setup(s, dir, false, price, 0, 0);
        intervalData();
        depthLimit = deep ? (n < 100 ? 9 : 7) : 5;
        double radius = 16 + unit() * min(115, n);
        double noise = 4500 * unit();
        double distanceWeight = 0.4 + 1.4 * unit();

        for (int i = 1; i <= n + 1; ++i) {
            double values[6], symmetric[4];
            fill(values, values + 6, -1e100);
            fill(symmetric, symmetric + 4, -1e100);
            fill(choices[i], choices[i] + 6, 0);
            fill(pairs[i], pairs[i] + 4, 0);

            for (int j = 1; j <= n + 1; ++j) {
                if (i == j || !g->adjacent[a[i - 1]][a[j]]) continue;
                double d = abs(i - j) / radius;
                double bias = distanceWeight * (3800 * d + 3200 * d * d);
                double score = connect(i, j) + 0.5 * (old[i] - old[j])
                             - bias + noise * unit();
                insertTop(choices[i], values, j, score);

                if (j > i + 1 && g->adjacent[a[j - 1]][a[i]]) {
                    double pairScore = connect(i, j) + connect(j, i)
                                     - 0.7 * bias + noise * unit();
                    insertTop(pairs[i], symmetric, j, pairScore);
                }
            }
        }

        for (int i = 1; i <= n + 1; ++i) {
            if ((i & 3) == 0 && expired()) return false;
            Patch &q = patches[patchCount];
            q.gain = 0;
            path[0] = i;
            used[i] = true;
            walk(i, i, 1, 0, q);
            used[i] = false;

            // 两个相交的换位恰好连接成一条完整路径。
            for (int u = 0; u < 4 && pairs[i][u]; ++u) {
                int k = pairs[i][u];
                double first = connect(i, k) + connect(k, i);
                for (int j = i + 1; j < k; ++j) {
                    for (int v = 0; v < 4 && pairs[j][v]; ++v) {
                        int l = pairs[j][v];
                        if (l <= k) continue;
                        double delta = first + connect(j, l) + connect(l, j);
                        if (delta < q.gain - 35000) continue;
                        path[0] = i;
                        path[1] = j;
                        path[2] = k;
                        path[3] = l;
                        jump[i] = k;
                        jump[k] = i;
                        jump[j] = l;
                        jump[l] = j;
                        inspect(4, delta, q);
                    }
                }
            }
            if (q.gain > 0) ++patchCount;
        }
        return commit(s, dir);
    }
};

Surgery surgery;

/** 逐步放开交换臂长度，超预算时递增费用权重直至完成费用修复。 */
void polish(Solution &s, bool onlyCost, bool deep, double price) {
    int dir = int(bits() & 1);
    int quiet = 0;
    int typical = mobility > 80000 ? 2 : (mobility > 18000 ? 3 : 5);
    int wide = min(ARM, 5 + 110000 / (mobility + 5000));
    int rounds = n >= 300 ? 23 : 33;
    double repair = max(1.8, price);
    int widePasses = 0;

    for (int iter = 0; iter < rounds && !expired(); ++iter) {
        bool over = s.cost > budget;
        bool pure = onlyCost || (over && repair >= 160);
        int cap = quiet == 0 ? 1 : (quiet <= 2 ? typical : wide);
        if (quiet >= 3) {
            if (!deep || widePasses >= 2) break;
            ++widePasses;
        }

        Solution before = s;
        bool changed = surgery.transfers(s, dir, cap, pure, over ? repair : 1.0);
        dir ^= 1;
        if (over && !pure) {
            if (s.cost > budget)
                repair *= changed && s.cost < before.cost ? 1.7 : 3.0;
            quiet = 0;
            continue;
        }
        if (changed && !pure && !over && s.value <= before.value + 1e-13) {
            s = before;
            changed = false;
        }
        quiet = changed ? 0 : quiet + 1;
        if (quiet >= (deep ? 5 : 3)) break;
    }
}

/** 对少量已有连接施加一次性惩罚，联合重排后恢复原始目标。 */
void diversify(Solution &s, bool pure, double price, int stagnant) {
    double typicalPair = max(1.0, 2.0 * (s.cost - fixedCost)
                                  / max(1, n * (n - 1)));
    double density = min(0.52, (2.0 + 5.0 * unit()) / n
                              + 0.006 + 0.055 * unit() * unit());
    if (stagnant > 8) density = min(0.62, density * 1.75);
    double amplitude = pure ? typicalPair * (4 + 65 * unit())
                            : 68000 + 130000 * unit();
    int rounds = 1 + int(unit() < 0.40) + int(stagnant > 12 && unit() < 0.5);
    for (int k = 0; k < rounds && !expired(); ++k) {
        int cap = k ? 2 : 1;
        bool changed = surgery.transfers(s, int(bits() & 1), cap, pure,
                                         price, density, amplitude);
        if (!changed) density = min(0.75, density * 2);
    }
}

struct Archive {
    static constexpr int K = 9;
    Solution member[K];
    int size = 0;

    /** 按有向邻接边差异维护多个精英排列，限制近重复解占用空间。 */
    void insert(const Solution &s, bool pure) {
        int next[N]{};
        for (int i = 1; i <= n + 1; ++i) next[s.a[i - 1]] = s.a[i];
        int near = -1, distance = n + 2, worst = 0;
        for (int i = 0; i < size; ++i) {
            int d = 0;
            for (int j = 1; j <= n + 1; ++j)
                d += next[member[i].a[j - 1]] != member[i].a[j];
            if (d < distance) {
                distance = d;
                near = i;
            }
            if (pure ? member[i].cost > member[worst].cost
                     : member[i].value < member[worst].value)
                worst = i;
        }
        if (near >= 0 && distance <= max(3, n / 15)) {
            if (pure ? s.cost < member[near].cost : s.value > member[near].value)
                member[near] = s;
        } else if (size < K) {
            member[size++] = s;
        } else if ((pure ? s.cost < member[worst].cost
                         : s.value > member[worst].value) || unit() < 0.10) {
            member[worst] = s;
        }
    }

    /** 随机选取一个精英作为重组供体。 */
    Solution sample(const Solution &fallback) const {
        return size ? member[bits() % size] : fallback;
    }
};

/** 协调费用构造、变长片段全局重组、切口环搜索和精英扰动。 */
void optimize() {
    seed(0, true);
    seed(1, true);
    seed(0, false);
    seed(1, false);
    if (n <= 1 || !mobility || expired()) return;

    Solution low = cheapest;
    polish(low, true, true, 1.0);
    if (expired()) return;

    Archive archive;
    int stagnant = 0;
    double price = 1.0;
    Solution trajectory = best.cost <= budget ? best : cheapest;

    for (int gen = 0; !expired(); ++gen) {
        bool pure = best.cost > budget;
        Solution champion = pure ? cheapest : best;
        Solution other = archive.sample(champion);
        double previousValue = best.value;
        i64 previousCost = cheapest.cost;

        bool global = gen < 2 || gen % 4 == 0 ||
                      (pure && gen % 2 == 0) || stagnant % 11 == 10;
        Solution s;
        if (global) {
            Solution ref = champion;
            if (gen < 2 || unit() < 0.19) ref = cheapest;
            else if (unit() < 0.33) ref = other;
            Solution donor = unit() < 0.56 ? champion : other;
            int dir = gen < 2 ? gen : int(bits() & 1);
            double searchPrice = gen < 2 ? 1.0 :
                max(0.48, price * (0.65 + 0.78 * unit()));
            s = reassembly.run(ref, donor, dir, pure, searchPrice, gen);
            if (!pure) {
                if (s.cost > budget) price = min(100.0, price * 1.46);
                else if (budget - s.cost > max<i64>(1, budget / 350))
                    price = max(1.0, price * 0.82);
                else price = max(1.0, price * 0.99);
            }
        } else if (!pure && (gen % 5 == 2 || stagnant % 8 == 7)) {
            s = unit() < 0.78 ? champion : other;
            bool changed = surgery.reconnect(s, int(bits() & 1), 1.0,
                                             gen % 3 != 0 || stagnant > 5);
            if (!changed && !expired())
                diversify(s, false, price, stagnant);
        } else {
            double pick = unit();
            s = pick < 0.56 ? champion : (pick < 0.82 ? other : trajectory);
            if (!pure && price > 1.08 && unit() < 0.24)
                surgery.transfers(s, int(bits() & 1), 2, false,
                                  price * (1.05 + unit()));
            diversify(s, pure, price, stagnant);
        }

        if (expired()) break;
        bool deep = gen == 1 || gen % 7 == 5 || stagnant % 13 == 12;
        polish(s, pure, deep, price);

        if (!pure && s.cost <= budget && !expired() &&
            (gen == 0 || gen == 1 ||
             (s.value > previousValue + 1e-9 && unit() < 0.32))) {
            if (surgery.reconnect(s, int(bits() & 1), 1.0, gen != 0))
                polish(s, false, false, price);
        }

        if (pure && best.cost <= budget) {
            archive.size = 0;
            trajectory = best;
            stagnant = 0;
            price = 1.0;
            continue;
        }
        if (pure || s.cost <= budget) {
            archive.insert(s, pure);
            if (pure ? s.cost <= trajectory.cost || unit() < 0.18
                     : s.value >= trajectory.value - 0.0015 || unit() < 0.12)
                trajectory = s;
        }
        bool improved = pure ? cheapest.cost < previousCost
                             : best.value > previousValue + 1e-11;
        stagnant = improved ? 0 : stagnant + 1;
        if (stagnant > 24 && unit() < 0.25) {
            trajectory = pure ? cheapest : best;
            stagnant = 5;
        }
    }
}

/** 从标准输入读取单例，输出保存的最佳排列。 */
int solve() {
    readInstance();
    optimize();
    const Solution &answer = best.cost <= budget ? best : cheapest;
    for (int i = 1; i <= n; ++i)
        printf("%d%c", int(answer.a[i]), i == n ? '\n' : ' ');
    return 0;
}
} // namespace weave

/** 启动单例求解器。 */
int main() {
    return weave::solve();
}