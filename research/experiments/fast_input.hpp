// 题面实数均为非负、至多三位小数。按千分之一读入，直接跳过 ASCII 空白。
namespace input {
constexpr int bufferSize = 65536;
unsigned char buf[bufferSize];
int position, available;
inline int get() {
    if (position == available) {
        available = int(fread(buf, 1, bufferSize, stdin));
        position = 0;
        if (!available) return -1;
    }
    return buf[position++];
}
template<bool decimal = false>
ll number() {
    int c;
    do c = get(); while (c >= 0 && c <= 32);
    ll x = 0;
    while (c >= '0' && c <= '9') {
        x = 10 * x + c - '0';
        c = get();
    }
    if constexpr (decimal) {
        int scale = 1000;
        if (c == '.') {
            for (c = get(); c >= '0' && c <= '9'; c = get()) {
                x = 10 * x + c - '0';
                scale /= 10;
            }
        }
        x *= scale;
    }
    return x;
}
} // namespace input

void readInput() {
    using input::number;
    n = int(number());
    ll initial = number();
    budget = number();
    for (int x = 1; x <= n; ++x) {
        qsum += int(number<true>());
        len[x] = number();
        price[x] = number();
        fixedCost += initial * price[x] + number() * len[x];
    }
    for (int x = 1; x <= n; ++x)
        for (int y = 1; y <= n; ++y) edge[x][y].gain = int(number<true>());
    for (int x = 1; x <= n; ++x)
        for (int y = 1; y <= n; ++y) edge[x][y].risk = int(number<true>());
    int m = int(number());
    for (int i = 0; i < m; ++i) {
        int x = int(number()), y = int(number());
        succ[x].push_back(y);
        pred[y].push_back(x);
    }
    for (int x = 1; x <= n; ++x) {
        lo[x] = int(number());
        hi[x] = int(number());
    }
}
