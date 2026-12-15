/*
CF2291A  Multi-Agent Collaboration Routing
GNU C++23

主要改进

1. 保留截止时间饱和构造，增加传递约简和双向费用优先级。
   约简先后关系可以减少退火过程中反复检查的边数。

2. 对相邻收益进行行列势修正，利用修正后的剩余价值选择弱连接。
   部分任务的所有入边或出边都较差，直接比较原始收益容易反复
   破坏这些任务附近已经很好的连接。修正值只用于引导搜索。

3. 交替进行全局退火和局部区间退火。局部搜索只改变选定区间，
   可以在保留其余优质结构的情况下提高温度，跨过局部最优障碍。

4. 引入滑动窗口动态规划。状态记录最早尚未安排的块，以及之后
   若干块的使用情况。一次动态规划能够连续优化一整段长排列。
   同时支持任务级重排和保留优质内部连接的连续块重排。

5. 引入双序列合并动态规划。既可以重组两条精英排列，也可以
   随机拆分一条排列，再寻找两条子序列的最佳交织方式。
   正向和反向合并具有不同的可达解集合。

6. 在预算接近饱和时，联合搜索两个不相交区间中的移动。
   允许其中一个移动超出当前剩余预算，由另一个移动提供费用补偿。

7. 所有候选排列均按真实对数目标比较。动态规划使用当前收益处
   的切线目标，并在必要时重新估计预算乘子。

费用和收益增量采用整数计算。所有搜索共享从程序启动开始的时限。
主要静态动态规划存储约 70 MiB，小规模费用 DP 额外使用约 52 MiB。

一般规模下属于限时启发式算法，不能证明全局最优，也不能保证
解决任意极端紧预算实例。代码未经过实际编译或计分测试。
*/

#ifndef SEARCH_MS
#define SEARCH_MS 4500
#endif

#pragma GCC optimize("O3")

#include <bits/stdc++.h>
using namespace std;

using i64 = long long;
using u64 = unsigned long long;
using Clock = chrono::steady_clock;

static const auto startTime = Clock::now();

constexpr int N = 505;
constexpr int MAX_WIDTH = 18;
constexpr int MAX_ARCS = 2400005;
constexpr int MAX_STATES = 1100005;
constexpr double NEG = -1e250;
constexpr double RF = 0.000002;

using Perm = array<int, N>;

int n, initialLength, edgeCount;
i64 budget, fixedCost;
double invBudget, timeLimit;

int outLen[N], inPrice[N], outPrice[N];
int quality;
int lo[N], hi[N], originalLo[N], originalHi[N];

vector<int> succ[N], pred[N];
vector<int> originalSucc[N];
vector<int> topo;
bitset<N> ancestors[N], descendants[N];

bool fixedSlot[N];
int movableCount;

struct Edge {
	int gain, risk;
};

Edge edge[N][N];

double guide[N][N];
bool allowedArc[N][N];

int bestNext[N][N], bestPrev[N][N];
int nextCount[N], prevCount[N];

double smith[N], forwardRank[N], reverseRank[N];
double edgeSD = 1.0;
double pairSD = 1.0;
double invPair = 1.0;
double guideReference = 1.0;

double penalty = 2.0;

/** 返回从启动至今经过的毫秒数。 */
inline double elapsed() {
	return chrono::duration<double, milli>(
		Clock::now() - startTime
	).count();
}

/** 使用无符号整数实现快速随机数。 */
struct Random {
	u64 state = 0x9e3779b97f4a7c15ULL;

	/** 生成均匀的 32 位随机整数。 */
	inline uint32_t next() {
		u64 x = state;
		x ^= x >> 12;
		x ^= x << 25;
		x ^= x >> 27;
		state = x;
		return uint32_t((x * 2685821657736338717ULL) >> 32);
	}

	/** 返回半开区间 [0,k) 中的随机整数。 */
	inline int pick(int k) {
		return int((u64(next()) * uint32_t(k)) >> 32);
	}

	/** 返回严格位于零和一之间的随机实数。 */
	inline double real() {
		return (double(next()) + 0.5) / 4294967296.0;
	}
};

Random rng;

/** 缓冲读取一个输入字符。 */
inline int readCharFast() {
	static char buffer[1 << 16];
	static int pos = 0, size = 0;

	if (pos == size) {
		size = int(fread(buffer, 1, sizeof(buffer), stdin));
		pos = 0;
		if (!size)
			return -1;
	}

	return buffer[pos++];
}

/** 读取非负整数或精确转换为千分位的十进制数。 */
inline i64 readNumber(bool scaled = false) {
	int c = readCharFast();

	while (c >= 0 && c <= 32)
		c = readCharFast();

	i64 x = 0;

	while (c >= '0' && c <= '9') {
		x = x * 10 + c - '0';
		c = readCharFast();
	}

	if (!scaled)
		return x;

	x *= 1000;

	if (c == '.') {
		int factor = 100;
		c = readCharFast();

		while (c >= '0' && c <= '9') {
			x += (c - '0') * factor;
			factor /= 10;
			c = readCharFast();
		}
	}

	return x;
}

/** 读入实例并分离不依赖执行顺序的费用。 */
void readInput() {
	n = int(readNumber());
	initialLength = int(readNumber());
	budget = readNumber();
	invBudget = 1.0 / double(budget);

	for (int i = 0; i < n; ++i) {
		quality += int(readNumber(true));
		outLen[i] = int(readNumber());
		inPrice[i] = int(readNumber());
		outPrice[i] = int(readNumber());

		fixedCost += i64(initialLength) * inPrice[i]
				   + i64(outLen[i]) * outPrice[i];

		rng.state ^= u64(outLen[i] + 3 * inPrice[i] + 1)
				   * (0xd6e8feb86659fd93ULL + 2ULL * i);
		rng.next();
	}

	if (!rng.state)
		rng.state = 0x243f6a8885a308d3ULL;

	for (int i = 0; i < n; ++i)
		for (int j = 0; j < n; ++j)
			edge[i][j].gain = int(readNumber(true));

	for (int i = 0; i < n; ++i)
		for (int j = 0; j < n; ++j)
			edge[i][j].risk = int(readNumber(true));

	edgeCount = int(readNumber());

	for (int i = 0; i < edgeCount; ++i) {
		int u = int(readNumber()) - 1;
		int v = int(readNumber()) - 1;

		succ[u].push_back(v);
		pred[v].push_back(u);
		originalSucc[u].push_back(v);
	}

	for (int i = 0; i < n; ++i) {
		originalLo[i] = lo[i] = int(readNumber()) - 1;
		originalHi[i] = hi[i] = int(readNumber()) - 1;
	}
}

/** 计算传递闭包，按祖先和后继的容量收紧时间窗并约简 DAG。 */
void prepareConstraints() {
	queue<int> q;
	int degree[N]{};

	for (int i = 0; i < n; ++i) {
		degree[i] = int(pred[i].size());
		if (!degree[i])
			q.push(i);
	}

	while (!q.empty()) {
		int u = q.front();
		q.pop();
		topo.push_back(u);

		for (int v : succ[u]) {
			ancestors[v] |= ancestors[u];
			ancestors[v].set(u);

			if (--degree[v] == 0)
				q.push(v);
		}
	}

	for (int k = n - 1; k >= 0; --k) {
		int u = topo[k];

		for (int v : succ[u]) {
			descendants[u] |= descendants[v];
			descendants[u].set(v);
		}
	}

	for (int u : topo) {
		int freq[N]{};

		for (int v = 0; v < n; ++v)
			if (ancestors[u][v])
				++freq[lo[v]];

		int count = 0;

		for (int t = n - 1; t >= 0; --t) {
			count += freq[t];
			if (count)
				lo[u] = max(lo[u], t + count);
		}
	}

	for (int k = n - 1; k >= 0; --k) {
		int u = topo[k];
		int freq[N]{};

		for (int v = 0; v < n; ++v)
			if (descendants[u][v])
				++freq[hi[v]];

		int count = 0;

		for (int t = 0; t < n; ++t) {
			count += freq[t];
			if (count)
				hi[u] = min(hi[u], t - count);
		}
	}

	for (int i = 0; i < n; ++i) {
		succ[i].clear();
		pred[i].clear();

		if (lo[i] == hi[i])
			fixedSlot[lo[i]] = true;
	}

	edgeCount = 0;

	for (int u = 0; u < n; ++u) {
		for (int v : originalSucc[u]) {
			if ((descendants[u] & ancestors[v]).any())
				continue;

			succ[u].push_back(v);
			pred[v].push_back(u);
			++edgeCount;
		}
	}

	for (int i = 0; i < n; ++i)
		movableCount += !fixedSlot[i];
}

/** 判断有向相邻关系是否能通过必要的时间窗和偏序条件。 */
inline bool potentiallyAdjacent(int u, int v) {
	if (u == v || descendants[v][u])
		return false;

	if (lo[u] + 1 > hi[v] || hi[u] + 1 < lo[v])
		return false;

	return !(descendants[u] & ancestors[v]).any();
}

/** 建立费用排序并估计单对交换费用的均方根。 */
void prepareCosts() {
	vector<int> order(n);
	iota(order.begin(), order.end(), 0);

	sort(order.begin(), order.end(), [](int a, int b) {
		i64 x = i64(outLen[a]) * inPrice[b];
		i64 y = i64(outLen[b]) * inPrice[a];

		return x != y ? x < y : a < b;
	});

	for (int i = 0; i < n;) {
		int j = i + 1;
		int u = order[i];

		while (j < n) {
			int v = order[j];

			if (i64(outLen[u]) * inPrice[v] !=
				i64(outLen[v]) * inPrice[u])
				break;

			++j;
		}

		double rankValue = 0.5 * (i + j - 1) / max(1, n - 1);

		for (int k = i; k < j; ++k)
			smith[order[k]] = rankValue;

		i = j;
	}

	for (int i = 0; i < n; ++i)
		forwardRank[i] = reverseRank[i] = smith[i];

	for (int k = n - 1; k >= 0; --k) {
		int u = topo[k];

		if (!succ[u].empty()) {
			double sum = 0, mn = 1;

			for (int v : succ[u]) {
				sum += forwardRank[v];
				mn = min(mn, forwardRank[v]);
			}

			forwardRank[u] =
				0.68 * smith[u] +
				0.17 * sum / succ[u].size() +
				0.15 * mn;
		}
	}

	for (int u : topo) {
		if (!pred[u].empty()) {
			double sum = 0, mx = 0;

			for (int v : pred[u]) {
				sum += reverseRank[v];
				mx = max(mx, reverseRank[v]);
			}

			reverseRank[u] =
				0.68 * smith[u] +
				0.17 * sum / pred[u].size() +
				0.15 * mx;
		}
	}

	double square = 0;
	double estimated = quality;

	for (int i = 0; i < n; ++i) {
		int maxGain = 0;

		for (int j = 0; j < n; ++j) {
			double d = double(outLen[i]) * inPrice[j]
					 - double(outLen[j]) * inPrice[i];

			square += d * d;

			if (potentiallyAdjacent(i, j)) {
				allowedArc[i][j] = true;
				bestNext[i][nextCount[i]++] = j;
				bestPrev[j][prevCount[j]++] = i;
				maxGain = max(maxGain, edge[i][j].gain);
			}
		}

		estimated += 0.87 * maxGain * (n - 1.0) / n;
	}

	pairSD = max(1.0, sqrt(square / max(1, n * (n - 1))));
	invPair = 1.0 / pairSD;
	guideReference = max(1.0, estimated);
}

/** 用交替行列势修正候选边价值，并保留最有希望的邻接表前缀。 */
void buildGuide(double reference) {
	guideReference = max(1.0, reference);

	double row[N]{}, col[N]{};

	for (int i = 0; i < n; ++i)
		for (int j = 0; j < n; ++j)
			guide[i][j] = 0.001 * (
				edge[i][j].gain -
				guideReference * RF * edge[i][j].risk
			);

	for (int pass = 0; pass < 3; ++pass) {
		for (int i = 0; i < n; ++i) {
			double a = NEG, b = NEG;

			for (int k = 0; k < nextCount[i]; ++k) {
				int j = bestNext[i][k];
				double x = guide[i][j] - col[j];

				if (x > a) {
					b = a;
					a = x;
				} else if (x > b) {
					b = x;
				}
			}

			if (nextCount[i])
				row[i] = nextCount[i] == 1 ? a : 0.65 * a + 0.35 * b;
		}

		for (int j = 0; j < n; ++j) {
			double a = NEG, b = NEG;

			for (int k = 0; k < prevCount[j]; ++k) {
				int i = bestPrev[j][k];
				double x = guide[i][j] - row[i];

				if (x > a) {
					b = a;
					a = x;
				} else if (x > b) {
					b = x;
				}
			}

			if (prevCount[j])
				col[j] = prevCount[j] == 1 ? a : 0.65 * a + 0.35 * b;
		}
	}

	double sr = 0, sc = 0;

	for (int i = 0; i < n; ++i) {
		sr += row[i];
		sc += col[i];
	}

	sr /= n;
	sc /= n;

	double sum = 0, square = 0;
	int count = 0;

	for (int i = 0; i < n; ++i) {
		guide[i][n] = sr - row[i];
		guide[n][i] = sc - col[i];

		for (int j = 0; j < n; ++j) {
			guide[i][j] -= row[i] + col[j] - sr - sc;

			if (allowedArc[i][j]) {
				double v = guide[i][j];
				sum += v;
				square += v * v;
				++count;
			}
		}
	}

	if (count) {
		double mean = sum / count;
		edgeSD = sqrt(max(0.0, square / count - mean * mean));
	}

	edgeSD = max(0.0001, edgeSD);

	for (int i = 0; i < n; ++i) {
		int a = min(48, nextCount[i]);
		int b = min(48, prevCount[i]);

		partial_sort(
			bestNext[i], bestNext[i] + a,
			bestNext[i] + nextCount[i],
			[i](int x, int y) {
				return guide[i][x] > guide[i][y];
			}
		);

		partial_sort(
			bestPrev[i], bestPrev[i] + b,
			bestPrev[i] + prevCount[i],
			[i](int x, int y) {
				return guide[x][i] > guide[y][i];
			}
		);
	}
}

struct Route {
	Perm task{};
	int pos[N]{};
	int sumO[N]{}, sumP[N]{};

	i64 cost = 0;
	int gain = 0, risk = 0;

	/** 更新改变区间的逆排列和两个费用前缀和。 */
	inline void refresh(int l, int r) {
		int o = sumO[l], p = sumP[l];

		for (int i = l; i < r; ++i) {
			int u = task[i];
			pos[u] = i;
			o += outLen[u];
			p += inPrice[u];
			sumO[i + 1] = o;
			sumP[i + 1] = p;
		}
	}

	/** 从完整排列重新计算费用、收益和风险。 */
	void load(const Perm &p) {
		task = p;
		task[n] = n;
		pos[n] = n;
		sumO[0] = sumP[0] = 0;

		refresh(0, n);

		cost = fixedCost;
		gain = quality;
		risk = 0;

		for (int i = 0; i < n; ++i) {
			int u = task[i];
			cost += i64(sumO[i]) * inPrice[u];

			if (i) {
				const Edge &e = edge[task[i - 1]][u];
				gain += e.gain;
				risk += e.risk;
			}
		}
	}

	/** 返回省略公共常数后的真实对数得分。 */
	inline double score() const {
		if (!gain)
			return -1e100;

		return log(double(gain))
			 - double(cost) * invBudget
			 - RF * risk;
	}
};

Perm bestPerm{}, cheapPerm{};
double bestScore = NEG;
i64 cheapest = LLONG_MAX;
bool feasible = false;

/** 单独保存最低费用排列和真实得分最高的预算内排列。 */
inline void remember(const Route &s) {
	if (s.cost < cheapest) {
		cheapest = s.cost;
		cheapPerm = s.task;
	}

	if (s.cost <= budget) {
		double value = s.score();

		if (!feasible || value > bestScore + 1e-14) {
			feasible = true;
			bestScore = value;
			bestPerm = s.task;
		}
	}
}

/** 按原始限制独立验证最终排列和完整费用。 */
bool validate(const Perm &p, bool checkCost) {
	bool seen[N]{};
	int position[N]{};

	i64 length = initialLength;
	i64 cost = 0;

	for (int i = 0; i < n; ++i) {
		int u = p[i];

		if (u < 0 || u >= n || seen[u])
			return false;

		if (i < originalLo[u] || i > originalHi[u])
			return false;

		seen[u] = true;
		position[u] = i;

		cost += length * inPrice[u]
			  + i64(outLen[u]) * outPrice[u];

		length += outLen[u];
	}

	for (int u = 0; u < n; ++u)
		for (int v : originalSucc[u])
			if (position[u] >= position[v])
				return false;

	return !checkCost || cost <= budget;
}

/** 从最早饱和截止时间内选择可用任务，正向或反向构造安全排列。 */
bool construct(
	Route &s, bool backward, int mode,
	double adjacency, double noise
) {
	int release[N], due[N], degree[N];
	int freq[N]{};
	bool used[N]{};

	for (int u = 0; u < n; ++u) {
		release[u] = backward ? n - 1 - hi[u] : lo[u];
		due[u] = backward ? n - 1 - lo[u] : hi[u];

		degree[u] = backward
			? int(succ[u].size())
			: int(pred[u].size());

		++freq[due[u]];
	}

	Perm p{};
	int previous = n;

	for (int t = 0; t < n; ++t) {
		int limit = n - 1;
		int count = 0;

		for (int d = t; d < n; ++d) {
			count += freq[d];

			if (count >= d - t + 1) {
				limit = d;
				break;
			}
		}

		int chosen = -1;
		double maximum = NEG;

		for (int u = 0; u < n; ++u) {
			if (used[u] || degree[u] ||
				release[u] > t || due[u] > limit)
				continue;

			double value;

			if (!mode) {
				value = -double(due[u]);
			} else {
				double rankValue = mode == 1
					? smith[u]
					: (backward ? reverseRank[u] : forwardRank[u]);

				value = backward ? rankValue : -rankValue;

				if (previous != n && adjacency > 0) {
					double w = backward
						? guide[u][previous]
						: guide[previous][u];

					value += adjacency * w / max(1.0, edgeSD);
				}

				if (mode == 3) {
					value -= 0.12 * (due[u] - t) / n;

					int unlock = backward
						? int(pred[u].size())
						: int(succ[u].size());

					value += 0.022 * min(unlock, 5);
				}

				if (noise)
					value += noise * rng.real();
			}

			if (value > maximum) {
				maximum = value;
				chosen = u;
			}
		}

		if (chosen < 0)
			return false;

		used[chosen] = true;
		--freq[due[chosen]];

		p[backward ? n - 1 - t : t] = chosen;

		if (backward) {
			for (int v : pred[chosen])
				--degree[v];
		} else {
			for (int v : succ[chosen])
				--degree[v];
		}

		previous = chosen;
	}

	s.load(p);
	remember(s);
	return true;
}

struct Move {
	int a, b, c, d;
};

struct Change {
	i64 cost;
	int gain, risk;
};

/** 检查指定区间整体平移后是否仍满足所有时间窗。 */
inline bool canShift(const Route &s, int l, int r, int shift) {
	if (shift > 0) {
		for (int i = l; i < r; ++i)
			if (i + shift > hi[s.task[i]])
				return false;
	} else if (shift < 0) {
		for (int i = r - 1; i >= l; --i)
			if (i + shift < lo[s.task[i]])
				return false;
	}

	return true;
}

/** 检查 A B C 改排为 C B A 时所有发生反转的先后关系。 */
inline bool legalMove(const Route &s, const Move &m) {
	int a = m.a, b = m.b, c = m.c, d = m.d;
	int x = b - a, z = d - c;

	if (a + d - b > hi[s.task[a]] ||
		d - 1 + a - c < lo[s.task[d - 1]])
		return false;

	if (!canShift(s, a, b, d - b) ||
		!canShift(s, c, d, a - c))
		return false;

	if (b < c && x != z && !canShift(s, b, c, z - x))
		return false;

	if (!edgeCount)
		return true;

	if (b == c && x > z) {
		for (int i = c; i < d; ++i) {
			for (int v : pred[s.task[i]]) {
				int p = s.pos[v];

				if (p >= a && p < b)
					return false;
			}
		}

		return true;
	}

	for (int i = a; i < b; ++i) {
		for (int v : succ[s.task[i]]) {
			int p = s.pos[v];

			if (p >= b && p < d)
				return false;
		}
	}

	if (b != c) {
		for (int i = c; i < d; ++i) {
			for (int v : pred[s.task[i]]) {
				int p = s.pos[v];

				if (p >= a && p < c)
					return false;
			}
		}
	}

	return true;
}

/** 计算切口的后继发生变化时的相邻收益和风险增量。 */
inline void reconnect(
	const Route &s, int cut, int target, Change &delta
) {
	int u = cut ? s.task[cut - 1] : n;

	const Edge &oldEdge = edge[u][s.task[cut]];
	const Edge &newEdge = edge[u][s.task[target]];

	delta.gain += newEdge.gain - oldEdge.gain;
	delta.risk += newEdge.risk - oldEdge.risk;
}

/** 利用块的输出长度和输入单价前缀和，在常数时间内计算增量。 */
inline Change evaluateMove(const Route &s, const Move &m) {
	int a = m.a, b = m.b, c = m.c, d = m.d;

	i64 oa = s.sumO[b] - s.sumO[a];
	i64 pa = s.sumP[b] - s.sumP[a];
	i64 oc = s.sumO[d] - s.sumO[c];
	i64 pc = s.sumP[d] - s.sumP[c];

	Change delta{oc * pa - oa * pc, 0, 0};

	if (b == c) {
		reconnect(s, a, b, delta);
		reconnect(s, b, d, delta);
		reconnect(s, d, a, delta);
	} else {
		i64 ob = s.sumO[c] - s.sumO[b];
		i64 pb = s.sumP[c] - s.sumP[b];

		delta.cost += ob * pa - oa * pb
					+ oc * pb - ob * pc;

		reconnect(s, a, c, delta);
		reconnect(s, c, a, delta);
		reconnect(s, b, d, delta);
		reconnect(s, d, b, delta);
	}

	return delta;
}

/** 执行通过检查的块交换并维护所有增量统计。 */
inline void executeMove(Route &s, const Move &m, const Change &delta) {
	int a = m.a, b = m.b, c = m.c, d = m.d;
	int x = b - a, y = c - b, z = d - c;

	int *p = s.task.data();

	if (x == z) {
		for (int i = 0; i < x; ++i)
			swap(p[a + i], p[c + i]);
	} else if (!y && x == 1) {
		int u = p[a];
		memmove(p + a, p + b, sizeof(int) * z);
		p[d - 1] = u;
	} else if (!y && z == 1) {
		int u = p[c];
		memmove(p + a + 1, p + a, sizeof(int) * x);
		p[a] = u;
	} else {
		int tmp[N];

		memcpy(tmp, p + c, sizeof(int) * z);

		if (y)
			memcpy(tmp + z, p + b, sizeof(int) * y);

		memcpy(tmp + z + y, p + a, sizeof(int) * x);
		memcpy(p + a, tmp, sizeof(int) * (d - a));
	}

	s.refresh(a, d);
	s.cost += delta.cost;
	s.gain += delta.gain;
	s.risk += delta.risk;
}

/** 用对称对数展开计算真实目标增量，并对超预算部分附加惩罚。 */
inline double objectiveDelta(
	const Route &s, const Change &d,
	bool costOnly, double extra
) {
	if (costOnly)
		return -double(d.cost) * invPair;

	double oldGain = max(0.001, double(s.gain));
	double newGain = max(0.001, double(s.gain + d.gain));
	double middle = 0.5 * (oldGain + newGain);

	double diff = newGain - oldGain;
	double ratio = diff / middle;
	double gainTerm;

	if (abs(ratio) < 0.035) {
		double z = ratio * ratio;
		gainTerm = diff * (1.0 + z / 12.0 + z * z / 80.0);
	} else {
		gainTerm = middle * log(newGain / oldGain);
	}

	double dc = double(d.cost);

	if (extra > 0 && (s.cost > budget || s.cost + d.cost > budget)) {
		i64 before = max<i64>(0, s.cost - budget);
		i64 after = max<i64>(0, s.cost + d.cost - budget);
		dc += extra * double(after - before);
	}

	return 0.001 * (
		gainTerm - middle * (dc * invBudget + RF * d.risk)
	);
}

/** 在多个距离尺度上抽样，兼顾短距离调整和远距离移动。 */
inline int distanceSample(int room) {
	int type = rng.pick(100);
	int cap;

	if (type < 12)
		cap = 2;
	else if (type < 29)
		cap = 6;
	else if (type < 49)
		cap = 15;
	else if (type < 68)
		cap = 36;
	else if (type < 82)
		cap = 90;
	else
		cap = room;

	return 1 + rng.pick(min(cap, room));
}

/** 按偏向短块的分布生成块长度。 */
inline int blockLength() {
	int type = rng.pick(100);

	if (type < 42)
		return 1;
	if (type < 65)
		return 2;
	if (type < 83)
		return 3 + rng.pick(3);
	if (type < 95)
		return 6 + rng.pick(6);

	return 12 + rng.pick(24);
}

/** 在指定区间中用锦标赛抽样选择剩余价值较低的切口。 */
inline int weakCut(const Route &s, int l, int r) {
	int cut = l + 1 + rng.pick(r - l - 1);
	double minimum = guide[s.task[cut - 1]][s.task[cut]];

	int trials = 2 + rng.pick(5);

	for (int k = 0; k < trials; ++k) {
		int p = l + 1 + rng.pick(r - l - 1);
		double value = guide[s.task[p - 1]][s.task[p]];

		if (value < minimum) {
			minimum = value;
			cut = p;
		}
	}

	return cut;
}

/** 生成插入、交换、相邻块旋转及不等长块交换。 */
inline bool randomMove(
	const Route &s, int l, int r,
	const int *movable, int count, Move &m
) {
	int i = movable[rng.pick(count)];
	int u = s.task[i];

	int right = min(r - 1, hi[u]) - i;
	int left = i - max(l, lo[u]);

	if (right + left == 0)
		return false;

	bool goRight = rng.next() & 1;

	if (!right)
		goRight = false;
	if (!left)
		goRight = true;

	int room = goRight ? right : left;
	int type = rng.pick(100);

	int len = type < 43 ? 1 : blockLength();

	if (goRight)
		len = min(len, r - i - 1);
	else
		len = min(len, i - l);

	if (len <= 0)
		return false;

	if (len == 1 && edgeCount) {
		if (goRight) {
			for (int v : succ[u])
				room = min(room, s.pos[v] - i - 1);
		} else {
			for (int v : pred[u])
				room = min(room, i - s.pos[v] - 1);
		}
	}

	room = min(room, goRight ? r - i - len : i - l + 1 - len);

	if (room <= 0)
		return false;

	int dist = distanceSample(room);

	if (type < 22) {
		int j = goRight ? i + dist : i - dist;
		int a = min(i, j), c = max(i, j);
		m = {a, a + 1, c, c + 1};
		return true;
	}

	int other = dist;

	if (type >= 78) {
		if (type < 93) {
			len = min(len, dist);
			other = len;
		} else {
			other = min(dist, blockLength());
		}
	}

	if (goRight) {
		int b = i + len;
		m = {i, b, b + dist - other, b + dist};
	} else {
		int c = i + 1 - len;
		m = {c - dist, c - dist + other, c, i + 1};
	}

	return true;
}

/** 返回连接两个切口所产生的新有向边的引导价值。 */
inline double cutValue(const Route &s, int from, int to) {
	int u = from ? s.task[from - 1] : n;
	int v = s.task[to];

	return guide[u][v];
}

/** 从优质有向边出发，联合抽样第三个切口以构造定向三切口移动。 */
inline bool guidedMove(
	const Route &s, int l, int r,
	const int *movable, int count, Move &m
) {
	int cut = rng.pick(100) < 60
		? weakCut(s, l, r)
		: movable[rng.pick(count)] + rng.pick(2);

	bool outgoing = rng.next() & 1;

	if (!cut)
		outgoing = false;
	if (cut == n)
		outgoing = true;

	int anchor = outgoing ? s.task[cut - 1] : s.task[cut];
	int x = -1, y = -1;

	int candidates = outgoing ? nextCount[anchor] : prevCount[anchor];

	if (candidates && rng.pick(100) < 72) {
		int cap = min(candidates, rng.pick(100) < 67 ? 12 : 48);

		for (int trial = 0; trial < 4; ++trial) {
			int id = rng.pick(cap);

			if (rng.next() & 1)
				id = min(id, rng.pick(cap));

			int v = outgoing
				? bestNext[anchor][id]
				: bestPrev[anchor][id];

			int other = s.pos[v] + (outgoing ? 0 : 1);

			if (other < l || other > r || other == cut)
				continue;

			x = outgoing ? cut : other;
			y = outgoing ? other : cut;
			break;
		}
	}

	if (x < 0) {
		double best = NEG;
		int samples = 3 + rng.pick(5);

		for (int k = 0; k < samples; ++k) {
			int other;

			if (rng.pick(100) < 50) {
				other = l + rng.pick(r - l + 1);
			} else {
				bool right = rng.next() & 1;

				if (cut == l)
					right = true;
				if (cut == r)
					right = false;

				int room = right ? r - cut : cut - l;

				if (!room)
					continue;

				int dist = distanceSample(room);
				other = right ? cut + dist : cut - dist;
			}

			if (other == cut)
				continue;

			int a = outgoing ? cut : other;
			int b = outgoing ? other : cut;

			int u = a ? s.task[a - 1] : n;
			int v = s.task[b];

			if (u == n || v == n || !allowedArc[u][v])
				continue;

			double value = guide[u][v];

			if (value > best) {
				best = value;
				x = a;
				y = b;
			}
		}
	}

	if (x < 0 || y < 0 || x == y)
		return false;

	if (rng.pick(100) < 22) {
		int a = min(x, y), c = max(x, y);
		bool after = rng.next() & 1;

		if (a == l)
			after = true;
		if (c == r)
			after = false;

		int room = after ? r - c : a - l;
		room = min(room, c - a);

		if (room > 0) {
			int len = min(room, rng.pick(100) < 65 ? 1 : blockLength());

			if (after)
				m = {a, a + len, c, c + len};
			else
				m = {a - len, a, c - len, c};

			return true;
		}
	}

	int z = -1;
	double maximum = NEG;

	int trials = rng.pick(100) < 55 ? 1 : 2 + rng.pick(4);

	for (int trial = 0; trial < trials; ++trial) {
		int candidate;

		if (x > y) {
			int room = x - y - 1;

			if (room <= 0)
				return false;

			int dist = rng.pick(100) < 55
				? min(room, blockLength())
				: distanceSample(room);

			candidate = (rng.next() & 1) ? y + dist : x - dist;
		} else {
			bool extendLeft = rng.next() & 1;

			if (x == l)
				extendLeft = false;
			if (y == r)
				extendLeft = true;

			int room = extendLeft ? x - l : r - y;

			if (room <= 0)
				return false;

			int dist = rng.pick(100) < 62
				? min(room, blockLength())
				: distanceSample(room);

			candidate = extendLeft ? x - dist : y + dist;
		}

		double value = cutValue(s, y, candidate)
					 + cutValue(s, candidate, x)
					 - cutValue(s, candidate, candidate);

		if (value > maximum) {
			maximum = value;
			z = candidate;
		}
	}

	if (z < 0)
		return false;

	int a = min({x, y, z});
	int d = max({x, y, z});
	int b = x + y + z - a - d;

	if (a >= b || b >= d)
		return false;

	m = {a, b, b, d};
	return true;
}

/** 检查短区间反转并精确累计内部方向变化。 */
bool reverseChange(
	const Route &s, int a, int d, Change &change
) {
	change = {0, 0, 0};

	i64 o = 0, p = 0;

	for (int i = a; i < d; ++i) {
		int u = s.task[i];
		int target = a + d - 1 - i;

		if (target < lo[u] || target > hi[u])
			return false;

		for (int v : succ[u])
			if (s.pos[v] < d)
				return false;

		change.cost += i64(outLen[u]) * p - o * inPrice[u];

		o += outLen[u];
		p += inPrice[u];

		if (i > a) {
			int v = s.task[i - 1];

			change.gain += edge[u][v].gain - edge[v][u].gain;
			change.risk += edge[u][v].risk - edge[v][u].risk;
		}
	}

	int left = a ? s.task[a - 1] : n;
	int right = s.task[d];
	int first = s.task[a], last = s.task[d - 1];

	change.gain += edge[left][last].gain + edge[first][right].gain
				 - edge[left][first].gain - edge[last][right].gain;

	change.risk += edge[left][last].risk + edge[first][right].risk
				 - edge[left][first].risk - edge[last][right].risk;

	return true;
}

/** 在指定区间中执行带接受率反馈和预算惩罚反馈的模拟退火。 */
void anneal(
	Route &s, int l, int r, double stop,
	bool costOnly, double heat
) {
	double start = elapsed();
	double duration = stop - start;

	if (duration < 0.025 || r - l < 2)
		return;

	int movable[N], count = 0;

	for (int i = l; i < r; ++i)
		if (!fixedSlot[i])
			movable[count++] = i;

	if (count < 2)
		return;

	double costScale = pairSD * invBudget * max(0.001, 0.001 * s.gain);

	double initialTemperature = costOnly
		? 2.5
		: max({0.0002, 0.57 * edgeSD, 2.1 * costScale});

	initialTemperature *= heat;

	double adjust = 0;
	int valid = 0, accepted = 0;
	int batches = 0, over = 0, observations = 0;

	Perm tailPerm = s.task;
	double tailScore = s.cost <= budget ? s.score() : NEG;
	bool resetTail = false;

	while (true) {
		double now = elapsed();

		if (now >= stop)
			break;

		double progress = (now - start) / duration;

		if (!resetTail && progress >= 0.35) {
			resetTail = true;

			if (!costOnly && s.cost <= budget) {
				tailPerm = s.task;
				tailScore = s.score();
			} else {
				tailScore = NEG;
			}
		}

		double cooling = costOnly
			? -5.0 * progress
			: -2.55 * progress - 5.0 * max(0.0, progress - 0.86);

		double temperature = max(
			1e-12, initialTemperature * exp(cooling + adjust)
		);

		for (int iteration = 0; iteration < 256; ++iteration) {
			int type = rng.pick(100);
			Move m{};
			Change change{};

			bool reversing = type < 3 && r - l >= 3;

			if (reversing) {
				int length = min(r - l, 3 + rng.pick(10));

				if (rng.pick(100) < 9)
					length = min(r - l, 10 + rng.pick(30));

				m.a = l + rng.pick(r - l - length + 1);
				m.d = m.a + length;

				if (!reverseChange(s, m.a, m.d, change))
					continue;
			} else {
				bool guided = !costOnly && type < 38;

				bool generated = guided
					? guidedMove(s, l, r, movable, count, m)
					: randomMove(s, l, r, movable, count, m);

				if (!generated || !legalMove(s, m))
					continue;

				change = evaluateMove(s, m);
			}

			double delta = objectiveDelta(
				s, change, costOnly, costOnly ? 0.0 : penalty
			);

			bool nonzero = abs(delta) > 1e-11;

			if (nonzero)
				++valid;

			if (delta < 0) {
				if (delta < -23.0 * temperature ||
					rng.real() >= exp(delta / temperature))
					continue;
			}

			if (nonzero)
				++accepted;

			if (reversing) {
				reverse(s.task.begin() + m.a, s.task.begin() + m.d);
				s.refresh(m.a, m.d);

				s.cost += change.cost;
				s.gain += change.gain;
				s.risk += change.risk;
			} else {
				executeMove(s, m, change);
			}

			remember(s);

			if (!costOnly && s.cost <= budget) {
				double value = s.score();

				if (value > tailScore + 1e-14) {
					tailScore = value;
					tailPerm = s.task;
				}
			}
		}

		if (costOnly && feasible)
			break;

		++batches;
		++observations;
		over += s.cost > budget;

		if ((batches & 7) == 0) {
			if (valid >= 60 && progress < 0.87) {
				double target = costOnly
					? 0.13 * exp(-4.6 * progress)
					: 0.075 * pow(heat, 1.5) * exp(-4.8 * progress);

				double ratio = (target * valid + 0.4) / (accepted + 0.4);

				adjust += clamp(0.115 * log(ratio), -0.22, 0.22);
				adjust = clamp(adjust, -2.0, 1.8);
			}

			if (!costOnly) {
				double rate = double(over) / observations;

				if (rate > 0.72)
					penalty = (1.0 + penalty) * 1.32 - 1.0;
				else if (rate > 0.36)
					penalty = (1.0 + penalty) * 1.09 - 1.0;
				else if (rate < 0.10)
					penalty *= 0.84;

				if (progress > 0.88 && s.cost > budget)
					penalty = max(2.0, penalty * 1.2);

				penalty = clamp(penalty, 0.02, 1e9);
			}

			valid = accepted = over = observations = 0;
		}
	}

	if (costOnly)
		s.load(feasible ? bestPerm : cheapPerm);
	else if (tailScore > NEG / 2)
		s.load(tailPerm);
	else if (feasible)
		s.load(bestPerm);
}

/** 枚举一个切口对应的所有合法单点交换和短块旋转。 */
template<class Visitor>
inline void enumerateAt(
	const Route &s, int l, int r, int b, int shortLimit,
	Visitor &&visit
) {
	int i = b - 1;
	int u = s.task[i];

	int last = min(r - 1, hi[u]);

	for (int v : succ[u])
		last = min(last, s.pos[v] - 1);

	for (int j = i + 2; j <= last; ++j) {
		int v = s.task[j];

		if (lo[v] > i)
			continue;

		bool possible = true;

		for (int p : pred[v]) {
			if (s.pos[p] >= i) {
				possible = false;
				break;
			}
		}

		if (possible) {
			Move m{i, i + 1, j, j + 1};
			visit(m, evaluateMove(s, m));
		}
	}

	int maxEnd = r;

	for (int a = b - 1; a >= l; --a) {
		int x = s.task[a];

		maxEnd = min(maxEnd, b + hi[x] - a);

		for (int v : succ[x]) {
			int p = s.pos[v];

			if (p >= b)
				maxEnd = min(maxEnd, p);
		}

		if (maxEnd <= b)
			break;

		int len = b - a;

		if (b - lo[s.task[b]] < len)
			break;

		int end = len <= shortLimit
			? maxEnd : min(maxEnd, b + shortLimit);

		for (int z = b; z < end; ++z) {
			if (z - lo[s.task[z]] < len)
				break;

			Move m{a, b, b, z + 1};
			visit(m, evaluateMove(s, m));
		}
	}
}

/** 依次执行各切口最好的合法改善，直到稳定或到达局部时限。 */
void descent(
	Route &s, int l, int r, double stop,
	bool costOnly, int shortLimit, int maxPasses
) {
	int length = r - l;

	if (length < 2)
		return;

	for (int pass = 0; pass < maxPasses; ++pass) {
		bool improved = false;

		int start = rng.pick(length - 1);
		bool backward = rng.next() & 1;

		for (int step = 0; step < length - 1; ++step) {
			if (elapsed() >= stop)
				return;

			int offset = (start + step) % (length - 1);
			int b = backward ? r - 1 - offset : l + 1 + offset;

			double maximum = 1e-11;
			Move bestMove{};
			Change bestChange{};

			enumerateAt(
				s, l, r, b, shortLimit,
				[&](const Move &m, const Change &d) {
					if (!costOnly && s.cost + d.cost > budget)
						return;

					double value = objectiveDelta(s, d, costOnly, 0);

					if (value > maximum) {
						maximum = value;
						bestMove = m;
						bestChange = d;
					}
				}
			);

			if (maximum > 1e-11) {
				executeMove(s, bestMove, bestChange);
				remember(s);
				improved = true;

				if (costOnly && feasible)
					return;
			}
		}

		if (!improved)
			return;
	}
}

struct TradeMove {
	Move move;
	Change change;
	double value;
};

/** 在两个由固定中间任务隔开的区间中寻找互相补偿的移动。 */
void budgetTrade(Route &s, int l, int r, double stop) {
	int length = r - l;

	if (length < 8 || s.cost > budget || elapsed() >= stop)
		return;

	if (double(budget - s.cost) * invBudget > 0.035)
		return;

	int mid = l + length / 3 + rng.pick(max(1, length / 3));

	if (mid - l < 2 || r - mid < 3)
		return;

	vector<TradeMove> leftMoves;
	leftMoves.reserve(min(180000, 3 * (mid - l) * (mid - l)));

	for (int b = l + 1; b < mid; ++b) {
		if ((b & 7) == 0 && elapsed() >= stop)
			return;

		enumerateAt(
			s, l, mid, b, 2,
			[&](const Move &m, const Change &d) {
				double value = objectiveDelta(s, d, false, 0);

				if (d.cost < 0 || value > 0)
					leftMoves.push_back({m, d, value});
			}
		);
	}

	if (leftMoves.empty() || elapsed() >= stop)
		return;

	sort(leftMoves.begin(), leftMoves.end(),
		 [](const TradeMove &a, const TradeMove &b) {
			 if (a.change.cost != b.change.cost)
				 return a.change.cost < b.change.cost;
			 return a.value > b.value;
		 });

	int kept = 0;
	double bestValue = NEG;

	for (int i = 0; i < int(leftMoves.size()); ++i) {
		if (leftMoves[i].value > bestValue) {
			bestValue = leftMoves[i].value;
			leftMoves[kept++] = leftMoves[i];
		}
	}

	leftMoves.resize(kept);

	double maximum = 1e-10;
	TradeMove bestLeft{}, bestRight{};

	for (int b = mid + 2; b < r; ++b) {
		if ((b & 7) == 0 && elapsed() >= stop)
			break;

		enumerateAt(
			s, mid + 1, r, b, 2,
			[&](const Move &m, const Change &d) {
				i64 available = budget - s.cost - d.cost;

				int low = 0, high = kept;

				while (low < high) {
					int middle = (low + high) >> 1;

					if (leftMoves[middle].change.cost <= available)
						low = middle + 1;
					else
						high = middle;
				}

				if (!low)
					return;

				for (int index = low - 1; index >= max(0, low - 3); --index) {
					const TradeMove &a = leftMoves[index];

					Change total{
						a.change.cost + d.cost,
						a.change.gain + d.gain,
						a.change.risk + d.risk
					};

					double value = objectiveDelta(s, total, false, 0);

					if (value > maximum) {
						maximum = value;
						bestLeft = a;
						bestRight = {m, d, 0};
					}
				}
			}
		);
	}

	if (maximum > 1e-10) {
		executeMove(s, bestLeft.move, bestLeft.change);
		executeMove(s, bestRight.move, bestRight.change);
		remember(s);
	}
}

/** 小规模紧预算实例使用任务集合 DP 精确求最低费用。 */
void exactCost(double stop) {
	if (n > 22 || elapsed() >= stop)
		return;

	int states = 1 << n;
	int full = states - 1;

	vector<i64> dp(states, LLONG_MAX);
	vector<int> sum(states);
	vector<unsigned char> parent(states, 255);

	int need[23]{}, permitted[23]{};

	for (int i = 0; i < n; ++i) {
		for (int v : pred[i])
			need[i] |= 1 << v;

		for (int t = lo[i]; t <= hi[i]; ++t)
			permitted[t] |= 1 << i;
	}

	dp[0] = fixedCost;

	for (int mask = 0; mask < full; ++mask) {
		if ((mask & 8191) == 0 && elapsed() >= stop)
			return;

		if (mask) {
			int bit = mask & -mask;
			int u = __builtin_ctz(unsigned(bit));

			sum[mask] = sum[mask ^ bit] + outLen[u];
		}

		if (dp[mask] == LLONG_MAX)
			continue;

		int t = __builtin_popcount(unsigned(mask));
		int choices = permitted[t] & (full ^ mask);

		while (choices) {
			int bit = choices & -choices;
			choices ^= bit;

			int u = __builtin_ctz(unsigned(bit));

			if ((mask & need[u]) != need[u])
				continue;

			int next = mask | bit;
			i64 value = dp[mask] + i64(sum[mask]) * inPrice[u];

			if (value < dp[next]) {
				dp[next] = value;
				parent[next] = static_cast<unsigned char>(u);
			}
		}
	}

	if (dp[full] == LLONG_MAX)
		return;

	Perm p{};
	int mask = full;

	for (int i = n - 1; i >= 0; --i) {
		int u = parent[mask];

		if (u >= n)
			return;

		p[i] = u;
		mask ^= 1 << u;
	}

	Route s;
	s.load(p);
	remember(s);
}

/** 线性化目标中一条相邻边的贡献。 */
inline double linearEdge(int u, int v, double riskWeight, bool costOnly) {
	if (costOnly)
		return 0;

	return edge[u][v].gain - riskWeight * edge[u][v].risk;
}

struct Block {
	int at, length;
	int first, last;
	int output, price;
	int earliest, latest;
	int need;
};

struct WindowArc {
	double value;
	int block, parent, next;
};

static WindowArc windowArcs[MAX_ARCS];
static int windowHead[MAX_STATES];

static int subsetLength[1 << (MAX_WIDTH - 1)];
static int subsetOutput[1 << (MAX_WIDTH - 1)];

/** 根据选定切口将连续任务压缩为保持内部顺序的块。 */
int makeBlocks(
	const Route &s, int l, int r, int desired,
	Block *blocks, int *owner
) {
	int length = r - l;

	desired = clamp(desired, 1, length);

	bool cut[N]{};
	cut[l] = cut[r] = true;

	if (desired == length) {
		for (int i = l + 1; i < r; ++i)
			cut[i] = true;
	} else if (desired > 1) {
		pair<double, int> candidate[N];
		int count = 0;
		double noise = edgeSD * (0.20 + 2.8 * rng.real());

		for (int i = l + 1; i < r; ++i) {
			double value = guide[s.task[i - 1]][s.task[i]]
						 + noise * rng.real();

			candidate[count++] = {value, i};
		}

		nth_element(
			candidate, candidate + desired - 1,
			candidate + count
		);

		for (int i = 0; i < desired - 1; ++i)
			cut[candidate[i].second] = true;
	}

	fill(owner, owner + n, -1);

	int m = 0;

	for (int start = l; start < r;) {
		int end = start + 1;

		while (!cut[end])
			++end;

		Block b{};
		b.at = start;
		b.length = end - start;
		b.first = s.task[start];
		b.last = s.task[end - 1];
		b.output = s.sumO[end] - s.sumO[start];
		b.price = s.sumP[end] - s.sumP[start];
		b.earliest = 0;
		b.latest = n - b.length;

		for (int i = start; i < end; ++i) {
			int u = s.task[i];
			owner[u] = m;

			b.earliest = max(b.earliest, lo[u] - (i - start));
			b.latest = min(b.latest, hi[u] - (i - start));
		}

		blocks[m++] = b;
		start = end;
	}

	return m;
}

/*
滑动窗口 DP 的状态为最早未使用块 i 和后续块的已使用掩码。
每次可以选择窗口中任意尚未使用且前驱已经完成的块。
选择 i 后将窗口向右移动到新的最早未使用块。
同一状态保留不同末块的最优路径，以正确处理相邻收益。
*/
bool windowDP(
	const Route &s, Route &result,
	int l, int r, int desired, int requestedWidth,
	bool costOnly, double multiplier, double stop
) {
	if (r - l < 2 || elapsed() >= stop)
		return false;

	Block block[N];
	int owner[N];

	int m = makeBlocks(s, l, r, desired, block, owner);

	if (m < 2)
		return false;

	int width = min({requestedWidth, m, MAX_WIDTH});
	int offset[N]{};

	while (width >= 2) {
		i64 arcBound = 1;
		offset[0] = 0;

		for (int i = 0; i < m; ++i) {
			int w = min(width, m - i);
			int count = 1 << (w - 1);

			offset[i + 1] = offset[i] + count;

			arcBound += count + i64(count) * (w - 1) / 2;
		}

		if (offset[m] + 1 <= MAX_STATES && arcBound < MAX_ARCS)
			break;

		--width;
	}

	if (width < 2)
		return false;

	for (int i = 0; i < m; ++i) {
		Block &b = block[i];

		for (int t = b.at; t < b.at + b.length; ++t) {
			int u = s.task[t];

			for (int v : pred[u]) {
				int j = owner[v];

				if (j >= 0 && j < i && i - j < width)
					b.need |= 1 << (width - (i - j));
			}
		}
	}

	double reference = max(1.0, double(s.gain));
	double riskWeight = reference * RF;

	double costWeight = costOnly
		? 1.0 : reference * invBudget * multiplier;

	block[m] = {};
	block[m].last = l ? s.task[l - 1] : n;

	int rightTask = s.task[r];

	fill(windowHead, windowHead + offset[m] + 1, -1);

	windowArcs[0] = {0.0, m, -1, -1};
	windowHead[0] = 0;

	int arcCount = 1;

	subsetLength[0] = subsetOutput[0] = 0;

	for (int i = 0; i < m; ++i) {
		int w = min(width, m - i);
		int full = (1 << w) - 1;
		int states = 1 << (w - 1);

		int basePosition = block[i].at;
		int baseOutput = s.sumO[basePosition] - s.sumO[l];

		for (int subset = 0; subset < states; ++subset) {
			int state = offset[i] + subset;

			if ((state & 1023) == 0 && elapsed() >= stop)
				return false;

			if (subset) {
				int bit = subset & -subset;
				int j = i + 1 + __builtin_ctz(unsigned(bit));

				subsetLength[subset] =
					subsetLength[subset ^ bit] + block[j].length;

				subsetOutput[subset] =
					subsetOutput[subset ^ bit] + block[j].output;
			}

			int head = windowHead[state];

			if (head < 0)
				continue;

			int used = subset << 1;
			int choices = full ^ used;

			int position = basePosition + subsetLength[subset];
			int totalOutput = baseOutput + subsetOutput[subset];

			while (choices) {
				int bit = choices & -choices;
				choices ^= bit;

				int relative = __builtin_ctz(unsigned(bit));
				int j = i + relative;

				const Block &b = block[j];

				if (position < b.earliest || position > b.latest)
					continue;

				int need = b.need >> (width - relative);

				if (need & ~used)
					continue;

				int newUsed = used | bit;

				int advance = relative
					? 0 : __builtin_ctz(~unsigned(newUsed));

				int destination = offset[i + advance]
								+ (newUsed >> (advance + 1));

				double maximum = NEG;
				int parent = -1;

				for (int a = head; a >= 0; a = windowArcs[a].next) {
					const WindowArc &old = windowArcs[a];

					int u = block[old.block].last;

					double value = old.value
						+ linearEdge(u, b.first, riskWeight, costOnly);

					if (value > maximum) {
						maximum = value;
						parent = a;
					}
				}

				if (parent < 0)
					continue;

				maximum -= costWeight * double(totalOutput) * b.price;

				if (arcCount >= MAX_ARCS)
					return false;

				windowArcs[arcCount] = {
					maximum, j, parent, windowHead[destination]
				};

				windowHead[destination] = arcCount++;
			}
		}
	}

	double maximum = NEG;
	int last = -1;

	for (int a = windowHead[offset[m]]; a >= 0; a = windowArcs[a].next) {
		const WindowArc &old = windowArcs[a];

		double value = old.value + linearEdge(
			block[old.block].last, rightTask, riskWeight, costOnly
		);

		if (value > maximum) {
			maximum = value;
			last = a;
		}
	}

	if (last < 0)
		return false;

	Perm p = s.task;
	int position = r;

	while (last > 0) {
		const WindowArc &a = windowArcs[last];
		const Block &b = block[a.block];

		position -= b.length;

		if (position < l)
			return false;

		memcpy(
			p.data() + position,
			s.task.data() + b.at,
			sizeof(int) * b.length
		);

		last = a.parent;
	}

	if (position != l)
		return false;

	result.load(p);
	return true;
}

static double mergeValue[2 * N * N];
static int mergeParent[2 * N * N];

/*
两个序列的前缀并集唯一确定已完成任务集合。
状态记录两个前缀长度和最后一次选择的序列。
同一任务在两个父排列中出现时，自动跳过已经完成的副本。
若输入为两条互斥子序列，则额外维护跨序列前驱要求。
*/
bool mergeDP(
	const Route &s, const Perm *other,
	Route &result, int l, int r,
	bool backward, bool costOnly,
	double multiplier, double stop
) {
	if (r - l < 2 || elapsed() >= stop)
		return false;

	int a[N], b[N], atA[N], atB[N];
	int needA[N]{}, needB[N]{};

	fill(atA, atA + n, n + 1);
	fill(atB, atB + n, n + 1);

	int na = 0, nb = 0;
	int length = r - l;

	if (other) {
		for (int t = 0; t < length; ++t) {
			int pos = backward ? r - 1 - t : l + t;

			a[na] = s.task[pos];
			atA[a[na]] = na;
			++na;

			b[nb] = (*other)[pos];
			atB[b[nb]] = nb;
			++nb;
		}

		for (int i = 0; i < na; ++i)
			if (atB[a[i]] > n)
				return false;
	} else {
		int mode = rng.pick(4);
		bool side = rng.next() & 1;
		int remaining = 0;

		for (int t = 0; t < length; ++t) {
			int pos = backward ? r - 1 - t : l + t;
			int u = s.task[pos];

			if (mode == 0) {
				side = rng.next() & 1;
			} else if (mode == 1) {
				side = (t & 1);
			} else if (mode == 2) {
				if (!remaining) {
					side = !side;
					remaining = 1 + rng.pick(6);
				}

				--remaining;
			} else {
				double threshold = 0.22 + 0.56 * smith[u];

				if (backward)
					threshold = 1.0 - threshold;

				side = rng.real() < threshold;
			}

			if (side) {
				a[na] = u;
				atA[u] = na++;
			} else {
				b[nb] = u;
				atB[u] = nb++;
			}
		}

		if (!na || !nb)
			return false;

		for (int i = 0; i < na; ++i) {
			int u = a[i];
			const auto &required = backward ? succ[u] : pred[u];

			for (int v : required) {
				if (atB[v] <= n)
					needA[i] = max(needA[i], atB[v] + 1);
			}
		}

		for (int j = 0; j < nb; ++j) {
			int u = b[j];
			const auto &required = backward ? succ[u] : pred[u];

			for (int v : required) {
				if (atA[v] <= n)
					needB[j] = max(needB[j], atA[v] + 1);
			}
		}
	}

	int stride = nb + 1;
	int cells = 2 * (na + 1) * stride;

	fill(mergeValue, mergeValue + cells, NEG);
	mergeValue[0] = 0;
	mergeParent[0] = -1;

	int startTask = backward
		? s.task[r] : (l ? s.task[l - 1] : n);

	int endTask = backward
		? (l ? s.task[l - 1] : n) : s.task[r];

	double reference = max(1.0, double(s.gain));
	double riskWeight = reference * RF;
	double costWeight = costOnly
		? 1.0 : reference * invBudget * multiplier;

	int nextB[N];

	for (int j = 0; j <= nb; ++j)
		nextB[j] = j;

	int prefixA = 0;

	double maximum = NEG;
	int finalCell = -1;

	for (int i = 0; i <= na; ++i) {
		if ((i & 7) == 0 && elapsed() >= stop)
			return false;

		if (i) {
			int u = a[i - 1];
			prefixA += backward ? inPrice[u] : outLen[u];
		}

		int done = i;
		int total = prefixA;
		int nextA = i;

		for (int j = 0; j <= nb; ++j) {
			if (j && atA[b[j - 1]] >= i) {
				int u = b[j - 1];
				++done;
				total += backward ? inPrice[u] : outLen[u];
			}

			int index = 2 * (i * stride + j);

			if (mergeValue[index] <= NEG / 2 &&
				mergeValue[index + 1] <= NEG / 2)
				continue;

			int lastA = i ? a[i - 1] : startTask;
			int lastB = j ? b[j - 1] : startTask;

			if (done == length) {
				for (int side = 0; side < 2; ++side) {
					if (mergeValue[index + side] <= NEG / 2)
						continue;

					int u = side ? lastB : lastA;

					double value = mergeValue[index + side]
						+ (backward
							? linearEdge(endTask, u, riskWeight, costOnly)
							: linearEdge(u, endTask, riskWeight, costOnly));

					if (value > maximum) {
						maximum = value;
						finalCell = index + side;
					}
				}

				continue;
			}

			while (nextA < na && atB[a[nextA]] < j)
				++nextA;

			int k = nextB[j];

			while (k < nb && atA[b[k]] < i)
				++k;

			nextB[j] = k;

			int position = backward ? r - 1 - done : l + done;

			for (int side = 0; side < 2; ++side) {
				int u, destination;

				if (!side) {
					if (nextA >= na || needA[nextA] > j)
						continue;

					u = a[nextA];
					destination = 2 * ((nextA + 1) * stride + j);
				} else {
					if (k >= nb || needB[k] > i)
						continue;

					if (nextA < na && a[nextA] == b[k])
						continue;

					u = b[k];
					destination = 2 * (i * stride + k + 1) + 1;
				}

				if (position < lo[u] || position > hi[u])
					continue;

				double v0 = mergeValue[index];
				double v1 = mergeValue[index + 1];

				if (backward) {
					v0 += linearEdge(u, lastA, riskWeight, costOnly);
					v1 += linearEdge(u, lastB, riskWeight, costOnly);
				} else {
					v0 += linearEdge(lastA, u, riskWeight, costOnly);
					v1 += linearEdge(lastB, u, riskWeight, costOnly);
				}

				int previous = index + (v1 > v0);

				double value = max(v0, v1)
					- costWeight * double(total)
					* (backward ? outLen[u] : inPrice[u]);

				if (value > mergeValue[destination]) {
					mergeValue[destination] = value;
					mergeParent[destination] = previous;
				}
			}
		}
	}

	if (finalCell < 0)
		return false;

	Perm p = s.task;
	int position = backward ? l : r - 1;
	int count = 0;

	while (finalCell != 0 && finalCell >= 0) {
		int state = finalCell >> 1;
		int i = state / stride;
		int j = state % stride;

		int u;

		if (finalCell & 1) {
			if (!j)
				return false;
			u = b[j - 1];
		} else {
			if (!i)
				return false;
			u = a[i - 1];
		}

		if (position < l || position >= r)
			return false;

		p[position] = u;
		position += backward ? 1 : -1;
		finalCell = mergeParent[finalCell];
		++count;
	}

	if (count != length || finalCell != 0)
		return false;

	result.load(p);
	return true;
}

/** 根据两个排列的收益差和费用差估计达到预算边界所需的乘子。 */
double estimateMultiplier(const Route &s, const Route &candidate) {
	i64 dc = candidate.cost - s.cost;

	if (dc <= 0)
		return 1.0 + max(0.1, penalty);

	double reference = max(1.0, double(s.gain));

	double advantage = candidate.gain - s.gain
		- reference * RF * (candidate.risk - s.risk);

	double unit = reference * invBudget * double(dc);

	double estimate = advantage / max(1e-20, unit);

	return clamp(estimate * 1.015, 1.02, 1e10);
}

/** 使用真实得分接受 DP 结果，必要时提高费用乘子再求一次。 */
template<class Solver>
bool improveDP(
	Route &s, bool costOnly, double stop, Solver &&solver
) {
	if (elapsed() >= stop)
		return false;

	double multiplier = 1.0;

	if (!costOnly && double(budget - s.cost) * invBudget < 0.002 &&
		rng.pick(100) < 27) {
		multiplier += min(1e7, penalty) * rng.real();
	}

	Route candidate;

	if (!solver(candidate, multiplier))
		return false;

	remember(candidate);

	if (costOnly) {
		if (candidate.cost < s.cost) {
			s = candidate;
			return true;
		}

		return false;
	}

	if (candidate.cost > budget && elapsed() < stop) {
		double next = max(
			multiplier * 1.04,
			estimateMultiplier(s, candidate)
		);

		Route alternative;

		if (solver(alternative, next)) {
			remember(alternative);

			if (alternative.cost <= budget)
				candidate = alternative;
		}
	}

	if (candidate.cost <= budget &&
		candidate.score() > s.score() + 1e-13) {
		s = candidate;
		return true;
	}

	return false;
}

/** 调用双序列合并优化，并按真实目标决定是否替换当前排列。 */
bool improveMerge(
	Route &s, const Perm *other,
	int l, int r, bool backward, bool costOnly, double stop
) {
	return improveDP(
		s, costOnly, stop,
		[&](Route &result, double multiplier) {
			return mergeDP(
				s, other, result, l, r,
				backward, costOnly, multiplier, stop
			);
		}
	);
}

/** 调用滑动窗口优化，允许选择单任务或连续块作为重排单位。 */
bool improveWindow(
	Route &s, int l, int r, int desired, int width,
	bool costOnly, double stop
) {
	return improveDP(
		s, costOnly, stop,
		[&](Route &result, double multiplier) {
			return windowDP(
				s, result, l, r, desired, width,
				costOnly, multiplier, stop
			);
		}
	);
}

/** 小规模实例使用完整任务集合的相邻目标 DP 并搜索预算乘子。 */
bool smallOptimization(double stop) {
	if (n > MAX_WIDTH || !feasible)
		return false;

	Route s;
	s.load(bestPerm);

	double low = 1, high = 1;
	double multiplier = 1;

	for (int iteration = 0; iteration < 14 && elapsed() < stop; ++iteration) {
		Route candidate;

		if (!windowDP(
				s, candidate, 0, n, n, n,
				false, multiplier, stop))
			break;

		remember(candidate);

		if (candidate.cost <= budget) {
			if (multiplier == 1.0 &&
				candidate.gain == s.gain && s.gain > 0)
				return true;

			if (candidate.score() > s.score())
				s = candidate;

			if (multiplier == 1.0) {
				if (iteration >= 3)
					break;
			} else {
				high = multiplier;
				multiplier = sqrt(low * high);
			}
		} else {
			low = multiplier;

			if (high <= low) {
				high = max(
					low * 2.0,
					estimateMultiplier(s, candidate)
				);

				high = min(1e11, high);
			}

			multiplier = sqrt(low * high);

			if (multiplier <= low * 1.000001)
				multiplier = high;
		}
	}

	return false;
}

/** 生成费用主导、邻接主导以及带不同噪声的初始排列。 */
void initialize(double stop) {
	Route s;

	construct(s, false, 0, 0, 0);

	for (int pass = 0; pass < 26 && elapsed() < stop; ++pass) {
		bool backward = pass & 1;

		if (pass < 4) {
			construct(s, backward, 1 + pass / 2, 0, 0);
		} else if (pass < 8) {
			construct(
				s, backward, 2 + rng.pick(2),
				0.015 * (pass - 3), 0.025
			);
		} else {
			static constexpr double weights[] = {
				0.01, 0.025, 0.05, 0.1, 0.2,
				0.4, 0.8, 1.6, 3.2
			};

			double weight = weights[(pass - 8) / 2];

			construct(
				s, backward, 2 + rng.pick(2),
				weight, 0.015 + 0.12 * rng.real()
			);
		}
	}
}

/** 在尚未找到预算内排列时，集中资源搜索最低费用。 */
void searchBudget() {
	if (feasible || elapsed() >= timeLimit)
		return;

	if (n <= 22) {
		double now = elapsed();

		exactCost(now + 0.35 * max(0.0, timeLimit - now));

		if (feasible)
			return;
	}

	int round = 0;

	while (!feasible && elapsed() + 0.05 < timeLimit) {
		double start = elapsed();
		double duration = min(
			timeLimit - start,
			(round == 0 ? 65.0 : 35.0) + 0.43 * n
		);

		if (duration <= 0)
			break;

		double end = min(timeLimit, start + duration);

		Route s;
		s.load(cheapPerm);

		if (round > 0 && round % 4 == 3) {
			construct(
				s, rng.next() & 1, 1 + rng.pick(3),
				0.0, 0.04 + 0.17 * rng.real()
			);
		}

		if (feasible)
			break;

		if (!round) {
			descent(
				s, 0, n, start + duration * 0.31,
				true, n < 110 ? n : 7, 4
			);

			if (feasible)
				return;

			improveMerge(
				s, nullptr, 0, n, rng.next() & 1,
				true, start + duration * 0.42
			);
		}

		if (feasible)
			return;

		int l = 0, r = n;

		if (round > 1 && n > 55 && rng.pick(100) < 40) {
			int length = min(n, 30 + rng.pick(max(1, n / 2)));

			l = rng.pick(n - length + 1);
			r = l + length;
		}

		anneal(
			s, l, r,
			start + duration * 0.74,
			true, 0.64 + 0.68 * rng.real()
		);

		if (feasible)
			return;

		s.load(cheapPerm);

		descent(
			s, l, r, start + duration * 0.87,
			true, r - l < 100 ? r - l : 6, 3
		);

		if (feasible)
			return;

		if (elapsed() < end) {
			int length = r - l;

			improveWindow(
				s, l, r, length, length < 65 ? 10 : 8,
				true, end
			);
		}

		if (feasible)
			return;

		for (int k = 0; k < 3 && elapsed() < end; ++k) {
			improveMerge(
				s, nullptr, l, r, rng.next() & 1,
				true, end
			);

			if (feasible)
				return;
		}

		++round;
	}
}

/** 按不同空间尺度选取局部退火区间，偏向存在低价值连接的位置。 */
pair<int, int> chooseInterval(const Route &s, int round) {
	if (n < 24 || round % 12 == 0 || round % 12 == 7)
		return {0, n};

	int length;
	int type = rng.pick(100);

	if (type < 27)
		length = 15 + rng.pick(28);
	else if (type < 59)
		length = 35 + rng.pick(58);
	else if (type < 81)
		length = 70 + rng.pick(100);
	else
		length = 100 + rng.pick(max(1, n - 99));

	length = min(n, length);

	if (length == n && n > 50 && rng.pick(100) < 55)
		length = max(20, n / 2 + rng.pick(max(1, n / 3)));

	length = min(n, length);

	int l;

	if (rng.pick(100) < 66) {
		int center = weakCut(s, 0, n);

		int margin = length / 6;
		int offset = margin + rng.pick(max(1, length - 2 * margin));

		l = clamp(center - offset, 0, n - length);
	} else {
		l = rng.pick(n - length + 1);
	}

	return {l, l + length};
}

/** 依次使用精英重组、局部下降、预算补偿和两种动态规划强化候选。 */
void refine(
	Route &s, const Perm &parent, int l, int r,
	double stop, bool full, int round
) {
	double start = elapsed();

	if (start >= stop || s.cost > budget)
		return;

	int length = r - l;
	double duration = stop - start;

	if (s.task != parent && length >= 4) {
		double mergeStop = min(stop, start + duration * 0.30);

		improveMerge(
			s, &parent, l, r,
			rng.next() & 1, false, mergeStop
		);
	}

	if (elapsed() >= stop)
		return;

	int shortLimit = length < 75 ? length : (full ? 4 : 6);

	if (round % 9 == 4)
		shortLimit = min(length, 14);

	descent(
		s, l, r, start + duration * 0.52,
		false, shortLimit, full ? 3 : 2
	);

	if (elapsed() >= stop)
		return;

	if (s.score() + 0.00015 < bestScore)
		s.load(bestPerm);

	if (double(budget - s.cost) * invBudget < 0.02 &&
		rng.pick(100) < 58) {
		budgetTrade(s, l, r, start + duration * 0.72);
	}

	if (elapsed() >= stop)
		return;

	int width;

	if (length < 25)
		width = min(length, 10 + rng.pick(3));
	else if (length < 75)
		width = 8 + rng.pick(3);
	else if (length < 180)
		width = 7 + rng.pick(3);
	else
		width = 7 + rng.pick(2);

	if (rng.pick(100) < 74) {
		improveWindow(
			s, l, r, length, width,
			false, stop
		);
	}

	for (int trial = 0; trial < 8 && elapsed() < stop; ++trial) {
		if (rng.pick(100) < 48) {
			improveMerge(
				s, nullptr, l, r,
				rng.next() & 1, false, stop
			);
		} else {
			int desired = length;

			if (length > 12 && rng.pick(100) < 72) {
				int average = 2 + rng.pick(6);

				desired = min(
					length,
					max(7, length / average)
				);
			}

			int w = desired < 35
				? 8 + rng.pick(4)
				: 7 + rng.pick(3);

			improveWindow(
				s, l, r, desired, w,
				false, stop
			);
		}

		if (trial == 3 && s.score() + 0.0001 < bestScore)
			s.load(bestPerm);
	}
}

/** 在搜索末段集中优化具有较弱连接的短区间。 */
void finalPolish(double stop) {
	if (!feasible || movableCount < 2)
		return;

	Route s;
	s.load(bestPerm);

	int round = 0;

	while (elapsed() + 0.03 < stop) {
		int length = min(n, 12 + rng.pick(41));

		if (round % 7 == 0)
			length = min(n, 35 + rng.pick(100));

		int center = weakCut(s, 0, n);
		int l = clamp(center - rng.pick(length), 0, n - length);
		int r = l + length;

		double localStop = min(stop, elapsed() + 0.8 + 0.055 * length);

		if (round % 3 == 0) {
			descent(
				s, l, r, localStop,
				false, min(12, length), 2
			);
		} else if (round % 3 == 1) {
			improveWindow(
				s, l, r, length, min(10, length),
				false, localStop
			);
		} else {
			improveMerge(
				s, nullptr, l, r,
				rng.next() & 1, false, localStop
			);
		}

		if (round % 5 == 0)
			s.load(bestPerm);

		++round;
	}
}

/** 统一分配可行性搜索、全局探索、局部退火和精确邻域优化时间。 */
void solve() {
	prepareConstraints();
	prepareCosts();
	buildGuide(guideReference);

	double now = elapsed();

	initialize(
		min(timeLimit, now + min(100.0, 0.04 * max(0.0, timeLimit - now)))
	);

	if (movableCount < 2 || elapsed() >= timeLimit)
		return;

	if (!feasible)
		searchBudget();

	if (!feasible || elapsed() >= timeLimit)
		return;

	if (n <= MAX_WIDTH) {
		double start = elapsed();

		if (smallOptimization(
				start + 0.28 * max(0.0, timeLimit - start)))
			return;
	}

	Route initial;
	initial.load(bestPerm);

	double initialStop = min(
		timeLimit,
		elapsed() + min(95.0, 0.04 * max(0.0, timeLimit - elapsed()))
	);

	descent(
		initial, 0, n, initialStop,
		false, n < 110 ? n : 5, 3
	);

	if (elapsed() >= timeLimit)
		return;

	double searchStart = elapsed();
	double total = max(1.0, timeLimit - searchStart);

	double reserve = min(75.0, total * 0.025);
	double mainStop = timeLimit - reserve;

	int round = 0;
	int fullRounds = 0;
	int stagnant = 0;
	bool updatedGuide = false;

	while (elapsed() + 0.1 < mainStop) {
		double start = elapsed();
		double remaining = mainStop - start;
		double progress = (start - searchStart) / total;

		Route s;
		s.load(bestPerm);

		Perm parent = s.task;

		auto [l, r] = chooseInterval(s, round);

		int length = r - l;
		bool full = l == 0 && r == n;

		double duration;

		if (!round) {
			duration = min(remaining * 0.27, 55.0 + 1.65 * n);
		} else if (full) {
			duration = 22.0 + 0.47 * n;

			if (fullRounds % 4 == 2)
				duration *= 1.27;
		} else {
			duration = 0.9 + 0.116 * length
					 + 0.00036 * length * length;

			if (rng.pick(100) < 20)
				duration *= 1.45;
		}

		duration = min(duration, remaining);

		if (remaining < 1.25 * duration)
			duration = remaining;

		if (duration < 0.05)
			break;

		double roundStop = min(mainStop, start + duration);

		double fraction = full ? 0.77 : 0.73;

		if (round % 8 == 5)
			fraction = 0.64;

		double annealStop = min(roundStop, start + duration * fraction);

		double beforeScore = bestScore;

		if (full && round > 0) {
			++fullRounds;

			if (fullRounds % 5 == 2 && remaining > 20) {
				double adjacency = exp(-4.0 + 4.5 * rng.real());

				construct(
					s, rng.next() & 1, 2 + rng.pick(2),
					adjacency, 0.03 + 0.13 * rng.real()
				);

				if (s.cost > budget &&
					double(s.cost - budget) * invBudget > 0.08)
					s.load(cheapPerm);
			} else if (fullRounds % 5 == 4 && rng.pick(100) < 55) {
				s.load(cheapPerm);
			}
		}

		double heat;

		if (!round) {
			heat = 1.08;
		} else if (full) {
			static constexpr double heats[] = {
				0.56, 0.80, 1.14, 0.46, 0.87
			};

			heat = heats[fullRounds % 5];
		} else {
			static constexpr double heats[] = {
				0.45, 0.65, 0.86, 1.02, 1.18, 0.54, 0.76
			};

			heat = heats[rng.pick(7)];

			if (length < 35)
				heat *= 0.88;
		}

		if (stagnant > 16 && rng.pick(100) < 35)
			heat = min(1.28, heat * 1.32);

		if (progress > 0.87)
			heat *= 0.76;

		anneal(s, l, r, annealStop, false, heat);

		if (s.cost > budget)
			s.load(bestPerm);

		if (elapsed() < roundStop)
			refine(s, parent, l, r, roundStop, full, round);

		if (bestScore > beforeScore + 1e-11)
			stagnant = 0;
		else
			++stagnant;

		if (!updatedGuide && round >= 1 &&
			elapsed() + 45 < mainStop) {
			Route current;
			current.load(bestPerm);

			double relative = abs(
				double(current.gain) - guideReference
			) / max(1.0, guideReference);

			if (relative > 0.035)
				buildGuide(max(1.0, double(current.gain)));

			updatedGuide = true;
		}

		++round;
	}

	finalPolish(timeLimit);
}

/** 从程序启动时刻计时，独立复核答案后输出一行任务编号。 */
int main() {
	timeLimit = max(
		0.0,
		double(SEARCH_MS) - min(15.0, max(1.0, SEARCH_MS * 0.004))
	);

	readInput();

	if (n == 1) {
		puts("1");
		return 0;
	}

	solve();

	Perm answer = cheapPerm;

	if (feasible && validate(bestPerm, true)) {
		answer = bestPerm;
	} else if (validate(cheapPerm, true)) {
		answer = cheapPerm;
	} else if (!validate(answer, false)) {
		Route fallback;

		if (construct(fallback, false, 0, 0, 0))
			answer = fallback.task;
	}

	for (int i = 0; i < n; ++i)
		printf("%d%c", answer[i] + 1, i + 1 == n ? '\n' : ' ');

	return 0;
}
