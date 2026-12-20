// Fixed four words only. Exhaustive relabelled parents through n=9.
#include <algorithm>
#include <array>
#include <cassert>
#include <iostream>
#include <numeric>
#include <string>
using namespace std;
using word = array<int, 13>;
using U = unsigned long long;
struct partition_dsu {
    word link;
    partition_dsu() { iota(link.begin(), link.end(), 0); }
    int get(int i) { return link[i] == i ? i : link[i] = get(link[i]); }
    void join(int a, int b) { link[get(b)] = get(a); }
};
struct mask_info {
    word pos;
    U inversions;
    bool valid, fit, strict, closed;
};
int n;
word b, succ, where, raw, groups, clusters, slot, lo, hi, parent;
int counts, ct;
bool alternate(int a, int b, int c, int d) {
    if (a > b)
        swap(a, b);
    if (c > d)
        swap(c, d);
    return (a < c && c < b && b < d) || (c < a && a < d && d < b);
}
int classes() {
    partition_dsu s, r, g;
    for (int j = 0; j <= n + 1; j++)
        where[b[j]] = j;
    for (int i = 0; i <= n; i++) {
        succ[i] = b[where[i] + 1] - 1;
        r.join(i, succ[i]);
        g.join(i, succ[i]);
        s.join(i, where[i]);
        for (int j = 0; j < i; j++) {
            if (alternate(i, succ[i], j, succ[j]))
                g.join(i, j);
            if (where[j] < where[i] && (where[j] > i || where[i] < j))
                s.join(i, j);
        }
        if (i != where[i] && i - 1 != where[i - 1])
            s.join(i, i - 1);
    }
    word map_slot{}, map_raw{}, map_group{}, binding{}, seen{};
    parent = {};
    int slots = 0;
    counts = ct = 0;
    for (int i = 0; i <= n; i++) {
        if (i == where[i])
            slot[i] = 0;
        else {
            int &id = map_slot[s.get(i)];
            if (!id)
                id = ++slots;
            slot[i] = id;
        }
        raw[i] = 0;
        if (succ[i] == i)
            continue;
        int &a = map_raw[r.get(i)];
        if (!a)
            a = 1 << counts++;
        raw[i] = a;
        int &u = map_group[g.get(i)];
        if (!u) {
            u = ++ct;
            lo[u] = i;
        }
        hi[u] = i;
    }
    int independent = 0;
    for (int i = 1; i <= ct; i++) {
        for (int j = 1; j < i; j++)
            if (lo[j] < lo[i] && hi[j] > hi[i])
                parent[i] = j;
        int d = where[lo[i]] - lo[i];
        assert(d == where[hi[i] + 1] - hi[i] - 1);
        if (!d)
            clusters[i] = ++independent;
        else {
            assert(parent[i]);
            clusters[i] = clusters[parent[i]];
        }
        groups[i] = 0;
    }
    assert(slots == independent);
    for (int i = 0; i <= n; i++)
        if (raw[i]) {
            int z = map_group[g.get(i)], w = clusters[z];
            groups[z] |= raw[i];
            int t = slot[i] ? slot[i] : slot[i + 1];
            assert(t);
            assert(!binding[w] || binding[w] == t);
            assert(!seen[t] || seen[t] == w);
            binding[w] = t;
            seen[t] = w;
        }
    for (int j = 1; j <= slots; j++)
        assert(binding[j] && seen[j]);
    return independent;
}
mask_info word_at(int m) {
    mask_info ans{};
    int x = 0;
    for (int i = 1; i <= n; i++) {
        x = (raw[x] & m ? succ[x] : x) + 1;
        if (x == n + 1)
            return ans;
        assert(!ans.pos[x]);
        ans.pos[x] = i;
    }
    assert((raw[x] & m ? succ[x] : x) == n);
    ans.valid = ans.fit = ans.strict = ans.closed = true;
    for (int i = 1; i <= n; i++) {
        int u = ans.pos[i];
        ans.fit &= min(i, where[i]) <= u && u <= max(i, where[i]);
        ans.strict &= u == i || u == where[i];
        for (int j = 1; j < i; j++)
            ans.inversions = ans.inversions * 2 + (ans.pos[j] > u);
    }
    for (int i = 1; i <= ct; i++)
        if ((m & groups[i]) != 0 && (m & groups[i]) != groups[i])
            ans.closed = false;
    return ans;
}
void printword(word w) {
    for (int i = 1; i <= n; i++)
        for (int j = 1; j <= n; j++)
            if (w[j] == i)
                cout << j;
}
// For a fixed price vector, compare the four exact weighted prefixes.
// No optimization or enumeration of output lengths is used.
word weighted(const word &pos, const word &price) {
    word result{}, ids{};
    for (int i = 1; i <= n; i++)
        ids[pos[i]] = i;
    int sum = 0;
    for (int j = 1; j <= n; j++) {
        sum += price[ids[j]];
        result[ids[j]] = sum;
    }
    return result;
}
struct observations {
    long long tested{}, zero{}, coplanar{}, parallel{}, positive{}, both_common{};
};
void inspect(int m, const mask_info &X, const mask_info &Y, bool first, bool second, int bits,
             observations &obs) {
    ++obs.tested;
    word A{}, p{}, B{}, x{}, y{};
    for (int i = 1; i <= n; i++) {
        p[i] = 1 + ((bits >> (i - 1)) & 1);
        A[i] = A[i - 1] + p[i];
    }
    B = weighted(where, p);
    x = weighted(X.pos, p);
    y = weighted(Y.pos, p);
    bool zero = true;
    word err{};
    for (int i = 1; i <= n; i++) {
        B[i] -= A[i];
        x[i] -= A[i];
        y[i] -= A[i];
        err[i] = B[i] - x[i] - y[i];
        zero &= err[i] == 0;
    }
    // Directly check both directional constancy constraints on the active tails.
    bool equalities = true;
    for (int i = 0; i <= n; i++)
        if (raw[i]) {
            const word &d = (raw[i] & m) ? y : x;
            equalities &= d[i] == d[succ[i]];
        }
    assert(equalities == zero);
    if (first || second) {
        assert(!zero);
        word prefix{};
        auto &seq = first ? Y.pos : X.pos;
        for (int i = 1; i <= n; i++)
            prefix[seq[i]] = p[i] * err[i];
        int run = 0, peak = 0;
        for (int i = 1; i <= n; i++) {
            run += prefix[i];
            peak = max(peak, run);
            assert(run >= 0);
        }
        assert(!run && peak > 0);
    }
    if (zero) {
        ++obs.zero;
        assert(n >= 7);
        if (n == 7) {
            assert(b[1] == 5 && b[2] == 2 && b[3] == 7 && b[4] == 4 && b[5] == 1 && b[6] == 6 &&
                   b[7] == 3);
            assert(p[1] == p[5] && p[3] == p[7]);
        }
    }
    // If z = alpha x + beta y, the two ratios can be computed from
    // disjoint old-edge gradients. Test integrality of both rho and 1/rho.
    int a = 0, b0 = 0, P = 0, Q = 0;
    bool planar = true;
    for (int j = 0; j <= n; j++) {
        int dx = x[j + 1] - x[j], dy = y[j + 1] - y[j], dz = B[j + 1] - B[j];
        assert(bool(dx) == bool(raw[j] & m));
        assert(bool(dy) == bool(raw[j] && !(raw[j] & m)));
        assert(bool(dz) == bool(raw[j]));
        if (!raw[j])
            continue;
        int s = dx ? dx : dy;
        int &num = dx ? a : b0, &den = dx ? P : Q;
        if (!den) {
            den = abs(s);
            num = s > 0 ? dz : -dz;
        } else if (den * dz != num * s)
            planar = false;
    }
    obs.both_common += first && second;
    if (!planar)
        return;
    ++obs.coplanar;
    assert(a && b0 && abs(a * Q + b0 * P - P * Q) == abs(a * b0));
    bool collide = a > 0 && b0 > 0 && a * Q + b0 * P > P * Q;
    bool parallel = (a == P && b0 > 0) || (b0 == Q && a > 0);
    assert(collide == parallel);
    if (parallel) {
        ++obs.parallel;
        assert(n >= 6);
        assert(!first || !second);
    }
    if (!zero)
        obs.positive += collide;
}
void run() {
    iota(b.begin(), b.end(), 0);
    long long pairs = 0, masks = 0, single = 0, closed = 0, exact = 0, nonclosed = 0, zeropos = 0,
              tightzero = 0;
    long long one = 0, mismatch = 0;
    observations unit{}, mixed{};
    auto sample = [&](string t, const auto &x, const auto &y) {
        cout << t << ' ';
        printword(where);
        cout << ' ';
        printword(x.pos);
        cout << ' ';
        printword(y.pos);
        cout << '\n';
    };
    do {
        ++pairs;
        int c = classes(), full = (1 << counts) - 1;
        mask_info table[64];
        assert(full < 64);
        for (int m = 0; m <= full; m++) {
            table[m] = word_at(m);
            ++masks;
            single += table[m].valid;
        }
        U all = table[full].inversions;
        int anchored = 0, ordered = 0;
        for (int m = 0; m <= full; m++) {
            auto &x = table[m], &y = table[full ^ m];
            if (!x.valid)
                continue;
            bool common = !(x.inversions & ~all);
            if (common && x.strict) {
                ++ordered;
                assert(x.closed);
            }
            if (x.closed) {
                ++anchored;
                assert(common);
                word labels{};
                bool same = true;
                U chosen = 0;
                for (int t = 1; t <= ct; t++) {
                    int side = 1 + bool(m & groups[t]), &flag = labels[clusters[t]];
                    if (flag && flag != side) {
                        if (same) {
                            // First unsynchronized level. An exposed extreme
                            // atom must violate its endpoint interval by this amount.
                            int d = where[lo[t]] - lo[t];
                            int u = d > 0 ? hi[t] : lo[t] + 1;
                            int e = where[u] - u - d;
                            assert(d * e < 0);
                            int q = x.pos[u];
                            assert(max(min(u, where[u]) - q, q - max(u, where[u])) ==
                                   min(abs(d), abs(e)));
                            ++mismatch;
                        }
                        same = false;
                    }
                    flag = side;
                    if (m & groups[t]) {
                        U d = table[groups[t]].inversions;
                        assert(!(chosen & d));
                        chosen |= d;
                    }
                }
                assert(same == x.fit && same == x.strict && x.inversions == chosen);
            }
            if (m >= full - m || !y.valid)
                continue;
            bool other = !(y.inversions & ~all);
            bool cons = common || other;
            bool pairlaw = !(x.inversions & y.inversions) && ((x.inversions | y.inversions) == all);
            assert(pairlaw == x.closed);
            bool poslaw = true;
            for (int i = 1; i <= n; i++) {
                int err = x.pos[i] + y.pos[i] - i - where[i];
                poslaw &= err == 0;
            }
            assert(!pairlaw || poslaw);
            if (cons)
                assert(pairlaw == poslaw);
            if (x.closed)
                continue;
            ++nonclosed;
            one += cons;
            if (poslaw) {
                if (!zeropos++)
                    sample("positions", x, y);
                if (x.fit && y.fit && !tightzero++)
                    sample("tight_positions", x, y);
            }
            inspect(m, x, y, common, other, 0, unit);
            if (n <= 8)
                for (int bits = 1; bits < (1 << n); ++bits)
                    inspect(m, x, y, common, other, bits, mixed);
        }
        assert(ordered == (1 << c));
        assert(anchored == (1 << ct));
        closed += anchored;
        exact += ordered;
    } while (next_permutation(b.begin() + 1, b.begin() + n + 1));
    cout << "n=" << n << " parents=" << pairs << " masks=" << masks << " single=" << single
         << " closed=" << closed << " intersection=" << exact << " outside=" << nonclosed
         << " one_common=" << one << " sum_positions=" << zeropos << " both_windows=" << tightzero
         << " unsynced=" << mismatch << '\n';
    for (auto [label, z] : {pair{"unit", unit}, pair{"binary_except_unit", mixed}})
        cout << label << " outside_checks=" << z.tested << " sums_preserved=" << z.zero
             << " coplanar=" << z.coplanar << " positive_parallel=" << z.parallel
             << " parallel_not_equal=" << z.positive << " two_common=" << z.both_common << '\n';
}
int main() {
    for (n = 1; n <= 9; n++)
        run();
}
