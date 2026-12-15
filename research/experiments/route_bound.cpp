// CF2291A https://codeforces.com/contest/2291/problem/A
// 本地诊断: 对数切线 + 逆序费用分摊 + 指派松弛。非提交程序。
// stdin 为单个实例，输出两个得分上界。O(n^3) 时间，O(n^2) 空间。
#include <bits/stdc++.h>
#include "assignment.hpp"
using namespace std;
using ll = long long;
constexpr int N = 501;
int n, lo[N], hi[N];
ll budget, baseCost, outLen[N], price[N], extra[N][N], charge4[N][N];
double q, gain[N][N], risk[N][N];
bitset<N> precedes[N];

void readInstance() {
    ll initial, outPrice;
    cin >> n >> initial >> budget;
    for (int i = 1; i <= n; ++i) {
        double qi;
        cin >> qi >> outLen[i] >> price[i] >> outPrice;
        q += qi;
        baseCost += initial * price[i] + outPrice * outLen[i];
    }
    for (auto mat : {gain, risk})
        for (int i = 1; i <= n; ++i)
            for (int j = 1; j <= n; ++j) cin >> mat[i][j];
    int m;
    cin >> m;
    for (int t = 0, u, v; t < m; ++t) {
        cin >> u >> v;
        precedes[u][v] = true;
    }
    for (int i = 1; i <= n; ++i) cin >> lo[i] >> hi[i];
    for (int i = 1; i <= n; ++i)
        for (int j = 1; j <= n; ++j)
            if (i != j && hi[i] <= lo[j]) precedes[i][j] = true;
    for (int k = 1; k <= n; ++k)
        for (int i = 1; i <= n; ++i)
            if (precedes[i][k]) precedes[i] |= precedes[k];
    for (int i = 1; i <= n; ++i) {
        for (int j = 1; j < i; ++j) {
            ll a = outLen[i] * price[j], b = outLen[j] * price[i];
            ll floor = precedes[i][j] ? a : precedes[j][i] ? b : min(a, b);
            baseCost += floor;
            extra[i][j] = a - floor;
            extra[j][i] = b - floor;
        }
    }
}

// 假设相邻 i -> j。对 k，必须在整块之前或之后；同时限制块前任务数。
// 每个点有一入一出，任意一对的额外费用最多计入四次，故最终除以 4。
// -1 表示相邻一定不可能。虚点 0 只用于连接路径首尾。
ll lowerCharge(int i, int j) {
    if (i == j || precedes[j][i]) return -1;
    if (i == 0 || j == 0) {
        if ((i == 0 && lo[j] != 1) || (j == 0 && hi[i] != n)) return -1;
        ll total = 0;
        for (int k = 1; k <= n; ++k) {
            if (precedes[k][j] || precedes[i][k]) return -1;
            total += i == 0 ? extra[j][k] : extra[k][i];
        }
        return total;
    }
    int left = max(lo[i], lo[j] - 1) - 1, right = min(hi[i], hi[j] - 1) - 1;
    if (left > right) return -1;
    ll delta[N], total = 2 * extra[i][j];
    int cnt = 0, neg = 0;
    for (int k = 1; k <= n; ++k) {
        if (k == i || k == j) continue;
        bool first = precedes[k][i] || precedes[k][j];
        bool last = precedes[i][k] || precedes[j][k];
        if (first && last) return -1;
        ll a = extra[k][i] + extra[k][j], b = extra[i][k] + extra[j][k];
        if (first) {
            total += a;
            --left;
            --right;
        } else if (last) {
            total += b;
        } else {
            total += b;
            delta[cnt++] = a - b;
            neg += a < b;
        }
    }
    if (left > cnt || right < 0) return -1;
    int take = clamp(neg, left, right);
    if (take && take < cnt) nth_element(delta, delta + take, delta + cnt);
    return accumulate(delta, delta + take, total);
}

constexpr double inf = numeric_limits<double>::infinity();
struct Certificate {
    double logBound = inf, tangent = 0;
    bool coupled = false;
    AssignmentDual dual;
};

double arcCost(int x, int y, double tangent, bool coupled) {
    if (charge4[x][y] < 0) return inf;
    double c = 0.002 * risk[x][y] - gain[x][y] / tangent;
    if (coupled) c += charge4[x][y] / (4.0 * budget);
    return c;
}

// 保存给出最优上界的那次指派的对偶，不能跨切点复用。
double upperBound(bool coupled, Certificate &cert) {
    double limit = q + 100.0 * (n - 1);
    if (limit == 0) return 100 * exp(-double(baseCost) / budget);
    double t = limit, bound = 0;
    for (int iter = 0; iter < 5; ++iter) {
        AssignmentDual dual;
        auto [cost, row] = minAssignment(n + 1, [&](int x, int y) {
            return arcCost(x, y, t, coupled);
        }, &dual);
        double quality = q;
        for (int j = 0; j <= n; ++j) quality += gain[row[j]][j];
        // log(x) <= log(t) + x/t - 1。每个正 t 都给出有效上界。
        double z = log(t / limit) + q / t - 1 - double(baseCost) / budget - cost;
        if (z < cert.logBound) cert = {z, t, coupled, move(dual)};
        bound = min(bound, z);
        if (abs(quality - t) < 1e-9) break;
        t = max(quality, 0.001);
    }
    return 100 * exp(bound);
}

// 松弛成分层路径：位置保留，任务可以重复。对每条边求经过它的最小残差。
// 路径从位置 0 的虚点出发，最后回到虚点；前后向均不截断。
void reportEdges(const Certificate &cert, double joint) {
    if (n == 1) {
        cout << ' ' << joint << "\n0 1 " << joint << ' ' << joint
             << "\n1 0 " << joint << ' ' << joint << '\n';
        return;
    }
    static double slack[N][N], forwardCost[N][N], backwardCost[N][N], via[N][N];
    vector<vector<int>> layer(n + 1);
    for (int i = 0; i <= n; ++i) {
        for (int j = 0; j <= n; ++j) {
            slack[i][j] = arcCost(i, j, cert.tangent, cert.coupled)
                        - cert.dual.u[i] - cert.dual.v[j];
            via[i][j] = forwardCost[i][j] = backwardCost[i][j] = inf;
        }
        if (i) {
            int first = 1, last = n;
            for (int j = 1; j <= n; ++j) {
                first += precedes[j][i];
                last -= precedes[i][j];
            }
            for (int k = max(first, lo[i]); k <= min(last, hi[i]); ++k)
                layer[k].push_back(i);
        }
    }
    layer[0].push_back(0);
    forwardCost[0][0] = 0;
    for (int k = 1; k <= n; ++k) {
        for (int i : layer[k - 1]) {
            if (!isfinite(forwardCost[k - 1][i])) continue;
            for (int j : layer[k])
                forwardCost[k][j] = min(forwardCost[k][j], forwardCost[k - 1][i] + slack[i][j]);
        }
    }
    for (int i : layer[n]) {
        backwardCost[n][i] = slack[i][0];
        via[i][0] = forwardCost[n][i] + slack[i][0];
    }
    for (int k = n; k >= 1; --k) {
        for (int i : layer[k - 1]) {
            for (int j : layer[k]) {
                double tail = slack[i][j] + backwardCost[k][j];
                backwardCost[k - 1][i] = min(backwardCost[k - 1][i], tail);
                via[i][j] = min(via[i][j], forwardCost[k - 1][i] + tail);
            }
        }
    }
    auto points = [&](double loss) { return min(joint, 100 * exp(cert.logBound - loss)); };
    cout << ' ' << points(backwardCost[0][0]) << '\n';
    for (int i = 0; i <= n; ++i)
        for (int j = 0; j <= n; ++j)
            if (charge4[i][j] >= 0)
                cout << i << ' ' << j << ' ' << points(slack[i][j]) << ' '
                     << points(max(slack[i][j], via[i][j])) << '\n';
}

int main(int argc, char **argv) {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    readInstance();
    for (int i = 0; i <= n; ++i) {
        for (int j = 0; j <= n; ++j) {
            ll h = lowerCharge(i, j);
            // 单独考察这一条边时只有 (i,j) 被重复计费，其余对至多出现一次。
            // 即使忽略所有外部点之间的附加费也超预算，则该边不可能出现。
            charge4[i][j] = h - extra[i][j] > budget - baseCost ? -1 : h;
        }
    }
    Certificate cert;
    double separate = upperBound(false, cert);
    double joint = min(separate, upperBound(true, cert));
    cout << fixed << setprecision(10) << separate << ' ' << joint;
    if (argc == 2 && string(argv[1]) == "--edges") reportEdges(cert, joint);
    else cout << '\n';
}
