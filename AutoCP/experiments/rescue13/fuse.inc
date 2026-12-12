// Combine an over-budget annealing endpoint and the cheapest incumbent.
// Split where the sets of both prefixes coincide. Each part can inherit
// either order. Patience partition gives common subsequences for a larger
// neighborhood containing both parents while freezing their agreed slots.
void fuse(const Route &other, double until) {
    if (!valid(other)) return;
    int rank[N], owner[N], tail[N]{};
    for (int i = 1; i <= n; ++i) rank[other.a[i]] = i;
    int right = 0, count = 0;
    Slots block;
    for (int i = 1; i <= n; ++i) {
        int x = cheapest.a[i], t = rank[x];
        right = max(right, t);
        if (i != t) {
            block.push_back(i);
            int j = 0;
            while (j < count && tail[j] > t) ++j;
            if (j == count) ++count;
            tail[j] = t;
            owner[x] = j;
        }
        if (right != i || block.empty()) continue;
        if (elapsed() >= until || best.cost <= budget) return;
        if (!weave(block, 0, 130000, until, owner)) {
            Route alt = cheapest;
            for (int k : block) alt.a[k] = other.a[k];
            alt.measure();
            if (alt.cost < cheapest.cost && valid(alt)) record(alt);
        }
        block.clear();
        count = 0;
    }
}
