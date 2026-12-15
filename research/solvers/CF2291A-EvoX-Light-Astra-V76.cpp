#include <algorithm>
#include <bitset>
#include <chrono>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <cstdint>
#include <climits>
#include <utility>
#include <vector>

#ifndef SEARCH_MS
#define SEARCH_MS 4500
#endif

namespace routing {

using i64 = long long;
using Clock = std::chrono::steady_clock;
const auto startTime = Clock::now();

constexpr int N = 505;
constexpr int K = 48;
constexpr double INF = 1e90;
constexpr double riskRate = 0.000002;

struct Edge {
    int gain, risk;
    Edge operator+(Edge b) const {
        return {gain + b.gain, risk + b.risk};
    }
    Edge operator-(Edge b) const {
        return {gain - b.gain, risk - b.risk};
    }
};

int n, initialLength, quality;
i64 budget, baseCost;
int output[N], price[N], low[N], high[N];
Edge edge[N][N];
std::vector<int> pred[N], succ[N];
std::bitset<N> ancestors[N], descendants[N];

int route[N], best[N], pos[N], work[N];
int sumO[N], sumP[N];
int gain, risk;
i64 cost, bestCost = LLONG_MAX;
double bestValue = -1.0;
double invBudget, temperature, penalty = 2.0;
double edgeScale, costScale, negLog[4096];
int changes;
bool hasWindows, hasEdges;

short candidates[2][N][K];
int candidateCount[2][N];
unsigned char trace[N][N];

uint64_t seed = 0x873a9d5b4251e6c7ULL;

// 返回从程序启动到现在的毫秒数。
double elapsed() {
    return std::chrono::duration<double, std::milli>(
        Clock::now() - startTime).count();
}

// 使用缓冲区读取输入字符。
int nextChar() {
    static unsigned char buffer[32768];
    static int at = 0, size = 0;
    if (at == size) {
        size = int(std::fread(buffer, 1, sizeof(buffer), stdin));
        at = 0;
        if (!size) return -1;
    }
    return buffer[at++];
}

// 精确读取整数或放大一千倍的十进制数。
i64 readNumber(int digits = 0) {
    int c = nextChar();
    while (c >= 0 && c <= 32) c = nextChar();
    i64 x = 0;
    while (c >= '0' && c <= '9') {
        x = x * 10 + c - '0';
        c = nextChar();
    }
    if (c == '.') {
        c = nextChar();
        while (c >= '0' && c <= '9') {
            x = x * 10 + c - '0';
            --digits;
            c = nextChar();
        }
    }
    while (digits-- > 0) x *= 10;
    return x;
}

// 生成均匀的32位伪随机数。
inline uint32_t random32() {
    seed ^= seed >> 12;
    seed ^= seed << 25;
    seed ^= seed >> 27;
    return uint32_t((seed * 2685821657736338717ULL) >> 32);
}

// 在半开区间[0,k)内取随机整数。
inline int pick(int k) {
    return int((uint64_t(random32()) * k) >> 32);
}

// 读入实例，将与排列无关的费用提前合并。
void readInput() {
    n = int(readNumber());
    initialLength = int(readNumber());
    budget = readNumber();
    invBudget = 1.0 / budget;
    for (int i = 1; i <= n; ++i) {
        quality += int(readNumber(3));
        output[i] = int(readNumber());
        price[i] = int(readNumber());
        int q = int(readNumber());
        baseCost += i64(initialLength) * price[i] + i64(q) * output[i];
    }
    for (int i = 1; i <= n; ++i)
        for (int j = 1; j <= n; ++j)
            edge[i][j].gain = int(readNumber(3));
    for (int i = 1; i <= n; ++i)
        for (int j = 1; j <= n; ++j)
            edge[i][j].risk = int(readNumber(3));

    int m = int(readNumber());
    hasEdges = m != 0;
    while (m--) {
        int u = int(readNumber()), v = int(readNumber());
        pred[v].push_back(u);
        succ[u].push_back(v);
    }
    for (int i = 1; i <= n; ++i) {
        low[i] = int(readNumber());
        high[i] = int(readNumber());
        if (low[i] != 1 || high[i] != n) hasWindows = true;
    }
}

// 拓扑传播位置限制，再按紧截止期和费用比构造合法排列。
void construct() {
    int degree[N] = {}, topo[N], count[N] = {};
    int tail = 0;
    for (int i = 1; i <= n; ++i) {
        degree[i] = int(pred[i].size());
        if (!degree[i]) topo[tail++] = i;
    }
    for (int t = 0; t < n; ++t) {
        int u = topo[t];
        low[u] = std::max(low[u], 1 + int(ancestors[u].count()));
        for (int v : succ[u]) {
            low[v] = std::max(low[v], low[u] + 1);
            ancestors[v] |= ancestors[u];
            ancestors[v].set(u);
            if (!--degree[v]) topo[tail++] = v;
        }
    }
    for (int t = n - 1; t >= 0; --t) {
        int u = topo[t];
        high[u] = std::min(high[u], n - int(descendants[u].count()));
        for (int v : pred[u]) {
            high[v] = std::min(high[v], high[u] - 1);
            descendants[v] |= descendants[u];
            descendants[v].set(u);
        }
        degree[u] = int(pred[u].size());
        ++count[high[u]];
    }

    // 最早饱和的截止期之前必须优先安排一个任务。
    for (int t = 1; t <= n; ++t) {
        int due = 0, d = t;
        for (; d <= n; ++d) {
            due += count[d];
            if (due == d - t + 1) break;
        }
        int chosen = 0;
        for (int i = 1; i <= n; ++i) {
            if (degree[i] || low[i] > t || high[i] > d) continue;
            if (!chosen ||
                i64(output[i]) * price[chosen] <
                i64(output[chosen]) * price[i] ||
                (i64(output[i]) * price[chosen] ==
                 i64(output[chosen]) * price[i] && high[i] < high[chosen]))
                chosen = i;
        }
        best[t] = chosen;
        degree[chosen] = -1;
        --count[high[chosen]];
        for (int v : succ[chosen]) --degree[v];
    }
}

// 从保存的排列恢复全部前缀和与目标函数。
void restore() {
    gain = quality;
    risk = 0;
    cost = baseCost;
    for (int i = 1; i <= n; ++i) {
        int u = route[i] = best[i];
        pos[u] = i;
        cost += i64(sumO[i - 1]) * price[u];
        sumO[i] = sumO[i - 1] + output[u];
        sumP[i] = sumP[i - 1] + price[u];
        Edge e = edge[route[i - 1]][u];
        gain += e.gain;
        risk += e.risk;
    }
}

// 找到可行解前保存最低费用，之后按原始得分保存最优解。
void remember() {
    if (cost > budget) {
        if (cost >= bestCost) return;
    } else {
        double value = gain * std::exp(-cost * invBudget - riskRate * risk);
        if (value <= bestValue) return;
        bestValue = value;
    }
    bestCost = cost;
    std::memcpy(best, route, (n + 2) * sizeof(int));
}

// 根据收益和风险建立双向候选表，排除必然不能相邻的任务对。
void prepare() {
    double ref = quality + 80000.0 * (n - 1);
    double sum = 0, square = 0;
    int total = 0;
    std::pair<double, int> list[N];
    for (int dir = 0; dir < 2; ++dir) {
        for (int i = 1; i <= n; ++i) {
            int size = 0;
            for (int j = 1; j <= n; ++j) {
                int u = dir ? j : i, v = dir ? i : j;
                if (u == v || ancestors[u][v] || low[u] >= high[v] ||
                    low[v] > high[u] + 1 ||
                    (descendants[u] & ancestors[v]).any()) continue;
                Edge e = edge[u][v];
                double w = e.gain - ref * riskRate * e.risk;
                list[size++] = {-w, j};
                if (!dir) {
                    sum += w;
                    square += w * w;
                    ++total;
                }
            }
            int k = candidateCount[dir][i] = std::min(K, size);
            std::partial_sort(list, list + k, list + size);
            for (int j = 0; j < k; ++j)
                candidates[dir][i][j] = short(list[j].second);
        }
    }
    total = std::max(total, 1);
    double mean = sum / total;
    costScale = std::max(1.0, double(sumO[n]) * sumP[n] / n / n);
    edgeScale = std::sqrt(std::max(0.0, square / total - mean * mean));
    edgeScale = std::max(edgeScale, 2.0 * ref * costScale * invBudget);
    edgeScale = std::max(edgeScale, 1.0);
    for (int i = 0; i < 4096; ++i)
        negLog[i] = -std::log((i + 0.5) / 4096.0);
}

// 在对数得分上退火，对超预算部分施加可调的额外惩罚。
inline bool accept(i64 dc, Edge de) {
    double loss;
    if (bestCost > budget) {
        loss = double(dc);
    } else {
        i64 extra = std::max<i64>(0, cost + dc - budget)
                  - std::max<i64>(0, cost - budget);
        double g = std::max(gain, 1);
        double reward = de.gain;
        if (gain > 0 && gain + de.gain > 0) {
            if (std::abs(de.gain) * 10 < gain)
                reward -= reward * reward / (2.0 * g + reward);
            else
                reward = g * std::log((gain + de.gain) / g);
        } else if (gain > 0) {
            reward = -g * 25.0;
        }
        loss = g * ((dc + penalty * extra) * invBudget
                  + riskRate * de.risk) - reward;
    }
    return loss <= 0 ||
           (temperature > 0 && loss < temperature * negLog[random32() & 4095]);
}

// 提交区间修改，仅重建受影响的前缀和。
void commit(int l, int r, i64 dc, Edge de) {
    for (int i = l; i <= r; ++i) {
        int u = route[i] = work[i];
        pos[u] = i;
        sumO[i] = sumO[i - 1] + output[u];
        sumP[i] = sumP[i - 1] + price[u];
    }
    cost += dc;
    gain += de.gain;
    risk += de.risk;
    changes += (dc != 0 || de.gain != 0 || de.risk != 0);
    remember();
}

// 交换A、B两段，保留中段M的内部顺序，即AMB变为BMA。
inline void exchange(int a, int b, int c, int d) {
    int s = b - a, t = d - c;
    if (high[route[a + 1]] < d - s + 1 ||
        low[route[d]] > a + t) return;

    // 区间内部费用不变，只有跨区间的乘积发生变化。
    i64 oa = sumO[b] - sumO[a], pa = sumP[b] - sumP[a];
    i64 ob = sumO[d] - sumO[c], pb = sumP[d] - sumP[c];
    i64 ot = sumO[d] - sumO[a], pt = sumP[d] - sumP[a];
    i64 dc = ot * pa - oa * pt + ob * (pt - pa) - pb * (ot - oa);

    auto link = [](int i, int j) {
        return edge[route[i]][route[j]];
    };
    Edge de = link(a, c + 1) + link(b, d + 1)
            - link(a, a + 1) - link(b, b + 1) - link(d, d + 1);
    if (b == c)
        de = de + link(d, a + 1);
    else
        de = de + link(d, b + 1) + link(c, a + 1) - link(c, c + 1);

    if (!accept(dc, de)) return;

    if (hasWindows) {
        for (int i = a + 1; i <= b; ++i)
            if (high[route[i]] < i + d - b) return;
        for (int i = c + 1; i <= d; ++i)
            if (low[route[i]] > i + a - c) return;
        if (s != t) {
            for (int i = b + 1; i <= c; ++i) {
                int p = i + t - s;
                if (p < low[route[i]] || p > high[route[i]]) return;
            }
        }
    }

    // 只检查方向发生反转的跨段先后约束。
    if (hasEdges) {
        if (b != c || s <= t) {
            for (int i = a + 1; i <= b; ++i)
                for (int v : succ[route[i]])
                    if (pos[v] > b && pos[v] <= d) return;
        }
        if (b != c || s > t) {
            for (int i = c + 1; i <= d; ++i)
                for (int v : pred[route[i]])
                    if (pos[v] > a && pos[v] <= c) return;
        }
    }

    for (int i = 1; i <= t; ++i) work[a + i] = route[c + i];
    for (int i = b + 1; i <= c; ++i) work[i + t - s] = route[i];
    for (int i = 1; i <= s; ++i) work[d - s + i] = route[a + i];
    commit(a + 1, d, dc, de);
}

// 按偏向高排名的分布抽取候选前驱或后继。
inline int partner(int u, int dir) {
    int k = candidateCount[dir][u];
    if (!k) return 0;
    return candidates[dir][u][pick(k) * pick(k) / k];
}

// 选取一条优质有向边，通过三处切割或等长交换尝试连接它。
void guidedMove() {
    int u = 1 + pick(n), v;
    if (pick(2)) {
        v = partner(u, 0);
    } else {
        v = u;
        u = partner(v, 1);
    }
    if (!u || !v) return;
    int x = pos[u], y = pos[v] - 1;
    if (x == y) return;

    if (pick(5) == 0) {
        int a = std::min(x, y), c = std::max(x, y);
        int cap = std::min({c - a, n - c, 4});
        if (cap) {
            int k = 1 + pick(cap);
            exchange(a, a + k, c, c + k);
        }
        return;
    }

    int z = -1;
    if (pick(3) == 0) {
        if (pick(2)) {
            int w = partner(route[x + 1], 1);
            if (w) z = pos[w];
        } else {
            int w = partner(route[y], 0);
            if (w) z = pos[w] - 1;
        }
    }

    if (x > y) {
        if (z <= y || z >= x) {
            int cap = x - y - 1;
            if (!cap) return;
            int k = 1 + pick(pick(4) ? std::min(4, cap) : cap);
            z = pick(2) ? y + k : x - k;
        }
        exchange(y, z, z, x);
    } else {
        if (z < 0 || (z >= x && z <= y)) {
            if (pick(2))
                z = x - 1 - pick(std::min(x, 5));
            else
                z = y + 1 + pick(std::min(n - y, 5));
        }
        if (z < x) exchange(z, x, x, y);
        else exchange(x, y, y, z);
    }
}

// 混合单点插入、交换、块旋转和候选边引导的邻域。
inline void propose() {
    int kind = pick(bestCost <= budget ? 100 : 68);
    if (kind < 40) {
        int i = 1 + pick(n), u = route[i];
        int l = low[u], r = high[u];
        for (int v : pred[u]) l = std::max(l, pos[v] + 1);
        for (int v : succ[u]) r = std::min(r, pos[v] - 1);
        if (kind < 10) {
            int radius = 2 + pick(15);
            l = std::max(l, i - radius);
            r = std::min(r, i + radius);
        }
        if (l >= r) return;
        int j = l + pick(r - l);
        if (j >= i) ++j;
        int a = std::min(i, j), b = std::max(i, j);
        if (kind & 1) exchange(a - 1, a, b - 1, b);
        else if (i < j) exchange(i - 1, i, i, j);
        else exchange(j - 1, i - 1, i - 1, i);
    } else if (kind < 68) {
        static constexpr int radius[] = {7, 20, 64, 500};
        int gap = 1 + pick(std::min(n - 1, radius[pick(4)]));
        int a = pick(n - gap), d = a + gap + 1;
        if (kind < 54) {
            int k = 1 + pick(pick(4) ? std::min(gap, 6) : gap);
            int b = pick(2) ? a + k : d - k;
            exchange(a, b, b, d);
        } else {
            int cap = std::min(6, (gap + 1) / 2);
            int s = 1 + pick(cap);
            int t = pick(2) ? s : 1 + pick(cap);
            exchange(a, a + s, d - t, d);
        }
    } else {
        guidedMove();
    }
}

// 将区间随机拆成两条保序链，用动态规划求最优交织顺序。
void mergeChains() {
    int len = n;
    if (n > 32 && pick(3))
        len = 16 + pick(std::min(n - 15, 120));
    int l = 1 + pick(n - len + 1), r = l + len - 1;
    int x[N], y[N], ox[N] = {}, oy[N] = {};
    int rank[N] = {}, need[N] = {};
    int nx = 0, ny = 0;
    x[0] = y[0] = route[l - 1];
    int mode = pick(7), pivot = route[l + pick(len)];
    int block = 2 + pick(12), offset = pick(block);

    for (int i = l; i <= r; ++i) {
        int u = route[i];
        bool side;
        if (mode == 0) side = u == pivot || ancestors[pivot][u];
        else if (mode == 1) side = u == pivot || descendants[pivot][u];
        else if (mode == 2) side = pick(8) == 0;
        else if (mode == 3) side = ((i + offset) / block) & 1;
        else side = pick(2);
        if (side) {
            x[++nx] = u;
            ox[nx] = ox[nx - 1] + output[u];
            rank[u] = nx;
        } else {
            y[++ny] = u;
            oy[ny] = oy[ny - 1] + output[u];
            rank[u] = -ny;
        }
        for (int v : pred[u])
            if (rank[v] * rank[u] < 0)
                need[u] = std::max(need[u], std::abs(rank[v]));
    }
    if (!nx || !ny) return;

    // 在当前得分附近线性化；费用不可行时只优化费用。
    bool feasible = bestCost <= budget;
    double ref = std::max(gain, 1);
    double money = feasible ? ref * invBudget : 1.0;
    if (feasible && cost * invBudget > 0.97 && pick(2))
        money *= 1.0 + penalty * (0.1 + pick(100) * 0.01);

    auto weight = [&](int u, int v) {
        if (!feasible) return 0.0;
        Edge e = edge[u][v];
        return e.gain - ref * riskRate * e.risk;
    };

    // f、g表示末任务分别来自第一条链和第二条链的最优值。
    double f[N], g[N];
    for (int i = 0; i <= nx; ++i) {
        for (int j = 0; j <= ny; ++j) {
            if (!i && !j) {
                f[0] = g[0] = 0;
                continue;
            }
            int u = x[i], v = y[j], k = l + i + j - 1;
            int length = sumO[l - 1] + ox[i] + oy[j];
            double a = -INF, b = -INF;
            unsigned char flag = 0;
            if (i && need[u] <= j && low[u] <= k && k <= high[u]) {
                double p = f[j] + weight(x[i - 1], u);
                double q = g[j] + weight(v, u);
                if (q > p) flag |= 1;
                a = std::max(p, q) - money * price[u] * (length - output[u]);
            }
            if (j && need[v] <= i && low[v] <= k && k <= high[v]) {
                double p = f[j - 1] + weight(u, v);
                double q = g[j - 1] + weight(y[j - 1], v);
                if (q > p) flag |= 2;
                b = std::max(p, q) - money * price[v] * (length - output[v]);
            }
            trace[i][j] = flag;
            f[j] = a;
            g[j] = b;
        }
    }

    int i = nx, j = ny;
    bool second = g[j] + weight(y[j], route[r + 1]) >
                  f[j] + weight(x[i], route[r + 1]);
    for (int k = r; k >= l; --k) {
        bool previous = (trace[i][j] & (second ? 2 : 1)) != 0;
        work[k] = second ? y[j--] : x[i--];
        second = previous;
    }

    // 用完整的非线性目标重新判断是否接受。
    i64 dc = 0;
    Edge de = {};
    int length = sumO[l - 1], previous = route[l - 1];
    for (int k = l; k <= r; ++k) {
        int u = work[k];
        dc += i64(length) * price[u] - i64(sumO[k - 1]) * price[route[k]];
        de = de + edge[previous][u] - edge[route[k - 1]][route[k]];
        length += output[u];
        previous = u;
    }
    de = de + edge[previous][route[r + 1]] - edge[route[r]][route[r + 1]];
    if (accept(dc, de)) commit(l, r, dc, de);
}

// 在指定时间内反复优化两链交织，保留真实得分最高的排列。
void polish(double until) {
    temperature = 0;
    while (elapsed() < until) mergeChains();
    restore();
}

// 多轮退火，按接受率微调温度，按超预算比例调整惩罚。
void search() {
    const double limit = std::max(0.0, double(SEARCH_MS) - 12.0);
    if (n <= 1 || elapsed() >= limit) return;

    prepare();
    double unit = std::max(1.0, (limit - elapsed()) / (7.0 + 240.0 / n));
    if (bestCost > budget)
        polish(std::min(limit, elapsed() + unit * 0.15));

    int cycle = 0;
    while (elapsed() < limit) {
        restore();
        bool saving = bestCost > budget;
        double begin = elapsed();
        double duration = unit * (saving ? 0.65 :
                          (cycle == 0 ? 2.0 : 0.75 + pick(51) * 0.01));
        double end = std::min(limit, begin + duration);
        double annealEnd = begin + (end - begin) * 0.935;
        double heat = saving ? 3.0 :
                      (cycle == 0 ? 0.82 :
                       (cycle % 4 == 0 ? 0.58 : 0.23 + pick(24) * 0.01));
        double scale = saving ? costScale : edgeScale;
        double cold = saving ? 0.012 : 0.055;
        double adjust = 1.0;
        double now = begin;

        while (now < annealEnd) {
            double phase = (now - begin) / (annealEnd - begin);
            temperature = scale * heat * std::pow(cold / heat, phase) * adjust;
            if (phase > 0.93)
                temperature *= std::max(0.0, (1.0 - phase) / 0.07);

            changes = 0;
            int over = 0;
            constexpr int batch = 4096;
            for (int step = 0; step < batch; ++step) {
                propose();
                over += cost > budget;
                if (saving && bestCost <= budget) break;
            }
            if (saving && bestCost <= budget) break;

            if (!saving) {
                if (over > batch / 4) penalty *= 1.14;
                else if (over < batch / 25) penalty *= 0.96;
                penalty = std::clamp(penalty, 0.2, 1000000.0);
            }

            double target = saving ? 0.06 : (cycle == 0 ? 0.035 : 0.006);
            target = batch * target * std::pow(0.003, phase);
            adjust *= std::pow((target + 1.0) / (changes + 1.0), 0.035);
            adjust = std::clamp(adjust, 0.23, 3.0);
            now = elapsed();
        }

        restore();
        if (saving && bestCost <= budget) continue;
        polish(end);
        if (!saving) ++cycle;
    }
}

// 初始化搜索并输出保存的最佳排列。
int run() {
    readInput();
    construct();
    restore();
    remember();
    search();
    for (int i = 1; i <= n; ++i)
        std::printf("%d%c", best[i], i == n ? '\n' : ' ');
    return 0;
}

} // namespace routing

// 程序入口。
int main() {
    return routing::run();
}