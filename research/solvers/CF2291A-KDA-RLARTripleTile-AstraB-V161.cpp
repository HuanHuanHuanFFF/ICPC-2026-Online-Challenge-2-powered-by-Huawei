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
#define SEARCH_MS 4400
#endif

namespace relay {

using namespace std;
using i64 = long long;
using u64 = uint64_t;
using Clock = chrono::steady_clock;

constexpr int N = 505;
constexpr int BEAM = 24;
constexpr int POP = 14;
constexpr int NEAR = 32;
constexpr int MAX_LABEL = 270000;
constexpr double NEG = -1e90;
constexpr i64 INF = numeric_limits<i64>::max();

Clock::time_point startup;
int n, initialLength;
i64 budget;
int output[N], price[N], outputPrice[N], earliest[N], latest[N];
double quality, synergy[N][N], risk[N][N], profit[N][N];
double density[N], mass[N], loss[2][N][N], totalLoss[2][N];
double potential[2][N], scaleValue, unit, pressure = 1;
int neighbor[2][N][NEAR], neighborCount[2][N];
vector<int> pred[N], succ[N], topo;
vector<pair<int,int>> edges;
bitset<N> ancestors[N], descendants[N];
bool possible[N][N];

u64 randomState = 0xd1b54a32d192ed03ULL;
u64 fingerprint[N];

inline uint32_t random32() {
    randomState ^= randomState << 7;
    randomState ^= randomState >> 9;
    randomState ^= randomState << 8;
    return uint32_t(randomState >> 16);
}

inline int pick(int count) {
    return int((u64(random32())*unsigned(count)) >> 32);
}

inline double uniform() {
    return random32()*(1.0/4294967296.0);
}

inline bool expired() {
    return chrono::duration_cast<chrono::milliseconds>(
        Clock::now()-startup).count() >= SEARCH_MS;
}

struct Reader {
    char buffer[65536];
    int at = 0, size = 0;

    inline int next() {
        if (at == size) {
            size = int(fread(buffer,1,sizeof(buffer),stdin));
            at = 0;
            if (!size) return -1;
        }
        return buffer[at++];
    }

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
int poolSize, generation, lastImprovement;
int support[N][N];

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

inline bool better(const Plan& a, const Plan& b) {
    if (a.cost <= budget)
        return b.cost > budget || a.score > b.score+1e-13;
    return b.cost > budget &&
           (a.cost < b.cost ||
            (a.cost == b.cost && a.score > b.score+1e-13));
}

void remember(const Plan& a) {
    if (!better(a,champion)) return;
    for (int i = 1; i <= n; ++i) {
        int x = a.v[i];
        if (!x || a.pos[x] != i || earliest[x] > i || latest[x] < i)
            return;
    }
    for (auto [x,y] : edges)
        if (a.pos[x] >= a.pos[y]) return;
    champion = a;
    lastImprovement = generation;
}

int distanceOf(const Plan& a, const Plan& b) {
    int d = 0;
    for (int i = 2; i <= n; ++i)
        d += b.pos[a.v[i-1]]+1 != b.pos[a.v[i]];
    return d;
}

void supportPlan(const Plan& a, int delta) {
    for (int i = 2; i <= n; ++i)
        support[a.v[i-1]][a.v[i]] += delta;
}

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
    int slot;
    if (nearest >= 0 && minimum <= max(2,n/20)) {
        if (!better(a,pool[nearest])) return;
        slot = nearest;
    } else if (poolSize < POP) {
        slot = poolSize++;
        pool[slot] = a;
        supportPlan(a,1);
        return;
    } else {
        if (!better(a,pool[worst])) return;
        slot = worst;
    }
    supportPlan(pool[slot],-1);
    pool[slot] = a;
    supportPlan(a,1);
}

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

const Plan& parent() {
    if (!poolSize || pick(100) < 43) return champion;
    int k = pick(poolSize);
    for (int t = pick(5); t; --t) {
        int j = pick(poolSize);
        if (better(pool[j],pool[k])) k = j;
    }
    return pool[k];
}

const Plan& partner(const Plan& a) {
    if (!poolSize) return champion;
    int k = pick(poolSize), d = distanceOf(a,pool[k]);
    for (int t = 0; t < 5; ++t) {
        int j = pick(poolSize), e = distanceOf(a,pool[j]);
        if (e > d && (pick(3) || better(pool[j],pool[k]))) {
            k = j;
            d = e;
        }
    }
    return pool[k];
}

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
    int count = int(input.integer());
    edges.reserve(count);
    while (count--) {
        int x = int(input.integer()), y = int(input.integer());
        pred[y].push_back(x);
        succ[x].push_back(y);
        edges.emplace_back(x,y);
    }
    for (int i = 1; i <= n; ++i) {
        earliest[i] = int(input.integer());
        latest[i] = int(input.integer());
    }
}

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
        int count = 0;
        for (int y = 1; y <= n; ++y)
            if (ancestors[x][y]) times[count++] = earliest[y];
        sort(times,times+count);
        int t = 1;
        for (int j = 0; j < count; ++j) t = max(t,times[j])+1;
        earliest[x] = max(earliest[x],t);
    }
    for (int k = n-1; k >= 0; --k) {
        int x = topo[k], count = 0;
        for (int y = 1; y <= n; ++y)
            if (descendants[x][y]) times[count++] = latest[y];
        sort(times,times+count);
        int t = n;
        for (int j = count-1; j >= 0; --j) t = min(t,times[j])-1;
        latest[x] = min(latest[x],t);
    }
}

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
                double w = profit[x][y]-0.72*potential[d][j]
                         - unit*.26*abs(density[x]-density[y]);
                rank[count++] = {-w,j};
            }
            int amount = min(count,NEAR);
            partial_sort(rank,rank+amount,rank+count);
            neighborCount[d][i] = amount;
            for (int k = 0; k < amount; ++k)
                neighbor[d][i][k] = rank[k].second;
        }
    }
}

// Project cost densities onto the precedence order for seed priorities.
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
            double v = .86*projected+.14*raw;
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

// In either direction, reserve slots for all tasks up to the first tight deadline.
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
                   mode < 3 ? 2.5*uniform() : unit*.13*uniform();
    double urgent = mode < 3 ? .8 : unit*(.08+.32*uniform());
    double inherit = guide ? unit*(.17+.50*uniform()) : 0;
    double correction = .38+.57*uniform();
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

struct Memory {
    int item[6]{}, size = 0, cursor = 0;

        void insert(int x) {
        if (!x) return;
        for (int i = 0; i < size; ++i)
            if (item[i] == x) return;
        item[cursor] = x;
        cursor = (cursor+1)%6;
        size = min(6,size+1);
    }

        int sample() const {
        return size ? item[pick(size)] : 0;
    }
};

Memory learned[2][N], coupled[N];
double toll[N][N];
int tollCount[N][N];
vector<pair<int,int>> taxed;

int learn(const Plan& a, const Plan& b, const Plan& child) {
    int novel = 0;
    for (int i = 2; i <= n; ++i) {
        int x = child.v[i-1], y = child.v[i];
        if (a.pos[x]+1 == a.pos[y]) continue;
        int old = a.v[a.pos[y]-1];
        if (old) {
            coupled[x].insert(old);
            coupled[old].insert(x);
        }
        int dx = child.pos[x]-a.pos[x];
        int dy = child.pos[y]-a.pos[y];
        if (dx*dy > 0) {
            coupled[x].insert(y);
            coupled[y].insert(x);
        }
        if (b.pos[x]+1 == b.pos[y]) continue;
        ++novel;
        learned[0][x].insert(y);
        learned[1][y].insert(x);
    }
    return novel;
}

int path[N], pos[N], low[N], high[N];
int leftSlack[N], rightSlack[N];
i64 prefixO[N], prefixP[N];
double weakness[N], originalEdge[N];
bool backwards;
double rate;
bool onlyCost;

void orient(const Plan& a, const Plan& b, bool reverse) {
    backwards = reverse;
    path[0] = path[n+1] = 0;
    prefixO[0] = prefixP[0] = 0;
    double consensus = unit*(.025+.12*uniform())/max(1,poolSize);
    double disagreement = unit*.16*uniform();
    for (int i = 1; i <= n; ++i) {
        int x = path[i] = a.v[reverse ? n+1-i : i];
        pos[x] = i;
        low[x] = reverse ? n+1-latest[x] : earliest[x];
        high[x] = reverse ? n+1-earliest[x] : latest[x];
        leftSlack[i] = i-low[x];
        rightSlack[i] = high[x]-i;
        prefixO[i] = prefixO[i-1]+(reverse ? price[x] : output[x]);
        prefixP[i] = prefixP[i-1]+(reverse ? output[x] : price[x]);
    }
    weakness[0] = weakness[n] = 0;
    for (int i = 1; i < n; ++i) {
        int x = path[i], y = path[i+1];
        if (reverse) swap(x,y);
        weakness[i] = potential[1][x]+potential[0][y]-profit[x][y]
                    + toll[x][y]-consensus*support[x][y]
                    + (b.pos[x]+1 != b.pos[y] ? disagreement : 0);
    }
}

inline double edgeValue(int x, int y) {
    if (onlyCost) return 0;
    if (backwards) swap(x,y);
    return profit[x][y]-toll[x][y];
}

inline int weakCut(int l, int r, int draws) {
    int best = l+pick(r-l+1);
    while (--draws > 0) {
        int j = l+pick(r-l+1);
        if (weakness[j] > weakness[best]) best = j;
    }
    return best;
}

inline i64 relocation(int from, int target) {
    i64 o = prefixO[from]-prefixO[from-1];
    i64 p = prefixP[from]-prefixP[from-1];
    return (prefixO[target]-prefixO[from])*p
         - (prefixP[target]-prefixP[from])*o;
}

int companion(const Plan& b, int p) {
    int side = pick(2);
    if (!p) side = 1;
    if (p == n) side = 0;
    int x = path[p+side];
    int d = side^int(backwards);
    int kind = pick(100);
    if (kind < 15) {
        int y = b.v[b.pos[x]+(d ? -1 : 1)];
        if (y) return pos[y]-(side ? 0 : 1);
    }
    if (kind < 31) {
        int y = coupled[x].sample();
        if (y) return pos[y]-pick(2);
    }
    if (kind < 48) {
        int y = learned[d][x].sample();
        if (y) return pos[y]-(side ? 0 : 1);
    }

    int count = neighborCount[d][x];
    if (!count) return pick(n+1);
    int answer = p;
    double best = NEG;
    int trials = 3+pick(6);
    double costRate = pressure*scaleValue/budget;
    for (int k = 0; k < trials; ++k) {
        int idx = pick(count);
        if (pick(2)) idx = min(idx,pick(count));
        int y = neighbor[d][x][idx];
        int q = pos[y]-(side ? 0 : 1);
        if (q == p) continue;
        int u = side ? y : x, v = side ? x : y;
        int pu = pos[u], pv = pos[v];
        i64 first = relocation(pu,pv-1);
        i64 second = relocation(pv,pu);
        int targetU = pv-(pu < pv);
        int targetV = pu+(pu < pv);
        double a = costRate*double(first);
        double c = costRate*double(second);
        if (targetU < low[u] || targetU > high[u]) a += unit*.55;
        if (targetV < low[v] || targetV > high[v]) c += unit*.55;
        double penalty = clamp(min(a,c),-unit*.8,unit*1.5);
        int originalU = backwards ? v : u;
        int originalV = backwards ? u : v;
        double value = profit[originalU][originalV]
                     - toll[originalU][originalV]
                     - .68*potential[d][y]+.30*weakness[q]
                     - .49*penalty+unit*.20*uniform();
        if (value > best) {
            best = value;
            answer = q;
        }
    }
    return answer == p ? pick(n+1) : answer;
}

int cut[N], owner[N], m, width;
bool selected[N];
int head[N], tail[N], slackL[N], slackR[N];
i64 coordO[N], coordP[N];
bool useRelay, fullPeel;

void chooseCuts(const Plan& b, int style, int focus) {
    fill(selected,selected+n+1,false);
    int list[N], count = 0;
    auto add = [&](int p) {
        if (p >= 0 && p <= n && !selected[p]) {
            selected[p] = true;
            list[count++] = p;
        }
    };
    add(0);
    add(n);
    if (focus < 0 || focus > n) focus = weakCut(1,n-1,4);
    else if (backwards) focus = n-focus;
    add(focus);

    int target;
    if (style == 0) target = 15+pick(10);
    else if (style == 1) target = 24+pick(15);
    else if (style == 2) target = 17+pick(15);
    else if (style == 3) target = 27+pick(18);
    else if (style == 4) target = 65+pick(85);
    else target = n+1;
    target = min(n+1,target);

    if (target == n+1) {
        for (int i = 0; i <= n; ++i) add(i);
    } else if (style == 2 || style == 3) {
        int regions = style == 2 ? 1 : 2+pick(3);
        int length = max(3,(target-3)/regions);
        for (int t = 0; t < regions; ++t) {
            int center = t ? companion(b,focus) : focus;
            int start = clamp(center-pick(length),0,n-length+1);
            for (int i = 0; i < length; ++i) add(start+i);
        }
    }

    int trials = 0;
    while (count < target && trials++ < 5*target) {
        int p;
        if (trials == 1) p = focus;
        else if (pick(100) < 43) p = list[pick(count)];
        else p = weakCut(0,n,1+pick(5));
        int q = pick(6) ? companion(b,p) : pick(n+1);
        add(p);
        add(q);
        if (pick(100) < 56) {
            int d = pick(2) ? 1 : -1;
            add(p+d);
            add(q+(pick(2) ? d : -d));
            if (!pick(4)) {
                add(p-d);
                add(q-d);
            }
        }
        if (p != q && !pick(3)) {
            int i = min(p,q), j = max(p,q);
            int x = path[j];
            const auto& before = backwards ? succ[x] : pred[x];
            if (!before.empty()) {
                int y = before[pick(int(before.size()))];
                if (pos[y] > i) {
                    add(pos[y]-1);
                    add(pos[y]);
                }
            }
            x = path[i+1];
            const auto& after = backwards ? pred[x] : succ[x];
            if (!after.empty()) {
                int y = after[pick(int(after.size()))];
                if (pos[y] <= j) {
                    add(pos[y]-1);
                    add(pos[y]);
                }
            }
        }
    }
    if (count < target) {
        int start = pick(n+1);
        for (int i = 0; i <= n && count < target; ++i)
            add((start+i)%(n+1));
    }

    m = -1;
    for (int i = 0; i <= n; ++i)
        if (selected[i]) cut[++m] = i;

    width = m <= 49 ? m : 9+pick(8);
    if (m > 180) width = 7+pick(6);
    useRelay = m <= 31 && pick(100) < 66;
    fullPeel = m <= 32 || (m <= 49 && !pick(3));
}

struct Bounds {
    int16_t fence, left, right, deadline;
};

Bounds bounds[N][N];
double linkValue[N][N];

// An unfilled gap cannot cross its first external successor.
void prepareBounds() {
    for (int i = 0; i <= m; ++i) {
        tail[i] = path[cut[i]];
        head[i] = path[cut[i]+1];
        coordO[i] = prefixO[cut[i]];
        coordP[i] = prefixP[cut[i]];
        if (i == m) continue;
        slackL[i] = slackR[i] = n;
        for (int t = cut[i]+1; t <= cut[i+1]; ++t) {
            owner[path[t]] = i;
            slackL[i] = min(slackL[i],leftSlack[t]);
            slackR[i] = min(slackR[i],rightSlack[t]);
        }
    }
    int nearest[N];
    fill(nearest,nearest+m,m);
    for (int j = m; j >= 1; --j) {
        if (j < m) {
            for (int t = cut[j]+1; t <= cut[j+1]; ++t) {
                int y = path[t];
                for (int x : (backwards ? succ[y] : pred[y])) {
                    int i = owner[x];
                    if (i != j) nearest[i] = j;
                }
            }
        }
        int fence = m, l = n, r = n, deadline = n;
        for (int i = j-1; i >= max(0,j-width); --i) {
            fence = min(fence,nearest[i]);
            l = min(l,slackL[i]);
            r = min(r,slackR[i]);
            deadline = min(deadline,cut[i]+slackR[i]);
            bounds[i][j] = {int16_t(fence),int16_t(l),
                            int16_t(r),int16_t(deadline)};
        }
    }
}

void prepareLinks() {
    for (int j = 0; j <= m; ++j)
        originalEdge[j] = edgeValue(tail[j],head[j]);
    for (int i = 0; i <= m; ++i) {
        int l = max(0,i-3*width), r = min(m,i+3*width);
        for (int j = l; j <= r; ++j)
            linkValue[i][j] =
                edgeValue(tail[i],head[j])-originalEdge[j];
    }
}

// 核心构造图的已执行集合为 [0,i) 并 [j,k)。
// 缺口 [i,j) 可以逐项归还、从尾部剥离或移交给下一个缺口。
// 同一缺口允许多次交织，跨区间重接能够连续传递费用和尾端。

struct Label {
    double value;
    int previous;
    unsigned parts;
};

Label labels[MAX_LABEL];
int offset[N][N], prefixBase[N], labelCount;

bool allocateGraph() {
    labelCount = 0;
    for (int k = 0; k <= m; ++k) {
        int l = max(0,k-width);
        prefixBase[k] = labelCount-l;
        labelCount += k-l+1;
        for (int i = l; i+1 < k; ++i) {
            offset[k][i] = labelCount-3*(i+1);
            labelCount += 3*(k-i-1);
        }
    }
    return labelCount <= MAX_LABEL;
}

inline unsigned encode(int l, int r, int extra = 0) {
    return unsigned(l)|(unsigned(r)<<9)|(unsigned(extra)<<18);
}

inline int lastOf(int id) {
    return int((labels[id].parts>>9)&511u);
}

inline void relax(int id, double value, int previous, unsigned parts) {
    if (value > labels[id].value+1e-10)
        labels[id] = {value,previous,parts};
}

inline void transfer(int id, int i, int last, double value,
                     int previous, unsigned parts) {
    Label& old = labels[id];
    if (old.value < NEG/2 ||
        value+linkValue[last][i] >
        old.value+linkValue[lastOf(id)][i]+1e-10)
        old = {value,previous,parts};
}

inline double enter(int id, int i, int k, int next, int& previous) {
    double best = labels[id].value+linkValue[i][next];
    previous = id;
    double v = labels[id+1].value+linkValue[k][next];
    if (v > best) {
        best = v;
        previous = id+1;
    }
    if (labels[id+2].value > NEG/2) {
        v = labels[id+2].value+linkValue[lastOf(id+2)][next];
        if (v > best) {
            best = v;
            previous = id+2;
        }
    }
    return best;
}

inline void peel(int id, int i, int j, int k, i64 taken) {
    int start = i+1;
    int finish = j-1;
    if (start > finish) return;
    for (int h = start; h <= finish; ++h) {
        if (!fullPeel && k-j > 1 && h != start && h != finish)
            continue;
        const Bounds& rest = bounds[i][h];
        if (rest.fence < j) continue;
        if (cut[i]+cut[k]-cut[h] > rest.deadline) continue;
        int shift = cut[k]-cut[j]-cut[h]+cut[i];
        const Bounds& part = bounds[h][j];
        if (shift < -part.left || shift > part.right) continue;
        int previous;
        double value = enter(id,i,k,h,previous);
        value -= rate*double(taken-coordO[h])
                    *double(coordP[j]-coordP[h]);
        int dest = offset[k][i]+3*h+2;
        transfer(dest,i,j,value,previous,encode(h,j));
    }
}

inline void relayGap(int id, int i, int j, int k, i64 taken) {
    const Bounds& gap = bounds[i][j];
    int limit = min({m-1,k+width-1,int(gap.fence)-1});
    int shift = cut[k]-cut[j];
    if (shift >= gap.right) return;
    for (int r = k+1; r <= limit; ++r) {
        int len = cut[r+1]-cut[r];
        if (shift+len > gap.right) continue;
        if (cut[j]-cut[i]+cut[r]-cut[k] > slackL[r]) continue;
        const Bounds& nextGap = bounds[k][r];
        if (nextGap.fence <= r ||
            cut[k]+len > nextGap.deadline) continue;

        int previous;
        double value = enter(id,i,k,r,previous)+linkValue[r+1][i];
        i64 out = coordO[r+1]-coordO[r];
        i64 delta = (taken-coordO[r])*(coordP[r+1]-coordP[r])
                  + (coordO[k]-coordO[j]+out)*(coordP[j]-coordP[i]);
        value -= rate*double(delta);
        int dest = offset[r+1][k]+3*r+2;
        transfer(dest,k,j,value,previous,encode(i,j,r+1));
    }
}

bool solveGraph(Plan& answer) {
    prepareLinks();
    for (int z = 0; z < labelCount; ++z)
        labels[z] = {NEG,-1,0};
    labels[0].value = 0;

    int finalId = -1;
    for (int k = 0; k <= m; ++k) {
        if (!(k&7) && expired()) return false;
        int first = max(0,k-width);
        for (int i = first; i+1 < k; ++i) {
            for (int j = k-1; j > i; --j) {
                int id = offset[k][i]+3*j;
                if (max({labels[id].value,labels[id+1].value,
                         labels[id+2].value}) < NEG/2) continue;
                const Bounds& gap = bounds[i][j];
                int advance = cut[k]-cut[j];
                if (cut[i]+advance > gap.deadline) continue;

                i64 taken = coordO[i]+coordO[k]-coordO[j];
                int previous;
                double value = enter(id,i,k,i,previous);
                value -= rate*double(coordO[k]-coordO[j])
                            *double(coordP[i+1]-coordP[i]);
                int dest = i+1 == j ? prefixBase[k]+j
                                    : offset[k][i+1]+3*j;
                relax(dest,value,previous,encode(i,i+1));

                if (k < m && k-i < width && gap.fence > k &&
                    cut[j]-cut[i] <= slackL[k] &&
                    cut[i]+cut[k+1]-cut[j] <= gap.deadline) {
                    value = enter(id,i,k,k,previous);
                    value += rate*double(coordO[j]-coordO[i])
                                *double(coordP[k+1]-coordP[k]);
                    dest = offset[k+1][i]+3*j+1;
                    relax(dest,value,previous,encode(k,k+1));
                }
                if (j > i+1) peel(id,i,j,k,taken);
                if (useRelay && k+1 < m)
                    relayGap(id,i,j,k,taken);
            }
        }

        if (k == m) {
            for (int t = first; t <= k; ++t) {
                int id = prefixBase[k]+t;
                if (finalId < 0 || labels[id].value > labels[finalId].value)
                    finalId = id;
            }
            break;
        }

        int limit = min(m-1,k+width-1);
        for (int j = k; j <= limit; ++j) {
            if (j > k) {
                const Bounds& gap = bounds[k][j];
                if (gap.fence <= j || cut[j]-cut[k] > slackL[j] ||
                    cut[k]+cut[j+1]-cut[j] > gap.deadline) continue;
            }

            int previous = -1;
            double best = NEG;
            for (int t = first; t <= k; ++t) {
                int id = prefixBase[k]+t;
                double value = labels[id].value+linkValue[t][j];
                if (value > best) {
                    best = value;
                    previous = id;
                }
            }
            if (previous < 0 || best < NEG/2) continue;
            best += rate*double(coordO[j]-coordO[k])
                        *double(coordP[j+1]-coordP[j]);
            int dest = j == k ? prefixBase[k+1]+k+1
                              : offset[j+1][k]+3*j+1;
            relax(dest,best,previous,encode(j,j+1));
        }
    }

    if (finalId < 0 || labels[finalId].value < NEG/2) return false;
    int write = n;
    for (int id = finalId; id > 0; id = labels[id].previous) {
        unsigned code = labels[id].parts;
        int l = int(code&511u), r = int((code>>9)&511u);
        int extra = int(code>>18);
        if (l >= r || r > m || extra > m) return false;
        for (int p = cut[r]; p > cut[l]; --p) {
            if (write < 1) return false;
            answer.v[backwards ? n+1-write : write] = path[p];
            --write;
        }
        if (extra) {
            for (int p = cut[extra]; p > cut[extra-1]; --p) {
                if (write < 1) return false;
                answer.v[backwards ? n+1-write : write] = path[p];
                --write;
            }
        }
    }
    if (write) return false;
    evaluate(answer);
    return true;
}

int packetA, packetB;
int upper[N], lower[N], stopAt[N];

void preparePackets() {
    int cap = max(2,min(25,n/5));
    int mode = pick(100);
    packetA = mode < 55 ? 1 : 1+pick(cap);
    packetB = mode < 29 || (mode >= 55 && mode < 75)
            ? 0 : mode < 87 ? packetA : 1+pick(cap);
    int a = packetA, b = packetB;
    for (int i = 0; i <= n; ++i) {
        upper[i] = n;
        lower[i] = 0;
        if (i+a <= n) {
            for (int k = i+1; k <= i+a; ++k) {
                int x = path[k];
                upper[i] = min(upper[i],i+a+rightSlack[k]);
                for (int y : (backwards ? pred[x] : succ[x]))
                    if (pos[y] > i+a)
                        upper[i] = min(upper[i],pos[y]-1);
            }
        }
        if (i+b <= n) {
            for (int k = i+1; k <= i+b; ++k) {
                int x = path[k];
                lower[i] = max(lower[i],i-leftSlack[k]);
                for (int y : (backwards ? succ[x] : pred[x]))
                    if (pos[y] <= i)
                        lower[i] = max(lower[i],pos[y]);
            }
        }
    }
    stopAt[n] = n;
    for (int i = n-1; i >= 0; --i) {
        int shift = b-a;
        stopAt[i] = shift < -leftSlack[i+1] ||
                    shift > rightSlack[i+1] ? i : stopAt[i+1];
    }
}

bool solvePackets(Plan& answer) {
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
        int mid = i+a;
        if (mid >= n) continue;
        int limit = min({n-b,upper[i]-b,stopAt[mid]});
        if (limit <= mid) continue;
        double base = dp[i]-edgeValue(path[i],path[i+1])
                           -edgeValue(path[mid],path[mid+1]);
        if (!b) base += edgeValue(path[i],path[mid+1]);
        for (int j = mid+1; j <= limit; ++j) {
            if (lower[j] > i) continue;
            int end = j+b;
            double value = base+edgeValue(path[j],path[i+1])
                               +edgeValue(path[mid],path[end+1])
                               -edgeValue(path[j],path[j+1]);
            if (b) {
                value += edgeValue(path[i],path[j+1])
                       + edgeValue(path[end],path[mid+1])
                       - edgeValue(path[end],path[end+1]);
            }
            i64 delta = (prefixO[end]-prefixO[mid])*
                        (prefixP[j]-prefixP[i])
                      - (prefixP[end]-prefixP[mid])*
                        (prefixO[j]-prefixO[i]);
            value -= rate*double(delta);
            if (value > dp[end+1]+1e-10) {
                dp[end+1] = value;
                from[end+1] = i;
            }
        }
    }

    int assembled[N];
    copy_n(path+1,n,assembled+1);
    for (int k = n+1; k > 0;) {
        int i = from[k];
        if (i+1 != k) {
            int end = k-1, j = end-b, write = i+1;
            for (int t = j+1; t <= end; ++t) assembled[write++] = path[t];
            for (int t = i+a+1; t <= j; ++t) assembled[write++] = path[t];
            for (int t = i+1; t <= i+a; ++t) assembled[write++] = path[t];
        }
        k = i;
    }
    for (int i = 1; i <= n; ++i)
        answer.v[backwards ? n+1-i : i] = assembled[i];
    evaluate(answer);
    return true;
}

int extent, reach[N][N], farthest[N][N];

// Bounds for swapping adjacent intervals A=(a,b] and B=(b,c].
// For each split b, track only constraints crossing the split.
// reach[a][b] is the largest permissible c imposed by A.
// farthest[a][b] is the largest permissible c imposed by B.
void prepareChains(){
    int next[N],last[N]{};
    fill(next+1,next+n+1,n);
    for(int b=n;b>=1;--b) {
        int end=n;
        for(int a=b-1;a>=max(0,b-extent+1);--a) {
            end=min({end,b+rightSlack[a+1],next[path[a+1]]});
            reach[a][b]=end;
        }
        for(int x:(backwards?succ[path[b]]:pred[path[b]])) next[x]=b-1;
    }
    for(int b=1;b<n;++b){
        for(int y:(backwards?pred[path[b]]:succ[path[b]])) last[y]=b;
        int c=b;
        for(int a=max(0,b-extent+1);a<b;++a){
            while(c<min(n,b+extent-1)&&last[path[c+1]]<=a&&leftSlack[c+1]>=b-a) ++c;
            farthest[a][b]=c;
        }
    }
}

struct State {
    double value;
    int16_t a,t,c,b;
};
State table[N][N];
int firstTail[N];

// A prefix is identified by its length and actual last position t.
// A tile is a singleton, BA or CBA. Touching tiles share an optimized
// join. Bounded CBA expansion reuses the best entry for the BA split.
bool solveChains(Plan& answer) {
    for(int a=0;a<=n;++a) {
        firstTail[a]=a;
        originalEdge[a]=edgeValue(path[a],path[a+1]);
        for(int t=max(0,a-extent+1);t<=a;++t) table[a][t].value=NEG;
    }
    // Keep all rotation choices in the cost-only fallback.
    int capC=onlyCost?0:min(extent,32);
    table[0][0].value=0;
    for(int a=0;a<n;++a) {
        if(!(a&31)&&expired()) return false;
        for(int b=a;b<=min(n-1,a+extent-1);++b){
            int end=b==a?a+1:min({reach[a][b],farthest[a][b],a+extent});
            int end3=(b>a+1 && b<a+capC)
                    ? min(farthest[a][b],a+capC) : b;
            if(end<=b && end3<=b) continue;
            double best=NEG;
            int prev=-1;
            for(int t=firstTail[a];t<=a;++t){
                double value=table[a][t].value+edgeValue(path[t],path[b+1]);
                if(value>best) best=value,prev=t;
            }
            best-=originalEdge[b];
            if(b==a) {
                table[a+1][a+1]={best,int16_t(a),int16_t(prev),0,0};
                continue;
            }
            // Charge an old edge once, when its head is emitted.
            // The cost increase is O(B)*P(A) - O(A)*P(B).
            best-=originalEdge[a];
            double u=rate*(prefixP[b]-prefixP[a]);
            double v=rate*(prefixO[b]-prefixO[a]);
            for(int c=b+1;c<=end;++c){
                double value=best+edgeValue(path[c],path[a+1])
                    -u*(prefixO[c]-prefixO[b])+v*(prefixP[c]-prefixP[b]);
                State& s=table[c][b];
                if(value>s.value+1e-10) {
                    s={value,int16_t(a),int16_t(prev),0,0};
                    firstTail[c]=min(firstTail[c],b);
                }
            }
            if(end3<=b) continue;
            // Here b is the split before C. The A/B split is h.
            // A moves right by d-h, C left by b-a, B by d-b-h+a.
            // The same entry winner works for every (h,d).
            int l=n,r=n;
            // Gate the two fixed links for this split against advancing
            // one task. Lost prefixes can still lead to better completions.
            double in=best+edgeValue(path[b],path[a+1]);
            if(in+.35*unit<table[a+1][a+1].value)continue;
            // The cross term is O(h,d] P(a,b] - P(h,d] O(a,b].
            // Here u and v already contain the price and the (a,b] sums.
            for(int h=b-1;h>a;--h){
                l=min(l,leftSlack[h+1]);
                r=min(r,rightSlack[h+1]);
                int lo=b+max(1,h-a-l);
                int hi=min({end3,reach[a][h],b+h-a+r});
                double start=in-originalEdge[h];
                for(int d=lo;d<=hi;++d){
                    double z=start+edgeValue(path[d],path[h+1])
                        -u*(prefixO[d]-prefixO[h])+v*(prefixP[d]-prefixP[h]);
                    State& s=table[d][h];
                    if(z>s.value+1e-10){
                        s={z,int16_t(a),int16_t(prev),int16_t(b),int16_t(h)};
                        firstTail[d]=min(firstTail[d],h);
                    }
                }
            }
        }
    }
    int t=n;
    for(int j=firstTail[n];j<n;++j) if(table[n][j].value>table[n][t].value+1e-10) t=j;

    for(int c=n;c>0;){
        State s=table[c][t];
        int a=s.a,w=a;
        auto emit=[&](int x,int y){
            for(int j=x+1;j<=y;++j){
                ++w;
                answer.v[backwards?n+1-w:w]=path[j];
            }
        };
        if(s.c){
            emit(s.c,c);emit(s.b,s.c);emit(a,s.b);
        } else if(t<c){
            emit(t,c);emit(a,t);
        } else emit(a,c);
        t=s.t;
        c=a;
    }
    evaluate(answer);

    return true;
}

bool chains;
bool decode(bool packets, double factor, bool cheap, Plan& result) {
    onlyCost = cheap;
    rate = cheap ? 1.0 : factor*scaleValue/budget;
    if (chains) return solveChains(result);
    return packets ? solvePackets(result) : solveGraph(result);
}

double linearGain(const Plan& a) {
    double value = 0;
    for (int i = 2; i <= n; ++i) {
        int x = a.v[i-1], y = a.v[i];
        value += profit[x][y]-toll[x][y];
    }
    return value;
}

// Reprice the same graph on overspend. Fall back to minimizing cost.
bool assemble(const Plan& a, const Plan& b, int style, int focus,
              bool cheap, Plan& child) {
    orient(a,b,pick(2));
    // Values above the original style range specify the tile span.
    chains = style >= 7;
    bool packets = style == 6;
    if (chains) {
        extent = style;
        prepareChains();
    } else if (packets) {
        preparePackets();
    } else {
        chooseCuts(b,style,focus);
        prepareBounds();
        if (!allocateGraph()) return false;
    }

    double multiplier = pressure;
    if (a.cost > budget && !cheap) multiplier = max(2.0,pressure*2);
    if (!decode(packets,multiplier,cheap,child)) return false;
    remember(child);
    if (cheap) return true;

    if (a.cost <= budget) {
        if (child.cost > budget)
            pressure = min(1e7,pressure*1.095+.025);
        else if (child.cost < .996*budget)
            pressure = max(1.0,pressure*.968);
        else
            pressure = max(1.0,pressure*.997);
    }
    if (child.cost <= budget || a.cost > budget) return true;

    double original = linearGain(a);
    Plan expensive = child;
    for (int pass = 0; pass < 2 && !expired(); ++pass) {
        double slope = (linearGain(expensive)-original)*budget/
                       (scaleValue*max(1.0,double(expensive.cost-a.cost)));
        multiplier = min(1e10,max(multiplier*1.24,slope*1.008));
        Plan other;
        if (!decode(packets,multiplier,false,other)) break;
        remember(other);
        if (better(other,child)) child = other;
        if (other.cost <= budget) break;
        expensive = other;
    }
    if (child.cost > budget && !expired()) {
        Plan other;
        if (decode(packets,1,true,other)) {
            remember(other);
            if (better(other,child)) child = other;
        }
    }
    return true;
}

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

inline int taskAt(const Plan& a, int i) {
    return a.v[reverseCross ? n+1-i : i];
}

inline int rankOf(const Plan& a, int x) {
    return reverseCross ? n+1-a.pos[x] : a.pos[x];
}

inline double crossReward(int x, int y) {
    if (crossCost) return 0;
    return reverseCross ? profit[y][x] : profit[x][y];
}

// A pair of parent cursors represents the union of two topological prefixes.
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
    int position = reverseCross ? n+1-t : t;
    if (reverseCross ? min(position-earliest[x],position-earliest[y]) < 0
                     : max(position-latest[x],position-latest[y]) > 0)
        return;

    for (int d = 0; d < 2; ++d) {
        if (d && x == y) break;
        int z = d ? y : x;
        if (position < earliest[z] || position > latest[z]) continue;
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
            solveCross(next,t+1,out+(reverseCross ? price[z] : output[z]));
            if (interrupted) return;
            const CrossCell& child = grid[next];
            int u = taskAt(*leftParent,a), v = taskAt(*rightParent,b);
            best = max(child.value[0]+crossReward(z,u),
                       child.value[1]+crossReward(z,v));
            if (best < NEG/2) continue;
        }
        cell.value[d] = best-crossRate*double(out)*
                            (reverseCross ? output[z] : price[z]);
        cell.next[d] = next;
    }
}

bool combine(const Plan& a, const Plan& b, bool cheap, Plan& result) {
    leftParent = &a;
    rightParent = &b;
    reverseCross = pick(2);
    crossCost = cheap;
    crossRate = cheap ? 1.0 : pressure*scaleValue/budget;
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
        result.v[reverseCross ? n+1-t : t] = previous;
        id = c.next[d];
    }
    evaluate(result);
    remember(result);
    return true;
}

int charge(const Plan& a, double strength, int focus) {
    int l = 1, r = n-1;
    if (focus > 0 && focus < n && pick(2)) {
        int radius = 4+pick(max(2,n/8));
        l = max(1,focus-radius);
        r = min(n-1,focus+radius);
    }
    double best = NEG;
    int chosen = l;
    int draws = 3+pick(8);
    for (int k = 0; k < draws; ++k) {
        int i = l+pick(r-l+1);
        int x = a.v[i], y = a.v[i+1];
        double gap = potential[1][x]+potential[0][y]-profit[x][y];
        double inversion = max(0.0,density[y]-density[x]);
        double value = (gap+unit*(.12+.34*uniform()+.28*inversion
                         +.17*support[x][y]/max(1,poolSize)))
                       /(1+.90*tollCount[x][y]);
        if (earliest[x] == latest[x] && earliest[y] == latest[y])
            value -= unit;
        if (value > best) {
            best = value;
            chosen = i;
        }
    }
    int x = a.v[chosen], y = a.v[chosen+1];
    if (!tollCount[x][y]) taxed.emplace_back(x,y);
    ++tollCount[x][y];
    toll[x][y] += unit*strength*(.78+.50*uniform());
    return chosen;
}

void clearCharges() {
    for (auto [x,y] : taxed) {
        toll[x][y] = 0;
        tollCount[x][y] = 0;
    }
    taxed.clear();
}

int chooseStyle(int novel, int step, bool cheap) {
    int x = pick(100);
    if (cheap) {
        if (x < 24) return 6;
        if (x < 40) return 0;
        if (x < 58) return 1;
        if (x < 72) return 2;
        if (x < 85) return 3;
        return x < 94 ? 4 : 5;
    }
    if (!step && x < 28) return pick(2) ? 5 : 6;
    if (novel < 2 && x < 17) return pick(2) ? 2 : 3;
    if (x < 31) return 0;
    if (x < 48) return 1;
    if (x < 64) return 2;
    if (x < 79) return 3;
    if (x < 86) return 4;
    if (x < 90) return 5;
    return 6;
}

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

void search() {
    bool feasible = champion.cost <= budget;
    int stale = 0;
    // Separate random draws for DP passes and the main population search.
    u64 polishRNG=0xd1b54a32d192ed03ULL^0x971593c29ce4ff24ULL;
    taxed.reserve(3*n);
    while (!expired()) {
        ++generation;
        // Every decoder updates the champion immediately. Snapshot before the generation.
        Plan initial=champion;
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
        bool fresh = pick(100) < (minimize ? 21 : 4);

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
        } else if (poolSize > 1 && distanceOf(a,b) > 1 &&
                   pick(100) < 76) {
            Plan child;
            if (combine(a,b,minimize,child) &&
                (minimize || child.cost <= budget)) {
                novel = learn(a,b,child);
                current = child;
                if (better(child,best)) best = child;
            }
        }

        int rounds = minimize ? 10+pick(19) :
                     20+pick(max(16,min(145,n/2+14)));
        if (!minimize && stale > 12) rounds += min(80,n/3+5);
        double strength = .14+.25*uniform();
        int focus = -1, unchanged = 0, noBest = 0;
        int warmup = fresh ? 4 : 2+pick(4);
        int chargedEdges = 0;
        int cap = max(9,n*(3+pick(6))/10);

        for (int step = 0; step < rounds && !expired(); ++step) {
            bool cheap = champion.cost > budget ||
                         (current.cost > budget && step >= 2);
            if (!cheap && step >= warmup && (unchanged || !pick(3))) {
                int amount = 1+(unchanged >= 2)+(novel == 0 && !pick(3));
                for (int j = 0; j < amount; ++j) {
                    focus = charge(current,strength,focus);
                    ++chargedEdges;
                }
            }
            int style = chooseStyle(novel,step,cheap);
            if (unchanged >= 4 && !pick(3)) style = 6;
            Plan child;
            if (!assemble(current,b,style,focus,cheap,child)) continue;

            if (better(child,best)) {
                best = child;
                noBest = 0;
            } else {
                ++noBest;
            }
            int changed = distanceOf(current,child);
            if (changed && (cheap || child.cost <= budget ||
                            current.cost > budget)) {
                learn(current,b,child);
                novel = 0;
                for (int i = 2; i <= n; ++i) {
                    int x = child.v[i-1], y = child.v[i];
                    novel += a.pos[x]+1 != a.pos[y] &&
                             b.pos[x]+1 != b.pos[y];
                }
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
            if (cheap && unchanged >= 6) break;
            if (!cheap && chargedEdges >= cap) break;
            if (!cheap && noBest > 14 &&
                current.score < best.score-.017-.016*uniform()) break;
            if (!cheap && unchanged > 11) break;

            if (!cheap && step > 6 && !(step%21) && poolSize > 1 &&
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
            int passes = 4+pick(5);
            for (int r = 0; r < passes && !expired(); ++r) {
                int style = r == 0 ? 6 : chooseStyle(novel,r,false);
                if (r == 1) style = n <= 160 ? 5 : 4;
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

        // Rebuild the best member with the global chain DP after
        // tolls are removed, and feed improvements back to the pool.
        if (!minimize && best.cost<=budget && !expired()) {
            swap(randomState,polishRNG);
            int width = 22+pick(21);
            if (generation%5==1 || better(best,initial)) width = 56+pick(34);
            if (generation%17==1) width=136;
            for (int pass=0;pass<3 && !expired();++pass) {
                Plan alt;
                if (!assemble(best,a,width,-1,false,alt) || !better(alt,best)) break;
                learn(best,a,alt);
                best=alt;
                width=26+pick(25);
            }
            swap(randomState,polishRNG);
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
        if (stale >= 35 && poolSize > 4) {
            compact(2+pick(3));
            stale = 0;
            if (!expired()) {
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

} // namespace relay

int main() {
    return relay::run();
}