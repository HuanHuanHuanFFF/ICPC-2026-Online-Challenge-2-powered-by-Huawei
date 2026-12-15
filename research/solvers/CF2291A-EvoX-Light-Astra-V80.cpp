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
constexpr int K = 40;
constexpr int H = 11;
constexpr double RR = 0.000002;
constexpr double INF = 1e90;

/*
费用拆成固定项和所有有序任务对的乘积。
先构造满足时间窗和拓扑序的排列，再用费用动态规划修复预算。
全局退火与局部重新加热交替进行，保留其他区域已有的优质结构。
最后随机切分任务块，用收益上界和费用下界剪枝搜索块的排列。
*/

struct Edge {
    int g, r;
    Edge operator+(Edge b) const { return {g + b.g, r + b.r}; }
    Edge operator-(Edge b) const { return {g - b.g, r - b.r}; }
};

int n, quality, out[N], price[N], lo[N], hi[N];
i64 budget, baseCost, cost, bestCost = LLONG_MAX;
double invB, bestValue = -1;
uint32_t matrix[N][N];
std::vector<int> pred[N], succ[N];
std::bitset<N> before[N], after[N];
bool windows, constraints;

int path[N], best[N], pos[N], work[N];
int sumO[N], sumP[N], gain, risk;
short cand[2][N][K];
int countCand[2][N];
double edgeScale, costScale, negLog[4096];
double temperature, penalty = 2;
int changes;
uint64_t seed = 0xb317f9656ad24e83ULL;

// 返回从进程初始化开始经过的毫秒数。
double elapsed() {
    return std::chrono::duration<double, std::milli>(
        Clock::now() - startTime).count();
}

// 生成均匀的32位伪随机数。
inline uint32_t random32() {
    seed ^= seed >> 12;
    seed ^= seed << 25;
    seed ^= seed >> 27;
    return uint32_t(seed * 2685821657736338717ULL >> 32);
}

// 在半开区间[0,k)内取随机整数。
inline int pick(int k) {
    return int(uint64_t(random32()) * k >> 32);
}

// 批量读取标准输入字符。
int nextChar() {
    static unsigned char buf[32768];
    static int at, size;
    if (at == size) {
        at = 0;
        size = int(std::fread(buf, 1, sizeof(buf), stdin));
        if (!size) return -1;
    }
    return buf[at++];
}

// 将十进制数精确转换为指定小数位的整数。
i64 read(int digits = 0) {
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

// 解包有向边的千分制收益和风险。
inline Edge edge(int u, int v) {
    uint32_t x = matrix[u][v];
    return {int(x >> 10), int(x & 1023)};
}

// 返回切口i的左端连接切口j的右端产生的边。
inline Edge arc(int i, int j) {
    return edge(path[i], path[j + 1]);
}

// 读入实例并预先计算与排列无关的费用。
void input() {
    n = int(read());
    int initial = int(read());
    budget = read();
    invB = 1.0 / budget;
    for (int i = 1; i <= n; ++i) {
        quality += int(read(3));
        out[i] = int(read());
        price[i] = int(read());
        baseCost += i64(initial) * price[i] + read() * out[i];
    }
    for (int i = 1; i <= n; ++i)
        for (int j = 1; j <= n; ++j)
            matrix[i][j] = uint32_t(read(3)) << 10;
    for (int i = 1; i <= n; ++i)
        for (int j = 1; j <= n; ++j)
            matrix[i][j] |= uint32_t(read(3));

    int m = int(read());
    constraints = m != 0;
    while (m--) {
        int u = int(read()), v = int(read());
        pred[v].push_back(u);
        succ[u].push_back(v);
    }
    for (int i = 1; i <= n; ++i) {
        lo[i] = int(read());
        hi[i] = int(read());
        windows |= lo[i] != 1 || hi[i] != n;
    }
}

// 传播拓扑时间窗，在最早饱和的截止期内优先安排低费用比任务。
void construct() {
    int deg[N] = {}, topo[N], due[N] = {};
    int tail = 0;
    for (int i = 1; i <= n; ++i) {
        deg[i] = int(pred[i].size());
        if (!deg[i]) topo[tail++] = i;
    }
    for (int k = 0; k < n; ++k) {
        int u = topo[k];
        lo[u] = std::max(lo[u], 1 + int(before[u].count()));
        for (int v : succ[u]) {
            lo[v] = std::max(lo[v], lo[u] + 1);
            before[v] |= before[u];
            before[v].set(u);
            if (!--deg[v]) topo[tail++] = v;
        }
    }
    for (int k = n - 1; k >= 0; --k) {
        int u = topo[k];
        hi[u] = std::min(hi[u], n - int(after[u].count()));
        for (int v : pred[u]) {
            hi[v] = std::min(hi[v], hi[u] - 1);
            after[v] |= after[u];
            after[v].set(u);
        }
        deg[u] = int(pred[u].size());
        ++due[hi[u]];
    }

    for (int t = 1; t <= n; ++t) {
        int d = t, total = 0;
        while (d <= n) {
            total += due[d];
            if (total == d - t + 1) break;
            ++d;
        }
        int u = 0;
        for (int v = 1; v <= n; ++v) {
            if (deg[v] || lo[v] > t || hi[v] > d) continue;
            i64 diff = i64(out[v]) * price[u] - i64(out[u]) * price[v];
            if (!u || diff < 0 || (!diff && hi[v] < hi[u])) u = v;
        }
        best[t] = u;
        deg[u] = -1;
        --due[hi[u]];
        for (int v : succ[u]) --deg[v];
    }
}

// 记录最低费用排列或预算内真实得分最高的排列。
void remember() {
    if (cost > budget) {
        if (cost >= bestCost) return;
    } else {
        double value = gain * std::exp(-cost * invB - RR * risk);
        if (value <= bestValue) return;
        bestValue = value;
    }
    bestCost = cost;
    std::memcpy(best, path, sizeof(path));
}

// 重新计算完整排列的费用、收益、风险及位置索引。
void measure() {
    cost = baseCost;
    gain = quality;
    risk = 0;
    for (int i = 1; i <= n; ++i) {
        int u = path[i];
        pos[u] = i;
        cost += i64(sumO[i - 1]) * price[u];
        sumO[i] = sumO[i - 1] + out[u];
        sumP[i] = sumP[i - 1] + price[u];
        Edge e = arc(i - 1, i - 1);
        gain += e.g;
        risk += e.r;
    }
}

// 恢复历史最优排列。
void restore() {
    std::memcpy(path, best, sizeof(path));
    measure();
}

// 建立双向优质候选表，剔除拓扑和时间窗禁止的相邻边。
void prepare() {
    double ref = quality + 80000.0 * (n - 1);
    double sum = 0, sq = 0;
    int total = 0;
    std::pair<double, int> list[N];
    for (int dir = 0; dir < 2; ++dir) {
        for (int i = 1; i <= n; ++i) {
            int size = 0;
            for (int j = 1; j <= n; ++j) {
                int u = dir ? j : i, v = dir ? i : j;
                if (u == v || before[u][v] || lo[u] >= hi[v] ||
                    lo[v] > hi[u] + 1 || (after[u] & before[v]).any())
                    continue;
                Edge e = edge(u, v);
                double w = e.g - ref * RR * e.r;
                list[size++] = {-w, j};
                if (!dir) {
                    sum += w;
                    sq += w * w;
                    ++total;
                }
            }
            int k = countCand[dir][i] = std::min(K, size);
            std::partial_sort(list, list + k, list + size);
            for (int j = 0; j < k; ++j)
                cand[dir][i][j] = short(list[j].second);
        }
    }
    total = std::max(1, total);
    double mean = sum / total;
    costScale = std::max(1.0, double(sumO[n]) * sumP[n] / n / n);
    edgeScale = std::sqrt(std::max(1.0, sq / total - mean * mean));
    edgeScale = std::max(edgeScale, 2 * ref * costScale * invB);
    for (int i = 0; i < 4096; ++i)
        negLog[i] = -std::log((i + 0.5) / 4096.0);
}

// 以偏向高排名的分布选择能形成优质连接的另一切口。
inline int partner(int x, int dir) {
    int u = path[x + dir];
    int k = countCand[dir][u];
    if (!k) return -1;
    int v = cand[dir][u][pick(k) * pick(k) / k];
    return pos[v] - 1 + dir;
}

// 对数目标的退火接受判定，超预算时叠加自适应罚项。
inline bool accept(i64 dc, Edge de) {
    double loss = double(dc);
    if (bestCost <= budget) {
        i64 extra = std::max<i64>(0, cost + dc - budget)
                  - std::max<i64>(0, cost - budget);
        double g = std::max(1, gain), reward = de.g;
        if (gain && gain + de.g > 0) {
            if (std::abs(de.g) * 12 < gain)
                reward -= reward * reward / (2 * g + reward);
            else
                reward = g * std::log((gain + de.g) / g);
        } else if (gain) reward = -25 * g;
        loss = g * ((dc + penalty * extra) * invB + RR * de.r) - reward;
    }
    return loss <= 0 || loss < temperature * negLog[random32() & 4095];
}

// 交换区间A和B，保持中间区间M内部次序，常数时间计算目标增量。
inline void exchange(int a, int b, int c, int d) {
    int s = b - a, t = d - c;
    if (hi[path[a + 1]] < d - s + 1 || lo[path[d]] > a + t) return;

    i64 oa = sumO[b] - sumO[a], pa = sumP[b] - sumP[a];
    i64 ob = sumO[d] - sumO[c], pb = sumP[d] - sumP[c];
    i64 ot = sumO[d] - sumO[a], pt = sumP[d] - sumP[a];
    i64 dc = ot * pa - oa * pt + ob * (pt - pa) - pb * (ot - oa);

    Edge de = arc(a, c) + arc(b, d) - arc(a, a) - arc(b, b) - arc(d, d);
    if (b == c) de = de + arc(d, a);
    else de = de + arc(d, b) + arc(c, a) - arc(c, c);
    if (!accept(dc, de)) return;

    if (windows) {
        for (int i = a + 1; i <= b; ++i)
            if (hi[path[i]] < i + d - b) return;
        for (int i = c + 1; i <= d; ++i)
            if (lo[path[i]] > i + a - c) return;
        if (s != t) {
            for (int i = b + 1; i <= c; ++i) {
                int p = i + t - s;
                if (p < lo[path[i]] || p > hi[path[i]]) return;
            }
        }
    }
    if (constraints) {
        if (b != c || s <= t) {
            for (int i = a + 1; i <= b; ++i)
                for (int v : succ[path[i]])
                    if (pos[v] > b && pos[v] <= d) return;
        }
        if (b != c || s > t) {
            for (int i = c + 1; i <= d; ++i)
                for (int v : pred[path[i]])
                    if (pos[v] > a && pos[v] <= c) return;
        }
    }

    for (int i = 1; i <= t; ++i) work[a + i] = path[c + i];
    for (int i = b + 1; i <= c; ++i) work[i + t - s] = path[i];
    for (int i = 1; i <= s; ++i) work[d - s + i] = path[a + i];
    for (int i = a + 1; i <= d; ++i) {
        int u = path[i] = work[i];
        pos[u] = i;
        sumO[i] = sumO[i - 1] + out[u];
        sumP[i] = sumP[i - 1] + price[u];
    }
    cost += dc;
    gain += de.g;
    risk += de.r;
    changes += dc || de.g || de.r;
    remember();
}

// 用一至两条候选边引导三切口旋转和四切口块交换。
inline void guided(int l, int r) {
    int dir = pick(2);
    int x = l + pick(r - l + 1);
    int y = partner(x, dir);
    if (y < l || y > r || x == y) return;
    if (dir) std::swap(x, y);

    if (pick(5) == 0) {
        int a = std::min(x, y), c = std::max(x, y);
        int cap = std::min({c - a, r - c, 6});
        if (cap) {
            int k = 1 + pick(cap);
            exchange(a, a + k, c, c + k);
        }
        return;
    }

    int z = -1;
    if (pick(2)) z = pick(2) ? partner(x, 1) : partner(y, 0);
    if (x > y) {
        int cap = x - y - 1;
        if (!cap) return;
        if (z <= y || z >= x) {
            int k = 1 + pick(pick(4) ? std::min(5, cap) : cap);
            z = pick(2) ? x - k : y + k;
        }
        exchange(y, z, z, x);
    } else {
        if (z < l || z > r || (z >= x && z <= y)) {
            if (x == l && y == r) return;
            if (y == r || (x > l && pick(2)))
                z = x - 1 - pick(std::min(6, x - l));
            else
                z = y + 1 + pick(std::min(6, r - y));
        }
        if (z < x) exchange(z, x, x, y);
        else exchange(x, y, y, z);
    }
}

// 在指定区域混合插入、交换、块旋转及候选边邻域。
inline void propose(int l, int r) {
    int len = r - l;
    int kind = pick(bestCost <= budget ? 100 : 67);
    if (kind < 39) {
        int i = l + 1 + pick(len), u = path[i];
        int left = std::max(l + 1, lo[u]), right = std::min(r, hi[u]);
        for (int v : pred[u]) left = std::max(left, pos[v] + 1);
        for (int v : succ[u]) right = std::min(right, pos[v] - 1);
        if (kind < 10) {
            int radius = 2 + pick(14);
            left = std::max(left, i - radius);
            right = std::min(right, i + radius);
        }
        if (left >= right) return;
        int j = left + pick(right - left);
        if (j >= i) ++j;
        int a = std::min(i, j), b = std::max(i, j);
        if (kind & 1) exchange(a - 1, a, b - 1, b);
        else if (i < j) exchange(i - 1, i, i, j);
        else exchange(j - 1, i - 1, i - 1, i);
    } else if (kind < 67) {
        static constexpr int radius[] = {6, 17, 60, 500};
        int gap = 1 + pick(std::min(len - 1, radius[pick(4)]));
        int a = l + pick(len - gap), d = a + gap + 1;
        if (kind < 53) {
            int k = 1 + pick(pick(4) ? std::min(6, gap) : gap);
            int b = pick(2) ? a + k : d - k;
            exchange(a, b, b, d);
        } else {
            int cap = std::min(7, (gap + 1) / 2);
            int s = 1 + pick(cap), t = pick(2) ? s : 1 + pick(cap);
            exchange(a, a + s, d - t, d);
        }
    } else guided(l, r);
}

unsigned char trace[N][N];

// 将当前排列拆成两条保序链，用动态规划精确最小化交织费用。
void mergeCost() {
    int x[N], y[N], ox[N] = {}, oy[N] = {};
    int rank[N] = {}, need[N] = {}, nx = 0, ny = 0;
    int pivot = 1 + pick(n), mode = pick(6);
    int block = 2 + pick(12);
    for (int i = 1; i <= n; ++i) {
        int u = path[i];
        bool side;
        if (!mode) side = u == pivot || before[pivot][u];
        else if (mode == 1) side = u == pivot || after[pivot][u];
        else if (mode == 2) side = pick(6) == 0;
        else if (mode == 3) side = (i / block) & 1;
        else side = pick(2);
        if (side) {
            x[++nx] = u;
            ox[nx] = ox[nx - 1] + out[u];
            rank[u] = nx;
        } else {
            y[++ny] = u;
            oy[ny] = oy[ny - 1] + out[u];
            rank[u] = -ny;
        }
        for (int v : pred[u])
            if (rank[u] * rank[v] < 0)
                need[u] = std::max(need[u], std::abs(rank[v]));
    }
    if (!nx || !ny) return;

    i64 f[N];
    constexpr i64 BIG = LLONG_MAX / 4;
    f[0] = 0;
    for (int i = 0; i <= nx; ++i) {
        for (int j = 0; j <= ny; ++j) {
            if (!i && !j) continue;
            int t = i + j;
            i64 a = BIG, b = BIG;
            if (i) {
                int u = x[i];
                if (need[u] <= j && lo[u] <= t && t <= hi[u])
                    a = f[j] + i64(ox[i - 1] + oy[j]) * price[u];
            }
            if (j) {
                int u = y[j];
                if (need[u] <= i && lo[u] <= t && t <= hi[u])
                    b = f[j - 1] + i64(ox[i] + oy[j - 1]) * price[u];
            }
            trace[i][j] = b < a;
            f[j] = std::min(a, b);
        }
    }
    if (f[ny] + baseCost >= cost) return;
    for (int t = n; t; --t)
        path[t] = trace[nx][ny] ? y[ny--] : x[nx--];
    measure();
    remember();
}

namespace blocks {

int m, cut[H + 1], len[H], earliest[H], latest[H];
int need[H], order[H], winner[H], fuel;
i64 extra[H][H];
Edge delta[H + 1][H + 1];
double loss[H + 1][H + 1], money, improvement;
bool saving;

// 利用非负剩余损失剪枝，完成排列后用原始非线性目标比较。
void dfs(int mask, int last, int at, int depth, i64 dc,
         Edge de, double room) {
    if (--fuel <= 0 || room <= improvement) return;
    if (!saving && cost + dc > budget) return;
    if (!mask) {
        if (room - loss[last][m] <= improvement) return;
        de = de + delta[last][m];
        double value = -money * dc;
        if (!saving) {
            if (gain) {
                if (gain + de.g <= 0) return;
                value += gain * (std::log1p(double(de.g) / gain) - RR * de.r);
            } else value += de.g;
        }
        if (value > improvement + 1e-8) {
            improvement = value;
            std::copy(order, order + m, winner);
        }
        return;
    }

    int todo = mask;
    while (todo && fuel > 0) {
        int j = __builtin_ctz(unsigned(todo));
        todo &= todo - 1;
        if (latest[j] < at) return;
        if (earliest[j] > at || (need[j] & mask)) continue;
        double left = room - loss[last][j];
        if (left <= improvement) continue;
        int rest = mask ^ (1 << j);
        i64 add = 0;
        for (int s = rest; s; s &= s - 1)
            add += extra[j][__builtin_ctz(unsigned(s))];
        left -= money * add;
        if (left <= improvement) continue;
        order[depth] = j;
        dfs(rest, j + 1, at + len[j], depth + 1, dc + add,
            de + delta[last][j], left);
    }
}

// 随机选择切口，优先拆开较弱的相邻边并尝试引入优质连接。
void optimize(int l, int r) {
    int span = r - l;
    if (span < 2) return;
    int cap = pick(5);
    if (cap < 4 && span > H) {
        static constexpr int sizes[] = {15, 28, 65, 140};
        int width = H + pick(std::min(span, sizes[cap]) - H + 1);
        l += pick(span - width + 1);
        r = l + width;
    }
    m = std::min(r - l, H - pick(3));
    cut[0] = l;
    cut[m] = r;
    bool used[N] = {};
    used[l] = used[r] = true;
    for (int i = 1; i < m; ++i) {
        int x = -1;
        if (i > 1 && pick(3) == 0)
            x = partner(cut[pick(i)], pick(2));
        if (x <= l || x >= r || used[x]) {
            do x = l + 1 + pick(r - l - 1); while (used[x]);
            if (pick(2)) {
                int y = l + 1 + pick(r - l - 1);
                Edge a = arc(x, x), b = arc(y, y);
                if (!used[y] && b.g - a.g < gain * RR * (b.r - a.r))
                    x = y;
            }
        }
        cut[i] = x;
        used[x] = true;
    }
    std::sort(cut + 1, cut + m);

    int id[N], o[H], p[H];
    for (int i = 0; i < m; ++i) {
        len[i] = cut[i + 1] - cut[i];
        o[i] = sumO[cut[i + 1]] - sumO[cut[i]];
        p[i] = sumP[cut[i + 1]] - sumP[cut[i]];
        earliest[i] = l;
        latest[i] = r - len[i];
        need[i] = 0;
        for (int k = cut[i] + 1; k <= cut[i + 1]; ++k) {
            int u = path[k];
            id[u] = i;
            earliest[i] = std::max(earliest[i], lo[u] - k + cut[i]);
            latest[i] = std::min(latest[i], hi[u] - k + cut[i]);
            for (int v : pred[u])
                if (pos[v] > l && id[v] != i)
                    need[i] |= 1 << id[v];
        }
    }

    // 每对任务块独立取较小费用，形成整个搜索树的费用下界。
    i64 dc = 0;
    for (int i = 0; i < m; ++i) {
        for (int j = i + 1; j < m; ++j) {
            i64 diff = i64(o[j]) * p[i] - i64(o[i]) * p[j];
            if (earliest[j] + len[j] > latest[i]) need[j] |= 1 << i;
            if (need[j] & (1 << i)) diff = 0;
            dc += std::min<i64>(0, diff);
            extra[i][j] = std::max<i64>(0, -diff);
            extra[j][i] = std::max<i64>(0, diff);
        }
    }

    saving = bestCost > budget;
    money = saving ? 1.0 : gain * invB;
    double room = -money * dc;

    // 对数收益的切线上界配合行列约简，得到非负连接损失。
    for (int i = 0; i <= m; ++i) {
        double minimum = INF;
        for (int j = 0; j <= m; ++j) {
            Edge e = arc(cut[i], cut[j]) - arc(cut[i], cut[i]);
            delta[i][j] = e;
            double w = saving ? 0 : gain * RR * e.r - e.g;
            if (i == j + 1 || (!i && j == m)) w = INF;
            loss[i][j] = w;
            minimum = std::min(minimum, w);
        }
        for (int j = 0; j <= m; ++j) loss[i][j] -= minimum;
    }
    for (int j = 0; j <= m; ++j) {
        double minimum = INF;
        for (int i = 0; i <= m; ++i)
            minimum = std::min(minimum, loss[i][j]);
        for (int i = 0; i <= m; ++i) loss[i][j] -= minimum;
        room += loss[j][j];
    }

    improvement = 0;
    fuel = 3500;
    dfs((1 << m) - 1, 0, l, 0, dc, {}, room);
    if (improvement <= 0) return;

    int at = l;
    for (int i = 0; i < m; ++i) {
        int j = winner[i];
        for (int k = cut[j] + 1; k <= cut[j + 1]; ++k)
            work[++at] = path[k];
    }
    std::copy(work + l + 1, work + r + 1, path + l + 1);
    measure();
    remember();
}

} // namespace blocks

// 全局退火负责探索，局部退火集中修复不同尺度的连续区域。
void search() {
    const double limit = std::max(0.0, double(SEARCH_MS) - 15.0);
    if (n <= 1 || elapsed() >= limit) return;
    prepare();
    double unit = std::max(1.0, (limit - elapsed()) / (7.5 + 210.0 / n));

    if (bestCost > budget) {
        double end = std::min(limit, elapsed() + 0.2 * unit);
        while (bestCost > budget && elapsed() < end) mergeCost();
    }

    int cycle = 0;
    double localUntil = 0;
    while (elapsed() < limit) {
        restore();
        double begin = elapsed();
        bool saving = bestCost > budget;
        bool local = !saving && n > 24 && begin < localUntil;
        int l = 0, r = n;
        double duration;

        if (local) {
            int cap = std::min(n, 30 + pick(std::max(1, n / 2)));
            int len = 14 + pick(cap - 13);
            l = pick(n - len + 1);
            if (pick(6) == 0) l = pick(2) ? 0 : n - len;
            r = l + len;
            duration = std::max(3.0, unit * len / n * (0.20 + pick(24) * 0.01));
        } else {
            duration = unit * (saving ? 0.63 : (!cycle ? 1.85 : 0.94));
            if (!saving) localUntil = begin + duration + unit * 0.83;
        }

        double end = std::min(limit, begin + duration);
        double annealEnd = begin + (end - begin) * (local ? 0.83 : 0.87);
        double heat = saving ? 3.0 : (!cycle ? 0.82 :
                      (local ? 0.30 : 0.22) + pick(35) * 0.01);
        double scale = saving ? costScale : edgeScale;
        double cold = saving ? 0.012 : 0.048;
        double adjust = 1.0, now = begin;
        int batch = local ? 1024 : 3072;

        while (now < annealEnd) {
            double phase = (now - begin) / (annealEnd - begin);
            temperature = scale * heat * std::pow(cold / heat, phase) * adjust;
            if (phase > 0.93) temperature *= (1 - phase) / 0.07;
            changes = 0;
            int over = 0;
            for (int step = 0; step < batch; ++step) {
                propose(l, r);
                over += cost > budget;
                if (saving && bestCost <= budget) break;
            }
            if (saving && bestCost <= budget) break;

            if (!saving) {
                if (over > batch / 4) penalty *= 1.15;
                else if (over < batch / 25) penalty *= 0.96;
                penalty = std::clamp(penalty, 0.2, 1000000.0);
            }
            double target = saving ? 0.065 : (!cycle ? 0.035 :
                            (local ? 0.014 : 0.007));
            target *= batch * std::pow(0.003, phase);
            adjust *= std::pow((target + 1) / (changes + 1.0), 0.045);
            adjust = std::clamp(adjust, 0.22, 2.8);
            now = elapsed();
        }

        restore();
        if (saving && bestCost <= budget) continue;
        while (elapsed() < end) {
            if (bestCost > budget && pick(3) == 0) mergeCost();
            else blocks::optimize(l, r);
            if (saving && bestCost <= budget) break;
        }
        if (!saving) ++cycle;
    }
}

// 初始化搜索并输出保存的最佳执行顺序。
int run() {
    input();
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