/*
CF2291A · Multi-Agent Collaboration Routing
GNU C++23

主要改进

1. 约束传播
   除了 DAG 的祖先、后继容量界，还反复寻找已经饱和的时间区间。
   如果某个区间内必须执行的任务数恰好等于区间长度，其他任务
   就不能占用这些位置。利用这一性质收紧时间窗，减少无效搜索。

2. 快速块邻域
   将连续的 A B C 改排为 C B A，各块内部顺序不变。
   设两个前缀差形成的向量分别为 X=A+B、Y=B+C，每个向量由
   输出长度和输入单价组成，则费用增量恰为
	   O(Y)P(X)-P(Y)O(X)。
   使用这一公式和打包的相邻收益、风险，可以常数时间评价移动。
   局部下降同时枚举三切口旋转和受限四切口交换。

3. 有向多切口搜索
   从当前路径中挑选若干切口，沿高价值连接构造替换环。
   检查重连后是否仍为单条路径，再检查每段的时间窗和段间依赖。
   该邻域可以发现普通插入、交换无法直接完成的组合改善。

4. 动态规划大邻域
   第一种动态规划沿当前块序列扫描，允许提前选取后续若干块。
   状态记录最早未选块、前方已经选取的块集合及末尾块。
   一次求解可以同时重新安排许多相互重叠的局部区间。
   第二种动态规划抽取若干分散的自由块，与剩余固定链联合排序。
   对数收益在当前排列处线性化，候选仍用完整目标重新评价。

5. 预算及多样性
   同时保留最低费用排列和最高分合法排列。
   退火允许短暂超预算，惩罚根据超预算频率自适应调节。
   对两个排列中相互独立的变化区间，还可以按费用收益比重新组合。
   精英排列为后续定向移动和块划分提供不同的搜索起点。

6. 资源控制
   全部搜索共享从程序启动开始计算的时间预算。
   动态规划使用固定容量的状态池，超过容量时放弃该次邻域。
   所有费用使用 64 位整数，实数输入按千分位精确存储。

这是限时启发式算法，无法对任意极端紧预算实例保证找到可行解，
也不保证全局最优。按要求未使用外部工具，尚未实际编译或测分。
*/

#ifndef SEARCH_MS
#define SEARCH_MS 4500
#endif

#include <bits/stdc++.h>
using namespace std;

using i64 = long long;
using u64 = unsigned long long;
using Clock = chrono::steady_clock;

static const auto startTime = Clock::now();

constexpr int N = 504;
constexpr int MAX_WIDTH = 18;
constexpr int MAX_HEADS = 19 * (1 << 17);
constexpr int MAX_PATHS = 3500000;
constexpr i64 PACK = 1LL << 20;
constexpr i64 LOW_MASK = PACK - 1;
constexpr double RF = 0.000002;
constexpr double NEG = -1e100;

using Order = array<int, N>;

int n, initialLength, edgeCount;
i64 budget, fixedCost;
int quality;
double invBudget, deadline;

int outLen[N], price[N], outPrice[N];
int lo[N], hi[N], originalLo[N], originalHi[N];

vector<int> succ[N], pred[N], topo, flexibleTasks;
bitset<N> ancestors[N], descendants[N];

i64 arc[N][N];
double merit[N][N];
bool possible[N][N];

int goodNext[N][N], goodPrev[N][N];
int nextCount[N], prevCount[N];

double rankCost[N], rankForward[N], rankBackward[N];
double edgeScale = 1, pairScale = 1;
double exponentialSample[8192];

int donorNext[N], donorPrev[N];

/** 返回程序启动后经过的毫秒数。 */
inline double nowMS() {
	return chrono::duration<double, milli>(
		Clock::now() - startTime
	).count();
}

/** 使用 xorshift64* 生成低开销伪随机数。 */
struct Random {
	u64 state = 0x243f6a8885a308d3ULL;

	/** 生成一个 32 位随机整数。 */
	inline unsigned next() {
		u64 x = state;
		x ^= x >> 12;
		x ^= x << 25;
		x ^= x >> 27;
		state = x;
		return unsigned((x * 2685821657736338717ULL) >> 32);
	}

	/** 利用乘法高位映射到半开整数区间。 */
	inline int pick(int count) {
		return int((u64(next()) * unsigned(count)) >> 32);
	}

	/** 生成严格位于零与一之间的随机实数。 */
	inline double real() {
		return (next() + 0.5) * (1.0 / 4294967296.0);
	}
};

Random rng;

/** 读取非负小数并转换成千分位整数。 */
inline int readMilli() {
	double x;
	cin >> x;
	return int(x * 1000.0 + 0.5);
}

/** 读取输入，将与顺序无关的费用提前合并。 */
void readInput() {
	cin >> n >> initialLength >> budget;
	invBudget = 1.0 / double(budget);

	for (int i = 0; i < n; ++i) {
		quality += readMilli();
		cin >> outLen[i] >> price[i] >> outPrice[i];

		fixedCost += i64(initialLength) * price[i]
				   + i64(outLen[i]) * outPrice[i];

		rng.state ^= u64(outLen[i] + 1)
				   * (0x9e3779b97f4a7c15ULL + 2ULL * i);
		rng.next();
	}

	if (!rng.state)
		rng.state = 0x2545f4914f6cdd1dULL;

	for (int i = 0; i < n; ++i)
		for (int j = 0; j < n; ++j)
			arc[i][j] = i64(readMilli()) * PACK;

	for (int i = 0; i < n; ++i)
		for (int j = 0; j < n; ++j)
			arc[i][j] += readMilli();

	cin >> edgeCount;

	for (int i = 0; i < edgeCount; ++i) {
		int u, v;
		cin >> u >> v;
		--u;
		--v;
		succ[u].push_back(v);
		pred[v].push_back(u);
	}

	for (int i = 0; i < n; ++i) {
		int l, r;
		cin >> l >> r;
		originalLo[i] = lo[i] = l - 1;
		originalHi[i] = hi[i] = r - 1;
	}
}

/** 计算 DAG 闭包、祖先容量界及饱和时间区间。 */
void tightenWindows() {
	int degree[N] = {};
	queue<int> q;

	for (int u = 0; u < n; ++u) {
		degree[u] = int(pred[u].size());
		if (!degree[u])
			q.push(u);
	}

	while (!q.empty()) {
		int u = q.front();
		q.pop();
		topo.push_back(u);

		for (int v : succ[u]) {
			ancestors[v] |= ancestors[u];
			ancestors[v].set(u);
			if (!--degree[v])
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

	for (int pass = 0; pass < 10; ++pass) {
		bool changed = false;

		for (int u : topo) {
			int freq[N] = {};
			for (int v = 0; v < n; ++v)
				if (ancestors[u][v])
					++freq[lo[v]];

			int count = 0, bound = lo[u];
			for (int t = n - 1; t >= 0; --t) {
				count += freq[t];
				if (count)
					bound = max(bound, t + count);
			}

			changed |= bound != lo[u];
			lo[u] = bound;
		}

		for (int i = n - 1; i >= 0; --i) {
			int u = topo[i];
			int freq[N] = {};

			for (int v = 0; v < n; ++v)
				if (descendants[u][v])
					++freq[hi[v]];

			int count = 0, bound = hi[u];
			for (int t = 0; t < n; ++t) {
				count += freq[t];
				if (count)
					bound = min(bound, t - count);
			}

			changed |= bound != hi[u];
			hi[u] = bound;
		}

		int first[N], last[N], freq[N] = {};
		fill(first, first + n, n);
		fill(last, last + n, -1);

		// 统计完全包含于 [a,b] 的任务数量。
		for (int a = n - 1; a >= 0; --a) {
			for (int u = 0; u < n; ++u)
				if (lo[u] == a)
					++freq[hi[u]];

			int count = 0;
			for (int b = a; b < n; ++b) {
				count += freq[b];
				if (count == b - a + 1) {
					first[b] = min(first[b], a);
					last[a] = max(last[a], b);
				}
			}
		}

		for (int u = 0; u < n; ++u) {
			int l = lo[u], r = hi[u];

			for (int b = l; b < r; ++b)
				if (first[b] <= l)
					l = b + 1;

			for (int a = r; a > l; --a)
				if (last[a] >= r)
					r = a - 1;

			changed |= l != lo[u] || r != hi[u];
			lo[u] = l;
			hi[u] = r;
		}

		if (!changed || nowMS() >= deadline)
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

/** 判断一条有向相邻边是否满足必要的可行条件。 */
inline bool canFollow(int u, int v) {
	if (u == v || descendants[v][u])
		return false;

	if (lo[u] + 1 > hi[v] || hi[u] + 1 < lo[v])
		return false;

	return !(descendants[u] & ancestors[v]).any();
}

/** 计算当前收益参考值下的单边线性价值。 */
inline double linearArc(int u, int v, double reference) {
	i64 z = arc[u][v];
	return double(z >> 20) - reference * RF * double(z & LOW_MASK);
}

/** 建立费用排序、可行候选边表及退火尺度。 */
void prepare() {
	vector<int> ids(n);
	iota(ids.begin(), ids.end(), 0);

	sort(ids.begin(), ids.end(), [](int a, int b) {
		i64 x = i64(outLen[a]) * price[b];
		i64 y = i64(outLen[b]) * price[a];
		return x != y ? x < y : a < b;
	});

	for (int i = 0; i < n; ++i)
		rankCost[ids[i]] = double(i) / max(1, n - 1);

	double estimate = quality;

	for (int u = 0; u < n; ++u) {
		double a = 0, b = 0;
		for (int v : succ[u])
			a += rankCost[v];
		for (int v : pred[u])
			b += rankCost[v];

		rankForward[u] = succ[u].empty()
			? rankCost[u]
			: 0.76 * rankCost[u] + 0.24 * a / succ[u].size();

		rankBackward[u] = pred[u].empty()
			? rankCost[u]
			: 0.76 * rankCost[u] + 0.24 * b / pred[u].size();

		int maximum = 0;
		for (int v = 0; v < n; ++v)
			if (u != v)
				maximum = max(maximum, int(arc[u][v] >> 20));

		estimate += 0.90 * maximum * (n - 1.0) / n;
	}

	double sum = 0, squares = 0, costSquares = 0;
	int count = 0;

	for (int u = 0; u < n; ++u) {
		possible[n][u] = possible[u][n] = true;

		for (int v = 0; v < n; ++v) {
			merit[u][v] = linearArc(u, v, estimate);

			if (u == v)
				continue;

			double d = double(outLen[u]) * price[v]
					 - double(outLen[v]) * price[u];
			costSquares += d * d;

			if (!canFollow(u, v))
				continue;

			possible[u][v] = true;

			goodNext[u][nextCount[u]++] = v;
			goodPrev[v][prevCount[v]++] = u;

			sum += merit[u][v];
			squares += merit[u][v] * merit[u][v];
			++count;
		}
	}

	if (count) {
		double mean = sum / count;
		edgeScale = sqrt(max(1.0, squares / count - mean * mean));
	}

	pairScale = sqrt(max(
		1.0, costSquares / max(1, n * (n - 1))
	));

	for (int u = 0; u < n; ++u) {
		sort(goodNext[u], goodNext[u] + nextCount[u],
			 [u](int a, int b) {
				 return merit[u][a] > merit[u][b];
			 });

		sort(goodPrev[u], goodPrev[u] + prevCount[u],
			 [u](int a, int b) {
				 return merit[a][u] > merit[b][u];
			 });
	}

	for (int i = 0; i < 8192; ++i)
		exponentialSample[i] = -log((i + 0.5) / 8192.0);

	fill(donorNext, donorNext + N, n);
	fill(donorPrev, donorPrev + N, n);
}

struct Route {
	Order task{};
	int pos[N] = {};
	int output[N] = {};
	int prices[N] = {};
	i64 cost = 0;
	i64 weight = 0;

	/** 解包当前总收益，包括所有任务的基础质量。 */
	inline int gain() const {
		return int(weight >> 20);
	}

	/** 解包当前风险总和。 */
	inline int risk() const {
		return int(weight & LOW_MASK);
	}

	/** 更新变化区间的逆排列及两个整数前缀和。 */
	inline void refresh(int l, int r) {
		int so = output[l], sp = prices[l];

		for (int i = l; i < r; ++i) {
			int u = task[i];
			pos[u] = i;
			so += outLen[u];
			sp += price[u];
			output[i + 1] = so;
			prices[i + 1] = sp;
		}
	}

	/** 从排列完整重建费用、收益、风险及位置索引。 */
	void load(const Order &p) {
		task = p;
		task[n] = n;
		pos[n] = n;
		output[0] = prices[0] = 0;
		refresh(0, n);

		cost = fixedCost;
		weight = i64(quality) * PACK;

		for (int i = 0; i < n; ++i) {
			int u = task[i];
			cost += i64(output[i]) * price[u];
			if (i)
				weight += arc[task[i - 1]][u];
		}
	}

	/** 返回省略公共常数后的完整对数目标。 */
	inline double score() const {
		return log(max(0.000001, double(gain())))
			 - cost * invBudget - RF * risk();
	}
};

struct Record {
	Order task{};
	double value = NEG;
};

Record best, stageBest;
Order cheapest{}, initialOrder{};
i64 minCost = LLONG_MAX;

/** 判断是否已经保存了预算内的合法排列。 */
inline bool feasible() {
	return best.value > NEG / 2;
}

/** 分别记录最低费用、全局最优及当前轮次最优排列。 */
inline void remember(const Route &s) {
	if (s.cost < minCost) {
		minCost = s.cost;
		cheapest = s.task;
	}

	if (s.cost > budget)
		return;

	double v = s.score();

	if (v > best.value + 1e-14) {
		best.value = v;
		best.task = s.task;
	}

	if (v > stageBest.value + 1e-14) {
		stageBest.value = v;
		stageBest.task = s.task;
	}
}

/** 独立检查原始时间窗、依赖关系、唯一性及完整费用。 */
bool validate(const Order &p, bool checkCost) {
	int pos[N] = {};
	bool seen[N] = {};
	i64 length = initialLength, cost = 0;

	for (int i = 0; i < n; ++i) {
		int u = p[i];

		if (u < 0 || u >= n || seen[u])
			return false;

		if (i < originalLo[u] || i > originalHi[u])
			return false;

		seen[u] = true;
		pos[u] = i;

		cost += length * price[u] + i64(outLen[u]) * outPrice[u];
		length += outLen[u];
	}

	for (int u = 0; u < n; ++u)
		for (int v : succ[u])
			if (pos[u] >= pos[v])
				return false;

	return !checkCost || cost <= budget;
}

/** 利用最早饱和截止时间，安全构造正向或反向拓扑排列。 */
bool construct(Route &s, bool reverseOrder, int mode,
			   double adjacency, double noise) {
	int release[N], due[N], degree[N];
	int count[N] = {};
	bool used[N] = {};

	for (int u = 0; u < n; ++u) {
		release[u] = reverseOrder ? n - 1 - hi[u] : lo[u];
		due[u] = reverseOrder ? n - 1 - lo[u] : hi[u];

		degree[u] = reverseOrder
			? int(succ[u].size()) : int(pred[u].size());

		++count[due[u]];
	}

	Order p{};
	int previous = n;

	for (int t = 0; t < n; ++t) {
		int limit = n - 1, remaining = 0;

		for (int d = t; d < n; ++d) {
			remaining += count[d];
			if (remaining >= d - t + 1) {
				limit = d;
				break;
			}
		}

		int chosen = -1;
		double highest = NEG;

		for (int u = 0; u < n; ++u) {
			if (used[u] || degree[u] || release[u] > t ||
				due[u] > limit)
				continue;

			double value;

			if (!mode) {
				value = -double(due[u]);
			} else {
				double rank = mode == 1 ? rankCost[u]
					: (reverseOrder ? rankBackward[u] : rankForward[u]);

				value = reverseOrder ? rank : -rank;

				if (previous != n) {
					double w = reverseOrder
						? merit[u][previous] : merit[previous][u];

					value += adjacency * w / edgeScale;
				}

				if (mode >= 3) {
					value -= 0.15 * (due[u] - t) / n;
					int unlock = reverseOrder
						? int(pred[u].size()) : int(succ[u].size());

					value += 0.021 * log1p(double(unlock));
				}

				value += noise * rng.real();
			}

			if (value > highest) {
				highest = value;
				chosen = u;
			}
		}

		if (chosen < 0)
			return false;

		used[chosen] = true;
		--count[due[chosen]];
		p[reverseOrder ? n - 1 - t : t] = chosen;

		if (reverseOrder) {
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
	i64 cost, weight;
};

/** 返回切口左侧任务，首尾使用零价值哨兵。 */
inline int leftOf(const Route &s, int cut) {
	return cut ? s.task[cut - 1] : n;
}

/** 计算切口左侧改接到另一个切口右侧产生的价值增量。 */
inline i64 reconnect(const Route &s, int cut, int target) {
	const i64 *row = arc[leftOf(s, cut)];
	return row[s.task[target]] - row[s.task[cut]];
}

/** 利用两段前缀差的行列式计算三块交换的精确增量。 */
inline Change evaluate(const Route &s, const Move &m) {
	int a = m.a, b = m.b, c = m.c, d = m.d;

	i64 x = s.output[c] - s.output[a];
	i64 y = s.prices[c] - s.prices[a];
	i64 u = s.output[d] - s.output[b];
	i64 v = s.prices[d] - s.prices[b];

	i64 w;

	if (b == c) {
		w = reconnect(s, a, b)
		  + reconnect(s, b, d)
		  + reconnect(s, d, a);
	} else {
		w = reconnect(s, a, c)
		  + reconnect(s, c, a)
		  + reconnect(s, b, d)
		  + reconnect(s, d, b);
	}

	return {u * y - x * v, w};
}

/** 检查整体平移后的区间是否满足全部时间窗。 */
inline bool shiftAllowed(const Route &s, int l, int r, int shift) {
	if (shift > 0) {
		for (int i = l; i < r; ++i)
			if (hi[s.task[i]] < i + shift)
				return false;
	} else if (shift < 0) {
		for (int i = r - 1; i >= l; --i)
			if (lo[s.task[i]] > i + shift)
				return false;
	}

	return true;
}

/** 只检查块交换中发生平移或相对次序翻转的任务。 */
inline bool legal(const Route &s, const Move &m) {
	int a = m.a, b = m.b, c = m.c, d = m.d;
	int x = b - a, z = d - c;

	if (hi[s.task[b - 1]] < d - 1 || lo[s.task[c]] > a)
		return false;

	if (!shiftAllowed(s, a, b, d - b) ||
		!shiftAllowed(s, c, d, a - c))
		return false;

	if (b < c && x != z && !shiftAllowed(s, b, c, z - x))
		return false;

	if (!edgeCount)
		return true;

	if (b != c || x <= z) {
		for (int i = a; i < b; ++i) {
			for (int v : succ[s.task[i]]) {
				int p = s.pos[v];
				if (p >= b && p < d)
					return false;
			}
		}
	}

	if (b != c || x > z) {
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

/** 执行 A B C 到 C B A 的块交换并增量更新状态。 */
inline void apply(Route &s, const Move &m, Change delta) {
	int a = m.a, b = m.b, c = m.c, d = m.d;
	int x = b - a, y = c - b, z = d - c;
	int *p = s.task.data();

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

	s.refresh(a, d);
	s.cost += delta.cost;
	s.weight += delta.weight;
}

/** 在收益单位下评价对数目标变化以及动态超预算惩罚。 */
inline double worth(const Route &s, Change d, bool money,
					double penalty = 0) {
	if (money)
		return -double(d.cost);

	i64 dg = (d.weight + PACK / 2) >> 20;
	i64 dr = d.weight - dg * PACK;

	double oldGain = max(0.000001, double(s.gain()));
	double newGain = max(0.000001, double(s.gain()) + dg);

	double middle = (oldGain + newGain) * 0.5;
	double difference = newGain - oldGain;
	double relative = difference / middle;

	double gainTerm;

	if (abs(relative) < 0.06) {
		double sq = relative * relative;
		gainTerm = difference * (1.0 + sq / 12.0 + sq * sq / 80.0);
	} else {
		gainTerm = middle * log(newGain / oldGain);
	}

	double dc = double(d.cost);

	if (penalty > 0) {
		i64 before = max<i64>(0, s.cost - budget);
		i64 after = max<i64>(0, s.cost + d.cost - budget);
		dc += penalty * double(after - before);
	}

	return gainTerm - middle * (dc * invBudget + RF * dr);
}

/** 从多个距离尺度采样，同时偏向较近的位置。 */
inline int distanceSample(int room) {
	static constexpr int caps[] = {
		3, 5, 9, 16, 28, 52, 100, 220, N, N
	};

	return 1 + rng.pick(min(room, caps[rng.pick(10)]));
}

/** 生成以短块为主、偶尔包含长块的长度。 */
inline int blockLength() {
	int x = rng.pick(100);

	if (x < 47) return 1;
	if (x < 68) return 2;
	if (x < 85) return 3 + rng.pick(3);
	if (x < 96) return 6 + rng.pick(6);
	return 12 + rng.pick(24);
}

/** 通过小规模锦标赛优先挑选价值较差的路径连接。 */
inline int weakCut(const Route &s, int l, int r) {
	if (r - l < 2)
		return l;

	int cut = l + 1 + rng.pick(r - l - 1);
	double value = merit[s.task[cut - 1]][s.task[cut]];

	int trials = 2 + rng.pick(5);

	while (--trials) {
		int j = l + 1 + rng.pick(r - l - 1);
		double candidate = merit[s.task[j - 1]][s.task[j]];

		if (candidate < value) {
			value = candidate;
			cut = j;
		}
	}

	return cut;
}

/** 从指定范围生成单点插入、交换以及不同长度的块移动。 */
inline bool randomMove(const Route &s, Move &m, int l, int r) {
	int i;

	if (l == 0 && r == n && rng.pick(100) < 75)
		i = flexibleTasks[rng.pick(int(flexibleTasks.size()))];
	else
		i = l + rng.pick(r - l);

	if (rng.pick(100) < 18 && r - l >= 2)
		i = weakCut(s, l, r) - rng.pick(2);

	int u = s.task[i];

	int rightRoom = min(r - 1, hi[u]) - i;
	int leftRoom = i - max(l, lo[u]);

	bool right = rng.next() & 1;

	if ((right && rightRoom <= 0) || (!right && leftRoom <= 0))
		right = !right;

	int room = right ? rightRoom : leftRoom;

	if (room <= 0)
		return false;

	if (edgeCount && rng.pick(100) < 48) {
		if (right) {
			for (int v : succ[u])
				room = min(room, s.pos[v] - i - 1);
		} else {
			for (int v : pred[u])
				room = min(room, i - s.pos[v] - 1);
		}

		if (room <= 0)
			return false;
	}

	int distance = distanceSample(room);
	int type = rng.pick(100);

	if (type < 23) {
		int j = right ? i + distance : i - distance;
		int a = min(i, j), c = max(i, j);
		m = {a, a + 1, c, c + 1};
		return true;
	}

	int length = min(blockLength(), right ? i - l + 1 : r - i);
	int other = distance;

	if (type >= 72) {
		if (type < 88) {
			length = min(length, distance);
			other = length;
		} else {
			other = min(distance, blockLength());
		}
	}

	if (right) {
		int b = i + 1, d = b + distance;
		m = {b - length, b, d - other, d};
	} else {
		int c = i, a = c - distance;
		m = {a, a + other, c, c + length};
	}

	return true;
}

/** 根据高价值边或精英排列中的连接生成定向移动。 */
inline bool guidedMove(const Route &s, Move &m, int l, int r) {
	int cut = rng.pick(100) < 63
		? weakCut(s, l, r) : l + rng.pick(r - l + 1);

	bool outgoing = rng.next() & 1;

	if (cut == l) outgoing = false;
	if (cut == r) outgoing = true;

	int x = -1, y = -1;

	for (int trial = 0; trial < 4; ++trial) {
		int source = outgoing ? s.task[cut - 1] : s.task[cut];
		int count = outgoing ? nextCount[source] : prevCount[source];
		int candidate = n;

		if (!trial && rng.pick(100) < 20)
			candidate = outgoing ? donorNext[source] : donorPrev[source];

		if (candidate == n) {
			if (!count)
				return false;

			int cap = min(count, rng.pick(100) < 72 ? 11 : 42);
			int index = rng.pick(cap);

			if (rng.next() & 1)
				index = min(index, rng.pick(cap));

			candidate = outgoing
				? goodNext[source][index] : goodPrev[source][index];
		}

		x = outgoing ? cut : s.pos[candidate] + 1;
		y = outgoing ? s.pos[candidate] : cut;

		if (x != y && x >= l && x <= r && y >= l && y <= r)
			break;
	}

	if (x == y || x < l || x > r || y < l || y > r)
		return false;

	int a = min(x, y), b = max(x, y);
	int gap = b - a;

	if (gap >= 2 && rng.pick(100) < 43) {
		bool extendRight = rng.next() & 1;

		if (b == r) extendRight = false;
		if (a == l) extendRight = true;

		if (extendRight && b < r) {
			int len = min({blockLength(), gap - 1, r - b});
			int other = rng.pick(100) < 65
				? len : min(r - b, blockLength());

			m = {a, a + len, b, b + other};
			return true;
		}

		if (!extendRight && a > l) {
			int len = min({blockLength(), gap - 1, a - l});
			int other = rng.pick(100) < 65
				? len : min(a - l, blockLength());

			m = {a - other, a, b - len, b};
			return true;
		}
	}

	if (x > y) {
		if (gap <= 1)
			return false;

		int offset = distanceSample(gap - 1);
		int z = (rng.next() & 1) ? y + offset : x - offset;
		m = {y, z, z, x};
	} else {
		bool extendLeft = rng.next() & 1;

		if (x == l) extendLeft = false;
		if (y == r) extendLeft = true;

		if (extendLeft) {
			if (x == l)
				return false;
			m = {x - distanceSample(x - l), x, x, y};
		} else {
			if (y == r)
				return false;
			m = {x, y, y, y + distanceSample(r - y)};
		}
	}

	return true;
}

/** 检查短区间反转并计算内部及边界的精确变化。 */
bool reverseChange(const Route &s, int a, int d, Change &delta) {
	i64 so = 0, sp = 0, dc = 0, dw = 0;

	for (int i = a; i < d; ++i) {
		int u = s.task[i], target = a + d - 1 - i;

		if (target < lo[u] || target > hi[u])
			return false;

		for (int v : succ[u])
			if (s.pos[v] < d)
				return false;

		dc += i64(outLen[u]) * sp - so * price[u];
		so += outLen[u];
		sp += price[u];

		if (i > a) {
			int v = s.task[i - 1];
			dw += arc[u][v] - arc[v][u];
		}
	}

	int left = leftOf(s, a), right = s.task[d];
	int first = s.task[a], last = s.task[d - 1];

	dw += arc[left][last] + arc[first][right]
		- arc[left][first] - arc[last][right];

	delta = {dc, dw};
	return true;
}

/** 在全局或局部区间内执行自适应温度及预算惩罚退火。 */
void anneal(Route &s, double stop, bool money, double heat,
			double &penalty, int l = 0, int r = -1) {
	if (r < 0) r = n;

	double start = nowMS(), duration = stop - start;

	if (duration < 0.1 || r - l < 2)
		return;

	double scale = money ? pairScale * 2.7
		: max(0.49 * edgeScale,
			  2.5 * pairScale * invBudget * max(1, s.gain()));

	scale = max(scale * heat, 1e-8);

	double adjust = 0;
	int valid = 0, accepted = 0;
	int over = 0, observations = 0, batch = 0;

	for (;;) {
		double time = nowMS();

		if (time >= stop)
			break;

		double progress = (time - start) / duration;
		double temperature = scale * exp(
			adjust - (money ? 6.3 : 3.95) * progress
		);

		for (int step = 0; step < 384; ++step) {
			int type = rng.pick(100);
			bool flip = type < 3 && r - l >= 3;

			Move m{};
			Change delta{};

			if (flip) {
				int length = min(r - l, 3 + rng.pick(12));
				m.a = l + rng.pick(r - l - length + 1);
				m.d = m.a + length;

				if (!reverseChange(s, m.a, m.d, delta))
					continue;
			} else {
				bool generated = type < 34 && !money
					? guidedMove(s, m, l, r)
					: randomMove(s, m, l, r);

				if (!generated || !legal(s, m))
					continue;

				delta = evaluate(s, m);
			}

			++valid;

			double value = worth(s, delta, money, penalty);

			if (value < 0 &&
				-value > temperature * exponentialSample[rng.next() & 8191])
				continue;

			if (abs(value) > 1e-8)
				++accepted;

			if (flip) {
				reverse(s.task.begin() + m.a, s.task.begin() + m.d);
				s.refresh(m.a, m.d);
				s.cost += delta.cost;
				s.weight += delta.weight;
			} else {
				apply(s, m, delta);
			}

			remember(s);

			if (money && feasible())
				return;
		}

		++batch;
		++observations;
		over += s.cost > budget;

		if ((batch & 7) != 0)
			continue;

		if (valid > 80 && progress < 0.90) {
			double rate = (accepted + 1.0) / (valid + 12.0);
			double target = (money ? 0.115 : 0.065)
						  * exp(-4.7 * progress);

			if (heat < 0.70)
				target *= 0.63;

			adjust = clamp(
				adjust + clamp(0.096 * log(target / rate), -0.19, 0.19),
				-1.65, 1.50
			);
		}

		if (!money) {
			double rate = double(over) / observations;

			if (rate > 0.70)
				penalty = (penalty + 1) * 1.32 - 1;
			else if (rate > 0.35)
				penalty = (penalty + 1) * 1.10 - 1;
			else if (rate < 0.10)
				penalty *= 0.84;

			if (progress > 0.88 && s.cost > budget)
				penalty = max(2.0, penalty * 1.2);

			penalty = clamp(penalty, 0.02, 1e11);
		}

		valid = accepted = over = observations = 0;
	}
}

/*
固定第二个切口，递增维护左右块的最长允许移动距离。
中间块只需维护左右时间窗余量的最小值。
这样枚举出的候选已经满足全部顺序和时间窗约束。
*/
bool sweep(Route &s, double stop, bool money,
		   int rotationWidth, int exchangeWidth) {
	int start = rng.pick(n - 1);
	int maxEnd[N];
	bool changed = false;
	int checks = 0;

	for (int step = 0; step < n - 1; ++step) {
		if (nowMS() >= stop)
			break;

		int b = 1 + (start + step) % (n - 1);
		int bound = n, earliest = b;

		for (int a = b - 1; a >= 0; --a) {
			int u = s.task[a];
			bound = min(bound, b + hi[u] - a);

			for (int v : succ[u]) {
				int p = s.pos[v];
				if (p >= b)
					bound = min(bound, p);
			}

			if (bound <= b)
				break;

			maxEnd[a] = bound;
			earliest = a;
		}

		if (earliest == b)
			continue;

		double bestValue = 1e-8;
		Move bestMove{};
		Change bestDelta{};

		int leftSlack = n, rightSlack = n;
		int last = maxEnd[b - 1];

		for (int c = b; c < last; ++c) {
			if (c > b) {
				int u = s.task[c - 1];
				leftSlack = min(leftSlack, c - 1 - lo[u]);
				rightSlack = min(rightSlack, hi[u] - c + 1);
			}

			int minStart = earliest;
			int end = c == b ? last : min(last, c + exchangeWidth);

			for (int d = c + 1; d <= end; ++d) {
				if ((++checks & 2047) == 0 && nowMS() >= stop)
					return changed;

				int u = s.task[d - 1];
				minStart = max(minStart, c + lo[u] - (d - 1));

				if (c > b) {
					for (int v : pred[u]) {
						int p = s.pos[v];
						if (p < c)
							minStart = max(minStart, p + 1);
					}
				}

				if (minStart >= b)
					break;

				int lenC = d - c;

				int lowLength = 1;
				int highLength = b - minStart;

				if (c == b) {
					if (lenC > rotationWidth)
						highLength = min(highLength, rotationWidth);
				} else {
					lowLength = max(1, lenC - rightSlack);
					highLength = min({
						highLength, lenC + leftSlack, exchangeWidth
					});
				}

				for (int lenA = lowLength; lenA <= highLength; ++lenA) {
					int a = b - lenA;

					if (maxEnd[a] < d)
						break;

					Move m{a, b, c, d};

					Change delta = evaluate(s, m);

					if (!money && s.cost + delta.cost > budget)
						continue;

					double value = worth(s, delta, money);

					if (value > bestValue) {
						bestValue = value;
						bestMove = m;
						bestDelta = delta;
					}
				}
			}
		}

		if (bestValue > 1e-8) {
			apply(s, bestMove, bestDelta);
			remember(s);
			changed = true;

			if (money && feasible())
				break;
		}
	}

	return changed;
}

/** 反复执行三切口与四切口下降，逐轮调整最大块长。 */
void descend(Route &s, double stop, bool money, int strength) {
	int width = n < 65 ? 15 : n < 150 ? 9 : n < 300 ? 6 : 4;
	width += strength;

	int rotationWidth = n <= 105 ? n : 7 + strength * 3;

	for (int pass = 0; pass < 8 && nowMS() < stop; ++pass) {
		if (!sweep(s, stop, money, rotationWidth, width))
			break;

		if (money && feasible())
			break;

		if (pass >= 2)
			width = max(3, width - 1);
	}
}

/** 对小规模实例用完整子集动态规划求最低费用排列。 */
void minimumCostDP(double stop) {
	if (n > 22 || nowMS() >= stop)
		return;

	int states = 1 << n, full = states - 1;

	vector<i64> values(states, LLONG_MAX);
	vector<int> outputs(states);
	vector<unsigned char> parent(states, 255);

	int need[23] = {}, allowed[23] = {};

	for (int u = 0; u < n; ++u) {
		for (int v : pred[u])
			need[u] |= 1 << v;

		for (int t = lo[u]; t <= hi[u]; ++t)
			allowed[t] |= 1 << u;
	}

	values[0] = fixedCost;

	for (int mask = 0; mask < full; ++mask) {
		if ((mask & 8191) == 0 && nowMS() >= stop)
			return;

		if (mask) {
			int bit = mask & -mask;
			int u = __builtin_ctz(unsigned(bit));
			outputs[mask] = outputs[mask ^ bit] + outLen[u];
		}

		if (values[mask] == LLONG_MAX)
			continue;

		int t = __builtin_popcount(unsigned(mask));
		int choices = allowed[t] & ~mask;

		while (choices) {
			int bit = choices & -choices;
			choices ^= bit;
			int u = __builtin_ctz(unsigned(bit));

			if (need[u] & ~mask)
				continue;

			int next = mask | bit;
			i64 value = values[mask] + i64(outputs[mask]) * price[u];

			if (value < values[next]) {
				values[next] = value;
				parent[next] = static_cast<unsigned char>(u);
			}
		}
	}

	if (values[full] == LLONG_MAX)
		return;

	Order p{};
	int mask = full;

	for (int i = n - 1; i >= 0; --i) {
		int u = parent[mask];

		if (u >= n)
			return;

		p[i] = u;
		mask ^= 1 << u;
	}

	Route candidate;
	candidate.load(p);
	remember(candidate);
}

/*
有向多切口搜索。
切口 i 表示原路径的一条边，将它的左端连接到切口 j 的右端。
用候选边扩展切口替换环，闭环后独立检查重连路径和约束。
*/
struct ChainSearch {
	const Route *route = nullptr;

	double gain[N][N];
	int candidate[N][12], count[N];

	short leftSpace[N][N], rightSpace[N][N];
	int rectangle[N][N];

	int cuts[10], destination[N], after[N];
	bool used[N] = {};

	double stop = 0, tolerance = 0, strongest = 0;
	int maxDepth = 7, remaining = 0, visits = 0;
	bool timedOut = false;
	Order result{};

	/** 用二维前缀和判断两个位置区间之间是否存在依赖边。 */
	inline bool dependency(int a, int b, int c, int d) const {
		return rectangle[b][d] - rectangle[a][d]
			 - rectangle[b][c] + rectangle[a][c] != 0;
	}

	/** 预处理所有连续段的时间窗余量和依赖边矩形计数。 */
	void buildRanges(const Route &s) {
		fill(rectangle[0], rectangle[0] + n + 1, 0);

		for (int i = 0; i < n; ++i) {
			int left = n, right = n;

			for (int j = i; j < n; ++j) {
				int u = s.task[j];
				left = min(left, j - lo[u]);
				right = min(right, hi[u] - j);

				leftSpace[i][j + 1] = short(left);
				rightSpace[i][j + 1] = short(right);
			}

			int row[N] = {};

			for (int v : succ[s.task[i]])
				++row[s.pos[v] + 1];

			rectangle[i + 1][0] = 0;

			int sum = 0;
			for (int j = 1; j <= n; ++j) {
				sum += row[j];
				rectangle[i + 1][j] = rectangle[i][j] + sum;
			}
		}
	}

	/** 按切口替换收益及距离选择每个切口的优先后继。 */
	void buildCandidates(const Route &s) {
		double reference = max(1, s.gain());
		double old[N], average = 0;

		for (int i = 1; i < n; ++i) {
			old[i] = linearArc(s.task[i - 1], s.task[i], reference);
			average += old[i];
		}

		average /= max(1, n - 1);
		old[0] = old[n] = average;

		double distanceWeight = rng.real() * 1.1 * edgeScale;
		int breadth = 6 + rng.pick(5);

		for (int i = 0; i <= n; ++i) {
			pair<double, int> options[N];
			int size = 0;

			int u = leftOf(s, i);

			for (int j = 0; j <= n; ++j) {
				int v = s.task[j];

				if (i == j || !possible[u][v]) {
					gain[i][j] = NEG;
					continue;
				}

				double value = (u == n || v == n)
					? average : linearArc(u, v, reference);

				double delta = value - 0.5 * (old[i] + old[j]);
				gain[i][j] = delta;

				double rank = delta
					- distanceWeight * double(abs(i - j)) / n;

				options[size++] = {rank, j};
			}

			int k = min(size, breadth);

			if (size > k)
				nth_element(options, options + k, options + size,
							greater<pair<double, int>>());

			sort(options, options + k, greater<pair<double, int>>());

			count[i] = k;

			for (int j = 0; j < k; ++j)
				candidate[i][j] = options[j].second;
		}
	}

	/** 检查切口替换是否形成一条合法路径并计算精确费用。 */
	void closeCycle(int depth) {
		const Route &s = *route;
		int sorted[10];

		for (int i = 0; i < depth; ++i)
			sorted[i] = cuts[i];

		for (int i = 1; i < depth; ++i) {
			int x = sorted[i], j = i;
			while (j && sorted[j - 1] > x) {
				sorted[j] = sorted[j - 1];
				--j;
			}
			sorted[j] = x;
		}

		for (int i = 0; i + 1 < depth; ++i)
			after[sorted[i]] = sorted[i + 1];

		int first = sorted[0], last = sorted[depth - 1];
		int current = first, position = first;

		int starts[10], ends[10];

		i64 output = s.output[first], dc = 0, dw = 0;

		for (int t = 0; t < depth - 1; ++t) {
			int l = destination[current];

			if (l == last)
				return;

			int r = after[l], shift = position - l;

			if (shift < -leftSpace[l][r] || shift > rightSpace[l][r])
				return;

			if (edgeCount) {
				for (int j = 0; j < t; ++j)
					if (starts[j] >= r &&
						dependency(l, r, starts[j], ends[j]))
						return;
			}

			starts[t] = l;
			ends[t] = r;

			dc += (output - s.output[l]) * (s.prices[r] - s.prices[l]);
			output += s.output[r] - s.output[l];

			position += r - l;
			current = r;
		}

		if (destination[current] != last || s.cost + dc > budget)
			return;

		for (int i = 0; i < depth; ++i)
			dw += reconnect(s, cuts[i], destination[cuts[i]]);

		double value = worth(s, {dc, dw}, false);

		if (value <= strongest)
			return;

		strongest = value;
		result = s.task;
		position = first;

		for (int t = 0; t < depth - 1; ++t) {
			int length = ends[t] - starts[t];

			memcpy(result.data() + position,
				   s.task.data() + starts[t],
				   length * sizeof(int));

			position += length;
		}
	}

	/** 沿累计收益较好的有向连接扩展替换环。 */
	void extend(int depth, double sum) {
		if (--remaining < 0 || timedOut)
			return;

		if ((++visits & 511) == 0 && nowMS() >= stop) {
			timedOut = true;
			return;
		}

		int last = cuts[depth - 1], first = cuts[0];

		if (depth >= 3 && (depth & 1) &&
			gain[last][first] > NEG / 2 &&
			sum + gain[last][first] >= -tolerance) {

			destination[last] = first;
			closeCycle(depth);
		}

		if (depth >= maxDepth)
			return;

		int breadth = min(count[last], depth < 4 ? 10 : 5);

		for (int i = 0; i < breadth; ++i) {
			int next = candidate[last][i];

			if (used[next])
				continue;

			double newSum = sum + gain[last][next];

			if (newSum < -tolerance)
				continue;

			destination[last] = next;
			cuts[depth] = next;
			used[next] = true;

			extend(depth + 1, newSum);

			used[next] = false;

			if (remaining < 0 || timedOut)
				return;
		}
	}

	/** 对所有起始切口执行限定规模的多切口最优改善搜索。 */
	bool run(Route &s, double endTime) {
		if (n < 4 || nowMS() >= endTime)
			return false;

		route = &s;
		stop = endTime;
		strongest = 1e-7;
		visits = 0;
		timedOut = false;

		tolerance = edgeScale * (0.08 + 0.44 * rng.real());
		maxDepth = rng.pick(100) < 78 ? 7 : 9;
		maxDepth = min(maxDepth, n + 1);

		buildRanges(s);

		if (nowMS() >= stop)
			return false;

		buildCandidates(s);

		int start = rng.pick(n + 1);

		for (int i = 0; i <= n; ++i) {
			if (timedOut || nowMS() >= stop)
				break;

			int first = (start + i) % (n + 1);

			if (rng.pick(100) < 20)
				first = weakCut(s, 0, n);

			cuts[0] = first;
			used[first] = true;
			remaining = 350 + rng.pick(1300);

			extend(1, 0.0);

			used[first] = false;
		}

		if (strongest <= 1e-7)
			return false;

		s.load(result);
		remember(s);
		return true;
	}
};

static ChainSearch chains;

struct Block {
	int l, r, first, last;
	int length, output, prices;
	int earliest, latest;
	int need, fixedNeed;
};

struct DPHead {
	int first;
	int position;
	int output;
};

struct DPPath {
	double value;
	int previous;
	int next;
	int block;
};

static DPHead heads[MAX_HEADS];
static DPPath paths[MAX_PATHS];
static double transition[N][N];

using Interval = pair<int, int>;

/** 把连续任务压缩为一个具有统一起点区间的有向块。 */
Block makeBlock(const Route &s, int l, int r) {
	Block b{};

	b.l = l;
	b.r = r;
	b.first = s.task[l];
	b.last = s.task[r - 1];
	b.length = r - l;

	b.output = s.output[r] - s.output[l];
	b.prices = s.prices[r] - s.prices[l];

	b.earliest = 0;
	b.latest = n - b.length;

	for (int i = l; i < r; ++i) {
		int u = s.task[i];
		b.earliest = max(b.earliest, lo[u] - i + l);
		b.latest = min(b.latest, hi[u] - i + l);
	}

	return b;
}

/*
两种大邻域共享状态池。

普通模式中，h 是最早未选择的块，mask 标记它后面已选择的块。
选择 h 后跳过连续已选择部分，其他选择只需增加一个掩码位。

分散模式中，h 是固定链已经使用的块数，mask 表示自由块集合。
每个状态的累计长度及输出量由已选集合唯一决定。
对于每个可选后继，只需保留接到该后继时最好的一个前驱。
*/
template<bool Scattered>
bool orderingDP(const Route &source, Route &result,
				const vector<Interval> &pieces, int width,
				bool money, double multiplier, double noise,
				double stop) {
	int total = int(pieces.size());

	if (!total || total > n || nowMS() >= stop)
		return false;

	if constexpr (!Scattered)
		width = min(width, total);

	if (width < 1 || width > MAX_WIDTH)
		return false;

	int freeCount = Scattered ? width : width - 1;
	int fixedCount = Scattered ? total - width : total;

	if (fixedCount < 0)
		return false;

	int stride = 1 << freeCount;
	int full = stride - 1;
	int ring = Scattered ? 2 : width + 1;

	if (i64(stride) * ring > MAX_HEADS)
		return false;

	Block blocks[N];
	int owner[N];

	for (int i = 0; i < total; ++i) {
		auto [l, r] = pieces[i];
		blocks[i] = makeBlock(source, l, r);

		for (int p = l; p < r; ++p)
			owner[source.task[p]] = i;
	}

	for (int i = 0; i < total; ++i) {
		Block &b = blocks[i];

		for (int p = b.l; p < b.r; ++p) {
			int u = source.task[p];

			for (int v : pred[u]) {
				int j = owner[v];

				if (i == j)
					continue;

				if constexpr (Scattered) {
					if (j < fixedCount)
						b.fixedNeed = max(b.fixedNeed, j + 1);
					else
						b.need |= 1 << (j - fixedCount);
				} else {
					int distance = i - j;

					if (distance <= 0)
						return false;

					if (distance < width)
						b.need |= 1 << (width - distance);
				}
			}
		}
	}

	double reference = max(1, source.gain());
	double costWeight = money
		? 1.0 : reference * invBudget * multiplier;

	for (int i = 0; i <= total; ++i) {
		int u = i == total ? n : blocks[i].last;

		for (int j = 0; j <= total; ++j) {
			if (i < total && j < total) {
				if constexpr (Scattered) {
					if (i < fixedCount && j < fixedCount && j != i + 1)
						continue;
				} else {
					if (abs(i - j) > 2 * width)
						continue;
				}
			}

			int v = j == total ? n : blocks[j].first;

			double value = money ? 0.0 : linearArc(u, v, reference);

			if (noise > 0 && !money && u < n && v < n) {
				value += noise * edgeScale * (rng.real() - rng.real());

				if (donorNext[u] == v)
					value += 0.25 * noise * edgeScale;
			}

			transition[i][j] = value;
		}
	}

	fill(heads, heads + ring * stride, DPHead{});

	int pathCount = 1;
	paths[1] = {0.0, 0, 0, total};
	heads[0] = {1, 0, 0};

	int finalIndex = (fixedCount % ring) * stride
				   + (Scattered ? full : 0);

	for (int h = 0; h <= fixedCount; ++h) {
		if constexpr (!Scattered) {
			if (h == fixedCount)
				break;
		}

		int base = (h % ring) * stride;
		int maskLimit = stride;

		if constexpr (!Scattered) {
			int remainingBits = min(freeCount, total - h - 1);
			maskLimit = 1 << remainingBits;
		}

		for (int mask = 0; mask < maskLimit; ++mask) {
			if ((mask & 1023) == 0 && nowMS() >= stop)
				return false;

			int index = base + mask;

			if constexpr (Scattered) {
				if (h == fixedCount && mask == full)
					break;
			}

			DPHead state = heads[index];

			if (!state.first)
				continue;

			heads[index].first = 0;

			int choices;

			if constexpr (Scattered) {
				choices = ((full ^ mask) << 1) | (h < fixedCount);
			} else {
				choices = ((1 << min(width, total - h)) - 1)
						& ~(mask << 1);
			}

			while (choices) {
				int bit = choices & -choices;
				choices ^= bit;

				int offset = __builtin_ctz(unsigned(bit));
				int id;

				if constexpr (Scattered)
					id = offset ? fixedCount + offset - 1 : h;
				else
					id = h + offset;

				const Block &b = blocks[id];

				if (state.position < b.earliest ||
					state.position > b.latest)
					continue;

				if constexpr (Scattered) {
					if (h < b.fixedNeed || (b.need & ~mask))
						continue;
				} else {
					int needed = b.need >> (width - offset);

					if (needed & ~(mask << 1))
						continue;
				}

				// 固定链首块若已经无法按时放置，立即剪枝。
				if (offset && h < fixedCount &&
					state.position + b.length > blocks[h].latest)
					continue;

				int nextIndex;

				if (offset) {
					nextIndex = index + (1 << (offset - 1));
				} else if constexpr (Scattered) {
					nextIndex = ((h + 1) % ring) * stride + mask;
				} else {
					int advance = __builtin_ctz(~unsigned(mask)) + 1;
					nextIndex = ((h + advance) % ring) * stride
							  + (mask >> advance);
				}

				double maximum = NEG;
				int bestParent = 0;

				for (int p = state.first; p; p = paths[p].next) {
					const DPPath &old = paths[p];

					double value = old.value + transition[old.block][id];

					if (value > maximum) {
						maximum = value;
						bestParent = p;
					}
				}

				maximum -= costWeight * double(state.output) * b.prices;

				DPHead &next = heads[nextIndex];

				if (money && next.first) {
					// 纯费用模式的未来费用与末尾块无关。
					if (paths[next.first].value < maximum) {
						paths[next.first].value = maximum;
						paths[next.first].previous = bestParent;
						paths[next.first].block = id;
					}
					continue;
				}

				if (pathCount + 1 >= MAX_PATHS)
					return false;

				int p = ++pathCount;

				paths[p] = {maximum, bestParent, next.first, id};
				next.first = p;
				next.position = state.position + b.length;
				next.output = state.output + b.output;
			}
		}
	}

	double maximum = NEG;
	int winner = 0;

	for (int p = heads[finalIndex].first; p; p = paths[p].next) {
		double value = paths[p].value + transition[paths[p].block][total];

		if (value > maximum) {
			maximum = value;
			winner = p;
		}
	}

	if (!winner)
		return false;

	Order order{};
	int position = n, count = 0;

	for (int p = winner; p != 1; p = paths[p].previous) {
		if (!p || ++count > total)
			return false;

		const Block &b = blocks[paths[p].block];

		position -= b.length;

		if (position < 0)
			return false;

		memcpy(order.data() + position,
			   source.task.data() + b.l,
			   sizeof(int) * b.length);
	}

	if (position || count != total)
		return false;

	result.load(order);
	return true;
}

/** 随机冻结部分高价值相邻边，生成顺序动态规划的块划分。 */
vector<Interval> contiguousPieces(const Route &s, double probability) {
	vector<Interval> pieces;
	pieces.reserve(n);

	double mean = 0;

	for (int i = 1; i < n; ++i)
		mean += merit[s.task[i - 1]][s.task[i]];

	mean /= max(1, n - 1);

	int left = 0;
	bool useDonor = rng.pick(100) < 42;

	for (int i = 1; i < n; ++i) {
		int u = s.task[i - 1], v = s.task[i];

		double p = probability;

		if (probability < 0.999) {
			p *= exp(clamp(
				0.63 * (mean - merit[u][v]) / edgeScale, -1.1, 1.1
			));

			if (useDonor && donorNext[u] == v)
				p *= 0.28;
		}

		if (rng.real() < p || i - left >= 26) {
			pieces.emplace_back(left, i);
			left = i;
		}
	}

	pieces.emplace_back(left, n);
	return pieces;
}

/** 选出若干低价值位置附近的小块，其余任务形成固定链。 */
vector<Interval> scatteredPieces(const Route &s, int &k) {
	vector<Interval> freePieces, pieces;
	bool taken[N] = {};

	int attempts = 0;

	while (int(freePieces.size()) < k && attempts++ < 12 * k) {
		int position;

		if (rng.pick(100) < 65)
			position = weakCut(s, 0, n) - rng.pick(2);
		else
			position = flexibleTasks[rng.pick(int(flexibleTasks.size()))];

		if (taken[position] || lo[s.task[position]] == hi[s.task[position]])
			continue;

		int length = rng.pick(100) < 69 ? 1 : min(5, blockLength());
		int end = position + 1;

		while (end < n && end < position + length &&
			   !taken[end] && lo[s.task[end]] != hi[s.task[end]])
			++end;

		for (int i = position; i < end; ++i)
			taken[i] = true;

		freePieces.emplace_back(position, end);
	}

	k = int(freePieces.size());

	for (int i = 0; i < n; ++i)
		if (!taken[i])
			pieces.emplace_back(i, i + 1);

	for (auto interval : freePieces)
		pieces.push_back(interval);

	return pieces;
}

/*
两个排列在若干互不相邻的区间中包含完全相同的任务集合。
这些区间可以独立替换，费用变化也能精确相加。
先选择各段的低费用版本，再依收益费用比购买更贵的版本。
*/
bool mergeIndependent(const Route &a, const Route &b, Route &result) {
	struct Part {
		int l, r;
		i64 cost;
		double value;
		bool useB;
		double ratio;
	};

	Part parts[N];
	int count = 0;
	i64 cost = a.cost;

	for (int i = 0; i < n;) {
		if (a.task[i] == b.task[i]) {
			++i;
			continue;
		}

		int l = i, furthest = i;

		do {
			furthest = max(furthest, a.pos[b.task[i]]);
			++i;
		} while (i < n &&
				 (i <= furthest || a.task[i] != b.task[i]));

		int r = i;
		i64 dc = 0, dw = 0;

		for (int p = l; p < r; ++p) {
			dc += i64(b.output[p]) * price[b.task[p]]
				- i64(a.output[p]) * price[a.task[p]];
		}

		for (int p = l; p <= r; ++p) {
			dw += arc[leftOf(b, p)][b.task[p]]
				- arc[leftOf(a, p)][a.task[p]];
		}

		double value = worth(a, {dc, dw}, false);
		bool useB = dc < 0 || (dc == 0 && value > 0);

		if (useB)
			cost += dc;

		double upgrade = useB ? -value : value;
		double ratio = dc && upgrade > 0
			? upgrade / abs(double(dc)) : -1.0;

		parts[count++] = {l, r, dc, value, useB, ratio};
	}

	if (count < 2 || cost > budget)
		return false;

	sort(parts, parts + count, [](const Part &x, const Part &y) {
		return x.ratio > y.ratio;
	});

	Order p = a.task;

	for (int i = 0; i < count; ++i) {
		Part &part = parts[i];
		i64 extra = abs(part.cost);

		if (part.ratio > 0 && cost + extra <= budget) {
			part.useB = !part.useB;
			cost += extra;
		}

		if (part.useB) {
			memcpy(p.data() + part.l, b.task.data() + part.l,
				   (part.r - part.l) * sizeof(int));
		}
	}

	result.load(p);
	remember(result);
	return true;
}

/** 在两种大邻域之间选择，并按时间预算控制掩码宽度。 */
bool improveDP(Route &s, bool money, double penalty,
			   double stop, bool perturb = false) {
	if (nowMS() >= stop)
		return false;

	bool scattered = rng.pick(100) < 30;

	vector<Interval> pieces;
	int width;

	if (scattered) {
		width = n > 280 ? 4 + rng.pick(3)
			  : n > 90 ? 5 + rng.pick(3)
			  : 6 + rng.pick(3);

		width = min(width, int(flexibleTasks.size()));
		pieces = scatteredPieces(s, width);

		if (width < 1)
			return false;
	} else {
		static constexpr double probabilities[] = {
			1, 1, 1, 0.82, 0.62, 0.44, 0.30, 0.19, 0.12
		};

		double p = probabilities[rng.pick(9)];

		if (money && rng.pick(100) < 60)
			p = 1;

		pieces = contiguousPieces(s, p);

		int m = int(pieces.size());

		if (m < 2)
			return false;

		width = 6 + rng.pick(3);

		if (m <= 220) ++width;
		if (m <= 105) ++width;
		if (m <= 48) ++width;
		if (m <= 24) ++width;

		if (money)
			++width;

		if (stop - nowMS() < 5)
			width = min(width, 7);

		width = min({width, m, 15});
	}

	double multiplier = 1.0;

	if (!money) {
		double slack = double(budget - s.cost) * invBudget;

		if (slack < 0.004 && rng.pick(100) < 42)
			multiplier += min(1e9, penalty) * rng.real();
		else if (rng.pick(100) < 18)
			multiplier = exp(0.64 * (rng.real() - 0.5));
	}

	double noise = perturb ? 0.28 + 0.78 * rng.real() : 0.0;

	Route candidate;

	bool success = scattered
		? orderingDP<true>(s, candidate, pieces, width, money,
						   multiplier, noise, stop)
		: orderingDP<false>(s, candidate, pieces, width, money,
							multiplier, noise, stop);

	if (!success)
		return false;

	remember(candidate);

	if (money) {
		if (candidate.cost < s.cost) {
			s = candidate;
			return true;
		}
		return false;
	}

	if (perturb) {
		s = candidate;
		return true;
	}

	if (candidate.cost > budget || rng.pick(100) < 24) {
		Route merged;

		if (mergeIndependent(s, candidate, merged) &&
			merged.cost <= budget &&
			(candidate.cost > budget || merged.score() > candidate.score()))
			candidate = merged;
	}

	if (candidate.cost > budget && nowMS() < stop &&
		candidate.cost > s.cost) {

		Change d{candidate.cost - s.cost, candidate.weight - s.weight};

		double advantage = worth(s, d, false);
		double expense = double(d.cost) * invBudget * max(1, s.gain());

		double extra = advantage > 0 && expense > 0
			? max(0.1, 1.08 * advantage / expense)
			: max(1.0, penalty);

		Route alternate;

		bool ok = scattered
			? orderingDP<true>(s, alternate, pieces, width, false,
							   multiplier + extra, 0, stop)
			: orderingDP<false>(s, alternate, pieces, width, false,
								multiplier + extra, 0, stop);

		if (ok) {
			remember(alternate);

			if (alternate.cost <= budget)
				candidate = alternate;
			else {
				Route merged;
				if (mergeIndependent(s, alternate, merged))
					candidate = merged;
			}
		}
	}

	if (candidate.cost <= budget &&
		candidate.score() > s.score() + 1e-13) {
		s = candidate;
		return true;
	}

	return false;
}

/** 对小规模实例使用全宽动态规划并搜索预算乘子。 */
void smallOrderingDP(double stop) {
	if (n > MAX_WIDTH)
		return;

	vector<Interval> pieces;

	for (int i = 0; i < n; ++i)
		pieces.emplace_back(i, i + 1);

	Route s;
	s.load(feasible() ? best.task : cheapest);

	double low = 1.0, high = 0.0, multiplier = 1.0;

	for (int iteration = 0; iteration < 14 && nowMS() < stop; ++iteration) {
		Route candidate;

		if (!orderingDP<false>(s, candidate, pieces, n,
							   false, multiplier, 0, stop))
			break;

		remember(candidate);

		if (candidate.cost > budget) {
			low = multiplier;
			multiplier = high > low
				? sqrt(low * high) : min(1e12, low * 4.0);
		} else {
			bool stable = candidate.gain() == s.gain();

			if (multiplier == 1.0 && stable)
				break;

			s = candidate;

			if (multiplier > 1.0) {
				high = multiplier;
				multiplier = sqrt(low * high);
			}
		}
	}
}

/** 保存连接结构互有差异的精英排列。 */
struct Archive {
	static constexpr int SIZE = 7;

	Record records[SIZE];
	int size = 0;

	/** 根据公共有向边数判定相似性，优先替换相似的较差解。 */
	void add(const Record &record) {
		if (record.value <= NEG / 2)
			return;

		int next[N];
		fill(next, next + n, n);

		for (int i = 1; i < n; ++i)
			next[record.task[i - 1]] = record.task[i];

		int closest = -1, commonBest = -1;
		int worst = 0;

		for (int k = 0; k < size; ++k) {
			int common = 0;

			for (int i = 1; i < n; ++i)
				common += next[records[k].task[i - 1]] == records[k].task[i];

			if (common > commonBest) {
				commonBest = common;
				closest = k;
			}

			if (records[k].value < records[worst].value)
				worst = k;
		}

		if (closest >= 0 &&
			commonBest >= n - 1 - max(2, int(flexibleTasks.size()) / 8)) {
			if (record.value > records[closest].value)
				records[closest] = record;
		} else if (size < SIZE) {
			records[size++] = record;
		} else if (record.value > records[worst].value) {
			records[worst] = record;
		}
	}

	/** 从精英集合中按小规模锦标赛抽取起点。 */
	const Record &pick() const {
		int a = rng.pick(size), b = rng.pick(size);
		return records[a].value > records[b].value
			? records[a] : records[b];
	}
};

Archive archive;

/** 将精英排列转换为双向连接索引供定向搜索使用。 */
void setDonor(const Order &p) {
	fill(donorNext, donorNext + n, n);
	fill(donorPrev, donorPrev + n, n);

	for (int i = 1; i < n; ++i) {
		donorNext[p[i - 1]] = p[i];
		donorPrev[p[i]] = p[i - 1];
	}
}

/** 生成费用主导、相邻价值主导以及正反向的初始解。 */
void initialize(double stop) {
	Route s;

	if (construct(s, false, 0, 0, 0))
		initialOrder = s.task;

	static constexpr double weights[] = {
		0.012, 0.025, 0.045, 0.080, 0.15,
		0.28, 0.55, 1.10, 2.5, 5.0
	};

	for (int pass = 0; pass < 26 && nowMS() < stop; ++pass) {
		int mode = pass < 2 ? 1 : pass < 4 ? 2 : 3;
		double weight = pass < 4 ? 0 : pass < 6 ? 0.04
			: weights[(pass - 6) / 2];

		double noise = pass < 4 ? 0 : 0.012 + 0.078 * rng.real();

		construct(s, pass & 1, mode, weight, noise);
	}

	if (feasible()) {
		archive.add(best);
		setDonor(best.task);
	}
}

/** 根据轮次和精英多样性选择退火起点。 */
void chooseStart(Route &s, int round, bool money) {
	if (money) {
		if (round % 4 == 3 &&
			construct(s, rng.next() & 1, 1 + rng.pick(3),
					  0, 0.12 * rng.real()))
			return;

		s.load(cheapest);
		remember(s);
		return;
	}

	if (archive.size)
		setDonor(archive.records[rng.pick(archive.size)].task);
	else
		setDonor(best.task);

	if (round > 0 && round % 8 == 4) {
		if (construct(s, rng.next() & 1, 3,
					  exp(-3.8 + 4.6 * rng.real()),
					  0.035 + 0.11 * rng.real()))
			return;
	}

	if (round > 0 && archive.size >= 2 && round % 4 == 2)
		s.load(archive.pick().task);
	else if (round > 0 && round % 9 == 6 && minCost <= budget)
		s.load(cheapest);
	else
		s.load(best.task);

	remember(s);
}

/** 在大邻域停滞后对弱连接附近进行一次局部再退火。 */
void regionalSearch(Route &s, double stop, double &penalty) {
	if (n < 12 || nowMS() >= stop)
		return;

	int span = min(n, 18 + rng.pick(max(2, min(150, n / 2))));
	int center = weakCut(s, 0, n);
	int left = clamp(center - rng.pick(span), 0, n - span);

	Route original = s;

	anneal(s, stop, false, 0.43 + 0.30 * rng.real(),
		   penalty, left, left + span);

	if (s.cost > budget || s.score() < original.score())
		s = original;

	if (best.value > s.score() + 1e-13)
		s.load(best.task);
}

/** 交替使用动态规划、局部再退火及块下降强化当前解。 */
void polish(Route &s, double stop, bool money, double &penalty) {
	int failures = 0, improvements = 0;

	while (nowMS() + 0.05 < stop) {
		bool improved = improveDP(s, money, penalty, stop);

		if (money && feasible())
			return;

		if (improved) {
			failures = 0;
			++improvements;

			if (improvements % 3 == 0 && nowMS() + 1 < stop) {
				double end = min(stop, nowMS() + 1.5 + 0.018 * n);
				sweep(s, end, money, 5, 3);
			}
		} else {
			++failures;
		}

		if (failures >= 12) {
			if (money) {
				s.load(cheapest);
			} else {
				s.load(best.task);

				if (n >= 12 && stop - nowMS() > 3.0 &&
					rng.pick(100) < 65) {
					double duration = 1.4 + 0.022 * n;
					regionalSearch(s, min(stop, nowMS() + duration), penalty);
				}
			}

			failures = 0;
		}
	}
}

/** 统一管理可行性搜索、全局退火、局部下降和大邻域优化。 */
void solve() {
	tightenWindows();
	prepare();

	double remaining = max(0.0, deadline - nowMS());

	initialize(min(deadline, nowMS() + min(100.0, remaining * 0.04)));

	if (flexibleTasks.size() < 2 || nowMS() >= deadline)
		return;

	if (!feasible() && n <= 22) {
		double time = nowMS();

		minimumCostDP(min(deadline, time + (deadline - time) * 0.36));
	}

	if (n <= MAX_WIDTH && nowMS() < deadline) {
		double time = nowMS();

		smallOrderingDP(min(deadline, time + (deadline - time) * 0.28));
	}

	if (nowMS() >= deadline)
		return;

	{
		Route s;
		bool money = !feasible();

		s.load(money ? cheapest : best.task);

		double duration = money ? 40.0 + 0.26 * n : 10.0 + 0.085 * n;
		double stop = min(deadline, nowMS() + duration);

		descend(s, stop, money, 0);

		if (money && !feasible() && nowMS() < stop)
			improveDP(s, true, 0, stop);
	}

	double penalty = 2.0;
	double searchStart = nowMS();
	double total = max(1.0, deadline - searchStart);

	int round = 0;

	while (nowMS() + 0.15 < deadline) {
		double start = nowMS();
		double remainingTime = deadline - start;

		bool money = !feasible();

		double duration = 68.0 + 0.93 * n;

		if (!round)
			duration *= 1.65;
		else if (round % 5 == 2)
			duration *= 1.15;
		else if (round % 5 == 4)
			duration *= 0.80;

		if (money)
			duration *= 0.78;

		if (remainingTime < 1.32 * duration)
			duration = remainingTime;

		double end = min(deadline, start + duration);
		duration = end - start;

		double progress = (start - searchStart) / total;

		stageBest.value = NEG;

		Route s;
		chooseStart(s, round, money);

		if (money && feasible()) {
			++round;
			continue;
		}

		if (!money && round > 0 && round % 5 == 1) {
			double stop = min(end, start + duration * 0.065);
			improveDP(s, false, penalty, stop, true);
		}

		static constexpr double heats[] = {
			0.84, 0.47, 0.95, 0.64, 1.15, 0.37, 0.75, 0.57
		};

		double heat = round ? heats[round % 8] : 1.10;

		if (progress > 0.84)
			heat *= 0.73;

		if (money)
			heat = 0.72 + 0.58 * rng.real();

		double annealFraction = money ? 0.61 : 0.55;

		if (!round)
			annealFraction += 0.085;

		if (round % 5 == 3 && !money)
			annealFraction -= 0.11;

		double annealEnd = min(end, start + duration * annealFraction);

		anneal(s, annealEnd, money, heat, penalty);

		if (money && feasible()) {
			++round;
			continue;
		}

		if (money) {
			s.load(cheapest);
		} else if (stageBest.value > NEG / 2 &&
				   (stageBest.value >= best.value - 0.003 ||
					round % 3 == 0)) {
			s.load(stageBest.task);
		} else {
			s.load(best.task);
		}

		double descentEnd = start + duration * (money ? 0.82 : 0.735);

		descend(s, min(end, descentEnd), money, rng.pick(3));

		if (money && feasible()) {
			++round;
			continue;
		}

		if (!money) {
			if (s.score() < best.value - 0.0015)
				s.load(best.task);

			double chainEnd = min(end, start + duration * 0.855);

			int passes = 0;

			while (nowMS() + 0.15 < chainEnd && passes < 10) {
				++passes;

				if (!chains.run(s, chainEnd)) {
					if (passes >= 2)
						break;
				} else if (nowMS() + 0.5 < chainEnd) {
					double shortEnd = min(chainEnd, nowMS() + 0.8 + 0.012 * n);

					sweep(s, shortEnd, false, 5, 3);
				}
			}

			if (s.score() < best.value - 0.0003)
				s.load(best.task);
		}

		polish(s, end, money, penalty);

		if (feasible()) {
			archive.add(stageBest);
			archive.add(best);
		}

		++round;
	}
}

/** 从启动时刻计时，最后独立验证并输出最佳合法排列。 */
int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);

	double reserve = min(18.0, max(0.5, double(SEARCH_MS) * 0.004));
	deadline = max(0.0, double(SEARCH_MS) - reserve);

	readInput();

	if (n == 1) {
		cout << "1\n";
		return 0;
	}

	solve();

	Order answer = cheapest;

	if (feasible() && validate(best.task, true)) {
		answer = best.task;
	} else if (validate(cheapest, true)) {
		answer = cheapest;
	} else if (!validate(answer, false)) {
		answer = initialOrder;
	}

	for (int i = 0; i < n; ++i) {
		if (i)
			cout << ' ';
		cout << answer[i] + 1;
	}

	cout << '\n';
	return 0;
}
