#include <algorithm>
#include <bitset>
#include <chrono>
#include <cmath>
#include <cstdint>
#include <iostream>
#include <vector>

#ifndef SEARCH_MS
#define SEARCH_MS 4500
#endif

namespace routing {
using namespace std;
using i64 = long long;
using Clock = chrono::steady_clock;
constexpr int N = 505;

Clock::time_point started;
int n, initialLength;
i64 budget, baseCost;
int len[N], price[N], lo[N], hi[N];
int quality;
vector<int> pred[N], succ[N], candidates[N];
bitset<N> ancestors[N], descendants[N];

struct Edge {
    int gain, risk;

    /// 合并两组有向边的收益和风险。
    Edge operator+(Edge b) const {
        return {gain + b.gain, risk + b.risk};
    }

    /// 扣除被删除的有向边。
    Edge operator-(Edge b) const {
        return {gain - b.gain, risk - b.risk};
    }
};

Edge edge[N][N], total;
int order[N], best[N], pos[N], buffer[N];
i64 sumLen[N], sumPrice[N], cost;
double current, record, temperature, noise[16384];
bool cheap, tuning;
int worse, accepted;
uint64_t state = 0x9e3779b97f4a7c15ULL;

/// 返回从程序启动开始经过的毫秒数。
double elapsed() {
    return chrono::duration<double, milli>(Clock::now() - started).count();
}

/// 用异或移位和乘法映射生成 [0,bound) 内的随机整数。
int pick(int bound) {
    state ^= state << 7;
    state ^= state >> 9;
    state ^= state << 8;
    return int(((state >> 32) * bound) >> 32);
}

/// 将三位小数转换成整数，避免反复更新时产生舍入误差。
int readReal() {
    double x;
    cin >> x;
    return int(x * 1000 + 0.5);
}

/// 读取任务、边权和约束，分离费用中与排列无关的部分。
void readInput() {
    cin >> n >> initialLength >> budget;
    for (int i = 1; i <= n; ++i) {
        int q;
        quality += readReal();
        cin >> len[i] >> price[i] >> q;
        baseCost += i64(initialLength) * price[i] + i64(q) * len[i];
    }
    for (int i = 1; i <= n; ++i)
        for (int j = 1; j <= n; ++j)
            edge[i][j].gain = readReal();
    for (int i = 1; i <= n; ++i)
        for (int j = 1; j <= n; ++j)
            edge[i][j].risk = readReal();

    int m;
    cin >> m;
    while (m--) {
        int u, v;
        cin >> u >> v;
        succ[u].push_back(v);
        pred[v].push_back(u);
    }
    for (int i = 1; i <= n; ++i)
        cin >> lo[i] >> hi[i];
}

/// 沿拓扑序传播位置限制，并计算传递闭包以筛选候选边。
void tighten() {
    int degree[N]{};
    vector<int> topo;
    for (int i = 1; i <= n; ++i) {
        degree[i] = int(pred[i].size());
        if (!degree[i]) topo.push_back(i);
    }
    for (int k = 0; k < n; ++k) {
        int u = topo[k];
        lo[u] = max(lo[u], 1 + int(ancestors[u].count()));
        for (int v : succ[u]) {
            ancestors[v] |= ancestors[u];
            ancestors[v].set(u);
            lo[v] = max(lo[v], lo[u] + 1);
            if (!--degree[v]) topo.push_back(v);
        }
    }
    for (int k = n - 1; k >= 0; --k) {
        int u = topo[k];
        hi[u] = min(hi[u], n - int(descendants[u].count()));
        for (int v : pred[u]) {
            descendants[v] |= descendants[u];
            descendants[v].set(u);
            hi[v] = min(hi[v], hi[u] - 1);
        }
    }
}

/// 找到最早饱和的截止日期前缀，在其中按长度与单价之比选任务。
/// 这样保留剩余区间的可匹配性，同时倾向于降低后续输入费用。
void initialize() {
    int degree[N]{}, due[N]{};
    for (int i = 1; i <= n; ++i) {
        degree[i] = int(pred[i].size());
        ++due[hi[i]];
    }
    for (int t = 1; t <= n; ++t) {
        int d = t, count = due[t];
        while (count < d - t + 1)
            count += due[++d];

        int choice = 0;
        for (int i = 1; i <= n; ++i) {
            if (degree[i] || lo[i] > t || hi[i] > d) continue;
            if (!choice || len[i] * price[choice] < len[choice] * price[i])
                choice = i;
        }
        best[t] = choice;
        degree[choice] = -1;
        --due[hi[choice]];
        for (int v : succ[choice]) --degree[v];
    }
}

/// 用对数目标的一阶边际收益排序，排除不可能相邻的任务对。
void buildCandidates() {
    double weight = 0.002 * (quality * 0.001 + 80.0 * n);
    for (int i = 1; i <= n; ++i) {
        auto &v = candidates[i];
        for (int j = 1; j <= n; ++j) {
            if (i == j || ancestors[i][j]) continue;
            if (lo[i] >= hi[j] || hi[i] + 1 < lo[j]) continue;
            if ((descendants[i] & ancestors[j]).any()) continue;
            v.push_back(j);
        }
        sort(v.begin(), v.end(), [i, weight](int a, int b) {
            Edge x = edge[i][a], y = edge[i][b];
            return x.gain - weight * x.risk > y.gain - weight * y.risk;
        });
        if (v.size() > 32) v.resize(32);
    }
}

/// 超预算阶段只优化费用，其余阶段使用与正式得分等价的对数目标。
double value(i64 c, Edge e) {
    if (cheap) return -double(c);
    double revenue = e.gain ? log(double(e.gain)) : -50.0;
    return revenue - double(c) / budget - 0.000002 * e.risk;
}

/// 更新被修改区间的位置映射及长度、价格前缀和。
void refresh(int l, int r) {
    for (int i = l; i < r; ++i) {
        int u = order[i];
        pos[u] = i;
        sumLen[i + 1] = sumLen[i] + len[u];
        sumPrice[i + 1] = sumPrice[i] + price[u];
    }
}

/// 从历史最优排列重建全部增量信息。
void restore() {
    copy(best + 1, best + n + 1, order + 1);
    refresh(1, n + 1);
    cost = baseCost;
    total = {quality, 0};
    for (int i = 1; i <= n; ++i) {
        cost += sumLen[i] * price[order[i]];
        total = total + edge[order[i - 1]][order[i]];
    }
    current = value(cost, total);
}

/// 检查 A、X、B 变成 B、X、A 后的窗口和跨段依赖。
/// 段内相对顺序保持不变，旋转时只需扫描较短段的依赖。
bool legal(int l, int x, int y, int r) {
    bool checkA = x != y || x - l <= r - y;
    bool checkB = x != y || !checkA;
    for (int i = l; i < x; ++i) {
        int u = order[i];
        if (hi[u] < i + r - x) return false;
        if (checkA)
            for (int v : succ[u])
                if (pos[v] >= x && pos[v] < r) return false;
    }
    for (int i = y; i < r; ++i) {
        int u = order[i];
        if (lo[u] > i - y + l) return false;
        if (checkB)
            for (int v : pred[u])
                if (pos[v] >= l && pos[v] < y) return false;
    }
    int shift = (r - y) - (x - l);
    if (shift) {
        for (int i = x; i < y; ++i) {
            int u = order[i];
            if (i + shift < lo[u] || i + shift > hi[u]) return false;
        }
    }
    return true;
}

/// 统一处理插入、旋转和双块交换，常数时间计算费用及边权变化。
/// 通过退火判定后才复制区间，降低大量失败提案的开销。
void attempt(int l, int x, int y, int r) {
    int a = order[l - 1], b = order[l];
    int c = order[x - 1], d = order[x];
    int e = order[y - 1], f = order[y];
    int g = order[r - 1], h = order[r];

    if (hi[b] < l + r - x || hi[c] < r - 1) return;
    if (lo[f] > l || lo[g] > r - 1 - y + l) return;

    i64 oa = sumLen[x] - sumLen[l];
    i64 ob = sumLen[r] - sumLen[y];
    i64 om = sumLen[y] - sumLen[x];
    i64 pa = sumPrice[x] - sumPrice[l];
    i64 pb = sumPrice[r] - sumPrice[y];
    i64 pm = sumPrice[y] - sumPrice[x];

    // 只有不同段之间的有序任务对改变了费用。
    i64 nc = cost + ob * (pa + pm) - pb * (oa + om)
                  + om * pa - oa * pm;
    if (!cheap && nc > budget) return;

    Edge nt = total + edge[a][f] + edge[c][h]
                    - edge[a][b] - edge[g][h];
    if (x == y)
        nt = nt + edge[g][b] - edge[c][f];
    else
        nt = nt + edge[g][d] + edge[e][b] - edge[c][d] - edge[e][f];

    double nv = value(nc, nt);
    if (tuning && !legal(l, x, y, r)) return;
    if (nv < current) {
        ++worse;
        if (current - nv > temperature * noise[pick(16384)]) return;
        ++accepted;
    }
    if (!tuning && !legal(l, x, y, r)) return;

    int *p = copy(order + y, order + r, buffer);
    p = copy(order + x, order + y, p);
    copy(order + l, order + x, p);
    copy(buffer, buffer + r - l, order + l);
    refresh(l, r);
    cost = nc;
    total = nt;
    current = nv;
    if (current > record) {
        record = current;
        copy(order + 1, order + n + 1, best + 1);
    }
}

/// 混合单点、短链和随机长链，使搜索兼顾细调与跨区域移动。
int blockLength(int cap) {
    int k = pick(10);
    if (k < 5) return 1;
    int limit = k < 8 ? 4 : (k == 8 ? 12 : cap);
    return 1 + pick(min(cap, limit));
}

/// 从切口前一个任务的优质后继中偏向高排名地抽取新切口。
int target(int cut) {
    const auto &v = candidates[order[cut - 1]];
    if (v.empty()) return 0;
    return pos[v[pick(1 + pick(int(v.size())))]];
}

/// 构造一个或两个高潜力新邻接关系，再补齐合法的切口顺序。
void guidedMove() {
    int u = 2 + pick(n), v = target(u);
    if (!v || u == v) return;

    if (v > 1 && pick(3) == 0) {
        int w = target(v);
        if (w) {
            if (u < v && v < w) return attempt(u, v, v, w);
            if (v < w && w < u) return attempt(v, w, w, u);
            if (w < u && u < v) return attempt(w, u, u, v);
        }
    }

    int l = min(u, v), y = max(u, v);
    int cap = min(y - l - 1, n + 1 - y);
    if (cap > 0 && pick(3) == 0) {
        int a = blockLength(cap);
        int b = pick(3) ? a : blockLength(n + 1 - y);
        return attempt(l, l + a, y, y + b);
    }
    if (u < v) {
        if (pick(2))
            attempt(u, v, v, v + blockLength(n + 1 - v));
        else
            attempt(u - blockLength(u - 1), u, u, v);
    } else if (u - v > 1) {
        int size = blockLength(u - v - 1);
        int x = pick(2) ? v + size : u - size;
        attempt(v, x, x, u);
    }
}

/// 在任务窗口内随机选择目标位置，混合局部与全局邻域。
void randomMove() {
    int v = 1 + pick(n);
    int radius = pick(2) ? n : (1 << pick(6));
    int low = max(lo[order[v]], v - radius);
    int high = min(hi[order[v]], v + radius);
    if (low == high) return;
    int u = low + pick(high - low);
    if (u >= v) ++u;

    int l = min(u, v), r = max(u, v) + 1;
    if (r - l >= 3 && pick(10) < 4) {
        int a = blockLength((r - l - 1) / 2);
        int b = pick(4) ? a : blockLength(r - l - a - 1);
        attempt(l, l + a, r - b, r);
    } else {
        int size = blockLength(r - l - 1);
        int x = v == l ? l + size : r - size;
        attempt(l, x, x, r);
    }
}

/// 先根据合法劣化移动的接受率校准温度，再从最优解多轮重热。
/// 如果初始费用超限，先执行同一邻域上的费用退火。
void search(bool minimizeCost) {
    cheap = minimizeCost;
    restore();
    record = current;
    if (cheap && cost <= budget) return;

    double begin = elapsed();
    double available = SEARCH_MS - begin;
    if (available <= 0) return;
    int parts = cheap ? 16 : 4 + 600 / n;
    double tuneEnd = begin + available * min(0.025, 0.20 / parts);
    double hot = cheap ? 0.03 * cost / n : 0.17 / n;
    worse = accepted = 0;

    for (int round = 0; round < parts - 1; ++round) {
        restore();
        double from = round ? begin + available * (round + 1) / parts : tuneEnd;
        double until = begin + available * (round + 2) / parts;
        double scale = round == 0 ? 1.0 :
                       round % 3 == 1 ? 0.56 :
                       round % 3 == 2 ? 0.78 : 0.36;

        while (true) {
            double now = elapsed();
            if (now >= until) break;
            tuning = now < tuneEnd;
            double t = clamp((now - from) / (until - from), 0.0, 1.0);
            temperature = tuning ? hot :
                hot * scale * (1.0 - t) * (1.0 - 0.72 * t);

            for (int k = 0; k < 1024; ++k) {
                if (!cheap && pick(100) < 46) guidedMove();
                else randomMove();
            }
            if (cheap && record >= -double(budget)) return;
            if (tuning && worse >= 512) {
                double ratio = 0.045 * (worse + 20.0) / (accepted + 1.0);
                hot *= exp(clamp(0.18 * log(ratio), -0.55, 0.55));
                worse = accepted = 0;
            }
        }
    }
}

/// 完成预处理、可行解构造和限时优化，输出历史最优排列。
int solve() {
    started = Clock::now();
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    readInput();
    tighten();
    initialize();

    if (n > 1) {
        buildCandidates();
        for (int i = 0; i < 16384; ++i)
            noise[i] = -log((i + 0.5) / 16384.0);
        search(true);
        if (elapsed() < SEARCH_MS) search(false);
    }
    for (int i = 1; i <= n; ++i)
        cout << best[i] << (i == n ? '\n' : ' ');
    return 0;
}
}

/// 程序入口。
int main() {
    return routing::solve();
}