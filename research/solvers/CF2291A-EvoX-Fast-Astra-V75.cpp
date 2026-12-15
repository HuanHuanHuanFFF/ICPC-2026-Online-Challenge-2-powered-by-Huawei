#include <algorithm>
#include <array>
#include <bitset>
#include <chrono>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <limits>
#include <vector>

#ifndef SEARCH_MS
#define SEARCH_MS 2250
#endif

namespace routing {

using namespace std;
using i64 = long long;
using Clock = chrono::steady_clock;

const auto startup = Clock::now();
constexpr int N = 505;
constexpr int LOG_SIZE = 32768;
constexpr double LIMIT = SEARCH_MS - 2.0;

/** 从程序启动时刻计算耗时，包含读入和预处理。 */
inline double elapsed() {
    return chrono::duration<double, milli>(Clock::now() - startup).count();
}

namespace input {
    unsigned char buffer[1 << 16];
    int cursor = 0, length = 0;

    /** 使用固定大小的缓冲区读取字符。 */
    inline int getChar() {
        if (cursor == length) {
            length = int(fread(buffer, 1, sizeof(buffer), stdin));
            cursor = 0;
            if (!length) return -1;
        }
        return buffer[cursor++];
    }

    /** 按指定倍率精确读取非负定点数。 */
    i64 number(int scale = 1) {
        int c = getChar();
        while (c >= 0 && c <= 32) c = getChar();
        i64 value = 0;
        while (c >= '0' && c <= '9') {
            value = value * 10 + c - '0';
            c = getChar();
        }
        value *= scale;
        if (c == '.') {
            c = getChar();
            while (c >= '0' && c <= '9') {
                scale /= 10;
                value += (c - '0') * scale;
                c = getChar();
            }
        }
        return value;
    }
}

uint64_t seed = 0x8ad725fc91e364b7ULL;
double exponential[LOG_SIZE];

/** 使用 xorshift64* 产生随机数。 */
inline uint32_t randomWord() {
    seed ^= seed >> 12;
    seed ^= seed << 25;
    seed ^= seed >> 27;
    return uint32_t((seed * 2685821657736338717ULL) >> 32);
}

/** 通过乘法高位映射到半开整数区间。 */
inline int randomInt(int bound) {
    return int((uint64_t(randomWord()) * unsigned(bound)) >> 32);
}

struct Edge {
    int gain = 0;
    int risk = 0;
};

struct State {
    int order[N]{};
    i64 cost = 0;
    int gain = 0;
    int risk = 0;
};

struct Move {
    int a, b, c, d;
    // 已检查的区块，1 表示左块，-1 表示右块。
    int checked = 0;
};

struct Delta {
    i64 cost;
    int gain, risk;
};

int n, initialLength, baseQuality;
i64 budget;
int output[N], price[N], outputPrice[N];
int low[N], high[N];
double density[N], riskWeight;
Edge edge[N][N];

bitset<N> ancestors[N], descendants[N];
vector<int> pred[N], succ[N];
vector<int> incoming[N], outgoing[N], movable;

State current, best, cheapest;
bool found = false, unrestricted = true;
double bestScore = -1e100;

int position[N], prefixOutput[N], prefixPrice[N], temporary[N];
int leftSlack[N], rightSlack[N];
double inverseBudget;

/** 读取定点矩阵和约束，预计算任务的费用优先级。 */
void readInstance() {
    using input::number;
    n = int(number());
    initialLength = int(number());
    budget = number();
    inverseBudget = 1.0 / double(budget);

    i64 sumOutput = 0, sumPrice = 0;
    for (int i = 1; i <= n; ++i) {
        baseQuality += int(number(1000));
        output[i] = int(number());
        price[i] = int(number());
        outputPrice[i] = int(number());
        sumOutput += output[i];
        sumPrice += price[i];
    }
    for (int i = 1; i <= n; ++i) {
        double x = double(price[i]) * max<i64>(1, sumOutput);
        density[i] = x / (x + double(output[i]) * sumPrice);
    }
    for (int i = 1; i <= n; ++i)
        for (int j = 1; j <= n; ++j)
            edge[i][j].gain = int(number(1000));
    for (int i = 1; i <= n; ++i)
        for (int j = 1; j <= n; ++j)
            edge[i][j].risk = int(number(1000));

    int m = int(number());
    if (m) unrestricted = false;
    while (m--) {
        int u = int(number()), v = int(number());
        descendants[u].set(v);
    }
    for (int i = 1; i <= n; ++i) {
        low[i] = int(number());
        high[i] = int(number());
        if (low[i] != 1 || high[i] != n) unrestricted = false;
    }
    riskWeight = 2e-6 * (baseQuality + 80000.0 * (n - 1));
    cheapest.cost = numeric_limits<i64>::max();
}

/** 根据全部祖先的最早可用位置收紧区间，反向同理。 */
void tightenWindows(bool reverse) {
    vector<int> jobs;
    int bound[N]{};
    for (int i = 1; i <= n; ++i) {
        jobs.push_back(i);
        bound[i] = reverse ? n + 1 - high[i] : low[i];
    }
    auto preceding = [&](int i) -> const bitset<N>& {
        return reverse ? descendants[i] : ancestors[i];
    };
    sort(jobs.begin(), jobs.end(), [&](int x, int y) {
        return preceding(x).count() < preceding(y).count();
    });
    for (int x : jobs) {
        int count[N]{};
        for (int y = 1; y <= n; ++y)
            if (preceding(x)[y]) ++count[bound[y]];
        int last = 0;
        for (int t = 1; t <= n; ++t)
            if (count[t]) last = max(last, t - 1) + count[t];
        bound[x] = max(bound[x], last + 1);
        if (reverse) high[x] = n + 1 - bound[x];
        else low[x] = bound[x];
    }
}

/** 用收益减去风险的边际损失评价一条候选边。 */
inline double affinity(int x, int y) {
    return edge[x][y].gain - riskWeight * edge[x][y].risk;
}

/** 计算传递闭包和约简，排除不可能相邻的任务对。 */
void preprocess() {
    for (int k = 1; k <= n; ++k)
        for (int i = 1; i <= n; ++i)
            if (descendants[i][k]) descendants[i] |= descendants[k];

    for (int i = 1; i <= n; ++i)
        for (int j = 1; j <= n; ++j)
            if (descendants[i][j]) ancestors[j].set(i);

    tightenWindows(false);
    tightenWindows(true);

    for (int i = 1; i <= n; ++i) {
        if (low[i] < high[i]) movable.push_back(i);
        for (int j = 1; j <= n; ++j) {
            if (i == j || descendants[j][i]) continue;
            if ((descendants[i] & ancestors[j]).any()) continue;
            if (descendants[i][j]) {
                succ[i].push_back(j);
                pred[j].push_back(i);
            }
            if (low[i] + 1 > high[j] || low[j] > high[i] + 1)
                continue;
            outgoing[i].push_back(j);
            incoming[j].push_back(i);
        }
    }
    for (int i = 1; i <= n; ++i) {
        sort(outgoing[i].begin(), outgoing[i].end(), [&](int x, int y) {
            return affinity(i, x) > affinity(i, y);
        });
        sort(incoming[i].begin(), incoming[i].end(), [&](int x, int y) {
            return affinity(x, i) > affinity(y, i);
        });
    }
    for (int i = 0; i < LOG_SIZE; ++i)
        exponential[i] = -log((i + 0.5) / LOG_SIZE);
}

/** 分别保存最低费用解及满足预算的最高真实得分解。 */
inline void remember() {
    if (current.cost < cheapest.cost) cheapest = current;
    if (current.cost > budget) return;
    double score = current.gain > 0
        ? log(double(current.gain)) - current.cost * inverseBudget
          - 2e-6 * current.risk
        : -1e90;
    if (!found || score > bestScore) {
        bestScore = score;
        best = current;
        found = true;
    }
}

/** 重建指定区间的逆排列、前缀和与位置余量。 */
inline void refresh(int first, int last) {
    for (int i = first; i <= last; ++i) {
        int x = current.order[i];
        position[x] = i;
        prefixOutput[i] = prefixOutput[i - 1] + output[x];
        prefixPrice[i] = prefixPrice[i - 1] + price[x];
        leftSlack[i] = i - low[x];
        rightSlack[i] = high[x] - i;
    }
}

/** 从头精确计算排列的费用、收益和风险。 */
void evaluate() {
    current.cost = 0;
    current.gain = baseQuality;
    current.risk = 0;
    i64 length = initialLength;
    for (int i = 1; i <= n; ++i) {
        int x = current.order[i];
        current.cost += length * price[x] + i64(output[x]) * outputPrice[x];
        length += output[x];
        const Edge& e = edge[current.order[i - 1]][x];
        current.gain += e.gain;
        current.risk += e.risk;
    }
    remember();
}

/** 找到最早饱和的截止期前缀，只从其中选择已就绪任务。 */
void construct(bool reverse, double costWeight, double noise) {
    int release[N], deadline[N], degree[N], count[N]{};
    bool used[N]{};

    for (int i = 1; i <= n; ++i) {
        release[i] = reverse ? n + 1 - high[i] : low[i];
        deadline[i] = reverse ? n + 1 - low[i] : high[i];
        degree[i] = int((reverse ? succ[i] : pred[i]).size());
        ++count[deadline[i]];
    }

    int previous = 0;
    for (int t = 1; t <= n; ++t) {
        int limit = t, total = 0;
        for (; limit <= n; ++limit) {
            total += count[limit];
            if (total == limit - t + 1) break;
        }
        int chosen = 0;
        double top = -1e100;
        for (int x = 1; x <= n; ++x) {
            if (used[x] || degree[x] || release[x] > t ||
                deadline[x] > limit) continue;

            double priority = reverse ? 1.0 - density[x] : density[x];
            double value = costWeight < 0 ? priority :
                costWeight * priority +
                (reverse ? affinity(x, previous) : affinity(previous, x));
            if (noise > 0) value += noise * randomInt(10000) * 0.0001;
            if (value > top) {
                top = value;
                chosen = x;
            }
        }
        if (!chosen) return;
        current.order[reverse ? n + 1 - t : t] = chosen;
        used[chosen] = true;
        --count[deadline[chosen]];
        for (int y : reverse ? pred[chosen] : succ[chosen]) --degree[y];
        previous = chosen;
    }
    evaluate();
}

/** 计算连续区块整体平移时，窗口和外部依赖允许的最大距离。 */
inline int room(int a, int b, bool left) {
    int result = left ? a : n - b;
    if (unrestricted) return result;
    for (int i = a + 1; i <= b && result; ++i) {
        int x = current.order[i];
        if (left) {
            result = min(result, leftSlack[i]);
            for (int y : pred[x]) {
                int p = position[y];
                if (p <= a) result = min(result, a - p);
            }
        } else {
            result = min(result, rightSlack[i]);
            for (int y : succ[x]) {
                int p = position[y];
                if (p > b) result = min(result, p - b - 1);
            }
        }
    }
    return result;
}

/** 检查不改变内部顺序的区块是否满足位移后的窗口。 */
inline bool windowOK(int a, int b, int shift) {
    if (!shift || unrestricted) return true;
    const int* slack = shift > 0 ? rightSlack : leftSlack;
    int required = abs(shift);
    for (int i = a + 1; i <= b; ++i)
        if (slack[i] < required) return false;
    return true;
}

/** 将 X、Z、Y 换成 Y、Z、X，检查所有跨区块依赖。 */
inline bool legal(const Move& m) {
    if (unrestricted) return true;
    int a = m.a, b = m.b, c = m.c, d = m.d;
    if (b == c) {
        // 相邻区块之间的依赖只需从一侧检查。
        if (m.checked == 1) return windowOK(c, d, a - c);
        if (m.checked == -1) return windowOK(a, b, d - b);
        if (b - a <= d - c)
            return room(a, b, false) >= d - b && windowOK(c, d, a - c);
        return room(c, d, true) >= c - a && windowOK(a, b, d - b);
    }
    if (m.checked != 1 && room(a, b, false) < d - b) return false;
    if (m.checked != -1 && room(c, d, true) < c - a) return false;
    return windowOK(b, c, (d - c) - (b - a));
}

/** 混合单点插入、交换、连续区块旋转及分离区块交换。 */
inline bool randomMove(Move& m) {
    int x = position[movable[randomInt(int(movable.size()))]];
    bool left = (randomWord() & 1) != 0;
    int roll = randomInt(100);
    int k = 1;
    if (roll >= 57) {
        if (roll < 74) k = 2;
        else if (roll < 87) k = 3 + randomInt(3);
        else if (roll < 95) k = 6 + randomInt(10);
        else k = 1 + randomInt(max(1, n / 3));
    }

    int a = left ? x - k : x - 1;
    int b = a + k;
    if (a < 0 || b > n) return false;

    int maximum = room(a, b, left);
    if (!maximum) return false;
    int step = 1 + randomInt(maximum);
    if (randomInt(4) == 0) step = 1 + randomInt(step);

    int other = step;
    int type = randomInt(100);
    if (type < 40 && k <= step) other = k;
    else if (type < 54) other = 1 + randomInt(min(step, 5));

    if (left) m = {a - step, a - step + other, a, b, -1};
    else m = {a, b, b + step - other, b + step, 1};
    return true;
}

/** 在高价值候选边的多个排名范围内随机抽样。 */
inline int candidate(const vector<int>& list) {
    if (list.empty()) return 0;
    int width = randomInt(3);
    int limit = width == 0 ? 5 : (width == 1 ? 15 : 42);
    return list[randomInt(min(limit, int(list.size())))];
}

/** 用两条优质新边确定三个切点，使旋转更容易改善得分。 */
inline bool doubleGuided(Move& m) {
    int y = 1 + randomInt(n - 1);
    int u = candidate(incoming[current.order[y + 1]]);
    int v = candidate(outgoing[current.order[y]]);
    if (!u || !v) return false;
    int x = position[u], z = position[v] - 1;
    if (x < y && y < z) m = {x, y, y, z, 0};
    else if (y < z && z < x) m = {y, z, z, x, 0};
    else if (z < x && x < y) m = {z, x, x, y, 0};
    else return false;
    return true;
}

/** 选取目标相邻边，通过正向或镜像的插入与交换建立该边。 */
inline bool singleGuided(Move& m) {
    int u = movable[randomInt(int(movable.size()))];
    bool reverse = (randomWord() & 1) != 0;
    int v = candidate(reverse ? incoming[u] : outgoing[u]);
    if (!v) return false;

    int p = reverse ? n + 1 - position[u] : position[u];
    int q = reverse ? n + 1 - position[v] : position[v];
    if (p + 1 == q) return false;
    int k = randomInt(100) < 65 ? 1 : 2 + randomInt(4);

    if (randomInt(100) < 42) {
        int a = min(p + 1, q) - 1;
        int c = max(p + 1, q) - 1;
        if (a + k > c || c + k > n) return false;
        if (q <= p && q + k - 1 >= p) return false;
        m = {a, a + k, c, c + k, 0};
    } else if (p < q) {
        if (q + k - 1 > n) return false;
        m = {p, q - 1, q - 1, q + k - 1, 0};
    } else {
        if (q + k - 1 >= p) return false;
        m = {q - 1, q + k - 1, q + k - 1, p, 0};
    }
    if (reverse) m = {n - m.d, n - m.c, n - m.b, n - m.a, 0};
    return true;
}

/** 利用前缀和计算区块间费用变化，只重算切口处的有向边。 */
inline Delta difference(const Move& m) {
    int a = m.a, b = m.b, c = m.c, d = m.d;
    i64 ox = prefixOutput[b] - prefixOutput[a];
    i64 oz = prefixOutput[c] - prefixOutput[b];
    i64 oy = prefixOutput[d] - prefixOutput[c];
    i64 px = prefixPrice[b] - prefixPrice[a];
    i64 pz = prefixPrice[c] - prefixPrice[b];
    i64 py = prefixPrice[d] - prefixPrice[c];

    Delta delta{
        px * (oz + oy) - ox * (pz + py) + oy * pz - oz * py,
        0, 0
    };

    const int* o = current.order;
    auto replace = [&](int from, int oldTo, int newTo) {
        const Edge& oldEdge = edge[o[from]][o[oldTo]];
        const Edge& newEdge = edge[o[from]][o[newTo]];
        delta.gain += newEdge.gain - oldEdge.gain;
        delta.risk += newEdge.risk - oldEdge.risk;
    };
    replace(a, a + 1, c + 1);
    replace(b, b + 1, d + 1);
    if (b == c) {
        replace(d, d + 1, a + 1);
    } else {
        replace(c, c + 1, a + 1);
        replace(d, d + 1, b + 1);
    }
    return delta;
}

/** 执行已验证的区块交换并增量维护所有统计量。 */
inline void applyMove(const Move& m, const Delta& delta) {
    int* o = current.order;
    int* next = temporary;
    next = copy(o + m.c + 1, o + m.d + 1, next);
    next = copy(o + m.b + 1, o + m.c + 1, next);
    next = copy(o + m.a + 1, o + m.b + 1, next);
    copy(temporary, next, o + m.a + 1);
    current.cost += delta.cost;
    current.gain += delta.gain;
    current.risk += delta.risk;
    refresh(m.a + 1, m.d);
    remember();
}

/** 用中点导数近似对数得分变化，另加自适应超预算罚项。 */
inline double improvement(const Delta& delta, bool costOnly,
                          double penalty) {
    if (costOnly) return -double(delta.cost);
    double change = double(delta.cost);
    if (current.cost > budget || current.cost + delta.cost > budget) {
        i64 before = max<i64>(0, current.cost - budget);
        i64 after = max<i64>(0, current.cost + delta.cost - budget);
        change += penalty * double(after - before);
    }
    double weight = max(1.0, current.gain + 0.5 * delta.gain);
    return delta.gain - weight *
        (change * inverseBudget + 2e-6 * delta.risk);
}

/** 先局部爬山，再用合法移动损失的分位数标定退火温度。 */
double calibrate(bool costOnly, double endTime) {
    for (int it = 0; it < 24 * n; ++it) {
        if ((it & 511) == 0 && elapsed() >= endTime) break;
        Move m;
        if (!randomMove(m)) continue;
        Delta delta = difference(m);
        if (!costOnly && current.cost + delta.cost > budget) continue;
        if (improvement(delta, costOnly, 0) > 0 && legal(m)) {
            applyMove(m, delta);
            if (costOnly && found) return 1;
        }
    }
    double sample[1024];
    int count = 0;
    for (int it = 0; it < 6000 && count < 1024; ++it) {
        if ((it & 511) == 0 && elapsed() >= endTime) break;
        Move m;
        if (!randomMove(m) || !legal(m)) continue;
        double loss = abs(improvement(difference(m), costOnly, 0));
        if (loss > 1e-12) sample[count++] = loss;
    }
    if (!count) return 1.0;
    int index = count * 45 / 100;
    nth_element(sample, sample + index, sample + count);
    return max(1e-6, sample[index]);
}

/** 估计候选边移动的可行率，减少强约束下的无效尝试。 */
double guideRate() {
    int accepted = 0;
    for (int i = 0; i < 1024; ++i) {
        Move m;
        bool ok = (i & 1) ? doubleGuided(m) : singleGuided(m);
        if (ok && legal(m)) ++accepted;
    }
    return min(0.68, 1.05 * sqrt(accepted / 1024.0));
}

/** 按时间几何降温，动态调整超预算代价并保留全部历史最优解。 */
void anneal(double endTime, int round, bool costOnly, bool last) {
    current = costOnly ? cheapest : best;
    refresh(1, n);
    double scale = calibrate(costOnly, endTime);
    if ((costOnly && found) || elapsed() >= endTime) return;

    double guided = costOnly ? 0 : guideRate();
    double startTemperature = costOnly ? 0.30 :
        (round == 0 ? 0.135 : (round % 3 == 1 ? 0.062 : 0.040));
    double finishTemperature = costOnly ? 0.00012 :
        (last ? 0.0035 : 0.008);
    double cooling = log(finishTemperature / startTemperature);
    double begin = elapsed();
    double duration = endTime - begin;
    if (duration <= 0) return;

    double penalty = 2.0;
    while (true) {
        double now = elapsed();
        if (now >= endTime) break;
        double progress = (now - begin) / duration;
        double temperature = scale * startTemperature * exp(cooling * progress);
        if (progress > 0.94) {
            double tail = (1.0 - progress) / 0.06;
            temperature *= tail * tail;
        }

        int guideThreshold = int(10000 * guided *
            (0.42 + 0.58 * min(1.0, 1.5 * progress)));
        int overBudget = 0;
        constexpr int batch = 512;

        for (int it = 0; it < batch; ++it) {
            overBudget += current.cost > budget;
            Move m;
            bool generated;
            if (guideThreshold && randomInt(10000) < guideThreshold) {
                generated = randomInt(100) < 55 ?
                    doubleGuided(m) : singleGuided(m);
            } else {
                generated = randomMove(m);
            }
            if (!generated) continue;

            Delta delta = difference(m);
            double change = improvement(delta, costOnly, penalty);
            if (change < 0 && -change > temperature *
                exponential[randomWord() & (LOG_SIZE - 1)]) continue;
            if (!legal(m)) continue;
            applyMove(m, delta);
            if (costOnly && found) return;
        }

        if (!costOnly) {
            double target = progress < 0.85 ? 0.10 : 0.015;
            double fraction = double(overBudget) / batch;
            penalty *= exp(min(0.65, 1.8 * (fraction - target)));
            penalty = clamp(penalty, 1.0, 1e8);
        }
    }
}

/** 多种贪心构造后先解决预算可行性，再从历史最优解反复退火。 */
void solve() {
    readInstance();
    preprocess();

    for (double weight : {-1.0, 0.0, 45000.0, 150000.0}) {
        construct(false, weight, 0);
        construct(true, weight, 0);
    }
    for (int i = 0; i < 6 && elapsed() < LIMIT; ++i)
        construct(i & 1, i < 2 ? 20000.0 : 100000.0, 25000.0);

    if (movable.size() >= 2) {
        int attempts = 0;
        while (!found && elapsed() < LIMIT) {
            if (attempts++) {
                construct(attempts & 1, -1.0, 0.06);
                if (found) break;
            }
            double endTime = min(LIMIT, elapsed() + SEARCH_MS * 0.155);
            anneal(endTime, attempts, true, false);
        }

        if (found) {
            int rounds = clamp(1500 / n, 3, 14);
            double begin = elapsed();
            double unit = (LIMIT - begin) / (rounds + 1);
            for (int r = 0; r < rounds && elapsed() < LIMIT; ++r) {
                double endTime = r + 1 == rounds ?
                    LIMIT : begin + (r + 2) * unit;
                anneal(endTime, r, false, r + 1 == rounds);
            }
        }
    }

    const State& answer = found ? best : cheapest;
    for (int i = 1; i <= n; ++i)
        printf("%d%c", answer.order[i], i == n ? '\n' : ' ');
}

} // namespace routing

/** 从标准输入求解单个实例并输出任务排列。 */
int main() {
    routing::solve();
    return 0;
}