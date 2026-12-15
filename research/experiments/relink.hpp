// 局部定价：把任意连续区间的若干段视作任务，重新解指派，再沿低残差弧拼接。
namespace relink {
using Mask = uint64_t;
constexpr int K = 64;
struct Segment {
    int l, r, first, last, size, low, high;
    ll o, p;
    Mask need, costly;
};
Segment part[K];
int owner[N], k, length, route[K], answer[K];
double mat[K][K], slack[K][K], scale, cap;
ll inversion[K][K];
struct Arc { int to; double regret; };
Arc moves[K][K];
int degree[K], work;
Mask late[N], possible[N];
Mask partner[K];
bool improved;

// 以 t = 当前 Q+G 作切点：候选要优于原解，切线目标必须更优。
// 枚举时只积累非负的指派残差和已决定的相对次序损失。
void dfs(Mask remaining, int x, int at, int depth, double spent, ll extra, ll limit, Mask lost) {
    if (remaining == 0) {
        double loss = spent + slack[x][0];
        if (loss + 1e-13 < cap) {
            cap = loss;
            copy(route, route + k, answer);
            improved = true;
        }
        return;
    }
    if (--work < 0 || (late[at] & remaining)) return;
    // 只对匹配目标已经占用的行计算补全残差下界，其余行有零残差匹配边。
    double bound = spent;
    for (Mask rows = lost; rows; rows &= rows - 1) {
        int i = __builtin_ctzll(rows);
        double low = slack[i][0];
        for (int p = 0; p < degree[i]; ++p) {
            if (moves[i][p].regret >= low) break;
            if (remaining >> moves[i][p].to & 1) {
                low = moves[i][p].regret;
                break;
            }
        }
        bound += low;
        if (bound >= cap) return;
    }
    Mask choices = possible[at] & remaining;
    for (int h = 0; h < degree[x]; ++h) {
        auto [y, residual] = moves[x][h];
        double z = spent + residual;
        if (z >= cap || work < 0) break;
        if (!(choices >> y & 1)) continue;
        const auto &b = part[y];
        if (b.need & remaining) continue;
        Mask rem = remaining ^ (1ULL << y);
        if (late[at + b.size] & rem) continue;
        ll fee = 0;
        for (Mask m = rem & b.costly; m; m &= m - 1)
            fee += inversion[y][__builtin_ctzll(m)];
        if (extra + fee > limit) continue;
        z += scale * fee;
        if (z >= cap) continue;
        route[depth] = y;
        dfs(rem, y, at + b.size, depth + 1, z, extra + fee, limit, (lost | partner[y]) & remaining);
    }
}

// 返回在给定工作量内找到的最好切线候选，最终由原评分函数复核。
void solveRegion(const Route &s, int start, int end, const int *cuts, int count,
                 bool rev, int visits) {
    length = end - start + 1;
    k = count;
    const auto &a = s.a;
    part[0] = {};
    part[0].last = rev ? a[end + 1] : a[start - 1];
    part[0].first = rev ? a[start - 1] : a[end + 1];
    part[0].low = part[0].high = 0;
    fill(owner, owner + n + 1, 0);
    fill(late, late + length + 2, 0);
    fill(possible, possible + length + 2, 0);
    for (int i = 1; i <= k; ++i) {
        Segment &b = part[i];
        b = {};
        int t = rev ? k - i : i - 1;
        b.l = cuts[t];
        b.r = cuts[t + 1] - 1;
        b.first = a[rev ? b.r : b.l];
        b.last = a[rev ? b.l : b.r];
        b.size = b.r - b.l + 1;
        b.low = 1;
        b.high = length + 1 - b.size;
        for (int j = b.l; j <= b.r; ++j) {
            int x = a[j];
            int offset = rev ? b.r - j : j - b.l;
            b.o += rev ? price[x] : len[x];
            b.p += rev ? len[x] : price[x];
            b.low = max(b.low, (rev ? end - hi[x] : lo[x] - start) + 1 - offset);
            b.high = min(b.high, (rev ? end - lo[x] : hi[x] - start) + 1 - offset);
            for (int y : (rev ? succ[x] : pred[x]))
                if (owner[y] && owner[y] != i) b.need |= 1ULL << owner[y];
            owner[x] = i;
        }
        late[b.high + 1] |= 1ULL << i;
        for (int j = b.low; j <= b.high; ++j) possible[j] |= 1ULL << i;
    }
    for (int j = 1; j <= length + 1; ++j) late[j] |= late[j - 1];
    ll old = 0;
    for (int i = 1; i <= k; ++i) {
        auto &b = part[i];
        for (Mask m = b.need; m; m &= m - 1) b.need |= part[__builtin_ctzll(m)].need;
        for (int j = 1; j < i; ++j) {
            auto &f = part[j];
            if ((b.need >> j & 1) || b.low + b.size > f.high) continue;
            ll diff = f.o * b.p - b.o * f.p;
            if (diff > 0) {
                f.costly |= 1ULL << i;
                inversion[j][i] = diff;
                old += diff;
            } else if (diff < 0) {
                b.costly |= 1ULL << j;
                inversion[i][j] = -diff;
            }
        }
    }
    const double invQ = 1.0 / max(1, s.quality);
    for (int i = 0; i <= k; ++i) {
        const auto &b = part[i];
        for (int j = 0; j <= k; ++j) {
            const auto &c = part[j];
            mat[i][j] = 10;
            if (i == j || (b.need >> j & 1)) continue;
            if (j && (i ? (b.low + b.size > c.high || b.high + b.size < c.low) : c.low > 1)) continue;
            if (!j && b.high + b.size <= length) continue;
            Edge e = rev ? edge[c.first][b.last] : edge[b.last][c.first];
            mat[i][j] = 2e-6 * e.risk - invQ * e.gain;
        }
    }
    AssignmentDual dual;
    auto assignment = minAssignment(k + 1, [](int i, int j) { return mat[i][j]; }, &dual);
    // 每对匹配行列的价格一增一减，指派目标不变。
    // 让替代出边、替代入边的最小残差接近，减少近零代价分支。
    for (int j = 0; j <= k; ++j) {
        int i = assignment.second[j];
        partner[j] = 1ULL << i;
        double row = 1, col = 1;
        for (int z = 0; z <= k; ++z) {
            if (z != j) row = min(row, mat[i][z] - dual.u[i] - dual.v[z]);
            if (z != i) col = min(col, mat[z][j] - dual.u[z] - dual.v[j]);
        }
        double shift = 0.5 * (row - col);
        dual.u[i] += shift;
        dual.v[j] -= shift;
    }
    scale = 1.0 / budget;
    cap = scale * old;
    for (int i = 0; i <= k; ++i) {
        for (int j = 0; j <= k; ++j)
            slack[i][j] = mat[i][j] - dual.u[i] - dual.v[j];
        cap += slack[i][i == k ? 0 : i + 1];
    }
    if (cap < 1e-12) return;
    for (int i = 0; i <= k; ++i) {
        degree[i] = 0;
        for (int j = 1; j <= k; ++j) {
            if (mat[i][j] == 10 || slack[i][j] >= cap) continue;
            moves[i][degree[i]++] = {j, slack[i][j]};
        }
        sort(moves[i], moves[i] + degree[i], [](Arc x, Arc y) { return x.regret < y.regret; });
    }
    improved = false;
    work = visits;
    dfs((~0ULL >> (63 - k)) ^ 1, 0, 1, 0, 0, 0, old + (budget - s.cost), 0);
    if (!improved) return;
    Route trial = s;
    int dst = start;
    for (int i = 0; i < k; ++i) {
        const auto &b = part[answer[rev ? k - 1 - i : i]];
        for (int j = b.l; j <= b.r; ++j) trial.a[dst++] = s.a[j];
    }
    trial.measure();
    record(trial);
}

void search(double until) {
    for (int it = 0; elapsed() < until; ++it) {
        int cnt = min(n, 15 + rnd(22));
        int span = min(n, cnt + (rnd(2) ? 0 : rnd(2 * cnt)));
        int l = 1 + rnd(n - span + 1);
        int cuts[K + 1];
        cuts[0] = l;
        cuts[cnt] = l + span;
        if (span == cnt) {
            for (int j = 1; j < cnt; ++j) cuts[j] = l + j;
        } else {
            bool chosen[N]{};
            auto weak = [&](int i) {
                return globalSearch::loss[best.a[i - 1]][best.a[i]];
            };
            for (int j = 1; j < cnt; ++j) {
                int t;
                do t = l + 1 + rnd(span - 1); while (chosen[t]);
                for (int h = 0; h < 3; ++h) {
                    int v = l + 1 + rnd(span - 1);
                    if (!chosen[v] && weak(v) > weak(t)) t = v;
                }
                chosen[t] = true;
            }
            int p = 1;
            for (int j = l + 1; j < l + span; ++j) if (chosen[j]) cuts[p++] = j;
        }
        solveRegion(best, l, l + span - 1, cuts, cnt, rnd(2), 2200);
    }
}
} // namespace relink
