// CF2291A 实验：多条路径交错更新；每条保留单独的温度反馈和历史最优。
// 所有复制及淘汰都只在内存中进行；每个局部更新保持 DAG 和位置约束。
namespace replicas {
struct State {
    Route current, peak;
    double recordValue, bias;
    int attempts, changes;
};

double fitness(const Route &s, double penalty) {
    if (s.cost > budget && penalty < 0) return -INF;
    return s.value() - penalty * (max(0LL, s.cost - budget) / double(budget));
}

void evolve(State &s, double phase, double penalty, int count, double level) {
    if (penalty < 0 && s.current.cost > budget) s.current = s.peak;
    cur = s.current;
    refresh(1, n);
    double temp = edgeScale * 0.52 * exp(s.bias - 1.65 * phase - 3.8 * max(0., phase - 0.89)) * level;
    const int freq = 3 + min(11, globalSearch::numArcs / (n * 30));
    moveCounter = 0;
    for (int i = 0; i < count; ++i) {
        if (!rnd(freq)) {
            int j = 1 + rnd(n - 1);
            int v = rnd(12);
            pivot::sample(j, v == 0 ? 64 : v < 5 ? 26 : 11, temp, penalty);
        } else if (!rnd(12)) globalSearch::relocate(temp, penalty);
        else propose(temp, penalty, false);
    }
    s.current = cur;
    s.changes += moveCounter;
    s.attempts += count;
    if (s.attempts >= 12288) {
        double target = 0.055 * exp(-4.4 * phase) * level * level;
        double rate = (1.0 + s.changes) / s.attempts;
        double jump = clamp(0.14 * log(target / rate), -0.11, 0.11);
        s.bias = clamp(s.bias * 0.965 + jump, -0.60, 0.69);
        s.attempts = s.changes = 0;
    }
    if (cur.cost <= budget && cur.value() > s.recordValue) {
        s.recordValue = cur.value();
        s.peak = cur;
    }
}

void search(double start, double end) {
    constexpr int copies = 4;
    State path[copies];
    for (auto &s : path)
        s = {best, best, bestValue, 0., 0, 0};
    if (cheapest.cost <= budget) path[1].current = cheapest;
    int active = copies, next = 0;
    const double cuts[] = {0.19, 0.38, 0.61, 0.77};
    double mean[copies]{};
    for (double now = elapsed(); now < end; now = elapsed()) {
        double z = (now - start) / (end - start);
        double penalty = z > 0.79 ? -1 : 8 + 12 * (z > 0.45);
        for (int i = 0; i < active; ++i) {
            evolve(path[i], z, penalty, 1024, 1.);
            mean[i] += max(-1e8, fitness(path[i].current, max(20., penalty)));
        }
        if (next >= 4 || z < cuts[next]) continue;
        int top = 0, bottom = 0;
        for (int i = 1; i < active; ++i) {
            if (mean[i] > mean[top]) top = i;
            if (mean[i] < mean[bottom]) bottom = i;
        }
        if (next == 0) {
            if (top != bottom) path[bottom] = path[top];
        } else if (next == 3) {
            path[0] = {best, best, bestValue, path[top].bias, 0, 0};
            active = 1;
        } else {
            path[bottom] = path[--active];
        }
        if (next == 1 || next == 3) bandDP(best, 5, false);
        fill(mean, mean + copies, 0.);
        ++next;
    }
}
} // namespace replicas
