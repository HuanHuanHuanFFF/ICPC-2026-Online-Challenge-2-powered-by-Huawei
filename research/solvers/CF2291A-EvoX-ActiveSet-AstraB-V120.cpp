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
#include <vector>

#ifndef SEARCH_MS
#define SEARCH_MS 4500
#endif

namespace assembly {

using namespace std;
using i64 = long long;
using u64 = uint64_t;
using Clock = chrono::steady_clock;

constexpr int N = 505;
constexpr int WIDTH = 9;
constexpr int BEAM = 24;
constexpr int POP = 14;
constexpr double NEG = -1e90;
constexpr i64 INF = numeric_limits<i64>::max();

Clock::time_point startup;
int n, initialLength;
i64 budget;
int output[N], price[N], outputPrice[N], earliest[N], latest[N];
double quality, synergy[N][N], risk[N][N];
double reward[2][N][N], emptyReward[N][N];
double density[N], mass[N], regret[2][N][N], totalLoss[2][N];
double potential[2][N], scaleValue, pressure = 1, edgeUnit = 20;
vector<int> pred[N], succ[N], topo;
vector<pair<int,int>> edges;
bitset<N> ancestors[N], descendants[N];

u64 randomState = 0x9e3779b97f4a7c15ULL, fingerprint[N];
int generation, lastImprovement;

/** 使用整数随机流生成构造参数。 */
inline uint32_t random32() {
    randomState ^= randomState << 7;
    randomState ^= randomState >> 9;
    randomState ^= randomState << 8;
    return uint32_t(randomState >> 16);
}

/** 将随机数映射到半开整数区间。 */
inline int pick(int count) {
    return int((u64(random32()) * unsigned(count)) >> 32);
}

/** 返回半开单位区间内的随机数。 */
inline double uniform() {
    return random32() * (1.0 / 4294967296.0);
}

/** 检查包含输入时间的搜索期限。 */
inline bool expired() {
    return chrono::duration_cast<chrono::milliseconds>(
        Clock::now() - startup).count() >= SEARCH_MS;
}

struct Reader {
    char buffer[65536];
    int at = 0, size = 0;

    /** 从标准输入缓冲区读取一个字符。 */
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
        i64 v = 0;
        while (c >= '0' && c <= '9') {
            v = v*10+c-'0';
            c = next();
        }
        return v;
    }

    /** 直接解析至多三位小数的非负输入。 */
    double real() {
        int c = next();
        while (c >= 0 && c <= 32) c = next();
        int v = 0, d = 1;
        while (c >= '0' && c <= '9') {
            v = v*10+c-'0';
            c = next();
        }
        if (c == '.') {
            c = next();
            while (c >= '0' && c <= '9') {
                v = v*10+c-'0';
                d *= 10;
                c = next();
            }
        }
        return double(v)/d;
    }
} input;

struct Plan {
    array<int,N> v{}, pos{};
    i64 cost = INF;
    double gain = 0, danger = 0, score = NEG;
};

Plan champion, pool[POP];
int poolSize;
int support[N][N];

/** 用原始整数费用和非线性目标评价整条路径。 */
void evaluate(Plan& s) {
    i64 length = initialLength;
    s.cost = 0;
    s.gain = s.danger = 0;
    int u = 0;
    for (int i = 1; i <= n; ++i) {
        int x = s.v[i];
        s.pos[x] = i;
        s.cost += length*price[x]+i64(output[x])*outputPrice[x];
        length += output[x];
        s.gain += synergy[u][x];
        s.danger += risk[u][x];
        u = x;
    }
    s.score = log(max(1e-100,quality+s.gain))
            - double(s.cost)/budget - 0.002*s.danger;
}

/** 先比较预算可行性，再比较真实得分或超支费用。 */
inline bool better(const Plan& a, const Plan& b) {
    if (a.cost <= budget)
        return b.cost > budget || a.score > b.score+1e-13;
    return b.cost > budget &&
           (a.cost < b.cost ||
            (a.cost == b.cost && a.score > b.score+1e-13));
}

/** 保存搜索期间发现的最佳完整路径。 */
void remember(const Plan& s) {
    if (better(s,champion)) {
        champion = s;
        lastImprovement = generation;
    }
}

/** 计算两个精英之间不同的有向邻接数量。 */
int distanceOf(const Plan& a, const Plan& b) {
    int d = 0;
    for (int i = 2; i <= n; ++i)
        d += b.pos[a.v[i]] != b.pos[a.v[i-1]]+1;
    return d;
}

/** 统计同时脱离两个父路径的连接，反馈给片段生成器。 */
int novelty(const Plan& s, const Plan& a, const Plan& b) {
    int count = 0;
    for (int i = 2; i <= n; ++i) {
        int u = s.v[i-1], v = s.v[i];
        count += a.pos[u]+1 != a.pos[v] && b.pos[u]+1 != b.pos[v];
    }
    return count;
}

/** 增量维护种群对每条连接的支持数。 */
void addSupport(const Plan& s, int delta) {
    for (int i = 2; i <= n; ++i)
        support[s.v[i-1]][s.v[i]] += delta;
}

/** 相似路径直接竞争，其余路径按质量进入精英库。 */
void admit(const Plan& s) {
    if (s.cost == INF) return;
    remember(s);
    if (champion.cost <= budget && s.cost > budget) return;
    int near = -1, distance = n+1, worst = -1;
    for (int i = 0; i < poolSize; ++i) {
        int d = distanceOf(s,pool[i]);
        if (d < distance) {
            distance = d;
            near = i;
        }
        if (worst < 0 || better(pool[worst],pool[i])) worst = i;
    }

    int index;
    if (near >= 0 && distance <= max(2,n/15)) {
        if (!better(s,pool[near])) return;
        index = near;
    } else if (poolSize < POP) {
        index = poolSize++;
        pool[index] = s;
        addSupport(s,1);
        return;
    } else {
        if (!better(s,pool[worst])) return;
        index = worst;
    }
    addSupport(pool[index],-1);
    pool[index] = s;
    addSupport(s,1);
}

/** 清除过时的个体并保留指定数量的优质路线。 */
void compact(int keep) {
    for (int i = 0; i < poolSize; ++i) addSupport(pool[i],-1);
    sort(pool,pool+poolSize,[](const Plan& a,const Plan& b) {
        if ((a.cost <= budget) != (b.cost <= budget))
            return a.cost <= budget;
        if (a.cost > budget && a.cost != b.cost) return a.cost < b.cost;
        return a.score > b.score;
    });
    poolSize = min(poolSize,keep);
    while (poolSize && champion.cost <= budget &&
           pool[poolSize-1].cost > budget) --poolSize;
    for (int i = 0; i < poolSize; ++i) addSupport(pool[i],1);
    admit(champion);
}

/** 通过小型锦标赛选择主父路径。 */
const Plan& parent() {
    if (!poolSize || pick(100) < 35) return champion;
    int k = pick(poolSize);
    for (int r = pick(5); r; --r) {
        int i = pick(poolSize);
        if (better(pool[i],pool[k])) k = i;
    }
    return pool[k];
}

/** 从若干优质候选中选择有不同连接结构的供体。 */
const Plan& partner(const Plan& a) {
    if (!poolSize) return champion;
    int k = pick(poolSize);
    int best = distanceOf(a,pool[k]);
    for (int r = 0; r < 4; ++r) {
        int i = pick(poolSize);
        int d = distanceOf(a,pool[i]);
        if (d > best && (better(pool[i],pool[k]) || pick(3))) {
            k = i;
            best = d;
        }
    }
    return pool[k];
}

/** 读取任务、两个矩阵、先后边和位置窗。 */
void readInstance() {
    n = int(input.integer());
    initialLength = int(input.integer());
    budget = input.integer();
    for (int i = 1; i <= n; ++i) {
        quality += input.real();
        output[i] = int(input.integer());
        price[i] = int(input.integer());
        outputPrice[i] = int(input.integer());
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
        fingerprint[i] = (u64(random32())<<32)|random32();
    }
}

/** 按当前收益水平计算对数目标的切线，并缓存两个方向。 */
void refresh(double value) {
    scaleValue = max(1.0,value);
    double spread = 0;
    for (int i = 1; i <= n; ++i) {
        double high = NEG, sum = 0;
        for (int j = 1; j <= n; ++j) {
            double w = synergy[i][j]-0.002*scaleValue*risk[i][j];
            reward[0][i][j] = reward[1][j][i] = w;
            if (i != j) {
                high = max(high,w);
                sum += w;
            }
        }
        if (n > 1) spread += high-sum/(n-1);
    }
    edgeUnit = clamp(spread/max(1,n)*0.26,1.0,40.0);
}

/** 用完整祖先及后代集合推导位置容量界。 */
void tightenWindows() {
    int degree[N]{};
    for (int i = 1; i <= n; ++i) {
        degree[i] = int(pred[i].size());
        if (!degree[i]) topo.push_back(i);
    }
    for (int i = 0; i < int(topo.size()); ++i) {
        int u = topo[i];
        for (int v : succ[u]) {
            ancestors[v] |= ancestors[u];
            ancestors[v].set(u);
            if (!--degree[v]) topo.push_back(v);
        }
    }
    for (int i = n-1; i >= 0; --i) {
        int u = topo[i];
        for (int v : succ[u]) {
            descendants[u] |= descendants[v];
            descendants[u].set(v);
        }
    }
    int times[N];
    for (int x : topo) {
        int cnt = 0;
        for (int y = 1; y <= n; ++y)
            if (ancestors[x][y]) times[cnt++] = earliest[y];
        sort(times,times+cnt);
        int t = 1;
        for (int j = 0; j < cnt; ++j) t = max(t,times[j])+1;
        earliest[x] = max(earliest[x],t);
    }
    for (int i = n-1; i >= 0; --i) {
        int x = topo[i], cnt = 0;
        for (int y = 1; y <= n; ++y)
            if (descendants[x][y]) times[cnt++] = latest[y];
        sort(times,times+cnt);
        int t = n;
        for (int j = cnt-1; j >= 0; --j) t = min(t,times[j])-1;
        latest[x] = min(latest[x],t);
    }
}

/**
 * 用带权保序投影估计先后约束下的费用密度。
 * 逆序损失包含全部可交换任务对，行列势估计连接机会成本。
 */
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
    for (int pass = 0; pass < 60; ++pass) {
        double change = 0;
        for (int j = 0; j < int(edges.size()); ++j) {
            int k = (pass&1) ? int(edges.size())-1-j : j;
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
    refresh(quality+78.0*(n-1));
    for (int i = 1; i <= n; ++i) {
        for (int j = 1; j <= n; ++j) {
            if (i == j || ancestors[i][j] || ancestors[j][i] ||
                latest[i] <= earliest[j] || latest[j] <= earliest[i])
                continue;
            double projected = max(0.0,density[j]-density[i])
                             * mass[i]*mass[j]/ratio;
            double raw = max(0.0,double(output[i])*price[j]
                                -double(output[j])*price[i]);
            double value = 0.85*projected+0.15*raw;
            regret[0][j][i] = regret[1][i][j] = value;
            totalLoss[0][i] += value;
            totalLoss[1][j] += value;
        }
    }

    double row[N]{}, col[N]{};
    for (int pass = 0; pass < 5; ++pass) {
        for (int i = 1; i <= n; ++i) {
            double best = NEG;
            for (int j = 1; j <= n; ++j) {
                if (i == j || ancestors[i][j] ||
                    earliest[i]+1 > latest[j] ||
                    latest[i]+1 < earliest[j]) continue;
                best = max(best,reward[0][i][j]-col[j]);
            }
            if (best > NEG/2) row[i] = (row[i]+best)*0.5;
        }
        for (int j = 1; j <= n; ++j) {
            double best = NEG;
            for (int i = 1; i <= n; ++i) {
                if (i == j || ancestors[i][j] ||
                    earliest[i]+1 > latest[j] ||
                    latest[i]+1 < earliest[j]) continue;
                best = max(best,reward[0][i][j]-row[i]);
            }
            if (best > NEG/2) col[j] = (col[j]+best)*0.5;
        }
    }
    for (int i = 1; i <= n; ++i) {
        potential[0][i] = col[i];
        potential[1][i] = row[i];
    }
}

struct Prefix {
    int16_t order[N], degree[N], count[N];
    double loss[N], score;
    u64 signature;
};

struct Choice {
    double rank, score;
    u64 signature;
    int state, task;
};

Prefix beam[2][BEAM];
Choice bucket[8*BEAM], chosen[8*BEAM];

/**
 * 双向束构造使用最早饱和截止期保持剩余窗口可匹配。
 * 按前缀集合及末项散列合并，累计全部已确定的逆序损失。
 */
Plan construct(bool rev, int width, int mode, double factor,
               const Plan* guide = nullptr) {
    int lo[N], hi[N];
    Prefix& root = beam[0][0];
    root.score = 0;
    root.signature = 0;
    fill(root.count,root.count+n+1,0);
    for (int x = 1; x <= n; ++x) {
        lo[x] = rev ? n+1-latest[x] : earliest[x];
        hi[x] = rev ? n+1-earliest[x] : latest[x];
        root.degree[x] = int16_t(rev ? succ[x].size() : pred[x].size());
        ++root.count[hi[x]];
        root.loss[x] = totalLoss[rev][x];
    }

    int size = 1, buckets = width == 1 ? 1 : width*8;
    double rate = factor*scaleValue/budget;
    double noise = mode == 0 ? 0 :
                   mode < 3 ? 3*uniform() : edgeUnit*(0.04+0.55*uniform());
    double urgent = mode < 3 ? 1 : 3+edgeUnit*uniform();
    double inherit = guide ? edgeUnit*(0.3+1.6*uniform()) : 0;
    double correction = 0.3+0.65*uniform();

    for (int t = 1; t <= n; ++t) {
        if (width > 1 && !(t&15) && expired()) return Plan{};
        Prefix* current = beam[(t-1)&1];
        Prefix* next = beam[t&1];
        for (int i = 0; i < buckets; ++i) bucket[i].rank = NEG;

        for (int k = 0; k < size; ++k) {
            const Prefix& s = current[k];
            int limit = t, count = 0;
            for (; limit <= n; ++limit) {
                count += s.count[limit];
                if (count >= limit-t+1) break;
            }
            int previous = t > 1 ? s.order[t-1] : 0;
            for (int x = 1; x <= n; ++x) {
                if (s.degree[x] || lo[x] > t || hi[x] > limit) continue;
                double priority = rev ? 1-density[x] : density[x];
                double score;
                if (mode < 2) {
                    double raw = price[x]/mass[x];
                    if (rev) raw = 1-raw;
                    if (mode == 1) priority = 0.55*priority+0.45*raw;
                    score = 100*priority;
                } else {
                    score = s.score-rate*max(0.0,s.loss[x]);
                    if (mode == 2) {
                        score += 0.02*priority;
                    } else {
                        score += reward[rev][previous][x]
                               - correction*potential[rev][x];
                        if (guide && previous &&
                            guide->pos[x] == guide->pos[previous]+(rev?-1:1))
                            score += inherit;
                    }
                }
                double rank = score+urgent/sqrt(double(hi[x]-t+1))
                            + noise*uniform();
                u64 signature = s.signature^fingerprint[x];
                int h = 0;
                if (width > 1) {
                    u64 z = signature+fingerprint[x]*0x9e3779b97f4a7c15ULL;
                    h = int((z^(z>>32))%unsigned(buckets));
                }
                if (rank > bucket[h].rank)
                    bucket[h] = {rank,score,signature,k,x};
            }
        }

        int cnt = 0;
        for (int i = 0; i < buckets; ++i)
            if (bucket[i].rank > NEG/2) chosen[cnt++] = bucket[i];
        if (!cnt) return Plan{};
        size = min(cnt,width);
        if (cnt > size)
            nth_element(chosen,chosen+size,chosen+cnt,
                [](const Choice& a,const Choice& b) {
                    return a.rank > b.rank;
                });

        for (int k = 0; k < size; ++k) {
            const Choice& c = chosen[k];
            Prefix& s = next[k];
            s = current[c.state];
            int x = c.task;
            s.order[t] = int16_t(x);
            s.degree[x] = -1;
            --s.count[hi[x]];
            s.signature = c.signature;
            s.score = c.score;
            for (int y : (rev ? pred[x] : succ[x])) --s.degree[y];
            if (mode >= 2) {
                const double* removed = regret[rev][x];
                for (int y = 1; y <= n; ++y) s.loss[y] -= removed[y];
            }
        }
    }

    Plan result;
    for (int k = 0; k < size; ++k) {
        Plan s;
        for (int t = 1; t <= n; ++t)
            s.v[rev ? n+1-t : t] = beam[n&1][k].order[t];
        evaluate(s);
        remember(s);
        if (better(s,result)) result = s;
    }
    return result;
}

// 核心构造采用可变活动区间。
// 每个片段拥有独立的释放与退出事件，长距离协作片段占用少量槽。
// 其余槽连续释放局部片段，一次动态规划联合决定整条路径。

struct Fragment {
    int begin, len, first, last;
    int low, high, out, pay;
};

Fragment fragment[N];
int m, path[N], position[N], owner[N], donor[N], donorPos[N];
int lowPos[N], highPos[N], outValue[N], payValue[N];
i64 prefixOut[N], prefixPay[N];
double weakness[N];
bool backwards;
double (*weight)[N];
double expense;
int work;
bool interrupted;
unsigned version;

/** 将正向与反向构造统一为相同的费用叉积和窗口表示。 */
void orient(const Plan& a, const Plan& b, bool rev) {
    backwards = rev;
    path[0] = path[n+1] = donor[0] = donor[n+1] = 0;
    prefixOut[1] = prefixPay[1] = 0;
    double consensus = edgeUnit*(0.2+0.7*uniform())/max(1,poolSize);
    double guide = edgeUnit*uniform()*0.65;
    for (int i = 1; i <= n; ++i) {
        int j = rev ? n+1-i : i;
        int x = path[i] = a.v[j];
        position[x] = i;
        donorPos[donor[i] = b.v[j]] = i;
        lowPos[x] = rev ? n+1-latest[x] : earliest[x];
        highPos[x] = rev ? n+1-earliest[x] : latest[x];
        outValue[x] = rev ? price[x] : output[x];
        payValue[x] = rev ? output[x] : price[x];
        prefixOut[i+1] = prefixOut[i]+outValue[x];
        prefixPay[i+1] = prefixPay[i]+payValue[x];
    }

    weakness[1] = weakness[n+1] = 0;
    for (int i = 2; i <= n; ++i) {
        int u = path[i-1], v = path[i];
        int x = rev ? v : u, y = rev ? u : v;
        weakness[i] = potential[1][x]+potential[0][y]
                    - reward[0][x][y]
                    - consensus*support[x][y]
                    + (donorPos[u]+1 != donorPos[v] ? guide : 0);
    }
}

/** 在指定范围内选择弱连接或精英分歧处作为边界。 */
inline int cut(int l, int r, int draws) {
    int z = l+pick(r-l+1);
    while (--draws > 0) {
        int j = l+pick(r-l+1);
        if (weakness[j] > weakness[z]) z = j;
    }
    return z;
}

/** 压缩强连接并计算整段开始位置的精确可行窗。 */
void makeFragments(int span) {
    m = 0;
    int draws = 2+pick(5);
    for (int i = 1; i <= n;) {
        int end = i+1;
        if (span > 1) {
            int bound = min(n+1,i+1+pick(2*span));
            end = cut(i+1,bound,draws);
            if (bound == n+1 && n-i+1 <= span && pick(2)) end = n+1;
        }
        Fragment f{i,0,path[i],path[i],1,n,0,0};
        ++m;
        while (i < end) {
            int x = path[i++];
            owner[x] = m;
            f.low = max(f.low,lowPos[x]-f.len);
            f.high = min(f.high,highPos[x]-f.len);
            f.out += outValue[x];
            f.pay += payValue[x];
            f.last = x;
            ++f.len;
        }
        fragment[m] = f;
    }
}

struct Label {
    double score;
    int next, head;
};

template<int K>
struct State {
    unsigned stamp;
    int count;
    Label option[K];
};

State<WIDTH> lattice[N*(1<<WIDTH)];
State<2> crossGrid[N*N];

int releaseTime[N], exitTime[N], sortedId[N], releaseStage[N];
int slot[N], occupied[N], active[N][WIDTH], expiration[N];
int blocking[N], lastPred[N][WIDTH], required[N][WIDTH];
int width, stride;

/**
 * 从一个区间抽样潜在新连接，同时考虑断边、整段迁移费用及供体。
 * 两端任选一段作为活动载体，使从未继承过的连接也有机会出现。
 */
int carrier(int left, int right, int draws) {
    if (left == right || !pick(5)) return left+pick(right-left+1);
    int result = left;
    double best = NEG;
    double rate = pressure*scaleValue/budget;
    for (int t = 0; t < draws; ++t) {
        int i = left+pick(right-left+1);
        int j = left+pick(right-left+1);
        int u = fragment[i].last;
        if (t == 0 && donorPos[u] < n) {
            int k = owner[donor[donorPos[u]+1]];
            if (k >= left && k <= right) j = k;
        }
        if (i == j || i+1 == j) continue;
        int v = fragment[j].first;
        if (backwards ? ancestors[v][u] : ancestors[u][v]) continue;
        if (lowPos[u]+1 > highPos[v] || highPos[u]+1 < lowPos[v])
            continue;

        int x = i < m ? fragment[i+1].first : 0;
        int y = j > 1 ? fragment[j-1].last : 0;
        double value = reward[backwards][u][v]
                     - 0.5*(reward[backwards][u][x]
                           +reward[backwards][y][v]);
        int selected = pick(2) ? i : j;
        const Fragment& f = fragment[selected];
        int desired = selected == i ? fragment[j].begin
                                    : fragment[i].begin+fragment[i].len;
        int old = f.begin;
        i64 delta = 0;
        int target = desired;
        if (desired < old) {
            i64 o = prefixOut[old]-prefixOut[desired];
            i64 p = prefixPay[old]-prefixPay[desired];
            delta = i64(f.out)*p-i64(f.pay)*o;
        } else if (desired > old+f.len) {
            i64 o = prefixOut[desired]-prefixOut[old+f.len];
            i64 p = prefixPay[desired]-prefixPay[old+f.len];
            delta = o*f.pay-p*f.out;
            target -= f.len;
        }
        if (target < f.low || target > f.high) value -= edgeUnit;
        value -= clamp(0.45*rate*double(delta),-2*edgeUnit,3*edgeUnit);
        value += edgeUnit*0.24*uniform();
        if (value > best) {
            best = value;
            result = selected;
        }
    }
    return best > NEG/2 ? result : left+pick(right-left+1);
}

/**
 * 在基础滑动窗上叠加若干互不重叠的活动区间轨道。
 * 每轨任一时刻最多增加一个活动片段，因此状态宽度有严格上界。
 */
void assignIntervals(int style) {
    int core = width;
    if (style) core = 1+pick(max(1,width-1));
    for (int i = 1; i <= m; ++i) {
        releaseTime[i] = max(1,i-core+1);
        exitTime[i] = i;
    }
    for (int track = core; track < width; ++track) {
        int length;
        if (style == 1) {
            length = 3+pick(max(1,min(m,16)));
        } else if (style == 2) {
            length = max(3,m/(1+pick(7)));
        } else {
            int power = 1+pick(max(1,int(bit_width(unsigned(m)))));
            length = min(m,1<<power);
        }

        for (int l = 1; l <= m;) {
            int r = min(m,l+max(1,length/2)+pick(max(1,length))-1);
            int k = carrier(l,r,4+pick(10));
            releaseTime[k] = min(releaseTime[k],l);
            exitTime[k] = max(exitTime[k],r);
            l = r+1;
        }
    }
}

/**
 * 按退出事件编排动态槽位。已执行的活动片段占用一个掩码位，
 * 退出后立即回收该位，允许同一位在远处服务完全不同的片段。
 */
bool prepareLattice(int requested, int style) {
    width = min(requested,m);
    stride = 1<<width;
    assignIntervals(style);

    for (int i = 1; i <= m; ++i) sortedId[i] = i;
    sort(sortedId+1,sortedId+m+1,[](int a,int b) {
        return exitTime[a] != exitTime[b] ?
               exitTime[a] < exitTime[b] : a < b;
    });

    fill(occupied,occupied+m+2,0);
    for (int k = 1; k <= m; ++k) {
        int x = sortedId[k];
        int l = 1, r = k;
        while (l < r) {
            int h = (l+r)/2;
            if (exitTime[sortedId[h]] >= releaseTime[x]) r = h;
            else l = h+1;
        }
        releaseStage[x] = l;
        exitTime[x] = exitTime[x];
    }

    for (int k = m; k >= 1; --k) {
        int x = sortedId[k];
        unsigned free = unsigned(stride-1)&~unsigned(occupied[k]);
        if (!free) return false;
        int h = countr_zero(free);
        slot[x] = h;
        expiration[k] = 1<<h;
        for (int j = releaseStage[x]; j <= k; ++j) {
            occupied[j] |= 1<<h;
            active[j][h] = x;
        }
        blocking[x] = 0;
        fill(lastPred[x],lastPred[x]+width,0);
    }

    int rank[N];
    for (int i = 1; i <= m; ++i) rank[sortedId[i]] = i;
    for (auto [u,v] : edges) {
        int x = owner[backwards ? v : u];
        int y = owner[backwards ? u : v];
        if (x == y) continue;
        blocking[y] = max(blocking[y],releaseStage[x]);
        lastPred[y][slot[x]] = max(lastPred[y][slot[x]],rank[x]);
    }
    for (int i = 1; i <= m; ++i) {
        unsigned bits = occupied[i];
        while (bits) {
            int h = countr_zero(bits);
            bits &= bits-1;
            int x = active[i][h], mask = 0;
            for (int j = 0; j < width; ++j)
                if (lastPred[x][j] >= i) mask |= 1<<j;
            required[i][h] = mask;
        }
    }
    return true;
}

/**
 * 在活动区间的全部合法排列上求最大权后缀。
 * 集合唯一确定累计输出量，标签仅需额外区分下一段的首任务。
 */
void solveLattice(int id, int t, int out) {
    State<WIDTH>& cell = lattice[id];
    if (cell.stamp == version || interrupted) return;
    cell.stamp = version;
    cell.count = 0;
    if (!(++work&2047) && expired()) {
        interrupted = true;
        return;
    }
    int i = id/stride, used = id&(stride-1);
    if (fragment[sortedId[i]].high < t) return;

    unsigned available = unsigned(occupied[i]&~used);
    while (available) {
        int h = countr_zero(available);
        available &= available-1;
        int x = active[i][h];
        if (blocking[x] > i || (required[i][h]&~used)) continue;
        const Fragment& f = fragment[x];
        if (t < f.low || t > f.high) continue;

        int next = -1;
        double best = 0;
        if (t+f.len <= n) {
            int mask = used|(1<<h);
            int j = i;
            while (j <= m && (mask&expiration[j])) {
                mask ^= expiration[j];
                ++j;
            }
            if (j > m) continue;
            next = j*stride+mask;
            solveLattice(next,t+f.len,out+f.out);
            if (interrupted) return;
            const State<WIDTH>& child = lattice[next];
            best = NEG;
            const double* row = weight[f.last];
            for (int k = 0; k < child.count; ++k) {
                const Label& z = child.option[k];
                best = max(best,z.score+row[z.head]);
            }
            if (best < NEG/2) continue;
        }
        cell.option[cell.count++] = {
            best-expense*double(f.pay)*out,next,f.first
        };
    }
}

/**
 * 两父路径的前缀并集构成另一张构造图。
 * 每个可选头部的全部前驱都已取走，故天然保持拓扑可行。
 */
void solveCross(int id, int t, int out) {
    State<2>& cell = crossGrid[id];
    if (cell.stamp == version || interrupted) return;
    cell.stamp = version;
    cell.count = 0;
    if (!(++work&4095) && expired()) {
        interrupted = true;
        return;
    }

    int i = id/N, j = id%N;
    int x = path[i], y = donor[j];
    if (highPos[x] < t || highPos[y] < t) return;
    for (int d = 0; d < 2; ++d) {
        if (d && x == y) break;
        int z = d ? y : x;
        if (t < lowPos[z]) continue;

        double best = 0;
        int next = -1;
        if (t < n) {
            int a = i+(z == x), b = j+(z == y);
            while (a <= n && donorPos[path[a]] < b) ++a;
            while (b <= n && position[donor[b]] < a) ++b;
            if (a > n || b > n) continue;
            next = a*N+b;
            solveCross(next,t+1,out+outValue[z]);
            if (interrupted) return;
            const State<2>& child = crossGrid[next];
            best = NEG;
            for (int k = 0; k < child.count; ++k) {
                const Label& l = child.option[k];
                best = max(best,l.score+weight[z][l.head]);
            }
            if (best < NEG/2) continue;
        }
        cell.option[cell.count++] = {
            best-expense*double(payValue[z])*out,next,z
        };
    }
}

/** 根据最优后缀标签恢复任务序列并按原始方向评价。 */
template<int K>
bool recover(State<K>* graph, int id, Plan& result) {
    int t = 1, previous = 0;
    while (id >= 0) {
        const State<K>& cell = graph[id];
        if (!cell.count) return false;
        double best = NEG;
        int q = 0;
        for (int k = 0; k < cell.count; ++k) {
            const Label& l = cell.option[k];
            double v = l.score+weight[previous][l.head];
            if (v > best) {
                best = v;
                q = k;
            }
        }
        const Label& l = cell.option[q];
        if constexpr (K == 2) {
            if (t > n) return false;
            result.v[backwards ? n+1-t : t] = l.head;
            previous = l.head;
            ++t;
        } else {
            const Fragment& f = fragment[owner[l.head]];
            if (t+f.len > n+1) return false;
            for (int k = 0; k < f.len; ++k,++t)
                result.v[backwards ? n+1-t : t] = path[f.begin+k];
            previous = f.last;
        }
        id = l.next;
    }
    if (t != n+1) return false;
    evaluate(result);
    return true;
}

// 第二类构造图以位置为顶点。
// 各位置独立生成不同长度的候选片段，最长路同时选择多组重接。
// 区间内部费用以输出量和输入单价的叉积计算，保留全部任务对影响。

int lenA[N], lenB[N], upper[N], lower[N];
bool rotations;

/** 为每个起点生成片段长度，优先在弱连接处结束。 */
inline int packetLength(int i, int fixed, int cap) {
    if (i > n) return 0;
    if (fixed >= 0) return min(fixed,n+1-i);
    int end = min(n+1,i+1+pick(cap));
    return cut(i+1,end,1+pick(5))-i;
}

/**
 * 对两个片段分别计算跨越后继和前驱的最远合法边界。
 * 片段长度可随位置改变，从而在同一图中混合多种重接方式。
 */
void preparePackets(int mode) {
    int cap = max(2,min(32,n/4));
    int a = 1, b = 1;
    if (mode == 0) {
        b = 0;
    } else if (mode == 1) {
        a = b = 1;
    } else if (mode == 2) {
        a = 2+pick(cap);
        b = 0;
    } else if (mode == 3) {
        a = -1;
        b = 0;
    } else if (mode == 4) {
        a = -1;
        b = 1;
    } else if (mode == 5) {
        a = b = 2+pick(min(8,cap));
    } else {
        a = b = -1;
    }
    rotations = b == 0;
    if (a < 0) cap = 2+pick(cap);

    for (int i = 1; i <= n+1; ++i) {
        lenA[i] = packetLength(i,a,cap);
        lenB[i] = packetLength(i,b,cap);
        int end = i+lenA[i];
        int hi = n+1;
        for (int k = i; k < end; ++k) {
            int x = path[k];
            hi = min(hi,highPos[x]-k+end);
            for (int y : (backwards ? pred[x] : succ[x]))
                if (position[y] >= end) hi = min(hi,position[y]);
        }
        upper[i] = hi;

        int lo = 1;
        for (int k = i; k < i+lenB[i]; ++k) {
            int x = path[k];
            lo = max(lo,lowPos[x]-k+i);
            for (int y : (backwards ? succ[x] : pred[x]))
                if (position[y] < i) lo = max(lo,position[y]+1);
        }
        lower[i] = lo;
    }
}

/**
 * 最长路的区间边把 A M B 重新组装成 B M A。
 * 扫描时维护中间链的双向可平移距离，所有窗口检查均为常数时间。
 */
bool solvePackets(Plan& result) {
    double dp[N];
    int from[N], split[N];
    fill(dp,dp+n+3,NEG);
    dp[1] = 0;

    for (int i = 1; i <= n+1; ++i) {
        if (dp[i] > dp[i+1]) {
            dp[i+1] = dp[i];
            from[i+1] = i;
            split[i+1] = 0;
        }
        int a = lenA[i], mid = i+a;
        if (!a || mid > n) continue;
        int limit = min(upper[i],rotations ? n+1 : n);
        if (mid >= limit) continue;
        int u = path[i-1], x = path[i], y = path[mid-1], f = path[mid];
        i64 ao = prefixOut[mid]-prefixOut[i];
        i64 ap = prefixPay[mid]-prefixPay[i];
        double base = dp[i]-weight[u][x]-weight[y][f];
        if (rotations) base += weight[u][f];

        int leftSlack = n, rightSlack = n;
        for (int j = mid+1; j <= limit; ++j) {
            int h = path[j-1];
            leftSlack = min(leftSlack,j-1-lowPos[h]);
            rightSlack = min(rightSlack,highPos[h]-(j-1));
            int b = lenB[j], end = j+b;
            if (rotations && leftSlack < a) break;
            if (end > upper[i] || lower[j] > i ||
                a-b > leftSlack || b-a > rightSlack) continue;

            int w = path[end];
            double value = base+weight[h][x]+weight[y][w];
            if (b) {
                int z = path[j], e = path[end-1];
                value += weight[u][z]+weight[e][f]
                       - weight[h][z]-weight[e][w];
            } else {
                value -= weight[h][w];
            }

            i64 mo = prefixOut[j]-prefixOut[mid];
            i64 mp = prefixPay[j]-prefixPay[mid];
            i64 bo = prefixOut[end]-prefixOut[j];
            i64 bp = prefixPay[end]-prefixPay[j];
            i64 delta = (mo+bo)*ap-(mp+bp)*ao+bo*mp-bp*mo;
            value -= expense*double(delta);
            if (value > dp[end+1]+1e-10) {
                dp[end+1] = value;
                from[end+1] = i;
                split[end+1] = j;
            }
        }
    }

    int assembled[N];
    copy_n(path+1,n,assembled+1);
    for (int k = n+2; k > 1;) {
        int i = from[k], j = split[k];
        if (j) {
            int t = i;
            for (int p = j; p < k-1; ++p) assembled[t++] = path[p];
            for (int p = i+lenA[i]; p < j; ++p) assembled[t++] = path[p];
            for (int p = i; p < i+lenA[i]; ++p) assembled[t++] = path[p];
        }
        k = i;
    }
    for (int i = 1; i <= n; ++i)
        result.v[backwards ? n+1-i : i] = assembled[i];
    evaluate(result);
    return true;
}

enum Graph { LATTICE, CROSS, PACKETS };

/** 在同一完整构造图上指定连接权重及费用斜率。 */
bool decode(Graph graph, double multiplier, bool costOnly, Plan& result) {
    weight = costOnly ? emptyReward : reward[backwards];
    expense = costOnly ? 1.0 : multiplier*scaleValue/budget;
    ++version;
    work = 0;
    interrupted = false;
    if (graph == PACKETS) return solvePackets(result);
    if (graph == CROSS) {
        solveCross(N+1,1,0);
        return !interrupted && recover(crossGrid,N+1,result);
    }
    solveLattice(stride,1,0);
    return !interrupted && recover(lattice,stride,result);
}

/** 计算当前连接权重下整条路径的加性收益。 */
double linearGain(const Plan& s) {
    double z = 0;
    for (int i = 2; i <= n; ++i)
        z += reward[0][s.v[i-1]][s.v[i]];
    return z;
}

/**
 * 用相邻两条完整路径的割线更新预算影子价格。
 * 图结构保持不变，必要时直接求该图内的最小费用路径。
 */
bool generate(const Plan& a, const Plan& b, Graph graph,
              int mode, bool costOnly, double multiplier, Plan& result) {
    orient(a,b,pick(2));
    if (graph == LATTICE) {
        int span = 1;
        int kind = pick(100);
        if (kind < 28) span = 2+pick(4);
        else if (kind < 57) span = 2+pick(max(1,n/(9+pick(38))));
        makeFragments(span);
        int w = 4+pick(3);
        if (m <= 60 && pick(2)) w = 6+pick(3);
        if (m <= 24 && !pick(3)) w = 8+pick(2);
        if (m > 230 && pick(3)) w = 4+pick(2);
        if (!prepareLattice(w,mode%4)) return false;
    } else if (graph == PACKETS) {
        preparePackets(mode);
    }

    if (!decode(graph,multiplier,costOnly,result)) return false;
    remember(result);
    if (costOnly) return true;

    if (a.cost <= budget) {
        if (result.cost > budget)
            pressure = min(1e7,pressure*1.105+0.025);
        else if (result.cost < 0.996*budget)
            pressure = max(1.0,pressure*0.965);
        else
            pressure = max(1.0,pressure*0.996);
    }

    if (result.cost <= budget || expired()) return true;
    if (a.cost > budget) return true;
    double original = linearGain(a);
    double slope = multiplier;
    Plan expensive = result;

    for (int pass = 0; pass < 2 && !expired(); ++pass) {
        double gain = linearGain(expensive)-original;
        double secant = gain*budget/
                        (scaleValue*max(1.0,double(expensive.cost-a.cost)));
        slope = min(1e10,max(slope*1.28,secant*1.012));
        Plan other;
        if (!decode(graph,slope,false,other)) break;
        remember(other);
        if (better(other,result)) result = other;
        if (other.cost <= budget) break;
        expensive = other;
    }
    if (result.cost > budget && !expired()) {
        Plan cheap;
        if (decode(graph,1.0,true,cheap)) {
            remember(cheap);
            if (better(cheap,result)) result = cheap;
        }
    }
    return true;
}

struct Charge {
    int u,v;
    double value;
};

vector<Charge> charges;
int charged[N][N];

/**
 * 对反复继承且机会成本较大的连接收取临时费用。
 * 新连接不足时扩大涉及的区域，促使多条活动轨道协调重建。
 */
void diversify(const Plan& s, int novel, int wave) {
    int amount = max(2,n/(16+pick(20)));
    if (novel < max(2,n/35)) amount += max(1,n/24);
    int left = 2, right = n;
    if (pick(2)) {
        int len = min(n-1,max(3,n/(2+pick(5))));
        left = 2+pick(n-len);
        right = left+len-1;
    }
    double unit = edgeUnit*(0.62+0.85*uniform());
    for (int j = 0; j < amount; ++j) {
        int selected = left;
        double best = NEG;
        int draws = 2+pick(5);
        for (int k = 0; k < draws; ++k) {
            int i = left+pick(right-left+1);
            int u = s.v[i-1], v = s.v[i];
            double gap = potential[1][u]+potential[0][v]
                       - synergy[u][v]+0.002*scaleValue*risk[u][v];
            double value = gap+edgeUnit*(0.45*uniform()
                         +0.55*support[u][v]/max(1,poolSize)
                         -1.5*charged[u][v]);
            if (value > best) {
                best = value;
                selected = i;
            }
        }
        int u = s.v[selected-1], v = s.v[selected];
        if (charged[u][v] >= 2) continue;
        double tax = unit*(0.65+0.75*uniform())/(1+0.12*wave);
        reward[0][u][v] -= tax;
        reward[1][v][u] -= tax;
        ++charged[u][v];
        charges.push_back({u,v,tax});
    }
}

/** 撤销本轮构造的连接费用，恢复真实目标切线。 */
void restore() {
    for (const Charge& c : charges) {
        int u = c.u, v = c.v;
        reward[0][u][v] = reward[1][v][u] =
            synergy[u][v]-0.002*scaleValue*risk[u][v];
        charged[u][v] = 0;
    }
    charges.clear();
}

long long visits;
bool stopExact;

/** 小规模实例枚举合法拓扑前缀，并用剩余费用下界剪枝。 */
void enumerate(Plan& s, int t, unsigned used, i64 length,
               i64 paid, i64 remaining, i64 fixed) {
    if (stopExact) return;
    if (!(++visits&4095) && expired()) {
        stopExact = true;
        return;
    }
    if (paid+length*remaining+fixed > budget) return;
    if (t > n) {
        evaluate(s);
        remember(s);
        return;
    }
    for (int x = 1; x <= n; ++x)
        if (!(used&(1u<<x)) && latest[x] < t) return;

    for (int x = 1; x <= n; ++x) {
        if ((used&(1u<<x)) || earliest[x] > t) continue;
        bool ready = true;
        for (int y : pred[x])
            if (!(used&(1u<<y))) {
                ready = false;
                break;
            }
        if (!ready) continue;
        i64 own = i64(output[x])*outputPrice[x];
        s.v[t] = x;
        enumerate(s,t+1,used|(1u<<x),length+output[x],
                  paid+length*price[x]+own,remaining-price[x],fixed-own);
    }
}

/** 用双向密度构造及多种费用权重的束搜索建立首代精英。 */
void initialize() {
    for (int k = 0; k < 6; ++k) {
        if (k && expired()) break;
        admit(construct(k&1,1,k/2,1.0));
    }
    if (champion.cost > budget) {
        for (int k = 0; k < 4 && !expired(); ++k) {
            admit(construct(k&1,n > 300 ? 10 : 22,2,1.0+k));
            if (champion.cost <= budget) break;
        }
    }
    for (int k = 0; k < 8 && !expired(); ++k) {
        static constexpr double factors[] = {0.23,0.60,1.0,1.75};
        int w = k < 2 ? 1 : n > 350 ? 8 : n > 160 ? 15 : 24;
        admit(construct(k&1,w,3,factors[k/2]));
    }
    compact(POP);
    if (champion.cost <= budget) refresh(quality+champion.gain);
}

/** 交替选择短片段、可变长度片段及跨区域活动区间。 */
Graph chooseGraph(int& mode, bool costOnly, int step) {
    int q = pick(100);
    if (q < (costOnly ? 53 : 46)) {
        static constexpr int styles[] = {0,0,1,1,2,2,3,3,3};
        mode = styles[pick(9)];
        return LATTICE;
    }
    static constexpr int packets[] = {
        0,0,0,1,1,1,2,3,3,3,4,4,5,6,6
    };
    mode = packets[pick(15)];
    if (step == 0 && !pick(3)) mode = pick(2);
    return PACKETS;
}

/**
 * 每代从精英与供体直接构造全序。先解双排名图，再让活动片段
 * 跨过继承边界，按实际新增连接数控制后续构造的分歧程度。
 * 精英库只按真实目标竞争，所有路径选择均为确定性图优化。
 */
void search() {
    bool feasible = champion.cost <= budget;
    int stale = 0, epoch = 0;
    charges.reserve(4*n);

    while (!expired()) {
        ++generation;
        bool costOnly = champion.cost > budget;
        if (!(generation&15) && !costOnly) {
            double value = quality+champion.gain;
            if (abs(value-scaleValue) > max(1.0,0.003*scaleValue))
                refresh(value);
        }

        Plan a = parent();
        if (!costOnly && a.cost > budget) a = champion;
        Plan b = partner(a);
        if (!costOnly && b.cost > budget) b = champion;
        Plan current = a, best = a;

        bool fresh = pick(100) < (costOnly ? 20 : 5);
        bool startCross = !fresh && poolSize > 1 && pick(100) < 63;
        if (fresh) {
            int w = !pick(5) ? (n > 300 ? 5 : 12) : 1;
            int mode = costOnly ? (w > 1 ? 2 : pick(3)) : 3;
            Plan seed = construct(pick(2),w,mode,
                                  pressure*(0.22+1.75*uniform()),
                                  pick(4) ? &a : nullptr);
            if (seed.cost != INF) {
                current = seed;
                if (better(seed,best)) best = seed;
            }
        } else if (startCross && distanceOf(a,b) > 1) {
            Plan child;
            if (generate(a,b,CROSS,0,costOnly,pressure,child)) {
                current = child;
                if (better(child,best)) best = child;
            }
        }

        int waves = costOnly ? 0 : 1+pick(4);
        if (!costOnly && stale > 45) ++waves;
        if (!fresh && !startCross && !costOnly && !pick(4)) waves = 0;
        int rounds = costOnly ? 7+pick(7) : 4+pick(4)+waves*3;
        int nextWave = fresh ? 3 : pick(3);
        int wave = 0, unchanged = 0;
        int novel = novelty(current,a,b);

        for (int r = 0; r < rounds && !expired(); ++r) {
            if (wave < waves && r >= nextWave && current.cost <= budget) {
                diversify(current,novel,wave++);
                nextWave = r+2+pick(3);
            }
            bool minimize = champion.cost > budget ||
                            (current.cost > budget && r+3 >= rounds);
            int mode = 0;
            Graph graph = chooseGraph(mode,minimize,r);
            if (r > 1 && poolSize > 1 && !pick(12)) graph = CROSS;

            double factor = pressure;
            if (!charges.empty()) factor *= 0.9+0.36*uniform();
            if (current.cost > budget) factor = max(2.0,pressure*1.75);

            Plan child;
            if (!generate(current,b,graph,mode,minimize,factor,child))
                continue;
            if (better(child,best)) best = child;
            int changed = distanceOf(child,current);
            if (changed) {
                unchanged = 0;
                novel = novelty(child,a,b);
            } else {
                ++unchanged;
            }
            if (minimize) {
                if (better(child,current) || child.cost == current.cost)
                    current = child;
            } else if (!charges.empty() || better(child,current) ||
                       current.cost > budget) {
                current = child;
            }
            if (unchanged >= 2 && wave < waves) nextWave = r+1;
            if (unchanged >= 5 && wave == waves) break;
        }

        bool hadCharges = !charges.empty();
        restore();

        // 清除临时费用后，用另一个供体重新解码，保留协作产生的新边。
        if (hadCharges && !expired()) {
            Plan donorPlan = pick(2) ? a : b;
            int passes = 3+pick(4);
            for (int r = 0; r < passes && !expired(); ++r) {
                int mode = 0;
                Graph graph = chooseGraph(mode,false,r);
                if (r == 0 && novel > 2 && pick(2)) graph = CROSS;
                if (r == 1) {
                    graph = PACKETS;
                    mode = pick(2);
                }
                Plan child;
                if (!generate(current,donorPlan,graph,mode,
                              current.cost > budget,pressure,child))
                    continue;
                if (better(child,current)) current = child;
                if (better(child,best)) best = child;
            }
        }

        admit(best);
        if (current.cost <= budget || champion.cost > budget) admit(current);
        if (!feasible && champion.cost <= budget) {
            feasible = true;
            pressure = 1.0;
            compact(0);
            refresh(quality+champion.gain);
        }

        if (lastImprovement == generation) {
            stale = 0;
            admit(champion);
        } else {
            ++stale;
        }
        if (stale > 100 && poolSize > 5) {
            compact(3+pick(3));
            stale = 0;
            ++epoch;
            if (!(epoch&1) && !expired()) {
                Plan s = construct(pick(2),n > 300 ? 6 : 16,
                                   feasible ? 3 : 2,
                                   pressure*(0.25+1.45*uniform()));
                admit(s);
            }
        }
    }
}

/** 从启动时刻计时，搜索结束后只输出最佳任务排列。 */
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
        Plan path;
        enumerate(path,1,0,initialLength,0,sumPrice,fixed);
    } else {
        initialize();
        search();
    }

    for (int i = 1; i <= n; ++i)
        printf("%d%c",champion.v[i],i == n ? '\n' : ' ');
    return 0;
}

} // namespace assembly

/** 进入独立求解器命名空间。 */
int main() {
    return assembly::run();
}