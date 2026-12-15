#pragma GCC optimize("O3")
#include <bits/stdc++.h>

#ifndef SEARCH_MS
#define SEARCH_MS 4500
#endif

/*
  主要改进：
  1. 使用独立命名空间，避免与 C++23 标准库的 movable 等名称冲突。
  2. 利用传递闭包和祖先、后继的窗口收紧位置限制。
  3. 通过饱和截止区间构造拓扑序，结合双序列合并 DP 降低费用。
  4. 使用精确整数增量维护费用、收益和风险，按对数得分退火。
  5. 增加稀疏位置 DP、连续块 DP、多边重连以及自适应重热。
  6. 独立保存最低费用解和最高分可行解，输出前重新核验。
  搜索为启发式算法，极紧预算下不能保证找到可行解。
  本程序经过静态检查，未实际编译或测分。
*/

namespace routing {
using namespace std;

using ll = long long;
using ull = unsigned long long;
using Timer = chrono::steady_clock;

const auto startup = Timer::now();
constexpr int N = 504;
constexpr int FAN = 48;
constexpr ll INF = (1LL << 62);
constexpr double NEG = -1e100;
constexpr double LIMIT =
    SEARCH_MS >= 300 ? SEARCH_MS - 9.0 : SEARCH_MS * .95;

/** 返回从程序启动到当前时刻的毫秒数。 */
inline double elapsed() {
    return chrono::duration<double, milli>(
        Timer::now() - startup).count();
}

struct Reader {
    static constexpr int CAP = 65536;
    char buffer[CAP];
    int pos = 0, len = 0;

    /** 使用缓冲区读取下一个字符。 */
    inline int get() {
        if (pos == len) {
            len = int(fread(buffer, 1, CAP, stdin));
            pos = 0;
            if (!len) return -1;
        }
        return buffer[pos++];
    }

    /** 跳过空白并读取非负整数。 */
    inline ll integer() {
        int c = get();
        while (c >= 0 && c <= 32) c = get();
        ll x = 0;
        while (c >= '0' && c <= '9') {
            x = x * 10 + c - '0';
            c = get();
        }
        return x;
    }

    /** 将至多三位小数精确读取为千分位整数。 */
    inline int fixed3() {
        int c = get();
        while (c >= 0 && c <= 32) c = get();
        int x = 0;
        while (c >= '0' && c <= '9') {
            x = x * 10 + c - '0';
            c = get();
        }
        x *= 1000;
        if (c == '.') {
            int mul = 100;
            c = get();
            while (c >= '0' && c <= '9') {
                x += (c - '0') * mul;
                mul /= 10;
                c = get();
            }
        }
        return x;
    }
} input;

ull rngState = 0x9e3779b97f4a7c15ULL;

/** 使用 xorshift64* 产生随机整数。 */
inline unsigned random32() {
    ull x = rngState;
    x ^= x >> 12;
    x ^= x << 25;
    x ^= x >> 27;
    rngState = x;
    return unsigned((x * 2685821657736338717ULL) >> 32);
}

/** 生成半开区间 [0,k) 中的随机整数。 */
inline int pick(int k) {
    return int((ull(random32()) * unsigned(k)) >> 32);
}

/** 生成开区间 (0,1) 中的随机实数。 */
inline double unitRandom() {
    return (random32() + .5) / 4294967296.0;
}

struct Arc {
    int gain, risk;
};

struct Plan {
    int a[N]{};
    ll cost = INF;
    int value = 0, risk = 0;
    double score = NEG;
};

int n, initialLength, edgeCount;
ll budget, baseCost;
double invBudget;
int quality, volume[N], price[N];
int lowPos[N], highPos[N];
Arc arc[N][N];

vector<int> incoming[N], outgoing[N], topo;
bitset<N> ancestors[N], descendants[N];
bool allowed[N][N], hasWindows;

int flexibleTasks[N], flexibleCount;
double smithRank[N], typicalCost, meanWidth;
double estimatedValue, spread;
double weight[N][N], rowBest[N], colBest[N];
int candidate[2][N][FAN], candidateSize[2][N];
double exponentialTable[16384];

Plan best, cheapest, current;

/** 读取实例并将与排列无关的费用预先合并。 */
void readInput() {
    n = int(input.integer());
    initialLength = int(input.integer());
    budget = input.integer();
    invBudget = 1.0 / double(budget);

    for (int i = 1; i <= n; ++i) {
        quality += input.fixed3();
        volume[i] = int(input.integer());
        price[i] = int(input.integer());
        int outputPrice = int(input.integer());

        baseCost += ll(initialLength) * price[i]
                  + ll(volume[i]) * outputPrice;

        rngState ^= ull(volume[i] + 7) * (price[i] + 31ULL);
        random32();
    }
    for (int i = 1; i <= n; ++i)
        for (int j = 1; j <= n; ++j)
            arc[i][j].gain = input.fixed3();

    for (int i = 1; i <= n; ++i)
        for (int j = 1; j <= n; ++j)
            arc[i][j].risk = input.fixed3();

    edgeCount = int(input.integer());
    for (int i = 0; i < edgeCount; ++i) {
        int x = int(input.integer());
        int y = int(input.integer());
        outgoing[x].push_back(y);
        incoming[y].push_back(x);
    }
    for (int i = 1; i <= n; ++i) {
        lowPos[i] = int(input.integer());
        highPos[i] = int(input.integer());
        hasWindows |= lowPos[i] != 1 || highPos[i] != n;
    }

    if (!rngState) rngState = 123456789123ULL;

    for (int i = 0; i < 16384; ++i)
        exponentialTable[i] = -log((i + .5) / 16384.0);
}

/** 计算传递闭包并利用祖先和后继的互斥位置收紧窗口。 */
void preprocessGraph() {
    int degree[N]{};

    for (int x = 1; x <= n; ++x) {
        degree[x] = int(incoming[x].size());
        if (!degree[x]) topo.push_back(x);
    }
    for (int i = 0; i < int(topo.size()); ++i) {
        int x = topo[i];
        for (int y : incoming[x]) {
            ancestors[x] |= ancestors[y];
            ancestors[x].set(y);
            lowPos[x] = max(lowPos[x], lowPos[y] + 1);
        }
        lowPos[x] = max(lowPos[x], 1 + int(ancestors[x].count()));

        for (int y : outgoing[x])
            if (!--degree[y]) topo.push_back(y);
    }

    for (int i = n - 1; i >= 0; --i) {
        int x = topo[i];
        for (int y : outgoing[x]) {
            descendants[x] |= descendants[y];
            descendants[x].set(y);
            highPos[x] = min(highPos[x], highPos[y] - 1);
        }
        highPos[x] = min(highPos[x], n - int(descendants[x].count()));
    }

    for (int x : topo) {
        vector<int> times;
        for (int y = 1; y <= n; ++y)
            if (ancestors[x][y]) times.push_back(lowPos[y]);

        sort(times.begin(), times.end());
        int t = 1;
        for (int release : times) t = max(t, release) + 1;
        lowPos[x] = max(lowPos[x], t);
    }

    for (int i = n - 1; i >= 0; --i) {
        int x = topo[i];
        vector<int> times;
        for (int y = 1; y <= n; ++y)
            if (descendants[x][y]) times.push_back(highPos[y]);

        sort(times.rbegin(), times.rend());
        int t = n;
        for (int deadline : times) t = min(t, deadline) - 1;
        highPos[x] = min(highPos[x], t);
    }

    for (int x = 1; x <= n; ++x) {
        meanWidth += highPos[x] - lowPos[x];
        if (lowPos[x] < highPos[x])
            flexibleTasks[flexibleCount++] = x;
    }
    meanWidth /= n;
}

/** 计算去除公共归一化常数后的真实对数得分。 */
inline double objective(int value, int risk, ll cost) {
    return log(max(.0001, double(value)))
         - .000002 * risk - cost * invBudget;
}

/** 完整核验排列并使用整数重新累计所有计分项。 */
bool measure(Plan &s) {
    bool seen[N]{};
    ll cost = baseCost;
    int length = 0, value = quality, risk = 0;
    s.a[0] = s.a[n + 1] = 0;

    for (int i = 1; i <= n; ++i) {
        int x = s.a[i];
        if (x < 1 || x > n || seen[x]) return false;
        if (i < lowPos[x] || i > highPos[x]) return false;

        for (int y : incoming[x])
            if (!seen[y]) return false;

        seen[x] = true;
        cost += ll(length) * price[x];
        length += volume[x];

        Arc e = arc[s.a[i - 1]][x];
        value += e.gain;
        risk += e.risk;
    }

    s.cost = cost;
    s.value = value;
    s.risk = risk;
    s.score = objective(value, risk, cost);
    return true;
}

/** 分别维护最低费用排列与预算内最高分排列。 */
inline void remember(const Plan &s) {
    if (s.cost < cheapest.cost ||
        (s.cost == cheapest.cost && s.score > cheapest.score))
        cheapest = s;

    if (s.cost <= budget && s.score > best.score)
        best = s;
}

/** 按 Smith 比率排序并估计单个任务对的费用变化尺度。 */
void prepareCosts() {
    vector<int> ids(n);
    iota(ids.begin(), ids.end(), 1);

    sort(ids.begin(), ids.end(), [](int x, int y) {
        ll d = ll(volume[x]) * price[y]
             - ll(volume[y]) * price[x];
        return d ? d < 0 : x < y;
    });

    for (int i = 0; i < n; ++i)
        smithRank[ids[i]] = (i + .5) / n;

    ll total = 0;
    for (int i = 1; i <= n; ++i)
        for (int j = 1; j < i; ++j)
            total += llabs(ll(volume[i]) * price[j]
                         - ll(volume[j]) * price[i]);

    typicalCost = max(1.0, total * 2.0 / max(1, n * (n - 1)));
}

/** 过滤不可能的相邻关系，按风险和替代机会建立双向候选表。 */
void prepareCandidates() {
    estimatedValue = quality * .001;

    for (int i = 1; i <= n; ++i) {
        int count = 0;
        double sum = 0, mx = 0;
        for (int j = 1; j <= n; ++j) {
            if (i == j || ancestors[i][j]) continue;
            if ((descendants[i] & ancestors[j]).any()) continue;

            int l = max(lowPos[i], lowPos[j] - 1);
            int r = min(highPos[i], highPos[j] - 1);
            int shared = int(ancestors[j][i]);

            l = max(l, 1 + int((ancestors[i] | ancestors[j]).count())
                         - shared);
            r = min(r, n - 1 - int((descendants[i] | descendants[j]).count())
                         + shared);

            if (l > r) continue;

            allowed[i][j] = true;
            double gain = arc[i][j].gain * .001;
            sum += gain;
            mx = max(mx, gain);
            ++count;
        }

        if (count)
            estimatedValue += .80 * mx + .20 * sum / count;
    }
    estimatedValue = max(1.0, estimatedValue);

    double rowMean[N]{}, colMean[N]{};
    int rowCount[N]{}, colCount[N]{};
    int count = 0;
    double sum = 0;

    for (int i = 1; i <= n; ++i)
        rowBest[i] = colBest[i] = NEG;

    for (int i = 1; i <= n; ++i) {
        for (int j = 1; j <= n; ++j) {
            Arc e = arc[i][j];
            double u = e.gain * .001 - estimatedValue * .000002 * e.risk;
            weight[i][j] = u;

            if (!allowed[i][j]) continue;

            rowBest[i] = max(rowBest[i], u);
            colBest[j] = max(colBest[j], u);
            rowMean[i] += u;
            colMean[j] += u;
            ++rowCount[i];
            ++colCount[j];
            ++count;
            sum += u;
        }
    }

    for (int i = 1; i <= n; ++i) {
        if (!rowCount[i]) rowBest[i] = 0;
        if (!colCount[i]) colBest[i] = 0;
        rowMean[i] /= max(1, rowCount[i]);
        colMean[i] /= max(1, colCount[i]);
    }

    double variance = 0;
    double mean = sum / max(1, count);

    for (int i = 1; i <= n; ++i)
        for (int j = 1; j <= n; ++j)
            if (allowed[i][j]) {
                double v = weight[i][j] - .87 * (rowMean[i] + colMean[j])
                         + .74 * mean;
                variance += v * v;
            }

    spread = sqrt(variance / max(1, count));
    spread = max(spread, typicalCost * estimatedValue * invBudget
                         * (.7 + .29 * sqrt(meanWidth)));
    spread = max(.00001, spread);

    for (int dir = 0; dir < 2; ++dir) {
        for (int i = 1; i <= n; ++i) {
            vector<pair<double, int>> list;
            list.reserve(n);

            for (int j = 1; j <= n; ++j) {
                int x = dir ? j : i;
                int y = dir ? i : j;
                if (!allowed[x][y]) continue;

                double alternative = dir
                    ? .54 * rowBest[j] + .28 * rowMean[j]
                    : .54 * colBest[j] + .28 * colMean[j];

                double distance = abs(smithRank[i] - smithRank[j]);
                double penalty = min(.38 * spread,
                    typicalCost * estimatedValue * invBudget * n * .085);

                double rank = weight[x][y] - alternative - penalty * distance;
                list.emplace_back(rank, j);
            }

            int size = min(FAN, int(list.size()));
            partial_sort(list.begin(), list.begin() + size, list.end(),
                         greater<pair<double, int>>());

            candidateSize[dir][i] = size;
            for (int k = 0; k < size; ++k)
                candidate[dir][i][k] = list[k].second;
        }
    }
}

/** 在最早饱和截止区间内选择就绪任务，支持双向构造。 */
Plan constructOrder(bool backward, int mode) {
    Plan s;
    int degree[N]{}, release[N]{}, due[N]{}, counts[N]{};
    double key[N]{};

    for (int x = 1; x <= n; ++x) {
        degree[x] = int((backward ? outgoing[x] : incoming[x]).size());
        release[x] = backward ? n + 1 - highPos[x] : lowPos[x];
        due[x] = backward ? n + 1 - lowPos[x] : highPos[x];

        ++counts[due[x]];
        key[x] = backward ? 1 - smithRank[x] : smithRank[x];

        if (mode == 1)
            key[x] = due[x] + .35 * key[x];
        if (mode == 3)
            key[x] = .5 * (release[x] + due[x]) + .8 * key[x];
    }

    if (mode == 2 || mode >= 6) {
        for (int i = 0; i < n; ++i) {
            int x = topo[backward ? i : n - 1 - i];
            const auto &next = backward ? incoming[x] : outgoing[x];

            double priority = key[x];
            for (int y : next)
                priority = min(priority, key[y]);

            key[x] = .41 * key[x] + .59 * priority;
        }
    }

    if (mode >= 6)
        for (int i = 1; i <= n; ++i)
            key[i] += .24 * unitRandom();

    int last = 0;
    for (int t = 1; t <= n; ++t) {
        int limit = t, need = counts[t];

        while (limit < n && need < limit - t + 1)
            need += counts[++limit];

        int chosen = 0;
        double minimum = 1e100;

        for (int x = 1; x <= n; ++x) {
            if (degree[x] || release[x] > t || due[x] > limit)
                continue;

            double v = key[x];
            if (mode >= 4 && last) {
                double w = backward ? weight[x][last] : weight[last][x];
                double correction = backward ? rowBest[x] : colBest[x];
                double factor = mode == 4 ? 3.3 : mode == 5 ? .85 : 1.65;

                v = v * factor - (w - .48 * correction) / spread;
            }

            if (v < minimum) {
                minimum = v;
                chosen = x;
            }
        }

        if (!chosen) return Plan{};

        s.a[backward ? n + 1 - t : t] = chosen;
        degree[chosen] = -1;
        --counts[due[chosen]];
        last = chosen;

        const auto &next = backward ? incoming[chosen] : outgoing[chosen];
        for (int x : next) --degree[x];
    }

    if (measure(s)) remember(s);
    return s;
}

unsigned requiredMask[N];
int enumerationSteps;

/** 对小规模实例枚举全部合法排列并按预算剪枝。 */
bool enumerateSmall(Plan &s, int t, unsigned used, ll cost,
                    int length, int value, int risk) {
    if ((++enumerationSteps & 4095) == 0 && elapsed() >= LIMIT)
        return false;

    if (t > n) {
        s.cost = cost;
        s.value = value;
        s.risk = risk;
        s.score = objective(value, risk, cost);
        remember(s);
        return true;
    }

    unsigned rest = ((1u << n) - 1) ^ used;
    while (rest) {
        int b = __builtin_ctz(rest);
        rest &= rest - 1;
        int x = b + 1;

        if (lowPos[x] > t || highPos[x] < t ||
            (requiredMask[x] & ~used)) continue;

        ll nc = cost + ll(length) * price[x];
        if (nc > budget) continue;

        Arc e = arc[s.a[t - 1]][x];
        s.a[t] = x;

        if (!enumerateSmall(s, t + 1, used | (1u << b), nc,
                            length + volume[x], value + e.gain, risk + e.risk))
            return false;
    }
    return true;
}

/** 使用子集 DP 求较小实例的最低费用合法拓扑序。 */
void exactCostSearch() {
    if (n > 22 || best.cost <= budget || elapsed() >= LIMIT)
        return;

    int states = 1 << n;
    vector<ll> dp(states, INF);
    vector<int> length(states);
    vector<unsigned char> parent(states);

    dp[0] = baseCost;

    for (int mask = 0; mask < states; ++mask) {
        if ((mask & 8191) == 0 && elapsed() >= LIMIT) return;

        if (mask) {
            int b = __builtin_ctz(unsigned(mask));
            length[mask] = length[mask & (mask - 1)] + volume[b + 1];
        }
        if (dp[mask] > budget) continue;

        int t = __builtin_popcount(unsigned(mask)) + 1;
        unsigned remaining = unsigned(states - 1) ^ unsigned(mask);

        while (remaining) {
            int b = __builtin_ctz(remaining);
            remaining &= remaining - 1;
            int x = b + 1;

            if (t < lowPos[x] || t > highPos[x] ||
                (requiredMask[x] & ~unsigned(mask))) continue;

            ll nc = dp[mask] + ll(length[mask]) * price[x];
            int dest = mask | (1 << b);

            if (nc <= budget && nc < dp[dest]) {
                dp[dest] = nc;
                parent[dest] = static_cast<unsigned char>(x);
            }
        }
    }

    if (dp.back() <= budget) {
        Plan s;
        int mask = states - 1;
        for (int i = n; i >= 1; --i) {
            s.a[i] = parent[mask];
            mask ^= 1 << (s.a[i] - 1);
        }
        if (measure(s)) remember(s);
    }
}

double mergeDP[N][N][2];
unsigned char mergeTrace[N][N][2];

/** 将两条保序子序列最优交织，允许任务跨越长距离障碍。 */
Plan mergeSearch(const Plan &seed, const Plan &donor, int mode,
                 bool costOnly, double costFactor, double endTime) {
    if (elapsed() >= endTime) return seed;

    int side[N]{}, rankInSide[N]{}, required[N]{};
    int seq[2][N]{}, cnt[2]{}, prefix[2][N]{};

    int color = pick(2);
    int changeRate = 12 + pick(35);
    double threshold = .25 + .5 * unitRandom();

    for (int i = 1; i <= n; ++i) {
        int x = seed.a[i];

        if (mode == 0) color = pick(2);
        else if (mode == 1) {
            if (pick(100) < changeRate) color ^= 1;
        } else if (mode == 2) {
            color = smithRank[x] > threshold;
        } else if (mode == 3) {
            color = highPos[x] - lowPos[x] > meanWidth * threshold;
        } else {
            color = (i + mode) & 1;
        }
        side[x] = color;
    }

    for (int d = 0; d < 2; ++d) {
        const Plan &source = d == 0 ? seed : donor;
        for (int i = 1; i <= n; ++i) {
            int x = source.a[i];
            if (side[x] != d) continue;

            int k = ++cnt[d];
            seq[d][k] = x;
            rankInSide[x] = k;
            prefix[d][k] = prefix[d][k - 1] + volume[x];
        }
    }

    if (!cnt[0] || !cnt[1]) return seed;

    for (int x = 1; x <= n; ++x)
        for (int y : incoming[x])
            if (side[x] != side[y])
                required[x] = max(required[x], rankInSide[y]);

    double scale = max(.001, seed.value * .001);
    double priceWeight = costOnly ? 1.0 : scale * invBudget * costFactor;

    auto link = [&](int x, int y) {
        if (costOnly) return 0.0;
        Arc e = arc[x][y];
        return .001 * e.gain - .000002 * scale * e.risk;
    };

    int na = cnt[0], nb = cnt[1];
    mergeDP[0][0][0] = mergeDP[0][0][1] = 0;

    for (int i = 0; i <= na; ++i) {
        if ((i & 31) == 0 && elapsed() >= endTime) return seed;

        for (int j = 0; j <= nb; ++j) {
            if (!i && !j) continue;

            int t = i + j;
            mergeDP[i][j][0] = mergeDP[i][j][1] = NEG;

            if (i) {
                int x = seq[0][i];
                if (lowPos[x] <= t && t <= highPos[x] && required[x] <= j) {
                    double a = mergeDP[i - 1][j][0] + link(seq[0][i - 1], x);
                    double b = mergeDP[i - 1][j][1] + link(seq[1][j], x);
                    double v = max(a, b);

                    if (v > NEG * .5) {
                        int length = prefix[0][i - 1] + prefix[1][j];
                        mergeDP[i][j][0] = v - priceWeight * length * price[x];
                        mergeTrace[i][j][0] = b > a;
                    }
                }
            }

            if (j) {
                int x = seq[1][j];
                if (lowPos[x] <= t && t <= highPos[x] && required[x] <= i) {
                    double a = mergeDP[i][j - 1][0] + link(seq[0][i], x);
                    double b = mergeDP[i][j - 1][1] + link(seq[1][j - 1], x);
                    double v = max(a, b);

                    if (v > NEG * .5) {
                        int length = prefix[0][i] + prefix[1][j - 1];
                        mergeDP[i][j][1] = v - priceWeight * length * price[x];
                        mergeTrace[i][j][1] = b > a;
                    }
                }
            }
        }
    }

    int i = na, j = nb;
    int d = mergeDP[i][j][1] > mergeDP[i][j][0];
    if (mergeDP[i][j][d] < NEG * .5) return seed;

    Plan result;
    for (int t = n; t >= 1; --t) {
        int prev = mergeTrace[i][j][d];
        result.a[t] = d ? seq[1][j--] : seq[0][i--];
        d = prev;
    }

    if (measure(result)) {
        remember(result);
        return result;
    }
    return seed;
}

// 前瞻 DP 的状态由首个未执行块、后续已执行块和末块组成。
constexpr int MAXW = 12;
constexpr int MASKS = 1 << MAXW;
constexpr int DIM = MAXW * 2 + 2;
constexpr int RING = MAXW + 2;

unsigned char traceDP[N][MASKS][DIM];
unsigned activeDP[RING][MASKS];
double scoreDP[RING][MASKS][DIM];
int sumVolumeDP[MASKS], positionDP[MASKS];

struct Block {
    int l, r, p, o, first, last, need;
};

/** 在连续块或稀疏位置上用有限前瞻 DP 同时调整多个任务。 */
void improveDP(const Plan &seed, int width, int group,
               bool costOnly, double costFactor, double endTime) {
    if (elapsed() >= endTime || seed.cost == INF) return;

    Block block[N]{};
    int owner[N]{}, oldPos[N]{};
    int gapO[N]{}, gapP[N]{};
    bool sparse = group < 0;
    int m = 0;

    for (int i = 1; i <= n; ++i)
        oldPos[seed.a[i]] = i;

    if (sparse) {
        int fixedO = 0, fixedP = 0;
        int probability = group == -1 ? 57 : group == -2 ? 35 : 76;

        for (int i = 1; i <= n; ++i) {
            int x = seed.a[i];

            bool select = lowPos[x] != highPos[x] &&
                          pick(100) < probability;

            if (!select) {
                fixedO += volume[x];
                fixedP += price[x];
                continue;
            }

            owner[x] = ++m;
            Block &b = block[m];
            b.l = b.r = i;
            b.p = price[x];
            b.o = volume[x];
            b.first = lowPos[x];
            b.last = highPos[x];
            gapO[m] = fixedO;
            gapP[m] = fixedP;
        }

        // 未选中的任务位置固定，直接转化为选中任务的位置界。
        for (int k = 1; k <= m; ++k) {
            Block &b = block[k];
            int x = seed.a[b.l];
            for (int y : incoming[x])
                if (!owner[y]) b.first = max(b.first, oldPos[y] + 1);

            for (int y : outgoing[x])
                if (!owner[y]) b.last = min(b.last, oldPos[y] - 1);
        }
    } else {
        for (int i = 1; i <= n;) {
            int j = i;

            if (group > 1) {
                while (j < n && j - i < 4 * group) {
                    int x = seed.a[j], y = seed.a[j + 1];
                    double loss = (.5 * (rowBest[x] + colBest[y])
                                  - weight[x][y]) / spread;

                    double cut = costOnly
                        ? 1.0 / group
                        : clamp((.64 + .68 * loss) / group, .04, .93);

                    if (unitRandom() < cut) break;
                    ++j;
                }
            }

            Block &b = block[++m];
            b.l = i;
            b.r = j;
            b.first = 1;
            b.last = n;

            for (int t = i; t <= j; ++t) {
                int x = seed.a[t];
                owner[x] = m;
                b.p += price[x];
                b.o += volume[x];
                b.first = max(b.first, lowPos[x] - (t - i));
                b.last = min(b.last, highPos[x] - (t - i));
            }
            i = j + 1;
        }
    }

    if (m < 2) return;

    int w = min({width, MAXW, m - 1});
    int center = w + 1;

    for (int y = 1; y <= n; ++y) {
        if (!owner[y]) continue;
        for (int x : incoming[y]) {
            if (!owner[x]) continue;
            int diff = owner[y] - owner[x];
            if (diff > 0 && diff <= w)
                block[owner[y]].need |= 1 << diff;
        }
    }

    memset(activeDP, 0, sizeof(activeDP));
    activeDP[1][0] = 1u << w;
    scoreDP[1][0][w] = 0;

    int prefixVolume = 0;
    double scale = max(.001, seed.value * .001);
    double priceWeight = costOnly ? 1.0 : scale * invBudget * costFactor;

    auto edgeValue = [&](int x, int y) {
        if (costOnly) return 0.0;
        Arc e = arc[x][y];
        return .001 * e.gain - .000002 * scale * e.risk;
    };

    int finish = m + 1;

    for (int b = 1; b <= m; ++b) {
        // 超时时可回溯已完成的完整前缀，保留原有后缀。
        if (elapsed() >= endTime) {
            finish = b;
            break;
        }

        int cap = min(w, m - b);
        int bound = 1 << cap;
        int row = b % RING;

        int need[MAXW + 1]{};
        double transition[MAXW + 1][DIM]{};
        double fixedGain[MAXW + 1][MAXW + 1]{};
        bool usePrevious[MAXW + 1]{};

        for (int d = 0; d <= cap; ++d) {
            const Block &v = block[b + d];

            for (int h = 0; h < d; ++h)
                if (v.need & (1 << (d - h))) need[d] |= 1 << h;

            int y = seed.a[v.l];

            if (!costOnly) {
                for (int t = 0; t <= 2 * w + 1; ++t) {
                    int previous = b + t - center;
                    if (previous < 0 || previous > m) continue;

                    int x = previous ? seed.a[block[previous].r] : 0;
                    transition[d][t] = edgeValue(x, y);
                }
            }

            if (sparse) {
                for (int h = 0; h <= cap; ++h) {
                    int index = b + h;
                    int slot = block[index].l;

                    usePrevious[h] = index > 1 &&
                                     block[index - 1].l + 1 == slot;

                    double extra = priceWeight *
                        (double(gapP[index]) * v.o
                         - double(gapO[index]) * v.p);

                    if (!usePrevious[h])
                        extra += edgeValue(seed.a[slot - 1], y);

                    if (index == m || block[index + 1].l != slot + 1)
                        extra += edgeValue(y, seed.a[slot + 1]);

                    fixedGain[d][h] = extra;
                }
            }
        }

        sumVolumeDP[0] = prefixVolume;
        positionDP[0] = block[b].l;

        for (int mask = 0; mask < bound; ++mask) {
            if (mask) {
                int pm = mask & (mask - 1);
                int h = __builtin_ctz(unsigned(mask)) + 1;
                const Block &added = block[b + h];

                sumVolumeDP[mask] = sumVolumeDP[pm] + added.o;
                positionDP[mask] = positionDP[pm] + added.r - added.l + 1;
            }

            unsigned reached = activeDP[row][mask];
            if (!reached) continue;
            activeDP[row][mask] = 0;

            int occupied = mask << 1;
            int h = sparse ? __builtin_popcount(unsigned(mask)) : 0;
            int slot = sparse ? block[b + h].l : positionDP[mask];

            bool shared = costOnly || (sparse && !usePrevious[h]);
            double sharedBest = NEG;
            int sharedSource = 0;

            if (shared) {
                unsigned bits = reached;
                while (bits) {
                    int p = __builtin_ctz(bits);
                    bits &= bits - 1;
                    double v = scoreDP[row][mask][p];
                    if (v > sharedBest)
                        sharedBest = v, sharedSource = p;
                }
            }

            unsigned choices = unsigned((bound * 2 - 1) ^ occupied);

            while (choices) {
                int d = __builtin_ctz(choices);
                choices &= choices - 1;

                const Block &v = block[b + d];

                if (slot < v.first || slot > v.last ||
                    (need[d] & ~occupied)) continue;

                double bestValue = sharedBest;
                int source = sharedSource;

                if (!shared) {
                    unsigned bits = reached;
                    while (bits) {
                        int p = __builtin_ctz(bits);
                        bits &= bits - 1;

                        double f = scoreDP[row][mask][p]
                                 + transition[d][p];

                        if (f > bestValue)
                            bestValue = f, source = p;
                    }
                }

                int nb = b, nm, last;
                if (d) {
                    nm = mask | (1 << (d - 1));
                    last = center + d;
                } else {
                    int skip = 1 + __builtin_ctz(~unsigned(mask));
                    nb += skip;
                    nm = mask >> skip;
                    last = center - skip;
                }

                int nr = nb % RING;
                bestValue -= priceWeight * sumVolumeDP[mask] * v.p;
                if (sparse) bestValue += fixedGain[d][h];

                // 纯费用模式下，末块身份不会影响后续最优费用。
                if (costOnly && activeDP[nr][nm]) {
                    int old = __builtin_ctz(activeDP[nr][nm]);
                    if (scoreDP[nr][nm][old] >= bestValue) continue;
                    activeDP[nr][nm] = 0;
                }

                activeDP[nr][nm] |= 1u << last;
                scoreDP[nr][nm][last] = bestValue;
                traceDP[nb][nm][last] = static_cast<unsigned char>(source);
            }
        }

        prefixVolume += block[b].o;
    }

    if (finish <= 1) return;

    int b = finish, mask = 0, last = -1;
    unsigned bits = activeDP[b % RING][0];
    double maximum = NEG;

    while (bits) {
        int t = __builtin_ctz(bits);
        bits &= bits - 1;
        int g = b + t - center;
        if (g < 1 || g >= b) continue;

        double f = scoreDP[b % RING][0][t];

        if (b <= m && (!sparse || block[b - 1].r + 1 == block[b].l))
            f += edgeValue(seed.a[block[g].r], seed.a[block[b].l]);

        if (f > maximum) maximum = f, last = t;
    }

    if (last < 0) return;

    Plan result = seed;
    int at = block[finish - 1].r;

    for (int step = finish - 1; step >= 1; --step) {
        int previous = traceDP[b][mask][last];
        int g = b + last - center;

        if (g < 1 || g >= finish || g == b) return;

        if (sparse) {
            result.a[block[step].l] = seed.a[block[g].l];
        } else {
            for (int i = block[g].r; i >= block[g].l; --i)
                result.a[at--] = seed.a[i];
        }

        if (g < b) {
            int skip = b - g;
            mask = (mask << skip) | ((1 << (skip - 1)) - 1);
            b = g;
        } else {
            mask ^= 1 << (g - b - 1);
        }
        last = previous;
    }

    if ((sparse || at == 0) && measure(result))
        remember(result);
}

int positionOf[N], prefixP[N], prefixO[N];
int leftSlack[N], rightSlack[N];
int bucketLeft[N], bucketRight[N], temporary[N];

unsigned versionId = 1, boundsVersion[N];
int lowerBound[N], upperBound[N];

double temperature, excessPenalty;
bool minimizingCost;
int acceptedChanges;

/** 更新发生移动区间的逆排列、费用前缀和和窗口余量。 */
void refresh(int l, int r) {
    ++versionId;

    for (int i = l; i <= r; ++i) {
        int x = current.a[i];
        positionOf[x] = i;
        prefixP[i] = prefixP[i - 1] + price[x];
        prefixO[i] = prefixO[i - 1] + volume[x];
        leftSlack[i] = i - lowPos[x];
        rightSlack[i] = highPos[x] - i;
    }

    if (!hasWindows) return;

    for (int b = l >> 4; b <= (r >> 4); ++b) {
        int a = N, c = N;
        int end = min(n, b * 16 + 15);

        for (int i = max(1, b * 16); i <= end; ++i) {
            a = min(a, leftSlack[i]);
            c = min(c, rightSlack[i]);
        }

        bucketLeft[b] = a;
        bucketRight[b] = c;
    }
}

/** 载入完整解并重建局部搜索索引。 */
void activate(const Plan &s) {
    current = s;
    current.a[0] = current.a[n + 1] = 0;
    refresh(1, n);
}

/** 缓存任务在当前拓扑序中保持邻接约束的移动范围。 */
inline void getBounds(int x) {
    if (boundsVersion[x] == versionId) return;

    int l = lowPos[x], r = highPos[x];
    for (int y : incoming[x]) l = max(l, positionOf[y] + 1);
    for (int y : outgoing[x]) r = min(r, positionOf[y] - 1);

    lowerBound[x] = l;
    upperBound[x] = r;
    boundsVersion[x] = versionId;
}

/** 利用分块最小值判断连续区间平移后是否满足所有窗口。 */
inline bool fits(int l, int r, int shift) {
    if (!hasWindows || !shift || l > r) return true;

    const int *a = shift > 0 ? rightSlack : leftSlack;
    const int *b = shift > 0 ? bucketRight : bucketLeft;
    int d = abs(shift);

    while (l <= r && (l & 15))
        if (a[l++] < d) return false;

    while (l + 15 <= r) {
        if (b[l >> 4] < d) return false;
        l += 16;
    }

    while (l <= r)
        if (a[l++] < d) return false;

    return true;
}

/** 检查三个连续块由 ABC 重排为 CBA 的跨块约束。 */
inline bool legalExchange(int i, int j, int k, int l) {
    int *a = current.a;
    int x = j - i, z = l - k;
    int u = a[j], v = a[k + 1];

    getBounds(u);
    if (upperBound[u] < l) return false;
    getBounds(v);
    if (lowerBound[v] > i + 1) return false;

    if (hasWindows) {
        if (x > 1 && !fits(i + 1, j - 1, l - j)) return false;
        if (z > 1 && !fits(k + 2, l, i - k)) return false;
        if (x != z && !fits(j + 1, k, z - x)) return false;
    }

    if (!edgeCount) return true;

    if (x > 1 && (j != k || x <= z)) {
        for (int t = i + 1; t < j; ++t)
            for (int y : outgoing[a[t]]) {
                int p = positionOf[y];
                if (j < p && p <= l) return false;
            }
    }

    if (z > 1 && (j != k || z < x)) {
        for (int t = k + 2; t <= l; ++t)
            for (int y : incoming[a[t]]) {
                int p = positionOf[y];
                if (i < p && p <= k) return false;
            }
    }
    return true;
}

/** 通过预计算的指数分布阈值执行退火接受判定。 */
inline bool acceptLoss(double loss) {
    if (loss < 0) return true;
    if (temperature <= 0) return false;
    return loss <= temperature * exponentialTable[random32() & 16383];
}

/** 使用精确费用增量和真实对数目标判断新状态是否可接受。 */
inline bool acceptState(ll nc, int nv, int nr, double &newScore) {
    if (minimizingCost) {
        if (!acceptLoss(double(nc - current.cost))) return false;
        newScore = objective(nv, nr, nc);
        return true;
    }

    if (nc > budget && excessPenalty <= 0) return false;

    newScore = objective(nv, nr, nc);
    double loss = current.score - newScore;

    if (excessPenalty > 0) {
        ll before = max(0LL, current.cost - budget);
        ll after = max(0LL, nc - budget);
        loss += excessPenalty * (after - before) * invBudget;
    }

    double scale = max(1.0, (current.value + nv) * .0005);
    return acceptLoss(loss * scale);
}

/** 统一实现插入、旋转与变长块交换，延迟执行昂贵的约束检查。 */
inline bool tryExchange(int i, int j, int k, int l) {
    if (i < 0 || i >= j || j > k || k >= l || l > n)
        return false;

    int *a = current.a;
    int x = j - i, y = k - j, z = l - k;

    if (highPos[a[j]] < l || lowPos[a[k + 1]] > i + 1)
        return false;

    ll dc = ll(prefixO[l] - prefixO[j]) * (prefixP[k] - prefixP[i])
          - ll(prefixO[k] - prefixO[i]) * (prefixP[l] - prefixP[j]);

    ll nc = current.cost + dc;

    if (!minimizingCost && nc > budget && excessPenalty <= 0)
        return false;

    int nv = current.value, nr = current.risk;

    auto change = [&](int p, int q, int sign) {
        Arc e = arc[a[p]][a[q]];
        nv += sign * e.gain;
        nr += sign * e.risk;
    };

    change(i, i + 1, -1);
    change(j, j + 1, -1);
    change(l, l + 1, -1);
    change(i, k + 1, 1);
    change(j, l + 1, 1);

    if (j == k) {
        change(l, i + 1, 1);
    } else {
        change(k, k + 1, -1);
        change(l, j + 1, 1);
        change(k, i + 1, 1);
    }

    double newScore;
    if (!acceptState(nc, nv, nr, newScore)) return false;
    if (!legalExchange(i, j, k, l)) return false;

    if (x == z) {
        for (int t = 1; t <= x; ++t)
            swap(a[i + t], a[k + t]);
    } else {
        memcpy(temporary, a + k + 1, z * sizeof(int));
        if (y) memcpy(temporary + z, a + j + 1, y * sizeof(int));
        memcpy(temporary + z + y, a + i + 1, x * sizeof(int));
        memcpy(a + i + 1, temporary, (l - i) * sizeof(int));
    }

    if (dc || nv != current.value || nr != current.risk)
        ++acceptedChanges;

    current.cost = nc;
    current.value = nv;
    current.risk = nr;
    current.score = newScore;
    refresh(i + 1, l);
    remember(current);
    return true;
}

/** 对三个非连续位置进行循环置换，允许越过固定任务。 */
inline bool tryTriple(int i, int j, int k, bool reverseDirection) {
    if (i > j) swap(i, j);
    if (j > k) swap(j, k);
    if (i > j) swap(i, j);

    if (i == j || j == k) return false;

    int p[3] = {i, j, k};
    int old[3] = {current.a[i], current.a[j], current.a[k]};
    int next[3];

    for (int t = 0; t < 3; ++t) {
        int x = old[(t + (reverseDirection ? 2 : 1)) % 3];
        next[t] = x;
        if (p[t] < lowPos[x] || p[t] > highPos[x]) return false;
    }

    ll dc = 0;
    int changedVolume = 0;

    for (int t = 0; t < 3; ++t) {
        int dp = price[next[t]] - price[old[t]];
        int dv = volume[next[t]] - volume[old[t]];

        dc += ll(prefixO[p[t] - 1] + changedVolume) * dp;
        dc += ll(dv) * (prefixP[n] - prefixP[p[t]]);
        changedVolume += dv;
    }

    ll nc = current.cost + dc;
    if (!minimizingCost && nc > budget && excessPenalty <= 0)
        return false;

    auto updated = [&](int pos) {
        if (pos == i) return next[0];
        if (pos == j) return next[1];
        if (pos == k) return next[2];
        return current.a[pos];
    };

    int nv = current.value, nr = current.risk;

    for (int t = 0; t < 3; ++t) {
        int begin = p[t] - 1;
        if (t && p[t - 1] + 1 == p[t]) ++begin;

        for (int q = begin; q <= p[t]; ++q) {
            Arc before = arc[current.a[q]][current.a[q + 1]];
            Arc after = arc[updated(q)][updated(q + 1)];
            nv += after.gain - before.gain;
            nr += after.risk - before.risk;
        }
    }

    double newScore;
    if (!acceptState(nc, nv, nr, newScore)) return false;

    for (int t = 0; t < 3; ++t)
        positionOf[next[t]] = p[t];

    bool legal = true;
    for (int t = 0; t < 3 && legal; ++t) {
        int x = next[t];
        for (int y : incoming[x])
            if (positionOf[y] >= p[t]) legal = false;
        for (int y : outgoing[x])
            if (positionOf[y] <= p[t]) legal = false;
    }

    if (!legal) {
        for (int t = 0; t < 3; ++t)
            positionOf[old[t]] = p[t];
        return false;
    }

    for (int t = 0; t < 3; ++t)
        current.a[p[t]] = next[t];

    if (dc || nv != current.value || nr != current.risk)
        ++acceptedChanges;

    current.cost = nc;
    current.value = nv;
    current.risk = nr;
    current.score = newScore;
    refresh(i, k);
    remember(current);
    return true;
}

/** 对单任务、短链与长链混合采样。 */
inline int blockLength() {
    int r = random32() & 63;
    if (r < 33) return 1;
    if (r < 46) return 2;
    if (r < 54) return 3;
    if (r < 60) return 4 + pick(4);
    return 8 + pick(1 + pick(25));
}

/** 将指定端点移至目标位置，随机选择插入或块交换。 */
inline bool moveEndpoint(int x, int y) {
    if (x == y) return false;

    int len = blockLength();
    bool exchange = pick(100) < 41;
    int other = exchange ? ((random32() & 1) ? len : blockLength()) : 0;

    if (x < y) {
        int i = x - min(x, len);
        int k = exchange ? y - min(y - x, other) : x;
        return tryExchange(i, x, k, y);
    }

    int k = x - 1, l = k + min(n - k, len);
    int j = exchange ? y - 1 + min(x - y, other) : k;
    return tryExchange(y - 1, j, k, l);
}

/** 在任务的可移动区间中按多个距离尺度采样。 */
inline void randomMove() {
    int v = flexibleTasks[pick(flexibleCount)];
    int x = positionOf[v];
    getBounds(v);

    int l = lowerBound[v], r = upperBound[v];
    if (l >= r) return;

    unsigned type = random32() & 15;
    int radius = n;

    if (type < 3) radius = 3;
    else if (type < 6) radius = 10;
    else if (type < 9) radius = 28;
    else if (type < 12) radius = max(12, n / 6);

    l = max(l, x - radius);
    r = min(r, x + radius);

    int y = l + pick(r - l);
    if (y >= x) ++y;

    if (hasWindows && (random32() & 15) == 0) {
        int z = l + pick(r - l + 1);
        tryTriple(x, y, z, random32() & 1);
    } else {
        moveEndpoint(x, y);
    }
}

/** 从双向候选表中偏向高排名地抽取相邻任务。 */
inline int neighbor(int dir, int x) {
    int count = candidateSize[dir][x];
    if (!count) return 0;

    int mode = random32() & 7;
    if (mode < 3) count = min(count, 5);
    else if (mode < 6) count = min(count, 16);

    return candidate[dir][x][pick(count)];
}

/** 从高损失断边出发，尝试引入一条或两条优质有向边。 */
inline void directedMove() {
    int dir = random32() & 1;
    int v = 1 + pick(n);
    const int *a = current.a;

    if ((random32() & 3) != 0) {
        double worst = NEG;
        for (int t = 0; t < 3; ++t) {
            int q = 1 + pick(n), p = positionOf[q];

            double regret = dir
                ? colBest[q] - weight[a[p - 1]][q]
                : rowBest[q] - weight[q][a[p + 1]];

            if (regret > worst) worst = regret, v = q;
        }
    }

    int h = neighbor(dir, v);
    if (!h) return;

    int x = positionOf[dir ? h : v];
    int y = positionOf[dir ? v : h];

    if (x + 1 == y || x == y) return;

    if ((random32() & 7) < 3) {
        int cut = -1;

        if (random32() & 1) {
            int z = neighbor(0, a[y - 1]);
            if (z) cut = positionOf[z] - 1;
        } else {
            int z = neighbor(1, a[x + 1]);
            if (z) cut = positionOf[z];
        }

        if (cut >= 0) {
            if (x < y && cut < x) {
                tryExchange(cut, x, x, y - 1);
                return;
            }
            if (x < y && cut > y - 1) {
                tryExchange(x, y - 1, y - 1, cut);
                return;
            }
            if (x > y && y - 1 < cut && cut < x) {
                tryExchange(y - 1, cut, cut, x);
                return;
            }
        }
    }

    if ((random32() & 15) == 0 && x < n && x + 1 != y) {
        int z = 1 + pick(n);
        tryTriple(x + 1, y, z, random32() & 1);
        return;
    }

    if (x < y) {
        if (random32() & 1) moveEndpoint(y, x + 1);
        else moveEndpoint(x, y - 1);
        return;
    }

    int len = min(blockLength(), x - y);
    bool exchange = pick(100) < 36;

    if (random32() & 1) {
        int i = y - 1, j = i + len;
        if (exchange && x < n)
            tryExchange(i, j, x, x + min(n - x, blockLength()));
        else
            tryExchange(i, j, j, x);
    } else {
        int k = x - len;
        if (exchange && y > 1)
            tryExchange(y - 1 - min(y - 1, blockLength()), y - 1, k, x);
        else
            tryExchange(y - 1, k, k, x);
    }
}

/** 按时间指数降温，并根据实际接受率估计下一轮重热温度。 */
double anneal(double endTime, double hot, double cold, bool costMode,
              bool relaxed, bool learn) {
    double start = elapsed();

    if (start >= endTime || !flexibleCount)
        return .15 * spread;

    double cooling = log(max(1e-12, cold / hot));
    minimizingCost = costMode;

    int attempts[24]{}, accepted[24]{};

    while (true) {
        double now = elapsed();
        if (now >= endTime) break;

        double progress = (now - start) / (endTime - start);
        temperature = hot * exp(cooling * progress);

        if (progress > .978) temperature = 0;

        excessPenalty = 0;
        if (!costMode && relaxed && progress < .80)
            excessPenalty = 1.2 + 42 * progress * progress * progress;

        if (!costMode && excessPenalty == 0 && current.cost > budget)
            activate(best);

        int guided = costMode ? 0 : int(24 + 36 * progress);
        int bin = min(23, int(progress * 24));

        acceptedChanges = 0;

        for (int step = 0; step < 2048; ++step) {
            if (guided && pick(100) < guided) directedMove();
            else randomMove();
        }

        attempts[bin] += 2048;
        accepted[bin] += acceptedChanges;

        if (costMode && best.cost <= budget) break;
    }

    minimizingCost = false;
    temperature = excessPenalty = 0;

    double result = .15 * spread;

    if (learn) {
        double error = 1e100;
        double target = .0015 + .000004 * n;

        for (int k = 2; k < 22; ++k) {
            if (attempts[k] < 2048) continue;

            double rate = (accepted[k] + 1.0) / (attempts[k] + 512.0);
            double diff = abs(log(rate / target));

            if (diff < error) {
                error = diff;
                result = hot * exp(cooling * (k + .5) / 24);
            }
        }

        result = clamp(result, .045 * spread, .34 * spread);
        result = sqrt(result * (.15 * spread));
    }
    return result;
}

/** 交替使用保序合并、前瞻 DP 和纯费用退火寻找预算可行解。 */
void repairBudget() {
    if (best.cost <= budget) return;

    exactCostSearch();

    int round = 0;
    while (best.cost > budget && elapsed() < LIMIT && flexibleCount) {
        double now = elapsed();
        double mergeEnd = min(LIMIT, now + 24 + n * .04);

        for (int i = 0; i < 20 && elapsed() < mergeEnd; ++i) {
            Plan seed = cheapest;
            mergeSearch(seed, seed, (i + round) % 5, true, 1, mergeEnd);
            if (best.cost <= budget) return;
        }

        int w = n > 250 ? 10 : n > 100 ? 11 : 12;
        static constexpr int groups[] = {1, -1, 2, 1, -2, 3};

        Plan seed = cheapest;
        improveDP(seed, w, groups[round % 6], true, 1,
                  min(LIMIT, elapsed() + 130));

        if (best.cost <= budget || elapsed() >= LIMIT) break;

        Plan start = cheapest;

        if (round % 4 == 3) {
            Plan alternative = constructOrder(random32() & 1, 6);
            if (alternative.cost < INF) start = alternative;
        }

        if (best.cost <= budget) break;

        activate(start);
        double hot = typicalCost *
            (round % 3 == 0 ? 1.35 : round % 3 == 1 ? 5.0 : .42);

        anneal(min(LIMIT, elapsed() + 135 + n * .24),
               hot, typicalCost * .001, true, false, false);

        ++round;
    }
}

struct CutPair {
    int l, r;
    double gain;
};

/** 从互补的两对断边中寻找合法四边重连。 */
void crossingSearch(double endTime) {
    if (elapsed() >= endTime) return;

    vector<CutPair> pairs;
    pairs.reserve(n * 14);
    const int *a = current.a;

    for (int i = 1; i <= n; ++i) {
        int v = a[i];
        int size = min(candidateSize[0][v], 30);

        for (int t = 0; t < size; ++t) {
            int y = candidate[0][v][t];
            int j = positionOf[y] - 1;

            if (abs(i - j) <= 1) continue;
            if (j && i < n && !allowed[a[j]][a[i + 1]]) continue;

            double g = weight[v][a[j + 1]] + weight[a[j]][a[i + 1]]
                     - weight[v][a[i + 1]] - weight[a[j]][a[j + 1]];

            if (g < -1.18 * spread) continue;
            pairs.push_back({min(i, j), max(i, j), g});
        }
    }

    int cap = min(int(pairs.size()), 3 * n + 48);
    if (!cap) return;

    partial_sort(pairs.begin(), pairs.begin() + cap, pairs.end(),
                 [](const CutPair &a, const CutPair &b) {
                     return a.gain > b.gain;
                 });

    for (int u = 0; u < cap; ++u) {
        if ((u & 15) == 0 && elapsed() >= endTime) return;

        const auto &p = pairs[u];

        for (int v = 0; v < u; ++v) {
            const auto &q = pairs[v];
            if (p.gain + q.gain < -.55 * spread) break;

            if (p.l < q.l && q.l < p.r && p.r < q.r)
                tryExchange(p.l, q.l, p.r, q.r);
            else if (q.l < p.l && p.l < q.r && q.r < p.r)
                tryExchange(q.l, p.l, q.r, p.r);
        }
    }
}

int chainCuts[8], chainCalls, chainDepth, chainRadius;
double chainEnd, chainTolerance;
bool chainStopped;

/** 循环置换若干断边的后继，并检查重连结果是否为完整路径。 */
bool reconnectCycle(int count) {
    int smallest = 0, largest = 0;

    for (int i = 1; i < count; ++i) {
        if (chainCuts[i] < chainCuts[smallest]) smallest = i;
        if (chainCuts[i] > chainCuts[largest]) largest = i;
    }

    if (count == 3) {
        int mid = 3 - smallest - largest;
        if ((smallest + 1) % 3 != mid) return false;

        return tryExchange(chainCuts[smallest], chainCuts[mid],
                           chainCuts[mid], chainCuts[largest]);
    }

    int starts[8], ends[8];
    int left = chainCuts[smallest], right = chainCuts[largest];
    int write = left, last = smallest;
    ll beforeO = prefixO[left], dc = 0;
    unsigned used = 0;

    for (int t = 0; t < count - 1; ++t) {
        int source = (last + 1) % count;
        if (used & (1u << source)) return false;
        used |= 1u << source;

        int from = chainCuts[source];
        int next = -1;

        for (int h = 0; h < count; ++h) {
            if (chainCuts[h] <= from) continue;
            if (next < 0 || chainCuts[h] < chainCuts[next])
                next = h;
        }

        if (next < 0) return false;
        int to = chainCuts[next];

        if (!fits(from + 1, to, write - from)) return false;

        starts[t] = from;
        ends[t] = to;
        dc += (beforeO - prefixO[from]) * (prefixP[to] - prefixP[from]);
        beforeO += prefixO[to] - prefixO[from];
        write += to - from;
        last = next;
    }

    if (write != right || (last + 1) % count != largest)
        return false;

    ll nc = current.cost + dc;
    if (nc > budget) return false;

    int nv = current.value, nr = current.risk;

    for (int i = 0; i < count; ++i) {
        int k = chainCuts[i], next = chainCuts[(i + 1) % count];
        int x = current.a[k];

        Arc old = arc[x][current.a[k + 1]];
        Arc add = arc[x][current.a[next + 1]];

        nv += add.gain - old.gain;
        nr += add.risk - old.risk;
    }

    if (objective(nv, nr, nc) <= current.score + 1e-13)
        return false;

    Plan trial = current;
    write = left;

    for (int t = 0; t < count - 1; ++t)
        for (int i = starts[t] + 1; i <= ends[t]; ++i)
            trial.a[++write] = current.a[i];

    if (!measure(trial) || trial.cost > budget ||
        trial.score <= current.score + 1e-13)
        return false;

    activate(trial);
    remember(current);
    return true;
}

/** 沿有向候选边扩展交替链，尝试三、五、七边重连。 */
bool extendChain(int depth, double partial) {
    if ((++chainCalls & 255) == 0 && elapsed() >= chainEnd) {
        chainStopped = true;
        return true;
    }

    int cut = chainCuts[depth - 1];
    int x = current.a[cut];
    int size = candidateSize[0][x];

    if (!size) return false;

    int branches = depth < 3 ? 7 : depth < 5 ? 4 : 3;
    int range = min(size, depth < 3 ? 28 : 20);
    int offset = pick(min(range, 5));
    int expanded = 0;

    for (int step = 0; step < range && expanded < branches; ++step) {
        int rank = (step + offset) % range;
        int y = candidate[0][x][rank];
        int next = positionOf[y] - 1;

        if (abs(next - chainCuts[0]) > chainRadius) continue;

        bool duplicate = false;
        for (int i = 0; i < depth; ++i)
            if (chainCuts[i] == next) duplicate = true;

        if (duplicate) continue;

        double gain = partial + weight[x][y]
                     - weight[x][current.a[cut + 1]];

        if (gain < -chainTolerance) continue;

        chainCuts[depth] = next;
        ++expanded;

        if ((depth & 1) == 0) {
            int v = current.a[next];
            int target = current.a[chainCuts[0] + 1];

            double closing = gain + weight[v][target]
                           - weight[v][current.a[next + 1]];

            if (closing > -.50 * spread && reconnectCycle(depth + 1))
                return true;
        }

        if (depth + 1 < chainDepth && next &&
            extendChain(depth + 1, gain))
            return true;
    }

    return false;
}

/** 从高损失边开始进行限时多边局部强化。 */
void deepSearch(double endTime) {
    if (elapsed() >= endTime || best.cost > budget) return;

    activate(best);
    minimizingCost = false;
    temperature = excessPenalty = 0;

    double start = elapsed();
    crossingSearch(start + .27 * (endTime - start));

    chainEnd = endTime;
    chainStopped = false;
    chainCalls = 0;

    while (!chainStopped && elapsed() < endTime) {
        int first = 1 + pick(n);
        double worst = NEG;

        for (int k = 0; k < 4; ++k) {
            int t = 1 + pick(n);
            int x = current.a[t];
            double regret = rowBest[x] - weight[x][current.a[t + 1]];

            if (regret > worst) worst = regret, first = t;
        }

        chainCuts[0] = first;
        chainDepth = (random32() & 1) ? 5 : 7;
        chainRadius = (random32() & 1) ? n : max(12, n / 4);
        chainTolerance = spread * (.08 + .70 * unitRandom());

        extendChain(1, 0);
    }
}

/** 根据实例规模交替安排退火、重组、前瞻 DP 和多边搜索。 */
void optimizeScore() {
    if (best.cost > budget || flexibleCount < 2) return;

    double start = elapsed();
    double total = LIMIT - start;
    if (total <= 0) return;

    int waves = n >= 300 ? 9 : n >= 120 ? 12 : 17;
    waves = min(waves, max(1, int(total / 115)));

    double knee = .15 * spread;
    Plan alternate = best;

    static constexpr double reheat[] = {
        1.0, 1.21, .82, 1.85, .67, 1.08, 1.43, .76, .49
    };

    static constexpr int groups[] = {
        1, 2, -1, 1, 3, -2, 2, 4, 1, -3, 3, 1
    };

    for (int round = 0; round < waves; ++round) {
        double now = elapsed();
        if (now >= LIMIT) break;

        double fraction = waves == 1 ? 1.0
            : .205 + .795 * round / (waves - 1);

        double endTime = min(LIMIT, start + total * fraction);
        if (endTime <= now) continue;

        double duration = endTime - now;
        Plan seed = best;

        if (round > 0 && round % 6 == 3) {
            Plan alternative = constructOrder(random32() & 1, 4 + pick(3));

            if (alternative.cost <= budget)
                seed = alternative;
            else if (alternate.cost <= budget)
                seed = alternate;
        } else if (round > 0 && round % 4 == 2) {
            Plan base = best;
            Plan child = mergeSearch(base, alternate, pick(3), false, 1,
                                     now + duration * .04);

            if (child.cost <= budget &&
                child.score > best.score - .018)
                seed = child;
            else
                seed = best;
        }

        activate(seed);

        double hot = round == 0 ? .58 * spread
                                : knee * reheat[round % 9];

        double cold = min(hot * .24, max(.012 * spread, .21 * knee));
        bool relaxed = round == 0 || round % 5 == 3;

        double annealPart = round == 0 ? .81 : .70;
        if (meanWidth < 12) annealPart = .64;

        double learned = anneal(now + duration * annealPart,
                                 hot, cold, false, relaxed, round == 0);

        if (round == 0) knee = learned;
        if (current.cost <= budget) alternate = current;

        if (elapsed() >= endTime) continue;

        double mergeEnd = now + duration * (annealPart + .055);

        for (int i = 0; i < 10 && elapsed() < mergeEnd; ++i) {
            Plan base = best;
            const Plan &other = i % 4 == 3 ? alternate : base;

            double factor = 1;
            if (best.cost > .985 * budget && i % 3 == 1)
                factor = 1.6;

            mergeSearch(base, other, (i + round) % 5,
                        false, factor, mergeEnd);
        }

        int group = groups[round % 12];
        if (meanWidth < 12 && group > 2) group = 1;

        int effectiveN = group > 0
            ? max(1, n / group)
            : max(1, n * (group == -2 ? 35 : 60) / 100);

        int width = effectiveN > 280 ? 9 :
                    effectiveN > 120 ? 10 :
                    effectiveN > 55 ? 11 : 12;

        if (meanWidth < 20) width = min(MAXW, width + 1);
        if (duration < 175) width = max(6, width - 1);

        double factor = 1;
        if (best.cost > .98 * budget && round % 3 == 1)
            factor = 1.42;

        double dpEnd = min(endTime, now + duration * .92);

        if (elapsed() < dpEnd) {
            Plan base = best;
            improveDP(base, width, group, false, factor, dpEnd);
        }

        if (elapsed() >= endTime) continue;

        if (meanWidth < 18 || n < 20 || round % 4 == 1) {
            activate(best);
            anneal(endTime, knee * .53, knee * .043,
                   false, false, false);
        } else {
            deepSearch(endTime);
        }
    }
}

/** 构造多种初解，优先恢复预算可行性，再最大化真实得分。 */
int solve() {
    readInput();
    preprocessGraph();
    prepareCosts();

    constructOrder(false, 0);
    constructOrder(true, 0);
    constructOrder(false, 1);
    constructOrder(true, 1);

    if (n <= 22) {
        for (int i = 1; i <= n; ++i)
            for (int x : incoming[i])
                requiredMask[i] |= 1u << (x - 1);
    }

    if (n <= 10) {
        Plan s;
        enumerateSmall(s, 1, 0, baseCost, 0, quality, 0);
    } else if (flexibleCount >= 2 && elapsed() < LIMIT) {
        prepareCandidates();

        for (int mode = 2; mode <= 6 && elapsed() < LIMIT; ++mode) {
            constructOrder(false, mode);
            constructOrder(true, mode);
        }

        if (cheapest.cost < INF && elapsed() < LIMIT) {
            double initialEnd = min(LIMIT, elapsed() + 28);

            for (int i = 0; i < 12 && elapsed() < initialEnd; ++i) {
                Plan seed = cheapest;
                mergeSearch(seed, seed, i % 5, true, 1, initialEnd);
            }
        }

        repairBudget();
        optimizeScore();
    }

    Plan answer = best.cost <= budget ? best : cheapest;

    if (!measure(answer) || answer.cost > budget) {
        Plan fallback = cheapest;
        if (measure(fallback)) answer = fallback;
    }

    for (int i = 1; i <= n; ++i) {
        if (i > 1) putchar(' ');
        printf("%d", answer.a[i]);
    }
    putchar('\n');
    return 0;
}

} // namespace routing

/** 从标准输入读取单个实例并输出最终排列。 */
int main() {
    return routing::solve();
}