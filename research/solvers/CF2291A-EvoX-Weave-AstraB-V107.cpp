#include <algorithm>
#include <array>
#include <bit>
#include <chrono>
#include <cmath>
#include <cstdint>
#include <iostream>
#include <limits>
#include <numeric>
#include <vector>

#ifndef SEARCH_MS
#define SEARCH_MS 4500
#endif

namespace woven {

using namespace std;
using i64 = long long;
using Clock = chrono::steady_clock;

constexpr int N = 505;
constexpr int K = 5;
constexpr int MAX_NODE = 3200;
constexpr int MAX_ROW = 11300;
constexpr int MAX_CELL = 1500000;
constexpr int POP = 18;
constexpr double NEG = -1e90;

Clock::time_point startTime;

int n, initialLength;
i64 budget;
int output[N], price[N], outputPrice[N];
int earliest[N], latest[N];
double quality, synergy[N][N], risk[N][N];
double profit[N][N], zeroProfit[N][N];
double density[N], mass[N], regret[N][N];
double scaleValue;
vector<int> predecessor[N], successor[N], topo;
vector<pair<int,int>> edges;

uint64_t randomState = 0x243f6a8885a308d3ULL;

/** 使用独立整数随机流，避免标准分布的额外开销。 */
inline uint32_t random32() {
    randomState ^= randomState << 7;
    randomState ^= randomState >> 9;
    randomState ^= randomState << 8;
    return uint32_t(randomState >> 16);
}

/** 将随机数映射到半开整数区间。 */
inline int pick(int count) {
    return int((uint64_t(random32()) * unsigned(count)) >> 32);
}

/** 生成用于构造策略选择的均匀实数。 */
inline double uniform() {
    return random32() * (1.0 / 4294967296.0);
}

/** 检查包含读入时间的全局搜索期限。 */
inline bool expired() {
    return chrono::duration_cast<chrono::milliseconds>(
        Clock::now() - startTime).count() >= SEARCH_MS;
}

struct Plan {
    array<int,N> order{};
    array<int,N> position{};
    i64 cost = numeric_limits<i64>::max();
    double gain = 0, danger = 0, merit = NEG;
};

Plan champion, population[POP];
int populationSize = 0;
long long generation = 0, lastImprovement = 0;
double pressure = 1.0;

/** 逐项重算整数费用和真实对数目标，消除线性代理的偏差。 */
void evaluate(Plan& s) {
    i64 length = initialLength;
    s.cost = 0;
    s.gain = s.danger = 0;
    int previous = 0;
    for (int i = 0; i < n; ++i) {
        int x = s.order[i];
        s.position[x] = i;
        s.cost += length * price[x] + i64(outputPrice[x]) * output[x];
        length += output[x];
        s.gain += synergy[previous][x];
        s.danger += risk[previous][x];
        previous = x;
    }
    s.merit = log(max(1e-100, quality + s.gain))
            - double(s.cost) / budget - 0.002 * s.danger;
}

/** 可行解按真实得分排序，预算外解优先压缩费用。 */
inline bool better(const Plan& a, const Plan& b) {
    if (a.cost <= budget) {
        return b.cost > budget || a.merit > b.merit + 1e-13;
    }
    if (b.cost <= budget) return false;
    return a.cost < b.cost ||
           (a.cost == b.cost && a.merit > b.merit + 1e-13);
}

/** 保存全局最优路径，独立于繁殖种群。 */
void remember(const Plan& s) {
    if (better(s, champion)) {
        champion = s;
        lastImprovement = generation;
    }
}

/** 用共享有向邻接的数量衡量两个构造结果的相似程度。 */
int distanceOf(const Plan& a, const Plan& b) {
    int d = 0;
    for (int i = 1; i < n; ++i) {
        int x = a.order[i-1], y = a.order[i];
        d += b.position[y] != b.position[x] + 1;
    }
    return d;
}

/** 对相似个体实行竞争，保留不同的优质路径结构。 */
void admit(const Plan& s) {
    remember(s);
    if (champion.cost <= budget && s.cost > budget) return;

    int nearest = -1, minimum = n + 1, worst = -1;
    for (int i = 0; i < populationSize; ++i) {
        int d = distanceOf(s, population[i]);
        if (d < minimum) {
            minimum = d;
            nearest = i;
        }
        if (worst < 0 || better(population[worst], population[i]))
            worst = i;
    }
    if (nearest >= 0 && minimum <= max(2, n / 12)) {
        if (better(s, population[nearest])) population[nearest] = s;
        return;
    }
    if (populationSize < POP) {
        population[populationSize++] = s;
    } else if (better(s, population[worst])) {
        population[worst] = s;
    }
}

/** 混合冠军、锦标赛及均匀选择，提供不同的父路径。 */
const Plan& parent() {
    if (!populationSize || pick(100) < 34) return champion;
    int a = pick(populationSize);
    int tries = 1 + pick(4);
    while (tries--) {
        int b = pick(populationSize);
        if (better(population[b], population[a])) a = b;
    }
    return population[a];
}

/** 根据当前路径收益计算对数目标的一阶邻接价值。 */
void refreshProfit(double value) {
    scaleValue = max(1.0, value);
    for (int i = 1; i <= n; ++i)
        for (int j = 1; j <= n; ++j)
            profit[i][j] = synergy[i][j] - 0.002 * scaleValue * risk[i][j];
}

/** 读入单个实例，统一采用从零开始的位置。 */
void readInstance() {
    cin >> n >> initialLength >> budget;
    for (int i = 1; i <= n; ++i) {
        double q;
        cin >> q >> output[i] >> price[i] >> outputPrice[i];
        quality += q;
    }
    for (int i = 1; i <= n; ++i)
        for (int j = 1; j <= n; ++j)
            cin >> synergy[i][j];
    for (int i = 1; i <= n; ++i)
        for (int j = 1; j <= n; ++j)
            cin >> risk[i][j];

    int m;
    cin >> m;
    edges.reserve(m);
    while (m--) {
        int u, v;
        cin >> u >> v;
        successor[u].push_back(v);
        predecessor[v].push_back(u);
        edges.emplace_back(u,v);
    }
    for (int i = 1; i <= n; ++i) {
        cin >> earliest[i] >> latest[i];
        --earliest[i];
        --latest[i];
    }
}

/**
 * 沿拓扑序收紧位置窗，再对费用密度做带权保序投影。
 * 投影将高价值后继的部分优先级传递给阻塞它的前驱。
 */
void prepare() {
    int degree[N]{};
    for (int i = 1; i <= n; ++i) {
        degree[i] = int(predecessor[i].size());
        if (!degree[i]) topo.push_back(i);
    }

    for (int k = 0; k < int(topo.size()); ++k) {
        int u = topo[k];
        for (int v : successor[u]) {
            earliest[v] = max(earliest[v], earliest[u] + 1);
            if (!--degree[v]) topo.push_back(v);
        }
    }
    for (int k = n-1; k >= 0; --k) {
        int u = topo[k];
        for (int v : successor[u])
            latest[u] = min(latest[u], latest[v]-1);
    }

    double sumO = 0, sumP = 0;
    for (int i = 1; i <= n; ++i) {
        sumO += output[i];
        sumP += price[i];
    }
    double ratio = sumP / max(1.0, sumO);
    for (int i = 1; i <= n; ++i) {
        mass[i] = price[i] + ratio * output[i];
        density[i] = price[i] / mass[i];
    }

    vector<double> dual(edges.size(), 0);
    for (int pass = 0; pass < 32; ++pass) {
        double change = 0;
        for (int t = 0; t < int(edges.size()); ++t) {
            int k = (pass & 1) ? int(edges.size())-1-t : t;
            auto [u,v] = edges[k];
            double d = (density[v] - density[u]) /
                       (1.0 / mass[u] + 1.0 / mass[v]);
            d = max(-dual[k], d);
            dual[k] += d;
            density[u] += d / mass[u];
            density[v] -= d / mass[v];
            change = max(change, abs(d) / min(mass[u],mass[v]));
        }
        if (change < 1e-7) break;
    }

    for (int i = 1; i <= n; ++i)
        for (int j = 1; j <= n; ++j)
            regret[i][j] = max(0.0, density[j] - density[i])
                         * mass[i] * mass[j] / ratio;

    refreshProfit(quality + 77.0 * (n-1));
}

/**
 * 从任一端直接构造路径。找出最早饱和的截止期前缀，
 * 仅从其中选取已释放且无前驱的任务，保留剩余窗的匹配。
 * 由于前驱的截止期更早，候选集中始终存在拓扑可选任务。
 */
Plan construct(bool backwards, bool costOnly, const Plan* guide,
               double costFactor, int style) {
    int degree[N]{}, deadline[N]{}, release[N]{}, count[N]{};
    bool used[N]{};
    double loss[N]{};
    Plan result;

    for (int i = 1; i <= n; ++i) {
        release[i] = backwards ? n-1-latest[i] : earliest[i];
        deadline[i] = backwards ? n-1-earliest[i] : latest[i];
        degree[i] = int(backwards ? successor[i].size()
                                  : predecessor[i].size());
        ++count[deadline[i]];
        for (int j = 1; j <= n; ++j)
            loss[i] += backwards ? regret[j][i] : regret[i][j];
    }

    double noise = costOnly ? (style ? 0.025 * uniform() : 0.0)
                            : 1.0 + 15.0 * uniform();
    double inheritance = guide ? 14.0 + uniform() * 43.0 : 0;
    double urgency = 6.0 + 35.0 * uniform();
    double priceScale = costFactor * scaleValue / budget;
    int previous = 0;

    for (int t = 0; t < n; ++t) {
        int limit = t, total = 0;
        for (; limit < n; ++limit) {
            total += count[limit];
            if (total >= limit-t+1) break;
        }

        int chosen = 0;
        double bestValue = NEG;
        for (int x = 1; x <= n; ++x) {
            if (used[x] || degree[x] || release[x] > t ||
                deadline[x] > limit) continue;

            double slack = deadline[x]-t+1;
            double priority = backwards ? 1.0-density[x] : density[x];
            double value;

            if (costOnly) {
                double raw = double(price[x]) / mass[x];
                if (backwards) raw = 1.0-raw;
                if (style == 1) priority = 0.6*priority + 0.4*raw;
                if (style == 2) priority = raw;
                value = priority + 0.007 / slack
                      + noise * uniform();
                if (style == 3)
                    value = -loss[x] * scaleValue / budget
                          + 0.8 * priority + 0.05 * uniform();
            } else {
                value = backwards ? profit[x][previous] : profit[previous][x];
                value -= priceScale * max(0.0,loss[x]);
                value += urgency / sqrt(slack);
                value += noise * uniform();
                if (guide) {
                    int expected = backwards ? n-1-t : t;
                    int delta = abs(guide->position[x]-expected);
                    value += 7.0 / (1.0 + 0.1*delta);
                    if (previous && guide->position[x] ==
                        guide->position[previous] + (backwards ? -1 : 1))
                        value += inheritance;
                }
            }

            if (value > bestValue) {
                bestValue = value;
                chosen = x;
            }
        }

        if (!chosen) return Plan{};
        result.order[backwards ? n-1-t : t] = chosen;
        used[chosen] = true;
        --count[deadline[chosen]];
        const auto& next = backwards ? predecessor[chosen] : successor[chosen];
        for (int x : next) --degree[x];
        for (int x = 1; x <= n; ++x) {
            if (!used[x])
                loss[x] -= backwards ? regret[chosen][x] : regret[x][chosen];
        }
        previous = chosen;
    }
    evaluate(result);
    return result;
}

// 核心构造：一条有序主链，与一条由小型子集格串联的副链交织。
// 每个格点代表已经执行的任务集合，故累计长度无需作为状态。
// 一次动态规划同时决定跨链位置、组内排列和全部连接边。

struct Piece {
    int start, len, first, last;
    int low, high, out, pay;
    int left, right, need;
};

struct Node {
    int low, high, len, out;
    int count, incoming[K], arow;
};

Piece A[N], B[N];
Node nodes[MAX_NODE];

int na, nb, stride, rowCount;
int tag[N], prefixLength[N], prefixOutput[N];
int minTaken[N], maxTaken[N], lowerIndex[N], suffixRight[N];
int rowPiece[MAX_ROW];
double dp[MAX_CELL];
uint16_t previousRow[MAX_CELL];

bool marked[N], glue[N];
const Plan* sourceA;
const Plan* sourceB;

double (*weight)[N];
double expense;

/** 把连续继承的任务压成片段，并计算片段起点的精确可行窗。 */
void formPieces(const Plan& source, bool second) {
    int& size = second ? nb : na;
    Piece* pieces = second ? B : A;
    size = 0;
    for (int i = 0; i < n;) {
        int x = source.order[i];
        if (marked[x] != second) {
            ++i;
            continue;
        }
        int start = i;
        Piece p{};
        p.start = start;
        p.first = x;
        p.low = 0;
        p.high = n;
        ++size;
        while (true) {
            x = source.order[i];
            tag[x] = second ? -size : size;
            p.low = max(p.low, earliest[x] - p.len);
            p.high = min(p.high, latest[x] - p.len);
            p.out += output[x];
            p.pay += price[x];
            p.last = x;
            ++p.len;
            ++i;
            if (i == n || !glue[x] || marked[source.order[i]] != second)
                break;
        }
        pieces[size] = p;
    }
}

/**
 * 将跨链先后关系转换成副链片段可插入的主链下标区间。
 * 同组依赖采用位掩码，整组之间天然继承父路径的拓扑序。
 */
bool prepareLattice(const Plan& left, const Plan& right, int group) {
    sourceA = &left;
    sourceB = &right;
    formPieces(left,false);
    formPieces(right,true);
    if (!na || !nb) return false;

    stride = na+1;
    prefixLength[0] = prefixOutput[0] = 0;
    for (int i = 1; i <= na; ++i) {
        prefixLength[i] = prefixLength[i-1] + A[i].len;
        prefixOutput[i] = prefixOutput[i-1] + A[i].out;
    }

    for (int j = 1; j <= nb; ++j) {
        Piece& b = B[j];
        b.left = b.need = 0;
        b.right = na;
        int groupStart = (j-1)/group*group+1;
        for (int q = 0; q < b.len; ++q) {
            int x = right.order[b.start+q];
            for (int y : predecessor[x]) {
                if (tag[y] > 0)
                    b.left = max(b.left,tag[y]);
                else {
                    int h = -tag[y];
                    if (h != j && h >= groupStart)
                        b.need |= 1 << (h-groupStart);
                }
            }
            for (int y : successor[x])
                if (tag[y] > 0)
                    b.right = min(b.right,tag[y]-1);
        }
        if (b.left > b.right || b.low > b.high) return false;
    }

    suffixRight[nb+1] = na;
    for (int j = nb; j >= 1; --j)
        suffixRight[j] = min(suffixRight[j+1],B[j].right);

    // 已执行副链长度固定后，主链可达下标构成一个区间。
    fill(minTaken,minTaken+n+2,0);
    fill(maxTaken,maxTaken+n+2,na);
    for (int i = 1; i <= na; ++i) {
        int d = A[i].high-prefixLength[i-1]+1;
        d = clamp(d,0,n+1);
        minTaken[d] = max(minTaken[d],i);
        d = A[i].low-prefixLength[i-1]-1;
        if (d >= 0) {
            d = min(d,n+1);
            maxTaken[d] = min(maxTaken[d],i-1);
        }
    }
    for (int t = 1; t <= n+1; ++t)
        minTaken[t] = max(minTaken[t],minTaken[t-1]);
    for (int t = n; t >= 0; --t)
        maxTaken[t] = min(maxTaken[t],maxTaken[t+1]);

    int pos = 0;
    for (int t = 0; t <= n+1; ++t) {
        while (pos <= na && prefixLength[pos] < t) ++pos;
        lowerIndex[t] = pos;
    }
    return true;
}

/** 为一条格边分配连续的主链状态及其回溯编号。 */
inline int newRow(int piece) {
    int r = ++rowCount;
    rowPiece[r] = piece;
    return r;
}

/**
 * 在同一副链集合内沿主链推进。
 * 所有入边均可接主链，连接收益依赖于最后一个真实任务。
 */
inline void advanceA(Node& v) {
    int r = v.arow = newRow(0);
    int base = r*stride;
    dp[base+v.low] = NEG;

    int incoming[K], last[K];
    for (int j = 0; j < v.count; ++j) {
        incoming[j] = v.incoming[j]*stride;
        last[j] = B[rowPiece[v.incoming[j]]].last;
    }

    for (int i = v.low; i < v.high; ++i) {
        const Piece& x = A[i+1];
        double best = dp[base+i] + weight[A[i].last][x.first];
        int from = r;
        for (int j = 0; j < v.count; ++j) {
            double z = dp[incoming[j]+i] + weight[last[j]][x.first];
            if (z > best) {
                best = z;
                from = v.incoming[j];
            }
        }
        dp[base+i+1] = best - expense * double(x.pay)
                            * (prefixOutput[i]+v.out);
        previousRow[base+i+1] = uint16_t(from);
    }
}

/**
 * 将一个副链片段接到所有可行前缀。
 * 片段内部费用不随交织方式变化，只需支付跨片段费用。
 */
inline void advanceB(const Node& v, Node& w, int j) {
    const Piece& x = B[j];
    int l = max({v.low,w.low,x.left});
    int h = min({v.high,w.high,x.right});
    int release = x.low-v.len;
    int deadline = x.high-v.len;
    if (deadline < 0 || release > n) return;
    if (release > 0) l = max(l,lowerIndex[release]);
    h = min(h,lowerIndex[min(n+1,deadline+1)]-1);
    if (l > h) return;

    int r = newRow(j);
    w.incoming[w.count++] = r;
    int base = r*stride;
    fill(dp+base+w.low,dp+base+l,NEG);
    fill(dp+base+h+1,dp+base+w.high+1,NEG);

    int incoming[K];
    double link[K];
    for (int k = 0; k < v.count; ++k) {
        int source = v.incoming[k];
        incoming[k] = source*stride;
        link[k] = weight[B[rowPiece[source]].last][x.first];
    }

    double rate = expense * double(x.pay);
    int horizontal = v.arow*stride;
    for (int i = l; i <= h; ++i) {
        double best = dp[horizontal+i] + weight[A[i].last][x.first];
        int from = v.arow;
        for (int k = 0; k < v.count; ++k) {
            double z = dp[incoming[k]+i] + link[k];
            if (z > best) {
                best = z;
                from = v.incoming[k];
            }
        }
        dp[base+i] = best - rate*(prefixOutput[i]+v.out);
        previousRow[base+i] = uint16_t(from);
    }
}

/**
 * 在主链下标与副链子集格的乘积图上求最长路径。
 * 每组至多五个片段，层间完整合并，空间上界约一百四十万格。
 * 费用模式直接求此构造空间中的最小整数费用。
 */
bool weave(int group, double multiplier, bool costOnly, Plan& answer) {
    weight = costOnly ? zeroProfit : profit;
    expense = costOnly ? 1.0 : multiplier * scaleValue / budget;

    rowCount = 0;
    rowPiece[0] = 0;
    nodes[0] = {};
    nodes[0].low = minTaken[0];
    nodes[0].high = min(maxTaken[0],suffixRight[1]);
    if (nodes[0].low != 0 || nodes[0].high < 0) return false;
    nodes[0].count = 1;
    nodes[0].incoming[0] = 0;
    dp[0] = 0;
    fill(dp+1,dp+nodes[0].high+1,NEG);

    int base = 0, required = 0;
    for (int first = 1; first <= nb; first += group) {
        int count = min(group,nb-first+1);
        int full = (1<<count)-1;

        for (int mask = 1; mask <= full; ++mask) {
            Node& v = nodes[base+mask];
            v.count = 0;
            int bit = countr_zero(unsigned(mask));
            const Node& prior = nodes[base+(mask&(mask-1))];
            v.len = prior.len + B[first+bit].len;
            v.out = prior.out + B[first+bit].out;
            v.low = max(required,minTaken[v.len]);
            v.high = min(suffixRight[first+count],maxTaken[v.len]);
            for (int k = 0; k < count; ++k) {
                if (mask & (1<<k))
                    v.low = max(v.low,B[first+k].left);
                else
                    v.high = min(v.high,B[first+k].right);
            }
        }

        for (int mask = 0; mask < full; ++mask) {
            Node& v = nodes[base+mask];
            if (!v.count || v.low > v.high) continue;
            advanceA(v);
            int available = full ^ mask;
            while (available) {
                int bit = countr_zero(unsigned(available));
                available &= available-1;
                int j = first+bit;
                if (B[j].need & ~mask) continue;
                Node& w = nodes[base+(mask|(1<<bit))];
                if (w.low <= w.high) advanceB(v,w,j);
            }
        }
        for (int j = first; j < first+count; ++j)
            required = max(required,B[j].left);
        base += full;
        if (!nodes[base].count) return false;
    }

    Node& terminal = nodes[base];
    if (terminal.low > na || terminal.high < na || !terminal.count)
        return false;
    advanceA(terminal);

    int row = terminal.arow;
    double best = dp[row*stride+na];
    for (int j = 0; j < terminal.count; ++j) {
        int r = terminal.incoming[j];
        if (dp[r*stride+na] > best) {
            row = r;
            best = dp[r*stride+na];
        }
    }
    if (best < NEG/2) return false;

    int i = na, end = n;
    while (row) {
        int prior = previousRow[row*stride+i];
        int j = rowPiece[row];
        const Piece& x = j ? B[j] : A[i];
        const Plan& source = j ? *sourceB : *sourceA;
        end -= x.len;
        if (end < 0) return false;
        for (int k = 0; k < x.len; ++k)
            answer.order[end+k] = source.order[x.start+k];
        if (!j) --i;
        row = prior;
    }
    if (end || i) return false;
    evaluate(answer);
    return true;
}

/** 估算断开某个位置附近的代价，用于选择继承片段的边界。 */
inline double boundaryValue(const Plan& s, int i) {
    if (i <= 0 || i >= n) return 0;
    return profit[s.order[i-1]][s.order[i]];
}

/** 小型锦标赛优先选取较弱的连接边。 */
int chooseCut(const Plan& s, int left, int right, int draws) {
    int result = left + pick(right-left+1);
    while (--draws > 0) {
        int x = left + pick(right-left+1);
        if (boundaryValue(s,x) < boundaryValue(s,result)) result = x;
    }
    return result;
}

/**
 * 构造互补的两条继承链。
 * 长切分允许远距离交织，稀疏片段格允许跨区域重排，
 * 随机分色和弱边切割则产生不同规模的全局构造空间。
 */
int partitionPath(const Plan& s, int mode, bool crossing) {
    fill(marked,marked+n+1,false);
    fill(glue,glue+n+1,false);
    int group = 1;

    if (mode == 0) {
        int cut = chooseCut(s,1,n-1,1+pick(4));
        bool invert = pick(2);
        for (int i = 0; i < n; ++i)
            marked[s.order[i]] = (i < cut) ^ invert;
    } else if (mode == 1) {
        int run = 1+pick(max(1,min(35,n/4)));
        bool color = pick(2);
        for (int i = 0; i < n;) {
            int end = min(n,i+1+pick(2*run));
            for (; i < end; ++i) marked[s.order[i]] = color;
            color = !color;
        }
    } else if (mode == 2) {
        int proportion = 12+pick(40);
        for (int i = 0; i < n; ++i)
            marked[s.order[i]] = pick(100) < proportion;
        group = proportion < 25 ? 2+pick(2) : 1;
    } else if (mode == 3) {
        // 少量完整片段进入自由子集格，主链保留所有插入位置。
        group = 3+pick(3);
        int chunks = group + pick(group+2);
        int maxLength = 1+pick(max(1,min(20,n/10)));
        for (int z = 0; z < chunks; ++z) {
            int l = chooseCut(s,0,n-1,1+pick(5));
            int r = min(n,l+1+pick(maxLength));
            if (r > l+1) r = chooseCut(s,l+1,r,1+pick(4));
            for (int i = l; i < r; ++i) {
                marked[s.order[i]] = true;
                if (i+1 < r) glue[s.order[i]] = true;
            }
        }
    } else if (mode == 4) {
        // 释放断开后损失较小的任务，由子集格重新确定相对次序。
        group = 3+pick(3);
        int amount = min(n-1,group+pick(2*group+1));
        for (int z = 0; z < amount; ++z) {
            int selected = -1;
            double minimum = 1e100;
            int draws = 2+pick(7);
            for (int q = 0; q < draws; ++q) {
                int i = pick(n), x = s.order[i];
                if (marked[x]) continue;
                int a = i ? s.order[i-1] : 0;
                int b = i+1 < n ? s.order[i+1] : 0;
                double loss = profit[a][x]+profit[x][b]-profit[a][b];
                if (loss < minimum) {
                    minimum = loss;
                    selected = x;
                }
            }
            if (selected > 0) marked[selected] = true;
        }
    } else if (mode == 5) {
        // 两条链同时压缩强连接，扩大每个格点代表的任务跨度。
        group = 2+pick(4);
        int target = 12+pick(38);
        int width = max(1,n/target);
        for (int i = 0; i < n;) {
            int end = min(n,i+1+pick(2*width+1));
            if (end < n && end > i+1)
                end = chooseCut(s,i+1,end,2+pick(4));
            bool color = pick(2);
            for (; i < end; ++i) {
                marked[s.order[i]] = color;
                if (i+1 < end) glue[s.order[i]] = true;
            }
        }
    } else {
        // 区域继承适合在两个父路径之间交换若干完整时段。
        int length = 2+pick(max(1,n-2));
        length = min(length,n-1);
        int l = pick(n-length+1), r = l+length;
        for (int i = l; i < r; ++i) marked[s.order[i]] = true;
        group = 1 + (length < 40 ? pick(3) : pick(2));
    }

    if (crossing) {
        // 两条父路径中只有连续的任务才能安全形成继承片段。
        fill(glue,glue+n+1,false);
        if (group > 3) group = 2+pick(2);
    }

    int total = 0;
    for (int x = 1; x <= n; ++x) total += marked[x];
    if (!total || total == n) {
        fill(glue,glue+n+1,false);
        int cut = 1+pick(n-1);
        for (int i = 0; i < n; ++i)
            marked[s.order[i]] = i < cut;
        group = 1;
    }
    return group;
}

/** 对继承边收取一次固定费用，构造结构不同的候选路径。 */
void changeInheritance(const Plan& s, double delta) {
    for (int i = 1; i < n; ++i)
        profit[s.order[i-1]][s.order[i]] += delta;
}

/**
 * 在同一构造格上调整预算影子价格。
 * 若首次结果超支，利用两条路径的费用差估计下一次斜率。
 */
bool makeChild(const Plan& a, const Plan& b, int mode, bool diversify,
               bool minimizeCost, Plan& child) {
    bool cross = &a != &b;
    int group = partitionPath(a,mode,cross);
    if (!prepareLattice(a,b,group)) return false;

    double multiplier = pressure;
    if (a.cost > budget && !minimizeCost)
        multiplier = max(2.0,pressure*1.7);
    if (diversify && !minimizeCost)
        multiplier *= 0.85+0.5*uniform();

    double tax = diversify && !minimizeCost
               ? 5.0+uniform()*uniform()*45.0 : 0.0;

    if (tax) changeInheritance(a,-tax);
    bool ok = weave(group,multiplier,minimizeCost,child);
    if (tax) changeInheritance(a,tax);
    if (!ok) return false;

    remember(child);
    if (minimizeCost) return true;

    if (!diversify && !cross && a.cost <= budget) {
        if (child.cost > budget)
            pressure = min(1e6,pressure*1.17+0.05);
        else if (child.cost < 0.995*budget)
            pressure = max(1.0,pressure*0.97);
        else
            pressure = max(1.0,pressure*0.996);
    }

    if (child.cost > budget && a.cost <= budget && !expired()) {
        double slope = multiplier*1.4;
        if (child.cost > a.cost) {
            double difference = child.gain-a.gain
                              - 0.002*scaleValue*(child.danger-a.danger);
            slope = max(slope,difference*budget/
                        (scaleValue*double(child.cost-a.cost))*1.015);
        }

        Plan alternative;
        if (weave(group,min(1e8,slope),false,alternative)) {
            remember(alternative);
            if (better(alternative,child)) child = alternative;
        }
        if (child.cost > budget && !expired() && !cross) {
            if (weave(group,1.0,true,alternative)) {
                remember(alternative);
                if (better(alternative,child)) child = alternative;
            }
        }
    }
    return true;
}

long long visits = 0;
bool stopExact = false;

/** 对小实例逐层枚举所有合法拓扑前缀，按费用下界剪枝。 */
void enumerate(Plan& s, int depth, unsigned used, i64 length,
               i64 paid, i64 remainingPrice, i64 fixedCost) {
    if (stopExact) return;
    if ((++visits & 4095) == 0 && expired()) {
        stopExact = true;
        return;
    }
    if (paid + length*remainingPrice + fixedCost > budget) return;
    if (depth == n) {
        evaluate(s);
        remember(s);
        return;
    }

    for (int x = 1; x <= n; ++x) {
        if (used & (1u<<x)) continue;
        if (latest[x] < depth) return;
    }
    for (int x = 1; x <= n; ++x) {
        if ((used & (1u<<x)) || earliest[x] > depth) continue;
        bool ready = true;
        for (int p : predecessor[x])
            if (!(used & (1u<<p))) {
                ready = false;
                break;
            }
        if (!ready) continue;
        s.order[depth] = x;
        i64 own = i64(output[x])*outputPrice[x];
        enumerate(s,depth+1,used|(1u<<x),length+output[x],
                  paid+length*price[x]+own,
                  remainingPrice-price[x],fixedCost-own);
    }
}

/** 用双向费用构造和多种收益构造建立首代路径库。 */
void initialize() {
    for (int k = 0; k < 8; ++k) {
        if (k && expired()) break;
        Plan s = construct(k&1,true,nullptr,1.0,k/2);
        if (s.cost != numeric_limits<i64>::max()) admit(s);
    }

    for (int k = 0; k < 10 && !expired(); ++k) {
        static constexpr double factors[] = {
            0.16,0.35,0.65,1.0,1.65
        };
        Plan s = construct(k&1,false,nullptr,factors[k/2],0);
        if (s.cost != numeric_limits<i64>::max()) admit(s);
    }

    if (champion.cost <= budget) {
        int count = 0;
        for (int i = 0; i < populationSize; ++i)
            if (population[i].cost <= budget)
                population[count++] = population[i];
        populationSize = count;
        if (!count) admit(champion);
    }
}

/**
 * 每代从父路径抽取互补继承链，重新求解完整路径。
 * 交叉失败时换用同源格，保证至少保留一条结构可行路径。
 * 只有真实目标参与精英选择，全程无温度或概率接受机制。
 */
void search() {
    int stagnant = 0;
    bool hadFeasible = champion.cost <= budget;

    while (!expired()) {
        ++generation;
        bool costOnly = champion.cost > budget;
        if (generation % 32 == 1 && !costOnly) {
            double target = quality + champion.gain;
            if (abs(target-scaleValue) > max(1.0,scaleValue*0.006))
                refreshProfit(target);
        }

        Plan x = parent();
        if (x.cost > budget && !costOnly) x = champion;

        int choice = pick(100);
        bool fresh = choice < (costOnly ? 16 : 9);
        bool cross = !fresh && populationSize > 1 && choice < 44;
        bool diverse = !costOnly && !fresh && !cross &&
                       (choice < 68 || stagnant > 100);

        if (fresh) {
            const Plan* guide = pick(4) ? &x : nullptr;
            double factor = pressure*(0.2+1.6*uniform());
            Plan t = construct(pick(2),costOnly,guide,factor,1+pick(3));
            if (t.cost != numeric_limits<i64>::max()) {
                x = t;
                remember(x);
            }
        }

        Plan bestGenerated = x;
        int rounds = costOnly ? 4+pick(5) : 3+pick(5);
        bool changed = false;

        for (int r = 0; r < rounds && !expired(); ++r) {
            Plan child;
            bool useCross = r == 0 && cross;
            bool useTax = r == 0 && diverse;
            bool minimize = champion.cost > budget ||
                            (x.cost > budget && r+2 >= rounds);

            int mode;
            if (useCross) {
                static constexpr int modes[] = {0,1,2,4,6,6,6};
                mode = modes[pick(7)];
            } else if (minimize) {
                static constexpr int modes[] = {0,0,1,1,2,3,4,5,6};
                mode = modes[pick(9)];
            } else {
                static constexpr int modes[] = {
                    0,0,1,1,2,2,3,3,4,4,5,5,6
                };
                mode = modes[pick(13)];
            }

            bool ok;
            if (useCross) {
                const Plan& other = population[pick(populationSize)];
                ok = makeChild(x,other,mode,false,minimize,child);
                if (!ok && !expired())
                    ok = makeChild(x,x,pick(6),true,minimize,child);
            } else {
                ok = makeChild(x,x,mode,useTax,minimize,child);
            }
            if (!ok) continue;

            if (better(child,bestGenerated)) bestGenerated = child;
            if (useCross || useTax || better(child,x) ||
                (x.cost > budget && child.cost == x.cost)) {
                changed = changed || distanceOf(child,x) > 0;
                x = child;
            }
        }

        if (better(x,bestGenerated)) bestGenerated = x;
        admit(bestGenerated);
        if (changed && x.cost <= budget) admit(x);

        if (!hadFeasible && champion.cost <= budget) {
            hadFeasible = true;
            populationSize = 0;
            admit(champion);
            pressure = 1.0;
            refreshProfit(quality+champion.gain);
        }

        if (lastImprovement == generation) {
            stagnant = 0;
            admit(champion);
        } else {
            ++stagnant;
        }

        // 长期停滞后压缩种群，给新构造的不同继承结构留出空间。
        if (stagnant > 220 && populationSize > 6) {
            sort(population,population+populationSize,
                 [](const Plan& a, const Plan& b) {
                     if ((a.cost <= budget) != (b.cost <= budget))
                         return a.cost <= budget;
                     if (a.cost > budget && a.cost != b.cost)
                         return a.cost < b.cost;
                     return a.merit > b.merit;
                 });
            populationSize = 5;
            stagnant = 0;
            admit(champion);
        }
    }
}

/** 启动计时、预处理和全局构造，最后输出保存的最佳完整路径。 */
int run() {
    startTime = Clock::now();
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    readInstance();
    prepare();

    if (n <= 10) {
        Plan seed = construct(false,true,nullptr,1.0,0);
        remember(seed);
        i64 sumPrice = 0, fixed = 0;
        for (int i = 1; i <= n; ++i) {
            sumPrice += price[i];
            fixed += i64(output[i])*outputPrice[i];
        }
        Plan path;
        enumerate(path,0,0,initialLength,0,sumPrice,fixed);
    } else {
        initialize();
        search();
    }

    for (int i = 0; i < n; ++i) {
        if (i) cout << ' ';
        cout << champion.order[i];
    }
    cout << '\n';
    return 0;
}

} // namespace woven

int main() {
    return woven::run();
}