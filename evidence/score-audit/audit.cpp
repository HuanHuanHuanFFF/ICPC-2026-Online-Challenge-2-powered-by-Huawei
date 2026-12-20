// Includes the original translation unit through a generated macro-cleaning header.
// The contest entry point, constructors and search loops are never called.
#include "gale.hpp"
#include <fstream>
#include <iostream>
#include <random>
#include <sstream>
#include <tuple>

namespace check {
struct Stats {
    ll graphs{}, orders{}, structural{}, legal{}, words{}, starts{}, tightened{}, removed{};
    ll moves{}, allowed{}, cache{}, equal{}, plus1{}, bf{}, fb{}, pairs{}, contacts{}, crossed{};
    ll packed{}, paths{}, duplicates{};
    void print() const {
        cout << "graphs=" << graphs << " orders=" << orders << " structural=" << structural
             << " legal=" << legal << " words=" << words << " starts=" << starts
             << " tightened=" << tightened << " removed=" << removed << "\n"
             << "moves=" << moves << " allowed=" << allowed << " cache=" << cache
             << " at_budget=" << equal << " over_by_one=" << plus1 << " bf=" << bf << " fb=" << fb
             << " duplicate_checks=" << duplicates << "\n"
             << "pairs=" << pairs << " contacting=" << contacts << " alternating=" << crossed
             << " packed=" << packed << " paths=" << paths << "\n";
    }
} stats;

struct Task {
    int q, o, p, out, l, r;
};
struct Score {
    ll c{};
    int g{}, e{};
    bool ok = true;
};
struct Case {
    int size, l0;
    ll budget;
    Task task[zJ];
    int gain[zJ][zJ], risk[zJ][zJ];
    vector<pair<int, int>> dag;
    string text;
} raw;
ofstream records;

[[noreturn]] void fail(const char *what, int at) {
    cerr << "FAIL " << what << " line=" << at << " graph=" << stats.graphs << " n=" << n << "\n"
         << raw.text.substr(0, 2500) << "\n";
    for (int i = 1; i <= n; ++i)
        cerr << cur.a[i] << ' ';
    cerr << "\n";
    exit(1);
}
#define REQUIRE(test)                                                                                   \
    do {                                                                                                \
        if (!(test))                                                                                    \
            fail(#test, __LINE__);                                                                      \
    } while (0)

// Independent original task-by-task propagation. No tightened windows, prefix
// caches, transitive closure or internal baseline cost appear here.
Score judge(const int *a) {
    int pos[zJ];
    fill_n(pos, n + 1, 0);
    Score s;
    ll tokens = raw.l0;
    for (int i = 1; i <= n; ++i) {
        int x = a[i];
        REQUIRE(1 <= x && x <= n);
        const auto &h = raw.task[x];
        if (pos[x] || i < h.l || i > h.r)
            s.ok = false;
        pos[x] = i;
        s.c += tokens * h.p + ll(h.out) * h.o;
        tokens += h.o;
        s.g += h.q;
        if (i > 1) {
            s.g += raw.gain[a[i - 1]][x];
            s.e += raw.risk[a[i - 1]][x];
        }
    }
    for (auto [x, y] : raw.dag)
        if (pos[x] >= pos[y])
            s.ok = false;
    return s;
}
void check_value(ab &s, Score truth) {
    REQUIRE(s.c == truth.c && s.g == truth.g && s.e == truth.e);
    REQUIRE(s.value() == bT::value(s.c, s.g, s.e));
    REQUIRE(ao::aN(s) == truth.ok);
    REQUIRE(bT::fK(s) == (truth.ok && truth.c <= raw.budget));
}
void check_cache() {
    int O = 0, P = 0;
    for (int i = 1; i <= n; ++i) {
        int x = cur.a[i];
        const auto &h = qf[x];
        O += raw.task[x].o;
        P += raw.task[x].p;
        REQUIRE(po[i] == O && pp[i] == P && ix[x] == i);
        REQUIRE(sl[i] == i - h.l && sr[i] == h.r - i);
        int left = h.l, right = h.r;
        for (int y : h.aX)
            left = max(left, ix[y] + 1);
        for (int y : h.suc)
            right = min(right, ix[y] - 1);
        REQUIRE(le(x) == left && ri(x) == right);
    }
    for (int i = 0; i <= n; ++i) {
        int x = cur.a[i], y = cur.a[i + 1];
        REQUIRE(cU[i].g == raw.gain[x][y] && cU[i].e == raw.risk[x][y]);
    }
    ++stats.cache;
}
void hard_budget(const cK &m, const Score &s) {
    if (s.c < cur.c)
        return;
    bool rotate = m.b == m.c;
    bool swap_two = !rotate && m.a + 1 == m.b && m.c + 1 == m.d;
    if (!rotate && !swap_two)
        return;
    ll save = zR;
    for (int excess = 0; excess <= int(s.c > cur.c); ++excess) {
        zR = s.c - excess;
        eU probe{};
        probe.ap = probe.second = -1.e100;
        // All non-budget weights are zero. This calls a gate on a prescribed
        // tuple of indices and records whether it reaches db().
        if (rotate) {
            probe.bf<false>(m.a, m.b, m.d);
            ++stats.bf;
        } else {
            probe.fb<false>(m.b, m.d);
            ++stats.fb;
        }
        REQUIRE((probe.ap > -1.e99) == (excess == 0));
        if (excess)
            ++stats.plus1;
        else
            ++stats.equal;
    }
    zR = save;
}
void move_case(int a, int b, int c, int d) {
    // The independent new order is built by concatenation.
    int seq[zJ], k = 0;
    for (auto [i, j] : {pair{0, a}, pair{c, d}, pair{b, c}, pair{a, b}, pair{d, n}})
        for (int h = i + 1; h <= j; ++h)
            seq[++k] = cur.a[h];
    auto s = judge(seq);
    cK m{a, b, c, d, 0, {}};
    m.g3();
    ++stats.moves;
    REQUIRE(m.ok() == s.ok);
    REQUIRE(cur.c + m.dc == s.c && cur.e + m.dx.e == s.e && cur.g + m.dx.g == s.g);
    if (!s.ok)
        return;
    hard_budget(m, s);
    ++stats.allowed;
    m.apply();
    REQUIRE(equal(cur.a + 1, cur.a + n + 1, seq + 1));
    check_value(cur, s);
    check_cache();
    cK undo{a, a + d - c, a + d - b, d, 0, {}};
    REQUIRE(undo.ok());
    undo.g3();
    REQUIRE(undo.dc == -m.dc && undo.dx.g == -m.dx.g && undo.dx.e == -m.dx.e);
    undo.apply();
    check_cache();
}
void all_moves() {
    for (int a = 0; a < n; ++a)
        for (int b = a + 1; b < n; ++b)
            for (int c = b; c < n; ++c)
                for (int d = c + 1; d <= n; ++d)
                    move_case(a, b, c, d);
}
void check_pair(const b8::cx &x, const b8::cx &y) {
    if (b8::f0(x, y))
        return;
    auto [dc, dge] = b8::ig(cur, x, y);
    ab z = cur;
    for (auto w : {x, y})
        for (int j = 0; j < w.k; ++j)
            swap(z.a[w.i + j], z.a[w.j + j]);
    const auto s = judge(z.a);
    REQUIRE(cur.c + dc == s.c && cur.e + dge.e == s.e && cur.g + dge.g == s.g);
    ++stats.pairs;
    stats.crossed += ((x.i < y.i && y.i < x.j) != (x.i < y.j && y.j < x.j));
    bool touch = false;
    for (int i : {x.i, x.j})
        for (int j : {y.i, y.j})
            touch |= (i + x.k == j || j + y.k == i);
    stats.contacts += touch;
}
void pair_probes(mt19937 &rng) {
    ll O[zJ], P[zJ];
    for (int i = 0; i <= n; ++i)
        O[i] = po[i], P[i] = pp[i];
    if (n <= 10) {
        vector<b8::cx> moves;
        for (int w = 1; 2 * w < n; ++w)
            for (int i = 1; i <= n - 2 * w; ++i)
                for (int j = i + w + 1; j <= n - w + 1; ++j) {
                    auto z = b8::fY(cur, O, P, i, j, w);
                    for (const auto &x : moves)
                        check_pair(x, z);
                    moves.push_back(z);
                }
    } else {
        auto one = [&]() {
            int w = 1 + rng() % min(34, (n - 1) / 2);
            int i = 1 + rng() % (n - 2 * w);
            int j = i + w + 1 + rng() % (n - 2 * w - i + 1);
            return b8::fY(cur, O, P, i, j, w);
        };
        for (int h = 0; h < 2000; ++h) {
            auto x = one();
            auto y = one();
            check_pair(x, y);
        }
    }
}
void packed_probes(mt19937 &rng) {
    if (n < 2)
        return;
    dt::aU = cur;
    for (bool reverse : {false, true}) {
        dt::ej = reverse;
        dt::cY();
        for (int rep = 0; rep < 5; ++rep) {
            auto state = dt::GA[0];
            array<int, zJ> order{}, target{};
            iota(order.begin() + 1, order.begin() + n + 1, 1);
            if (rep == 1)
                std::reverse(order.begin() + 1, order.begin() + n + 1);
            if (rep >= 2)
                for (int i = n; i > 1; --i)
                    swap(order[i], order[1 + rng() % i]);
            ll sum = cur.c;
            for (int t = 1; t <= n; ++t) {
                const int k = order[t];
                int O = 0, P = 0;
                for (int j = 1; j < k; ++j)
                    if (state.an.bQ(j)) {
                        const auto &h = raw.task[cur.a[dt::rk(j)]];
                        O += h.o;
                        P += h.p;
                    }
                if (reverse)
                    swap(O, P);
                auto code = dt::before(state, k);
                REQUIRE(int(code) == O && int(code >> 32) == P);
                sum += ll(int(dt::op[k])) * P - ll(O) * int(dt::op[k] >> 32);
                target[dt::rk(t)] = cur.a[dt::rk(k)];
                state.an.g2(k);
                for (int i = (k >> 5) + 1; i <= n / 32; ++i)
                    state.aX[i] -= dt::op[k];
                ++stats.packed;
            }
            REQUIRE(sum == judge(target.data()).c);
            ++stats.paths;
        }
    }
}

int fixed3(string x) {
    auto i = x.find('.');
    if (i == string::npos)
        return stoi(x) * 1000;
    string digits = x.substr(i + 1);
    digits.resize(3, '0');
    return stoi(x.substr(0, i)) * 1000 + stoi(digits);
}
void parse_fixture(const char *filename) {
    ifstream f(filename);
    f >> raw.size >> raw.l0 >> raw.budget;
    for (int i = 1; i <= raw.size; ++i) {
        auto &h = raw.task[i];
        string q;
        f >> q >> h.o >> h.p >> h.out;
        h.q = fixed3(q);
    }
    for (auto mat : {raw.gain, raw.risk})
        for (int i = 1; i <= raw.size; ++i)
            for (int j = 1; j <= raw.size; ++j) {
                string u;
                f >> u;
                mat[i][j] = fixed3(u);
            }
    int count;
    f >> count;
    raw.dag.resize(count);
    for (auto &[x, y] : raw.dag)
        f >> x >> y;
    for (int i = 1; i <= raw.size; ++i)
        f >> raw.task[i].l >> raw.task[i].r;
    REQUIRE(f && freopen(filename, "r", stdin));
}
void read_case() {
    nt = 0;
    Zg = 0;
    dR = 0;
    for (int i = 1; i <= raw.size; ++i) {
        qf[i] = {};
        ca[i].reset();
        aL[i].reset();
        dl[i] = 0;
    }
    ::read();
    REQUIRE(n == raw.size && zR == raw.budget && m == int(raw.dag.size()));
    ll base = 0;
    int Q = 0;
    for (int i = 1; i <= n; ++i) {
        auto &h = raw.task[i];
        REQUIRE(h.o == qf[i].o && h.p == qf[i].p);
        base += ll(raw.l0) * h.p + ll(h.out) * h.o;
        Q += h.q;
        for (int j = 1; j <= n; ++j)
            REQUIRE(za[i][j].g == raw.gain[i][j] && za[i][j].e == raw.risk[i][j]);
    }
    REQUIRE(dR == base && Zg == Q);
    ++stats.graphs;
}
void large_word_probes() {
    bool wide = raw.dag.empty(), chain = true;
    bool edge[zJ]{};
    for (auto [x, y] : raw.dag)
        if (x + 1 == y)
            edge[x] = true;
    for (int i = 1; i <= n; ++i) {
        wide &= raw.task[i].l == 1 && raw.task[i].r == n;
        if (i < n)
            chain &= edge[i];
    }
    if (!wide && !chain)
        return;
    int last = 0;
    for (int k : {1, 2, 3, 31, 32, 33, 63, 64, 65, 127, n}) {
        if (k > n || k <= last)
            continue;
        last = k;
        for (int i = 1; i + k - 1 <= n; ++i) {
            auto actual = bl::bI(cur.a + i, k);
            bitset<zJ> expected;
            for (int j = 1; j + k - 1 <= n; ++j)
                if (wide || j == i)
                    expected.set(j);
            REQUIRE(expected == actual);
            ++stats.words;
            stats.starts += actual.count();
        }
    }
    REQUIRE(hJ::gn(1e90));
}
void fixture(const char *filename) {
    parse_fixture(filename);
    read_case();
    if (n <= 6) {
        int x = 1, order[zJ]{};
        bitset<zJ> structural, within;
        iota(order + 1, order + n + 1, 1);
        do {
            auto s = judge(order);
            int i = int(find(order + 1, order + n + 1, x) - order);
            if (s.ok)
                structural.set(i);
            if (s.ok && s.c <= zR)
                within.set(i);
        } while (next_permutation(order + 1, order + n + 1));
        REQUIRE(bl::bI(&x, 1) == structural);
        REQUIRE(hJ::gn(1e90));
        cout << "task=1 structural_starts=";
        for (int i = 1; i <= n; ++i)
            if (structural[i])
                cout << i;
        cout << " budget_starts=";
        for (int i = 1; i <= n; ++i)
            if (within[i])
                cout << i;
        cout << " hull=" << qf[x].l << ".." << qf[x].r << "\n";
    }
    am.c = 1LL << 62;
    iota(cur.a + 1, cur.a + n + 1, 1);
    for (;;) {
        auto s = judge(cur.a);
        cur.assess();
        check_value(cur, s);
        ++stats.orders;
        if (s.ok) {
            ++stats.structural;
            stats.legal += s.c <= zR;
            retain();
            if (!ak && s.c > zR) {
                REQUIRE(am.c > zR);
                auto stale = cur;
                stale.c = zR;
                REQUIRE(bT::fK(stale));
                cout << "precondition_probe fallback_over_budget=1 stale_cost_accepted=1\n";
            }
        }
        printf("start=%d C=%lld g=%d e=%d valid=%d value=%a selected=%d", cur.a[1], cur.c, cur.g, cur.e,
               int(bT::fK(cur)), cur.value(), ah.a[1]);
        if (n <= 6) {
            cout << " order=";
            for (int i = 1; i <= n; ++i)
                cout << cur.a[i];
            cout << " retained=";
            for (int i = 1; i <= n; ++i)
                cout << ah.a[i];
            cout << "\n";
            if (!next_permutation(cur.a + 1, cur.a + n + 1))
                break;
        } else {
            cout << "\n";
            if (cur.a[1] != 1)
                break;
            reverse(cur.a + 1, cur.a + n + 1);
        }
    }
    iota(cur.a + 1, cur.a + n + 1, 1);
    cur.assess();
    if (judge(cur.a).ok && cur.c <= zR) {
        if (n > 10)
            large_word_probes();
        i2::fB();
        reset();
        check_cache();
        mt19937 rng(2291);
        if (n <= 10)
            all_moves();
        else {
            move_case(0, 1, 1, n);
            move_case(0, n / 4, 3 * n / 4, n);
            for (int z = 0; z < 1000; ++z) {
                int a = rng() % (n - 1), b = a + 1 + rng() % (n - 1 - a), d = b + 1 + rng() % (n - b);
                int c = b + rng() % (d - b);
                move_case(a, b, c, d);
            }
        }
        pair_probes(rng);
        packed_probes(rng);
    }
}
// All tiny inputs contain the identity as a legal reference ordering. The
// identity convention exhausts satisfiable windows and DAGs up to relabeling.
string token(int x) { return to_string(x / 1000) + "." + to_string(x % 1000 + 1000).substr(1); }
void tiny(int size, int windows, int edges, mt19937 &rng) {
    raw.size = size;
    raw.l0 = 200000;
    raw.dag.clear();
    ll tokens = raw.l0;
    raw.budget = 0;
    for (int i = 1; i <= size; ++i) {
        auto &h = raw.task[i];
        h = {int(rng() % 100001), int(i % 2 ? 50000 : 0), int(1 + rng() % 10000), 10000, 1, 1};
        h.l = 1 + windows % i;
        windows /= i;
        h.r = i + windows % (size - i + 1);
        windows /= size - i + 1;
        raw.budget += tokens * h.p + ll(h.o) * h.out;
        tokens += h.o;
        for (int j = i + 1; j <= size; ++j) {
            if (edges & 1)
                raw.dag.emplace_back(i, j);
            edges >>= 1;
        }
        for (int j = 1; j <= size; ++j) {
            raw.gain[i][j] = i == j ? 0 : int(rng() % 100001);
            raw.risk[i][j] = i == j ? 0 : int(rng() % 1001);
        }
    }
    ostringstream out;
    out << size << " " << raw.l0 << " " << raw.budget << " ";
    for (int i = 1; i <= size; ++i) {
        auto h = raw.task[i];
        out << token(h.q) << " " << h.o << " " << h.p << " " << h.out << " ";
    }
    for (auto mat : {raw.gain, raw.risk})
        for (int i = 1; i <= size; ++i)
            for (int j = 1; j <= size; ++j)
                out << token(mat[i][j]) << " ";
    out << raw.dag.size() << " ";
    for (auto [x, y] : raw.dag)
        out << x << " " << y << " ";
    for (int i = 1; i <= size; ++i)
        out << raw.task[i].l << " " << raw.task[i].r << " ";
    raw.text = out.str();
    records << raw.text << "\n";
    REQUIRE(raw.text.size() < sizeof hM::cw);
    hM::x = 0;
    hM::y = raw.text.size();
    memcpy(hM::cw, raw.text.data(), raw.text.size());
    read_case();
    cur = ab{};
    iota(cur.a + 1, cur.a + n + 1, 1);
    int bound = 1;
    for (int i = 1; i <= n; ++i)
        bound *= n + 1;
    vector<unsigned> expected(bound);
    // Includes all over-budget structural witnesses for the block window gate.
    do {
        auto s = judge(cur.a);
        cur.assess();
        check_value(cur, s);
        ++stats.orders;
        if (!s.ok)
            continue;
        ++stats.structural;
        stats.legal += s.c <= zR;
        for (int i = 1; i <= n; ++i) {
            int id = 0;
            for (int j = i; j <= n; ++j) {
                id = id * (n + 1) + cur.a[j];
                expected[id] |= 1u << i;
            }
        }
    } while (next_permutation(cur.a + 1, cur.a + n + 1));
    do {
        int id = 0;
        for (int k = 1; k <= n; ++k) {
            id = id * (n + 1) + cur.a[k];
            if (!is_sorted(cur.a + k + 1, cur.a + n + 1))
                continue;
            auto actual = bl::bI(cur.a + 1, k);
            REQUIRE(actual == bitset<zJ>(expected[id]));
            ++stats.words;
            stats.starts += actual.count();
        }
    } while (next_permutation(cur.a + 1, cur.a + n + 1));
    REQUIRE(hJ::gn(1e90));
    for (int x = 1; x <= n; ++x) {
        REQUIRE(qf[x].l == __builtin_ctz(expected[x]));
        REQUIRE(qf[x].r == 31 - __builtin_clz(expected[x]));
        stats.tightened += (qf[x].l > raw.task[x].l || qf[x].r < raw.task[x].r);
    }
    i2::cQ = 0;
    i2::fB();
    stats.removed += i2::cQ;
    if (n > 1) {
        cur.a[2] = cur.a[1];
        REQUIRE(!ao::aN(cur) && !bT::fK(cur));
        ++stats.duplicates;
        cur.a[2] = 2;
    }
    do {
        auto s = judge(cur.a);
        cur.assess();
        check_value(cur, s);
        if (!s.ok || s.c > zR)
            continue;
        ::reset();
        check_cache();
        all_moves();
        pair_probes(rng);
    } while (next_permutation(cur.a + 1, cur.a + n + 1));
}
void exhaustive() {
    mt19937 rng(2291);
    int factorial = 1;
    for (int size = 1; size <= 4; ++size) {
        factorial *= size;
        for (int w = 0; w < factorial * factorial; ++w)
            for (int e = 0; e < (1 << (size * (size - 1) / 2)); ++e)
                tiny(size, w, e, rng);
    }
    cout << "exhaustive n<=4\n";
    stats.print();
    stats = {};
    for (int size : {5, 6}) {
        factorial *= size;
        for (int r = 0; r < 48; ++r) {
            int w = rng() % (factorial * factorial), e = rng() % (1 << (size * (size - 1) / 2));
            tiny(size, w, e, rng);
        }
        int wide = 0;
        for (int i = size; i > 0; --i)
            wide = (wide * (size - i + 1) + size - i) * i;
        tiny(size, wide, 0, rng);
    }
    cout << "sampled n=5,6\n";
}
} // namespace check
int main(int argc, char **argv) {
    if (argc == 1) {
        check::records.open("build/score-audit/tiny-stream.txt", ios::binary);
        check::exhaustive();
        if (!check::records.flush())
            return 2;
    } else
        check::fixture(argv[1]);
    check::stats.print();
}
