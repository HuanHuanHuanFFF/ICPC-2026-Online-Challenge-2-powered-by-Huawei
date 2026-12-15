// CF2291A https://codeforces.com/contest/2291/problem/A
// 本地实验：recombine 旧排列文件 weave|assign [轮数] < 实例 > 新排列
// 两个保序子序列的交错 DP。每轮 O(n^2+m) 时间、O(n^2) 空间。
// 不相邻位置的二分图指派。每轮 O(n^3+nm) 时间、O(n^2+m) 空间。
#include <bits/stdc++.h>
#include "assignment.hpp"
using namespace std;
using ll = long long;
constexpr int N = 501;
constexpr ll INF = 1LL << 60;
int n, lo[N], hi[N];
ll budget, fixedCost, len[N], price[N];
double gain[N][N], risk[N][N], q;
vector<int> pred[N], succ[N];

struct Solution {
    vector<int> order;
    double quality = 0, value = -1e100;

    bool evaluate() {
        if (int(order.size()) != n) throw runtime_error("wrong length");
        int last = 0;
        bool used[N]{};
        ll prefix = 0, cost = fixedCost;
        double errors = 0;
        quality = q;
        for (int i = 1; i <= n; ++i) {
            int x = order[i - 1];
            if (x < 1 || x > n || used[x] || i < lo[x] || i > hi[x])
                throw runtime_error("bad permutation or window");
            for (int y : pred[x]) if (!used[y]) throw runtime_error("precedence");
            used[x] = true;
            cost += prefix * price[x];
            prefix += len[x];
            errors += risk[last][x];
            quality += gain[last][x];
            last = x;
        }
        if (cost > budget) return false;
        value = quality * exp(-0.002 * errors - double(cost) / budget);
        return true;
    }
};

struct Cell {
    ll tail = INF;
    ll spent[2] = {INF, INF};
    double score[2] = {-1e100, -1e100};
    int parent[2]{};
};

// side 按节点编号分组，两个队列都继承当前排列中的相对次序。
void weave(Solution &best, const array<int, N> &side, double multiplier) {
    int idx[N], need[N]{};
    vector<int> a[2] = {{0}, {0}};
    vector<ll> prefix[2] = {{0}, {0}};
    for (int x : best.order) {
        int b = side[x];
        idx[x] = int(a[b].size());
        a[b].push_back(x);
        prefix[b].push_back(prefix[b].back() + len[x]);
        for (int y : pred[x])
            if (side[y] != b) need[x] = max(need[x], idx[y]);
    }
    int w = int(a[1].size()), h = int(a[0].size());
    vector<Cell> dp(h * w);
    int step[] = {w, 1};
    auto transitions = [&](int i, int j, auto visit) {
        int taken[] = {i, j};
        int k = i + j + 1;
        for (int b : {0, 1}) {
            if (taken[b] + 1 == int(a[b].size())) continue;
            int x = a[b][taken[b] + 1];
            if (k < lo[x] || k > hi[x] || taken[b ^ 1] < need[x]) continue;
            ll dc = (prefix[0][i] + prefix[1][j]) * price[x];
            visit(b, x, dc, dp[i * w + j + step[b]]);
        }
    };
    // 只考虑费用，完成剩余任务的最小花费与上一节点无关，可以精确逆推。
    dp.back().tail = 0;
    for (int i = h - 1; i >= 0; --i)
        for (int j = w - 1; j >= 0; --j) {
            auto &f = dp[i * w + j];
            transitions(i, j, [&](int, int, ll dc, const Cell &next) {
                f.tail = min(f.tail, next.tail + dc);
            });
        }
    if (fixedCost + dp.front().tail > budget) throw runtime_error("lost known solution");
    dp.front().spent[0] = fixedCost;
    dp.front().score[0] = 0;
    double scale = max(0.001, best.quality);
    // 用切线目标排序。每种末节点只留一个标签，硬预算下这是启发式压缩。
    for (int i = 0; i < h; ++i)
        for (int j = 0; j < w; ++j) {
            const auto &f = dp[i * w + j];
            if (f.spent[0] == INF && f.spent[1] == INF) continue;
            transitions(i, j, [&](int b, int x, ll dc, Cell &next) {
                for (int r : {0, 1}) {
                    ll cost = f.spent[r] + dc;
                    if (cost + next.tail > budget) continue;
                    int y = r ? a[1][j] : a[0][i];
                    double v = f.score[r] + gain[y][x]
                        - scale * (0.002 * risk[y][x] + multiplier * dc / budget);
                    if (v > next.score[b] || (v == next.score[b] && cost < next.spent[b])) {
                        next.spent[b] = cost;
                        next.score[b] = v;
                        next.parent[b] = r;
                    }
                }
            });
        }
    for (int end : {0, 1}) {
        if (dp.back().spent[end] == INF) continue;
        Solution s;
        s.order.resize(n);
        int p = h * w - 1, r = end, count[] = {h - 1, w - 1};
        for (int i = n - 1; i >= 0; --i) {
            int prev = dp[p].parent[r];
            s.order[i] = a[r][count[r]--];
            p -= step[r];
            r = prev;
        }
        if (!s.evaluate()) throw runtime_error("DP exceeded budget");
        if (s.value > best.value) best = move(s);
    }
}

// 选出互不相邻、无直接依赖的一组位置。每个候选点的所有邻居和直接前后继
// 都固定，因而指派可以精确处理窗口、先后关系和相邻边。
void reassign(Solution &best, mt19937 &gen, int it) {
    int pos[N], prev[N]{}, next[N]{};
    ll leftLen[N]{}, rightPrice[N]{};
    vector<int> slots, candidates = best.order;
    bool freeNode[N]{};
    for (int i = 0; i < n; ++i) {
        int x = best.order[i];
        pos[x] = i + 1;
        if (i) prev[x] = best.order[i - 1];
        if (i + 1 < n) next[x] = best.order[i + 1];
        leftLen[x] = leftLen[prev[x]] + len[prev[x]];
    }
    for (int i = n - 1; i >= 0; --i) {
        int x = best.order[i];
        rightPrice[x] = rightPrice[next[x]] + price[next[x]];
    }
    shuffle(candidates.begin(), candidates.end(), gen);
    for (int x : candidates) {
        if (it < 2 && pos[x] % 2 != it) continue;
        if (freeNode[prev[x]] || freeNode[next[x]]) continue;
        bool ok = true;
        for (int y : pred[x]) if (freeNode[y]) ok = false;
        for (int y : succ[x]) if (freeNode[y]) ok = false;
        if (ok) {
            freeNode[x] = true;
            slots.push_back(x);
        }
    }
    int k = int(slots.size());
    if (k < 2) return;
    vector<double> mat(k * k, numeric_limits<double>::infinity());
    for (int i = 0; i < k; ++i) {
        int x = slots[i], l = lo[x], r = hi[x];
        for (int y : pred[x]) l = max(l, pos[y] + 1);
        for (int y : succ[x]) r = min(r, pos[y] - 1);
        for (int j = 0; j < k; ++j) {
            int y = slots[j];
            if (pos[y] < l || pos[y] > r) continue;
            int u = prev[y], v = next[y];
            // 其余自由点暂留原位，同位以各一半的顺序计费。这是对顺序费用
            // 的一阶近似；同时移动多个点产生的交叉项交给真实评分复核。
            double c = price[x] * (leftLen[y] + 0.5 * len[y])
                     + len[x] * (rightPrice[y] + 0.5 * price[y]);
            mat[i * k + j] = (0.002 * (risk[u][x] + risk[x][v]) + c / budget)
                            * best.quality - gain[u][x] - gain[x][v];
        }
    }
    auto [cost, row] = minAssignment(k, [&](int i, int j) { return mat[i * k + j]; });
    // 整体及各个独立循环都试一次，只保留原始目标下真正的改进。
    Solution combined = best;
    vector<bool> used(k);
    for (int i = 0; i < k; ++i) {
        if (used[i] || row[i] == i) continue;
        Solution block = best;
        for (int j = i; !used[j]; j = row[j]) {
            used[j] = true;
            int t = pos[slots[j]] - 1;
            block.order[t] = combined.order[t] = slots[row[j]];
        }
        if (block.evaluate() && block.value > best.value) best = move(block);
    }
    if (combined.evaluate() && combined.value > best.value) best = move(combined);
}

int main(int argc, char **argv) {
    if (argc < 3) return 2;
    string mode = argv[2];
    if (mode != "assign" && mode != "weave") return 2;
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    ll initial;
    cin >> n >> initial >> budget;
    for (int i = 1; i <= n; ++i) {
        double qi;
        ll p;
        cin >> qi >> len[i] >> price[i] >> p;
        q += qi;
        fixedCost += initial * price[i] + p * len[i];
    }
    for (auto mat : {gain, risk})
        for (int i = 1; i <= n; ++i)
            for (int j = 1; j <= n; ++j) cin >> mat[i][j];
    int m;
    cin >> m;
    for (int t = 0, u, v; t < m; ++t) {
        cin >> u >> v;
        pred[v].push_back(u);
        succ[u].push_back(v);
    }
    for (int i = 1; i <= n; ++i) cin >> lo[i] >> hi[i];
    ifstream in(argv[1]);
    Solution best;
    for (int x; in >> x;) best.order.push_back(x);
    if (!best.evaluate()) throw runtime_error("initial order exceeds budget");
    mt19937 gen(2291);
    int rounds = argc >= 4 ? stoi(argv[3]) : 128;
    for (int it = 0; it < rounds; ++it) {
        if (mode == "assign") {
            reassign(best, gen, it);
            continue;
        }
        array<int, N> side{};
        int b = 0, cut = it == 0 ? n / 2 : int(gen() % n);
        for (int i = 0; i < n; ++i) {
            if (it % 4 == 0) b = i >= cut;
            if (it % 4 == 1) b = gen() & 1;
            if (it % 4 == 2 && gen() % 5 == 0) b ^= 1;
            if (it % 4 == 3) b = (gen() % 10 == 0);
            side[best.order[i]] = b;
        }
        weave(best, side, it % 7 == 6 ? 2.0 : 1.0);
    }
    for (int x : best.order) cout << x << ' ';
    cout << '\n';
}
