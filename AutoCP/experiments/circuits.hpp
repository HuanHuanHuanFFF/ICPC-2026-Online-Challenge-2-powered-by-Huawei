// 有向 k-opt：当前排列左端口与右端口之间是一个匹配。
// 沿交错环同时换掉多条弧，逐个连续片段检查拼成单路径的条件。
namespace circuits {
using Mask = uint64_t;
constexpr int K = 64;
struct Run {
    Mask need;
    int loShift, hiShift;
};
struct Link {
    double diff, rank;
    int to;
};
Run piece[K][K];
Link candidate[K][K];
double gain[K][K], margin, answerGain, unit;
int degree[K], first[K], last[K], start[K], succCut[K], k;
int answerOrder[K], trial[K], cntAnswer, capacity, maxDepth;
ll O[K], P[K];
bool reverseChain;

// cuts 第 i 位代表第 i 个块之后的切口。沿新路径从最左切口出发，
// 每次到目标端口，再直行到其后的第一个切口。若提前到尾部则存在子环。
void evaluate(Mask cuts, int count, double diff) {
    int now = __builtin_ctzll(cuts), left = now;
    Mask selected = (1ULL << (left + 1)) - 1;
    int at = start[left];
    ll output = O[left], dc = 0;
    for (int i = 1; i < count; ++i) {
        int v = succCut[now];
        Mask rest = cuts & ((~0ULL << v) << 1);
        if (!rest) return;
        now = __builtin_ctzll(rest);
        const Run &range = piece[v][now];
        int shift = at - start[v];
        if (shift < range.loShift || shift > range.hiShift || (range.need & ~selected)) return;
        selected |= ((~0ULL << v) << 1) & ~((~0ULL << now) << 1);
        dc += (output - O[v]) * (P[now] - P[v]);
        output += O[now] - O[v];
        at += start[now] - start[v];
        trial[i] = v * K + now;
    }
    double value = diff - dc / double(budget);
    if (value <= answerGain || best.cost + dc > budget) return;
    cntAnswer = count;
    answerGain = value;
    answerOrder[0] = left;
    copy(trial + 1, trial + count, answerOrder + 1);
}

void extend(int root, int tail, Mask cuts, int depth, double value, double credit) {
    if (--capacity < 0) return;
    if ((depth & 1) && depth >= 3) {
        int x = reverseChain ? root : tail, y = reverseChain ? tail : root;
        double diff = value + gain[x][y];
        if (diff > answerGain - margin) {
            succCut[x] = y;
            evaluate(cuts, depth, diff);
        }
    }
    if (depth == maxDepth) return;
    int limit = min(degree[tail], depth == 1 ? 12 : depth == 2 ? 8 : depth < 5 ? 5 : 3);
    for (int i = 0; i < limit; ++i) {
        const Link &e = candidate[tail][i];
        int next = e.to;
        if (capacity < 0 || credit + e.rank <= 0) break;
        if (cuts >> next & 1) continue;
        if (reverseChain) succCut[next] = tail;
        else succCut[tail] = next;
        extend(root, next, cuts | (1ULL << next), depth + 1,
               value + e.diff, credit + e.rank);
    }
}

void optimize(const int *cuts, int count) {
    const auto &a = best.a;
    k = count;
    int id[N]{};
    start[0] = cuts[0];
    last[0] = a[start[0] - 1];
    first[0] = a[cuts[k]];
    for (int j = 1; j <= k; ++j) {
        start[j] = cuts[j];
        first[j] = a[cuts[j - 1]];
        last[j] = a[cuts[j] - 1];
        Run r{0, -n, n};
        O[j] = O[j - 1];
        P[j] = P[j - 1];
        for (int v = start[j - 1]; v < start[j]; ++v) {
            int x = a[v];
            id[x] = j;
            r.loShift = max(r.loShift, lo[x] - v);
            r.hiShift = min(r.hiShift, hi[x] - v);
            O[j] += len[x];
            P[j] += price[x];
            for (int y : pred[x]) r.need |= 1ULL << id[y];
        }
        for (int i = j - 1; i >= 0; --i) {
            if (i < j - 1) {
                const Run &p = piece[i][j - 1];
                r.loShift = max(r.loShift, p.loShift);
                r.hiShift = min(r.hiShift, p.hiShift);
                r.need |= p.need;
            }
            piece[i][j] = {r.need & ~((~0ULL << i) << 1), r.loShift, r.hiShift};
        }
    }
    reverseChain = rnd(2);
    unit = 1.0 / max(1, best.quality);
    const auto &loss = globalSearch::loss;
    auto weight = [&](int x, int y) {
        auto e = edge[x][y];
        return e.gain * unit - e.risk * 2e-6;
    };
    double old[K], costs[K];
    int right[K];
    for (int i = 0; i <= k; ++i) {
        right[i] = first[i == k ? 0 : i + 1];
        costs[i] = loss[last[i]][right[i]];
        old[i] = weight(last[i], right[i]);
    }
    double blend = 0.45 + rnd(6) * 0.1;
    margin = min(1.0, edgeScale * 0.48);
    for (int i = 0; i <= k; ++i) {
        degree[i] = 0;
        for (int j = 0; j <= k; ++j) if (i != j) {
            int x = reverseChain ? j : i, y = reverseChain ? i : j;
            int u = last[x], v = right[y];
            double change = weight(u, v) - old[x];
            if (loss[u][v] > 1e20) {
                gain[x][y] = -INF;
                continue;
            }
            gain[x][y] = change;
            double key = (1 - blend) * costs[i] + blend * costs[j] - loss[u][v];
            candidate[i][degree[i]++] = {change, key, j};
        }
        sort(candidate[i], candidate[i] + degree[i],
             [](const Link &x, const Link &y) { return x.rank > y.rank; });
    }
    cntAnswer = 0;
    answerGain = 1e-13;
    maxDepth = 5 + 2 * rnd(3);
    int origin = rnd(k + 1);
    for (int r = 0; r <= k; ++r) {
        int root = (origin + r) % (k + 1);
        capacity = 96;
        extend(root, root, 1ULL << root, 1, 0, margin * 0.4 + costs[root] * blend);
    }
    if (cntAnswer) {
        Route s = best;
        int at = start[answerOrder[0]];
        for (int i = 1; i < cntAnswer; ++i) {
            int t = answerOrder[i];
            for (int j = start[t / K]; j < start[t % K]; ++j) s.a[at++] = a[j];
        }
        s.measure();
        record(s);
    }
}

void search(double until) {
    for (int it = 0; elapsed() < until; ++it) {
        int cnt = min(n, 27 + rnd(37));
        int span = min(n, cnt + (rnd(2) ? 0 : rnd(3 * cnt)));
        int l = 1 + rnd(n - span + 1), cuts[K];
        cuts[0] = l;
        cuts[cnt] = l + span;
        if (span == cnt) {
            for (int i = 1; i < cnt; ++i) cuts[i] = l + i;
        } else {
            bool used[N]{};
            auto priority = [&](int p) { return globalSearch::loss[best.a[p - 1]][best.a[p]]; };
            for (int j = 1; j < cnt; ++j) {
                int t;
                do t = l + 1 + rnd(span - 1); while (used[t]);
                for (int h = 0; h < 2; ++h) {
                    int u = l + 1 + rnd(span - 1);
                    if (!used[u] && priority(u) > priority(t)) t = u;
                }
                used[t] = true;
            }
            int k0 = 1;
            for (int j = l + 1; j < l + span; ++j) if (used[j]) cuts[k0++] = j;
        }
        optimize(cuts, cnt);
    }
}
} // namespace circuits
