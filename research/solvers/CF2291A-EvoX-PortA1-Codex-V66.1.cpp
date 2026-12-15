/*
CF2291A - Multi-Agent Collaboration Routing
GNU C++23

主要改进

1. 可行解构造
   利用 DAG 传递闭包、祖先及后继的时间窗容量收紧位置区间。
   删除冗余先后边，降低搜索过程中检查约束的开销。
   使用截止时间饱和条件，分别从正向、反向构造多种低费用排列。

2. 精确增量评价
   将收益和风险放大 1000 倍存储，费用全部使用 64 位整数。
   维护输出长度及输入单价前缀和。
   交换连续块 X、Y 时，费用增量为
	   O_Y * P_X - O_X * P_Y
   因此大多数邻域只需要常数次算术运算和边权查询。

3. 自适应模拟退火
   混合单点交换、块插入、不等长块交换、区间翻转和定向三切口移动。
   定向移动既考虑高收益边，也考虑原有连接被切断的机会成本。
   根据有效移动接受率调整温度，根据超预算频率调整费用惩罚。
   始终独立保存最低费用解和最高得分合法解。

4. 双向束搜索
   将排列划分为有向连续块，允许从尚未放置的前 K 个块中选择下一个。
   状态记录最早未放置块、局部位掩码和最后放置的块。
   对相同状态进行哈希合并，再保留评价最高的一批状态。

   放置块 j 时，只需计算它跨越的未放置块所产生的费用变化。
   每一对改变顺序的块恰好计算一次，因而累计费用增量是精确的。
   反向搜索交换输出长度和输入单价的角色，复用同一个转移过程。

   当位掩码重新变成零时，该前缀可以直接接回原排列后缀。
   此时使用完整非线性目标和真实预算评价候选，并独立保存改善。
   这样一次搜索可以同时调整多个位置，也能保留中途发现的改善。

5. 多切口定向搜索
   在当前排列上建立候选连接图，搜索 3、5、7 切口循环重连以及
   四切口双桥移动。预计算区间平移余量和先后边二维前缀和，
   快速判断新排列是否满足时间窗及先后关系。
   只接受组成单条完整路径且真实得分改善的重连。

6. 运行限制
   所有阶段共享从程序启动开始计算的 SEARCH_MS 截止时间。
   小规模紧预算实例还使用精确最低费用子集动态规划。
   主要工作数组预分配，峰值内存按数组规模估算低于 128 MiB。

这是限时启发式求解器。一般规模下无法保证全局最优，极端紧预算
实例也可能来不及找到预算内排列。按照任务限制，未使用工具编译或
实测本版本，因此无法确认相对于原始 433.8985 分的实际提升幅度。
*/

#ifndef SEARCH_MS
#define SEARCH_MS 4500
#endif

#include <bits/stdc++.h>
using namespace std;

using i64 = long long;
using u64 = unsigned long long;
using u32 = unsigned int;
using Clock = chrono::steady_clock;

static const auto programStart = Clock::now();

constexpr int N = 505;
constexpr double NEG = -1e100;
constexpr double RISK = 0.000002;
constexpr int MAX_WIDTH = 4096;
constexpr int MAX_LOOK = 28;
constexpr int HASH_SIZE = 1 << 18;

using Perm = array<int, N>;

int n, initialLength, originalEdgeCount;
i64 budget, fixedCost;
double invBudget, deadline;

int outLen[N], price[N], outPrice[N], quality;
int lo[N], hi[N], originalLo[N], originalHi[N];

vector<int> pred[N], succ[N];
vector<pair<int, int>> originalEdges;
vector<int> topo, flexibleTasks;
bitset<N> ancestors[N], descendants[N];

struct Edge {
	int gain = 0;
	int risk = 0;
};

Edge edge[N][N];
double guide[N][N];
bool adjacent[N][N];

int nextList[N][N], prevList[N][N];
int nextSize[N], prevSize[N];

double smith[N], forwardRank[N], reverseRank[N];
double edgeSigma = 1.0;
double pairSigma = 1.0;
double costNorm = 1.0;
double meanEdge = 0.0;

struct Random {
	u64 state = 0x243f6a8885a308d3ULL;

	/** xorshift64* 生成快速随机整数。 */
	inline u32 next() {
		u64 x = state;
		x ^= x >> 12;
		x ^= x << 25;
		x ^= x >> 27;
		state = x;
		return u32((x * 2685821657736338717ULL) >> 32);
	}

	/** 均匀映射到 [0,k)。 */
	inline int operator()(int k) {
		return int((u64(next()) * u32(k)) >> 32);
	}

	/** 返回严格位于零和一之间的随机数。 */
	inline double real() {
		return (double(next()) + 0.5) / 4294967296.0;
	}
} rng;

/** 读取从程序启动开始经过的毫秒数。 */
inline double elapsed() {
	return chrono::duration<double, milli>(
		Clock::now() - programStart
	).count();
}

/** 读取非负整数，或精确读取放大一千倍的十进制数。 */
inline i64 readNumber(bool scaled = false) {
	int c = getchar();
	while (c <= 32 && c != EOF)
		c = getchar();

	i64 x = 0;

	while (c >= '0' && c <= '9') {
		x = x * 10 + c - '0';
		c = getchar();
	}

	if (!scaled)
		return x;

	int fraction = 0, digits = 0;

	if (c == '.') {
		c = getchar();

		while (c >= '0' && c <= '9') {
			if (digits < 3) {
				fraction = fraction * 10 + c - '0';
				++digits;
			}
			c = getchar();
		}
	}

	while (digits < 3) {
		fraction *= 10;
		++digits;
	}

	return x * 1000 + fraction;
}

/** 读入实例，分离与排列无关的费用。 */
void readInput() {
	n = int(readNumber());
	initialLength = int(readNumber());
	budget = readNumber();
	invBudget = 1.0 / double(budget);

	for (int i = 0; i < n; ++i) {
		quality += int(readNumber(true));
		outLen[i] = int(readNumber());
		price[i] = int(readNumber());
		outPrice[i] = int(readNumber());

		fixedCost += i64(initialLength) * price[i]
				   + i64(outLen[i]) * outPrice[i];

		rng.state ^= u64(outLen[i] + 1)
				   * (0x9e3779b97f4a7c15ULL + 2ULL * i);
		rng.next();
	}

	if (!rng.state)
		rng.state = 0xd1b54a32d192ed03ULL;

	for (int i = 0; i < n; ++i)
		for (int j = 0; j < n; ++j)
			edge[i][j].gain = int(readNumber(true));

	for (int i = 0; i < n; ++i)
		for (int j = 0; j < n; ++j)
			edge[i][j].risk = int(readNumber(true));

	originalEdgeCount = int(readNumber());

	for (int i = 0; i < originalEdgeCount; ++i) {
		int u = int(readNumber()) - 1;
		int v = int(readNumber()) - 1;
		originalEdges.emplace_back(u, v);
		succ[u].push_back(v);
		pred[v].push_back(u);
	}

	for (int i = 0; i < n; ++i) {
		originalLo[i] = lo[i] = int(readNumber()) - 1;
		originalHi[i] = hi[i] = int(readNumber()) - 1;
	}
}

/** 计算传递闭包、删除冗余约束并利用容量收紧时间窗。 */
void prepareConstraints() {
	int degree[N] = {};
	queue<int> q;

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

	for (int i = n - 1; i >= 0; --i) {
		int u = topo[i];
		for (int v : succ[u]) {
			descendants[u] |= descendants[v];
			descendants[u].set(v);
		}
	}

	for (int i = 0; i < n; ++i) {
		pred[i].clear();
		succ[i].clear();
	}

	for (auto [u, v] : originalEdges) {
		if ((descendants[u] & ancestors[v]).none()) {
			succ[u].push_back(v);
			pred[v].push_back(u);
		}
	}

	for (int pass = 0; pass < 4; ++pass) {
		bool changed = false;

		for (int u : topo) {
			int frequency[N] = {};
			for (int v = 0; v < n; ++v)
				if (ancestors[u][v])
					++frequency[lo[v]];

			int count = 0, bound = lo[u];

			for (int t = n - 1; t >= 0; --t) {
				count += frequency[t];
				if (count)
					bound = max(bound, t + count);
			}

			if (bound != lo[u]) {
				lo[u] = bound;
				changed = true;
			}
		}

		for (int i = n - 1; i >= 0; --i) {
			int u = topo[i], frequency[N] = {};

			for (int v = 0; v < n; ++v)
				if (descendants[u][v])
					++frequency[hi[v]];

			int count = 0, bound = hi[u];

			for (int t = 0; t < n; ++t) {
				count += frequency[t];
				if (count)
					bound = min(bound, t - count);
			}

			if (bound != hi[u]) {
				hi[u] = bound;
				changed = true;
			}
		}

		bool occupied[N] = {};

		for (int i = 0; i < n; ++i)
			if (lo[i] == hi[i])
				occupied[lo[i]] = true;

		for (int i = 0; i < n; ++i) {
			while (lo[i] < hi[i] && occupied[lo[i]]) {
				++lo[i];
				changed = true;
			}

			while (lo[i] < hi[i] && occupied[hi[i]]) {
				--hi[i];
				changed = true;
			}
		}

		if (!changed)
			break;
	}

	bool fixed[N] = {};

	for (int i = 0; i < n; ++i)
		if (lo[i] == hi[i])
			fixed[lo[i]] = true;

	for (int i = 0; i < n; ++i)
		if (!fixed[i])
			flexibleTasks.push_back(i);
}

/** 判断有向相邻关系是否违反已知必要条件。 */
inline bool possibleEdge(int u, int v) {
	if (u == n)
		return v != n && lo[v] == 0 && pred[v].empty();

	if (v == n)
		return hi[u] == n - 1 && succ[u].empty();

	return u != v && !descendants[v][u]
		&& lo[u] + 1 <= hi[v]
		&& hi[u] + 1 >= lo[v]
		&& (descendants[u] & ancestors[v]).none();
}

/** 根据费用排序、风险和相邻机会成本建立定向候选表。 */
void prepareWeights() {
	vector<int> order(n);
	iota(order.begin(), order.end(), 0);

	sort(order.begin(), order.end(), [](int a, int b) {
		i64 x = i64(outLen[a]) * price[b];
		i64 y = i64(outLen[b]) * price[a];
		return x != y ? x < y : a < b;
	});

	for (int i = 0; i < n; ++i)
		smith[order[i]] = double(i) / max(1, n - 1);

	double estimate = quality;
	double pairSquare = 0.0;

	for (int i = 0; i < n; ++i) {
		double f = 0, b = 0;

		for (int v : succ[i])
			f += smith[v];
		for (int v : pred[i])
			b += smith[v];

		forwardRank[i] = succ[i].empty()
			? smith[i] : 0.76 * smith[i] + 0.24 * f / succ[i].size();

		reverseRank[i] = pred[i].empty()
			? smith[i] : 0.76 * smith[i] + 0.24 * b / pred[i].size();

		int maximum = 0, count = 0;
		double sum = 0.0;

		for (int j = 0; j < n; ++j) {
			adjacent[i][j] = possibleEdge(i, j);

			double pairDifference =
				double(outLen[i]) * price[j]
				- double(outLen[j]) * price[i];

			pairSquare += pairDifference * pairDifference;

			if (adjacent[i][j]) {
				maximum = max(maximum, edge[i][j].gain);
				sum += edge[i][j].gain;
				++count;
			}
		}

		if (count) {
			estimate += (0.78 * maximum + 0.22 * sum / count)
					  * (n - 1.0) / n;
		}
	}

	pairSigma = max(
		1.0, sqrt(pairSquare / max(1, n * (n - 1)))
	);

	costNorm = 1.0 / pairSigma;

	double rowBest[N], columnBest[N];

	fill(rowBest, rowBest + N, NEG);
	fill(columnBest, columnBest + N, NEG);

	double sum = 0.0, squares = 0.0;
	int count = 0;

	for (int i = 0; i < n; ++i) {
		adjacent[n][i] = possibleEdge(n, i);
		adjacent[i][n] = possibleEdge(i, n);

		for (int j = 0; j < n; ++j) {
			double value = 0.001 * (
				edge[i][j].gain - estimate * RISK * edge[i][j].risk
			);

			guide[i][j] = value;

			if (!adjacent[i][j])
				continue;

			rowBest[i] = max(rowBest[i], value);
			columnBest[j] = max(columnBest[j], value);

			sum += value;
			squares += value * value;
			++count;
		}
	}

	if (count) {
		meanEdge = sum / count;
		edgeSigma = sqrt(max(
			0.000001, squares / count - meanEdge * meanEdge
		));
	}

	for (int i = 0; i < n; ++i) {
		for (int j = 0; j < n; ++j) {
			if (!adjacent[i][j])
				continue;

			guide[i][j] -= 0.42 * (
				rowBest[i] + columnBest[j] - 2.0 * meanEdge
			);

			nextList[i][nextSize[i]++] = j;
			prevList[j][prevSize[j]++] = i;
		}
	}

	for (int i = 0; i < n; ++i) {
		sort(nextList[i], nextList[i] + nextSize[i],
			 [i](int a, int b) {
				 return guide[i][a] > guide[i][b];
			 });

		sort(prevList[i], prevList[i] + prevSize[i],
			 [i](int a, int b) {
				 return guide[a][i] > guide[b][i];
			 });
	}
}

struct Change {
	i64 cost = 0;
	int gain = 0;
	int risk = 0;
};

struct Route {
	Perm task{};
	int pos[N] = {};
	int os[N] = {};
	int ps[N] = {};
	i64 cost = 0;
	int gain = 0, risk = 0;

	/** 增量维护指定区间的逆排列和费用前缀和。 */
	inline void refresh(int l, int r) {
		int o = os[l], p = ps[l];

		for (int i = l; i < r; ++i) {
			int u = task[i];

			pos[u] = i;
			os[i + 1] = o += outLen[u];
			ps[i + 1] = p += price[u];
		}
	}

	/** 从完整排列重新计算收益、风险、费用及辅助数组。 */
	void load(const Perm &permutation) {
		task = permutation;
		task[n] = n;
		pos[n] = n;
		os[0] = ps[0] = 0;
		refresh(0, n);

		gain = quality;
		risk = 0;
		cost = fixedCost;

		for (int i = 0; i < n; ++i) {
			int u = task[i];
			cost += i64(os[i]) * price[u];

			if (i) {
				const Edge &e = edge[task[i - 1]][u];
				gain += e.gain;
				risk += e.risk;
			}
		}
	}

	/** 返回省略公共常量后的真实对数得分。 */
	inline double score() const {
		return log(max(1e-20, double(gain)))
			 - cost * invBudget - risk * RISK;
	}
};

Perm bestPerm{}, cheapestPerm{}, epochPerm{};
i64 minimumCost = LLONG_MAX;
double bestScore = NEG, epochScore = NEG;
bool feasible = false;

/** 分别更新最低费用解、全局合法最优解和本轮最优解。 */
inline void remember(const Route &r) {
	if (r.cost < minimumCost) {
		minimumCost = r.cost;
		cheapestPerm = r.task;
	}

	if (r.cost > budget)
		return;

	double value = r.score();

	if (!feasible || value > bestScore + 1e-14) {
		feasible = true;
		bestScore = value;
		bestPerm = r.task;
	}

	if (value > epochScore + 1e-14) {
		epochScore = value;
		epochPerm = r.task;
	}
}

/** 独立验证原始时间窗、全部先后约束、排列及预算。 */
bool validate(const Perm &p, bool checkBudget) {
	int position[N];
	bool seen[N] = {};
	i64 length = initialLength, total = 0;

	for (int i = 0; i < n; ++i) {
		int u = p[i];

		if (u < 0 || u >= n || seen[u])
			return false;

		if (i < originalLo[u] || i > originalHi[u])
			return false;

		seen[u] = true;
		position[u] = i;

		total += length * price[u] + i64(outLen[u]) * outPrice[u];
		length += outLen[u];
	}

	for (auto [u, v] : originalEdges)
		if (position[u] >= position[v])
			return false;

	return !checkBudget || total <= budget;
}

/** 使用剩余截止时间容量构造正向或反向安全拓扑排列。 */
bool construct(Route &r, bool backward, int mode,
			   double linkWeight, double noise) {
	int release[N], due[N], degree[N], counts[N] = {};
	bool used[N] = {};
	Perm permutation{};

	for (int u = 0; u < n; ++u) {
		release[u] = backward ? n - 1 - hi[u] : lo[u];
		due[u] = backward ? n - 1 - lo[u] : hi[u];

		degree[u] = backward
			? int(succ[u].size()) : int(pred[u].size());

		++counts[due[u]];
	}

	int previous = n;

	for (int t = 0; t < n; ++t) {
		int limit = n - 1, total = 0;

		for (int d = t; d < n; ++d) {
			total += counts[d];

			if (total >= d - t + 1) {
				limit = d;
				break;
			}
		}

		int chosen = -1;
		double maximum = NEG;

		for (int u = 0; u < n; ++u) {
			if (used[u] || degree[u] || release[u] > t ||
				due[u] > limit || due[u] < t)
				continue;

			double value;

			if (mode == 0) {
				value = -double(due[u]);
			} else {
				double rank = mode == 1
					? smith[u]
					: (backward ? reverseRank[u] : forwardRank[u]);

				value = backward ? rank : -rank;

				if (mode == 3) {
					value -= 0.18 * (due[u] - t) / n;

					int unlock = backward
						? int(pred[u].size()) : int(succ[u].size());

					value += 0.025 * min(8, unlock);
				}

				if (mode == 4) {
					value *= 0.28;
					value -= 0.5 * (release[u] + due[u]) / n;
				}

				if (previous != n) {
					double w = backward
						? guide[u][previous] : guide[previous][u];

					value += linkWeight * w / max(1.0, edgeSigma);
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
		--counts[due[chosen]];
		permutation[backward ? n - 1 - t : t] = chosen;

		const auto &next = backward ? pred[chosen] : succ[chosen];

		for (int v : next)
			--degree[v];

		previous = chosen;
	}

	r.load(permutation);
	remember(r);
	return true;
}

/** 在当前收益单位下计算对数目标增量及超预算惩罚。 */
inline double deltaValue(const Route &r, const Change &d,
						 bool costOnly, double penalty = 0.0) {
	if (costOnly)
		return -double(d.cost) * costNorm;

	double a = max(0.001, double(r.gain));
	double b = max(0.001, double(r.gain + d.gain));
	double mid = 0.5 * (a + b);
	double x = (b - a) / mid;

	double gainPart;

	if (abs(x) < 0.04) {
		double y = x * x;
		gainPart = (b - a) * (1.0 + y / 12.0 + y * y / 80.0);
	} else {
		gainPart = mid * log(b / a);
	}

	double dc = double(d.cost);

	if (penalty > 0.0) {
		i64 oldExcess = max<i64>(0, r.cost - budget);
		i64 newExcess = max<i64>(0, r.cost + d.cost - budget);

		dc += penalty * double(newExcess - oldExcess);
	}

	return 0.001 * (
		gainPart - mid * (dc * invBudget + d.risk * RISK)
	);
}

/** 在硬预算限制下评价候选移动。 */
inline double hardDelta(const Route &r, const Change &d, bool costOnly) {
	if (!costOnly && r.cost + d.cost > budget)
		return NEG;
	// 硬预算下从同一条路线比较多个动作，倍率必须与候选无关。
	// 保留退火的双向对称尺度，仅修正择优步骤中的排序。
	if (costOnly) return deltaValue(r, d, true);
	const double a = max(0.001, double(r.gain));
	const double b = max(0.001, double(r.gain + d.gain));
	return 0.001 * a * (log(b / a) - d.cost * invBudget - d.risk * RISK);
}

struct Move {
	int a, b, c, d;
};

/** 检查区间整体平移后的时间窗。 */
inline bool fits(const Route &r, int a, int b, int shift) {
	if (shift > 0) {
		for (int i = a; i < b; ++i)
			if (i + shift > hi[r.task[i]])
				return false;
	} else if (shift < 0) {
		for (int i = b - 1; i >= a; --i)
			if (i + shift < lo[r.task[i]])
				return false;
	}

	return true;
}

/** 检查 ABC 变为 CBA 时改变方向的所有约束。 */
inline bool legal(const Route &r, const Move &m) {
	int a = m.a, b = m.b, c = m.c, d = m.d;
	int x = b - a, z = d - c;

	if (a + d - b > hi[r.task[a]] ||
		d - 1 + a - c < lo[r.task[d - 1]])
		return false;

	if (!fits(r, a, b, d - b) ||
		!fits(r, c, d, a - c))
		return false;

	if (b < c && x != z && !fits(r, b, c, z - x))
		return false;

	if (!originalEdgeCount)
		return true;

	if (b == c && x > z) {
		for (int i = c; i < d; ++i)
			for (int v : pred[r.task[i]])
				if (r.pos[v] >= a && r.pos[v] < b)
					return false;
	} else {
		for (int i = a; i < b; ++i)
			for (int v : succ[r.task[i]])
				if (r.pos[v] >= b && r.pos[v] < d)
					return false;

		if (b < c) {
			for (int i = c; i < d; ++i)
				for (int v : pred[r.task[i]])
					if (r.pos[v] >= b && r.pos[v] < c)
						return false;
		}
	}

	return true;
}

/** 累加一个切口更换连接目标产生的边权变化。 */
inline void reconnect(const Route &r, int cut, int target, Change &d) {
	int u = cut ? r.task[cut - 1] : n;

	const Edge &oldEdge = edge[u][r.task[cut]];
	const Edge &newEdge = edge[u][r.task[target]];

	d.gain += newEdge.gain - oldEdge.gain;
	d.risk += newEdge.risk - oldEdge.risk;
}

/** 用区间前缀和及切口边权计算精确移动增量。 */
inline Change evaluate(const Route &r, const Move &m) {
	int a = m.a, b = m.b, c = m.c, d = m.d;

	i64 oa = r.os[b] - r.os[a];
	i64 pa = r.ps[b] - r.ps[a];
	i64 oc = r.os[d] - r.os[c];
	i64 pc = r.ps[d] - r.ps[c];

	Change result{oc * pa - oa * pc, 0, 0};

	if (b == c) {
		reconnect(r, a, b, result);
		reconnect(r, b, d, result);
		reconnect(r, d, a, result);
	} else {
		i64 ob = r.os[c] - r.os[b];
		i64 pb = r.ps[c] - r.ps[b];

		result.cost += ob * pa - oa * pb + oc * pb - ob * pc;

		reconnect(r, a, c, result);
		reconnect(r, c, a, result);
		reconnect(r, b, d, result);
		reconnect(r, d, b, result);
	}

	return result;
}

/** 执行块交换并修复受影响的统计量。 */
inline void apply(Route &r, const Move &m, const Change &change) {
	int a = m.a, b = m.b, c = m.c, d = m.d;
	int x = b - a, y = c - b, z = d - c;
	int *p = r.task.data();

	if (x == z) {
		for (int i = 0; i < x; ++i)
			swap(p[a + i], p[c + i]);
	} else {
		int buffer[N];

		memcpy(buffer, p + c, z * sizeof(int));

		if (y)
			memcpy(buffer + z, p + b, y * sizeof(int));

		memcpy(buffer + z + y, p + a, x * sizeof(int));
		memcpy(p + a, buffer, (d - a) * sizeof(int));
	}

	r.refresh(a, d);
	r.cost += change.cost;
	r.gain += change.gain;
	r.risk += change.risk;
}

/** 多尺度采样位移，兼顾附近调整和远距离跳跃。 */
inline int distanceSample(int maximum) {
	int t = rng(100);

	int cap = t < 15 ? 3 :
			  t < 35 ? 8 :
			  t < 56 ? 20 :
			  t < 73 ? 48 :
			  t < 87 ? 110 : maximum;

	return 1 + rng(min(maximum, cap));
}

/** 按偏向短块的分布采样连续块长度。 */
inline int blockLength() {
	int t = rng(100);

	if (t < 43) return 1;
	if (t < 65) return 2;
	if (t < 81) return 3 + rng(3);
	if (t < 94) return 6 + rng(7);
	return 13 + rng(24);
}

/** 对若干随机切口进行锦标赛，选出较弱的原有连接。 */
inline int weakCut(const Route &r) {
	int cut = 1 + rng(n - 1);
	double best = guide[r.task[cut - 1]][r.task[cut]];

	int count = 2 + rng(5);

	for (int i = 0; i < count; ++i) {
		int j = 1 + rng(n - 1);
		double value = guide[r.task[j - 1]][r.task[j]];

		if (value < best) {
			cut = j;
			best = value;
		}
	}

	return cut;
}

/** 生成插入、单点交换和等长或不等长块交换。 */
inline bool randomMove(const Route &r, Move &m) {
	int i = flexibleTasks[rng(int(flexibleTasks.size()))];
	int u = r.task[i];

	bool right = rng.next() & 1;
	int leftRoom = i - lo[u], rightRoom = hi[u] - i;

	if ((right && !rightRoom) || (!right && !leftRoom))
		right = !right;

	int room = right ? rightRoom : leftRoom;

	if (room <= 0)
		return false;

	int distance = distanceSample(room);
	int type = rng(100);

	if (type < 25) {
		int j = right ? i + distance : i - distance;
		int a = min(i, j), c = max(i, j);

		m = {a, a + 1, c, c + 1};
		return true;
	}

	int capacity = right ? n - i - distance : i + 1 - distance;
	int len = min(capacity, blockLength());

	if (len < 1)
		return false;

	int other = distance;

	if (type >= 74) {
		if (type < 90) {
			len = min(len, distance);
			other = len;
		} else {
			other = min(distance, blockLength());
		}
	}

	if (right) {
		int b = i + len, d = b + distance;
		m = {i, b, d - other, d};
	} else {
		int d = i + 1, c = d - len, a = c - distance;
		m = {a, a + other, c, d};
	}

	return true;
}

/** 从定向候选表前部优先抽取高价值连接。 */
inline int candidateIndex(int count) {
	int cap = min(count, rng(100) < 72 ? 13 : 48);
	int j = rng(cap);

	if (rng.next() & 1)
		j = min(j, rng(cap));

	return j;
}

/** 选择一至两条高价值新边，补全一个三切口重连。 */
inline bool guidedMove(const Route &r, Move &m) {
	int cut = rng(100) < 59
		? weakCut(r)
		: flexibleTasks[rng(int(flexibleTasks.size()))] + rng(2);

	bool outgoing = rng.next() & 1;

	if (cut == 0) outgoing = false;
	if (cut == n) outgoing = true;

	int x = -1, y = -1;

	for (int trial = 0; trial < 3; ++trial) {
		if (outgoing) {
			int u = r.task[cut - 1];

			if (!nextSize[u])
				return false;

			int v = nextList[u][candidateIndex(nextSize[u])];

			x = cut;
			y = r.pos[v];
		} else {
			int v = r.task[cut];

			if (!prevSize[v])
				return false;

			int u = prevList[v][candidateIndex(prevSize[v])];

			x = r.pos[u] + 1;
			y = cut;
		}

		if (x != y)
			break;
	}

	if (x == y)
		return false;

	if (rng(100) < 21) {
		int shift = rng(2);
		int i = x - shift, j = y - shift;

		if (i >= 0 && j >= 0 && i < n && j < n) {
			int a = min(i, j), c = max(i, j);
			m = {a, a + 1, c, c + 1};
			return true;
		}
	}

	if (rng(100) < 47) {
		for (int trial = 0; trial < 3; ++trial) {
			int z = -1;

			if ((rng.next() & 1) && y > 0) {
				int u = r.task[y - 1];

				if (nextSize[u]) {
					int v = nextList[u][candidateIndex(nextSize[u])];
					z = r.pos[v];
				}
			} else if (x < n) {
				int v = r.task[x];

				if (prevSize[v]) {
					int u = prevList[v][candidateIndex(prevSize[v])];
					z = r.pos[u] + 1;
				}
			}

			if (z < 0 || z == x || z == y)
				continue;

			if (x < y) {
				if (z < x) {
					m = {z, x, x, y};
					return true;
				}

				if (z > y) {
					m = {x, y, y, z};
					return true;
				}
			} else if (z > y && z < x) {
				m = {y, z, z, x};
				return true;
			}
		}
	}

	if (x > y) {
		int room = x - y - 1;

		if (room <= 0)
			return false;

		int distance = distanceSample(room);
		int z = (rng.next() & 1) ? y + distance : x - distance;

		m = {y, z, z, x};
	} else {
		bool before = rng.next() & 1;

		if (!x) before = false;
		if (y == n) before = true;

		if (before) {
			if (!x) return false;
			m = {x - distanceSample(x), x, x, y};
		} else {
			if (y == n) return false;
			m = {x, y, y, y + distanceSample(n - y)};
		}
	}

	return true;
}

/** 使用 Metropolis 概率接受下降移动。 */
inline bool acceptMove(double delta, double temperature) {
	if (delta >= 0.0)
		return true;

	if (delta < -22.0 * temperature)
		return false;

	return rng.real() < exp(delta / temperature);
}

/** 计算并尝试一段短区间的完整翻转。 */
void reverseMove(Route &r, bool costOnly, double penalty,
				 double temperature, int &valid, int &accepted) {
	if (n < 3)
		return;

	int len = min(n, 3 + rng(11));

	if (rng(100) < 9)
		len = min(n, 12 + rng(35));

	int a = rng(n - len + 1), d = a + len;
	Change change;
	i64 os = 0, ps = 0;

	for (int i = a; i < d; ++i) {
		int u = r.task[i], destination = a + d - 1 - i;

		if (destination < lo[u] || destination > hi[u])
			return;

		for (int v : succ[u])
			if (r.pos[v] < d)
				return;

		change.cost += i64(outLen[u]) * ps - os * price[u];

		os += outLen[u];
		ps += price[u];

		if (i > a) {
			int v = r.task[i - 1];
			change.gain += edge[u][v].gain - edge[v][u].gain;
			change.risk += edge[u][v].risk - edge[v][u].risk;
		}
	}

	int left = a ? r.task[a - 1] : n;
	int right = r.task[d];
	int first = r.task[a], last = r.task[d - 1];

	change.gain += edge[left][last].gain + edge[first][right].gain
				 - edge[left][first].gain - edge[last][right].gain;

	change.risk += edge[left][last].risk + edge[first][right].risk
				 - edge[left][first].risk - edge[last][right].risk;

	++valid;

	double delta = deltaValue(r, change, costOnly, penalty);

	if (!acceptMove(delta, temperature))
		return;

	reverse(r.task.begin() + a, r.task.begin() + d);
	r.refresh(a, d);

	r.cost += change.cost;
	r.gain += change.gain;
	r.risk += change.risk;

	if (abs(delta) > 1e-12)
		++accepted;

	remember(r);
}

/** 根据实际接受率和超预算频率自适应控制退火。 */
void anneal(Route &r, double stop, bool costOnly,
			double heat, double &penalty) {
	double start = elapsed(), duration = stop - start;

	if (duration <= 0.02 || flexibleTasks.empty())
		return;

	double costScale = pairSigma * invBudget * max(0.001, r.gain * 0.001);

	double initialTemperature = costOnly
		? 2.7
		: max({0.0001, 0.50 * edgeSigma, 2.15 * costScale});

	initialTemperature *= heat;

	double correction = 0.0;

	int valid = 0, accepted = 0;
	int observations = 0, excess = 0;
	int batches = 0;

	while (true) {
		double now = elapsed();

		if (now >= stop)
			break;

		double progress = (now - start) / duration;

		double temperature = initialTemperature * exp(
			correction - (costOnly ? 6.5 : 3.65) * progress
		);

		temperature = max(temperature, 1e-12);

		for (int iteration = 0; iteration < 384; ++iteration) {
			int type = rng(100);

			if (type < 3) {
				reverseMove(r, costOnly, penalty, temperature,
							valid, accepted);
				continue;
			}

			Move m;

			bool generated = !costOnly && type < 38
				? guidedMove(r, m) : randomMove(r, m);

			if (!generated || !legal(r, m))
				continue;

			Change d = evaluate(r, m);

			double delta = deltaValue(r, d, costOnly, penalty);

			++valid;

			if (!acceptMove(delta, temperature))
				continue;

			if (abs(delta) > 1e-12)
				++accepted;

			apply(r, m, d);
			remember(r);
		}

		if (costOnly && feasible)
			return;

		++batches;
		++observations;
		excess += r.cost > budget;

		if ((batches & 7) == 0) {
			if (valid >= 180 && progress < 0.89) {
				double rate = (accepted + 0.5) / (valid + 4.0);

				double target = costOnly
					? 0.105 * exp(-4.5 * progress)
					: 0.071 * exp(-4.65 * progress);

				if (!costOnly)
					target *= clamp(heat * heat, 0.13, 1.15);

				correction += clamp(
					0.095 * log(target / rate), -0.19, 0.19
				);

				correction = clamp(correction, -1.65, 1.45);

				valid = accepted = 0;
			}

			if (!costOnly) {
				double ratio = double(excess) / observations;

				if (ratio > 0.72)
					penalty = 1.28 * (penalty + 1.0) - 1.0;
				else if (ratio > 0.34)
					penalty = 1.09 * (penalty + 1.0) - 1.0;
				else if (ratio < 0.08)
					penalty *= 0.85;

				if (progress > 0.88 && r.cost > budget)
					penalty = max(2.0, penalty * 1.20);

				penalty = clamp(penalty, 0.025, 1e10);
			}

			observations = excess = 0;
		}
	}
}

/** 枚举每个中间切口附近的合法连续块旋转。 */
bool rotationPass(Route &r, double stop, bool costOnly, int limit) {
	bool changed = false;
	int start = rng(n - 1);

	for (int step = 0; step < n - 1; ++step) {
		if (elapsed() >= stop)
			break;

		int b = 1 + (start + step) % (n - 1);
		int maxEnd = n;

		double best = 1e-11;
		Move bestMove{};
		Change bestChange{};

		for (int a = b - 1; a >= 0; --a) {
			int u = r.task[a];

			maxEnd = min(maxEnd, b + hi[u] - a);

			for (int v : succ[u]) {
				int p = r.pos[v];
				if (p >= b)
					maxEnd = min(maxEnd, p);
			}

			int len = b - a;

			if (maxEnd <= b || b - lo[r.task[b]] < len)
				break;

			int end = len > limit
				? min(maxEnd, b + limit) : maxEnd;

			for (int z = b; z < end; ++z) {
				if (z - lo[r.task[z]] < len)
					break;

				Move m{a, b, b, z + 1};
				Change d = evaluate(r, m);

				double value = hardDelta(r, d, costOnly);

				if (value > best) {
					best = value;
					bestMove = m;
					bestChange = d;
				}
			}
		}

		if (best > 1e-11) {
			apply(r, bestMove, bestChange);
			remember(r);
			changed = true;

			if (costOnly && feasible)
				return true;
		}
	}

	return changed;
}

/** 枚举等长块交换，利用前驱和后继位置提前排除非法交换。 */
bool swapPass(Route &r, double stop, bool costOnly, int len) {
	if (2 * len > n)
		return false;

	bool changed = false;
	int count = n - 2 * len + 1;
	int start = rng(count);

	for (int step = 0; step < count; ++step) {
		if ((step & 7) == 0 && elapsed() >= stop)
			break;

		int a = (start + step) % count;
		int b = a + len, last = n - len;

		for (int p = a; p < b; ++p) {
			int u = r.task[p];
			last = min(last, a + hi[u] - p);

			for (int v : succ[u]) {
				if (r.pos[v] >= b)
					last = min(last, r.pos[v] - len);
			}
		}

		double best = 1e-11;
		Move bestMove{};
		Change bestChange{};

		for (int c = b; c <= last; ++c) {
			bool allowed = true;

			for (int p = c; p < c + len && allowed; ++p) {
				int u = r.task[p];

				if (lo[u] > a + p - c) {
					allowed = false;
					break;
				}

				for (int v : pred[u]) {
					if (r.pos[v] >= a && r.pos[v] < c) {
						allowed = false;
						break;
					}
				}
			}

			if (!allowed)
				continue;

			Move m{a, b, c, c + len};
			Change d = evaluate(r, m);
			double value = hardDelta(r, d, costOnly);

			if (value > best) {
				best = value;
				bestMove = m;
				bestChange = d;
			}
		}

		if (best > 1e-11) {
			apply(r, bestMove, bestChange);
			remember(r);
			changed = true;

			if (costOnly && feasible)
				return true;
		}
	}

	return changed;
}

/** 交替执行交换下降和块旋转下降。 */
void descent(Route &r, double stop, bool costOnly, int limit) {
	for (int pass = 0; pass < 7 && elapsed() < stop; ++pass) {
		bool changed = swapPass(r, stop, costOnly, 1);

		if (costOnly && feasible)
			return;

		if (pass && elapsed() < stop)
			changed |= swapPass(r, stop, costOnly, 2 + rng(4));

		if (costOnly && feasible)
			return;

		if (elapsed() < stop)
			changed |= rotationPass(r, stop, costOnly, limit);

		if (!changed || (costOnly && feasible))
			return;
	}
}

/** 对小规模实例按已完成任务集合精确求最低费用。 */
void exactMinimumCost(double stop) {
	if (n > 22 || elapsed() >= stop)
		return;

	int states = 1 << n, full = states - 1;
	vector<i64> dp(states, LLONG_MAX);
	vector<int> outputs(states);
	vector<unsigned char> parent(states, 255);

	int need[23] = {}, allowed[23] = {};

	for (int u = 0; u < n; ++u) {
		for (int v : pred[u])
			need[u] |= 1 << v;

		for (int t = lo[u]; t <= hi[u]; ++t)
			allowed[t] |= 1 << u;
	}

	dp[0] = fixedCost;

	for (int mask = 0; mask < full; ++mask) {
		if ((mask & 8191) == 0 && elapsed() >= stop)
			return;

		if (mask) {
			int bit = mask & -mask;
			outputs[mask] = outputs[mask ^ bit]
						  + outLen[__builtin_ctz(unsigned(bit))];
		}

		if (dp[mask] == LLONG_MAX)
			continue;

		int t = __builtin_popcount(unsigned(mask));
		int choices = allowed[t] & (full ^ mask);

		while (choices) {
			int bit = choices & -choices;
			choices ^= bit;

			int u = __builtin_ctz(unsigned(bit));

			if ((mask & need[u]) != need[u])
				continue;

			int next = mask | bit;

			i64 cost = dp[mask] + i64(outputs[mask]) * price[u];

			if (cost < dp[next]) {
				dp[next] = cost;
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

	Route r;
	r.load(p);
	remember(r);
}

/* 双向、带状态合并的有限前瞻束搜索。 */

struct Block {
	int l, r, length;
	int first, last;
	int output, weight;
	int earliest, latest;
	u32 need;
};

struct BeamState {
	double value;
	double rank;
	i64 dc;
	int dg, dr;
	u32 mask;
	int base, last, position, parent;
};

static BeamState beam[MAX_WIDTH];
static BeamState nextBeam[MAX_WIDTH * MAX_LOOK];
static int traceParent[N][MAX_WIDTH];
static u32 hashStamp[HASH_SIZE];
static int hashIndex[HASH_SIZE];
static u32 generation = 0;

/** 取得按当前搜索方向解释的有向边。 */
inline const Edge &orientedEdge(int u, int v, bool backward) {
	return backward ? edge[v][u] : edge[u][v];
}

/** 计算边在当前收益处的一阶线性化价值。 */
inline double linearEdge(const Edge &e, double reference) {
	return 0.001 * (e.gain - reference * RISK * e.risk);
}

/** 将连续任务压缩为带统一起点限制的有向块。 */
Block makeBlock(const Route &r, int l, int right, bool backward) {
	Block b{};

	b.l = l;
	b.r = right;
	b.length = right - l;

	b.first = backward ? r.task[right - 1] : r.task[l];
	b.last = backward ? r.task[l] : r.task[right - 1];

	int o = r.os[right] - r.os[l];
	int p = r.ps[right] - r.ps[l];

	b.output = backward ? p : o;
	b.weight = backward ? o : p;

	b.earliest = 0;
	b.latest = n - b.length;

	for (int i = l; i < right; ++i) {
		int u = r.task[i];

		int offset = backward ? right - 1 - i : i - l;
		int low = backward ? n - 1 - hi[u] : lo[u];
		int high = backward ? n - 1 - lo[u] : hi[u];

		b.earliest = max(b.earliest, low - offset);
		b.latest = min(b.latest, high - offset);
	}

	return b;
}

/** 生成多尺度块划分，优先在较弱的相邻边处切开。 */
int makeCuts(const Route &r, int left, int right,
			 int grain, int cuts[]) {
	int count = 0;
	cuts[count++] = left;

	if (grain == 1) {
		for (int i = left + 1; i <= right; ++i)
			cuts[count++] = i;

		return count - 1;
	}

	int p = left;

	while (p < right) {
		int reach = min(right, p + 2 * grain);

		if (right - p <= max(1, grain / 2)) {
			cuts[count++] = right;
			break;
		}

		int chosen = p + 1 + rng(reach - p);
		int trials = 1 + rng(4);

		for (int t = 0; t < trials; ++t) {
			int j = p + 1 + rng(reach - p);

			if (j == right)
				continue;

			if (chosen == right ||
				guide[r.task[j - 1]][r.task[j]] <
				guide[r.task[chosen - 1]][r.task[chosen]])
				chosen = j;
		}

		cuts[count++] = chosen;
		p = chosen;
	}

	return count - 1;
}

/**
 * 用有限前瞻位掩码重排块。
 * 每次越过尚未放置的块时累计精确费用差。
 * 对可直接接回原后缀的前缀，立即使用真实目标评价。
 */
bool beamOptimize(Route &r, int left, int right,
				  int grain, int look, int width, bool backward,
				  bool costOnly, double multiplier, double stop) {
	if (right - left < 2 || elapsed() >= stop)
		return false;

	int cuts[N], owner[N];

	int m = makeCuts(r, left, right, grain, cuts);

	if (m < 2)
		return false;

	width = clamp(width, 1, MAX_WIDTH);
	look = min({look, m, MAX_LOOK});

	Block blocks[N];
	fill(owner, owner + n, -1);

	for (int i = 0; i < m; ++i) {
		int id = backward ? m - 1 - i : i;

		blocks[id] = makeBlock(r, cuts[i], cuts[i + 1], backward);

		for (int p = cuts[i]; p < cuts[i + 1]; ++p)
			owner[r.task[p]] = id;
	}

	for (int j = 0; j < m; ++j) {
		Block &b = blocks[j];

		for (int p = b.l; p < b.r; ++p) {
			int u = r.task[p];

			const auto &requirements = backward ? succ[u] : pred[u];

			for (int v : requirements) {
				int x = owner[v];

				if (x < 0 || x == j)
					continue;

				int distance = j - x;

				if (distance > 0 && distance < look)
					b.need |= 1u << (31 - distance);
			}
		}
	}

	int leftTask = left ? r.task[left - 1] : n;
	int rightTask = r.task[right];

	int startTask = backward ? rightTask : leftTask;
	int endTask = backward ? leftTask : rightTask;

	double reference = max(0.001, double(r.gain));

	double costWeight = costOnly
		? costNorm : 0.001 * reference * invBudget * multiplier;

	Edge oldEdge[N];
	double oldWeight[N];

	for (int j = 0; j <= m; ++j) {
		int u = j ? blocks[j - 1].last : startTask;
		int v = j < m ? blocks[j].first : endTask;

		oldEdge[j] = orientedEdge(u, v, backward);

		oldWeight[j] = costOnly
			? 0.0 : linearEdge(oldEdge[j], reference);
	}

	int startPosition = backward ? n - right : left;

	beam[0] = {0.0, 0.0, 0, 0, 0, 0, 0, m, startPosition, -1};

	int beamCount = 1;
	double bestImprovement = 1e-11;

	int bestDepth = -1, bestLast = -1, bestParent = -1;

	double gapPenalty = costOnly
		? 0.003 * rng.real()
		: edgeSigma * (0.008 + 0.035 * rng.real());

	for (int depth = 0; depth < m; ++depth) {
		if (elapsed() >= stop)
			break;

		if (++generation == 0) {
			memset(hashStamp, 0, sizeof(hashStamp));
			generation = 1;
		}

		int produced = 0;
		bool interrupted = false;

		for (int index = 0; index < beamCount; ++index) {
			if ((index & 511) == 511 && elapsed() >= stop) {
				interrupted = true;
				break;
			}

			const BeamState &s = beam[index];

			int base = s.base;
			int reach = min(look, m - base);

			if (reach <= 0)
				continue;

			int previous = s.last == m
				? startTask : blocks[s.last].last;

			double lostOutgoing = oldWeight[
				s.last == m ? 0 : s.last + 1
			];

			int earlierOutput = 0, earlierPrice = 0;

			for (int offset = 0; offset < reach; ++offset) {
				u32 bit = 1u << offset;

				if (s.mask & bit)
					continue;

				int j = base + offset;
				const Block &b = blocks[j];

				int oldEarlierOutput = earlierOutput;
				int oldEarlierPrice = earlierPrice;

				earlierOutput += b.output;
				earlierPrice += b.weight;

				if (s.position < b.earliest || s.position > b.latest)
					continue;

				int newPosition = s.position + b.length;

				if (offset && newPosition > blocks[base].latest)
					continue;

				u32 required = b.need >> (31 - offset);

				if (required & ~s.mask)
					continue;

				i64 addedCost =
					i64(b.output) * oldEarlierPrice
					- i64(b.weight) * oldEarlierOutput;

				const Edge &e = orientedEdge(previous, b.first, backward);

				i64 dc = s.dc + addedCost;
				int dg = s.dg + e.gain - oldEdge[j].gain;
				int dr = s.dr + e.risk - oldEdge[j].risk;

				double value = s.value - addedCost * costWeight;

				if (!costOnly) {
					value += linearEdge(e, reference)
						   - 0.5 * (lostOutgoing + oldWeight[j]);
				}

				u32 mask = s.mask | bit;

				int skip = __builtin_ctz(~mask);
				mask >>= skip;

				int newBase = base + skip;

				if (!mask) {
					int following = depth + 1 < m
						? blocks[depth + 1].first : endTask;

					const Edge &closing =
						orientedEdge(b.last, following, backward);

					Change change{
						dc,
						dg + closing.gain - oldEdge[depth + 1].gain,
						dr + closing.risk - oldEdge[depth + 1].risk
					};

					double improvement = hardDelta(r, change, costOnly);

					if (improvement > bestImprovement) {
						bestImprovement = improvement;
						bestDepth = depth + 1;
						bestLast = j;
						bestParent = index;
					}
				}

				u32 hash = (mask * 0x9e3779b1u)
						 ^ (u32(j) * 0x85ebca6bu)
						 ^ (u32(newBase) * 0xc2b2ae35u);

				hash ^= hash >> 16;
				hash &= HASH_SIZE - 1;

				int slot = -1;

				while (hashStamp[hash] == generation) {
					int existing = hashIndex[hash];

					const BeamState &other = nextBeam[existing];

					if (other.last == j && other.mask == mask &&
						other.base == newBase) {
						slot = existing;
						break;
					}

					hash = (hash + 1) & (HASH_SIZE - 1);
				}

				if (slot >= 0) {
					if (nextBeam[slot].value >= value)
						continue;
				} else {
					slot = produced++;
					hashStamp[hash] = generation;
					hashIndex[hash] = slot;
				}

				double rank = value
					- gapPenalty * (depth + 1 - newBase);

				// 始终保留能沿原排列继续扩展的状态。
				if (!mask && j == depth)
					rank += 1e60;

				nextBeam[slot] = {
					value, rank, dc, dg, dr, mask,
					newBase, j, newPosition, index
				};
			}
		}

		if (interrupted || !produced)
			break;

		if (produced > width) {
			nth_element(
				nextBeam, nextBeam + width, nextBeam + produced,
				[](const BeamState &a, const BeamState &b) {
					return a.rank > b.rank;
				}
			);

			produced = width;
		}

		for (int i = 0; i < produced; ++i) {
			beam[i] = nextBeam[i];
			traceParent[depth + 1][i] =
				(beam[i].parent << 10) | beam[i].last;
		}

		beamCount = produced;
	}

	if (bestDepth < 1)
		return false;

	int order[N];

	order[bestDepth - 1] = bestLast;

	int parent = bestParent;

	for (int depth = bestDepth - 1; depth >= 1; --depth) {
		int code = traceParent[depth][parent];
		order[depth - 1] = code & 1023;
		parent = code >> 10;
	}

	Perm candidate = r.task;
	int p = backward ? right : left;

	for (int i = 0; i < bestDepth; ++i) {
		const Block &b = blocks[order[i]];

		if (backward)
			p -= b.length;

		memcpy(
			candidate.data() + p,
			r.task.data() + b.l,
			b.length * sizeof(int)
		);

		if (!backward)
			p += b.length;
	}

	Route result;
	result.load(candidate);

	bool improvement = costOnly
		? result.cost < r.cost
		: result.cost <= budget && result.score() > r.score() + 1e-13;

	if (!improvement)
		return false;

	r = result;
	remember(r);
	return true;
}

/** 使用不同范围、块大小、方向及束宽反复优化。 */
void beamPolish(Route &r, double stop, bool costOnly, double penalty) {
	int iteration = 0, failures = 0;

	while (elapsed() < stop) {
		int type = rng(100);

		int span = type < 24 ? 15 + rng(25)
				 : type < 52 ? 35 + rng(65)
				 : type < 76 ? 80 + rng(150) : n;

		span = min(n, span);

		int center = rng(100) < 63
			? weakCut(r) : flexibleTasks[rng(int(flexibleTasks.size()))];

		int left = clamp(center - rng(span), 0, n - span);
		int right = left + span;

		int grainType = rng(100);
		int grain = grainType < 49 ? 1 :
					grainType < 72 ? 2 :
					grainType < 89 ? 3 + rng(3) : 6 + rng(7);

		int look = 8 + rng(12);

		int width = span < 45 ? 110 + rng(190)
				  : span < 120 ? 65 + rng(110)
				  : 42 + rng(80);

		if (iteration % 9 == 0) {
			look = 18 + rng(11);
			width = min(1024, width * 2);
		}

		if (n <= 26 && iteration % 4 == 0) {
			left = 0;
			right = n;
			grain = 1;
			look = n;
			width = n <= 17 ? MAX_WIDTH : 1500;
		}

		double multiplier = 1.0;

		if (!costOnly) {
			double slack = double(budget - r.cost) * invBudget;

			if (slack < 0.006 && rng(100) < 52)
				multiplier += min(1e7, penalty) * rng.real();
			else if (rng(100) < 18)
				multiplier = exp(0.75 * (rng.real() - 0.5));
		}

		bool improved = beamOptimize(
			r, left, right, grain, look, width,
			rng.next() & 1, costOnly, multiplier, stop
		);

		if (costOnly && feasible)
			return;

		if (improved) {
			failures = 0;
		} else if (++failures >= 18) {
			r.load(costOnly ? cheapestPerm : bestPerm);
			failures = 0;
		}

		++iteration;
	}
}

/* 多切口连接图及区间快速合法性检查。 */

constexpr int CANDIDATES = 12;

struct CandidateList {
	int size = 0;
	int id[CANDIDATES];
	double value[CANDIDATES];

	/** 保留价值最高的固定数量候选。 */
	inline void insert(int x, double score) {
		if (size == CANDIDATES && score <= value[size - 1])
			return;

		int i;

		if (size < CANDIDATES)
			i = size++;
		else
			i = size - 1;

		while (i && score > value[i - 1]) {
			value[i] = value[i - 1];
			id[i] = id[i - 1];
			--i;
		}

		value[i] = score;
		id[i] = x;
	}
};

struct CutSearch {
	short slackLeft[N][N], slackRight[N][N];
	int arcCount[N][N];
	double link[N][N];

	CandidateList outgoing[N], incoming[N], bridges[N];

	const Route *route = nullptr;
	Perm bestPermutation{};

	double best = 0.0, stop = 0.0;
	double threshold = 0.0;

	int path[8];
	bool used[N] = {};
	bool reverseDirection = false, expired = false;
	int maxDepth = 5, branch = 5;
	int visits = 0;

	/** 查询两个互不相交区间之间是否存在直接先后边。 */
	inline bool crosses(int a, int b, int c, int d) const {
		if (!originalEdgeCount)
			return false;

		return arcCount[b][d] - arcCount[a][d]
			 - arcCount[b][c] + arcCount[a][c] != 0;
	}

	/** 常数时间检查整段移动的时间窗余量。 */
	inline bool shiftAllowed(int a, int b, int shift) const {
		return shift >= 0
			? shift <= slackRight[a][b]
			: -shift <= slackLeft[a][b];
	}

	/** 对当前排列预计算区间平移余量和先后边二维前缀和。 */
	void buildRanges() {
		const Route &r = *route;

		for (int a = 0; a < n; ++a) {
			int l = n, h = n;

			for (int b = a + 1; b <= n; ++b) {
				int p = b - 1, u = r.task[p];

				l = min(l, p - lo[u]);
				h = min(h, hi[u] - p);

				slackLeft[a][b] = short(l);
				slackRight[a][b] = short(h);
			}
		}

		if (!originalEdgeCount)
			return;

		for (int i = 0; i <= n; ++i)
			fill(arcCount[i], arcCount[i] + n + 1, 0);

		for (int u = 0; u < n; ++u)
			for (int v : succ[u])
				++arcCount[r.pos[u] + 1][r.pos[v] + 1];

		for (int i = 1; i <= n; ++i) {
			int prefix = 0;

			for (int j = 1; j <= n; ++j) {
				prefix += arcCount[i][j];
				arcCount[i][j] = prefix + arcCount[i - 1][j];
			}
		}
	}

	/** 构建考虑机会成本和位置距离的有向切口候选图。 */
	void buildLinks() {
		const Route &r = *route;
		double reference = max(0.001, double(r.gain));

		int source[N], target[N];
		double old[N], distancePenalty[N];

		double locality = edgeSigma * (
			rng(100) < 30 ? 0.035 : 0.09 + 0.23 * rng.real()
		);

		for (int i = 0; i <= n; ++i) {
			outgoing[i].size = incoming[i].size = bridges[i].size = 0;

			source[i] = i ? r.task[i - 1] : n;
			target[i] = r.task[i];

			old[i] = source[i] == n || target[i] == n
				? meanEdge : linearEdge(edge[source[i]][target[i]], reference);

			distancePenalty[i] = locality * log1p(i * 0.18);
		}

		for (int i = 0; i <= n; ++i) {
			for (int j = 0; j <= n; ++j) {
				int u = source[i], v = target[j];

				if (i == j || !adjacent[u][v]) {
					link[i][j] = NEG;
					continue;
				}

				double w = u == n || v == n
					? meanEdge : linearEdge(edge[u][v], reference);

				double value = w - 0.5 * (old[i] + old[j]);

				link[i][j] = value;

				double rank = value - distancePenalty[abs(i - j)];

				outgoing[i].insert(j, rank);
				incoming[j].insert(i, rank);
			}
		}

		for (int i = 0; i <= n; ++i) {
			for (int j = i + 2; j <= n; ++j) {
				if (link[i][j] < NEG / 2 || link[j][i] < NEG / 2)
					continue;

				double value = link[i][j] + link[j][i]
							 - distancePenalty[j - i];

				bridges[i].insert(j, value);
			}
		}
	}

	/** 检查切口循环是否形成单条路径并计算精确重排增量。 */
	inline void testCycle(int k, double edgeImprovement) {
		const Route &r = *route;

		int minimumIndex = 0;

		for (int i = 1; i < k; ++i)
			if (path[i] < path[minimumIndex])
				minimumIndex = i;

		int segmentL[7], segmentR[7];

		int index = minimumIndex;
		int left = path[index];
		int position = left;
		int accumulatedOutput = r.os[left];
		i64 dc = 0;

		for (int t = 0; t < k - 1; ++t) {
			int targetIndex = reverseDirection
				? (index + k - 1) % k : (index + 1) % k;

			int a = path[targetIndex];
			int b = n + 1, nextIndex = -1;

			for (int j = 0; j < k; ++j) {
				if (path[j] > a && path[j] < b) {
					b = path[j];
					nextIndex = j;
				}
			}

			// 过早到达最右切口，说明剩余部分形成独立环。
			if (nextIndex < 0)
				return;

			if (!shiftAllowed(a, b, position - a))
				return;

			if (originalEdgeCount) {
				for (int j = 0; j < t; ++j) {
					if (b <= segmentL[j] &&
						crosses(a, b, segmentL[j], segmentR[j]))
						return;
				}
			}

			segmentL[t] = a;
			segmentR[t] = b;

			dc += i64(accumulatedOutput - r.os[a])
				* (r.ps[b] - r.ps[a]);

			accumulatedOutput += r.os[b] - r.os[a];
			position += b - a;
			index = nextIndex;
		}

		int finalTarget = reverseDirection
			? (index + k - 1) % k : (index + 1) % k;

		if (path[finalTarget] != position || r.cost + dc > budget)
			return;

		// 对数的切线给出乐观收益界。
		double optimistic = edgeImprovement
			- 0.001 * max(0.001, double(r.gain)) * dc * invBudget;

		if (r.gain > 0 && optimistic <= best * 0.98)
			return;

		Change change{dc, 0, 0};

		for (int i = 0; i < k; ++i) {
			int j = reverseDirection
				? (i + k - 1) % k : (i + 1) % k;

			reconnect(r, path[i], path[j], change);
		}

		double value = hardDelta(r, change, false);

		if (value <= best)
			return;

		best = value;
		bestPermutation = r.task;

		int p = left;

		for (int i = 0; i < k - 1; ++i) {
			int length = segmentR[i] - segmentL[i];

			memcpy(
				bestPermutation.data() + p,
				r.task.data() + segmentL[i],
				length * sizeof(int)
			);

			p += length;
		}
	}

	/** 深度受限搜索高价值的奇数切口循环。 */
	void searchCycle(int depth, double value) {
		if ((++visits & 2047) == 0 && elapsed() >= stop) {
			expired = true;
			return;
		}

		int x = path[depth - 1];

		if (depth >= 3 && (depth & 1)) {
			double closing = reverseDirection
				? link[path[0]][x] : link[x][path[0]];

			if (closing > NEG / 2 && value + closing > -threshold * 1.5)
				testCycle(depth, value + closing);
		}

		if (depth == maxDepth || expired)
			return;

		const CandidateList &list =
			reverseDirection ? incoming[x] : outgoing[x];

		int cap = min(list.size, branch + (depth == 1 ? 2 : 0));

		if (depth >= 5)
			cap = min(cap, 4);

		for (int t = 0; t < cap; ++t) {
			int y = list.id[t];

			if (used[y])
				continue;

			double add = reverseDirection ? link[y][x] : link[x][y];
			double nextValue = value + add;

			if (nextValue < -threshold)
				continue;

			path[depth] = y;
			used[y] = true;

			searchCycle(depth + 1, nextValue);

			used[y] = false;

			if (expired)
				return;
		}
	}

	/** 通过两组交叉切口枚举四切口双桥移动。 */
	void searchBridges(int a) {
		const Route &r = *route;

		const CandidateList &first = bridges[a];

		int cap = min(first.size, 9);

		for (int i = 0; i < cap; ++i) {
			int c = first.id[i];

			if (c >= n)
				continue;

			double firstGain = link[a][c] + link[c][a];

			int span = c - a - 1;
			int samples = min(span, 24);

			for (int t = 0; t < samples; ++t) {
				int b;

				if (span <= samples || t < 10)
					b = a + 1 + t;
				else if (t < 16)
					b = c - 1 - (t - 10);
				else
					b = a + 1 + rng(span);

				if (b <= a || b >= c)
					continue;

				int lenA = b - a;

				if (slackLeft[c][c + 1] < c - a)
					continue;

				const CandidateList &second = bridges[b];

				for (int j = 0; j < second.size; ++j) {
					int d = second.id[j];

					if (d <= c)
						continue;

					double edgeGain =
						firstGain + link[b][d] + link[d][b];

					if (edgeGain < -2.0 * threshold)
						continue;

					int lenC = d - c;

					if (!shiftAllowed(a, b, d - b) ||
						!shiftAllowed(c, d, a - c) ||
						!shiftAllowed(b, c, lenC - lenA))
						continue;

					if (crosses(a, b, b, d) || crosses(b, c, c, d))
						continue;

					Move move{a, b, c, d};

					Change change = evaluate(r, move);
					double value = hardDelta(r, change, false);

					if (value <= best)
						continue;

					best = value;

					Route candidate = r;
					apply(candidate, move, change);
					bestPermutation = candidate.task;
				}
			}
		}
	}

	/** 在同一排列快照上搜索多种重连并执行最佳改善。 */
	bool run(Route &r, double end) {
		if (elapsed() >= end || n < 4)
			return false;

		route = &r;
		stop = end;
		best = 1e-11;
		expired = false;
		visits = 0;

		buildRanges();

		if (elapsed() >= stop)
			return false;

		buildLinks();

		if (elapsed() >= stop)
			return false;

		maxDepth = rng(100) < 38 ? 7 : 5;
		branch = maxDepth == 7 ? 3 + rng(2) : 5 + rng(3);

		reverseDirection = rng.next() & 1;

		threshold = max(
			0.001, edgeSigma * (0.075 + 0.35 * rng.real())
		);

		int start = rng(n + 1);

		for (int t = 0; t <= n && !expired; ++t) {
			if ((t & 3) == 0 && elapsed() >= stop)
				break;

			int x = (start + t) % (n + 1);

			if (x + 3 <= n)
				searchBridges(x);

			path[0] = x;
			used[x] = true;

			searchCycle(1, 0.0);

			used[x] = false;
		}

		if (best <= 1e-11)
			return false;

		Route candidate;
		candidate.load(bestPermutation);

		if (candidate.cost > budget ||
			candidate.score() <= r.score() + 1e-13)
			return false;

		r = candidate;
		remember(r);
		return true;
	}
};

static CutSearch cutSearch;

/** 在多切口局部最优附近更换候选距离偏好和搜索方向。 */
void reconnectPolish(Route &r, double stop) {
	int failures = 0;

	while (elapsed() < stop && failures < 5) {
		if (cutSearch.run(r, stop))
			failures = 0;
		else
			++failures;
	}
}

/** 组合费用优先、时间窗优先及相邻收益优先的初始构造。 */
void initialize(double stop) {
	Route r;

	construct(r, false, 0, 0.0, 0.0);

	static constexpr double weights[] = {
		0.0, 0.0, 0.018, 0.042, 0.085,
		0.16, 0.30, 0.55, 1.1, 2.5, 5.0
	};

	for (int pass = 0; pass < 26 && elapsed() < stop; ++pass) {
		bool backward = pass & 1;

		int mode = pass < 2 ? 1 :
				   pass < 4 ? 2 :
				   pass < 6 ? 4 : 2 + rng(3);

		double weight = pass < 6
			? 0.0 : weights[min(10, 1 + (pass - 6) / 2)];

		double noise = pass < 6 ? 0.0 : 0.015 + 0.075 * rng.real();

		construct(r, backward, mode, weight, noise);
	}
}

/** 从最优解、最低费用解或独立随机构造中选择退火起点。 */
void startEpoch(Route &r, int epoch, bool costOnly) {
	if (costOnly) {
		if (epoch % 4 == 3 &&
			construct(r, rng.next() & 1, 1 + rng(3), 0.0,
					  0.03 + 0.12 * rng.real()))
			return;

		r.load(cheapestPerm);
	} else if (epoch > 0 && epoch % 8 == 4) {
		double weight = exp(-3.6 + 4.3 * rng.real());

		if (construct(r, rng.next() & 1, 2 + rng(3),
					  weight, 0.04 + 0.12 * rng.real()))
			return;

		r.load(bestPerm);
	} else if (epoch > 0 && epoch % 8 == 6 &&
			   minimumCost <= budget) {
		r.load(cheapestPerm);
	} else {
		r.load(bestPerm);
	}

	remember(r);
}

/** 在共享截止时间内调度构造、退火、下降、束搜索及多切口搜索。 */
void solve() {
	prepareConstraints();
	prepareWeights();

	double start = elapsed();
	double remaining = max(0.0, deadline - start);

	initialize(min(deadline, start + min(105.0, remaining * 0.045)));

	if (flexibleTasks.size() < 2 || elapsed() >= deadline)
		return;

	if (!feasible && n <= 22) {
		double now = elapsed();

		exactMinimumCost(
			min(deadline, now + 0.34 * max(0.0, deadline - now))
		);
	}

	if (elapsed() >= deadline)
		return;

	Route r;

	r.load(feasible ? bestPerm : cheapestPerm);

	{
		bool costOnly = !feasible;
		double now = elapsed();

		double duration = min(
			costOnly ? 210.0 : 90.0,
			(deadline - now) * (costOnly ? 0.13 : 0.045)
		);

		descent(
			r, min(deadline, now + duration), costOnly,
			n <= 120 ? n : 7
		);
	}

	double penalty = 2.0;

	if (n <= 27 && elapsed() < deadline) {
		double now = elapsed();
		double duration = min(270.0, 0.10 * (deadline - now));

		r.load(feasible ? bestPerm : cheapestPerm);

		beamPolish(
			r, min(deadline, now + duration), !feasible, penalty
		);
	}

	double searchStart = elapsed();
	double available = max(1.0, deadline - searchStart);

	int epoch = 0;

	while (elapsed() + 0.15 < deadline) {
		double now = elapsed();
		double left = deadline - now;

		bool costOnly = !feasible;

		double nominal = 53.0 + 0.91 * n;

		if (epoch == 0)
			nominal *= 1.72;
		else if (epoch % 5 == 2)
			nominal *= 1.13;
		else if (epoch % 5 == 4)
			nominal *= 0.78;

		if (costOnly)
			nominal *= 0.82;

		double duration = min(left, nominal);

		if (left < nominal * 1.32)
			duration = left;

		double end = min(deadline, now + duration);

		double progress = (now - searchStart) / available;

		double annealFraction = costOnly ? 0.63 :
			epoch == 0 ? 0.70 : progress > 0.80 ? 0.48 : 0.59;

		double descentFraction = costOnly ? 0.82 :
			min(0.82, annealFraction + 0.105);

		double beamFraction = costOnly ? 1.0 :
			min(0.94, descentFraction + 0.185);

		double annealEnd = now + duration * annealFraction;
		double descentEnd = now + duration * descentFraction;
		double beamEnd = now + duration * beamFraction;

		epochScore = NEG;

		startEpoch(r, epoch, costOnly);

		if (costOnly && feasible) {
			++epoch;
			continue;
		}

		static constexpr double heats[] = {
			1.08, 0.46, 0.72, 0.32,
			1.02, 0.54, 0.85, 0.29
		};

		double heat = heats[epoch % 8];

		if (epoch > 0 && epoch % 8 == 0)
			heat = 0.63;

		if (progress > 0.84)
			heat *= 0.65;

		if (costOnly)
			heat = 0.75 + 0.55 * rng.real();

		anneal(
			r, min(end, annealEnd), costOnly, heat, penalty
		);

		if (costOnly && feasible) {
			++epoch;
			continue;
		}

		if (costOnly) {
			r.load(cheapestPerm);
		} else if (epochScore > NEG / 2 &&
				   (epochScore + 0.0006 >= bestScore ||
					epoch % 4 == 2)) {
			r.load(epochPerm);
		} else {
			r.load(bestPerm);
		}

		int limit = n <= 120 ? n :
					epoch % 4 == 2 ? 22 : 6 + rng(7);

		descent(r, min(end, descentEnd), costOnly, limit);

		if (costOnly && feasible) {
			++epoch;
			continue;
		}

		if (!costOnly && r.score() + 0.0003 < bestScore)
			r.load(bestPerm);

		beamPolish(
			r, min(end, beamEnd), costOnly, penalty
		);

		if (costOnly && feasible) {
			++epoch;
			continue;
		}

		if (!costOnly && elapsed() < end) {
			r.load(bestPerm);

			reconnectPolish(r, end);

			// 多切口搜索较早稳定时，将剩余时间交给束搜索。
			if (elapsed() + 0.15 < end)
				beamPolish(r, end, false, penalty);
		}

		++epoch;
	}
}

/** 从启动时刻统一计时，最终独立验证并输出一条任务排列。 */
int main() {
	double reserve = clamp(double(SEARCH_MS) * 0.0035, 1.0, 18.0);
	deadline = max(0.0, double(SEARCH_MS) - reserve);

	readInput();

	if (n == 1) {
		printf("1\n");
		return 0;
	}

	solve();

	Perm answer = cheapestPerm;

	if (feasible && validate(bestPerm, true)) {
		answer = bestPerm;
	} else if (validate(cheapestPerm, true)) {
		answer = cheapestPerm;
	} else if (!validate(answer, false)) {
		Route fallback;

		if (construct(fallback, false, 0, 0.0, 0.0))
			answer = fallback.task;
	}

	for (int i = 0; i < n; ++i)
		printf("%d%c", answer[i] + 1, i + 1 == n ? '\n' : ' ');

	return 0;
}
