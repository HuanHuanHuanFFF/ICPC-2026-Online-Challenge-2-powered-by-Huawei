// Integer certificate for knowledge/braid.md §8. Single fixed mathematical
// instance. Tests only the relaxed necessary inequalities, reads no inputs.
#include <algorithm>
#include <cassert>
#include <iostream>
#include <vector>
using namespace std;
constexpr int m = 125, K = 4240, n = m+1, inf = K+1;
int need[n][n], cost[n][n][n];

struct Gate {
    int lam, t, rows, q, p, available;

    bool good(int E, int d, int z) const {
        int left = available, bound = (m-t)/lam+1;
        for (int r = 0; r <= rows && E > 0; r++, E -= z) {
            left -= d ? min(bound, (E+d-1)/d) : bound;
            if (left < 0) return false;
        }
        return true;
    }

    // The possible interval of Z_i is [1,m-i+1]. Return m+1 on failure.
    int first_z(int i, int b, int d) const {
        int E = m*(b-i+1)-K-p*b-q*(m-i+1);
        if (good(E,d,1)) return 1;
        if (!good(E,d,m-i+1)) return m+1;
        int lo = 1, hi = m-i+1;
        while (hi-lo > 1) {
            int mid = (lo+hi)/2;
            if (good(E,d,mid)) hi = mid;
            else lo = mid;
        }
        return hi;
    }
};

struct State {
    int b, P, W, spent;
};

// Minimum K_B in the relaxation, truncated at K+1.
int lower_B(const Gate& gate) {
    vector<State> layer{{0,0,0,0}};
    int lam = gate.lam;
    for (int i = 1; i <= m; i++) {
        vector<State> next;
        for (int b = 0; b <= m; b++) {
            for (int d = 0; d <= b; d++) need[b][d] = gate.first_z(i,b,d);
            for (int P = 0; P <= b; P++) fill(cost[b][P], cost[b][P]+m-i+1, inf);
        }
        for (auto [old,P,W,c] : layer) {
            for (int b = old; b <= m; b++) {
                if (c+m-b > K) continue;
                int wait = W ? max(0,W-1+lam*(b-old)) : 0;
                if (wait > m-i) break;  // prior obligation is monotone in b
                wait = max(wait,need[b][b-P]-1);
                if (wait > m-i) continue;
                int &entry = cost[b][min(b,P+lam)][wait];
                entry = min(entry,c+m-b);
            }
        }
        // Two-dimensional prefix minima for each b. A retained minimum
        // need not have come from an immediate neighbor.
        for (int b = 0; b <= m; b++) {
            for (int P = 0; P <= b; P++) {
                for (int w = 0; w <= m-i; w++) {
                    int &v = cost[b][P][w];
                    int old = min(P ? cost[b][P-1][w] : inf,
                                  w ? cost[b][P][w-1] : inf);
                    if (v < old) next.push_back({b,P,w,v});
                    else v = old;
                }
            }
        }
        layer.swap(next);
        if (layer.empty()) return inf;
    }
    int result = inf;
    for (const auto& s : layer) {
        assert(s.W == 0);
        result = min(result,s.spent);
    }
    return result;
}

int refine(int upper, int base, Gate gate) {
    cout << "lambda=" << gate.lam << " q=" << gate.q << " p=" << gate.p
         << " base=" << base << " A<=" << upper;
    while (upper >= base) {
        gate.available = upper-base;
        int improved = K-lower_B(gate);
        if (improved >= upper) break;
        cout << " -> " << improved;
        upper = improved;
    }
    cout << '\n';
    return upper;
}

int main() {
    int M = m*m, slack = M*K-(M-K)*(M-K+1)/2;
    assert(slack == 1435195);
    for (int a = 371; a <= K/2; a++) assert(a*(K-a)>slack);
    for (int f = 4; f <= 30; f++) assert(f*(126-2*f)>370);
    for (int q = 0; q <= 3; q++) {
        for (int p = 0; p <= 5; p++) {
            int base = q*(126-2*q)+(65-q)*p;
            if (base > 370) continue;
            int a = refine(370,base,{2,64,27,q,p,0});
            if (q == 0 && p == 0) {
                assert(a <= 45);
                a = refine(a,0,{7,54,10,0,0,0});
            }
            if (a >= base) return 1;
        }
    }
    cout << "No feasible K=4240. Distance >= " << 4*M+2*(K+1) << '\n';
}
