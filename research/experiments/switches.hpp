// Two permutations give two perfect matchings of jobs to slots. Alternating
// cycles are switches. Solve the resulting constrained binary quadratic problem.
namespace switches {
constexpr int K = 17;
struct Delta {
    ll cost = 0;
    int gain = 0, risk = 0;
    Delta &operator+=(const Delta &r) {
        cost += r.cost;
        gain += r.gain;
        risk += r.risk;
        return *this;
    }
};
Delta single[K], cross[K][K];
int forbid[K][2][2], orderA[N], orderB[N], owner[N], groups, cycles, bestMask, leaves;
Route parent, donor;
double target;

// Add one scalar job-pair term or adjacent arc to its multilinear expansion.
void edgeTerm(int p) {
    int u = owner[p], v = owner[p+1];
    if (u < 0 && v < 0) return;
    int x = parent.a[p], y = parent.a[p+1], X = donor.a[p], Y = donor.a[p+1];
    auto add = [](Delta &d, int a, int b, int sign) {
        d.gain += sign * edge[a][b].gain;
        d.risk += sign * edge[a][b].risk;
    };
    if (u == v || min(u, v) < 0) {
        auto &d = single[max(u, v)];
        add(d, X, Y, 1);
        add(d, x, y, -1);
        return;
    }
    add(single[u], X, y, 1);
    add(single[u], x, y, -1);
    add(single[v], x, Y, 1);
    add(single[v], x, y, -1);
    auto &d = cross[max(u,v)][min(u,v)];
    add(d, X, Y, 1);
    add(d, x, Y, -1);
    add(d, X, y, -1);
    add(d, x, y, 1);
}

void dfs(int at, int bits, int noZero, int noOne, Delta d) {
    if (noZero & noOne) return;
    if (at == groups) {
        ++leaves;
        ll cost = parent.cost + d.cost;
        if (cost > budget || parent.quality + d.gain <= 0) return;
        double value = log(double(parent.quality + d.gain)) - (parent.risk + d.risk) * 2e-6
                     - cost / double(budget);
        if (value > target) target = value, bestMask = bits;
        return;
    }
    int b = 1 << at;
    if (!(noZero & b))
        dfs(at+1, bits, noZero | forbid[at][0][0], noOne | forbid[at][0][1], d);
    if (!(noOne & b)) {
        d += single[at];
        for (int m = bits; m; m &= m-1) d += cross[at][__builtin_ctz(m)];
        dfs(at+1, bits | b, noZero | forbid[at][1][0], noOne | forbid[at][1][1], d);
    }
}

// The donor must be a permutation satisfying all slot windows. Budget and
// precedence may fail in the donor. The parent must satisfy all constraints.
void combine(const Route &a, const Route &b) {
    parent = a;
    donor = b;
    fill(owner, owner + n + 1, -1);
    for (int i = 1; i <= n; ++i) {
        orderA[a.a[i]] = orderB[b.a[i]] = i;
        if (lo[b.a[i]] > i || hi[b.a[i]] < i) return;
    }
    cycles = leaves = 0;
    for (int i = 1; i <= n; ++i) if (owner[i] < 0 && a.a[i] != b.a[i]) {
        int u = min(cycles++, K - 1);
        for (int j = i; owner[j] < 0; j = orderA[b.a[j]]) owner[j] = u;
    }
    groups = min(K, cycles);
    if (!groups) return;
    memset(forbid, 0, sizeof(forbid));
    for (int i = 0; i < groups; ++i) {
        single[i] = {};
        fill(cross[i], cross[i] + i, Delta{});
    }
    ll base = 0, shift[K]{};
    for (int i = 1; i <= n; ++i) {
        int x = a.a[i], y = b.a[i], u = owner[i];
        ll diff = price[y] - price[x];
        for (int v = 0; v < groups; ++v) {
            single[v].cost += shift[v] * price[x];
            if (u >= 0 && u != v) cross[max(u,v)][min(u,v)].cost += shift[v] * diff;
        }
        if (u >= 0) {
            single[u].cost += (base + shift[u]) * diff;
            shift[u] += len[y] - len[x];
        }
        base += len[x];
        if (i < n) edgeTerm(i);
    }
    int blocked = 0;
    for (int x = 1; x <= n; ++x) for (int y : succ[x]) {
        int u = owner[orderA[x]], v = owner[orderA[y]];
        if (u == v || min(u,v) < 0) {
            if (orderB[x] >= orderB[y]) blocked |= 1 << max(u,v);
            continue;
        }
        for (int i : {0,1}) for (int j : {0,1}) {
            if ((i ? orderB[x] : orderA[x]) < (j ? orderB[y] : orderA[y])) continue;
            if (u < v) forbid[u][i][j] |= 1 << v;
            else forbid[v][j][i] |= 1 << u;
        }
    }
    target = a.value();
    bestMask = 0;
    dfs(0,0,0,blocked,{});
    if (!bestMask) return;
    Route s = a;
    for (int i = 1; i <= n; ++i)
        if (owner[i] >= 0 && (bestMask >> owner[i] & 1)) s.a[i] = b.a[i];
    s.measure();
    if (s.cost <= budget) record(s);
}
} // namespace switches
