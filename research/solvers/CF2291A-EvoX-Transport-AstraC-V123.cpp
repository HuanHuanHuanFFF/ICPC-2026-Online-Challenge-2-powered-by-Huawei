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

namespace orbit {
using namespace std;
using I = long long;
using U = uint64_t;
using Clock = chrono::steady_clock;

const auto startup = Clock::now();
constexpr int N = 505;
constexpr int WIDTH = 448;
constexpr int ARM = 18;
constexpr int FAN = 10;
constexpr I INF = 1LL << 61;
using Order = array<short, N>;

/*
 将任务表示为二维向量 (输出量,输入单价)。交换两个有序集合时，
 全部跨集合费用的变化等于两个向量和的行列式。

 第一层搜索从排列两端同时确定任务。中间保留参考序的诱导子序列，
 用完整费用和未确定连接的保留价值评价状态。两端分别维护截止期
 容量，因此可以在任意深度切换搜索方向。

 第二层搜索建立片段输送网络。移动一个片段后，被替换的片段成为
 下一次输送的载荷。多次输送形成环，最后的载荷还可以落在空位
 附近的任意可行切口。每次扩展都用当前环内的真实区间向量更新
 费用，保留不同输送之间的二次交互项。这样可以联合改变多个
 相距很远的区间，越过单次交换无法改善的局面。
*/

int n, baseQuality, mobility;
I budget, baseCost;
U rngState = 0x98a73bc624fd51e9ULL;
U salt[N], endpoint[2][N];

/** 使用包含读入时间的统一截止时刻。 */
inline bool expired() {
    constexpr int ms = SEARCH_MS > 12 ? SEARCH_MS - 10 : SEARCH_MS;
    return Clock::now() - startup >= chrono::milliseconds(ms);
}

/** 生成可复现的随机位。 */
inline U bits() {
    rngState ^= rngState << 7;
    rngState ^= rngState >> 9;
    return rngState *= 0x9e3779b97f4a7c15ULL;
}

/** 生成半开单位区间内的实数。 */
inline double unit() {
    return (bits() >> 11) * 0x1.0p-53;
}

/** 从标准输入缓冲区读取一个字符。 */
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

/** 使用整数倍率准确读取至多三位小数。 */
I number(int scale = 1) {
    int c = getByte();
    while (c >= 0 && c <= 32) c = getByte();
    I x = 0;
    while (c >= '0' && c <= '9') {
        x = x * 10 + c - '0';
        c = getByte();
    }
    if (c == '.') {
        c = getByte();
        while (c >= '0' && c <= '9') {
            x = x * 10 + c - '0';
            scale /= 10;
            c = getByte();
        }
    }
    return x * scale;
}

struct Vec {
    I o, p;

    /** 合并两个任务集合的费用参数。 */
    inline Vec operator+(Vec b) const {
        return {o + b.o, p + b.p};
    }

    /** 由前缀向量求区间向量。 */
    inline Vec operator-(Vec b) const {
        return {o - b.o, p - b.p};
    }
};

/** 求交换两个向量所表示集合的有向费用差。 */
inline I det(Vec a, Vec b) {
    return a.o * b.p - a.p * b.o;
}

struct Edge {
    int gain, risk;
};

struct Graph {
    Vec v[N];
    Edge edge[N][N];
    vector<int> in[N], out[N];
    bitset<N> ancestors[N];
    int lo[N], hi[N], topo[N];
    double port[N];
};

Graph graph[2];

/** 计算拓扑序、祖先闭包及所有祖先释放期给出的位置下界。 */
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

/** 估计可行优质连接的平均价值，校正不同端点的连接难度。 */
void preparePorts(int dir) {
    Graph &g = graph[dir], &r = graph[dir ^ 1];
    double alpha = 0.000002 * (baseQuality + 80000.0 * (n - 1));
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
            g.port[x] = -35000;
            continue;
        }
        int k = min(12, max(1, int(sqrt(double(values.size())))));
        partial_sort(values.begin(), values.begin() + k, values.end(),
                     greater<double>());
        double sum = 0;
        for (int i = 0; i < k; ++i) sum += values[i];
        g.port[x] = sum / k;
    }
}

/** 读入并建立反向等价实例，反向时交换向量的两个坐标。 */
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
        baseCost += initial * g.v[x].p + q * g.v[x].o;
        r.v[x] = {g.v[x].p, g.v[x].o};
        salt[x] = bits();
        endpoint[0][x] = bits();
        endpoint[1][x] = bits();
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
    prepare(g);
    prepare(r);
    for (int x = 1; x <= n; ++x) {
        g.hi[x] = n + 1 - r.lo[x];
        r.hi[x] = n + 1 - g.lo[x];
        mobility += g.hi[x] - g.lo[x];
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

/** 将排列转至指定方向，保留首尾的虚拟任务。 */
inline Order orient(Order a, int dir) {
    if (dir) reverse(a.begin() + 1, a.begin() + n + 1);
    return a;
}

/** 精确计算完整目标，分别保存合法最高分和最低费用排列。 */
Solution evaluate(const Order &a, int dir = 0) {
    const Graph &g = graph[0];
    Solution s;
    s.a = orient(a, dir);
    s.cost = baseCost;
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
    s.value = (s.quality ? log(double(s.quality)) : -1e6)
              - double(s.cost) / budget - 0.000002 * s.risk;
    if (s.cost < cheapest.cost ||
        (s.cost == cheapest.cost && s.value > cheapest.value))
        cheapest = s;
    if (s.cost <= budget && s.value > best.value) best = s;
    return s;
}

/** 初始化截止期前缀内尚可容纳的额外任务数。 */
void initialSlack(Order &slack, const int *hi) {
    int counts[N]{};
    for (int x = 1; x <= n; ++x) ++counts[hi[x]];
    int used = 0;
    for (int i = 1; i <= n; ++i) {
        used += counts[i];
        slack[i] = short(i - used);
    }
}

/** 找到当前方向的第一个饱和截止期。 */
inline int tight(const Order &slack, int begin, int end) {
    while (begin < end && slack[begin] > 0) ++begin;
    return begin;
}

/*
 上下界已沿偏序严格传播。区间匹配中若存在倒置的先后对，
 交换两任务仍满足窗口。反复交换可得到拓扑可行排列。
 删除首位置时，只有包含首位置的容量约束可能变紧，因此
 选择截止期不超过第一个饱和切口的可用任务即可维持可扩展性。
*/

/** 按剩余祖先闭包的费用密度传播优先级，构造可行初始排列。 */
Solution densitySeed(int dir, bool inherited) {
    Graph &g = graph[dir];
    Order a{}, degree{}, slack{};
    Vec sum[N]{};
    double priority[N]{};
    initialSlack(slack, g.hi);
    for (int x = 1; x <= n; ++x) {
        degree[x] = short(g.in[x].size());
        sum[x] = g.v[x];
        if (inherited)
            for (int y = 1; y <= n; ++y)
                if (g.ancestors[x][y]) sum[x] = sum[x] + g.v[y];
    }
    for (int t = 1; t <= n; ++t) {
        int bound = tight(slack, t, n);
        int chosen = 0;
        double first = 1e100, second = 1e100;
        for (int k = n; k; --k) {
            int x = g.topo[k];
            if (degree[x] < 0) continue;
            double own = double(g.v[x].o) / (g.v[x].p + 1e-10);
            priority[x] = double(sum[x].o) / (sum[x].p + 1e-10);
            if (inherited)
                for (int y : g.out[x])
                    if (degree[y] >= 0)
                        priority[x] = min(priority[x], priority[y]);
            if (degree[x] || g.lo[x] > t || g.hi[x] > bound) continue;
            if (priority[x] < first ||
                (priority[x] == first && own < second)) {
                first = priority[x];
                second = own;
                chosen = x;
            }
        }
        a[t] = short(chosen);
        degree[chosen] = -1;
        for (int y : g.out[chosen]) --degree[y];
        for (int j = t + 1; j < g.hi[chosen]; ++j) --slack[j];
        if (inherited)
            for (int x = 1; x <= n; ++x)
                if (degree[x] >= 0 && g.ancestors[x][chosen])
                    sum[x] = sum[x] - g.v[chosen];
    }
    return evaluate(a, dir);
}

struct Label {
    Order a, degree[2], slack[2];
    I cost;
    double arcs;
    U hash;
};

struct Extension {
    double key, arcs;
    I cost;
    int parent, index;

    /** 优先保留联合势函数较大的扩展。 */
    bool operator<(const Extension &b) const {
        return key > b.key;
    }
};

struct Link {
    double reward, reserve;
};

struct ExteriorSearch {
    Label layer[2][WIDTH + 2];
    Link link[2][N][N];
    int lo[2][N], hi[2][N];
    bool anchor[N];

    /** 随机保留部分任务的相对顺序，并沿新增偏序传播窗口。 */
    void domain(const Order &a, int generation, bool pure) {
        double ratio = 0;
        int radius = n;
        if (generation >= 3 && !pure) {
            if (unit() < 0.73) ratio = 0.18 + 0.68 * unit();
            if (unit() < 0.42)
                radius = min(n, 5 + int(unit() * unit() * n));
        }
        for (int t = 1; t <= n; ++t) {
            int x = a[t];
            anchor[x] = ratio > 0 && unit() < ratio;
            int span = anchor[x] ? radius : n;
            lo[0][x] = max(graph[0].lo[x], t - span);
            lo[1][x] = max(graph[1].lo[x], n + 1 - t - span);
        }
        for (int d = 0; d < 2; ++d) {
            int previous = 0;
            for (int t = 1; t <= n; ++t) {
                int x = a[d ? n + 1 - t : t];
                for (int y : graph[d].in[x])
                    lo[d][x] = max(lo[d][x], lo[d][y] + 1);
                if (anchor[x]) {
                    if (previous)
                        lo[d][x] = max(lo[d][x], lo[d][previous] + 1);
                    previous = x;
                }
                hi[d ^ 1][x] = n + 1 - lo[d][x];
            }
        }
    }

    /** 建立确定边收益与剩余边保留势，允许精英排列提供连接偏好。 */
    void prices(const Solution &donor, double scale, int generation) {
        int next[N]{};
        for (int i = 1; i <= n + 1; ++i)
            next[donor.a[i - 1]] = donor.a[i];
        double keep = generation < 2 ? 0.055 :
                      (generation == 2 ? 0.30 : 0.24 + 0.76 * unit());
        double opening = 4000 + 32000 * unit();
        double bonus = generation < 3 ? 0 : 20500 * unit() * unit();
        double normalize = generation < 3 ? 1.0 : 0.55 + 0.65 * unit();
        for (int x = 0; x <= n; ++x) {
            for (int y = 0; y <= n; ++y) {
                Edge e = graph[0].edge[x][y];
                double w = e.gain - 0.000002 * scale * e.risk
                         - 0.5 * normalize *
                           (graph[0].port[x] + graph[1].port[y]);
                if (next[x] == y) w += bonus;
                double saved = keep * max(-opening, w);
                link[0][x][y] = link[1][y][x] = {w, saved};
            }
        }
    }

    /** 从未确定区间抽取一个任务，同时更新两端共享的剩余集合。 */
    void extend(Label &b, const Label &a, const Extension &e,
                int dir, int pos, int t, int end) {
        int x = a.a[e.index];
        size_t bytes = size_t(n + 2) * sizeof(short);
        memcpy(b.a.data(), a.a.data(), bytes);
        for (int d = 0; d < 2; ++d) {
            memcpy(b.degree[d].data(), a.degree[d].data(), bytes);
            memcpy(b.slack[d].data(), a.slack[d].data(), bytes);
        }
        if (!dir && e.index > pos)
            memmove(b.a.data() + pos + 1, a.a.data() + pos,
                    size_t(e.index - pos) * sizeof(short));
        if (dir && e.index < pos)
            memmove(b.a.data() + e.index, a.a.data() + e.index + 1,
                    size_t(pos - e.index) * sizeof(short));
        b.a[pos] = short(x);
        for (int y : graph[dir].out[x]) --b.degree[dir][y];
        int stop = min(end, hi[dir][x]);
        for (int j = t + 1; j < stop; ++j) --b.slack[dir][j];
        b.hash = a.hash ^ salt[x];
        b.cost = e.cost;
        b.arcs = e.arcs;
    }

    /** 检验中间参考子序列能否直接补全两端，提前保存优质完整解。 */
    void complete(const Label &s, int l, int r) {
        if (s.cost > budget && s.cost >= cheapest.cost) return;
        for (int i = l; i <= r; ++i) {
            int x = s.a[i];
            if (graph[0].lo[x] > i || graph[0].hi[x] < i) return;
        }
        evaluate(s.a);
    }

    /** 在双端偏序理想格上保留不同剩余集合和边界任务的优质标签。 */
    Solution run(const Solution &ref, const Solution &donor, int generation,
                 bool pure, double price) {
        domain(ref.a, generation, pure);
        double scale = max(1.0, 0.68 * max(ref.quality, best.quality)
                         + 0.32 * (baseQuality + 81000.0 * (n - 1)));
        if (!pure) prices(donor, scale, generation);
        int width = clamp(int((generation < 3 ? 25500.0 :
                               8500.0 + 17000.0 * unit()) / n), 15, WIDTH);
        double beta = price * scale / double(budget);
        double meanPair = max(1.0, 2.0 * (ref.cost - baseCost)
                                  / max(1, n * (n - 1)));
        double jitter = pure ? meanPair * (0.15 + 5.5 * unit()) :
                        (generation < 3 ? 0 : 11500 * unit() * unit());

        Label *cur = layer[0], *next = layer[1];
        cur[0].a = ref.a;
        cur[0].hash = 0;
        cur[0].cost = ref.cost;
        cur[0].arcs = 0;
        for (int d = 0; d < 2; ++d) {
            initialSlack(cur[0].slack[d], hi[d]);
            for (int x = 1; x <= n; ++x)
                cur[0].degree[d][x] = short(graph[d].in[x].size());
        }

        int l = 1, r = n, count = 1;
        int dir = generation < 2 ? generation : int(bits() & 1);
        int burst = generation < 2 ? n : 2 + int(bits() % 13);
        bool alternating = generation == 2 || unit() < 0.66;
        U referenceHash = 0;
        vector<Extension> pool;
        pool.reserve(6 * width + 8);

        for (int depth = 1; depth <= n; ++depth) {
            if (expired()) return ref;
            if (!burst && alternating) {
                dir ^= 1;
                burst = 1 + int(bits() % max(3, min(n / 5, 25)));
            }
            --burst;
            int step = dir ? -1 : 1;
            int pos = dir ? r : l;
            int t = dir ? n + 1 - r : l;
            int end = dir ? n + 1 - l : r;
            Graph &g = graph[dir];
            referenceHash ^= salt[ref.a[pos]];
            double allowance = max<I>(0, budget - ref.cost)
                             * (0.06 + 0.94 * depth / n);
            double threshold = -1e100;
            Extension safe{-1e100, 0, 0, -1, 0};
            pool.clear();

            for (int h = 0; h < count; ++h) {
                const Label &s = cur[h];
                int bound = tight(s.slack[dir], t, end);
                int u = s.a[pos - step], first = s.a[pos];
                Vec crossed{0, 0};
                bool seenAnchor = false;
                for (int z = 0, i = pos; z <= r - l; ++z, i += step) {
                    int x = s.a[i];
                    bool allowed = !anchor[x] || !seenAnchor;
                    seenAnchor |= anchor[x];
                    if (allowed && !s.degree[dir][x] &&
                        lo[dir][x] <= t &&
                        (bound == end || hi[dir][x] <= bound)) {
                        I c = s.cost + det(g.v[x], crossed);
                        double arc = s.arcs;
                        double key;
                        if (pure) {
                            key = double(ref.cost - c);
                        } else {
                            arc += link[dir][u][x].reward
                                 - link[dir][u][first].reserve;
                            if (i != pos) {
                                int p = s.a[i - step], q = s.a[i + step];
                                arc += link[dir][x][first].reserve
                                     + link[dir][p][q].reserve
                                     - link[dir][p][x].reserve
                                     - link[dir][x][q].reserve;
                            }
                            if (l == r) {
                                int q = s.a[i + step];
                                arc += link[dir][x][q].reward
                                     - link[dir][x][q].reserve;
                            }
                            double delta = double(c - ref.cost);
                            key = arc - beta *
                                  (delta + 2.9 * max(0.0, delta - allowance));
                        }
                        if (jitter > 0) key += jitter * unit();
                        if ((s.hash ^ salt[x]) == referenceHash &&
                            key > safe.key)
                            safe = {key, arc, c, h, i};
                        if (key > threshold) {
                            pool.push_back({key, arc, c, h, i});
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
            if (pool.empty()) return ref;
            sort(pool.begin(), pool.end());
            U seen[2048]{};
            int made = 0;
            bool anchored = false;
            for (const Extension &e : pool) {
                const Label &p = cur[e.parent];
                int x = p.a[e.index];
                U hash = p.hash ^ salt[x];
                U key = hash;
                if (!pure) {
                    key ^= endpoint[dir][x];
                    key ^= endpoint[dir ^ 1][p.a[dir ? l - 1 : r + 1]];
                }
                key |= 1ULL;
                unsigned slot = unsigned(key >> 32) & 2047;
                while (seen[slot] && seen[slot] != key)
                    slot = (slot + 1) & 2047;
                if (seen[slot]) continue;
                seen[slot] = key;
                anchored |= hash == referenceHash;
                extend(next[made++], p, e, dir, pos, t, end);
                if (made == width) break;
            }
            if (!anchored && safe.parent >= 0)
                extend(next[made++], cur[safe.parent], safe, dir, pos, t, end);
            count = made;
            swap(cur, next);
            if (dir) --r;
            else ++l;
            if ((depth & 15) == 0 && l <= r) complete(cur[0], l, r);
        }

        Solution result;
        double high = -1e100;
        for (int i = 0; i < count; ++i) {
            Solution s = evaluate(cur[i].a);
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

ExteriorSearch exterior;

struct Edit {
    double gain;
    int l, r;
    Order src;
};

struct Move {
    double gain = 0;
    int i = 0, j = 0, k = 0, l = 0;
};

struct Choice {
    double rank;
    int destination;
};

struct Network {
    Graph *g, *reverseGraph;
    Order a;
    int direction, pos[N], originalNext[N];
    Vec prefix[N];
    double old[N], penalty[N], alpha, beta;
    I room;
    bool pure, limited, shaking;

    Edit edits[2 * N];
    int editCount, priority[2 * N];

    int lb[N][ARM + 1], rb[N][ARM + 1];
    int lc[N], rc[N], reach[N];

    // 输送网络的片段、直接替换收益和两侧最优落点。
    int len, slots, span;
    Vec block[N];
    bitset<N> before[N];
    int low[N], high[N];
    double border[N], seal[N];
    double direct[N][N], insertion[N][N];
    short landingL[N][N], landingR[N][N];
    Choice top[N][FAN];
    int topSize[N];

    int path[10], savedPath[10];
    int depthLimit, savedDepth, savedAt;
    double savedGain, lossLimit;

    /** 合并邻接收益和风险，得到对数目标的边际收益。 */
    inline double weight(int x, int y) const {
        if (pure) return 0;
        Edge e = g->edge[x][y];
        return e.gain - alpha * e.risk;
    }

    /** 计算扰动阶段实际使用的有向边价值。 */
    inline double effective(int x, int y) const {
        return weight(x, y) -
               (shaking && originalNext[x] == y ? penalty[x] : 0);
    }

    /** 初始化前缀向量、当前位置、预算余量和可选的旧边惩罚。 */
    void setup(const Solution &s, int dir, bool onlyCost, double price,
               double density, double amplitude) {
        direction = dir;
        g = &graph[dir];
        reverseGraph = &graph[dir ^ 1];
        a = orient(s.a, dir);
        pure = onlyCost;
        shaking = density > 0;
        room = budget - s.cost;
        limited = !pure && !shaking && room >= 0;
        alpha = 0.000002 * max(1, s.quality);
        beta = pure ? 1.0 : price * max(1, s.quality) / double(budget);
        editCount = 0;
        prefix[1] = {0, 0};
        for (int i = 1; i <= n; ++i) {
            pos[a[i]] = i;
            prefix[i + 1] = prefix[i] + g->v[a[i]];
        }
        for (int i = 1; i <= n + 1; ++i) {
            int x = a[i - 1];
            originalNext[x] = a[i];
            penalty[x] = shaking && unit() < density ?
                         amplitude * (0.55 + unit()) : 0;
            old[i] = weight(x, a[i]) - penalty[x];
        }
    }

    /** 将候选置换按收益排序，逐个重新核算交叠区间的实际变化。 */
    bool commit(Solution &s) {
        if (!editCount) return false;
        for (int i = 0; i < editCount; ++i) priority[i] = i;
        sort(priority, priority + editCount, [&](int x, int y) {
            return edits[x].gain > edits[y].gain;
        });
        Order out = a, tmp{};
        I available = room;
        int changed = 0;
        int maxChanges = shaking ? 2 + int(bits() % 7) : n;

        for (int h = 0; h < editCount && changed < maxChanges; ++h) {
            const Edit &e = edits[priority[h]];
            int l = e.l, r = e.r;
            if (out[l - 1] != a[l - 1] || out[r] != a[r] ||
                out[l] != a[l] || out[r - 1] != a[r - 1]) continue;

            bitset<N> seen;
            bool legal = true;
            I oldO = 0, newO = 0, dc = 0;
            double change = 0;
            int previous = out[l - 1];
            for (int i = l; i < r; ++i) {
                int x = out[e.src[i]], y = out[i];
                if (g->lo[x] > i || g->hi[x] < i ||
                    (reverseGraph->ancestors[x] & seen).any()) {
                    legal = false;
                    break;
                }
                seen.set(x);
                tmp[i] = short(x);
                dc += newO * g->v[x].p - oldO * g->v[y].p;
                newO += g->v[x].o;
                oldO += g->v[y].o;
                change += effective(previous, x) - effective(out[i - 1], y);
                previous = x;
            }
            if (!legal || (limited && dc > available)) continue;
            change += effective(previous, out[r])
                    - effective(out[r - 1], out[r]);
            if (change - beta * dc <= 1e-7) continue;
            copy(tmp.begin() + l, tmp.begin() + r, out.begin() + l);
            available -= dc;
            ++changed;
        }

        if (!changed) return false;
        Solution next = evaluate(out, direction);
        if (limited && next.value <= s.value + 1e-13) return false;
        s = next;
        return true;
    }

    /** 求短片段可整体越过的最远切口，合并窗口与直接先后限制。 */
    void bounds(int cap) {
        int previous[N]{}, following[N];
        fill(following, following + N, n + 1);
        fill(reach, reach + n + 2, 0);
        for (int j = 1; j <= n + 1; ++j) {
            for (int y : g->out[a[j - 1]]) previous[pos[y]] = j - 1;
            int lower = 1;
            lc[j] = 0;
            lb[j][1] = j;
            for (int z = j; z <= n && z < j + cap; ++z) {
                lower = max(lower, max(previous[z] + 1,
                                       j + g->lo[a[z]] - z));
                if (lower >= j) break;
                lb[j][++lc[j]] = lower;
            }
            if (lc[j]) reach[lb[j][1]] = j;
        }
        for (int j = 1; j <= n; ++j)
            reach[j] = max(reach[j], reach[j - 1]);

        for (int j = n + 1; j >= 1; --j) {
            for (int y : g->in[a[j]]) following[pos[y]] = j;
            int upper = n + 1;
            rc[j] = 0;
            rb[j][1] = j;
            for (int z = j - 1; z >= 1 && z >= j - cap; --z) {
                upper = min(upper, min(following[z],
                                       j + g->hi[a[z]] - z));
                if (upper <= j) break;
                rb[j][++rc[j]] = upper;
            }
        }
    }

    /** 计算将切口 i 的前驱接至切口 j 后继的收益变化。 */
    inline double connect(int i, int j) const {
        return weight(a[i - 1], a[j]) - old[i];
    }

    /** 对 A,H,B 变为 B,H,A 的重排计算准确点对费用差。 */
    inline I displacement(int i, int j, int k, int l) const {
        return det(prefix[l] - prefix[j], prefix[k] - prefix[i]);
    }

    /** 在近距离和远距离两类中分别保留最佳候选。 */
    inline void offer(Move *moves, int i, int j, int k, int l,
                      double arcs, I dc) {
        double value = arcs - beta * dc;
        Move &m = moves[l - i > 11];
        if (value > m.gain + 1e-7 && (!limited || dc <= room))
            m = {value, i, j, k, l};
    }

    /** 向前抽取任务及必要祖先，遇到截止期阻挡时扩大同行集合。 */
    void closure(int end, Move *moves) {
        int root = a[end - 1];
        bitset<N> need = g->ancestors[root];
        int firstA = root, firstB = 0, lastB = 0;
        int count = 1, slack = end - 1 - g->lo[root];
        Vec selected = g->v[root];
        I dc = 0;
        double inside = 0;
        for (int i = end - 2; i >= 1 && slack > 0; --i) {
            int x = a[i];
            inside -= old[i + 1];
            if (need[x] || g->hi[x] - i < count) {
                inside += weight(x, firstA);
                firstA = x;
                need |= g->ancestors[x];
                selected = selected + g->v[x];
                ++count;
                slack = min(slack, i - g->lo[x]);
            } else {
                --slack;
                dc += det(selected, g->v[x]);
                if (firstB) inside += weight(x, firstB);
                else lastB = x;
                firstB = x;
                double edges = inside + weight(a[i - 1], firstA)
                             + weight(root, firstB) + weight(lastB, a[end])
                             - old[i] - old[end];
                offer(moves, i, 0, 0, end, edges, dc);
            }
        }
    }

    /** 将换段或祖先闭包分离转换为统一的区间位置置换。 */
    void saveMove(const Move &v) {
        if (!v.i) return;
        Edit &e = edits[editCount++];
        e.gain = v.gain;
        e.l = v.i;
        e.r = v.l;
        int at = v.i;
        if (v.j) {
            for (int z = v.k; z < v.l; ++z) e.src[at++] = short(z);
            for (int z = v.j; z < v.k; ++z) e.src[at++] = short(z);
            for (int z = v.i; z < v.j; ++z) e.src[at++] = short(z);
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
                if (need[a[z]]) e.src[at++] = short(z);
            for (int z = v.i; z < v.l; ++z)
                if (!need[a[z]]) e.src[at++] = short(z);
        }
    }

    /** 枚举两侧短片段与任意长度中段的交换，允许一侧为空。 */
    bool exchange(Solution &s, int dir, int cap, bool onlyCost, double price,
                  double density = 0, double amplitude = 0) {
        setup(s, dir, onlyCost, price, density, amplitude);
        cap = min(cap, ARM);
        bounds(cap);
        for (int j = 1; j <= n + 1; ++j) {
            if ((j & 15) == 0 && expired()) return false;
            Move moves[2];
            if (cap > 1 && j >= 3 && !shaking) closure(j, moves);
            int rightLimit = rb[j][1];
            int limit = max(rightLimit, reach[j]);
            int gapLeft = n, gapRight = n;

            for (int k = j + 1; k <= limit; ++k) {
                int x = a[k - 1];
                gapLeft = min(gapLeft, k - 1 - g->lo[x]);
                gapRight = min(gapRight, g->hi[x] - k + 1);
                if (k > rightLimit && (!gapRight || k > reach[j])) break;

                bool canA = k <= rightLimit;
                bool canB = lc[k] && lb[k][1] <= j;
                if (!canA && !canB) continue;

                if (cap == 1) {
                    if (canA && gapLeft)
                        offer(moves, j - 1, j, k, k,
                              connect(j - 1, j) + connect(j, k)
                              + connect(k, j - 1),
                              displacement(j - 1, j, k, k));
                    if (canB && gapRight)
                        offer(moves, j, j, k, k + 1,
                              connect(j, k) + connect(k, k + 1)
                              + connect(k + 1, j),
                              displacement(j, j, k, k + 1));
                    if (canA && canB && rightLimit > k && lb[k][1] < j)
                        offer(moves, j - 1, j, k, k + 1,
                              connect(j - 1, k) + connect(k, j - 1)
                              + connect(j, k + 1) + connect(k + 1, j),
                              displacement(j - 1, j, k, k + 1));
                    continue;
                }

                if (canB && gapRight) {
                    double first = connect(j, k);
                    int highB = min(lc[k], gapRight);
                    for (int b = 1; b <= highB && lb[k][b] <= j; ++b) {
                        int l = k + b;
                        offer(moves, j, j, k, l,
                              first + connect(k, l) + connect(l, j),
                              displacement(j, j, k, l));
                    }
                }

                for (int d = 1; d <= rc[j]; ++d) {
                    int bound = rb[j][d] - k;
                    if (bound < 0) break;
                    int i = j - d;
                    if (d <= gapLeft)
                        offer(moves, i, j, k, k,
                              connect(i, j) + connect(j, k) + connect(k, i),
                              displacement(i, j, k, k));
                    if (!bound || !lc[k] || lb[k][1] > i) continue;
                    int lowB = max(1, d - gapLeft);
                    int highB = min({bound, lc[k], d + gapRight});
                    if (lowB > highB) continue;
                    double first = connect(i, k) + connect(k, i);
                    for (int b = lowB; b <= highB && lb[k][b] <= i; ++b) {
                        int l = k + b;
                        offer(moves, i, j, k, l,
                              first + connect(j, l) + connect(l, j),
                              displacement(i, j, k, l));
                    }
                }
            }
            saveMove(moves[0]);
            saveMove(moves[1]);
        }
        return commit(s);
    }

    /** 维护每个输送源的固定长度优先连接表。 */
    inline void addChoice(int i, int j, double rank) {
        int &size = topSize[i];
        if (size == FAN && rank <= top[i][FAN - 1].rank) return;
        int at = min(size, FAN - 1);
        while (at && rank > top[i][at - 1].rank) {
            top[i][at] = top[i][at - 1];
            --at;
        }
        top[i][at] = {rank, j};
        if (size < FAN) ++size;
    }

    /*
     令 M_i 为片段 i 的向量中点。将 i 输送到 j 时，
     det(M_j-M_i,V_i) 是费用的一阶变化。
     该项仅用于筛选候选，环内扩展使用精确行列式。
     空位两侧的最优落点可由插入收益减去前缀面积做两次扫描得到。
    */

    /** 为一个源片段建立直接替换弧和带平移的闭环落点。 */
    void buildRow(int i, double noise) {
        int earliest = 1, latest = slots;
        int pred = 1, succ = n + 1;
        before[i].reset();
        for (int z = i; z < i + len; ++z) {
            int x = a[z];
            earliest = max(earliest, i + g->lo[x] - z);
            latest = min(latest, i + g->hi[x] - z);
            before[i] |= g->ancestors[x];
            for (int y : g->in[x])
                if (pos[y] < i) pred = max(pred, pos[y] + 1);
            for (int y : g->out[x])
                if (pos[y] >= i + len) succ = min(succ, pos[y]);
        }
        low[i] = max(earliest, pred - len);
        high[i] = min(latest, succ);
        topSize[i] = 0;
        int first = a[i], last = a[i + len - 1];

        for (int j = low[i]; j <= high[i]; ++j) {
            if (abs(j - i) <= len) continue;
            double arcs = weight(a[j - 1], first)
                        + weight(last, a[j + len]) - border[j];
            direct[i][j] = arcs;
            double area = double(det(prefix[j] - prefix[i], block[i]))
                        + 0.5 * det(block[j], block[i]);
            double rank = arcs + 0.5 * (border[j] - border[i])
                        - beta * area;
            if (noise) rank += noise * (unit() - 0.5);
            addChoice(i, j, rank);
        }

        for (int t = max(pred, earliest); t <= min(succ, latest + len); ++t)
            insertion[i][t] = weight(a[t - 1], first) + weight(last, a[t])
                            - old[t];

        int start = max(1, low[i] - span);
        int finish = min(slots, high[i] + span);
        int bestK = 0;
        double peak = -1e100;
        for (int j = start; j <= finish; ++j) {
            int k = j - 1;
            if (j == start || abs(j - i) <= len ||
                g->hi[a[k]] - k < len) {
                bestK = 0;
                peak = -1e100;
            } else if (k >= earliest && k <= latest &&
                       k >= pred && k <= succ && abs(k - i) > len) {
                double v = insertion[i][k]
                         - beta * det(prefix[k] - prefix[i], block[i]);
                if (v > peak) {
                    peak = v;
                    bestK = k;
                }
            }
            landingL[i][j] = short(bestK);
        }
        bestK = 0;
        peak = -1e100;
        for (int j = finish; j >= start; --j) {
            int k = j + 1, t = k + len;
            if (j == finish || abs(j - i) <= len ||
                g->lo[a[j + len]] > j) {
                bestK = 0;
                peak = -1e100;
            } else if (k >= earliest && k <= latest &&
                       t >= pred && t <= succ && abs(k - i) > len) {
                double v = insertion[i][t]
                         - beta * det(prefix[t] - prefix[i], block[i]);
                if (v > peak) {
                    peak = v;
                    bestK = k;
                }
            }
            landingR[i][j] = short(bestK);
        }
    }

    /** 检查同时移动的片段之间是否产生新的偏序倒置。 */
    bool orderedCycle(int count, int at) const {
        for (int i = 0; i < count; ++i) {
            int x = path[i ? i - 1 : count - 1];
            int px = i ? path[i] : at;
            for (int j = 0; j < count; ++j) {
                int py = j ? path[j] : at;
                if (py <= px) continue;
                int y = path[j ? j - 1 : count - 1];
                for (int z = y; z < y + len; ++z)
                    if (before[x][a[z]]) return false;
            }
        }
        return true;
    }

    /** 核算闭合输送环的联合收益，保存当前起点的最佳完整环。 */
    inline void considerCycle(int count, int at, double arcs, I dc) {
        if (limited && dc > room) return;
        double gain = arcs - beta * dc;
        if (gain <= savedGain + 1e-7 || !orderedCycle(count, at)) return;
        savedGain = gain;
        savedDepth = count;
        savedAt = at;
        copy(path, path + count, savedPath);
    }

    /** 尝试直接填补空位或在空位两侧平移剩余任务后落下最后的载荷。 */
    inline void closeCycle(int count, int left, int right,
                           double arcs, I dc) {
        int root = path[0], u = path[count - 1];
        if (root < low[u] - span || root > high[u] + span) return;
        if (root >= low[u] && root <= high[u])
            considerCycle(count, root, arcs + direct[u][root], dc);

        int k = landingL[u][root];
        if (k && k >= left) {
            I extra = det(block[u], prefix[root] - prefix[k]);
            considerCycle(count, k, arcs + seal[root] + insertion[u][k],
                          dc + extra);
        }
        k = landingR[u][root];
        if (k && k <= right) {
            I extra = det(prefix[k + len] - prefix[root + len], block[u]);
            considerCycle(count, k,
                          arcs + seal[root] + insertion[u][k + len],
                          dc + extra);
        }
    }

    /*
     空位暂时由当前载荷填充。下一步把该载荷与目的片段交换，
     中间向量由原前缀加上已经输送的向量差求得。
     每一步都对应一个完整的费用变化，闭环时无需近似修正。
    */

    /** 沿高潜力替换弧扩展输送路径，逐层尝试闭环。 */
    void explore(int depth, int left, int right, double arcs,
                 I dc, double rankSum) {
        if (depth >= 2) closeCycle(depth, left, right, arcs, dc);
        if (depth >= depthLimit) return;
        int root = path[0], u = path[depth - 1];
        int branches = depth == 1 ? FAN :
                       (depth == 2 ? 6 : (depth == 3 ? 3 :
                       (depth <= 5 ? 2 : 1)));
        branches = min(branches, topSize[u]);
        for (int h = 0; h < branches; ++h) {
            Choice e = top[u][h];
            int j = e.destination;
            double rank = rankSum + e.rank;
            if (rank < -lossLimit && (depth > 1 || h >= 3)) break;
            if (abs(j - root) <= len) continue;

            int lower = min(root, j), upper = max(root, j);
            Vec middle = prefix[upper] - prefix[lower + len];
            bool allowed = true;
            for (int z = 1; z < depth; ++z) {
                int v = path[z];
                if (abs(v - j) <= len) {
                    allowed = false;
                    break;
                }
                if (v > lower && v < upper)
                    middle = middle + block[path[z - 1]] - block[v];
            }
            if (!allowed) continue;
            I change = det(block[j] + middle, block[u] + middle);
            if (j < root) change = -change;
            path[depth] = j;
            int newLeft = j < root ? max(left, j + len + 1) : left;
            int newRight = j > root ? min(right, j - len - 1) : right;
            explore(depth + 1, newLeft, newRight, arcs + direct[u][j],
                    dc + change, rank);
        }
    }

    /** 把输送环及最后的空位平移转换为可重新验证的置换。 */
    void saveCycle() {
        if (!savedDepth) return;
        Edit &e = edits[editCount++];
        int root = savedPath[0], k = savedAt;
        e.l = k;
        e.r = k + len;
        e.gain = savedGain;
        for (int j = 0; j < savedDepth; ++j) {
            e.l = min(e.l, savedPath[j]);
            e.r = max(e.r, savedPath[j] + len);
        }
        for (int j = e.l; j < e.r; ++j) e.src[j] = short(j);
        if (k < root)
            for (int j = k; j < root; ++j) e.src[j + len] = short(j);
        if (k > root)
            for (int j = root; j < k; ++j) e.src[j] = short(j + len);
        for (int j = 0; j < savedDepth; ++j) {
            int from = savedPath[j ? j - 1 : savedDepth - 1];
            int to = j ? savedPath[j] : k;
            for (int z = 0; z < len; ++z) e.src[to + z] = short(from + z);
        }
    }

    /** 建立全局输送网络，搜索不同起点的多片段协同移动。 */
    bool circulate(Solution &s, int dir, int length, bool onlyCost,
                   double price, bool deep, double density = 0,
                   double amplitude = 0) {
        if (n < 2 * length + 1) return false;
        setup(s, dir, onlyCost, price, density, amplitude);
        len = length;
        slots = n + 1 - len;
        span = deep ? n : min(n, 6 + int(bits() % 31));
        depthLimit = deep ? 8 : 5;
        double meanPair = max(1.0, 2.0 * (s.cost - baseCost)
                                  / max(1, n * (n - 1)));
        lossLimit = pure ? meanPair * (8 + 70 * unit()) :
                    (deep ? 75000 : 37000) + 34000 * unit();
        double noise = pure ? meanPair * 3 * unit() :
                       (shaking ? 20000 : 6500) * unit();

        for (int i = 1; i <= slots; ++i) {
            block[i] = prefix[i + len] - prefix[i];
            border[i] = old[i] + old[i + len];
            seal[i] = weight(a[i - 1], a[i + len]) - border[i];
        }
        for (int i = 1; i <= slots; ++i) {
            if ((i & 31) == 0 && expired()) return false;
            buildRow(i, noise);
        }
        for (int i = 1; i <= slots; ++i) {
            if ((i & 3) == 0 && expired()) return false;
            savedGain = 0;
            savedDepth = 0;
            path[0] = i;
            explore(1, 1, slots, 0, 0, 0);
            saveCycle();
        }
        return commit(s);
    }
};

Network network;

/** 逐步扩大交换范围，费用超限时连续提高费用权重直至完成修复。 */
void descend(Solution &s, bool costOnly, bool deep, double price) {
    int dir = int(bits() & 1);
    int quiet = 0, widePasses = 0;
    int typical = mobility > 75000 ? 2 : (mobility > 17000 ? 3 : 5);
    int wide = min(ARM, 5 + 100000 / (mobility + 4500));
    double repair = max(1.65, price);
    int rounds = n >= 300 ? 23 : 34;

    for (int iter = 0; iter < rounds && !expired(); ++iter) {
        bool over = s.cost > budget;
        bool pure = costOnly || (over && repair > 150);
        int cap = quiet == 0 ? 1 : (quiet <= 2 ? typical : wide);
        if (quiet >= 3) {
            if (!deep || widePasses >= 2) break;
            ++widePasses;
        }
        I previousCost = s.cost;
        bool changed = network.exchange(s, dir, cap, pure,
                                         over ? repair : 1.0);
        dir ^= 1;
        if (over && !pure) {
            if (s.cost > budget)
                repair *= changed && s.cost < previousCost ? 1.65 : 3.0;
            quiet = 0;
            continue;
        }
        quiet = changed ? 0 : quiet + 1;
        if (quiet >= (deep ? 5 : 3)) break;
    }
}

/** 对少量旧连接施加一次性惩罚，使用输送环或换段实现联合扰动。 */
void perturb(Solution &s, bool pure, double price, int stagnant) {
    double meanPair = max(1.0, 2.0 * (s.cost - baseCost)
                              / max(1, n * (n - 1)));
    double density = (1.6 + 4.2 * unit()) / n
                   + 0.003 + 0.034 * unit() * unit();
    if (stagnant > 10) density *= 1.65;
    density = min(0.62, density);
    double amplitude = pure ? meanPair * (4 + 65 * unit()) :
                       60000 + 125000 * unit();
    int rounds = 1 + int(unit() < 0.37) + int(stagnant > 16 && unit() < 0.4);
    for (int i = 0; i < rounds && !expired(); ++i) {
        bool changed;
        int dir = int(bits() & 1);
        if (!i && unit() < 0.29) {
            int length = unit() < 0.60 ? 1 : 2 + int(bits() % 3);
            changed = network.circulate(s, dir, length, pure, price,
                                        false, density, amplitude);
        } else {
            int cap = i == 0 ? 1 : 2 + int(bits() % 2);
            changed = network.exchange(s, dir, cap, pure, price,
                                       density, amplitude);
        }
        if (!changed) density = min(0.75, density * 2);
    }
}

struct Archive {
    static constexpr int K = 10;
    Solution member[K];
    int size = 0;

    /** 以有向邻接距离划分近似重复解，维护不同的精英排列。 */
    void add(const Solution &s, bool pure) {
        int next[N]{};
        for (int i = 1; i <= n + 1; ++i) next[s.a[i - 1]] = s.a[i];
        int nearest = -1, distance = n + 2, worst = 0;
        for (int i = 0; i < size; ++i) {
            int d = 0;
            for (int j = 1; j <= n + 1; ++j)
                d += next[member[i].a[j - 1]] != member[i].a[j];
            if (d < distance) {
                distance = d;
                nearest = i;
            }
            if (pure ? member[i].cost > member[worst].cost
                     : member[i].value < member[worst].value)
                worst = i;
        }
        if (nearest >= 0 && distance <= max(3, n / 18)) {
            if (pure ? s.cost < member[nearest].cost
                     : s.value > member[nearest].value)
                member[nearest] = s;
        } else if (size < K) {
            member[size++] = s;
        } else if ((pure ? s.cost < member[worst].cost
                         : s.value > member[worst].value) || unit() < 0.08) {
            member[worst] = s;
        }
    }

    /** 随机选择参考排列或连接供体。 */
    Solution sample(const Solution &fallback) const {
        return size ? member[bits() % size] : fallback;
    }
};

/** 协调双端构造、输送环、费用修复和多样化精英搜索。 */
void optimize() {
    densitySeed(0, true);
    densitySeed(1, true);
    densitySeed(0, false);
    densitySeed(1, false);
    if (n <= 1 || !mobility || expired()) return;

    Solution low = cheapest;
    descend(low, true, true, 1.0);
    if (expired()) return;

    Archive archive;
    Solution trajectory = best.cost <= budget ? best : cheapest;
    double price = 1.0;
    int stagnant = 0;

    for (int generation = 0; !expired(); ++generation) {
        bool hard = best.cost > budget;
        Solution champion = hard ? cheapest : best;
        Solution other = archive.sample(champion);
        double previousValue = best.value;
        I previousCost = cheapest.cost;

        bool global = generation < 3 || generation % 7 == 0 ||
                      (hard && generation % 3 == 0) || stagnant % 16 == 15;
        Solution s;
        if (global) {
            Solution ref = champion;
            if (generation < 3 || unit() < 0.21) ref = cheapest;
            else if (unit() < 0.35) ref = other;
            Solution donor = unit() < 0.63 ? champion : other;
            double searchPrice = generation < 3 ? 1.0 :
                max(0.48, price * (0.68 + 0.73 * unit()));
            s = exterior.run(ref, donor, generation, hard, searchPrice);

            if (!hard) {
                if (s.cost > budget) price = min(100.0, price * 1.47);
                else if (budget - s.cost > max<I>(1, budget / 320))
                    price = max(1.0, price * 0.80);
                else price = max(1.0, price * 0.985);
            }
        } else if (generation % 4 == 3 || stagnant % 9 == 8) {
            s = unit() < 0.76 ? champion : other;
            int length = unit() < 0.45 ? 1 :
                         (unit() < 0.68 ? 2 : 3 + int(bits() % 5));
            bool changed = network.circulate(
                s, int(bits() & 1), length, hard, 1.0,
                generation % 3 != 0 || stagnant > 6);
            if (!changed && !expired()) perturb(s, hard, price, stagnant);
        } else {
            double pick = unit();
            s = pick < 0.57 ? champion : (pick < 0.81 ? other : trajectory);
            if (!hard && price > 1.08 && unit() < 0.26)
                network.exchange(s, int(bits() & 1), 2, false,
                                 price * (1.05 + unit()));
            perturb(s, hard, price, stagnant);
        }

        if (expired()) break;
        bool deep = generation < 3 || generation % 8 == 5 ||
                    stagnant % 13 == 12;
        descend(s, hard, deep, price);

        if (!expired() && (hard || s.cost <= budget) &&
            (generation < 3 || generation % 5 == 2 ||
             (!hard && s.value > previousValue + 1e-10 && unit() < 0.53))) {
            int length = generation < 3 ? 1 :
                         (unit() < 0.64 ? 1 : 2 + int(bits() % 3));
            if (network.circulate(s, int(bits() & 1), length,
                                  hard, 1.0, deep || unit() < 0.48))
                descend(s, hard, false, price);
        }

        if (hard && best.cost <= budget) {
            archive.size = 0;
            trajectory = best;
            stagnant = 0;
            price = 1.0;
            continue;
        }
        if (hard || s.cost <= budget) {
            archive.add(s, hard);
            double tolerance = 26000.0 / max(100000, s.quality);
            if (hard ? s.cost <= trajectory.cost || unit() < 0.16
                     : s.value >= trajectory.value - tolerance || unit() < 0.09)
                trajectory = s;
        }

        bool improved = hard ? cheapest.cost < previousCost
                             : best.value > previousValue + 1e-11;
        stagnant = improved ? 0 : stagnant + 1;
        if (stagnant > 28 && unit() < 0.23) {
            trajectory = hard ? cheapest : best;
            stagnant = 6;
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