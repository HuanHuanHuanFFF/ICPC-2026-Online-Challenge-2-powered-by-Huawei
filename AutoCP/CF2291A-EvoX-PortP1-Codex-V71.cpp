#pragma GCC optimize("O3")
#include <bits/stdc++.h>
using namespace std;

#ifndef SEARCH_MS
#define SEARCH_MS 4500
#endif

/*
  思路：
  1. 在 DAG 上传递位置上下界，用最早饱和截止区间构造合法拓扑序。
  2. 将费用分解为固定项和有序任务对的贡献，用前缀和计算块交换增量。
  3. 对数化目标，结合候选边、模拟退火、变长块重排和多边重连搜索。
  4. 用有限前瞻的子集动态规划同时调整多个任务，也允许整体移动优质链。
  5. 始终独立保存最低费用解与最高分可行解，输出前重新核验。
  搜索具有启发性，极紧预算下不能保证在时限内找到可行解。
  本程序仅经过静态检查，未实际编译或测分。
*/

using ll = long long;
using ull = unsigned long long;
using Clock = chrono::steady_clock;

const auto startup = Clock::now();
constexpr double LIMIT = SEARCH_MS > 400 ? SEARCH_MS - 7.0 : SEARCH_MS * .96;
constexpr int N = 504;
constexpr int FAN = 48;
constexpr ll INF = (1LL << 62);
constexpr double NEG = -1e100;

/** 从程序启动时刻计算已用毫秒数。 */
inline double elapsed() {
    return chrono::duration<double, milli>(Clock::now() - startup).count();
}

ull randomState = 0x9e3779b97f4a7c15ULL;

/** 用 xorshift64* 产生随机整数。 */
inline unsigned random32() {
    ull x = randomState;
    x ^= x >> 12;
    x ^= x << 25;
    x ^= x >> 27;
    randomState = x;
    return unsigned((x * 2685821657736338717ULL) >> 32);
}

/** 用高位乘法映射到半开区间 [0,k)。 */
inline int pick(int k) {
    return int((ull(random32()) * unsigned(k)) >> 32);
}

/** 产生单位区间均匀随机数。 */
inline double uniform01() {
    return (random32() + .5) * (1.0 / 4294967296.0);
}

double exponentialTable[16384];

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
int quality, volume[N], price[N], lowPos[N], highPos[N];
Arc edge[N][N];
vector<int> incoming[N], outgoing[N], topo;
bitset<N> ancestors[N], descendants[N];
bool allowed[N][N], hasWindows;
int flexibleTasks[N], movableCount;
double smith[N], estimatedValue, spread, typicalCost, meanWidth;
double weight[N][N], rowBest[N], colBest[N];
int candidates[2][N][FAN], candidateCount[2][N];

Plan best, cheapest, current;

/** 读取千分位精度的收益与风险，预先累计固定费用。 */
void readInput() {
    cin >> n >> initialLength >> budget;
    invBudget = 1.0 / double(budget);
    for (int i = 1; i <= n; ++i) {
        double q;
        int outputPrice;
        cin >> q >> volume[i] >> price[i] >> outputPrice;
        quality += int(llround(q * 1000));
        baseCost += ll(initialLength) * price[i]
                  + ll(outputPrice) * volume[i];
        randomState ^= ull(volume[i] + 1) * (price[i] + 17ULL);
        random32();
    }
    for (int i = 1; i <= n; ++i)
        for (int j = 1; j <= n; ++j) {
            double v;
            cin >> v;
            edge[i][j].gain = int(llround(v * 1000));
        }
    for (int i = 1; i <= n; ++i)
        for (int j = 1; j <= n; ++j) {
            double v;
            cin >> v;
            edge[i][j].risk = int(llround(v * 1000));
        }
    cin >> edgeCount;
    for (int i = 0; i < edgeCount; ++i) {
        int x, y;
        cin >> x >> y;
        outgoing[x].push_back(y);
        incoming[y].push_back(x);
    }
    for (int i = 1; i <= n; ++i) {
        cin >> lowPos[i] >> highPos[i];
        hasWindows |= lowPos[i] != 1 || highPos[i] != n;
    }
    if (!randomState) randomState = 123456789123ULL;
    for (int i = 0; i < 16384; ++i)
        exponentialTable[i] = -log((i + .5) / 16384.0);
}

/** 求传递闭包，并用祖先、后继的数量和位置收紧各任务的窗口。 */
void preprocessGraph() {
    int degree[N]{};
    for (int i = 1; i <= n; ++i) {
        degree[i] = int(incoming[i].size());
        if (!degree[i]) topo.push_back(i);
    }
    for (int k = 0; k < int(topo.size()); ++k) {
        int x = topo[k];
        for (int v : incoming[x]) {
            ancestors[x] |= ancestors[v];
            ancestors[x].set(v);
            lowPos[x] = max(lowPos[x], lowPos[v] + 1);
        }
        lowPos[x] = max(lowPos[x], 1 + int(ancestors[x].count()));
        for (int y : outgoing[x])
            if (--degree[y] == 0) topo.push_back(y);
    }
    for (int k = n - 1; k >= 0; --k) {
        int x = topo[k];
        for (int v : outgoing[x]) {
            descendants[x] |= descendants[v];
            descendants[x].set(v);
            highPos[x] = min(highPos[x], highPos[v] - 1);
        }
        highPos[x] = min(highPos[x], n - int(descendants[x].count()));
    }

    // 祖先的最早位置相互排斥，按释放时间贪心即可得到更强的界。
    for (int x : topo) {
        vector<int> times;
        for (int y = 1; y <= n; ++y)
            if (ancestors[x][y]) times.push_back(lowPos[y]);
        sort(times.begin(), times.end());
        int t = 1;
        for (int v : times) t = max(t, v) + 1;
        lowPos[x] = max(lowPos[x], t);
    }
    for (int k = n - 1; k >= 0; --k) {
        int x = topo[k];
        vector<int> times;
        for (int y = 1; y <= n; ++y)
            if (descendants[x][y]) times.push_back(highPos[y]);
        sort(times.rbegin(), times.rend());
        int t = n;
        for (int v : times) t = min(t, v) - 1;
        highPos[x] = min(highPos[x], t);
    }
    for (int i = 1; i <= n; ++i) {
        meanWidth += highPos[i] - lowPos[i];
        if (lowPos[i] < highPos[i]) flexibleTasks[movableCount++] = i;
    }
    meanWidth /= n;
}

/** 计算对数目标，省去所有排列共有的归一化常数。 */
inline double objective(int v, int r, ll c) {
    return log(max(.0001, double(v))) - r * .000002 - c * invBudget;
}

/** 独立检查排列、位置和先后关系，并从头重算全部计分项。 */
bool measure(Plan &s) {
    bool seen[N]{};
    ll length = 0, cost = baseCost;
    int value = quality, risk = 0;
    s.a[0] = s.a[n + 1] = 0;
    for (int i = 1; i <= n; ++i) {
        int x = s.a[i];
        if (x < 1 || x > n || seen[x]) return false;
        if (i < lowPos[x] || i > highPos[x]) return false;
        for (int y : incoming[x]) if (!seen[y]) return false;
        seen[x] = true;
        cost += length * price[x];
        length += volume[x];
        Arc e = edge[s.a[i - 1]][x];
        value += e.gain;
        risk += e.risk;
    }
    s.cost = cost;
    s.value = value;
    s.risk = risk;
    s.score = objective(value, risk, cost);
    return true;
}

/** 分别维护费用最小的合法排列和预算内的最高分排列。 */
inline void remember(const Plan &s) {
    if (s.cost < cheapest.cost ||
        (s.cost == cheapest.cost && s.score > cheapest.score))
        cheapest = s;
    if (s.cost <= budget && s.score > best.score)
        best = s;
}

/** 按 Smith 比率建立费用优先级，并估计一对任务逆序的费用尺度。 */
void prepareCosts() {
    vector<int> a(n);
    iota(a.begin(), a.end(), 1);
    sort(a.begin(), a.end(), [](int x, int y) {
        ll d = ll(volume[x]) * price[y] - ll(volume[y]) * price[x];
        return d ? d < 0 : x < y;
    });
    for (int i = 0; i < n; ++i) smith[a[i]] = (i + .5) / n;
    ll total = 0;
    for (int x = 1; x <= n; ++x)
        for (int y = 1; y < x; ++y)
            total += llabs(ll(volume[x]) * price[y] - ll(volume[y]) * price[x]);
    typicalCost = max(1.0, total * 2.0 / max(1, n * (n - 1)));
}

/** 排除不可能相邻的任务对，建立带风险修正的双向候选边表。 */
void prepareCandidates() {
    estimatedValue = quality * .001;
    for (int i = 1; i <= n; ++i) {
        double sum = 0, mx = 0;
        int count = 0;
        for (int j = 1; j <= n; ++j) {
            if (i == j || ancestors[i][j]) continue;
            if ((descendants[i] & ancestors[j]).any()) continue;

            int l = max(lowPos[i], lowPos[j] - 1);
            int r = min(highPos[i], highPos[j] - 1);
            int shared = int(ancestors[j][i]);
            l = max(l, 1 + int((ancestors[i] | ancestors[j]).count()) - shared);
            r = min(r, n - 1 - int((descendants[i] | descendants[j]).count()) + shared);
            if (l > r) continue;
            allowed[i][j] = true;
            double s = edge[i][j].gain * .001;
            sum += s;
            mx = max(mx, s);
            ++count;
        }
        if (count) estimatedValue += .77 * mx + .23 * sum / count;
    }
    estimatedValue = max(1.0, estimatedValue);

    double rowMean[N]{}, colMean[N]{};
    int rowCount[N]{}, colCount[N]{};
    double sum = 0;
    int count = 0;
    for (int i = 1; i <= n; ++i) {
        rowBest[i] = colBest[i] = NEG;
    }
    for (int i = 1; i <= n; ++i)
        for (int j = 1; j <= n; ++j) {
            double u = edge[i][j].gain * .001
                     - estimatedValue * edge[i][j].risk * .000002;
            weight[i][j] = u;
            if (!allowed[i][j]) continue;
            rowBest[i] = max(rowBest[i], u);
            colBest[j] = max(colBest[j], u);
            rowMean[i] += u;
            colMean[j] += u;
            ++rowCount[i];
            ++colCount[j];
            sum += u;
            ++count;
        }
    for (int i = 1; i <= n; ++i) {
        if (!rowCount[i]) rowBest[i] = 0;
        if (!colCount[i]) colBest[i] = 0;
        rowMean[i] /= max(1, rowCount[i]);
        colMean[i] /= max(1, colCount[i]);
    }

    double variance = 0, mean = sum / max(1, count);
    for (int i = 1; i <= n; ++i)
        for (int j = 1; j <= n; ++j)
            if (allowed[i][j]) {
                double u = weight[i][j] - .8 * (rowMean[i] + colMean[j]) + .6 * mean;
                variance += u * u;
            }
    spread = sqrt(variance / max(1, count));
    spread = max(spread, typicalCost * estimatedValue * invBudget
                        * (.8 + .32 * sqrt(meanWidth)));
    spread = max(.00001, spread);

    for (int dir = 0; dir < 2; ++dir)
        for (int i = 1; i <= n; ++i) {
            vector<pair<double,int>> list;
            list.reserve(n);
            for (int j = 1; j <= n; ++j) {
                int x = dir ? j : i, y = dir ? i : j;
                if (!allowed[x][y]) continue;
                double correction = dir ? rowBest[j] : colBest[j];
                double score = weight[x][y] - .65 * correction;
                list.emplace_back(score, j);
            }
            int size = min(FAN, int(list.size()));
            partial_sort(list.begin(), list.begin() + size, list.end(),
                         greater<pair<double,int>>());
            candidateCount[dir][i] = size;
            for (int k = 0; k < size; ++k)
                candidates[dir][i][k] = list[k].second;
        }
}

/** 在最早饱和截止区间内选就绪任务，支持正向和反向构造。 */
Plan constructOrder(bool backward, int mode) {
    Plan s;
    int degree[N]{}, release[N]{}, due[N]{}, count[N]{};
    double key[N]{};
    for (int x = 1; x <= n; ++x) {
        degree[x] = int((backward ? outgoing[x] : incoming[x]).size());
        release[x] = backward ? n + 1 - highPos[x] : lowPos[x];
        due[x] = backward ? n + 1 - lowPos[x] : highPos[x];
        ++count[due[x]];
        key[x] = backward ? 1 - smith[x] : smith[x];
        if (mode == 1) key[x] = due[x] + key[x] * .4;
        if (mode == 3) key[x] = (release[x] + due[x]) * .5 + key[x];
    }

    if (mode == 2 || mode >= 6) {
        for (int k = 0; k < n; ++k) {
            int x = topo[backward ? k : n - k - 1];
            double priority = key[x];
            const auto &next = backward ? incoming[x] : outgoing[x];
            for (int y : next) priority = min(priority, key[y]);
            key[x] = .45 * key[x] + .55 * priority;
        }
    }
    if (mode >= 6)
        for (int i = 1; i <= n; ++i)
            key[i] += .24 * uniform01();

    int last = 0;
    for (int t = 1; t <= n; ++t) {
        int limit = t, need = count[t];
        while (limit < n && need < limit - t + 1)
            need += count[++limit];

        int chosen = 0;
        double minimum = 1e100;
        for (int x = 1; x <= n; ++x) {
            if (degree[x] || release[x] > t || due[x] > limit) continue;
            double v = key[x];
            if (mode >= 4 && last) {
                double w = backward ? weight[x][last] : weight[last][x];
                double factor = mode == 4 ? 3.1 : mode == 5 ? .85 : 1.7;
                v = v * factor - w / spread;
            }
            if (v < minimum) minimum = v, chosen = x;
        }
        if (!chosen) return Plan{};
        s.a[backward ? n + 1 - t : t] = chosen;
        last = chosen;
        degree[chosen] = -1;
        --count[due[chosen]];
        const auto &next = backward ? incoming[chosen] : outgoing[chosen];
        for (int v : next) --degree[v];
    }
    if (measure(s)) remember(s);
    return s;
}

unsigned requiredMask[N];
int enumerationSteps;

/** 小实例直接枚举满足窗口和先后约束的排列。 */
bool enumerateSmall(Plan &s, int t, unsigned used, ll c, int total,
                    int value, int risk) {
    if ((++enumerationSteps & 4095) == 0 && elapsed() >= LIMIT) return false;
    if (t > n) {
        s.cost = c;
        s.value = value;
        s.risk = risk;
        s.score = objective(value, risk, c);
        remember(s);
        return true;
    }
    unsigned rest = ((1u << n) - 1) ^ used;
    while (rest) {
        int b = __builtin_ctz(rest);
        rest &= rest - 1;
        int x = b + 1;
        if (lowPos[x] > t || highPos[x] < t || (requiredMask[x] & ~used))
            continue;
        ll nc = c + ll(total) * price[x];
        if (nc > budget) continue;
        Arc e = edge[s.a[t - 1]][x];
        s.a[t] = x;
        if (!enumerateSmall(s, t + 1, used | (1u << b), nc, total + volume[x],
                            value + e.gain, risk + e.risk))
            return false;
    }
    return true;
}

/** 对较小的困难实例进行完整子集费用 DP，恢复最低费用可行序。 */
void exactCostSearch() {
    if (n > 22 || best.cost <= budget || elapsed() >= LIMIT) return;
    int states = 1 << n;
    vector<ll> dp(states, INF);
    vector<int> total(states);
    vector<unsigned char> parent(states);
    dp[0] = baseCost;
    for (int mask = 0; mask < states; ++mask) {
        if ((mask & 8191) == 0 && elapsed() >= LIMIT) return;
        if (mask) {
            int b = __builtin_ctz(unsigned(mask));
            total[mask] = total[mask & (mask - 1)] + volume[b + 1];
        }
        if (dp[mask] > budget) continue;
        int t = __builtin_popcount(unsigned(mask)) + 1;
        unsigned possible = unsigned(states - 1) ^ unsigned(mask);
        while (possible) {
            int b = __builtin_ctz(possible);
            possible &= possible - 1;
            int x = b + 1;
            if (t < lowPos[x] || t > highPos[x] ||
                (requiredMask[x] & ~unsigned(mask))) continue;
            ll nc = dp[mask] + ll(total[mask]) * price[x];
            int dest = mask | (1 << b);
            if (nc < dp[dest] && nc <= budget) {
                dp[dest] = nc;
                parent[dest] = x;
            }
        }
    }
    if (dp.back() <= budget) {
        Plan s;
        int mask = states - 1;
        for (int i = n; i; --i) {
            s.a[i] = parent[mask];
            mask ^= 1 << (s.a[i] - 1);
        }
        if (measure(s)) remember(s);
    }
}

// 有限前瞻 DP。状态由第一个未执行块、未来已执行块集合和末块组成。
constexpr int MAXW = 12, MASKS = 1 << MAXW;
constexpr int DIM = MAXW * 2 + 2, RING = MAXW + 2;
static unsigned char traceDP[N][MASKS][DIM];
static unsigned activeDP[RING][MASKS];
static double scoreDP[RING][MASKS][DIM];

struct Block {
    int l, r, p, o, first, last, need;
};

/** 固定块内顺序，在宽度 w 的前瞻范围内求线性化目标的最优重排。 */
void improveDP(const Plan &seed, int w, int group, bool costOnly,
               double costFactor, double endTime) {
    if (elapsed() >= endTime || seed.cost == INF) return;

    Block block[N]{};
    int owner[N]{}, m = 0;
    for (int i = 1; i <= n;) {
        int j = i;
        if (group > 1) {
            while (j < n && j - i < group * 4) {
                int x = seed.a[j], y = seed.a[j + 1];
                double loss = (.5 * (rowBest[x] + colBest[y]) - weight[x][y]) / spread;
                double cut = costOnly ? 1.0 / group
                                      : clamp((.65 + .65 * loss) / group, .045, .92);
                if (uniform01() < cut) break;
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
    if (m < 2) return;
    w = min({w, MAXW, m - 1});
    int center = w + 1;

    for (int y = 1; y <= n; ++y) {
        for (int x : incoming[y]) {
            int diff = owner[y] - owner[x];
            if (diff > 0 && diff <= w)
                block[owner[y]].need |= 1 << diff;
        }
    }

    memset(activeDP, 0, sizeof(activeDP));
    activeDP[1][0] = 1u << w;
    scoreDP[1][0][w] = 0;
    int sumVolume[MASKS], nextPosition[MASKS];
    int prefixVolume = 0;
    double scale = max(.001, seed.value * .001);
    double costWeight = costOnly ? 1.0 : scale * invBudget * costFactor;

    for (int b = 1; b <= m; ++b) {
        if (elapsed() >= endTime) return;
        int cap = min(w, m - b);
        int bound = 1 << cap;
        int row = b % RING;
        int need[MAXW + 1]{};
        double transition[MAXW + 1][DIM]{};

        for (int d = 0; d <= cap; ++d) {
            for (int h = 0; h < d; ++h)
                if (block[b + d].need & (1 << (d - h)))
                    need[d] |= 1 << h;

            if (!costOnly) {
                int y = seed.a[block[b + d].l];
                for (int t = 0; t <= 2 * w + 1; ++t) {
                    int last = b + t - center;
                    if (last < 0 || last > m) continue;
                    int x = last ? seed.a[block[last].r] : 0;
                    Arc e = edge[x][y];
                    transition[d][t] = e.gain * .001 - scale * e.risk * .000002;
                }
            }
        }
        sumVolume[0] = prefixVolume;
        nextPosition[0] = block[b].l;
        for (int mask = 0; mask < bound; ++mask) {
            if (mask) {
                int pm = mask & (mask - 1);
                int h = __builtin_ctz(unsigned(mask)) + 1;
                const Block &added = block[b + h];
                sumVolume[mask] = sumVolume[pm] + added.o;
                nextPosition[mask] = nextPosition[pm] + added.r - added.l + 1;
            }
            unsigned reached = activeDP[row][mask];
            if (!reached) continue;
            activeDP[row][mask] = 0;

            int occupied = mask << 1;
            unsigned choices = unsigned((bound * 2 - 1) ^ occupied);
            while (choices) {
                int d = __builtin_ctz(choices);
                choices &= choices - 1;
                const Block &v = block[b + d];
                int t = nextPosition[mask];
                if (t < v.first || t > v.last || (need[d] & ~occupied)) continue;

                double bestValue = NEG;
                int source = -1;
                unsigned bits = reached;
                while (bits) {
                    int p = __builtin_ctz(bits);
                    bits &= bits - 1;
                    double f = scoreDP[row][mask][p] + transition[d][p];
                    if (f > bestValue) bestValue = f, source = p;
                }
                int nb = b, nm, last;
                if (d) {
                    nm = mask | (1 << (d - 1));
                    last = center + d;
                } else {
                    // 选中首个未执行块后，跳过其后已经完成的连续块。
                    int skip = 1 + __builtin_ctz(~unsigned(mask));
                    nb += skip;
                    nm = mask >> skip;
                    last = center - skip;
                }
                int nr = nb % RING;
                bestValue -= costWeight * sumVolume[mask] * v.p;
                activeDP[nr][nm] |= 1u << last;
                scoreDP[nr][nm][last] = bestValue;
                traceDP[nb][nm][last] = static_cast<unsigned char>(source);
            }
        }
        prefixVolume += block[b].o;
    }

    int b = m + 1, mask = 0, last = -1;
    unsigned bits = activeDP[b % RING][0];
    double maximum = NEG;
    while (bits) {
        int t = __builtin_ctz(bits);
        bits &= bits - 1;
        double f = scoreDP[b % RING][0][t];
        if (f > maximum) maximum = f, last = t;
    }
    if (last < 0) return;

    Plan result;
    int at = n;
    for (int step = 0; step < m; ++step) {
        int previous = traceDP[b][mask][last];
        int g = b + last - center;
        if (g < 1 || g > m || g == b) return;
        for (int i = block[g].r; i >= block[g].l; --i)
            result.a[at--] = seed.a[i];
        if (g < b) {
            int skip = b - g;
            mask = (mask << skip) | ((1 << (skip - 1)) - 1);
            b = g;
        } else {
            mask ^= 1 << (g - b - 1);
        }
        last = previous;
    }
    if (at == 0 && measure(result)) remember(result);
}

int positionOf[N], prefixP[N], prefixO[N], temporary[N];
int leftSlack[N], rightSlack[N], bucketLeft[N], bucketRight[N];
int currentVersion = 1, boundVersion[N], lowerBound[N], upperBound[N];

bool minimizingCost;
double temperature, excessPenalty;
int acceptedChanges;

/** 更新改变区间的逆排列、费用前缀和及位置窗口余量。 */
void refresh(int l, int r) {
    ++currentVersion;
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

/** 载入一个完整解，重建增量搜索所需的全部索引。 */
void activate(const Plan &s) {
    current = s;
    current.a[0] = current.a[n + 1] = 0;
    refresh(1, n);
}

/** 按需缓存单个任务在当前拓扑序中能到达的最左和最右位置。 */
inline void getBounds(int x) {
    if (boundVersion[x] == currentVersion) return;
    int l = lowPos[x], r = highPos[x];
    for (int v : incoming[x]) l = max(l, positionOf[v] + 1);
    for (int v : outgoing[x]) r = min(r, positionOf[v] - 1);
    lowerBound[x] = l;
    upperBound[x] = r;
    boundVersion[x] = currentVersion;
}

/** 用分块最小值判断整个连续区间平移后是否仍满足窗口。 */
inline bool fits(int l, int r, int shift) {
    if (!hasWindows || !shift || l > r) return true;
    const int *a = shift > 0 ? rightSlack : leftSlack;
    const int *b = shift > 0 ? bucketRight : bucketLeft;
    int d = abs(shift);
    while (l <= r && (l & 15)) {
        if (a[l++] < d) return false;
    }
    while (l + 15 <= r) {
        if (b[l >> 4] < d) return false;
        l += 16;
    }
    while (l <= r) if (a[l++] < d) return false;
    return true;
}

/** 检查 A B C 变为 C B A 时所有发生逆序的跨块约束。 */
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

    // 中间块为空时，只需从较短一侧检查跨块边。
    if (x > 1 && (j != k || x <= z)) {
        for (int t = i + 1; t < j; ++t) {
            for (int y : outgoing[a[t]]) {
                int p = positionOf[y];
                if (p > j && p <= l) return false;
            }
        }
    }
    if (z > 1 && (j != k || z < x)) {
        for (int t = k + 2; t <= l; ++t) {
            for (int y : incoming[a[t]]) {
                int p = positionOf[y];
                if (p > i && p <= k) return false;
            }
        }
    }
    return true;
}

/** 用指数分布阈值执行 Metropolis 接受判定。 */
inline bool acceptLoss(double loss) {
    if (loss < 0) return true;
    if (temperature <= 0) return false;
    return loss <= temperature * exponentialTable[random32() & 16383];
}

/** 统一处理移位、旋转和变长块交换，费用与相邻边增量均为常数时间。 */
inline bool tryExchange(int i, int j, int k, int l) {
    if (i < 0 || i >= j || j > k || k >= l || l > n) return false;
    if (!legalExchange(i, j, k, l)) return false;

    ll dc = ll(prefixO[l] - prefixO[j]) * (prefixP[k] - prefixP[i])
          - ll(prefixO[k] - prefixO[i]) * (prefixP[l] - prefixP[j]);
    ll nc = current.cost + dc;
    if (minimizingCost) {
        if (!acceptLoss(double(dc))) return false;
    } else if (nc > budget && excessPenalty <= 0) {
        return false;
    }

    int *a = current.a;
    int nv = current.value, nr = current.risk;
    auto change = [&](int x, int y, int sign) {
        const Arc &e = edge[a[x]][a[y]];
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

    double newScore = objective(nv, nr, nc);
    if (!minimizingCost) {
        double loss = current.score - newScore;
        if (excessPenalty > 0) {
            ll before = max(0LL, current.cost - budget);
            ll after = max(0LL, nc - budget);
            loss += excessPenalty * (after - before) * invBudget;
        }
        double scale = max(1.0, (current.value + nv) * .0005);
        if (!acceptLoss(loss * scale)) return false;
    }

    int x = j - i, y = k - j, z = l - k;
    if (x == z) {
        for (int t = 1; t <= x; ++t) swap(a[i + t], a[k + t]);
    } else {
        memcpy(temporary, a + k + 1, z * sizeof(int));
        if (y) memcpy(temporary + z, a + j + 1, y * sizeof(int));
        memcpy(temporary + z + y, a + i + 1, x * sizeof(int));
        memcpy(a + i + 1, temporary, (l - i) * sizeof(int));
    }
    if (nv != current.value || nr != current.risk || dc) ++acceptedChanges;
    current.value = nv;
    current.risk = nr;
    current.cost = nc;
    current.score = newScore;
    refresh(i + 1, l);
    remember(current);
    return true;
}

/** 混合单任务、短链和少量长链的长度分布。 */
inline int blockLength() {
    unsigned r = random32() & 63;
    if (r < 34) return 1;
    if (r < 46) return 2;
    if (r < 53) return 3;
    if (r < 60) return 4 + pick(4);
    return 8 + pick(1 + pick(25));
}

/** 把给定端点移至目标位置，随机选择插入或与另一块交换。 */
inline bool moveEndpoint(int x, int y) {
    if (x == y) return false;
    int len = blockLength();
    bool exchange = pick(100) < 39;
    int other = exchange ? ((random32() & 1) ? len : blockLength()) : 0;
    if (x < y) {
        int i = x - min(x, len);
        int k = exchange ? y - min(y - x, other) : x;
        return tryExchange(i, x, k, y);
    } else {
        int k = x - 1, l = k + min(n - k, len);
        int j = exchange ? y - 1 + min(x - y, other) : k;
        return tryExchange(y - 1, j, k, l);
    }
}

/** 在单任务可移动区间内采样，多尺度混合局部与远距离调整。 */
inline void randomMove() {
    int v = flexibleTasks[pick(movableCount)];
    int x = positionOf[v];
    getBounds(v);
    int l = lowerBound[v], r = upperBound[v];
    if (l == r) return;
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
    moveEndpoint(x, y);
}

/** 从有向候选边表中偏向高排名地选择一个邻居。 */
inline int neighbor(int dir, int x) {
    int count = candidateCount[dir][x];
    if (!count) return 0;
    int mode = random32() & 7;
    if (mode < 3) count = min(count, 5);
    else if (mode < 6) count = min(count, 16);
    return candidates[dir][x][pick(count)];
}

/** 通过候选边指定新相邻关系，并尝试同时修复另外两条边。 */
inline void directedMove() {
    int dir = random32() & 1;
    int v = 1 + pick(n);
    const int *a = current.a;

    if ((random32() & 3) != 0) {
        double worst = -1e100;
        for (int t = 0; t < 3; ++t) {
            int q = 1 + pick(n), p = positionOf[q];
            double regret = dir ? colBest[q] - weight[a[p - 1]][q]
                                : rowBest[q] - weight[q][a[p + 1]];
            if (regret > worst) worst = regret, v = q;
        }
    }
    int h = neighbor(dir, v);
    if (!h) return;
    int x = positionOf[dir ? h : v];
    int y = positionOf[dir ? v : h];
    if (x + 1 == y || x == y) return;

    if ((random32() & 3) == 0) {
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
            if (x > y && cut > y - 1 && cut < x) {
                tryExchange(y - 1, cut, cut, x);
                return;
            }
        }
    }

    if (x < y) {
        if (random32() & 1) moveEndpoint(y, x + 1);
        else moveEndpoint(x, y - 1);
        return;
    }

    int len = min(blockLength(), x - y);
    bool exchange = pick(100) < 35;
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

/** 分阶段退火，允许早期暂时超预算，按实际接受率估计后续重热温度。 */
double anneal(double endTime, double hot, double cold, bool costMode,
              bool relaxed, bool learn) {
    double start = elapsed();
    if (start >= endTime || !movableCount) return .15 * spread;
    double cooling = log(max(1e-12, cold / hot));
    minimizingCost = costMode;
    int attempts[24]{}, accepted[24]{};

    while (true) {
        double now = elapsed();
        if (now >= endTime) break;
        double progress = (now - start) / (endTime - start);
        temperature = hot * exp(cooling * progress);
        if (progress > .974) temperature = 0;
        excessPenalty = 0;
        if (!costMode && relaxed && progress < .78)
            excessPenalty = 1.5 + 36 * progress * progress * progress;
        if (!costMode && excessPenalty == 0 && current.cost > budget)
            activate(best);

        int guided = costMode ? 0 : int(24 + 35 * progress);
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
        double target = .0012 + .000004 * n;
        for (int k = 3; k < 22; ++k) {
            if (attempts[k] < 2048) continue;
            double rate = (accepted[k] + 1.0) / (attempts[k] + 512.0);
            double diff = abs(log(rate / target));
            if (diff < error) {
                error = diff;
                result = hot * exp(cooling * (k + .5) / 24);
            }
        }
        result = clamp(result, .055 * spread, .29 * spread);
        result = sqrt(result * (.15 * spread));
    }
    return result;
}

/** 当初始解超预算时，交替进行费用 DP、重启构造和纯费用退火。 */
void repairBudget() {
    if (best.cost <= budget) return;
    exactCostSearch();
    int round = 0;
    while (best.cost > budget && elapsed() < LIMIT && movableCount) {
        double now = elapsed();
        int w = n > 250 ? 9 : n > 100 ? 10 : 11;
        int group = round % 3 == 1 ? 2 : round % 3 == 2 ? 4 : 1;
        improveDP(cheapest, w, group, true, 1, min(LIMIT, now + 150));
        if (best.cost <= budget || elapsed() >= LIMIT) break;

        Plan start = cheapest;
        if (round % 4 == 3) {
            Plan other = constructOrder(random32() & 1, 6);
            if (other.cost < INF) start = other;
        }
        if (best.cost <= budget) break;
        activate(start);
        double hot = typicalCost * (round % 3 == 0 ? 1.4 : round % 3 == 1 ? 5 : .45);
        anneal(min(LIMIT, elapsed() + 200 + n * .24), hot,
               typicalCost * .001, true, false, false);
        ++round;
    }
}

struct CutPair {
    int l, r;
    double gain;
};

/** 寻找两对交叉的优质断边，执行四边重连。 */
void crossingSearch(double endTime) {
    if (elapsed() >= endTime) return;
    vector<CutPair> pairs;
    pairs.reserve(n * 12);
    const int *a = current.a;
    for (int i = 1; i <= n; ++i) {
        int v = a[i];
        int size = min(candidateCount[0][v], 28);
        for (int t = 0; t < size; ++t) {
            int y = candidates[0][v][t];
            int j = positionOf[y] - 1;
            if (abs(i - j) <= 1) continue;
            if (j && i < n && !allowed[a[j]][a[i + 1]]) continue;
            double g = weight[v][a[j + 1]] + weight[a[j]][a[i + 1]]
                     - weight[v][a[i + 1]] - weight[a[j]][a[j + 1]];
            if (g < -1.15 * spread) continue;
            pairs.push_back({min(i, j), max(i, j), g});
        }
    }
    int cap = min(int(pairs.size()), 3 * n + 40);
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
            if (p.gain + q.gain < -.5 * spread) break;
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

/** 将若干断边的后继循环置换，检查重连后是否仍为单条完整路径。 */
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

    for (int t = 0; t < count - 1; ++t) {
        int from = chainCuts[(last + 1) % count];
        int next = -1;
        for (int h = 0; h < count; ++h) {
            if (chainCuts[h] <= from) continue;
            if (next < 0 || chainCuts[h] < chainCuts[next]) next = h;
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
    if (write != right || (last + 1) % count != largest) return false;
    ll nc = current.cost + dc;
    if (nc > budget) return false;

    int nv = current.value, nr = current.risk;
    for (int i = 0; i < count; ++i) {
        int k = chainCuts[i], next = chainCuts[(i + 1) % count];
        int x = current.a[k];
        Arc old = edge[x][current.a[k + 1]];
        Arc add = edge[x][current.a[next + 1]];
        nv += add.gain - old.gain;
        nr += add.risk - old.risk;
    }
    if (objective(nv, nr, nc) <= current.score + 1e-13) return false;

    Plan trial = current;
    write = left;
    for (int t = 0; t < count - 1; ++t)
        for (int i = starts[t] + 1; i <= ends[t]; ++i)
            trial.a[++write] = current.a[i];

    if (!measure(trial) || trial.cost > budget ||
        trial.score <= current.score + 1e-13) return false;
    activate(trial);
    remember(current);
    return true;
}

/** 沿候选边扩展交替链，累计潜在收益并尝试三、五、七边重连。 */
bool extendChain(int depth, double partial) {
    if ((++chainCalls & 255) == 0 && elapsed() >= chainEnd) {
        chainStopped = true;
        return true;
    }
    int cut = chainCuts[depth - 1];
    int x = current.a[cut];
    int size = candidateCount[0][x];
    if (!size) return false;

    int branches = depth < 3 ? 7 : depth < 5 ? 4 : 3;
    int range = min(size, depth < 3 ? 26 : 18);
    int offset = pick(min(range, 5));
    int expanded = 0;

    for (int step = 0; step < range && expanded < branches; ++step) {
        int rank = (step + offset) % range;
        int y = candidates[0][x][rank];
        int next = positionOf[y] - 1;
        if (abs(next - chainCuts[0]) > chainRadius) continue;
        bool duplicate = false;
        for (int i = 0; i < depth; ++i)
            if (chainCuts[i] == next) duplicate = true;
        if (duplicate) continue;

        double gain = partial + weight[x][y] - weight[x][current.a[cut + 1]];
        if (gain < -chainTolerance) continue;
        chainCuts[depth] = next;
        ++expanded;

        if ((depth & 1) == 0) {
            int v = current.a[next];
            int target = current.a[chainCuts[0] + 1];
            double closeGain = gain + weight[v][target]
                             - weight[v][current.a[next + 1]];
            if (closeGain > -.48 * spread && reconnectCycle(depth + 1))
                return true;
        }
        if (depth + 1 < chainDepth && next &&
            extendChain(depth + 1, gain)) return true;
    }
    return false;
}

/** 从较差的当前邻接边出发，进行限时多边局部强化。 */
void deepSearch(double endTime) {
    if (elapsed() >= endTime || best.cost > budget) return;
    activate(best);
    minimizingCost = false;
    temperature = excessPenalty = 0;
    double start = elapsed();
    crossingSearch(start + .29 * (endTime - start));

    chainEnd = endTime;
    chainStopped = false;
    chainCalls = 0;
    while (!chainStopped && elapsed() < endTime) {
        int first = 1 + pick(n);
        double worst = NEG;
        for (int k = 0; k < 4; ++k) {
            int t = 1 + pick(n);
            int x = current.a[t];
            double loss = rowBest[x] - weight[x][current.a[t + 1]];
            if (loss > worst) worst = loss, first = t;
        }
        chainCuts[0] = first;
        chainDepth = (random32() & 1) ? 5 : 7;
        chainRadius = (random32() & 1) ? n : max(12, n / 4);
        chainTolerance = spread * (.08 + .64 * uniform01());
        extendChain(1, 0);
    }
}

/** 交替安排多次退火、块动态规划和有向多边搜索。 */
void optimizeScore() {
    if (best.cost > budget || movableCount < 2) return;
    double start = elapsed();
    double total = LIMIT - start;
    if (total <= 0) return;

    int waves = n >= 300 ? 9 : n >= 120 ? 12 : 17;
    waves = min(waves, max(1, int(total / 115)));
    double knee = .15 * spread;

    for (int round = 0; round < waves; ++round) {
        double now = elapsed();
        if (now >= LIMIT) break;
        double fraction = waves == 1 ? 1.0 :
                          .205 + .795 * round / (waves - 1);
        double endTime = min(LIMIT, start + total * fraction);
        if (endTime <= now) continue;
        double duration = endTime - now;

        Plan seed = best;
        if (round > 0 && round % 6 == 3) {
            Plan alternative = constructOrder(random32() & 1, 4 + pick(3));
            if (alternative.cost <= budget) seed = alternative;
            else if (cheapest.cost <= budget) seed = cheapest;
        }
        activate(seed);

        static constexpr double reheating[] = {
            1.0, 1.24, .83, 1.9, .65, 1.06, 1.42, .72, .50
        };
        double hot = round == 0 ? .55 * spread : knee * reheating[round % 9];
        double cold = min(hot * .24, max(.013 * spread, .23 * knee));
        bool relaxed = round == 0 || round % 5 == 3;
        double annealPart = round == 0 ? .81 : .71;
        if (meanWidth < 12) annealPart = .64;

        double learned = anneal(now + duration * annealPart, hot, cold,
                                 false, relaxed, round == 0);
        if (round == 0) knee = learned;
        if (elapsed() >= endTime) continue;

        int group = 1;
        if (round % 5 == 1) group = 2;
        if (round % 5 == 2) group = 3;
        if (round % 5 == 4) group = 5;
        if (meanWidth < 12 && group > 2) group = 1;

        int effectiveN = max(1, n / group);
        int width = effectiveN > 280 ? 9 : effectiveN > 120 ? 10 :
                    effectiveN > 55 ? 11 : 12;
        if (meanWidth < 20) width = min(MAXW, width + 1);
        if (duration < 175) width = max(6, width - 1);

        double factor = 1;
        if (best.cost > .98 * budget && round % 3 == 1)
            factor = 1.35;
        double dpEnd = min(endTime, now + duration * .91);
        if (elapsed() < dpEnd) {
            Plan base = best;
            improveDP(base, width, group, false, factor, dpEnd);
        }

        if (elapsed() >= endTime) continue;
        if (meanWidth < 18 || n < 20) {
            activate(best);
            anneal(endTime, knee * .48, knee * .045, false, false, false);
        } else {
            deepSearch(endTime);
        }
    }
}

/** 构造初解、优先修复费用，再将剩余时间用于真实得分优化。 */
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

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
    } else if (movableCount >= 2 && elapsed() < LIMIT) {
        prepareCandidates();

        for (int mode = 2; mode <= 6 && elapsed() < LIMIT; ++mode) {
            constructOrder(false, mode);
            constructOrder(true, mode);
        }

        if (elapsed() < LIMIT && cheapest.cost < INF) {
            Plan seed = cheapest;
            int w = n >= 300 ? 8 : n >= 120 ? 9 : 10;
            improveDP(seed, w, 1, true, 1, min(LIMIT, elapsed() + 90));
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
        if (i > 1) cout << ' ';
        cout << answer.a[i];
    }
    cout << '\n';
    return 0;
}