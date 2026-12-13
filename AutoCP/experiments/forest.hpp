// Prefix AND/OR graph. Each split keeps exactly the anchor's prefix SET.
// The interval to its right may use the induced order of any donor, whose
// elements need not have been contiguous or even in the same slots.
namespace forest {
constexpr int H = 8, donors = 12;
struct Label {
    int last, quality, risk, parent, previous, donor;
    ll cost;
    double value;
};
struct List {
    Label v[H];
    int count;
    void insert(Label x) {
        for (int t = 0; t < count; ++t) {
            auto &y = v[t];
            if (y.last == x.last) {
                if (y.quality >= x.quality && y.cost <= x.cost && y.risk <= x.risk) return;
                if (x.quality >= y.quality && x.cost <= y.cost && x.risk <= y.risk) {
                    y = x;
                    return;
                }
            }
        }
        if (count < H) {
            v[count++] = x;
            return;
        }
        // Truncation is heuristic. Protect the cheapest prefix; among the
        // others drop the lowest linearized score.
        int cheap = -1;
        for (int t = 0; t < count; ++t)
            if (v[t].cost <= (cheap < 0 ? x.cost : v[cheap].cost)) cheap = t;
        int drop = -1;
        double low = (cheap < 0 ? INF : x.value);
        for (int t = 0; t < count; ++t) if (t != cheap) {
            double z = v[t].value;
            if (z < low) drop = t, low = z;
        }
        if (drop >= 0) v[drop] = x;
    }
};
List dp[N];
int rankOf[donors][N];
ll prefix[N];

// All inputs are permutations obeying the DAG. The anchor must also satisfy
// its windows. Donors may exceed the budget. Keep the incumbent externally.
void combine(Route anchor, const vector<Route> &pool, int radius, double until) {
    int k = min(int(pool.size()), donors);
    const double inv = 1. / max(1, best.quality);
    for (int j = 1; j <= n; ++j) {
        prefix[j] = prefix[j - 1] + len[anchor.a[j]];
        dp[j].count = 0;
        for (int t = 0; t < k; ++t) rankOf[t][pool[t].a[j]] = j;
    }
    dp[0].count = 1;
    dp[0].v[0] = {0, qsum, 0, 0, 0, 0, fixedCost, qsum * inv - double(fixedCost) / budget};
    for (int l = 1; l <= n; ++l) {
        if ((l & 7) == 0 && elapsed() >= until) return;
        const auto &left = dp[l - 1];
        auto attach = [&](int t, int r, int first, int last, ll cost, int g, int riskSum) {
            for (int i = 0; i < left.count; ++i) {
                const Label &x = left.v[i];
                if (x.cost + cost > budget) continue;
                auto e = edge[x.last][first];
                int quality = x.quality + g + e.gain, risk = x.risk + riskSum + e.risk;
                double val = quality * inv - risk * 2e-6 - (x.cost + cost) / double(budget);
                dp[r].insert({last,quality,risk,i,l-1,t,x.cost+cost,val});
            }
        };
        int x = anchor.a[l];
        attach(-1, l, x, x, prefix[l - 1] * price[x], 0, 0);
        int stop = min(n, l + radius - 1);
        for (int t = 0; t < k; ++t) {
            int seq[N], gain = 0, risk = 0, early = 0;
            ll cost = 0;
            bool differs = false, impossible = false;
            for (int r = l; r <= stop; ++r) {
                int y = anchor.a[r], j = r;
                ll restLen = 0, restPrice = 0;
                // Inserting the next member only displaces a suffix to the right.
                while (j > l && rankOf[t][seq[j-1]] > rankOf[t][y]) {
                    int u = seq[j-1];
                    if (j > hi[u]) { impossible = true; break; }
                    if (j == lo[u]) --early;
                    restLen += len[u];
                    restPrice += price[u];
                    seq[j--] = u;
                }
                if (impossible || j > hi[y]) break;
                if (j < lo[y]) ++early;
                int u = j == l ? 0 : seq[j - 1], v = j == r ? 0 : seq[j + 1];
                seq[j] = y;
                cost += (prefix[r - 1] - restLen) * price[y] + len[y] * restPrice;
                gain += edge[u][y].gain + edge[y][v].gain - edge[u][v].gain;
                risk += edge[u][y].risk + edge[y][v].risk - edge[u][v].risk;
                differs |= j != r;
                if (!early && differs) attach(t, r, seq[l], seq[r], cost, gain, risk);
            }
        }
    }
    for (int z = 0; z < dp[n].count; ++z) {
        const auto &x = dp[n].v[z];
        if (!x.quality || log(double(x.quality)) - 2e-6*x.risk - double(x.cost)/budget <= bestValue) continue;
        Route s = anchor;
        int label = z;
        for (int r = n; r > 0;) {
            auto v = dp[r].v[label];
            if (v.donor >= 0) {
                auto rank = rankOf[v.donor];
                sort(s.a.begin()+v.previous+1, s.a.begin()+r+1,
                     [rank](int a,int b){ return rank[a] < rank[b]; });
            }
            r = v.previous;
            label = v.parent;
        }
        s.measure();
        if (s.cost == x.cost && s.risk == x.risk && s.quality == x.quality) record(s);
    }
}
} // namespace forest
