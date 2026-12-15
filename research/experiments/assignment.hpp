#pragma once
#include <algorithm>
#include <limits>
#include <stdexcept>
#include <utility>
#include <vector>

struct AssignmentDual {
    std::vector<double> u, v;
};

// 方阵最小权指派。行列从 0 起，禁边用正无穷。返回目标值、每列匹配的行。
template<class Cost>
std::pair<double, std::vector<int>> minAssignment(int size, Cost cost, AssignmentDual *dual = nullptr) {
    const double inf = std::numeric_limits<double>::infinity();
    const int root = size;
    std::vector<double> u(size + 1), v(size + 1), dist(size);
    std::vector<int> row(size + 1, -1), from(size);
    std::vector<char> used(size + 1);
    for (int i = 0; i < size; ++i) {
        row[root] = i;
        int j = root;
        std::fill(dist.begin(), dist.end(), inf);
        std::fill(used.begin(), used.end(), false);
        do {
            int x = row[j], to = -1;
            double step = inf;
            used[j] = true;
            for (int y = 0; y < size; ++y) if (!used[y]) {
                double d = cost(x, y) - u[x] - v[y];
                if (d < dist[y]) dist[y] = d, from[y] = j;
                if (dist[y] < step) step = dist[y], to = y;
            }
            if (to == -1) throw std::runtime_error("no matching");
            for (int y = 0; y <= root; ++y) {
                if (used[y]) u[row[y]] += step, v[y] -= step;
                else dist[y] -= step;
            }
            j = to;
        } while (row[j] != -1);
        while (j != root) {
            row[j] = row[from[j]];
            j = from[j];
        }
    }
    row.pop_back();
    double value = -v[root];
    if (dual) {
        u.pop_back();
        v.pop_back();
        *dual = {std::move(u), std::move(v)};
    }
    return {value, std::move(row)};
}
