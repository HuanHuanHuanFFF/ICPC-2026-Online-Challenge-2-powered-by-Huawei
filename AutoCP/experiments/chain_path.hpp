// Global formulation: a route is a walk on the product of the chain prefixes.
// Each step pays its reduced cost in every two-chain projection. No path order
// from the incumbent is frozen; a chain only contains comparable jobs.
namespace chainPath {
using namespace globalSearch;
constexpr ll big = 1LL << 55;
vector<vector<int>> chains;
int matched[N], stamp[N], nextJob[N], owner[N], head[N];
int startDate[N], endDate[N];
ll fee[N][N], lower;
bitset<N> forced[N];
bool reverseOrder;

bool earlier(int x, int y) {
    return reverseOrder ? forced[x][y] : forced[y][x];
}

bool augment(int x, int epoch) {
    for (int y = 1; y <= n; ++y) {
        if (stamp[y] == epoch || !earlier(x, y)) continue;
        stamp[y] = epoch;
        if (!matched[y] || augment(matched[y], epoch)) {
            matched[y] = x;
            return true;
        }
    }
    return false;
}

void cover() {
    // Interval disjointness implies an order even without an explicit DAG arc.
    for (int x = 1; x <= n; ++x) {
        forced[x] = before[x];
        for (int y = 1; y <= n; ++y)
            if (x != y && hi[y] <= lo[x]) forced[x].set(y);
    }
    for (int k = 1; k <= n; ++k)
        for (int x = 1; x <= n; ++x)
            if (forced[x][k]) forced[x] |= forced[k];
    chains.clear();
    fill(matched, matched + n + 1, 0);
    fill(stamp, stamp + n + 1, 0);
    fill(nextJob, nextJob + n + 1, 0);
    for (int x = 1; x <= n; ++x) augment(x, x);
    for (int y = 1; y <= n; ++y) if (matched[y]) nextJob[matched[y]] = y;
    for (int x = 1; x <= n; ++x) if (!matched[x]) {
        head[chains.size()] = x;
        vector<int> chain;
        for (int y = x; y; y = nextJob[y]) {
            owner[y] = int(chains.size());
            chain.push_back(y);
        }
        chains.push_back(move(chain));
    }
}

ll O(int x) { return reverseOrder ? price[x] : len[x]; }
ll P(int x) { return reverseOrder ? len[x] : price[x]; }

// Two chains a,b: DP suffix cost in excess of the unavoidable charges.
// fee[x][y] is the reduced cost of choosing x now when the other head is y.
ll project(const vector<int> &a, const vector<int> &b) {
    int h = int(a.size()), w = int(b.size());
    static ll d[N][N], l[N], r[N];
    l[0] = r[0] = 0;
    for (int i = 0; i < h; ++i) l[i+1] = l[i] + O(a[i]);
    for (int j = 0; j < w; ++j) r[j+1] = r[j] + O(b[j]);
    d[h][w] = 0;
    for (int i = h; i >= 0; --i) {
        for (int j = w; j >= 0; --j) {
            if (i == h && j == w) continue;
            int x = i == h ? 0 : a[i], y = j == w ? 0 : b[j];
            int at = i + j + 1;
            int outside = n - h - w;
            ll u = big, v = big;
            if (x && !earlier(y, x) && at <= endDate[x] && at + outside >= startDate[x])
                u = d[i+1][j] + r[j] * P(x);
            if (y && !earlier(x, y) && at <= endDate[y] && at + outside >= startDate[y])
                v = d[i][j+1] + l[i] * P(y);
            ll z = d[i][j] = min({big, u, v});
            // Impossible steps need no numeric sentinel: global indegrees and
            // real position windows already forbid them on every legal walk.
            if (x && y) {
                fee[x][y] = u >= big ? 0 : u - z;
                fee[y][x] = v >= big ? 0 : v - z;
            }
        }
    }
    return d[0][0];
}

void prepareChains(bool rev) {
    reverseOrder = rev;
    cover();
    for (int x = 1; x <= n; ++x) {
        fill(fee[x], fee[x] + n + 1, 0);
        startDate[x] = rev ? n + 1 - hi[x] : lo[x];
        endDate[x] = rev ? n + 1 - lo[x] : hi[x];
    }
    lower = fixedCost;
    for (int i = 0; i < int(chains.size()); ++i) {
        ll prefix = 0;
        for (int x : chains[i]) {
            lower += prefix * P(x);
            prefix += O(x);
        }
        for (int j = 0; j < i; ++j) lower += project(chains[i], chains[j]);
    }
}

ll trace(const Route &s) {
    int first[N]{};
    copy(head, head + chains.size(), first);
    ll cost = lower;
    for (int i = 1; i <= n; ++i) {
        int x = s.a[reverseOrder ? n + 1 - i : i];
        if (first[owner[x]] != x) return -1;
        for (int j = 0; j < int(chains.size()); ++j) cost += fee[x][first[j]];
        first[owner[x]] = nextJob[x];
    }
    return cost;
}

struct Walk {
    array<short, N> first{}, degree{}, deadlines{}, order{};
    array<ll, N> pay{};
    uint64_t maskHash = 0;
    ll extra = 0;
    double score = 0;
};
struct Option {
    int parent, x;
    double score;
    ll extra;
    uint64_t hash;
};

// Each path is fully reconstructed from chain coordinates and endpoint arcs.
// Filter identical frontier/last pairs; the beam truncation is heuristic.
void solve(bool rev, int width, double until) {
    prepareChains(rev);
    if (lower > budget || trace(best) != best.cost || elapsed() >= until) return;
    int count = int(chains.size());
    vector<Walk> layer(width), next(width);
    auto &root = layer.front();
    for (int i = 0; i < count; ++i) {
        root.first[i] = short(head[i]);
        for (int j = 0; j < count; ++j) root.pay[i] += fee[head[i]][head[j]];
    }
    for (int x = 1; x <= n; ++x) {
        ++root.deadlines[endDate[x]];
        root.degree[x] = short((rev ? succ[x] : pred[x]).size());
    }
    vector<Option> pool;
    pool.reserve(width * 6);
    int live = 1;
    int epoch[8192]{};
    uint64_t seen[8192]{};
    for (int t = 1; t <= n; ++t) {
        if ((t & 7) == 0 && elapsed() >= until) return;
        pool.clear();
        for (int z = 0; z < live; ++z) {
            auto &state = layer[z];
            int stop = t, left = 0;
            for (; stop <= n; ++stop) {
                left += 1 - state.deadlines[stop];
                if (left == 0) break;
            }
            int prev = state.order[t - 1], used = 0;
            Option keep[7];
            for (int i = 0; i < count; ++i) {
                int x = state.first[i];
                if (!x || state.degree[x] || t < startDate[x] || endDate[x] > stop) continue;
                int a = rev ? x : prev, b = rev ? prev : x;
                if (loss[a][b] >= 1e20) continue;
                double val = state.score + loss[a][b] - charge[a][b];
                if (used == 6 && val >= keep[5].score) continue;
                ll more = state.pay[i];
                if (lower + state.extra + more > budget) continue;
                val += more / double(budget);
                if (t == n) val += rev ? loss[0][x] - charge[0][x] : loss[x][0] - charge[x][0];
                int r = used;
                while (r && keep[r - 1].score > val) {
                    keep[r] = keep[r - 1];
                    --r;
                }
                keep[r] = {z, x, val, state.extra + more, state.maskHash ^ fingerprint[x]};
                used = min(6, used + 1);
            }
            pool.insert(pool.end(), keep, keep + used);
        }
        if (pool.empty()) return;
        sort(pool.begin(), pool.end(), [](const Option &a, const Option &b) { return a.score < b.score; });
        live = 0;
        for (const auto &v : pool) {
            int x = v.x;
            uint64_t key = v.hash + x * 0x94d049bb133111ebULL;
            int slot = int(key & 8191);
            while (epoch[slot] == t && seen[slot] != key) slot = (slot + 1) & 8191;
            if (epoch[slot] == t) continue;
            epoch[slot] = t;
            seen[slot] = key;
            auto &s = next[live++];
            s = layer[v.parent];
            int idx = owner[x], u = nextJob[x];
            s.first[idx] = short(u);
            ll value = 0;
            for (int j = 0; j < count; ++j) {
                int h = s.first[j];
                s.pay[j] += fee[h][u] - fee[h][x];
                value += fee[u][h];
            }
            s.pay[idx] = value;
            s.order[t] = short(x);
            s.maskHash = v.hash;
            s.score = v.score;
            s.extra = v.extra;
            --s.deadlines[endDate[x]];
            for (int y : (rev ? pred[x] : succ[x])) --s.degree[y];
            if (live == width) break;
        }
        layer.swap(next);
    }
    for (int i = 0; i < live; ++i) {
        Route s;
        for (int k = 1; k <= n; ++k) s.a[rev ? n + 1 - k : k] = layer[i].order[k];
        s.measure();
        if (s.cost == lower + layer[i].extra) record(s);
    }
}
} // namespace chainPath
