#include <algorithm>
#include <array>
#include <bit>
#include <bitset>
#include <chrono>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <limits>
#include <numeric>
#include <utility>
#include <vector>

#ifndef SEARCH_MS
#define SEARCH_MS 4500
#endif

namespace mosaic {

using namespace std;
using i64 = long long;
using u64 = uint64_t;
using Clock = chrono::steady_clock;

constexpr int N = 505;
constexpr int BEAM = 24;
constexpr int POP = 12;
constexpr int NEIGH = 24;
constexpr int LOCAL = 6;
constexpr double NEG = -1e90;
constexpr i64 INF = numeric_limits<i64>::max();

Clock::time_point startup;
int n, initialLength;
i64 budget;
int output[N], price[N], outputPrice[N], earliest[N], latest[N];
double quality, synergy[N][N], risk[N][N], profit[N][N];
double scaleValue, unit, pressure = 1;
double density[N], mass[N], loss[2][N][N], totalLoss[2][N];
double potential[2][N];
int neighbor[2][N][NEIGH], neighborCount[2][N];
vector<int> pred[N], succ[N], topo;
vector<pair<int,int>> edges;
bitset<N> ancestors[N], descendants[N];

u64 randomState = 0xa0761d6478bd642fULL;
u64 fingerprint[N];

/** 生成独立的整数随机流。 */
inline uint32_t random32() {
    randomState ^= randomState << 7;
    randomState ^= randomState >> 9;
    randomState ^= randomState << 8;
    return uint32_t(randomState >> 16);
}

/** 均匀选择半开区间内的整数。 */
inline int pick(int count) {
    return int((u64(random32()) * unsigned(count)) >> 32);
}

/** 生成半开单位区间内的随机数。 */
inline double uniform() {
    return random32() * (1.0 / 4294967296.0);
}

/** 从读取输入之前开始计算搜索时间。 */
inline bool expired() {
    return chrono::duration_cast<chrono::milliseconds>(
        Clock::now()-startup).count() >= SEARCH_MS;
}

struct Reader {
    char buffer[65536];
    int at = 0, size = 0;

    /** 从标准输入缓冲区读取字符。 */
    inline int next() {
        if (at == size) {
            size = int(fread(buffer,1,sizeof(buffer),stdin));
            at = 0;
            if (!size) return -1;
        }
        return buffer[at++];
    }

    /** 解析非负整数。 */
    i64 integer() {
        int c = next();
        while (c >= 0 && c <= 32) c = next();
        i64 x = 0;
        while (c >= '0' && c <= '9') {
            x = 10*x+c-'0';
            c = next();
        }
        return x;
    }

    /** 解析至多三位小数的非负实数。 */
    double real() {
        int c = next();
        while (c >= 0 && c <= 32) c = next();
        int x = 0, d = 1;
        while (c >= '0' && c <= '9') {
            x = 10*x+c-'0';
            c = next();
        }
        if (c == '.') {
            c = next();
            while (c >= '0' && c <= '9') {
                x = 10*x+c-'0';
                d *= 10;
                c = next();
            }
        }
        return double(x)/d;
    }
} input;

struct Plan {
    array<int,N> v{}, pos{};
    i64 cost = INF;
    double gain = 0, danger = 0, score = NEG;
};

Plan champion, pool[POP];
int poolSize;
int generation, lastImprovement;
int support[N][N];

/** 精确累计费用、相邻收益和风险，再计算真实对数目标。 */
void evaluate(Plan& a) {
    i64 length = initialLength;
    a.cost = 0;
    a.gain = a.danger = 0;
    for (int i = 1; i <= n; ++i) {
        int x = a.v[i], y = a.v[i-1];
        a.pos[x] = i;
        a.cost += length*price[x]+i64(output[x])*outputPrice[x];
        length += output[x];
        a.gain += synergy[y][x];
        a.danger += risk[y][x];
    }
    a.score = log(max(1e-100,quality+a.gain))
            - double(a.cost)/budget-0.002*a.danger;
}

/** 按预算可行性、真实得分及超支费用依次比较。 */
inline bool better(const Plan& a, const Plan& b) {
    if (a.cost <= budget)
        return b.cost > budget || a.score > b.score+1e-13;
    return b.cost > budget &&
           (a.cost < b.cost ||
            (a.cost == b.cost && a.score > b.score+1e-13));
}

/** 保存独立于种群的全局最佳路径。 */
void remember(const Plan& a) {
    if (better(a,champion)) {
        champion = a;
        lastImprovement = generation;
    }
}

/** 统计两条路径不同的有向连接数。 */
int distanceOf(const Plan& a, const Plan& b) {
    int d = 0;
    for (int i = 2; i <= n; ++i)
        d += b.pos[a.v[i]] != b.pos[a.v[i-1]]+1;
    return d;
}

/** 增量维护精英库对每条有向连接的支持数。 */
void supportPlan(const Plan& a, int delta) {
    for (int i = 2; i <= n; ++i)
        support[a.v[i-1]][a.v[i]] += delta;
}

/** 相似路径直接竞争，为不同的连接结构保留席位。 */
void admit(const Plan& a) {
    if (a.cost == INF) return;
    remember(a);
    if (champion.cost <= budget && a.cost > budget) return;
    int nearest = -1, minimum = n+1, worst = -1;
    for (int i = 0; i < poolSize; ++i) {
        int d = distanceOf(a,pool[i]);
        if (d < minimum) {
            minimum = d;
            nearest = i;
        }
        if (worst < 0 || better(pool[worst],pool[i])) worst = i;
    }

    int index;
    if (nearest >= 0 && minimum <= max(2,n/18)) {
        if (!better(a,pool[nearest])) return;
        index = nearest;
    } else if (poolSize < POP) {
        index = poolSize++;
        pool[index] = a;
        supportPlan(a,1);
        return;
    } else {
        if (!better(a,pool[worst])) return;
        index = worst;
    }
    supportPlan(pool[index],-1);
    pool[index] = a;
    supportPlan(a,1);
}

/** 清理超支或陈旧的路径，并重新统计连接频率。 */
void compact(int keep) {
    for (int i = 0; i < poolSize; ++i) supportPlan(pool[i],-1);
    sort(pool,pool+poolSize,[](const Plan& a,const Plan& b) {
        if ((a.cost <= budget) != (b.cost <= budget))
            return a.cost <= budget;
        if (a.cost > budget && a.cost != b.cost) return a.cost < b.cost;
        return a.score > b.score;
    });
    poolSize = min(poolSize,keep);
    while (poolSize && champion.cost <= budget &&
           pool[poolSize-1].cost > budget) --poolSize;
    for (int i = 0; i < poolSize; ++i) supportPlan(pool[i],1);
    admit(champion);
}

/** 通过随机规模的锦标赛选取构造母本。 */
const Plan& parent() {
    if (!poolSize || pick(100) < 43) return champion;
    int k = pick(poolSize);
    for (int t = pick(5); t; --t) {
        int j = pick(poolSize);
        if (better(pool[j],pool[k])) k = j;
    }
    return pool[k];
}

/** 从质量较高且具有互补连接的路径中选取供体。 */
const Plan& partner(const Plan& a) {
    if (!poolSize) return champion;
    int k = pick(poolSize), d = distanceOf(a,pool[k]);
    for (int t = 0; t < 4; ++t) {
        int j = pick(poolSize), e = distanceOf(a,pool[j]);
        if (e > d && (pick(3) || better(pool[j],pool[k]))) {
            k = j;
            d = e;
        }
    }
    return pool[k];
}

/** 读取任务、两个有向矩阵、偏序和位置窗。 */
void readInstance() {
    n = int(input.integer());
    initialLength = int(input.integer());
    budget = input.integer();
    for (int i = 1; i <= n; ++i) {
        quality += input.real();
        output[i] = int(input.integer());
        price[i] = int(input.integer());
        outputPrice[i] = int(input.integer());
        fingerprint[i] = (u64(random32())<<32)|random32();
    }
    for (int i = 1; i <= n; ++i)
        for (int j = 1; j <= n; ++j)
            synergy[i][j] = input.real();
    for (int i = 1; i <= n; ++i)
        for (int j = 1; j <= n; ++j)
            risk[i][j] = input.real();
    int m = int(input.integer());
    edges.reserve(m);
    while (m--) {
        int u = int(input.integer()), v = int(input.integer());
        pred[v].push_back(u);
        succ[u].push_back(v);
        edges.emplace_back(u,v);
    }
    for (int i = 1; i <= n; ++i) {
        earliest[i] = int(input.integer());
        latest[i] = int(input.integer());
    }
}

/** 利用祖先和后代集合的容量界收紧所有位置窗。 */
void tightenWindows() {
    int degree[N]{}, times[N];
    for (int i = 1; i <= n; ++i) {
        degree[i] = int(pred[i].size());
        if (!degree[i]) topo.push_back(i);
    }
    for (int k = 0; k < int(topo.size()); ++k) {
        int x = topo[k];
        for (int y : succ[x]) {
            ancestors[y] |= ancestors[x];
            ancestors[y].set(x);
            if (!--degree[y]) topo.push_back(y);
        }
    }
    for (int k = n-1; k >= 0; --k) {
        int x = topo[k];
        for (int y : succ[x]) {
            descendants[x] |= descendants[y];
            descendants[x].set(y);
        }
    }
    for (int x : topo) {
        int cnt = 0;
        for (int y = 1; y <= n; ++y)
            if (ancestors[x][y]) times[cnt++] = earliest[y];
        sort(times,times+cnt);
        int t = 1;
        for (int j = 0; j < cnt; ++j) t = max(t,times[j])+1;
        earliest[x] = max(earliest[x],t);
    }
    for (int k = n-1; k >= 0; --k) {
        int x = topo[k], cnt = 0;
        for (int y = 1; y <= n; ++y)
            if (descendants[x][y]) times[cnt++] = latest[y];
        sort(times,times+cnt);
        int t = n;
        for (int j = cnt-1; j >= 0; --j) t = min(t,times[j])-1;
        latest[x] = min(latest[x],t);
    }
}

bool possible[N][N];

/** 更新风险切线、行列机会价值及双向候选连接表。 */
void refresh(double target, bool rebuild) {
    scaleValue = max(1.0,target);
    double spread = 0;
    for (int i = 1; i <= n; ++i) {
        double best = NEG, sum = 0;
        int count = 0;
        for (int j = 1; j <= n; ++j) {
            double w = synergy[i][j]-0.002*scaleValue*risk[i][j];
            profit[i][j] = w;
            if (possible[i][j]) {
                best = max(best,w);
                sum += w;
                ++count;
            }
        }
        if (count) spread += best-sum/count;
    }
    unit = clamp(spread/max(1,n),4.0,125.0);
    if (!rebuild) return;

    for (int d = 0; d < 2; ++d)
        fill(potential[d],potential[d]+n+1,0.0);
    for (int pass = 0; pass < 6; ++pass) {
        for (int d = 0; d < 2; ++d) {
            for (int i = 1; i <= n; ++i) {
                double best = NEG;
                for (int j = 1; j <= n; ++j) {
                    int x = d ? j : i, y = d ? i : j;
                    if (possible[x][y])
                        best = max(best,profit[x][y]-potential[d][j]);
                }
                if (best > NEG/2)
                    potential[d^1][i] =
                        0.5*(potential[d^1][i]+best);
            }
        }
    }

    pair<double,int> rank[N];
    for (int d = 0; d < 2; ++d) {
        for (int i = 1; i <= n; ++i) {
            int count = 0;
            for (int j = 1; j <= n; ++j) {
                int x = d ? j : i, y = d ? i : j;
                if (!possible[x][y]) continue;
                double gap = abs(density[x]-density[y]);
                double w = profit[x][y]-0.68*potential[d][j]
                         - unit*0.30*gap;
                rank[count++] = {-w,j};
            }
            int amount = min(count,NEIGH);
            partial_sort(rank,rank+amount,rank+count);
            neighborCount[d][i] = amount;
            for (int k = 0; k < amount; ++k)
                neighbor[d][i][k] = rank[k].second;
        }
    }
}

/** 对费用密度做带权保序投影，计算选择每项造成的逆序损失。 */
void prepare() {
    tightenWindows();
    double sumO = 0, sumP = 0;
    for (int i = 1; i <= n; ++i) {
        sumO += output[i];
        sumP += price[i];
    }
    double ratio = sumP/max(1.0,sumO);
    for (int i = 1; i <= n; ++i) {
        mass[i] = price[i]+ratio*output[i];
        density[i] = price[i]/mass[i];
    }

    vector<double> dual(edges.size());
    for (int pass = 0; pass < 64; ++pass) {
        double change = 0;
        for (int t = 0; t < int(edges.size()); ++t) {
            int k = pass&1 ? int(edges.size())-1-t : t;
            auto [u,v] = edges[k];
            double d = (density[v]-density[u])/
                       (1.0/mass[u]+1.0/mass[v]);
            d = max(-dual[k],d);
            dual[k] += d;
            density[u] += d/mass[u];
            density[v] -= d/mass[v];
            change = max(change,abs(d)/min(mass[u],mass[v]));
        }
        if (change < 1e-8) break;
    }

    for (int i = 1; i <= n; ++i) {
        for (int j = 1; j <= n; ++j) {
            if (i == j) continue;
            possible[i][j] = !ancestors[i][j] &&
                earliest[i]+1 <= latest[j] &&
                latest[i]+1 >= earliest[j] &&
                (!ancestors[j][i] ||
                 (descendants[i]&ancestors[j]).none());
            if (ancestors[i][j] || ancestors[j][i] ||
                latest[i] <= earliest[j] || latest[j] <= earliest[i])
                continue;
            double projected = max(0.0,density[j]-density[i])
                             * mass[i]*mass[j]/ratio;
            double raw = max(0.0,double(output[i])*price[j]
                                -double(output[j])*price[i]);
            double v = 0.86*projected+0.14*raw;
            loss[0][j][i] = loss[1][i][j] = v;
            totalLoss[0][i] += v;
            totalLoss[1][j] += v;
        }
    }
    refresh(quality+80.0*(n-1),true);
}

struct Prefix {
    int16_t v[N], degree[N], count[N];
    double regret[N], value;
    u64 signature;
};

struct Choice {
    double rank, value;
    u64 signature;
    int source, task;
};

Prefix beams[2][BEAM];
Choice buckets[BEAM*8], choices[BEAM*8];

/**
 * 双向束构造保留不同的前缀集合与末项。
 * 最早饱和截止期限制下一项，保证剩余位置窗仍存在匹配。
 */
Plan construct(bool rev, int width, int mode, double multiplier,
               const Plan* guide = nullptr) {
    int lo[N], hi[N];
    Prefix& root = beams[0][0];
    root.signature = 0;
    root.value = 0;
    fill(root.count,root.count+n+1,0);
    for (int x = 1; x <= n; ++x) {
        lo[x] = rev ? n+1-latest[x] : earliest[x];
        hi[x] = rev ? n+1-earliest[x] : latest[x];
        root.degree[x] = int16_t(rev ? succ[x].size() : pred[x].size());
        ++root.count[hi[x]];
        root.regret[x] = totalLoss[rev][x];
    }
    double noise = mode == 0 ? 0 :
                   mode < 3 ? 2.5*uniform() : unit*0.14*uniform();
    double urgent = mode < 3 ? 0.8 : unit*(0.08+0.33*uniform());
    double inherit = guide ? unit*(0.15+0.55*uniform()) : 0;
    double correction = 0.35+0.60*uniform();
    double rate = multiplier*scaleValue/budget;
    int size = 1, slots = width == 1 ? 1 : width*8;

    for (int t = 1; t <= n; ++t) {
        if (width > 1 && !(t&15) && expired()) return Plan{};
        Prefix* from = beams[(t-1)&1];
        Prefix* to = beams[t&1];
        for (int i = 0; i < slots; ++i) buckets[i].rank = NEG;
        for (int k = 0; k < size; ++k) {
            const Prefix& s = from[k];
            int limit = t, count = 0;
            for (; limit <= n; ++limit) {
                count += s.count[limit];
                if (count >= limit-t+1) break;
            }
            int previous = t > 1 ? s.v[t-1] : 0;
            for (int x = 1; x <= n; ++x) {
                if (s.degree[x] || lo[x] > t || hi[x] > limit) continue;
                double priority = rev ? 1-density[x] : density[x];
                double value;
                if (mode < 2) {
                    double raw = price[x]/mass[x];
                    if (rev) raw = 1-raw;
                    if (mode) priority = .55*priority+.45*raw;
                    value = 100*priority;
                } else {
                    value = s.value-rate*max(0.0,s.regret[x]);
                    if (mode == 2) {
                        value += .02*priority;
                    } else {
                        value += rev ? profit[x][previous]
                                     : profit[previous][x];
                        value -= correction*potential[rev][x];
                        if (guide && previous &&
                            guide->pos[x] == guide->pos[previous]+(rev?-1:1))
                            value += inherit;
                    }
                }
                double rank = value+urgent/sqrt(double(hi[x]-t+1))
                            + noise*uniform();
                u64 signature = s.signature^fingerprint[x];
                int h = 0;
                if (slots > 1) {
                    u64 z = signature+fingerprint[x]*0x9e3779b97f4a7c15ULL;
                    h = int((z^(z>>32))%unsigned(slots));
                }
                if (rank > buckets[h].rank)
                    buckets[h] = {rank,value,signature,k,x};
            }
        }
        int cnt = 0;
        for (int i = 0; i < slots; ++i)
            if (buckets[i].rank > NEG/2) choices[cnt++] = buckets[i];
        if (!cnt) return Plan{};
        size = min(cnt,width);
        if (cnt > size)
            nth_element(choices,choices+size,choices+cnt,
                [](const Choice& a,const Choice& b) {
                    return a.rank > b.rank;
                });

        for (int k = 0; k < size; ++k) {
            const Choice& c = choices[k];
            Prefix& s = to[k];
            s = from[c.source];
            int x = c.task;
            s.v[t] = int16_t(x);
            s.degree[x] = -1;
            --s.count[hi[x]];
            s.signature = c.signature;
            s.value = c.value;
            for (int y : (rev ? pred[x] : succ[x])) --s.degree[y];
            if (mode >= 2)
                for (int y = 1; y <= n; ++y)
                    s.regret[y] -= loss[rev][x][y];
        }
    }
    Plan result;
    for (int k = 0; k < size; ++k) {
        Plan a;
        for (int t = 1; t <= n; ++t)
            a.v[rev ? n+1-t : t] = beams[n&1][k].v[t];
        evaluate(a);
        remember(a);
        if (better(a,result)) result = a;
    }
    return result;
}

// 构造图以已覆盖的原序前缀和实际暴露的尾端为状态。
// 每张图同时选择切分、片段次序和跨区间连接。
// 保留暴露尾端使相邻重组可以直接协作，无需固定隔离任务。

struct Bounds {
    int16_t left, right, slackL, slackR;
};

struct Trace {
    int16_t begin, previous, split;
    unsigned code;
};

Bounds bounds[N][N];
Trace trace[N][N];
double record[N][N], linkValue[N][N];
double toll[N][N];
int tollCount[N][N];
vector<pair<int,int>> taxed;

int cut[N], owner[N], head[N], tail[N], m;
int slackL[N], slackR[N], dependency[N];
i64 prefixO[N], prefixP[N], coordO[N], coordP[N];
int anchor, blockLimit, localWidth;
double weakness[N], incoming[N];
int previousTail[N];
bool selected[N];
const Plan* source;

struct Memory {
    int item[6]{}, size = 0, cursor = 0;

    /** 保存最近产生的非重复连接。 */
    void insert(int x) {
        for (int i = 0; i < size; ++i)
            if (item[i] == x) return;
        item[cursor] = x;
        cursor = (cursor+1)%6;
        size = min(6,size+1);
    }
};

Memory learned[2][N];
int joint[N][4], jointCursor[N];

/**
 * 记录两个父本均未包含的新连接，以及同时断开的旧连接。
 * 后续切分可直接释放曾经需要协同移动的任务。
 */
int learn(const Plan& a, const Plan& b, const Plan& child) {
    int novel = 0;
    for (int i = 2; i <= n; ++i) {
        int x = child.v[i-1], y = child.v[i];
        if (a.pos[x]+1 == a.pos[y]) continue;
        int other = a.v[a.pos[y]-1];
        if (other) {
            joint[x][jointCursor[x]++&3] = other;
            joint[other][jointCursor[other]++&3] = x;
        }
        if (b.pos[x]+1 == b.pos[y]) continue;
        ++novel;
        learned[0][x].insert(y);
        learned[1][y].insert(x);
    }
    return novel;
}

/** 从弱连接、共同继承和临时价格估计释放边界的价值。 */
void prepareWeakness(const Plan& a, const Plan& b) {
    weakness[0] = weakness[n] = 0;
    double consensus = unit*(0.03+0.13*uniform())/max(1,poolSize);
    double disagreement = unit*0.15*uniform();
    for (int i = 1; i < n; ++i) {
        int x = a.v[i], y = a.v[i+1];
        weakness[i] = potential[1][x]+potential[0][y]-profit[x][y]
                    + toll[x][y]-consensus*support[x][y]
                    + (b.pos[x]+1 != b.pos[y] ? disagreement : 0);
    }
}

/** 在指定区间内用小型锦标赛选择释放边界。 */
inline int weakCut(int l, int r, int draws) {
    int best = l+pick(r-l+1);
    while (--draws > 0) {
        int i = l+pick(r-l+1);
        if (weakness[i] > weakness[best]) best = i;
    }
    return best;
}

/** 根据供体、历史协作或行列候选表选择配对切口。 */
int companion(const Plan& a, const Plan& b, int p) {
    int d = pick(2);
    if (p == 0) d = 1;
    if (p == n) d = 0;
    int x = a.v[p+d];
    int kind = pick(100);
    if (kind < 17) {
        int y = b.v[b.pos[x]+(d?-1:1)];
        if (y) return a.pos[y]-(d?0:1);
    }
    if (kind < 33 && !d) {
        int y = joint[x][pick(4)];
        if (y) return a.pos[y];
    }
    const Memory& mem = learned[d][x];
    if (kind < 51 && mem.size) {
        int y = mem.item[pick(mem.size)];
        return a.pos[y]-(d?0:1);
    }

    int count = neighborCount[d][x];
    if (!count) return pick(n+1);
    int result = p;
    double best = NEG;
    int draws = 2+pick(5);
    for (int k = 0; k < draws; ++k) {
        int idx = pick(count);
        if (pick(2)) idx = min(idx,pick(count));
        int y = neighbor[d][x][idx];
        int q = a.pos[y]-(d?0:1);
        if (p == q) continue;
        int u = d ? y : x, v = d ? x : y;
        double distance = double(abs(p-q))/max(1,n);
        double value = profit[u][v]-toll[u][v]
                     - 0.60*potential[d][y]
                     + 0.28*weakness[q]
                     - unit*distance*(0.11+0.8*abs(density[u]-density[v]))
                     + unit*0.22*uniform();
        if (value > best) {
            best = value;
            result = q;
        }
    }
    return result == p ? pick(n+1) : result;
}

/**
 * 混合连续区域、远距离协作切口和多尺度随机片段。
 * 每次构造保留整条路径，切口间强连接作为不可分片段继承。
 */
void chooseCuts(const Plan& a, const Plan& b, int style, int focus) {
    prepareWeakness(a,b);
    fill(selected,selected+n+1,false);
    int count = 0;
    auto add = [&](int p) {
        if (p >= 0 && p <= n && !selected[p]) {
            selected[p] = true;
            ++count;
        }
    };
    add(0);
    add(n);
    if (focus < 0 || focus > n) focus = weakCut(1,n-1,4);
    add(focus);
    int target;
    if (style == 0) target = 20+pick(18);
    else if (style == 1) target = 38+pick(38);
    else if (style == 2) target = 22+pick(32);
    else if (style == 3) target = 32+pick(35);
    else if (style == 4) target = 80+pick(91);
    else target = n+1;
    target = min(n+1,target);

    if (target == n+1) {
        fill(selected,selected+n+1,true);
        count = n+1;
    } else if (style == 2 || style == 3) {
        int areas = style == 2 ? 1 : 2+pick(3);
        int length = max(3,(target-3)/areas);
        int center = focus;
        for (int k = 0; k < areas; ++k) {
            if (k) center = pick(2) ? companion(a,b,focus)
                                     : weakCut(1,n-1,3);
            int l = clamp(center-pick(length),0,n-length+1);
            for (int i = 0; i < length; ++i) add(l+i);
        }
    }

    int trials = 0;
    while (count < target && trials++ < target*5) {
        int p = trials == 1 ? focus :
                weakCut(0,n,1+pick(5));
        int q = pick(5) ? companion(a,b,p) : pick(n+1);
        add(p);
        add(q);
        if (pick(100) < 48) {
            int direction = pick(2) ? 1 : -1;
            add(p+direction);
            add(q+(pick(2)?direction:-direction));
            if (!pick(4)) {
                add(p-direction);
                add(q-direction);
            }
        }
    }
    if (count < target) {
        int first = pick(n+1);
        for (int k = 0; k <= n && count < target; ++k)
            add((first+k)%(n+1));
    }
    m = -1;
    for (int i = 0; i <= n; ++i)
        if (selected[i]) cut[++m] = i;

    blockLimit = m <= 36 ? m : m <= 55 ? 3+pick(9) :
                 m <= 90 ? 2+pick(4) : 1+pick(2);
    localWidth = 0;
    if (m <= 85 && pick(100) < 38) localWidth = 4+pick(3);
    if (m <= 14) localWidth = LOCAL;
}

/**
 * 两次扫描计算任意连续片段的平移界。
 * 右移界取最早外部后继，左移界取最晚外部前驱。
 */
void prepareBounds(const Plan& a) {
    prefixO[0] = prefixP[0] = 0;
    for (int t = 1; t <= n; ++t) {
        int x = a.v[t];
        prefixO[t] = prefixO[t-1]+output[x];
        prefixP[t] = prefixP[t-1]+price[x];
    }
    for (int i = 0; i <= m; ++i) {
        tail[i] = a.v[cut[i]];
        head[i] = a.v[cut[i]+1];
        coordO[i] = prefixO[cut[i]];
        coordP[i] = prefixP[cut[i]];
        if (i == m) continue;
        slackL[i] = slackR[i] = n;
        dependency[i] = 0;
        for (int t = cut[i]+1; t <= cut[i+1]; ++t) {
            int x = a.v[t];
            owner[x] = i;
            slackL[i] = min(slackL[i],t-earliest[x]);
            slackR[i] = min(slackR[i],latest[x]-t);
        }
    }

    int nearest[N];
    fill(nearest,nearest+m,n);
    for (int j = m; j >= 1; --j) {
        if (j < m) {
            for (int t = cut[j]+1; t <= cut[j+1]; ++t) {
                for (int x : pred[a.v[t]]) {
                    int i = owner[x];
                    if (i == j) continue;
                    nearest[i] = cut[j];
                    if (j-i <= LOCAL)
                        dependency[j] |= 1<<(j-i-1);
                }
            }
        }
        int bound = n, slack = n;
        for (int i = j-1; i >= 0; --i) {
            bound = min(bound,nearest[i]);
            slack = min(slack,slackR[i]);
            bounds[i][j].right = int16_t(min(bound,cut[j]+slack));
            bounds[i][j].slackR = int16_t(slack);
        }
    }

    fill(nearest,nearest+m,0);
    for (int i = 0; i < m; ++i) {
        if (i) {
            for (int t = cut[i-1]+1; t <= cut[i]; ++t)
                for (int y : succ[a.v[t]])
                    if (owner[y] >= i) nearest[owner[y]] = cut[i];
        }
        int bound = 0, slack = n;
        for (int j = i+1; j <= m; ++j) {
            bound = max(bound,nearest[j-1]);
            slack = min(slack,slackL[j-1]);
            bounds[i][j].left = int16_t(max(bound,cut[i]-slack));
            bounds[i][j].slackL = int16_t(slack);
        }
    }
}

/** 按新连接的头端扣除原连接，保证跨片段收益只计算一次。 */
void prepareLinks(bool costOnly) {
    for (int i = 0; i <= m; ++i) {
        int x = tail[i];
        for (int j = 0; j <= m; ++j) {
            int y = head[j], z = tail[j];
            linkValue[i][j] = costOnly ? 0 :
                profit[x][y]-profit[z][y]+toll[z][y]-toll[x][y];
        }
    }
}

/** 用两个前缀向量的叉积计算完整的成对费用变化。 */
inline i64 cross(int a, int b, int c, int d) {
    return (coordO[b]-coordO[a])*(coordP[d]-coordP[c])
         - (coordP[b]-coordP[a])*(coordO[d]-coordO[c]);
}

/** 更新覆盖相同前缀且暴露相同尾端的最优标签。 */
inline void relax(int end, int last, double value, int begin,
                  int previous, int split, unsigned code = 0) {
    if (value > record[end][last]+1e-11) {
        record[end][last] = value;
        trace[end][last] = {int16_t(begin),int16_t(previous),
                            int16_t(split),code};
    }
}

/**
 * 在同一覆盖边界合并不同暴露尾端。
 * 大图保留最有前景的尾端及原始尾端，限制传播开销。
 */
void connect(int i, bool costOnly) {
    for (int j = i; j <= m; ++j) {
        incoming[j] = NEG;
        previousTail[j] = i;
    }
    double best = NEG;
    int bestTail = i;
    for (int u = 0; u <= i; ++u) {
        double v = record[i][u]+(costOnly ? 0 : potential[1][tail[u]]);
        if (v > best) {
            best = v;
            bestTail = u;
        }
    }

    for (int u = 0; u <= i; ++u) {
        double value = record[i][u];
        if (value < NEG/2) continue;
        if (u != i && u != bestTail) {
            if (costOnly || m > 120) continue;
            if (m > 45 && value+potential[1][tail[u]] < best-unit*.72)
                continue;
        }
        const double* row = linkValue[u];
        for (int j = i; j <= m; ++j) {
            double v = value+row[j];
            if (v > incoming[j]) {
                incoming[j] = v;
                previousTail[j] = u;
            }
        }
    }
}

/**
 * 额外的子集构造允许小范围内任意合法片段排列。
 * 已取集合唯一确定位置和累计输出，可精确比较各条入边。
 */
void subsetTiles(int i, double rate) {
    int amount = min(localWidth,m-i);
    if (amount < 3) return;
    constexpr int SIZE = 1<<LOCAL;
    double dp[SIZE][LOCAL];
    unsigned code[SIZE][LOCAL];
    int startTail[SIZE][LOCAL];
    int length[SIZE], need[LOCAL]{};
    i64 out[SIZE];
    int full = (1<<amount)-1;
    length[0] = 0;
    out[0] = 0;
    for (int q = 0; q < amount; ++q)
        for (int b = 0; b < q; ++b)
            if (dependency[i+q]&(1<<(q-b-1)))
                need[q] |= 1<<b;

    for (int mask = 1; mask <= full; ++mask) {
        int bit = countr_zero(unsigned(mask));
        int old = mask&(mask-1);
        length[mask] = length[old]+cut[i+bit+1]-cut[i+bit];
        out[mask] = out[old]+coordO[i+bit+1]-coordO[i+bit];
        unsigned bits = unsigned(mask);
        while (bits) {
            int q = countr_zero(bits);
            bits &= bits-1;
            int prev = mask^(1<<q);
            int x = i+q;
            int shift = cut[i]+length[prev]-cut[x];
            dp[mask][q] = NEG;
            if ((need[q]&~prev) ||
                shift < -slackL[x] || shift > slackR[x]) continue;

            double value = NEG;
            unsigned word = 0;
            int original = i;
            if (!prev) {
                value = incoming[x];
                original = previousTail[x];
            } else {
                unsigned options = unsigned(prev);
                while (options) {
                    int p = countr_zero(options);
                    options &= options-1;
                    double z = dp[prev][p]+linkValue[i+p+1][x];
                    if (z > value) {
                        value = z;
                        word = code[prev][p];
                        original = startTail[prev][p];
                    }
                }
            }
            if (value < NEG/2) continue;
            value -= rate*double(coordP[x+1]-coordP[x])
                         *double(out[prev]+coordO[i]-coordO[x]);
            dp[mask][q] = value;
            code[mask][q] = (word<<3)|unsigned(q+1);
            startTail[mask][q] = original;
            if (mask >= 7 && !(mask&(mask+1))) {
                int end = i+popcount(unsigned(mask));
                relax(end,x+1,value,i,original,0,code[mask][q]);
            }
        }
    }
}

/**
 * 对切口 i,j,k,l 直接构造 C B A 三段及其退化的两段形式。
 * 费用差等于两个交错切口向量的叉积，包含全部跨段任务对。
 */
void intervalTiles(int i, double rate) {
    int maxJ = min(m-1,i+blockLimit);
    for (int j = i+1; j < m; ++j) {
        int upper = bounds[i][j].right;
        if (upper <= cut[j]) continue;
        int start = j+1;
        int end = m;
        if (j > maxJ) end = min(m,j+blockLimit);
        double base = incoming[j];
        for (int k = start; k <= end && cut[k] <= upper; ++k) {
            if (bounds[j][k].left <= cut[i]) {
                double value = base+linkValue[k][i]
                             - rate*double(cross(j,k,i,j));
                relax(k,j,value,i,previousTail[j],j);
            }
            if (j > maxJ || k == m || cut[k+1] > upper ||
                bounds[k][k+1].left > cut[i]) continue;
            double first = incoming[k]+linkValue[k][i];
            int a = cut[j]-cut[i];
            int minLength = a-bounds[j][k].slackL;
            int maxLength = a+bounds[j][k].slackR;
            int last = min(m,k+blockLimit);
            for (int l = k+1; l <= last && cut[l] <= upper; ++l) {
                int b = cut[l]-cut[k];
                if (b > maxLength || bounds[k][l].left > cut[i]) break;
                if (b < minLength) continue;
                double value = first+linkValue[l][j]
                             - rate*double(cross(j,l,i,k));
                relax(l,j,value,i,previousTail[k],k);
            }
        }
    }
}

/** 沿覆盖前缀及暴露尾端反向恢复所有已选择的组装片段。 */
bool recover(Plan& result) {
    int end = m, last = previousTail[m];
    while (end) {
        Trace z = trace[end][last];
        int i = z.begin;
        if (i < 0 || i >= end) return false;
        int write = cut[i]+1;
        auto append = [&](int l,int r) {
            for (int p = cut[l]+1; p <= cut[r]; ++p)
                result.v[write++] = source->v[p];
        };
        if (z.code) {
            int order[LOCAL], count = 0;
            unsigned word = z.code;
            while (word) {
                if (count == LOCAL) return false;
                order[count++] = i+int(word&7)-1;
                word >>= 3;
            }
            while (count) {
                int p = order[--count];
                append(p,p+1);
            }
        } else if (last == end) {
            append(i,end);
        } else if (z.split == last) {
            append(last,end);
            append(i,last);
        } else {
            append(z.split,end);
            append(last,z.split);
            append(i,last);
        }
        if (write != cut[end]+1) return false;
        end = i;
        last = z.previous;
    }
    evaluate(result);
    return true;
}

/** 在整张组装图上求最长路径，统一处理费用目标和收益目标。 */
bool decode(double multiplier, bool costOnly, Plan& result) {
    double rate = costOnly ? 1.0 : multiplier*scaleValue/budget;
    prepareLinks(costOnly);
    for (int i = 0; i <= m; ++i)
        fill(record[i],record[i]+i+1,NEG);
    record[0][0] = 0;
    for (int i = 0; i < m; ++i) {
        if (!(i&15) && expired()) return false;
        connect(i,costOnly);
        relax(i+1,i+1,incoming[i],i,previousTail[i],i);
        intervalTiles(i,rate);
        if (localWidth) subsetTiles(i,rate);
    }
    connect(m,costOnly);
    return incoming[m] > NEG/2 && recover(result);
}

/** 计算包含当前连接价格的完整线性收益。 */
double linearGain(const Plan& a) {
    double value = 0;
    for (int i = 2; i <= n; ++i) {
        int x = a.v[i-1], y = a.v[i];
        value += profit[x][y]-toll[x][y];
    }
    return value;
}

/**
 * 在同一构造图中根据两条完整路径的割线调整预算影子价格。
 * 超支且割线未找到可行结果时，直接求图内最小费用路径。
 */
bool assemble(const Plan& a, const Plan& b, int style, int focus,
              bool costOnly, Plan& child) {
    source = &a;
    chooseCuts(a,b,style,focus);
    prepareBounds(a);
    double multiplier = pressure;
    if (!costOnly && a.cost > budget) multiplier = max(2.0,pressure*2);
    if (!decode(multiplier,costOnly,child)) return false;
    remember(child);
    if (costOnly) return true;

    if (a.cost <= budget) {
        if (child.cost > budget)
            pressure = min(1e7,pressure*1.09+.025);
        else if (child.cost < .996*budget)
            pressure = max(1.0,pressure*.97);
        else
            pressure = max(1.0,pressure*.997);
    }
    if (child.cost <= budget || a.cost > budget) return true;

    double original = linearGain(a);
    Plan expensive = child;
    for (int pass = 0; pass < 2 && !expired(); ++pass) {
        double secant = (linearGain(expensive)-original)*budget/
                        (scaleValue*max(1.0,double(expensive.cost-a.cost)));
        multiplier = min(1e10,max(multiplier*1.28,secant*1.008));
        Plan other;
        if (!decode(multiplier,false,other)) break;
        remember(other);
        if (better(other,child)) child = other;
        if (other.cost <= budget) break;
        expensive = other;
    }
    if (child.cost > budget && !expired()) {
        Plan cheap;
        if (decode(1,true,cheap)) {
            remember(cheap);
            if (better(cheap,child)) child = cheap;
        }
    }
    return true;
}

// 两个父路径的前缀并集构成另一类完整路径构造图。
// 同一集合的长度和输出量固定，只需区分下一项。

struct CrossCell {
    unsigned stamp;
    int next[2];
    double value[2];
};

CrossCell grid[N*N];
unsigned version;
const Plan *leftParent, *rightParent;
bool reverseCross, interrupted, crossCost;
double crossRate;
int visits;

/** 按构造方向取得父路径中第 i 个任务。 */
inline int taskAt(const Plan& a, int i) {
    return a.v[reverseCross ? n+1-i : i];
}

/** 按构造方向取得指定任务在父路径中的排名。 */
inline int rankOf(const Plan& a, int x) {
    return reverseCross ? n+1-a.pos[x] : a.pos[x];
}

/** 计算统一方向下的连接价值。 */
inline double crossReward(int x, int y) {
    if (crossCost) return 0;
    return reverseCross ? profit[y][x] : profit[x][y];
}

/** 递归求解两个排名的未取后缀交集，提前淘汰越窗状态。 */
void solveCross(int id, int t, int out) {
    CrossCell& cell = grid[id];
    if (cell.stamp == version || interrupted) return;
    cell.stamp = version;
    cell.value[0] = cell.value[1] = NEG;
    if (!(++visits&4095) && expired()) {
        interrupted = true;
        return;
    }
    int i = id/N, j = id%N;
    int x = taskAt(*leftParent,i), y = taskAt(*rightParent,j);
    int pos = reverseCross ? n+1-t : t;
    if (reverseCross ? min(pos-earliest[x],pos-earliest[y]) < 0
                     : max(pos-latest[x],pos-latest[y]) > 0) return;

    for (int d = 0; d < 2; ++d) {
        if (d && x == y) break;
        int z = d ? y : x;
        if (pos < earliest[z] || pos > latest[z]) continue;
        int next = -1;
        double best = 0;
        if (t < n) {
            int a = i+(x == z), b = j+(y == z);
            while (a <= n &&
                   rankOf(*rightParent,taskAt(*leftParent,a)) < b) ++a;
            while (b <= n &&
                   rankOf(*leftParent,taskAt(*rightParent,b)) < a) ++b;
            if (a > n || b > n) continue;
            next = a*N+b;
            solveCross(next,t+1,out+(reverseCross?price[z]:output[z]));
            if (interrupted) return;
            const CrossCell& child = grid[next];
            int u = taskAt(*leftParent,a), v = taskAt(*rightParent,b);
            best = max(child.value[0]+crossReward(z,u),
                       child.value[1]+crossReward(z,v));
            if (best < NEG/2) continue;
        }
        cell.value[d] = best-crossRate*double(out)*
                            (reverseCross?output[z]:price[z]);
        cell.next[d] = next;
    }
}

/** 从双排名最优后缀重建路径并检查真实费用。 */
bool combine(const Plan& a, const Plan& b, bool costOnly, Plan& result) {
    leftParent = &a;
    rightParent = &b;
    reverseCross = pick(2);
    crossCost = costOnly;
    crossRate = costOnly ? 1.0 : pressure*scaleValue/budget;
    ++version;
    interrupted = false;
    visits = 0;
    solveCross(N+1,1,0);
    if (interrupted) return false;
    int id = N+1, previous = 0;
    for (int t = 1; t <= n; ++t) {
        if (id < 0) return false;
        const CrossCell& c = grid[id];
        int x = taskAt(a,id/N), y = taskAt(b,id%N);
        double v0 = c.value[0]+crossReward(previous,x);
        double v1 = c.value[1]+crossReward(previous,y);
        if (max(v0,v1) < NEG/2) return false;
        int d = v1 > v0;
        previous = d ? y : x;
        result.v[reverseCross?n+1-t:t] = previous;
        id = c.next[d];
    }
    evaluate(result);
    remember(result);
    return true;
}

/**
 * 根据机会损失和继承频率给反复出现的连接分配临时价格。
 * 此价格仅用于生成新的整条路径，精英竞争始终使用真实得分。
 */
int charge(const Plan& a, double strength, int area) {
    int l = 1, r = n-1;
    if (area > 0 && area < n && pick(2)) {
        int radius = 3+pick(max(2,n/7));
        l = max(1,area-radius);
        r = min(n-1,area+radius);
    }
    double best = NEG;
    int chosen = l;
    int draws = 3+pick(8);
    for (int k = 0; k < draws; ++k) {
        int i = l+pick(r-l+1);
        int x = a.v[i], y = a.v[i+1];
        double gap = potential[1][x]+potential[0][y]-profit[x][y];
        double score = (gap+unit*(0.16+0.36*uniform()
                       +0.16*support[x][y]/max(1,poolSize)))
                       /(1+0.95*tollCount[x][y]);
        if (earliest[x] == latest[x] && earliest[y] == latest[y])
            score -= unit;
        if (score > best) {
            best = score;
            chosen = i;
        }
    }
    int x = a.v[chosen], y = a.v[chosen+1];
    if (!tollCount[x][y]) taxed.emplace_back(x,y);
    ++tollCount[x][y];
    toll[x][y] += unit*strength*(.70+.60*uniform());
    return chosen;
}

/** 撤销本轮价格，保留跨轮学习到的协作关系。 */
void clearCharges() {
    for (auto [x,y] : taxed) {
        toll[x][y] = 0;
        tollCount[x][y] = 0;
    }
    taxed.clear();
}

/** 根据生成的新连接比例选择下一张组装图的尺度。 */
int chooseStyle(int novelty, int step, bool minimize) {
    if (!step && !pick(5)) return 5;
    int x = pick(100);
    if (minimize) {
        if (x < 25) return 0;
        if (x < 45) return 1;
        if (x < 62) return 2;
        if (x < 81) return 3;
        return x < 95 ? 4 : 5;
    }
    if (novelty < 2 && x < 13) return 3;
    if (x < 32) return 0;
    if (x < 51) return 1;
    if (x < 72) return 2;
    if (x < 89) return 3;
    if (x < 98) return 4;
    return 5;
}

/** 使用投影密度、费用束和多种风险收益权重建立首代路径库。 */
void initialize() {
    for (int k = 0; k < 6; ++k) {
        if (k && expired()) break;
        admit(construct(k&1,1,k/2,1));
    }
    if (champion.cost > budget) {
        for (int k = 0; k < 4 && !expired(); ++k) {
            admit(construct(k&1,n > 300 ? 10 : 22,2,1+k));
            if (champion.cost <= budget) break;
        }
    }
    for (int k = 0; k < 8 && !expired(); ++k) {
        constexpr double factors[] = {.22,.55,1.0,1.65};
        int w = k < 2 ? 1 : n > 350 ? 8 : n > 180 ? 15 : BEAM;
        admit(construct(k&1,w,3,factors[k/2]));
    }
    compact(POP);
    if (champion.cost <= budget) refresh(quality+champion.gain,true);
}

/**
 * 每轮在多个完整构造图之间传递路径。
 * 临时边价累积产生分歧，双排名图融合互补片段，
 * 实际逃离两个父本的边数决定下一次释放的方向和尺度。
 */
void search() {
    bool feasible = champion.cost <= budget;
    int stale = 0, epoch = 0;
    taxed.reserve(3*n);
    while (!expired()) {
        ++epoch;
        ++generation;
        bool minimize = champion.cost > budget;
        if (!minimize) {
            double target = quality+champion.gain;
            if (abs(target-scaleValue) > max(1.0,.003*scaleValue))
                refresh(target,abs(target-scaleValue) > .025*scaleValue);
        }

        Plan a = parent();
        if (!minimize && a.cost > budget) a = champion;
        Plan b = partner(a);
        if (!minimize && b.cost > budget) b = champion;
        Plan current = a, best = a;
        int novel = 0;
        bool fresh = pick(100) < (minimize ? 18 : 4);

        if (fresh) {
            int w = pick(5) ? 1 : n > 300 ? 5 : 12;
            int mode = minimize ? (w > 1 ? 2 : pick(3)) : 3;
            Plan seed = construct(pick(2),w,mode,
                            pressure*(.25+1.55*uniform()),
                            pick(4) ? &a : nullptr);
            if (seed.cost != INF) {
                current = seed;
                if (better(seed,best)) best = seed;
            }
        } else if (poolSize > 1 && distanceOf(a,b) > 1 && pick(100) < 74) {
            Plan child;
            if (combine(a,b,minimize,child) &&
                (minimize || child.cost <= budget)) {
                novel = learn(a,b,child);
                current = child;
                if (better(child,best)) best = child;
            }
        }

        int rounds = minimize ? 9+pick(17) :
                     20+pick(max(16,min(145,n/2+14)));
        if (!minimize && stale > 12) rounds += min(90,n/3+6);
        double strength = .15+.26*uniform();
        int focus = -1, unchanged = 0, noBest = 0;
        int warmup = fresh ? 4 : 2+pick(4);
        int chargedEdges = 0;
        int cap = max(8,n*(3+pick(6))/10);

        for (int step = 0; step < rounds && !expired(); ++step) {
            bool cheap = champion.cost > budget ||
                         (current.cost > budget && step >= 2);
            if (!cheap && step >= warmup &&
                (unchanged || !pick(3))) {
                int amount = 1+(unchanged >= 2)+(novel == 0 && !pick(3));
                for (int j = 0; j < amount; ++j) {
                    focus = charge(current,strength,focus);
                    ++chargedEdges;
                }
            }
            int style = chooseStyle(novel,step,cheap);
            Plan child;
            bool ok = assemble(current,b,style,focus,cheap,child);
            if (!ok) continue;

            if (better(child,best)) {
                best = child;
                noBest = 0;
            } else {
                ++noBest;
            }
            int changed = distanceOf(current,child);
            if (changed && (cheap || child.cost <= budget ||
                            current.cost > budget)) {
                novel = learn(current,b,child);
                unchanged = 0;
                if (cheap) {
                    if (better(child,current) || child.cost == current.cost)
                        current = child;
                } else {
                    current = child;
                }
                if (pick(3)) focus = -1;
            } else {
                ++unchanged;
                novel = 0;
            }

            if (cheap && champion.cost <= budget) break;
            if (cheap && unchanged >= 5) break;
            if (!cheap && chargedEdges >= cap) break;
            if (!cheap && noBest > 12 &&
                current.score < best.score-.018-.016*uniform()) break;
            if (!cheap && unchanged > 9) break;

            if (!cheap && step > 6 && !(step%17) && poolSize > 1 &&
                !expired()) {
                Plan cross;
                const Plan& donor = pick(2) ? best : b;
                if (combine(current,donor,false,cross) &&
                    cross.cost <= budget && better(cross,current)) {
                    novel = learn(current,donor,cross);
                    current = cross;
                    if (better(cross,best)) best = cross;
                }
            }
        }

        bool hadCharges = !taxed.empty();
        clearCharges();

        if (hadCharges && !expired()) {
            if (distanceOf(current,best) > 3) {
                Plan cross;
                if (combine(current,best,false,cross) &&
                    cross.cost <= budget && better(cross,current)) {
                    novel = learn(current,best,cross);
                    current = cross;
                    if (better(cross,best)) best = cross;
                }
            }
            int passes = 3+pick(5);
            for (int r = 0; r < passes && !expired(); ++r) {
                int style = r == 0 ? 4 : chooseStyle(novel,r,false);
                if (r == 1 && n <= 180) style = 5;
                Plan child;
                if (!assemble(current,a,style,-1,
                              current.cost > budget,child)) continue;
                if (better(child,current)) {
                    novel = learn(current,a,child);
                    current = child;
                }
                if (better(child,best)) best = child;
            }
        }

        admit(best);
        if (current.cost <= budget || champion.cost > budget) admit(current);
        if (!feasible && champion.cost <= budget) {
            feasible = true;
            pressure = 1;
            compact(0);
            refresh(quality+champion.gain,true);
        }
        if (lastImprovement == generation) {
            stale = 0;
            admit(champion);
        } else {
            ++stale;
        }
        if (stale >= 32 && poolSize > 4) {
            compact(2+pick(3));
            stale = 0;
            if (!(epoch&1) && !expired()) {
                Plan seed = construct(pick(2),n > 300 ? 6 : 14,
                                      feasible ? 3 : 2,
                                      pressure*(.3+1.5*uniform()));
                admit(seed);
            }
        }
    }
}

long long exactVisits;
bool stopExact;

/** 枚举小实例的合法拓扑前缀，用剩余费用下界剪枝。 */
void enumerate(Plan& a, int t, unsigned used, i64 length,
               i64 paid, i64 remaining, i64 fixed) {
    if (stopExact) return;
    if (!(++exactVisits&4095) && expired()) {
        stopExact = true;
        return;
    }
    if (paid+length*remaining+fixed > budget) return;
    if (t > n) {
        evaluate(a);
        remember(a);
        return;
    }
    for (int x = 1; x <= n; ++x)
        if (!(used&(1u<<x)) && latest[x] < t) return;
    for (int x = 1; x <= n; ++x) {
        if ((used&(1u<<x)) || earliest[x] > t) continue;
        bool ready = true;
        for (int y : pred[x]) {
            if (!(used&(1u<<y))) {
                ready = false;
                break;
            }
        }
        if (!ready) continue;
        a.v[t] = x;
        i64 own = i64(output[x])*outputPrice[x];
        enumerate(a,t+1,used|(1u<<x),length+output[x],
                  paid+length*price[x]+own,remaining-price[x],fixed-own);
    }
}

/** 启动计时，完成构造搜索，输出最佳完整排列。 */
int run() {
    startup = Clock::now();
    readInstance();
    prepare();
    if (n <= 10) {
        remember(construct(false,1,0,1));
        i64 sumPrice = 0, fixed = 0;
        for (int i = 1; i <= n; ++i) {
            sumPrice += price[i];
            fixed += i64(output[i])*outputPrice[i];
        }
        Plan a;
        enumerate(a,1,0,initialLength,0,sumPrice,fixed);
    } else {
        initialize();
        search();
    }
    for (int i = 1; i <= n; ++i)
        printf("%d%c",champion.v[i],i == n ? '\n' : ' ');
    return 0;
}

} // namespace mosaic

/** 进入独立求解器命名空间。 */
int main() {
    return mosaic::run();
}