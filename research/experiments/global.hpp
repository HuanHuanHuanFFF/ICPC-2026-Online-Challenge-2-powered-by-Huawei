// CF2291A V3: 插入 V1 的 solve() 前。对偶定价 + 双向束搜索 + 整块重插。
namespace globalSearch {
double loss[N][N], charge[N][N], gumbel[16384];
ll inversion[N][N], allowance;
int numArcs;
uint64_t fingerprint[N];

// 按 O/p 排序。把 x 放在第 k 个切口产生的额外费用可以从前缀和精确计算。
// 对 i,j 合成一个大任务时，最好的切口是它们合并后的 Smith 秩。
void priceArcs() {
    vector<int> ids(n);
    iota(ids.begin(), ids.end(), 1);
    sort(ids.begin(), ids.end(), [](int x, int y) {
        return len[x] * price[y] < len[y] * price[x];
    });
    ll L[N]{}, P[N]{}, atHome[N]{};
    for (int k = 1; k <= n; ++k) {
        int x = ids[k - 1];
        L[k] = L[k - 1] + len[x];
        P[k] = P[k - 1] + price[x];
    }
    auto cut = [&](int x, int k) {
        return price[x] * L[k] + len[x] * (P[n] - P[k]);
    };
    allowance = budget - fixedCost;
    uint64_t key = 3141592653ULL;
    for (int x = 1; x <= n; ++x) {
        atHome[ids[x - 1]] = cut(ids[x - 1], x);
        numArcs += int(goodNext[x].size());
        key += 0x9e3779b97f4a7c15ULL;
        uint64_t h = (key ^ (key >> 30)) * 0xbf58476d1ce4e5b9ULL;
        h = (h ^ (h >> 27)) * 0x94d049bb133111ebULL;
        fingerprint[x] = h ^ (h >> 31);
        for (int y = 1; y < x; ++y) {
            ll xy = len[x] * price[y], yx = len[y] * price[x];
            if (before[y][x] || hi[x] <= lo[y]) allowance -= xy;
            else if (before[x][y] || hi[y] <= lo[x]) allowance -= yx;
            else {
                allowance -= min(xy, yx);
                inversion[x][y] = max(0LL, xy - yx);
                inversion[y][x] = max(0LL, yx - xy);
            }
        }
    }
    // 费用分摊只用于候选排序。先后关系越强，越少依赖自由排序模型。
    double factor = 0.25 * sqrt(double(numArcs) / n / (n - 1)) / budget;
    double D = 0.55 * best.quality + 0.45 * (qsum + 90000.0 * (n - 1));
    for (int x = 0; x <= n; ++x) fill(loss[x], loss[x] + n + 1, INF);
    for (int x = 1; x <= n; ++x) {
        if (lo[x] == 1) loss[0][x] = charge[0][x] = factor * (cut(x, 0) - atHome[x]);
        if (hi[x] == n) loss[x][0] = charge[x][0] = factor * (cut(x, n) - atHome[x]);
        for (int y : goodNext[x]) {
            ll o = len[x] + len[y], p = price[x] + price[y];
            int left = 0, right = n;
            while (left < right) {
                int mid = (left + right) >> 1, z = ids[mid];
                if (len[z] * p < o * price[z]) left = mid + 1;
                else right = mid;
            }
            ll direct = max(0LL, len[x] * price[y] - len[y] * price[x]);
            ll diff = cut(x, left) - atHome[x] + cut(y, left) - atHome[y];
            charge[x][y] = factor * (2 * direct + diff);
            loss[x][y] = charge[x][y] + 2e-6 * edge[x][y].risk - edge[x][y].gain / D;
        }
    }
    AssignmentDual dual;
    minAssignment(n + 1, [&](int x, int y) { return loss[x][y]; }, &dual);
    for (int x = 0; x <= n; ++x)
        for (int y = 0; y <= n; ++y)
            loss[x][y] -= dual.u[x] + dual.v[y];
    auto weight = [&](int x, int y) {
        return loss[x][y] + 0.30 * (2e-6 * edge[x][y].risk - edge[x][y].gain / D);
    };
    for (int x = 1; x <= n; ++x) {
        sort(goodNext[x].begin(), goodNext[x].end(),
             [&](int u, int v) { return weight(x, u) < weight(x, v); });
        sort(goodPrev[x].begin(), goodPrev[x].end(),
             [&](int u, int v) { return weight(u, x) < weight(v, x); });
    }
    for (int i = 0; i < 16384; ++i) gumbel[i] = -log(noise[i]);
}

struct Prefix {
    short degree[N], count[N], order[N];
    ll pay[N], slack;
    double regret;
    uint64_t hash;
};
struct Child {
    int parent, x;
    double regret;
    uint64_t hash;
};

// 选 x 时一次性结清它与全部剩余任务的逆序费。未结清部分非负。
// 束宽截断和同 (集合,末点) 的标签合并都是启发式，最后按原式复评。
void beam(bool rev, int width, double until) {
    if (elapsed() >= until) return;
    vector<Prefix> states(width), next(width);
    vector<Child> pool;
    pool.reserve(width * 5);
    int release[N], due[N];
    Prefix &root = states.front();
    root.slack = allowance;
    auto pairFee = [&](int x, int y) { return rev ? inversion[y][x] : inversion[x][y]; };
    for (int x = 1; x <= n; ++x) {
        release[x] = rev ? n + 1 - hi[x] : lo[x];
        due[x] = rev ? n + 1 - lo[x] : hi[x];
        ++root.count[due[x]];
        root.degree[x] = short((rev ? succ[x] : pred[x]).size());
        for (int y = 1; y <= n; ++y) root.pay[x] += pairFee(x, y);
    }
    int live = 1;
    uint64_t seen[1024]{};
    int epoch[1024]{};
    for (int step = 1; step <= n; ++step) {
        if ((step & 7) == 0 && elapsed() >= until) return;
        pool.clear();
        for (int id = 0; id < live; ++id) {
            const Prefix &s = states[id];
            int t = step, freeSlots = 0;
            for (; t <= n; ++t) {
                freeSlots += 1 - s.count[t];
                if (freeSlots == 0) break;
            }
            int last = s.order[step - 1];
            Child choices[6];
            int size = 0;
            for (int x = 1; x <= n; ++x) {
                if (s.degree[x] || release[x] > step || due[x] > t || s.pay[x] > s.slack) continue;
                int i = rev ? x : last, j = rev ? last : x;
                if (loss[i][j] > 1e20) continue;
                double regret = s.regret + loss[i][j] - charge[i][j] + double(s.pay[x]) / budget;
                if (size == 5 && regret >= choices[4].regret) continue;
                int k = size;
                while (k && choices[k - 1].regret > regret) {
                    choices[k] = choices[k - 1];
                    --k;
                }
                choices[k] = {id, x, regret, s.hash ^ fingerprint[x]};
                size = min(5, size + 1);
            }
            pool.insert(pool.end(), choices, choices + size);
        }
        if (pool.empty()) return;
        sort(pool.begin(), pool.end(), [](const Child &a, const Child &b) {
            return a.regret < b.regret;
        });
        int cnt = 0;
        for (const auto &c : pool) {
            int x = c.x;
            uint64_t h = c.hash + 0xc6a4a7935bd1e995ULL * x;
            int slot = int(h & 1023);
            while (epoch[slot] == step && seen[slot] != h) slot = (slot + 1) & 1023;
            if (epoch[slot] == step) continue;
            epoch[slot] = step;
            seen[slot] = h;
            Prefix &s = next[cnt++];
            s = states[c.parent];
            s.order[step] = short(x);
            s.hash = c.hash;
            s.regret = c.regret;
            s.slack -= s.pay[x];
            --s.count[due[x]];
            s.degree[x] = -1;
            for (int y : (rev ? pred[x] : succ[x])) --s.degree[y];
            for (int y = 1; y <= n; ++y) s.pay[y] -= pairFee(y, x);
            if (cnt == width) break;
        }
        live = cnt;
        states.swap(next);
    }
    for (int i = 0; i < live; ++i) {
        Route s;
        for (int k = 1; k <= n; ++k) s.a[rev ? n + 1 - k : k] = states[i].order[k];
        s.measure();
        record(s);
    }
}

// 选块后同时考察所有合法插入位置，以 Gumbel-max 采样。一个方向出现
// 首个越窗或跨依赖的任务时，所有更远的插入都必然不合法。
void relocate(double temp, double penalty) {
    auto &a = cur.a;
    int l = 1 + rnd(n), size = 1;
    int kind = rnd(10);
    if (kind < 4) size += rnd(kind < 2 ? 4 : 13);
    if (kind == 4 && l > 1) {
        const auto &v = goodNext[a[l - 1]];
        if (!v.empty()) {
            int y = pos[v[rnd(min(12, int(v.size())))]];
            if (y > l && y - l <= 45) size = y - l;
        }
    }
    if (kind >= 7) {
        for (int i = 0; i < 3; ++i) {
            int y = 1 + rnd(n);
            if (loss[a[y - 1]][a[y]] + loss[a[y]][a[y + 1]]
                > loss[a[l - 1]][a[l]] + loss[a[l]][a[l + 1]]) l = y;
        }
    }
    int r = min(n, l + size - 1);
    size = r - l + 1;
    int left = 1 - l, right = n - r;
    for (int k = l; k <= r; ++k) {
        left = max(left, lo[a[k]] - k);
        right = min(right, hi[a[k]] - k);
    }
    if (!left && !right) return;
    ll o = sumLen[r] - sumLen[l - 1], p = sumPrice[r] - sumPrice[l - 1];
    double invQ = 1.0 / max(1, cur.quality);
    auto w = [&](int u, int v) {
        return edge[u][v].gain * invQ - edge[u][v].risk * 2e-6;
    };
    double common = w(a[l - 1], a[r + 1]) - w(a[l - 1], a[l]) - w(a[r], a[r + 1]);
    double top = temp * gumbel[rnd(16384)];
    int gap = l - 1;
    auto test = [&](int i, ll dc) {
        if (penalty < 0 && cur.cost + dc > budget) return;
        int x = a[i], y = a[i + 1];
        double z = common + w(x, a[l]) + w(a[r], y) - w(x, y) - dc / double(budget);
        if (penalty > 0)
            z -= penalty * (max(0LL, cur.cost + dc - budget) - max(0LL, cur.cost - budget)) / budget;
        z += temp * gumbel[rnd(16384)];
        if (z > top) top = z, gap = i;
    };
    for (int i = r + 1; i <= r + right; ++i) {
        if (i - size < lo[a[i]]) break;
        bool blocked = false;
        for (int x : pred[a[i]]) if (l <= pos[x] && pos[x] <= r) { blocked = true; break; }
        if (blocked) break;
        test(i, (sumLen[i] - sumLen[r]) * p - (sumPrice[i] - sumPrice[r]) * o);
    }
    for (int i = l - 1; i >= l + left; --i) {
        if (i + size > hi[a[i]]) break;
        bool blocked = false;
        for (int x : succ[a[i]]) if (l <= pos[x] && pos[x] <= r) { blocked = true; break; }
        if (blocked) break;
        test(i - 1, (sumPrice[l - 1] - sumPrice[i - 1]) * o - (sumLen[l - 1] - sumLen[i - 1]) * p);
    }
    if (gap < l - 1) exchangeBlocks(gap + 1, l - 1, l, r, INF, penalty, false);
    if (gap > r) exchangeBlocks(l, r, r + 1, gap, INF, penalty, false);
}

void optimize() {
    double start = elapsed(), available = timeLimit - start;
    if (available < 0.1) return;
    priceArcs();
    beam(false, 56, start + 0.055 * available);
    beam(true, 56, start + 0.11 * available);
    Route initial = best;
    start = elapsed();
    const double ends[] = {0.35, 0.61, 0.83, 1};
    const double heat[] = {0.33, 0.28, 0.17, 0.105};
    int frequency = 7 + numArcs / (n * 14);
    for (int run = 0; run < 4 && elapsed() < timeLimit; ++run) {
        cur = run == 1 ? cheapest : best;
        if (run == 1 && cur.cost > budget) cur = initial;
        refresh(1, n);
        double begin = elapsed(), end = start + (timeLimit - start) * ends[run];
        double penalty = run == 3 ? -1 : 6 + 6 * run;
        for (double now = begin; now < end; now = elapsed()) {
            double progress = (now - begin) / (end - begin);
            double temp = edgeScale * heat[run] * exp(-2.65 * progress);
            for (int i = 0; i < 1024; ++i) {
                if (rnd(frequency) == 0) relocate(temp, penalty);
                else propose(temp, penalty, false);
            }
        }
        if (run < 3) bandDP(best, 5, false);
    }
}
} // namespace globalSearch
