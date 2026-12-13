// CF2291A, local experiment: Divide and Concur on positions, order and adjacency.
// Insert before optimizeRoute() in V4.1. No state of the relaxation is output.
namespace concur {
constexpr double bitWeight = 0.0625;
struct Var {
    double x, y;
    double reflected() const { return 2 * y - x; }
    void update(double z) { x += z - y; }
};
struct Link {
    Var pairValue, out, in, global;
    double gain, risk;
};
struct Pair {
    int i, j;
    Var left, right, inverse, global;
    double dc;
    unsigned mask;
};
vector<Pair> pairs;
Link arcs[N][N];
Var sorter[N];
double position[N], shadow[N][N], scale, gain0, risk0, constant;
double gg, gr, rr, cc;

void setup(const Route &s, double disturbance) {
    pairs.clear();
    cur = s;
    refresh(1, n);
    scale = max(1., qsum + (n - 1) * 100000.);
    constant = double(fixedCost) / budget;
    gain0 = risk0 = gg = gr = rr = cc = 0;
    const double norm = 1. / (n * (n - 1));
    auto jitter = [&] { return disturbance * (rnd(65536) / 32768. - 1.); };
    for (int i = 1; i <= n; ++i) {
        position[i] = double(pos[i]) / n;
        sorter[i].x = position[i] + jitter() / 16;
        for (int j = 1; j <= n; ++j) if (i != j) {
            Link &e = arcs[i][j];
            e.gain = edge[i][j].gain / scale;
            e.risk = edge[i][j].risk * 2e-6;
            gain0 += norm * e.gain;
            risk0 += norm * e.risk;
            double z = (pos[i] + 1 == pos[j]);
            e.pairValue.x = z + jitter();
            e.global.x = z;
            e.in.x = e.out.x = z + jitter();
        }
    }
    for (int i = 1; i <= n; ++i)
        for (int j = 1; j <= n; ++j) if (i != j) {
            Link &e = arcs[i][j];
            e.gain -= gain0;
            e.risk -= risk0;
            gg += e.gain * e.gain / bitWeight;
            gr += e.gain * e.risk / bitWeight;
            rr += e.risk * e.risk / bitWeight;
        }
    for (int u = 1; u <= n; ++u) for (int v = 1; v < u; ++v) {
        int i = u, j = v;
        if (len[i] * price[j] > len[j] * price[i]) swap(i, j);
        constant += double(len[i] * price[j]) / budget;
        Pair p{};
        p.i = i;
        p.j = j;
        p.left.x = position[i] + jitter() / 16;
        p.right.x = position[j] + jitter() / 16;
        p.inverse.x = p.global.x = (pos[i] > pos[j]);
        p.dc = (len[j] * price[i] - len[i] * price[j]) / double(budget);
        cc += p.dc * p.dc / bitWeight;
        auto allow = [&](int x, int y) {
            if (before[x][y]) return 0u;
            unsigned mask = 0;
            if (lo[x] + 1 <= hi[y] && hi[x] + 1 >= lo[y] &&
                (after[x] & before[y]).none()) mask |= 1;
            if (lo[x] + 2 <= hi[y]) mask |= 2;
            return mask;
        };
        p.mask = allow(i,j) | (allow(j,i) << 2);
        pairs.push_back(p);
    }
}

// Local factor: the four allowed differences are +1, >=2, -1, <=-2.
void relation(Pair &p) {
    Var &z = arcs[p.i][p.j].pairValue, &w = arcs[p.j][p.i].pairValue;
    double d = p.right.x - p.left.x, unit = 1. / n;
    double reverse = bitWeight * (1 - 2 * p.inverse.x);
    double shifts[4] = {unit - d, max(0., 2 * unit - d),
                        -unit - d, min(0., -2 * unit - d)};
    double score[4] = {bitWeight * (1 - 2 * z.x), 0,
                       reverse + bitWeight * (1 - 2 * w.x), reverse};
    double low = INF;
    int k = 0;
    for (int t = 0; t < 4; ++t) if (p.mask >> t & 1) {
        double value = score[t] + 0.5 * shifts[t] * shifts[t];
        if (value < low) low = value, k = t;
    }
    p.left.y = p.left.x - 0.5 * shifts[k];
    p.right.y = p.right.x + 0.5 * shifts[k];
    p.inverse.y = k >= 2;
    z.y = k == 0;
    w.y = k == 2;
}

// Global degree count, exact log threshold, and cost budget in three statistics.
// The coefficients for the adjacency count have already been eliminated.
bool project(double target) {
    double sum = 0, x0 = qsum / scale + gain0 * (n - 1);
    double u0 = risk0 * (n - 1), c0 = constant;
    for (const auto &p : pairs) {
        c0 += p.global.x * p.dc;
        for (auto e : {&arcs[p.i][p.j], &arcs[p.j][p.i]}) {
            sum += e->global.x;
            x0 += e->global.x * e->gain;
            u0 += e->global.x * e->risk;
        }
    }
    double equal = (n - 1 - sum) / (n * (n - 1));
    auto root = [&](double mu) {
        double a = x0 - mu * gr;
        double d = sqrt(a*a + 4 * mu * gg);
        return a >= 0 ? 0.5 * (a + d) : (2 * mu * gg) / (d - a);
    };
    auto meets = [&](double mu) {
        double x = root(mu);
        if (x < 1e-14) return false;
        double u = u0 + mu * (gr / x - rr);
        return log(x) - u - min(1., c0 - mu * cc) >= target;
    };
    double mu = 0;
    if (!meets(0)) {
        double l = 0;
        mu = 1;
        while (mu < 1e9 && !meets(mu)) mu *= 2;
        if (!meets(mu)) return false;
        for (int it = 0; it < 35; ++it) {
            double mid = 0.5 * (l + mu);
            if (meets(mid)) mu = mid;
            else l = mid;
        }
    }
    double lambda = cc > 1e-25 ? max(mu, (c0 - 1) / cc) : mu;
    double x = root(mu);
    if (!(x > 0)) return false;
    for (auto &p : pairs) {
        p.global.y = p.global.x - lambda * p.dc / bitWeight;
        for (auto e : {&arcs[p.i][p.j], &arcs[p.j][p.i]})
            e->global.y = e->global.x + equal + mu * (e->gain / x - e->risk) / bitWeight;
    }
    return true;
}

void step() {
    int ids[N];
    iota(ids, ids + n, 1);
    sort(ids, ids + n, [](int a,int b){ return sorter[a].x < sorter[b].x; });
    for (int i = 1; i <= n; ++i) {
        sorter[ids[i-1]].y = double(i) / n;
        double left = lo[i] > 1 ? -INF : 0.5;
        double right = hi[i] < n ? -INF : 0.5;
        int a = 0, b = 0;
        for (int j = 1; j <= n; ++j) if (i != j) {
            Var &u = arcs[j][i].in, &v = arcs[i][j].out;
            u.y = v.y = 0;
            if (u.x > left) left = u.x, a = j;
            if (v.x > right) right = v.x, b = j;
        }
        if (a) arcs[a][i].in.y = 1;
        if (b) arcs[i][b].out.y = 1;
    }
    for (int i = 1; i <= n; ++i) position[i] = (n - 1) * sorter[i].reflected();
    for (auto &p : pairs) {
        relation(p);
        position[p.i] += p.left.reflected();
        position[p.j] += p.right.reflected();
    }
    for (int i = 1; i <= n; ++i) {
        position[i] = clamp(position[i] / (2 * (n - 1)), double(lo[i])/n, double(hi[i])/n);
        sorter[i].update(position[i]);
    }
    for (auto &p : pairs) {
        p.left.update(position[p.i]);
        p.right.update(position[p.j]);
        double y = clamp(0.5 * (p.inverse.reflected() + p.global.reflected()), 0., 1.);
        p.inverse.update(y);
        p.global.update(y);
        for (int t = 0; t < 2; ++t) {
            int i = t ? p.j : p.i, j = t ? p.i : p.j;
            auto &e = arcs[i][j];
            double z = 0.25 * (e.pairValue.reflected() + e.in.reflected() +
                               e.out.reflected() + e.global.reflected());
            z = shadow[i][j] = clamp(z, 0., 1.);
            e.pairValue.update(z);
            e.in.update(z);
            e.out.update(z);
            e.global.update(z);
        }
    }
}

// Recover a DAG extension with window deadlines. Never round the budget check.
bool decode(double mix) {
    int degree[N], cnt[N]{};
    for (int i = 1; i <= n; ++i) {
        degree[i] = int(pred[i].size());
        ++cnt[hi[i]];
    }
    Route s;
    for (int k = 1; k <= n; ++k) {
        int stop = k, free = 0;
        for (; stop <= n; ++stop) {
            free += 1 - cnt[stop];
            if (!free) break;
        }
        int pick = 0;
        double top = -INF;
        for (int i = 1; i <= n; ++i) {
            if (degree[i] || lo[i] > k || hi[i] > stop) continue;
            double v = -position[i] + mix * shadow[s.a[k-1]][i];
            if (v > top) pick = i, top = v;
        }
        if (!pick || hi[pick] < k) return false;
        s.a[k] = pick;
        degree[pick] = -1;
        --cnt[hi[pick]];
        for (int j : succ[pick]) --degree[j];
    }
    s.measure();
    if (s.cost > budget) return false;
    record(s);
    return true;
}
} // namespace concur
