// Common incremental interface. IDs and slots are 1-based, sentinels are 0.
#pragma once
#include <algorithm>
#include <array>
#include <bit>
#include <bitset>
#include <chrono>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <numeric>
#include <random>
#include <vector>

namespace blankf13 {
using namespace std;
using Clock = chrono::steady_clock;
using Time = Clock::time_point;
using I = int64_t;
using M = uint64_t;
constexpr int N = 502, K = 64;
inline M bit(int j){ return M(1)<<j; }
inline int first(M x){ return countr_zero(x); }
inline double elapsed(Time start){ return chrono::duration<double>(Clock::now()-start).count(); }
struct State {
    I c, d, r;  // cost, (Q + gain) * 1000, risk * 1000
    double f(I b) const {
        return d ? log(double(d)) - double(c)/b - 2e-6 * r : -1e100;
    }
};
struct Problem {
    int n, l0;
    I budget, qsum;
    int o[N], p[N], q[N], l[N], h[N], s[N][N], r[N][N];
    bitset<N> pre[N]; // immediate or transitive
    State eval(const int *a) const {
        I c=0,d=qsum,z=0,len=l0;
        for(int i=1;i<=n;++i){
            int u=a[i],v=a[i-1];
            c+=len*p[u]+I(o[u])*q[u];
            len+=o[u]; d+=s[v][u]; z+=r[v][u];
        }
        return {c,d,z};
    }
    bool valid(const int *a) const {
        bitset<N> done;
        for(int t=1;t<=n;++t){
            int i=a[t];
            if(i<1||i>n||done[i]||l[i]>t||h[i]<t||(pre[i]&~done).any()) return false;
            done[i]=true;
        }
        return true;
    }
};
struct Config {
    int len=32, width=320, flags=7;
    float hscale=1.f, anchor=0.f;
    bool verbose=false;
};
struct Stats {
    int tried=0, wins=0, seams=0, worst=0, longest=0, infeas=0;
    int same=0, saved=0;
    double neg=0;
    I groups=0, children=0;
};
}
