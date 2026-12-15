#include <algorithm>
#include <array>
#include <bit>
#include <bitset>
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

namespace routing {

using namespace std;
using i64 = long long;
using u64 = uint64_t;
using Clock = chrono::steady_clock;

constexpr int N = 505;
constexpr int WIDTH = 8;
constexpr int BEAM = 40;
constexpr int POOL = 15;
constexpr double NEG = -1e90;
constexpr i64 INF = numeric_limits<i64>::max();

Clock::time_point startup;
int n, initialLength;
i64 budget;

int output[N], price[N], outputPrice[N];
int earliest[N], latest[N];
double quality, synergy[N][N], risk[N][N];
double profit[N][N], zeroProfit[N][N];
double density[N], mass[N], regret[2][N][N];
double totalLoss[2][N], opportunity[2][N];
double scaleValue, pressure = 1.0;

vector<int> pred[N], succ[N], topo;
vector<pair<int,int>> edges;
bitset<N> ancestors[N], descendants[N];

u64 rngState = 0x243f6a8885a308d3ULL;
u64 fingerprint[N];
long long generation, lastImprovement;

/** 生成可复现的独立整数随机流。 */
inline uint32_t random32() {
    rngState ^= rngState << 7;
    rngState ^= rngState >> 9;
    rngState ^= rngState << 8;
    return uint32_t(rngState >> 16);
}

/** 在半开整数区间中均匀选取下标。 */
inline int pick(int count) {
    return int((u64(random32()) * unsigned(count)) >> 32);
}

/** 返回半开单位区间内的随机数。 */
inline double uniform() {
    return random32() * (1.0 / 4294967296.0);
}

/** 搜索期限包含读入与预处理时间。 */
inline bool expired() {
    return chrono::duration_cast<chrono::milliseconds>(
        Clock::now() - startup).count() >= SEARCH_MS;
}

struct Plan {
    array<int,N> order{};
    array<int,N> pos{};
    i64 cost = INF;
    double gain = 0, danger = 0, merit = NEG;
};

Plan champion, pool[POOL];
int poolSize;

/** 重算真实整数费用、位置及对数得分。 */
void evaluate(Plan& s) {
    i64 length = initialLength;
    int previous = 0;
    s.cost = 0;
    s.gain = s.danger = 0;
    for (int i = 0; i < n; ++i) {
        int x = s.order[i];
        s.pos[x] = i;
        s.cost += length * price[x] + i64(output[x]) * outputPrice[x];
        length += output[x];
        s.gain += synergy[previous][x];
        s.danger += risk[previous][x];
        previous = x;
    }
    s.merit = log(max(1e-100, quality + s.gain))
            - double(s.cost) / budget - 0.002 * s.danger;
}

/** 可行路径按得分竞争，超支路径优先降低费用。 */
inline bool better(const Plan& a, const Plan& b) {
    if (a.cost <= budget) {
        return b.cost > budget || a.merit > b.merit + 1e-13;
    }
    if (b.cost <= budget) return false;
    return a.cost < b.cost ||
           (a.cost == b.cost && a.merit > b.merit + 1e-13);
}

/** 独立保存全局最好完整路径。 */
void remember(const Plan& s) {
    if (better(s,champion)) {
        champion = s;
        lastImprovement = generation;
    }
}

/** 统计两条路径不共享的有向连接。 */
int distanceOf(const Plan& a, const Plan& b) {
    int d = 0;
    for (int i = 1; i < n; ++i)
        d += b.pos[a.order[i]] != b.pos[a.order[i-1]] + 1;
    return d;
}

/** 相近个体直接竞争，异质个体保留独立繁殖机会。 */
void admit(const Plan& s) {
    if (s.cost == INF) return;
    remember(s);
    if (champion.cost <= budget && s.cost > budget) return;

    int nearest = -1, minimum = n + 1, worst = -1;
    for (int i = 0; i < poolSize; ++i) {
        int d = distanceOf(s,pool[i]);
        if (d < minimum) {
            minimum = d;
            nearest = i;
        }
        if (worst < 0 || better(pool[worst],pool[i])) worst = i;
    }
    if (nearest >= 0 && minimum <= max(2,n/16)) {
        if (better(s,pool[nearest])) pool[nearest] = s;
        return;
    }
    if (poolSize < POOL) pool[poolSize++] = s;
    else if (better(s,pool[worst])) pool[worst] = s;
}

/** 混合全局冠军与规模随机的锦标赛选择。 */
const Plan& parent() {
    if (!poolSize || pick(100) < 35) return champion;
    int a = pick(poolSize);
    int rounds = pick(5);
    while (rounds--) {
        int b = pick(poolSize);
        if (better(pool[b],pool[a])) a = b;
    }
    return pool[a];
}

/** 依据当前收益水平重新线性化风险代价。 */
void refreshProfit(double value) {
    scaleValue = max(1.0,value);
    for (int i = 1; i <= n; ++i)
        for (int j = 1; j <= n; ++j)
            profit[i][j] = synergy[i][j] - 0.002 * scaleValue * risk[i][j];
}

/** 读入单实例并统一使用零基位置。 */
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
        int u,v;
        cin >> u >> v;
        pred[v].push_back(u);
        succ[u].push_back(v);
        edges.emplace_back(u,v);
    }
    for (int i = 1; i <= n; ++i) {
        cin >> earliest[i] >> latest[i];
        --earliest[i];
        --latest[i];
        fingerprint[i] = (u64(random32()) << 32) | random32();
    }
}

/**
 * 计算完整先后闭包。将祖先按释放时刻紧排、后代按截止期倒排，
 * 同时利用位置容量和依赖链长度收紧每个任务的可行窗。
 */
void tightenWindows() {
    int degree[N]{};
    for (int i = 1; i <= n; ++i) {
        degree[i] = int(pred[i].size());
        if (!degree[i]) topo.push_back(i);
    }
    for (int k = 0; k < int(topo.size()); ++k) {
        int u = topo[k];
        for (int v : succ[u]) {
            ancestors[v] |= ancestors[u];
            ancestors[v].set(u);
            if (!--degree[v]) topo.push_back(v);
        }
    }
    for (int k = n-1; k >= 0; --k) {
        int u = topo[k];
        for (int v : succ[u]) {
            descendants[u] |= descendants[v];
            descendants[u].set(v);
        }
    }

    int times[N];
    for (int x : topo) {
        int count = 0;
        for (int y = 1; y <= n; ++y)
            if (ancestors[x][y]) times[count++] = earliest[y];
        sort(times,times+count);
        int t = 0;
        for (int j = 0; j < count; ++j)
            t = max(t,times[j])+1;
        earliest[x] = max(earliest[x],t);
    }
    for (int k = n-1; k >= 0; --k) {
        int x = topo[k], count = 0;
        for (int y = 1; y <= n; ++y)
            if (descendants[x][y]) times[count++] = latest[y];
        sort(times,times+count);
        int t = n-1;
        for (int j = count-1; j >= 0; --j)
            t = min(t,times[j])-1;
        latest[x] = min(latest[x],t);
    }
}

/**
 * 将费用密度投影到先后偏序上，估计每个选择造成的逆序损失。
 * 用有向边的行列机会价值修正前缀构造中的收益偏差。
 */
void prepare() {
    tightenWindows();
    double sumO = 0, sumP = 0;
    for (int i = 1; i <= n; ++i) {
        sumO += output[i];
        sumP += price[i];
    }
    double ratio = sumP / max(1.0,sumO);
    for (int i = 1; i <= n; ++i) {
        mass[i] = price[i] + ratio*output[i];
        density[i] = price[i]/mass[i];
    }

    vector<double> dual(edges.size());
    for (int pass = 0; pass < 48; ++pass) {
        double change = 0;
        for (int t = 0; t < int(edges.size()); ++t) {
            int k = (pass&1) ? int(edges.size())-1-t : t;
            auto [u,v] = edges[k];
            double d = (density[v]-density[u]) /
                       (1.0/mass[u]+1.0/mass[v]);
            d = max(-dual[k],d);
            dual[k] += d;
            density[u] += d/mass[u];
            density[v] -= d/mass[v];
            change = max(change,abs(d)/min(mass[u],mass[v]));
        }
        if (change < 1e-8) break;
    }

    refreshProfit(quality+78.0*(n-1));
    for (int i = 1; i <= n; ++i) {
        for (int j = 1; j <= n; ++j) {
            if (i == j) continue;
            if (!ancestors[i][j] && !ancestors[j][i] &&
                latest[i] >= earliest[j] && latest[j] >= earliest[i]) {
                double projected = max(0.0,density[j]-density[i])
                                 * mass[i]*mass[j]/ratio;
                double raw = max(0.0,double(output[i])*price[j]
                                    -double(output[j])*price[i]);
                double value = 0.83*projected+0.17*raw;
                regret[0][j][i] = value;
                regret[1][i][j] = value;
                totalLoss[0][i] += value;
                totalLoss[1][j] += value;
            }
        }
    }

    double row[N]{}, col[N]{};
    for (int pass = 0; pass < 4; ++pass) {
        for (int i = 1; i <= n; ++i) {
            double best = NEG;
            for (int j = 1; j <= n; ++j) {
                if (i == j || ancestors[i][j] ||
                    earliest[i]+1 > latest[j] ||
                    latest[i]+1 < earliest[j]) continue;
                best = max(best,profit[i][j]-col[j]);
            }
            if (best > NEG/2) row[i] = 0.5*(row[i]+best);
        }
        for (int j = 1; j <= n; ++j) {
            double best = NEG;
            for (int i = 1; i <= n; ++i) {
                if (i == j || ancestors[i][j] ||
                    earliest[i]+1 > latest[j] ||
                    latest[i]+1 < earliest[j]) continue;
                best = max(best,profit[i][j]-row[i]);
            }
            if (best > NEG/2) col[j] = 0.5*(col[j]+best);
        }
    }
    for (int i = 1; i <= n; ++i) {
        opportunity[0][i] = col[i];
        opportunity[1][i] = row[i];
    }
}

struct Prefix {
    int order[N];
    int16_t degree[N], deadlines[N];
    double loss[N];
    double score;
    u64 signature;
};

struct Extension {
    double rank, score;
    int state, task;
    u64 signature;
};

Prefix beams[2][BEAM];
Extension buckets[BEAM*8], choices[BEAM*8];

/**
 * 双向束构造。最早饱和截止期确定可选集合，保证剩余任务仍可匹配。
 * 按已取集合和末任务散列合并前缀，使束宽用于不同的未来选择。
 */
Plan construct(bool reverse, int width, int style, double factor,
               const Plan* guide = nullptr) {
    int release[N], deadline[N];
    Prefix& root = beams[0][0];
    root.score = 0;
    root.signature = 0;
    fill(root.deadlines,root.deadlines+n,0);

    for (int i = 1; i <= n; ++i) {
        release[i] = reverse ? n-1-latest[i] : earliest[i];
        deadline[i] = reverse ? n-1-earliest[i] : latest[i];
        root.degree[i] = int16_t(reverse ? succ[i].size() : pred[i].size());
        ++root.deadlines[deadline[i]];
        root.loss[i] = totalLoss[reverse][i];
    }

    bool costOnly = style < 3;
    double noise = costOnly ? (style == 0 ? 0.0 : 3.5*uniform())
                            : 0.4+11.0*uniform();
    double urgency = costOnly ? 0.7 : 5.0+22.0*uniform();
    double inherit = guide ? 8.0+38.0*uniform() : 0;
    double correction = costOnly ? 0 : 0.25+0.7*uniform();
    double rate = factor*scaleValue/budget;
    int size = 1;
    int bucketCount = width == 1 ? 1 : 8*width;

    for (int t = 0; t < n; ++t) {
        if (width > 1 && !(t&15) && expired()) return Plan{};
        Prefix* current = beams[t&1];
        Prefix* next = beams[(t&1)^1];
        for (int i = 0; i < bucketCount; ++i) buckets[i].rank = NEG;

        for (int k = 0; k < size; ++k) {
            const Prefix& s = current[k];
            int limit = t, count = 0;
            for (; limit < n; ++limit) {
                count += s.deadlines[limit];
                if (count >= limit-t+1) break;
            }
            int previous = t ? s.order[t-1] : 0;

            for (int x = 1; x <= n; ++x) {
                if (s.degree[x] || release[x] > t || deadline[x] > limit)
                    continue;

                double slack = deadline[x]-t+1;
                double priority = reverse ? 1.0-density[x] : density[x];
                double score, rank;
                if (style < 2) {
                    double raw = double(price[x])/mass[x];
                    if (reverse) raw = 1-raw;
                    if (style == 1) priority = 0.55*priority+0.45*raw;
                    score = 100.0*priority;
                    rank = score+urgency/slack+noise*uniform();
                } else {
                    score = s.score-rate*max(0.0,s.loss[x]);
                    if (!costOnly) {
                        score += reverse ? profit[x][previous]
                                         : profit[previous][x];
                        score -= correction*opportunity[reverse][x];
                        if (guide && previous &&
                            guide->pos[x] == guide->pos[previous]
                                            +(reverse ? -1 : 1))
                            score += inherit;
                    } else {
                        score += 0.01*priority;
                    }
                    rank = score+urgency/sqrt(slack)+noise*uniform();
                }

                u64 signature = s.signature ^ fingerprint[x];
                int h = 0;
                if (width > 1) {
                    u64 z = signature + fingerprint[x]*0x9e3779b97f4a7c15ULL;
                    h = int((z^(z>>32)) % unsigned(bucketCount));
                }
                if (rank > buckets[h].rank)
                    buckets[h] = {rank,score,k,x,signature};
            }
        }

        int amount = 0;
        for (int i = 0; i < bucketCount; ++i)
            if (buckets[i].rank > NEG/2) choices[amount++] = buckets[i];
        if (!amount) return Plan{};
        size = min(width,amount);
        if (amount > size)
            nth_element(choices,choices+size,choices+amount,
                [](const Extension& a, const Extension& b) {
                    return a.rank > b.rank;
                });

        for (int k = 0; k < size; ++k) {
            const Extension& e = choices[k];
            Prefix& s = next[k];
            s = current[e.state];
            int x = e.task;
            s.order[t] = x;
            s.signature = e.signature;
            s.score = e.score;
            s.degree[x] = -1;
            --s.deadlines[deadline[x]];
            const auto& adj = reverse ? pred[x] : succ[x];
            for (int y : adj) --s.degree[y];
            if (style >= 2) {
                const double* removed = regret[reverse][x];
                for (int y = 1; y <= n; ++y) s.loss[y] -= removed[y];
            }
        }
    }

    Plan result;
    for (int k = 0; k < size; ++k) {
        Plan s;
        for (int i = 0; i < n; ++i)
            s.order[reverse ? n-1-i : i] = beams[n&1][k].order[i];
        evaluate(s);
        if (better(s,result)) result = s;
        if (width > 1) remember(s);
    }
    return result;
}

// 三种全局构造图共用片段与费用表示。
// 双排名图取两个前缀的并集，天然包含两条父路径。
// 滑动子集图允许跨分组重排，避免固定分组边界。
// 区间图在一次最优路径计算中联合选择多个远距离交换。

struct Piece {
    int start, len, last;
    int low, high, out, pay;
};

Piece piece[N];
int owner[N], sequence[2][N], positionIn[2][N];
int blocker[2][N], need[N][WIDTH];
int pieceCount, windowWidth;
const Plan* source;

double (*weight)[N];
double expense;
bool interrupted;
int workCounter;
unsigned version;

template<int D>
struct Cell {
    unsigned stamp;
    int count;
    int head[D], next[D];
    double value[D];
};

Cell<2> grid[N*N];
Cell<WIDTH> band[N*(1<<(WIDTH-1))];

/** 优先从连接较弱的位置选择一个片段边界。 */
int chooseCut(const Plan& s, int left, int right, int draws) {
    int result = left+pick(right-left+1);
    while (--draws > 0) {
        int z = left+pick(right-left+1);
        if (profit[s.order[z-1]][s.order[z]] <
            profit[s.order[result-1]][s.order[result]]) result = z;
    }
    return result;
}

/** 把完整继承的链段压缩为具有精确起点窗的任务。 */
void makePieces(const Plan& s, int span) {
    source = &s;
    pieceCount = 0;
    for (int i = 0; i < n;) {
        int end = i+1;
        if (span > 1) {
            end = min(n,i+1+pick(2*span));
            if (end < n && end > i+1)
                end = chooseCut(s,i+1,end,2+pick(4));
        }
        int head = s.order[i];
        Piece p{i,0,head,0,n,0,0};
        sequence[0][pieceCount++] = head;
        while (i < end) {
            int x = s.order[i++];
            owner[x] = head;
            p.low = max(p.low,earliest[x]-p.len);
            p.high = min(p.high,latest[x]-p.len);
            p.last = x;
            p.out += output[x];
            p.pay += price[x];
            ++p.len;
        }
        piece[head] = p;
    }
}

/**
 * 构造双排名。完整父序列可直接交叉，也可以把互补片段
 * 分别放到两份排名的前端，得到两条可任意交织的继承链。
 */
void prepareGrid(const Plan& a, const Plan* b, int mode) {
    int span = 1;
    if (!b && mode >= 3)
        span = 2+pick(max(1,n/(15+pick(45))));
    makePieces(a,span);
    int m = pieceCount;

    if (b) {
        for (int i = 0; i < m; ++i) sequence[1][i] = b->order[i];
    } else {
        int first[N], second[N], na = 0, nb = 0;
        int cut = m > 1 ? 1+pick(m-1) : 0;
        int proportion = 8+pick(44);
        int run = 1+pick(max(1,min(28,m/4)));
        int remaining = 0;
        bool color = pick(2);

        for (int i = 0; i < m; ++i) {
            int x = sequence[0][i];
            bool selected;
            if (mode == 0) {
                selected = i < cut;
            } else if (mode == 1 || mode == 4) {
                if (!remaining) {
                    remaining = 1+pick(2*run);
                    color = !color;
                }
                --remaining;
                selected = color;
            } else {
                selected = pick(100) < proportion;
            }
            if (selected) second[nb++] = x;
            else first[na++] = x;
        }

        if ((!na || !nb) && m > 1) {
            na = cut;
            nb = m-cut;
            copy_n(sequence[0],na,first);
            copy_n(sequence[0]+na,nb,second);
        }
        copy_n(first,na,sequence[0]);
        copy_n(second,nb,sequence[0]+na);
        copy_n(second,nb,sequence[1]);
        copy_n(first,na,sequence[1]+nb);
    }

    for (int d = 0; d < 2; ++d) {
        fill(blocker[d],blocker[d]+n+1,-1);
        for (int i = 0; i < m; ++i)
            positionIn[d][sequence[d][i]] = i;
    }

    // 未取集合恰好是两个排名后缀的交集。
    // 对每个可选头部，只需检查另一个排名上的最远阻塞者。
    for (auto [u,v] : edges) {
        int x = owner[u], y = owner[v];
        if (x == y) continue;
        for (int d = 0; d < 2; ++d) {
            if (positionIn[d][x] > positionIn[d][y])
                blocker[d][y] = max(blocker[d][y],positionIn[d^1][x]);
        }
    }
}

/** 为滑动子集图建立相对前驱位掩码。 */
void prepareBand(const Plan& s, int span, int width) {
    makePieces(s,span);
    windowWidth = min(width,pieceCount);
    for (int i = 0; i < pieceCount; ++i) {
        positionIn[0][sequence[0][i]] = i;
        fill(need[i],need[i]+windowWidth,0);
    }
    for (auto [u,v] : edges) {
        int a = positionIn[0][owner[u]];
        int b = positionIn[0][owner[v]];
        if (a == b || b-a >= windowWidth) continue;
        for (int i = max(0,b-windowWidth+1); i <= a; ++i)
            need[i][b-i] |= 1<<(a-i);
    }
}

/**
 * 双排名状态由两份排名中第一个未执行片段唯一确定。
 * 每条状态边消耗一个头部，再跳过另一份排名已消耗的片段。
 * 状态中的执行位置与累计输出由集合唯一确定，可精确计费。
 */
void solveGrid(int id, int t, int out) {
    Cell<2>& cell = grid[id];
    if (cell.stamp == version || interrupted) return;
    cell.stamp = version;
    cell.count = 0;
    if (!(++workCounter&8191) && expired()) {
        interrupted = true;
        return;
    }

    int i = id/N, j = id%N;
    int x = sequence[0][i], y = sequence[1][j];
    if (piece[x].high < t || piece[y].high < t) return;

    for (int d = 0; d < 2; ++d) {
        if (d && x == y) break;
        int z = d ? y : x;
        const Piece& p = piece[z];
        if (t < p.low || blocker[d][z] >= (d ? i : j)) continue;

        double best = 0;
        int nextId = -1;
        if (t+p.len < n) {
            int a = i+(z == x), b = j+(z == y);
            while (a < pieceCount && positionIn[1][sequence[0][a]] < b)
                ++a;
            while (b < pieceCount && positionIn[0][sequence[1][b]] < a)
                ++b;
            if (a == pieceCount || b == pieceCount) continue;
            nextId = a*N+b;
            solveGrid(nextId,t+p.len,out+p.out);
            if (interrupted) return;
            const Cell<2>& next = grid[nextId];
            best = NEG;
            for (int k = 0; k < next.count; ++k)
                best = max(best,next.value[k]+weight[p.last][next.head[k]]);
            if (best < NEG/2) continue;
        }

        int k = cell.count++;
        cell.head[k] = z;
        cell.next[k] = nextId;
        cell.value[k] = best-expense*double(p.pay)*out;
    }
}

/**
 * 滑动子集状态记录首个未取片段和其后已提前取出的片段。
 * 每次释放首项后窗口自动前移，使相邻窗口共享全部历史决策。
 */
void solveBand(int id, int t, int out) {
    constexpr int STRIDE = 1<<(WIDTH-1);
    Cell<WIDTH>& cell = band[id];
    if (cell.stamp == version || interrupted) return;
    cell.stamp = version;
    cell.count = 0;
    if (!(++workCounter&4095) && expired()) {
        interrupted = true;
        return;
    }

    int i = id/STRIDE, mask = id%STRIDE;
    if (piece[sequence[0][i]].high < t) return;
    int amount = min(windowWidth,pieceCount-i);
    unsigned used = unsigned(mask)<<1;
    unsigned available = ((1u<<amount)-1) & ~used;

    while (available) {
        int h = countr_zero(available);
        available &= available-1;
        if (unsigned(need[i][h]) & ~used) continue;

        int z = sequence[0][i+h];
        const Piece& p = piece[z];
        if (t < p.low || t > p.high) continue;

        double best = 0;
        int nextId = -1;
        if (t+p.len < n) {
            if (h) {
                nextId = i*STRIDE+(mask | (1<<(h-1)));
            } else {
                int shift = 1+countr_one(unsigned(mask));
                nextId = (i+shift)*STRIDE+(mask>>shift);
            }
            solveBand(nextId,t+p.len,out+p.out);
            if (interrupted) return;
            const Cell<WIDTH>& next = band[nextId];
            best = NEG;
            for (int k = 0; k < next.count; ++k)
                best = max(best,next.value[k]+weight[p.last][next.head[k]]);
            if (best < NEG/2) continue;
        }

        int k = cell.count++;
        cell.head[k] = z;
        cell.next[k] = nextId;
        cell.value[k] = best-expense*double(p.pay)*out;
    }
}

/** 由最优后缀标签逐段恢复完整任务排列。 */
template<int D>
bool recover(Cell<D>* cells, Plan& answer) {
    int id = 0, previous = 0, length = 0;
    while (id >= 0) {
        const Cell<D>& c = cells[id];
        if (!c.count) return false;
        int choice = 0;
        double best = NEG;
        for (int k = 0; k < c.count; ++k) {
            double value = c.value[k]+weight[previous][c.head[k]];
            if (value > best) {
                best = value;
                choice = k;
            }
        }
        const Piece& p = piece[c.head[choice]];
        if (length+p.len > n) return false;
        copy_n(source->order.data()+p.start,p.len,
               answer.order.data()+length);
        length += p.len;
        previous = p.last;
        id = c.next[choice];
    }
    if (length != n) return false;
    evaluate(answer);
    return true;
}

int packetA, packetB;
int lowStart[N], highEnd[N], stopAt[N];
i64 prefixOut[N], prefixPay[N];

/**
 * 将两个远隔片段及中间链的所有位置、依赖限制变成端点界。
 * 允许其中一个片段为空，从而同时支持整段的远距离迁移。
 */
void prepareIntervals(const Plan& s, int a, int b) {
    source = &s;
    packetA = a;
    packetB = b;
    prefixOut[0] = prefixPay[0] = 0;

    for (int i = 0; i < n; ++i) {
        int x = s.order[i];
        prefixOut[i+1] = prefixOut[i]+output[x];
        prefixPay[i+1] = prefixPay[i]+price[x];
    }

    for (int i = 0; i <= n; ++i) {
        highEnd[i] = n;
        lowStart[i] = 0;
        if (i+a <= n) {
            for (int k = 0; k < a; ++k) {
                int x = s.order[i+k];
                highEnd[i] = min(highEnd[i],latest[x]-k+a);
                for (int y : succ[x])
                    if (s.pos[y] >= i+a)
                        highEnd[i] = min(highEnd[i],s.pos[y]);
            }
        }
        if (i+b <= n) {
            for (int k = 0; k < b; ++k) {
                int x = s.order[i+k];
                lowStart[i] = max(lowStart[i],earliest[x]-k);
                for (int y : pred[x])
                    if (s.pos[y] < i)
                        lowStart[i] = max(lowStart[i],s.pos[y]+1);
            }
        }
    }

    stopAt[n] = n;
    for (int i = n-1; i >= 0; --i) {
        int x = s.order[i], t = i+b-a;
        stopAt[i] = (t < earliest[x] || t > latest[x]) ? i : stopAt[i+1];
    }
}

/**
 * 在位置区间图上求最长路径，联合决定任意多个互不干扰的重构。
 * 对 L M R 变为 R M L，费用由三组输出量和输入单价叉积精确给出。
 * 每条区间边保留一个末尾锚点，保证连接收益可直接相加。
 */
bool solveIntervals(Plan& answer) {
    const Plan& s = *source;
    const int* v = s.order.data();
    int a = packetA, b = packetB;
    double dp[N];
    int from[N];
    fill(dp,dp+n+2,NEG);
    dp[0] = 0;

    for (int i = 0; i <= n; ++i) {
        if (dp[i] > dp[i+1]) {
            dp[i+1] = dp[i];
            from[i+1] = i;
        }
        int m = i+a;
        if (m >= n || m+b >= n) continue;
        int limit = min({n-b,highEnd[i]-b,stopAt[m]});
        if (limit <= m) continue;

        int u = i ? v[i-1] : 0;
        int f = v[m];
        int x = a ? v[i] : 0;
        int y = a ? v[m-1] : 0;
        i64 lo = prefixOut[m]-prefixOut[i];
        i64 lp = prefixPay[m]-prefixPay[i];
        double base = dp[i]-(a ? weight[u][x]+weight[y][f]
                               : weight[u][f]);
        if (!b) base += weight[u][f];

        for (int j = m+1; j <= limit; ++j) {
            if (lowStart[j] > i) continue;
            int end = j+b;
            int h = v[j-1];
            int w = end < n ? v[end] : 0;
            double value = base;

            if (b) {
                int z = v[j], e = v[end-1];
                value += weight[u][z]+weight[e][f]
                       - weight[h][z]-weight[e][w];
            } else {
                value -= weight[h][w];
            }
            value += a ? weight[h][x]+weight[y][w] : weight[h][w];

            i64 mo = prefixOut[j]-prefixOut[m];
            i64 mp = prefixPay[j]-prefixPay[m];
            i64 ro = prefixOut[end]-prefixOut[j];
            i64 rp = prefixPay[end]-prefixPay[j];
            i64 delta = ro*(lp+mp)-rp*(lo+mo)+mo*lp-mp*lo;
            value -= expense*double(delta);
            if (value > dp[end+1]+1e-10) {
                dp[end+1] = value;
                from[end+1] = i;
            }
        }
    }

    answer.order = s.order;
    for (int k = n+1; k > 0;) {
        int i = from[k];
        if (i+1 != k) {
            int end = k-1, j = end-b, m = i+a;
            int write = i;
            for (int h = j; h < end; ++h) answer.order[write++] = v[h];
            for (int h = m; h < j; ++h) answer.order[write++] = v[h];
            for (int h = i; h < m; ++h) answer.order[write++] = v[h];
        }
        k = i;
    }
    evaluate(answer);
    return true;
}

enum Graph { GRID, BAND, INTERVAL };

/** 在选定构造图上改变费用斜率并重新求解。 */
bool solve(Graph graph, double multiplier, bool costOnly, Plan& result) {
    weight = costOnly ? zeroProfit : profit;
    expense = costOnly ? 1.0 : multiplier*scaleValue/budget;
    interrupted = false;
    workCounter = 0;
    ++version;
    if (graph == INTERVAL) return solveIntervals(result);
    if (graph == BAND) {
        solveBand(0,0,0);
        return !interrupted && recover(band,result);
    }
    solveGrid(0,0,0);
    return !interrupted && recover(grid,result);
}

/** 对部分继承连接施加确定性折价，引导构造图产生新的连接组合。 */
void inheritanceTax(const Plan& s, int left, int right, double tax) {
    for (int i = left; i < right; ++i) {
        int x = s.order[i-1], y = s.order[i];
        profit[x][y] = synergy[x][y]-0.002*scaleValue*risk[x][y]-tax;
    }
}

/** 随机选择两段长度，覆盖单任务交换、旋转和长片段交换。 */
void selectPackets(int& a, int& b) {
    int mode = pick(100);
    int cap = max(1,min(24,n/5));
    if (mode < 23) {
        a = b = 1;
    } else if (mode < 57) {
        a = pick(100) < 46 ? 1 : 1+pick(cap);
        b = 0;
        if (pick(2)) swap(a,b);
    } else if (mode < 80) {
        a = 1;
        b = 2+pick(min(7,cap));
        if (pick(2)) swap(a,b);
    } else {
        a = 1+pick(cap);
        b = pick(3) ? 1+pick(cap) : a;
    }
    if (a+b >= n) {
        a = 1;
        b = 0;
    }
}

/**
 * 直接求解整条路径。超支时利用当前可行路径与新路径之间的
 * 收益费用割线重估预算影子价格，保留各斜率下出现的最好解。
 */
bool generate(const Plan& a, const Plan* b, Graph graph,
              bool diversify, bool costOnly, Plan& child) {
    if (graph == GRID) {
        prepareGrid(a,b,pick(5));
    } else if (graph == BAND) {
        int span = 1;
        if (pick(100) < 61)
            span = 2+pick(max(1,n/(12+pick(50))));
        int width = 4+pick(3);
        if (span > 1 && pick(100) < 42) width = 7+pick(2);
        if (n <= 40 && pick(2)) width = 7+pick(2);
        prepareBand(a,span,width);
    } else {
        int x,y;
        selectPackets(x,y);
        prepareIntervals(a,x,y);
    }

    double multiplier = pressure;
    if (a.cost > budget && !costOnly)
        multiplier = max(2.0,pressure*1.8);
    int left = 1, right = n;
    double tax = 0;

    if (diversify && !costOnly) {
        if (pick(2)) {
            int length = 1+pick(n-1);
            left = 1+pick(n-length);
            right = left+length;
        }
        tax = 7.0+uniform()*uniform()*57.0;
        multiplier *= 0.75+0.65*uniform();
        inheritanceTax(a,left,right,tax);
    }

    bool ok = solve(graph,multiplier,costOnly,child);
    if (tax) inheritanceTax(a,left,right,0);
    if (!ok) return false;
    remember(child);
    if (costOnly) return true;

    if (!diversify && a.cost <= budget) {
        if (child.cost > budget)
            pressure = min(1e6,pressure*1.12+0.035);
        else if (child.cost < 0.997*budget)
            pressure = max(1.0,pressure*0.96);
        else
            pressure = max(1.0,pressure*0.995);
    }
    if (child.cost <= budget || a.cost > budget || expired()) return true;

    Plan expensive = child;
    double low = multiplier;
    for (int attempt = 0; attempt < 2 && !expired(); ++attempt) {
        double improvement = expensive.gain-a.gain
                           - 0.002*scaleValue*(expensive.danger-a.danger);
        double secant = improvement*budget /
                        (scaleValue*max(1.0,double(expensive.cost-a.cost)));
        double slope = max(low*1.3,secant*1.012);
        slope = min(1e9,slope);
        Plan alternative;
        if (!solve(graph,slope,false,alternative)) break;
        remember(alternative);
        if (better(alternative,child)) child = alternative;
        if (alternative.cost <= budget) break;
        low = slope;
        expensive = alternative;
    }

    if (child.cost > budget && !expired()) {
        Plan cheap;
        if (solve(graph,1.0,true,cheap)) {
            remember(cheap);
            if (better(cheap,child)) child = cheap;
        }
    }
    return true;
}

long long visits;
bool stopExact;

/** 枚举小规模实例的所有合法拓扑前缀并利用费用下界剪枝。 */
void enumerate(Plan& s, int depth, unsigned used, i64 length,
               i64 paid, i64 remainingPrice, i64 fixedCost) {
    if (stopExact) return;
    if (!(++visits&4095) && expired()) {
        stopExact = true;
        return;
    }
    if (paid+length*remainingPrice+fixedCost > budget) return;
    if (depth == n) {
        evaluate(s);
        remember(s);
        return;
    }

    for (int x = 1; x <= n; ++x)
        if (!(used&(1u<<x)) && latest[x] < depth) return;

    for (int x = 1; x <= n; ++x) {
        if ((used&(1u<<x)) || earliest[x] > depth) continue;
        bool ready = true;
        for (int y : pred[x]) {
            if (!(used&(1u<<y))) {
                ready = false;
                break;
            }
        }
        if (!ready) continue;
        s.order[depth] = x;
        i64 own = i64(output[x])*outputPrice[x];
        enumerate(s,depth+1,used|(1u<<x),length+output[x],
                  paid+length*price[x]+own,
                  remainingPrice-price[x],fixedCost-own);
    }
}

/** 双向费用种子、机会价值束和不同费用权重共同建立初始路径库。 */
void initialize() {
    for (int k = 0; k < 6; ++k) {
        if (k && expired()) break;
        Plan s = construct(k&1,1,k/2,1.0);
        admit(s);
    }

    if (champion.cost > budget) {
        for (int k = 0; k < 4 && !expired(); ++k) {
            Plan s = construct(k&1,n > 300 ? 12 : 24,2,1.0+k);
            admit(s);
            if (champion.cost <= budget) break;
        }
    }

    for (int k = 0; k < 8 && !expired(); ++k) {
        static constexpr double factors[] = {0.16,0.48,0.95,1.65};
        int width = k < 2 ? 1 : (n > 350 ? 10 : n > 160 ? 18 : 32);
        Plan s = construct(k&1,width,3,factors[k/2]);
        admit(s);
    }

    if (champion.cost <= budget) {
        int count = 0;
        for (int i = 0; i < poolSize; ++i)
            if (pool[i].cost <= budget) pool[count++] = pool[i];
        poolSize = count;
        admit(champion);
        refreshProfit(quality+champion.gain);
    }
}

/** 优先选择保留不同有向连接的第二父路径。 */
const Plan& partner(const Plan& a) {
    int result = pick(poolSize);
    int best = distanceOf(a,pool[result]);
    for (int k = 0; k < 3; ++k) {
        int i = pick(poolSize);
        int d = distanceOf(a,pool[i]);
        if (d > best && (better(pool[i],pool[result]) || pick(2))) {
            result = i;
            best = d;
        }
    }
    return pool[result];
}

/**
 * 每代在不同的完整路径构造图之间传递解。
 * 交叉图保留两条父路径，滑动图重排片段，区间图协调远程连接。
 * 所有精英选择均使用真实得分，无温度与概率接受过程。
 */
void search() {
    bool feasible = champion.cost <= budget;
    int stagnant = 0;
    int restart = 0;

    while (!expired()) {
        ++generation;
        bool costOnly = champion.cost > budget;

        if (!(generation&31) && !costOnly) {
            double target = quality+champion.gain;
            if (abs(scaleValue-target) > max(1.0,scaleValue*0.004))
                refreshProfit(target);
        }

        Plan x = parent();
        if (!costOnly && x.cost > budget) x = champion;

        int choice = pick(100);
        bool fresh = choice < (costOnly ? 15 : 5);
        bool cross = !fresh && poolSize > 1 && choice < 36;
        bool diverse = !fresh && !cross && !costOnly &&
                       (choice < 62 || stagnant > 85);

        if (fresh) {
            bool beam = pick(5) == 0;
            int width = beam ? (n > 300 ? 5 : 12) : 1;
            int style = costOnly ? (beam ? 2 : pick(3)) : 3;
            double factor = pressure*(0.18+1.75*uniform());
            Plan seed = construct(pick(2),width,style,factor,
                                  pick(4) ? &x : nullptr);
            if (seed.cost != INF) {
                x = seed;
                remember(x);
            }
        }

        Plan best = x;
        int rounds = 4+pick(5);
        if (fresh || diverse) rounds += 2;
        bool changed = false;

        for (int r = 0; r < rounds && !expired(); ++r) {
            bool useCross = r == 0 && cross;
            bool useTax = r == 0 && diverse;
            bool minimize = champion.cost > budget ||
                            (x.cost > budget && r+2 >= rounds);
            const Plan* other = nullptr;
            Graph graph;

            if (useCross) {
                other = &partner(x);
                graph = GRID;
            } else {
                int q = pick(100);
                if (minimize) {
                    graph = q < 41 ? INTERVAL : q < 76 ? GRID : BAND;
                } else if (useTax) {
                    graph = q < 29 ? INTERVAL : q < 63 ? GRID : BAND;
                } else {
                    graph = q < 43 ? INTERVAL : q < 74 ? GRID : BAND;
                }
            }

            Plan child;
            if (!generate(x,other,graph,useTax,minimize,child)) continue;
            if (better(child,best)) best = child;

            if (useTax || useCross || better(child,x) ||
                (minimize && child.cost == x.cost)) {
                changed |= distanceOf(x,child) > 0;
                x = child;
            }
        }

        if (better(x,best)) best = x;
        admit(best);
        if (changed && x.cost <= budget) admit(x);

        if (!feasible && champion.cost <= budget) {
            feasible = true;
            poolSize = 0;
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

        // 停滞后保留少量精英，重新开放不同路径结构的竞争空间。
        if (stagnant > 165 && poolSize > 5) {
            sort(pool,pool+poolSize,[](const Plan& a,const Plan& b) {
                if ((a.cost <= budget) != (b.cost <= budget))
                    return a.cost <= budget;
                if (a.cost > budget && a.cost != b.cost)
                    return a.cost < b.cost;
                return a.merit > b.merit;
            });
            poolSize = 3+pick(3);
            admit(champion);
            stagnant = 0;
            ++restart;
            if (!expired() && !(restart&1)) {
                Plan seed = construct(pick(2),n > 300 ? 6 : 16,
                                      feasible ? 3 : 2,
                                      pressure*(0.3+1.2*uniform()));
                admit(seed);
            }
        }
    }
}

/** 从程序启动计时，完成构造搜索并输出唯一一行任务编号。 */
int run() {
    startup = Clock::now();
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    readInstance();
    prepare();

    if (n <= 10) {
        Plan seed = construct(false,1,0,1.0);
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

} // namespace routing

int main() {
    return routing::run();
}