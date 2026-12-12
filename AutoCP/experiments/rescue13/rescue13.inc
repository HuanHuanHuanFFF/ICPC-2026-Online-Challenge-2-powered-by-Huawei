// Only enter after the first full V5 feasibility round still has no answer.
// Slots need not be consecutive. Freeze the complement, not the gaps.
namespace rescue13 {
using Slots = vector<int>;
vector<Slots> hard;

bool valid(const Route &s) {
    int at[N]{};
    for (int i = 1; i <= n; ++i) {
        int x = s.a[i];
        if (x < 1 || x > n || at[x] || i < lo[x] || i > hi[x]) return false;
        for (int y : pred[x]) if (!at[y]) return false;
        at[x] = i;
    }
    return true;
}

// Arc i->j iff the job currently at i fits slot j. Any feasible
// reassignment is a permutation, hence uses only arcs within SCCs.
vector<Slots> components() {
    bitset<N> reach[N], used;
    for (int i = 1; i <= n; ++i) {
        int x = cheapest.a[i];
        for (int j = lo[x]; j <= hi[x]; ++j) reach[i].set(j);
    }
    for (int k = 1; k <= n; ++k)
        for (int i = 1; i <= n; ++i) if (reach[i][k]) reach[i] |= reach[k];
    vector<Slots> result;
    for (int i = 1; i <= n; ++i) if (!used[i]) {
        Slots block;
        for (int j = i; j <= n; ++j) if (reach[i][j] && reach[j][i]) {
            block.push_back(j);
            used.set(j);
        }
        if (block.size() > 1) result.push_back(move(block));
    }
    sort(result.begin(), result.end(), [](const Slots &a, const Slots &b) {
        return a.size() < b.size();
    });
    return result;
}

// Exact interleaving DP. bins=0: keep only forced chains, otherwise
// sandwich several chains into each of 'bins' incumbent subsequences.
// Return false on state cap or timeout. Never commit a partial table.
bool weave(const Slots &slots, int bins, int cap, double until) {
    if (elapsed() >= until) return false;
    const auto &a = cheapest.a;
    int label[N]{}, step[N], at[N], left[N], right[N];
    int count = 0, states = 1;
    vector<int> seq[N];
    bitset<N> remaining;
    for (int t : slots) {
        int x = a[t], &g = label[chainPath::owner[x]];
        if (!g) g = bins ? 1 + rnd(bins) : 1 + count++;
        seq[g].push_back(x);
        remaining.set(x);
    }
    if (bins) count = bins;
    for (int j = 1; j <= count; ++j) {
        int radix = 1 + int(seq[j].size());
        if (states > cap / radix) return false;
        step[j] = states;
        states *= radix;
    }
    if (states == int(slots.size()) + 1) return true;
    ll outsideLen[N]{}, outsidePrice[N]{};
    for (int t = 1; t <= n; ++t) {
        int x = a[t];
        at[x] = t;
        outsideLen[t] = outsideLen[t-1] + (remaining[x] ? 0 : len[x]);
        outsidePrice[t] = outsidePrice[t-1] + (remaining[x] ? 0 : price[x]);
    }
    for (int t : slots) {
        int x = a[t];
        left[x] = lo[x];
        right[x] = hi[x];
        for (int y : pred[x]) if (!remaining[y]) left[x] = max(left[x], at[y]+1);
        for (int y : succ[x]) if (!remaining[y]) right[x] = min(right[x], at[y]-1);
    }
    vector<ll> dp(states, LLONG_MAX);
    vector<short> last(states);
    int digit[N]{}, used = 0;
    ll prefix = 0;
    dp[0] = 0;
    for (int id = 0; id+1 < states; ++id) {
        if (!(id & 2047) && elapsed() >= until) return false;
        if (dp[id] != LLONG_MAX) {
            int t = slots[used];
            ll l = prefix + outsideLen[t], p = outsidePrice[n] - outsidePrice[t];
            for (int j = 1; j <= count; ++j) if (digit[j] < int(seq[j].size())) {
                int x = seq[j][digit[j]];
                if (t < left[x] || t > right[x] || (before[x] & remaining).any()) continue;
                int next = id + step[j];
                ll v = dp[id] + l * price[x] + p * len[x];
                if (v < dp[next]) dp[next] = v, last[next] = short(x);
            }
        }
        // Increment mixed-radix counter, maintaining the set and prefix sum.
        for (int j = 1; j <= count; ++j) {
            if (digit[j] < int(seq[j].size())) {
                int x = seq[j][digit[j]++];
                remaining.reset(x);
                prefix += len[x];
                ++used;
                break;
            }
            for (int x : seq[j]) {
                remaining.set(x);
                prefix -= len[x];
                --used;
            }
            digit[j] = 0;
        }
    }
    if (dp.back() == LLONG_MAX) return false;
    Route r = cheapest;
    int id = states-1;
    for (auto i = slots.rbegin(); i != slots.rend(); ++i) {
        int x = r.a[*i] = last[id];
        id -= step[label[chainPath::owner[x]]];
    }
    if (!valid(r)) return false;
    r.measure();
    if (r.cost < cheapest.cost) record(r);
    return true;
}

void run(int pass, double until) {
    if (best.cost <= budget || elapsed() >= until) return;
    if (!pass) {
        if (!valid(cheapest)) return;
        chainPath::reverseOrder = false;
        chainPath::cover();
        hard.clear();
        for (const Slots &v : components()) {
            if (best.cost <= budget || elapsed() >= until) return;
            if (!weave(v, 0, 4800000, until)) hard.push_back(v);
        }
    }
    // Weak precedence: alternate global shuffles with exact subproblems.
    until = min(until, elapsed() + 0.085);
    for (int it = 0; it < 8; ++it) {
        for (const Slots &v : hard) {
            if (best.cost <= budget || elapsed() >= until) return;
            int m = int(v.size());
            if (it % 2 == 0) {
                weave(v, m <= 165 ? 3 : 2, 200000, until);
            } else {
                int k = min(m, 13);
                int l = rnd(m-k+1);
                Slots block(v.begin()+l, v.begin()+l+k);
                weave(block, 0, 8192, until);
            }
        }
    }
}
} // namespace rescue13
