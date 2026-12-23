// Fixed, labelled relative cycles only. Sample uniform circular orders given both endpoints single.
#include <algorithm>
#include <array>
#include <cassert>
#include <cstdint>
#include <iostream>
#include <numeric>
#include <random>
#include <vector>

using namespace std;
constexpr int MAX = 501;

// Replay on any std::mt19937_64 implementation with the same unbiased integer map.
static uint64_t bounded(mt19937_64 &rng, uint64_t n) {
    uint64_t low = (-n) % n, x;
    do { x = rng(); } while (x < low);
    return x % n;
}

int main() {
    int id, k, sample;
    uint64_t seed;
    while (cin >> id >> k >> seed >> sample) {
        int n = 0, a = 0, b = 0;
        array<int, MAX> sigma{}, first{}, order{}, p{};
        for (int j = 0; j < k; ++j) {
            int m;
            cin >> m;
            assert(m >= 2 && n + m <= MAX);
            for (int t = 0; t < m; ++t) {
                sigma[n+t] = n + (t+1)%m;
                first[n+t] = n + (m+1-t)%m;
            }
            n += m;
            a += (m-1)/2;
            b += m/2;
        }
        assert((a+b)%2 == 0);
        iota(order.begin(), order.begin()+n, 0);
        vector<int> hist(a+2);
        uint64_t trials = 0, accepted = 0;
        mt19937_64 rng(seed);
        auto check = [&] {
            ++trials;
            p[order[n-1]] = 0;
            for (int j = 1; j < n; ++j) p[order[j-1]] = order[j];
            int q_len = 0, v = 0;
            do {
                v = p[sigma[v]];
                ++q_len;
            } while (v != 0);
            if (q_len != n) return;
            ++accepted;
            array<bool, MAX> seen{};
            int rings = 0;
            for (int i = 0; i < n; ++i) if (!seen[i]) {
                ++rings;
                v = i;
                do {
                    seen[v] = true;
                    v = p[first[v]];
                } while (v != i);
            }
            assert(1 <= rings && rings <= a+1 && (rings+b)%2 == 1);
            ++hist[rings];
        };
        if (n <= 9) {
            do { check(); } while (next_permutation(order.begin()+1, order.begin()+n));
        } else {
            while (accepted < static_cast<uint64_t>(sample)) {
                for (int j = n-1; j > 1; --j)
                    swap(order[j], order[1 + bounded(rng, j)]);
                check();
            }
        }
        cout << id << " " << trials << " " << accepted;
        for (int j = 1; j <= a+1; ++j) cout << " " << hist[j];
        cout << "\n";
    }
}
