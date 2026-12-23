// Conditional count experiment on given color words. No order is emitted.
#include <algorithm>
#include <array>
#include <cassert>
#include <cstdint>
#include <iomanip>
#include <iostream>
#include <numeric>
#include <random>
#include <vector>

using namespace std;
constexpr int Bound = 501, Stats = 15;
using Values = array<double, Stats>;

struct Given {
    int n, k, components, draws, id;
    vector<int> group, m, color, phase, to, size, first, next, base, options;
    vector<vector<int>> slots, members;
    mt19937_64 random;
    uint64_t accepted = 0, trials = 0;
    Values sum{}, square{};
    array<array<int, 2>, Bound> shifts{};
    vector<int> cross;

    bool read() {
        uint64_t seed;
        if (!(cin >> id >> seed >> n >> k >> components >> draws)) return false;
        assert(0 < n && n <= Bound);
        random.seed(seed);
        m.resize(k); group.resize(k); color.resize(n);
        phase.resize(n); to.resize(n); next.resize(n);
        size.resize(components); first.resize(components);
        base.resize(k); options.resize(k); cross.resize(4*k*k);
        slots.resize(k); members.resize(components);
        for (int& x : m) cin >> x;
        for (int& x : group) cin >> x;
        for (int& x : color) cin >> x;
        int offset = 0;
        for (int j=0; j<k; ++j) {
            members[group[j]].push_back(j);
            base[j] = offset;
            offset += m[j];
            options[j] = m[j] % 2 ? m[j] : m[j] / 2;
        }
        assert(offset == n);
        for (int i=0; i<n; ++i) slots[color[i]].push_back(i);
        for (int j=0; j<k; ++j) assert((int)slots[j].size() == m[j]);
        for (int c=0; c<components; ++c) {
            int last = -1;
            for (int i=0; i<n; ++i) if (group[color[i]] == c) {
                if (last >= 0) next[last] = i;
                else first[c] = i;
                ++size[c];
                last = i;
            }
            next[last] = first[c];
        }
        return true;
    }

    bool local(int c) {
        for (int j : members[c]) {
            const auto& a = slots[j];
            for (int t=1; t<m[j]; ++t) to[a[t-1]] = next[a[t]];
            to[a.back()] = next[a.front()];
        }
        int x=first[c], length=0;
        do { x=to[x]; ++length; } while (x != first[c]);
        return length == size[c];
    }

    bool global() {
        for (const auto& a : slots) {
            int last=a.back();
            for (int x : a) { to[last] = (x+1)%n; last=x; }
        }
        int x=0, length=0;
        do { x=to[x]; ++length; } while (x);
        return length == n;
    }

    void observe() {
        ++accepted;
        Values h{};
        for (int j=0; j<k; ++j)
            for (int t=0; t<m[j]; ++t) phase[slots[j][t]]=t;
        fill(shifts.begin(), shifts.begin()+n, array<int,2>{0,0});
        fill(cross.begin(), cross.end(), 0);
        for (int x=0; x<n; ++x) {
            int y=(x+1)%n, i=color[x], j=color[y], u=phase[x], v=phase[y];
            if (i==j) {
                int d=(v-u+m[i])%m[i];
                assert(d && d!=m[i]-1);
                int type = m[i]==3 ? 0 : d==1 || d==m[i]-2 ? 1 : 2;
                h[7] += type==1;
                bool odd = m[i]%2;
                if (odd || d%2) {
                    h[type] += 1.0/options[i];
                    h[odd ? 11 : 12] += 1.0/options[i];
                }
                auto& c = shifts[base[i]+d];
                h[type+3] += double(c[odd ? 0 : 1-(v&1)])/options[i];
                ++c[odd ? 0 : (u&1)];
            } else {
                int a=2*i+(m[i]%2 ? 0 : u%2), b=2*j+(m[j]%2 ? 0 : v%2);
                int aa=a^(m[i]%2==0), bb=b^(m[j]%2==0);
                h[6] += double(cross[bb*(2*k)+aa]) / (options[i]*options[j]);
                ++cross[a*(2*k)+b];
            }
        }
        h[8]=h[0]+h[1]+h[2]; h[13]=h[3]+h[4]+h[5];
        h[9]=h[13]+h[6]; h[10]=h[8]+h[9]; h[14]=h[1]+h[4];
        for (int i=0; i<Stats; ++i) { sum[i]+=h[i]; square[i]+=h[i]*h[i]; }
    }

    void exhaustive(int j) {
        if (j < k) {
            auto& p=slots[j];
            do { exhaustive(j+1); } while (next_permutation(p.begin()+1,p.end()));
            return;
        }
        bool pass=true;
        ++trials;
        for (int c=0; c<components; ++c) if (!local(c)) { pass=false; break; }
        assert(pass == global());
        if (pass) observe();
    }

    uint64_t index(uint64_t count) {
        uint64_t last=UINT64_MAX-UINT64_MAX%count, v;
        do { v=random(); } while(v>=last);
        return v%count;
    }

    void run() {
        if (draws==0) exhaustive(0);
        else for(int d=0; d<draws; ++d) {
            for(int c=0; c<components; ++c) {
                do {
                    ++trials;
                    for (int j : members[c]) {
                        auto& p=slots[j];
                        for(int t=m[j]-1; t>1; --t) swap(p[t],p[1+index(t)]);
                    }
                } while(!local(c));
            }
            assert(global());
            observe();
        }
        assert(accepted);
        cout << id << ' ' << trials << ' ' << accepted;
        for (int i=0; i<Stats; ++i) cout << ' ' << sum[i] << ' ' << square[i];
        cout << '\n';
    }
};

int main() {
    cout << setprecision(17);
    for (;;) {
        Given x;
        if (!x.read()) return 0;
        x.run();
    }
}
