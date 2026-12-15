#include <algorithm>
#include <array>
#include <bit>
#include <bitset>
#include <chrono>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <limits>
#include <numeric>
#include <utility>
#include <vector>

#ifndef SEARCH_MS
#define SEARCH_MS 4500
#endif

namespace circuit {

using namespace std;
using i64 = long long;
using u64 = uint64_t;
using Clock = chrono::steady_clock;

constexpr int N = 505;
constexpr int D = 63;
constexpr int BEAM = 24;
constexpr int POP = 13;
constexpr int NEAR = 28;
constexpr int MAX_ARCS = 125000;
constexpr double NEG = -1e90;
constexpr i64 INF = numeric_limits<i64>::max();

Clock::time_point startup;
int n, initialLength;
i64 budget;
int output[N], price[N], outputPrice[N], earliest[N], latest[N];
double quality, synergy[N][N], risk[N][N], profit[N][N];
double density[N], mass[N], loss[2][N][N], totalLoss[2][N];
double potential[2][N], scaleValue, unit, pressure = 1, pairCost;
int neighbor[2][N][NEAR], neighborCount[2][N];
bool possible[N][N];
vector<int> pred[N], succ[N], topo;
vector<pair<int,int>> edges;
bitset<N> ancestors[N], descendants[N];

u64 randomState = 0x7a6a3e49b1d27853ULL;
u64 fingerprint[N];
int generation, lastImprovement;

/** 生成独立的整数随机流。 */
inline uint32_t random32() {
	randomState ^= randomState << 7;
	randomState ^= randomState >> 9;
	randomState ^= randomState << 8;
	return uint32_t(randomState >> 16);
}

/** 在半开整数区间内抽样。 */
inline int pick(int count) {
	return int((u64(random32())*unsigned(count)) >> 32);
}

/** 生成半开单位区间内的实数。 */
inline double uniform() {
	return random32()*(1.0/4294967296.0);
}

/** 搜索期限从读入之前开始计算。 */
inline bool expired() {
	return chrono::duration_cast<chrono::milliseconds>(
		Clock::now()-startup).count() >= SEARCH_MS;
}

struct Reader {
	char buffer[65536];
	int at = 0, size = 0;

	/** 从标准输入缓冲区取一个字符。 */
	inline int next() {
		if (at == size) {
			size = int(fread(buffer,1,sizeof(buffer),stdin));
			at = 0;
			if (!size) return -1;
		}
		return buffer[at++];
	}

	/** 读取非负整数。 */
	i64 integer() {
		int c = next();
		while (c >= 0 && c <= 32) c = next();
		i64 x = 0;
		while (c >= '0' && c <= '9') {
			x = 10*x+c-'0';
			c = next();
		}
		return x;
	}

	/** 读取至多三位小数的非负实数。 */
	double real() {
		int c = next();
		while (c >= 0 && c <= 32) c = next();
		int x = 0, d = 1;
		while (c >= '0' && c <= '9') {
			x = 10*x+c-'0';
			c = next();
		}
		if (c == '.') {
			c = next();
			while (c >= '0' && c <= '9') {
				x = 10*x+c-'0';
				d *= 10;
				c = next();
			}
		}
		return double(x)/d;
	}
} input;

struct Plan {
	array<int,N> v{}, pos{};
	i64 cost = INF;
	double gain = 0, danger = 0, score = NEG;
};

Plan champion, pool[POP];
int poolSize, support[N][N];

/** 重算整数费用、原始收益和真实对数目标。 */
void evaluate(Plan& a) {
	i64 length = initialLength;
	a.cost = 0;
	a.gain = a.danger = 0;
	for (int i = 1; i <= n; ++i) {
		int x = a.v[i], y = a.v[i-1];
		a.pos[x] = i;
		a.cost += length*price[x]+i64(output[x])*outputPrice[x];
		length += output[x];
		a.gain += synergy[y][x];
		a.danger += risk[y][x];
	}
	a.score = log(max(1e-100,quality+a.gain))
			- double(a.cost)/budget-0.002*a.danger;
}

/** 按预算可行性及真实目标比较完整路径。 */
inline bool better(const Plan& a, const Plan& b) {
	if (a.cost <= budget)
		return b.cost > budget || a.score > b.score+1e-13;
	return b.cost > budget &&
		   (a.cost < b.cost ||
			(a.cost == b.cost && a.score > b.score+1e-13));
}

/** 对新的全局纪录独立检查排列、窗口及全部偏序边。 */
void remember(const Plan& a) {
	if (!better(a,champion)) return;
	for (int i = 1; i <= n; ++i) {
		int x = a.v[i];
		if (!x || a.pos[x] != i || earliest[x] > i || latest[x] < i)
			return;
	}
	for (auto [x,y] : edges)
		if (a.pos[x] >= a.pos[y]) return;
	champion = a;
	lastImprovement = generation;
}

/** 统计两条路径未共享的有向连接。 */
int distanceOf(const Plan& a, const Plan& b) {
	int d = 0;
	for (int i = 2; i <= n; ++i)
		d += b.pos[a.v[i-1]]+1 != b.pos[a.v[i]];
	return d;
}

/** 增量更新精英库的连接频率。 */
void countPlan(const Plan& a, int delta) {
	for (int i = 2; i <= n; ++i)
		support[a.v[i-1]][a.v[i]] += delta;
}

/** 相似路径直接竞争，保留不同的优质连接结构。 */
void admit(const Plan& a) {
	if (a.cost == INF) return;
	remember(a);
	if (champion.cost <= budget && a.cost > budget) return;
	int nearest = -1, minimum = n+1, worst = -1;
	for (int i = 0; i < poolSize; ++i) {
		int d = distanceOf(a,pool[i]);
		if (d < minimum) {
			minimum = d;
			nearest = i;
		}
		if (worst < 0 || better(pool[worst],pool[i])) worst = i;
	}
	int slot;
	if (nearest >= 0 && minimum <= max(2,n/22)) {
		if (!better(a,pool[nearest])) return;
		slot = nearest;
	} else if (poolSize < POP) {
		pool[poolSize++] = a;
		countPlan(a,1);
		return;
	} else {
		if (!better(a,pool[worst])) return;
		slot = worst;
	}
	countPlan(pool[slot],-1);
	pool[slot] = a;
	countPlan(a,1);
}

/** 保留少量精英并重新开放其他席位。 */
void compact(int keep) {
	for (int i = 0; i < poolSize; ++i) countPlan(pool[i],-1);
	sort(pool,pool+poolSize,[](const Plan& a,const Plan& b) {
		if ((a.cost <= budget) != (b.cost <= budget))
			return a.cost <= budget;
		if (a.cost > budget && a.cost != b.cost) return a.cost < b.cost;
		return a.score > b.score;
	});
	poolSize = min(poolSize,keep);
	while (poolSize && champion.cost <= budget &&
		   pool[poolSize-1].cost > budget) --poolSize;
	for (int i = 0; i < poolSize; ++i) countPlan(pool[i],1);
	admit(champion);
}

/** 混合冠军选择和随机规模锦标赛。 */
const Plan& parent() {
	if (!poolSize || pick(100) < 45) return champion;
	int k = pick(poolSize);
	for (int t = pick(5); t; --t) {
		int j = pick(poolSize);
		if (better(pool[j],pool[k])) k = j;
	}
	return pool[k];
}

/** 从精英库挑选连接互补的供体。 */
const Plan& partner(const Plan& a) {
	if (!poolSize) return champion;
	int k = pick(poolSize), d = distanceOf(a,pool[k]);
	for (int t = 0; t < 5; ++t) {
		int j = pick(poolSize), e = distanceOf(a,pool[j]);
		if (e > d && (pick(3) || better(pool[j],pool[k]))) {
			k = j;
			d = e;
		}
	}
	return pool[k];
}

/** 读取任务、矩阵、先后约束和位置窗。 */
void readInstance() {
	n = int(input.integer());
	initialLength = int(input.integer());
	budget = input.integer();
	for (int i = 1; i <= n; ++i) {
		quality += input.real();
		output[i] = int(input.integer());
		price[i] = int(input.integer());
		outputPrice[i] = int(input.integer());
		fingerprint[i] = (u64(random32())<<32)|random32();
	}
	for (int i = 1; i <= n; ++i)
		for (int j = 1; j <= n; ++j)
			synergy[i][j] = input.real();
	for (int i = 1; i <= n; ++i)
		for (int j = 1; j <= n; ++j)
			risk[i][j] = input.real();
	int count = int(input.integer());
	edges.reserve(count);
	while (count--) {
		int x = int(input.integer()), y = int(input.integer());
		pred[y].push_back(x);
		succ[x].push_back(y);
		edges.emplace_back(x,y);
	}
	for (int i = 1; i <= n; ++i) {
		earliest[i] = int(input.integer());
		latest[i] = int(input.integer());
	}
}

/** 用完整祖先和后代集合的紧排容量界收紧位置窗。 */
void tightenWindows() {
	int degree[N]{}, times[N];
	for (int i = 1; i <= n; ++i) {
		degree[i] = int(pred[i].size());
		if (!degree[i]) topo.push_back(i);
	}
	for (int k = 0; k < int(topo.size()); ++k) {
		int x = topo[k];
		for (int y : succ[x]) {
			ancestors[y] |= ancestors[x];
			ancestors[y].set(x);
			if (!--degree[y]) topo.push_back(y);
		}
	}
	for (int k = n-1; k >= 0; --k) {
		int x = topo[k];
		for (int y : succ[x]) {
			descendants[x] |= descendants[y];
			descendants[x].set(y);
		}
	}
	for (int x : topo) {
		int count = 0;
		for (int y = 1; y <= n; ++y)
			if (ancestors[x][y]) times[count++] = earliest[y];
		sort(times,times+count);
		int t = 1;
		for (int j = 0; j < count; ++j) t = max(t,times[j])+1;
		earliest[x] = max(earliest[x],t);
	}
	for (int k = n-1; k >= 0; --k) {
		int x = topo[k], count = 0;
		for (int y = 1; y <= n; ++y)
			if (descendants[x][y]) times[count++] = latest[y];
		sort(times,times+count);
		int t = n;
		for (int j = count-1; j >= 0; --j) t = min(t,times[j])-1;
		latest[x] = min(latest[x],t);
	}
}

/** 更新风险切线及行列机会价值，建立双向协作候选表。 */
void refresh(double target, bool rebuild) {
	scaleValue = max(1.0,target);
	double spread = 0;
	for (int i = 1; i <= n; ++i) {
		double best = NEG, sum = 0;
		int count = 0;
		for (int j = 1; j <= n; ++j) {
			double w = synergy[i][j]-0.002*scaleValue*risk[i][j];
			profit[i][j] = w;
			if (possible[i][j]) {
				best = max(best,w);
				sum += w;
				++count;
			}
		}
		if (count) spread += best-sum/count;
	}
	unit = clamp(spread/max(1,n),3.0,130.0);
	if (!rebuild) return;
	for (int d = 0; d < 2; ++d)
		fill(potential[d],potential[d]+n+1,0.0);
	for (int pass = 0; pass < 6; ++pass) {
		for (int d = 0; d < 2; ++d) {
			for (int i = 1; i <= n; ++i) {
				double best = NEG;
				for (int j = 1; j <= n; ++j) {
					int x = d ? j : i, y = d ? i : j;
					if (possible[x][y])
						best = max(best,profit[x][y]-potential[d][j]);
				}
				if (best > NEG/2)
					potential[d^1][i] =
						.5*(potential[d^1][i]+best);
			}
		}
	}
	pair<double,int> rank[N];
	for (int d = 0; d < 2; ++d) {
		for (int i = 1; i <= n; ++i) {
			int count = 0;
			for (int j = 1; j <= n; ++j) {
				int x = d ? j : i, y = d ? i : j;
				if (!possible[x][y]) continue;
				double w = profit[x][y]-.72*potential[d][j]
						 - unit*.29*abs(density[x]-density[y]);
				rank[count++] = {-w,j};
			}
			int amount = min(count,NEAR);
			partial_sort(rank,rank+amount,rank+count);
			neighborCount[d][i] = amount;
			for (int k = 0; k < amount; ++k)
				neighbor[d][i][k] = rank[k].second;
		}
	}
}

/** 对费用密度做带权保序投影，计算全部可交换任务对的损失。 */
void prepare() {
	tightenWindows();
	double sumO = 0, sumP = 0;
	for (int i = 1; i <= n; ++i) {
		sumO += output[i];
		sumP += price[i];
	}
	double ratio = sumP/max(1.0,sumO);
	pairCost = max(1.0,sumO*sumP/(double(n)*n));
	for (int i = 1; i <= n; ++i) {
		mass[i] = price[i]+ratio*output[i];
		density[i] = price[i]/mass[i];
	}

	vector<double> dual(edges.size());
	for (int pass = 0; pass < 64; ++pass) {
		double change = 0;
		for (int t = 0; t < int(edges.size()); ++t) {
			int k = pass&1 ? int(edges.size())-1-t : t;
			auto [u,v] = edges[k];
			double d = (density[v]-density[u])/
					   (1.0/mass[u]+1.0/mass[v]);
			d = max(-dual[k],d);
			dual[k] += d;
			density[u] += d/mass[u];
			density[v] -= d/mass[v];
			change = max(change,abs(d)/min(mass[u],mass[v]));
		}
		if (change < 1e-8) break;
	}

	for (int i = 1; i <= n; ++i) {
		for (int j = 1; j <= n; ++j) {
			if (i == j) continue;
			possible[i][j] = !ancestors[i][j] &&
				earliest[i]+1 <= latest[j] &&
				latest[i]+1 >= earliest[j] &&
				(!ancestors[j][i] ||
				 (descendants[i]&ancestors[j]).none());
			if (ancestors[i][j] || ancestors[j][i] ||
				latest[i] <= earliest[j] || latest[j] <= earliest[i])
				continue;
			double projected = max(0.0,density[j]-density[i])
							 * mass[i]*mass[j]/ratio;
			double raw = max(0.0,double(output[i])*price[j]
								-double(output[j])*price[i]);
			double value = .86*projected+.14*raw;
			loss[0][j][i] = loss[1][i][j] = value;
			totalLoss[0][i] += value;
			totalLoss[1][j] += value;
		}
	}
	refresh(quality+80.0*(n-1),true);
}

struct Prefix {
	int16_t v[N], degree[N], count[N];
	double regret[N], value;
	u64 signature;
};

struct Choice {
	double rank, value;
	u64 signature;
	int source, task;
};

Prefix beams[2][BEAM];
Choice buckets[BEAM*8], choices[BEAM*8];

/**
 * 双向束构造按已取集合与末项散列合并。
 * 最早饱和截止期保持剩余窗可匹配，选择任务时预付全部逆序损失。
 */
Plan construct(bool rev, int width, int mode, double multiplier,
			   const Plan* guide = nullptr) {
	int lo[N], hi[N];
	Prefix& root = beams[0][0];
	root.signature = 0;
	root.value = 0;
	fill(root.count,root.count+n+1,0);
	for (int x = 1; x <= n; ++x) {
		lo[x] = rev ? n+1-latest[x] : earliest[x];
		hi[x] = rev ? n+1-earliest[x] : latest[x];
		root.degree[x] = int16_t(rev ? succ[x].size() : pred[x].size());
		++root.count[hi[x]];
		root.regret[x] = totalLoss[rev][x];
	}
	double noise = mode == 0 ? 0 :
				   mode < 3 ? 2.4*uniform() : unit*.14*uniform();
	double urgent = mode < 3 ? .8 : unit*(.08+.34*uniform());
	double inherit = guide ? unit*(.14+.48*uniform()) : 0;
	double correction = .35+.60*uniform();
	double rate = multiplier*scaleValue/budget;
	int size = 1, slots = width == 1 ? 1 : width*8;

	for (int t = 1; t <= n; ++t) {
		if (width > 1 && !(t&15) && expired()) return Plan{};
		Prefix* from = beams[(t-1)&1];
		Prefix* to = beams[t&1];
		for (int i = 0; i < slots; ++i) buckets[i].rank = NEG;
		for (int k = 0; k < size; ++k) {
			const Prefix& s = from[k];
			int limit = t, count = 0;
			for (; limit <= n; ++limit) {
				count += s.count[limit];
				if (count >= limit-t+1) break;
			}
			int previous = t > 1 ? s.v[t-1] : 0;
			for (int x = 1; x <= n; ++x) {
				if (s.degree[x] || lo[x] > t || hi[x] > limit) continue;
				double priority = rev ? 1-density[x] : density[x];
				double value;
				if (mode < 2) {
					double raw = price[x]/mass[x];
					if (rev) raw = 1-raw;
					if (mode) priority = .55*priority+.45*raw;
					value = 100*priority;
				} else {
					value = s.value-rate*max(0.0,s.regret[x]);
					if (mode == 2) {
						value += .025*priority;
					} else {
						value += rev ? profit[x][previous]
									 : profit[previous][x];
						value -= correction*potential[rev][x];
						if (guide && previous &&
							guide->pos[x] == guide->pos[previous]+(rev?-1:1))
							value += inherit;
					}
				}
				double rank = value+urgent/sqrt(double(hi[x]-t+1))
							+ noise*uniform();
				u64 signature = s.signature^fingerprint[x];
				int h = 0;
				if (slots > 1) {
					u64 z = signature+fingerprint[x]*0x9e3779b97f4a7c15ULL;
					h = int((z^(z>>32))%unsigned(slots));
				}
				if (rank > buckets[h].rank)
					buckets[h] = {rank,value,signature,k,x};
			}
		}
		int cnt = 0;
		for (int i = 0; i < slots; ++i)
			if (buckets[i].rank > NEG/2) choices[cnt++] = buckets[i];
		if (!cnt) return Plan{};
		size = min(cnt,width);
		if (cnt > size)
			nth_element(choices,choices+size,choices+cnt,
				[](const Choice& a,const Choice& b) {
					return a.rank > b.rank;
				});

		for (int k = 0; k < size; ++k) {
			const Choice& c = choices[k];
			Prefix& s = to[k];
			s = from[c.source];
			int x = c.task;
			s.v[t] = int16_t(x);
			s.degree[x] = -1;
			--s.count[hi[x]];
			s.signature = c.signature;
			s.value = c.value;
			for (int y : (rev ? pred[x] : succ[x])) --s.degree[y];
			if (mode >= 2)
				for (int y = 1; y <= n; ++y)
					s.regret[y] -= loss[rev][x][y];
		}
	}
	Plan result;
	for (int k = 0; k < size; ++k) {
		Plan a;
		for (int t = 1; t <= n; ++t)
			a.v[rev ? n+1-t : t] = beams[n&1][k].v[t];
		evaluate(a);
		remember(a);
		if (better(a,result)) result = a;
	}
	return result;
}

struct Memory {
	int item[7]{}, size = 0, cursor = 0;

	/** 环形保存最近出现的互异协作对象。 */
	void insert(int x) {
		if (!x) return;
		for (int i = 0; i < size; ++i)
			if (item[i] == x) return;
		item[cursor] = x;
		cursor = (cursor+1)%7;
		size = min(7,size+1);
	}

	/** 从记录中抽取一个协作对象。 */
	int sample() const {
		return size ? item[pick(size)] : 0;
	}
};

Memory learned[2][N], coupled[N];
double toll[N][N];
int tollCount[N][N];
vector<pair<int,int>> taxed;
bool hunting;

/**
 * 学习同时改变位置的任务及争用同一头部的两个尾端。
 * 只有两个原始父本均未提供的连接计入逃离量。
 */
int learn(const Plan& old, const Plan& a, const Plan& b,
		  const Plan& child) {
	int novel = 0;
	for (int i = 2; i <= n; ++i) {
		int x = child.v[i-1], y = child.v[i];
		bool escape = a.pos[x]+1 != a.pos[y] &&
					  b.pos[x]+1 != b.pos[y];
		novel += escape;
		if (old.pos[x]+1 == old.pos[y]) continue;
		int z = old.v[old.pos[y]-1];
		if (z) {
			coupled[x].insert(z);
			coupled[z].insert(x);
		}
		int dx = child.pos[x]-old.pos[x];
		int dy = child.pos[y]-old.pos[y];
		if (dx*dy > 0) {
			coupled[x].insert(y);
			coupled[y].insert(x);
		}
		if (escape) {
			learned[0][x].insert(y);
			learned[1][y].insert(x);
		}
	}
	return novel;
}

/** 当前构造目标使用的连接权重。 */
inline double edgeValue(int x, int y) {
	return (hunting ? 0.0 : profit[x][y])-toll[x][y];
}

// 切口代表一条被释放的有向连接。
// 先在切口上生成交替连接链，再用两个自由切口补全。
// 补全模板只依赖切口相对次序，预编译后可重复使用。

struct Recipe {
	uint8_t x, y, order[6];
};

vector<Recipe> recipes[6][120];

/** 将互异切口的相对次序编码为阶乘进制编号。 */
inline int rankKey(const int* v, int count) {
	int key = 0;
	for (int i = 1; i < count; ++i) {
		int less = 0;
		for (int j = 0; j < i; ++j) less += v[j] < v[i];
		key = key*(i+1)+less;
	}
	return key;
}

/**
 * 枚举五至七个切口的交替回路及回路组合。
 * 从最左切口实际追踪路径，预先排除所有独立子环。
 */
void compileRecipes() {
	for (int f = 3; f <= 5; ++f) {
		int k = f+2, p[7];
		iota(p,p+k,0);
		do {
			if (p[f] > p[f+1]) continue;
			int key = rankKey(p,f);
			for (int kind = 0; kind < 5; ++kind) {
				if (kind < 2 && !(f&1)) continue;
				if (kind == 2 && (f&1)) continue;
				if (kind >= 3 && f == 3) continue;
				if (kind == 4 && f == 5) continue;
				int to[7]{};
				auto cycle = [&](int l,int r) {
					for (int i = l; i < r; ++i) to[p[i]] = p[i+1];
					to[p[r]] = p[l];
				};
				if (kind < 2) {
					cycle(0,k-1);
					if (kind) {
						to[p[f-1]] = p[f+1];
						to[p[f+1]] = p[f];
						to[p[f]] = p[0];
					}
				} else if (kind == 2) {
					cycle(0,f-1);
					cycle(f,f+1);
				} else if (f == 4) {
					cycle(0,2);
					cycle(3,5);
					if (kind == 4) {
						to[p[3]] = p[5];
						to[p[5]] = p[4];
						to[p[4]] = p[3];
					}
				} else {
					cycle(0,2);
					cycle(3,4);
					cycle(5,6);
				}

				Recipe r{};
				r.x = uint8_t(p[f]);
				r.y = uint8_t(p[f+1]);
				int at = 0, count = 0;
				unsigned seen = 0;
				while (count < k-1) {
					int h = to[at];
					if (h == k-1 || (seen&(1u<<h))) break;
					seen |= 1u<<h;
					r.order[count++] = uint8_t(h);
					at = h+1;
				}
				if (count == k-1 && to[at] == k-1)
					recipes[f][key].push_back(r);
			}
		} while (next_permutation(p,p+k));
	}
}

const Plan *source, *donor;
int cut[D], head[D], tail[D], owner[N], m;
i64 prefixO[N], prefixP[N], coordO[D], coordP[D];
double weakness[N], linkValue[D][D], attraction[D][D];
u64 prefixMask[D], dependency[D], following[D];
bool selected[N];

struct Block {
	u64 need, after;
	int left, right;
};

Block block[D][D];

/** 建立全序坐标及弱连接估计，兼顾风险、费用和供体分歧。 */
void preparePath(const Plan& a, const Plan& b) {
	source = &a;
	donor = &b;
	prefixO[0] = prefixP[0] = 0;
	double consensus = unit*(.025+.11*uniform())/max(1,poolSize);
	double diversity = unit*.15*uniform();
	weakness[0] = weakness[n] = 0;
	for (int i = 1; i <= n; ++i) {
		int x = a.v[i], y = a.v[i+1];
		prefixO[i] = prefixO[i-1]+output[x];
		prefixP[i] = prefixP[i-1]+price[x];
		if (i == n) continue;
		double gap = potential[1][x]+potential[0][y]-profit[x][y];
		double inversion = max(0.0,density[y]-density[x]);
		weakness[i] = (hunting ? 0.0 : gap)+toll[x][y]
					+ unit*(hunting ? 2.0 : .21)*inversion
					- consensus*support[x][y]
					+ (b.pos[x]+1 != b.pos[y] ? diversity : 0);
	}
}

/** 用小型锦标赛挑选损失较大的切口。 */
inline int weakCut(int l, int r, int draws) {
	int best = l+pick(r-l+1);
	while (--draws > 0) {
		int i = l+pick(r-l+1);
		if (weakness[i] > weakness[best]) best = i;
	}
	return best;
}

/** 精确计算单个任务移至指定切口的成对费用变化。 */
inline i64 movingCost(int x, int from, int target) {
	return (prefixO[target]-prefixO[from])*price[x]
		 - (prefixP[target]-prefixP[from])*output[x];
}

/** 两端均可承担迁移，按较便宜的一端估计协作代价。 */
inline double connectionCost(int p, int q) {
	int x = source->v[p], y = source->v[q+1];
	if (!x || !y) return 0;
	double rate = hunting ? unit/pairCost : pressure*scaleValue/budget;
	double first = rate*double(movingCost(x,p,q));
	double second = rate*double(movingCost(y,q+1,p));
	int tx = q+(p > q), ty = p+(p <= q);
	if (tx < earliest[x] || tx > latest[x]) first += unit*.68;
	if (ty < earliest[y] || ty > latest[y]) second += unit*.68;
	return clamp(min(first,second),-unit,unit*1.8);
}

/** 综合新连接、历史共同迁移、供体和费用选择相关切口。 */
int companion(int p) {
	int d = pick(2);
	if (!p) d = 1;
	if (p == n) d = 0;
	int x = source->v[p+d], kind = pick(100);
	if (kind < 15) {
		int y = donor->v[donor->pos[x]+(d?-1:1)];
		if (y) return source->pos[y]-(d?0:1);
	}
	if (kind < 32) {
		int y = coupled[x].sample();
		if (y) return source->pos[y]-pick(2);
	}
	if (kind < 48) {
		int y = learned[d][x].sample();
		if (y) return source->pos[y]-(d?0:1);
	}
	int count = neighborCount[d][x];
	if (!count) return pick(n+1);
	int result = p;
	double best = NEG;
	int trials = 3+pick(6);
	for (int t = 0; t < trials; ++t) {
		int k = pick(count);
		if (pick(2)) k = min(k,pick(count));
		int y = neighbor[d][x][k];
		int q = source->pos[y]-(d?0:1);
		if (q == p) continue;
		int a = d ? q : p, b = d ? p : q;
		int u = source->v[a], v = source->v[b+1];
		double score = edgeValue(u,v)+.34*weakness[q]
					 - .55*connectionCost(a,b)+unit*.20*uniform();
		if (!hunting) score -= .68*potential[d][y];
		if (score > best) {
			best = score;
			result = q;
		}
	}
	return result == p ? pick(n+1) : result;
}

/**
 * 从弱连接生长切口集合，释放共同迁移者及阻塞其迁移的依赖任务。
 * 连续区域与远端协作区域共享同一张全路径构造图。
 */
void chooseCuts(int style, int focus) {
	int target;
	if (style == 0) target = 15+pick(10);
	else if (style == 1) target = 22+pick(13);
	else if (style == 2) target = 17+pick(13);
	else if (style == 3) target = 24+pick(15);
	else target = 39+pick(22);
	target = min(target,n+1);
	fill(selected,selected+n+1,false);
	int list[D], count = 0;
	auto add = [&](int p) {
		if (p >= 0 && p <= n && !selected[p] && count < target) {
			selected[p] = true;
			list[count++] = p;
		}
	};
	add(0);
	add(n);
	if (focus < 0 || focus > n) focus = weakCut(1,n-1,5);
	add(focus);

	if (target == n+1) {
		for (int i = 0; i <= n; ++i) add(i);
	} else if (style == 2 || style == 3) {
		int regions = style == 2 ? 1 : 2+pick(3);
		int length = max(3,(target-3)/regions);
		for (int z = 0; z < regions; ++z) {
			int center = z ? companion(focus) : focus;
			int start = clamp(center-pick(length),0,n-length+1);
			for (int i = 0; i < length; ++i) add(start+i);
		}
	}

	for (int t = 0; count < target && t < 5*target; ++t) {
		int p = t == 0 ? focus : pick(100) < 48
			  ? list[pick(count)] : weakCut(0,n,1+pick(5));
		int q = pick(7) ? companion(p) : pick(n+1);
		add(p);
		add(q);
		if (pick(100) < 63) {
			int d = pick(2) ? 1 : -1;
			add(p+d);
			add(q+(pick(2)?d:-d));
			if (!pick(4)) {
				add(p-d);
				add(q-d);
			}
		}
		if (p != q && !pick(3)) {
			int i = min(p,q), j = max(p,q);
			int x = source->v[j];
			if (!pred[x].empty()) {
				int y = pred[x][pick(int(pred[x].size()))];
				if (source->pos[y] > i) {
					add(source->pos[y]-1);
					add(source->pos[y]);
				}
			}
			x = source->v[i+1];
			if (!succ[x].empty()) {
				int y = succ[x][pick(int(succ[x].size()))];
				if (source->pos[y] <= j) {
					add(source->pos[y]-1);
					add(source->pos[y]);
				}
			}
		}
	}
	if (count < target) {
		int start = pick(n+1);
		for (int i = 0; i <= n && count < target; ++i)
			add((start+i)%(n+1));
	}
	m = -1;
	for (int i = 0; i <= n; ++i)
		if (selected[i]) cut[++m] = i;
}

/**
 * 用位集合表示整段的外部前驱、后继和双向平移余量。
 * 任意非连续执行集合均可用一次位运算检查片段依赖。
 */
void prepareBlocks() {
	for (int i = 0; i <= m; ++i) {
		tail[i] = source->v[cut[i]];
		head[i] = source->v[cut[i]+1];
		coordO[i] = prefixO[cut[i]];
		coordP[i] = prefixP[cut[i]];
		prefixMask[i] = (u64(1)<<i)-1;
		dependency[i] = following[i] = 0;
		if (i == m) continue;
		int left = n, right = n;
		for (int t = cut[i]+1; t <= cut[i+1]; ++t) {
			int x = source->v[t];
			owner[x] = i;
			left = min(left,t-earliest[x]);
			right = min(right,latest[x]-t);
		}
		block[i][i+1] = {0,0,left,right};
	}
	for (auto [x,y] : edges) {
		int a = owner[x], b = owner[y];
		if (a == b) continue;
		dependency[b] |= u64(1)<<a;
		following[a] |= u64(1)<<b;
	}
	for (int i = 0; i < m; ++i) {
		u64 need = 0, after = 0;
		int l = n, r = n;
		for (int j = i+1; j <= m; ++j) {
			need |= dependency[j-1];
			after |= following[j-1];
			l = min(l,block[j-1][j].left);
			r = min(r,block[j-1][j].right);
			block[i][j] = {need&prefixMask[i],
						   after&~prefixMask[j],l,r};
		}
	}
	for (int i = 0; i <= m; ++i) {
		for (int j = 0; j <= m; ++j) {
			int x = tail[i], y = head[j];
			double w = edgeValue(x,y);
			linkValue[i][j] = w-edgeValue(tail[j],y);
			if (i == j || (x && y && !possible[x][y])) {
				attraction[i][j] = NEG;
				continue;
			}
			double utility = w+.34*(weakness[cut[i]]+weakness[cut[j]]);
			if (!hunting)
				utility -= .76*(potential[1][x]+potential[0][y]);
			utility -= .37*connectionCost(cut[i],cut[j]);
			if (x && y && donor->pos[x]+1 == donor->pos[y])
				utility += unit*.12;
			attraction[i][j] = utility;
		}
	}
}

struct Order {
	uint8_t size, l[6], r[6];
};

struct Arc {
	double gain;
	i64 delta;
	int next;
	uint8_t end, first, last;
	Order order;
};

Arc arcs[MAX_ARCS];
int firstArc[D], arcCount;

struct Trace {
	uint8_t begin, previous;
	Order order;
};

Trace trace[D][D];
double record[D][D], incoming[D];
int previousTail[D];

/**
 * 实例化回路模板，按实际执行集合检查窗口和依赖。
 * 累计输出与片段单价的乘积精确覆盖所有跨段费用。
 */
inline void emit(const int* z, int k, const Recipe& recipe) {
	if (arcCount >= MAX_ARCS) return;
	int begin = z[0], end = z[k-1];
	int time = cut[begin], previous = -1;
	i64 out = coordO[begin], delta = 0;
	double gain = 0;
	u64 used = prefixMask[begin];
	Order order{};
	order.size = uint8_t(k-1);
	for (int t = 0; t < k-1; ++t) {
		int h = recipe.order[t];
		int l = z[h], r = z[h+1];
		const Block& b = block[l][r];
		int shift = time-cut[l];
		if (shift < -b.left || shift > b.right || (b.need&~used))
			return;
		if (previous >= 0) gain += linkValue[previous][l];
		delta += (out-coordO[l])*(coordP[r]-coordP[l]);
		out += coordO[r]-coordO[l];
		time += cut[r]-cut[l];
		used |= prefixMask[r]^prefixMask[l];
		order.l[t] = uint8_t(l);
		order.r[t] = uint8_t(r);
		previous = r;
	}
	Arc& a = arcs[arcCount];
	a.gain = gain;
	a.delta = delta;
	a.next = firstArc[begin];
	a.end = uint8_t(end);
	a.first = order.l[0];
	a.last = uint8_t(previous);
	a.order = order;
	firstArc[begin] = arcCount++;
}

/**
 * 已指定的交替连接链固定若干切口。
 * 两个自由端点遍历其各自的合法排名区间，完成跨区域重接。
 */
void completeChain(const int* chain, int f) {
	int fixed[5], z[7];
	copy_n(chain,f,fixed);
	sort(fixed,fixed+f);
	const auto& table = recipes[f][rankKey(chain,f)];
	for (const Recipe& r : table) {
		int a = r.x, b = r.y;
		int lx = a ? fixed[a-1]+1 : 0;
		int rx = a < f ? fixed[a]-1 : m;
		int ly = b > 1 ? fixed[b-2]+1 : 0;
		int ry = b-1 < f ? fixed[b-1]-1 : m;
		if (lx > rx || ly > ry) continue;
		int j = 0;
		for (int i = 0; i < f+2; ++i)
			if (i != a && i != b) z[i] = fixed[j++];
		for (int x = lx; x <= rx; ++x) {
			z[a] = x;
			for (int y = max(ly,x+1); y <= ry; ++y) {
				z[b] = y;
				emit(z,f+2,r);
			}
		}
		if (arcCount >= MAX_ARCS) return;
	}
}

/** 沿高价值的替代连接生长交替链，允许双向扩展。 */
int extendChain(int tip, bool reverse, u64 used) {
	int result = -1;
	double best = NEG;
	int trials = 5+pick(9);
	if (!pick(4)) trials = m+1;
	for (int t = 0; t < trials; ++t) {
		int j = trials == m+1 ? t : pick(m+1);
		if ((used>>j)&1) continue;
		double value = reverse ? attraction[j][tip]
							   : attraction[tip][j];
		if (value < NEG/2) continue;
		value += unit*(.07+.20*uniform())*uniform();
		if (value > best) {
			best = value;
			result = j;
		}
	}
	if (result < 0) {
		int start = pick(m+1);
		for (int t = 0; t <= m; ++t) {
			int j = (start+t)%(m+1);
			if (!((used>>j)&1)) return j;
		}
	}
	return result;
}

/**
 * 联合生成五、六、七切口构造边。
 * 停滞时增加长回路占比，已有新连接时扩大不同起点的覆盖。
 */
void buildCircuits(int focus, int novelty, int style) {
	fill(firstArc,firstArc+m+1,-1);
	arcCount = 0;
	if (m < 5) return;
	int pivot = -1;
	for (int i = 0; i <= m; ++i)
		if (cut[i] == focus) pivot = i;
	int rounds = m <= 22 ? 16+pick(17) :
				 m <= 35 ? 10+pick(12) : 5+pick(7);
	if (style == 2 || !novelty) rounds += 4;
	for (int t = 0; t < rounds; ++t) {
		if (arcCount >= MAX_ARCS || (!(t&7) && expired())) return;
		int p = pivot;
		if (p < 0 || (t && pick(100) < 67)) {
			p = pick(m+1);
			for (int j = 0; j < 3; ++j) {
				int q = pick(m+1);
				if (weakness[cut[q]] > weakness[cut[p]]) p = q;
			}
		}
		int choice = pick(100);
		int f = choice < (novelty ? 56 : 43) ? 3 :
				choice < 82 ? 4 : 5;
		f = min(f,m-1);
		int chain[5]{p};
		u64 used = u64(1)<<p;
		bool reverse = pick(2);
		for (int j = 1; j < f; ++j) {
			int q;
			if (j == 3 && f >= 4 && !pick(3)) {
				q = pick(m+1);
				while ((used>>q)&1) q = (q+1)%(m+1);
			} else {
				q = extendChain(chain[j-1],reverse,used);
			}
			if (q < 0) return;
			chain[j] = q;
			used |= u64(1)<<q;
		}
		if (reverse) std::reverse(chain,chain+f);
		completeChain(chain,f);
	}
}

/** 用两个区间的输出和单价向量计算费用叉积。 */
inline i64 cross(int a, int b, int c, int d) {
	return (coordO[b]-coordO[a])*(coordP[d]-coordP[c])
		 - (coordP[b]-coordP[a])*(coordO[d]-coordO[c]);
}

/** 在相同覆盖前缀及实际尾端间保留最优路径。 */
inline void relax(int begin, int end, int last, int previous,
				  double value, const Order& order) {
	if (value > record[end][last]+1e-10) {
		record[end][last] = value;
		trace[end][last] = {uint8_t(begin),uint8_t(previous),order};
	}
}

/** 合并不同尾端，并为每个可能的下一片段计算最佳入口。 */
inline void connect(int i) {
	for (int j = i; j <= m; ++j) {
		incoming[j] = NEG;
		previousTail[j] = i;
	}
	for (int u = 0; u <= i; ++u) {
		double base = record[i][u];
		if (base < NEG/2) continue;
		const double* row = linkValue[u];
		for (int j = i; j <= m; ++j) {
			double value = base+row[j];
			if (value > incoming[j]) {
				incoming[j] = value;
				previousTail[j] = u;
			}
		}
	}
}

/**
 * 同时生成两段旋转和三段逆序。
 * 后继位集合给出最远右界，三个片段分别执行精确平移检查。
 */
void basicArcs(int i, int limit, double rate) {
	for (int j = i+1; j < m; ++j) {
		const Block& a = block[i][j];
		int last = a.after ? int(countr_zero(a.after)) : m;
		int cap = cut[j]+a.right;
		int length = cut[j]-cut[i];
		int bound = j-i > limit ? min(last,j+limit) : last;
		for (int k = j+1; k <= bound && cut[k] <= cap; ++k) {
			const Block& b = block[j][k];
			if (b.left >= length) {
				double value = incoming[j]+linkValue[k][i]
							 - rate*double(cross(j,k,i,j));
				if (value > record[k][j]+1e-10) {
					Order order{};
					order.size = 2;
					order.l[0] = uint8_t(j);
					order.r[0] = uint8_t(k);
					order.l[1] = uint8_t(i);
					order.r[1] = uint8_t(j);
					relax(i,k,j,previousTail[j],value,order);
				}
			}
			if (j-i > limit || k >= last || cut[k+1] > cap) continue;
			int lo = length-b.left, hi = length+b.right;
			double base = incoming[k]+linkValue[k][i];
			int finish = min(last,k+limit);
			for (int l = k+1; l <= finish && cut[l] <= cap; ++l) {
				int len = cut[l]-cut[k];
				const Block& c = block[k][l];
				if (len > hi || c.left < cut[k]-cut[i] ||
					(c.need&~prefixMask[i])) break;
				if (len < lo) continue;
				double value = base+linkValue[l][j]
							 - rate*double(cross(j,l,i,k));
				if (value > record[l][j]+1e-10) {
					Order order{};
					order.size = 3;
					order.l[0] = uint8_t(k);
					order.r[0] = uint8_t(l);
					order.l[1] = uint8_t(j);
					order.r[1] = uint8_t(k);
					order.l[2] = uint8_t(i);
					order.r[2] = uint8_t(j);
					relax(i,l,j,previousTail[k],value,order);
				}
			}
		}
	}
}

/**
 * 在整张构造图上求最优路径。
 * 暴露尾端允许相邻回路共享连接决策，无需保留固定隔离任务。
 */
bool decode(double rate, int limit, Plan& result) {
	for (int i = 0; i <= m; ++i)
		fill(record[i],record[i]+i+1,NEG);
	record[0][0] = 0;

	for (int i = 0; i < m; ++i) {
		if (!(i&15) && expired()) return false;
		connect(i);
		Order identity{};
		identity.size = 1;
		identity.l[0] = uint8_t(i);
		identity.r[0] = uint8_t(i+1);
		relax(i,i+1,i+1,previousTail[i],incoming[i],identity);
		basicArcs(i,limit,rate);
		for (int id = firstArc[i]; id >= 0; id = arcs[id].next) {
			const Arc& a = arcs[id];
			double value = incoming[a.first]+a.gain-rate*double(a.delta);
			relax(i,a.end,a.last,previousTail[a.first],value,a.order);
		}
	}
	connect(m);
	if (incoming[m] < NEG/2) return false;
	int end = m, last = previousTail[m];
	while (end) {
		const Trace& z = trace[end][last];
		int begin = z.begin;
		if (begin >= end) return false;
		int write = cut[begin]+1;
		for (int j = 0; j < z.order.size; ++j) {
			int l = z.order.l[j], r = z.order.r[j];
			for (int t = cut[l]+1; t <= cut[r]; ++t)
				result.v[write++] = source->v[t];
		}
		if (write != cut[end]+1) return false;
		end = begin;
		last = z.previous;
	}
	evaluate(result);
	return true;
}

// 全跨度辅助构造图补充压缩切口未覆盖的远距离小片段。
// 每个位置可作为起点或终点，动态规划联合选择多组片段。

int path[N], position[N], leftSlack[N], rightSlack[N];
int upper[N], lower[N], stopAt[N], packetA, packetB;
i64 packetO[N], packetP[N];
bool backwards;

/** 统一反向费用坐标，并预计算两个远端片段的精确迁移界。 */
void preparePackets() {
	backwards = pick(2);
	int cap = max(2,min(25,n/5));
	int mode = pick(100);
	packetA = mode < 54 ? 1 : 1+pick(cap);
	packetB = mode < 29 || (mode >= 54 && mode < 76)
			? 0 : mode < 87 ? packetA : 1+pick(cap);
	int a = packetA, b = packetB;
	path[0] = path[n+1] = 0;
	packetO[0] = packetP[0] = 0;
	for (int i = 1; i <= n; ++i) {
		int x = path[i] = source->v[backwards ? n+1-i : i];
		position[x] = i;
		leftSlack[i] = i-(backwards ? n+1-latest[x] : earliest[x]);
		rightSlack[i] = (backwards ? n+1-earliest[x] : latest[x])-i;
		packetO[i] = packetO[i-1]+(backwards ? price[x] : output[x]);
		packetP[i] = packetP[i-1]+(backwards ? output[x] : price[x]);
	}
	for (int i = 0; i <= n; ++i) {
		upper[i] = n;
		lower[i] = 0;
		if (i+a <= n) {
			for (int k = i+1; k <= i+a; ++k) {
				int x = path[k];
				upper[i] = min(upper[i],i+a+rightSlack[k]);
				for (int y : (backwards ? pred[x] : succ[x]))
					if (position[y] > i+a)
						upper[i] = min(upper[i],position[y]-1);
			}
		}
		if (i+b <= n) {
			for (int k = i+1; k <= i+b; ++k) {
				int x = path[k];
				lower[i] = max(lower[i],i-leftSlack[k]);
				for (int y : (backwards ? succ[x] : pred[x]))
					if (position[y] <= i)
						lower[i] = max(lower[i],position[y]);
			}
		}
	}
	stopAt[n] = n;
	for (int i = n-1; i >= 0; --i) {
		int shift = b-a;
		stopAt[i] = shift < -leftSlack[i+1] ||
					shift > rightSlack[i+1] ? i : stopAt[i+1];
	}
}

/** 返回统一构造方向下的连接价值。 */
inline double packetEdge(int x, int y) {
	return backwards ? edgeValue(y,x) : edgeValue(x,y);
}

/** 以位置区间为边，在全跨度图上求最优片段组合。 */
bool decodePackets(double rate, Plan& result) {
	int a = packetA, b = packetB;
	double dp[N];
	int from[N];
	fill(dp,dp+n+2,NEG);
	dp[0] = 0;
	for (int i = 0; i <= n; ++i) {
		if (dp[i] > dp[i+1]) {
			dp[i+1] = dp[i];
			from[i+1] = i;
		}
		int mid = i+a;
		if (mid >= n) continue;
		int limit = min({n-b,upper[i]-b,stopAt[mid]});
		if (limit <= mid) continue;
		double base = dp[i]-packetEdge(path[i],path[i+1])
						   -packetEdge(path[mid],path[mid+1]);
		if (!b) base += packetEdge(path[i],path[mid+1]);
		for (int j = mid+1; j <= limit; ++j) {
			if (lower[j] > i) continue;
			int end = j+b;
			double value = base+packetEdge(path[j],path[i+1])
							   +packetEdge(path[mid],path[end+1])
							   -packetEdge(path[j],path[j+1]);
			if (b) {
				value += packetEdge(path[i],path[j+1])
					   + packetEdge(path[end],path[mid+1])
					   - packetEdge(path[end],path[end+1]);
			}
			i64 delta = (packetO[end]-packetO[mid])*
						(packetP[j]-packetP[i])
					  - (packetP[end]-packetP[mid])*
						(packetO[j]-packetO[i]);
			value -= rate*double(delta);
			if (value > dp[end+1]+1e-10) {
				dp[end+1] = value;
				from[end+1] = i;
			}
		}
	}
	int assembled[N];
	copy_n(path+1,n,assembled+1);
	for (int k = n+1; k > 0;) {
		int i = from[k];
		if (i+1 != k) {
			int end = k-1, j = end-b, write = i+1;
			for (int t = j+1; t <= end; ++t) assembled[write++] = path[t];
			for (int t = i+a+1; t <= j; ++t) assembled[write++] = path[t];
			for (int t = i+1; t <= i+a; ++t) assembled[write++] = path[t];
		}
		k = i;
	}
	for (int i = 1; i <= n; ++i)
		result.v[backwards ? n+1-i : i] = assembled[i];
	evaluate(result);
	return true;
}

/** 计算包含临时连接价格的完整线性收益。 */
double linearGain(const Plan& a) {
	double value = 0;
	for (int i = 2; i <= n; ++i)
		value += edgeValue(a.v[i-1],a.v[i]);
	return value;
}

/**
 * 在相同的构造图中利用费用收益割线更新预算影子价格。
 * 复用已编译回路的整数费用差，保留不同斜率的真实最佳结果。
 */
bool assemble(const Plan& a, const Plan& b, int style, int focus,
			  int novelty, bool cheap, Plan& child) {
	preparePath(a,b);
	bool packets = style == 5;
	int limit = 0;
	if (packets) {
		preparePackets();
	} else {
		chooseCuts(style,focus);
		prepareBlocks();
		buildCircuits(focus,novelty,style);
		limit = m <= 30 ? m : m <= 40 ? 4+pick(8) : 2+pick(5);
		if (expired()) return false;
	}
	auto solve = [&](double rate,Plan& result) {
		return packets ? decodePackets(rate,result)
					   : decode(rate,limit,result);
	};

	double multiplier = pressure;
	if (a.cost > budget) multiplier = max(2.0,pressure*2);
	double rate = cheap ? (hunting ? unit/pairCost : 1.0)
						: multiplier*scaleValue/budget;
	if (!solve(rate,child)) return false;
	remember(child);
	if (cheap) return true;

	if (a.cost <= budget) {
		if (child.cost > budget)
			pressure = min(1e7,pressure*1.095+.025);
		else if (child.cost < .996*budget)
			pressure = max(1.0,pressure*.968);
		else
			pressure = max(1.0,pressure*.997);
	}
	if (child.cost <= budget || a.cost > budget) return true;

	double original = linearGain(a);
	Plan expensive = child;
	for (int pass = 0; pass < 3 && !expired(); ++pass) {
		double slope = (linearGain(expensive)-original)*budget/
					   (scaleValue*max(1.0,double(expensive.cost-a.cost)));
		multiplier = min(1e10,max(multiplier*1.25,slope*1.008));
		Plan other;
		if (!solve(multiplier*scaleValue/budget,other)) break;
		remember(other);
		if (better(other,child)) child = other;
		if (other.cost <= budget) break;
		expensive = other;
	}
	if (child.cost > budget && !expired()) {
		Plan other;
		if (solve(1e8,other)) {
			remember(other);
			if (better(other,child)) child = other;
		}
	}
	return true;
}

// 双排名图以两个已执行前缀的并集为状态。
// 同一并集唯一确定执行位置和累计输出，保留两个可能的后缀首项。

struct CrossCell {
	unsigned stamp;
	int next[2];
	double value[2];
};

CrossCell grid[N*N];
unsigned version;
const Plan *leftParent, *rightParent;
bool reverseCross, interrupted, crossCost;
double crossRate;
int visits;

/** 取得父路径在指定方向的第 i 项。 */
inline int taskAt(const Plan& a, int i) {
	return a.v[reverseCross ? n+1-i : i];
}

/** 取得任务在指定方向的父路径排名。 */
inline int rankOf(const Plan& a, int x) {
	return reverseCross ? n+1-a.pos[x] : a.pos[x];
}

/** 交叉构造始终使用未折价的真实连接切线。 */
inline double crossReward(int x, int y) {
	if (crossCost) return 0;
	return reverseCross ? profit[y][x] : profit[x][y];
}

/** 递归求解两个拓扑排名的未取后缀交集。 */
void solveCross(int id, int t, int out) {
	CrossCell& cell = grid[id];
	if (cell.stamp == version || interrupted) return;
	cell.stamp = version;
	cell.value[0] = cell.value[1] = NEG;
	if (!(++visits&4095) && expired()) {
		interrupted = true;
		return;
	}
	int i = id/N, j = id%N;
	int x = taskAt(*leftParent,i), y = taskAt(*rightParent,j);
	int positionNow = reverseCross ? n+1-t : t;
	if (reverseCross ? min(positionNow-earliest[x],
						   positionNow-earliest[y]) < 0
					 : max(positionNow-latest[x],
						   positionNow-latest[y]) > 0) return;

	for (int d = 0; d < 2; ++d) {
		if (d && x == y) break;
		int z = d ? y : x;
		if (positionNow < earliest[z] || positionNow > latest[z]) continue;
		int next = -1;
		double best = 0;
		if (t < n) {
			int a = i+(x == z), b = j+(y == z);
			while (a <= n &&
				   rankOf(*rightParent,taskAt(*leftParent,a)) < b) ++a;
			while (b <= n &&
				   rankOf(*leftParent,taskAt(*rightParent,b)) < a) ++b;
			if (a > n || b > n) continue;
			next = a*N+b;
			solveCross(next,t+1,out+(reverseCross ? price[z] : output[z]));
			if (interrupted) return;
			const CrossCell& child = grid[next];
			int u = taskAt(*leftParent,a), v = taskAt(*rightParent,b);
			best = max(child.value[0]+crossReward(z,u),
					   child.value[1]+crossReward(z,v));
			if (best < NEG/2) continue;
		}
		cell.value[d] = best-crossRate*double(out)*
							(reverseCross ? output[z] : price[z]);
		cell.next[d] = next;
	}
}

/** 从最优后缀标签恢复双亲联合构造的完整执行顺序。 */
bool combine(const Plan& a, const Plan& b, bool cheap, Plan& result) {
	leftParent = &a;
	rightParent = &b;
	reverseCross = pick(2);
	crossCost = cheap;
	crossRate = cheap ? 1.0 : pressure*scaleValue/budget;
	++version;
	interrupted = false;
	visits = 0;
	solveCross(N+1,1,0);
	if (interrupted) return false;
	int id = N+1, previous = 0;
	for (int t = 1; t <= n; ++t) {
		if (id < 0) return false;
		const CrossCell& c = grid[id];
		int x = taskAt(a,id/N), y = taskAt(b,id%N);
		double v0 = c.value[0]+crossReward(previous,x);
		double v1 = c.value[1]+crossReward(previous,y);
		if (max(v0,v1) < NEG/2) return false;
		int d = v1 > v0;
		previous = d ? y : x;
		result.v[reverseCross ? n+1-t : t] = previous;
		id = c.next[d];
	}
	evaluate(result);
	remember(result);
	return true;
}

/**
 * 对反复继承且机会损失较大的连接设置临时价格。
 * 费用密度逆序提供另一种释放信号，推动协作任务共同迁移。
 */
int charge(const Plan& a, double strength, int focus) {
	int l = 1, r = n-1;
	if (focus > 0 && focus < n && pick(2)) {
		int radius = 4+pick(max(2,n/8));
		l = max(1,focus-radius);
		r = min(n-1,focus+radius);
	}
	double best = NEG;
	int chosen = l;
	int draws = 3+pick(8);
	for (int k = 0; k < draws; ++k) {
		int i = l+pick(r-l+1);
		int x = a.v[i], y = a.v[i+1];
		double gap = potential[1][x]+potential[0][y]-profit[x][y];
		double inversion = max(0.0,density[y]-density[x]);
		double value = ((hunting ? 0.0 : gap)
					  + unit*(.12+.34*uniform()
					  + (hunting ? 2.2 : .30)*inversion
					  + .16*support[x][y]/max(1,poolSize)))
					  /(1+.94*tollCount[x][y]);
		if (earliest[x] == latest[x] && earliest[y] == latest[y])
			value -= unit;
		if (value > best) {
			best = value;
			chosen = i;
		}
	}
	int x = a.v[chosen], y = a.v[chosen+1];
	if (!tollCount[x][y]) taxed.emplace_back(x,y);
	++tollCount[x][y];
	toll[x][y] += unit*strength*(.76+.52*uniform());
	return chosen;
}

/** 清除本代价格，保留跨代协作记忆。 */
void clearCharges() {
	for (auto [x,y] : taxed) {
		toll[x][y] = 0;
		tollCount[x][y] = 0;
	}
	taxed.clear();
}

struct Feedback {
	double success = .25, escape = .2;
};

Feedback feedback[6];

/** 以新增连接与真实改进的滑动统计分配构造图类型。 */
int chooseStyle(int novel, int step, bool cheap) {
	if (!step && !pick(3)) return 5;
	if (cheap && pick(100) < 30) return 5;
	static constexpr double base[] = {22,17,18,16,10,17};
	double w[6], total = 0;
	for (int i = 0; i < 6; ++i) {
		w[i] = base[i]*(.56+1.35*feedback[i].success
					   +.60*feedback[i].escape);
		if (novel < 2 && (i == 2 || i == 3)) w[i] *= 1.32;
		if (n > 270 && i == 5) w[i] *= .84;
		total += w[i];
	}
	double r = total*uniform();
	for (int i = 0; i < 6; ++i)
		if ((r -= w[i]) <= 0) return i;
	return 5;
}

/** 通过双向费用构造和不同费用权重的收益束建立首代精英。 */
void initialize() {
	for (int k = 0; k < 6; ++k) {
		if (k && expired()) break;
		admit(construct(k&1,1,k/2,1));
	}
	if (champion.cost > budget) {
		for (int k = 0; k < 4 && !expired(); ++k) {
			admit(construct(k&1,n > 300 ? 10 : 22,2,1+k));
			if (champion.cost <= budget) break;
		}
	}
	for (int k = 0; k < 8 && !expired(); ++k) {
		constexpr double factors[] = {.22,.55,1.0,1.65};
		int w = k < 2 ? 1 : n > 350 ? 8 : n > 180 ? 15 : BEAM;
		admit(construct(k&1,w,3,factors[k/2]));
	}
	compact(POP);
	if (champion.cost <= budget) refresh(quality+champion.gain,true);
}

/**
 * 每代联合解码完整路径图，并以双亲外的新连接量控制下一次切分。
 * 临时价格产生结构分歧，精英竞争始终依据真实非线性目标。
 * 所有路径均由确定性的图优化产生，无温度或概率接受过程。
 */
void search() {
	bool feasible = champion.cost <= budget;
	int stale = 0;
	taxed.reserve(3*n);
	while (!expired()) {
		++generation;
		hunting = champion.cost > budget;
		if (!hunting) {
			double target = quality+champion.gain;
			if (abs(target-scaleValue) > max(1.0,.003*scaleValue))
				refresh(target,abs(target-scaleValue) > .026*scaleValue);
		}

		Plan a = parent();
		if (!hunting && a.cost > budget) a = champion;
		Plan b = partner(a);
		if (!hunting && b.cost > budget) b = champion;
		Plan current = a, best = a;
		int novel = 0;
		bool fresh = pick(100) < (hunting ? 19 : 4);

		if (fresh) {
			int w = pick(5) ? 1 : n > 300 ? 5 : 12;
			int mode = hunting ? (w > 1 ? 2 : pick(3)) : 3;
			Plan seed = construct(pick(2),w,mode,
							pressure*(.25+1.55*uniform()),
							pick(4) ? &a : nullptr);
			if (seed.cost != INF) {
				current = seed;
				if (better(seed,best)) best = seed;
			}
		} else if (poolSize > 1 && distanceOf(a,b) > 1 &&
				   pick(100) < 76) {
			Plan child;
			if (combine(a,b,hunting,child) &&
				(hunting || child.cost <= budget)) {
				novel = learn(a,a,b,child);
				current = child;
				if (better(child,best)) best = child;
			}
		}

		int rounds = hunting ? 11+pick(19) :
					 21+pick(max(16,min(135,n/2+12)));
		if (!hunting && stale > 12) rounds += min(80,n/3+5);
		double strength = hunting ? .10+.28*uniform() :
									 .14+.25*uniform();
		int focus = -1, unchanged = 0, noBest = 0;
		int warmup = fresh ? 4 : 2+pick(4);
		int chargedEdges = 0;
		int cap = max(9,n*(3+pick(6))/10);

		for (int step = 0; step < rounds && !expired(); ++step) {
			if (hunting && champion.cost <= budget) break;
			bool cheap = hunting || (current.cost > budget && step >= 2);
			if (step >= warmup && (unchanged || !pick(3)) &&
				(!cheap || hunting)) {
				int amount = 1+(unchanged >= 2)+(novel == 0 && !pick(3));
				if (hunting) amount = min(2,amount);
				for (int j = 0; j < amount; ++j) {
					focus = charge(current,strength,focus);
					++chargedEdges;
				}
			}
			int style = chooseStyle(novel,step,cheap);
			if (unchanged >= 4 && !pick(3)) style = 5;
			Plan child;
			if (!assemble(current,b,style,focus,novel,cheap,child))
				continue;

			bool improved = better(child,current);
			if (better(child,best)) {
				best = child;
				noBest = 0;
			} else {
				++noBest;
			}
			int changed = distanceOf(current,child);
			int escaped = 0;
			if (changed && (cheap || child.cost <= budget ||
							current.cost > budget)) {
				escaped = learn(current,a,b,child);
				novel = escaped;
				unchanged = 0;
				if (hunting) {
					if (improved || !taxed.empty() ||
						child.cost == current.cost)
						current = child;
				} else {
					current = child;
				}
				if (pick(3)) focus = -1;
			} else {
				++unchanged;
				novel = 0;
			}

			Feedback& f = feedback[style];
			f.success += .035*(double(improved)-f.success);
			double noveltyRate = changed ?
				min(1.0,double(escaped)/max(3,changed)) : 0;
			f.escape += .035*(noveltyRate-f.escape);

			if (hunting && champion.cost <= budget) break;
			if (cheap && unchanged >= 7) break;
			if (!cheap && chargedEdges >= cap) break;
			if (!cheap && noBest > 14 &&
				current.score < best.score-.018-.016*uniform()) break;
			if (!cheap && unchanged > 11) break;

			if (!cheap && step > 6 && !(step%19) && poolSize > 1 &&
				!expired()) {
				Plan crossPlan;
				const Plan& other = pick(2) ? best : b;
				if (combine(current,other,false,crossPlan) &&
					crossPlan.cost <= budget && better(crossPlan,current)) {
					novel = learn(current,a,b,crossPlan);
					current = crossPlan;
					if (better(crossPlan,best)) best = crossPlan;
				}
			}
		}

		bool hadCharges = !taxed.empty();
		clearCharges();
		if (hadCharges && !expired() &&
			!(hunting && champion.cost <= budget)) {
			if (distanceOf(current,best) > 3) {
				Plan crossPlan;
				if (combine(current,best,hunting,crossPlan) &&
					(hunting || crossPlan.cost <= budget) &&
					better(crossPlan,current)) {
					novel = learn(current,a,b,crossPlan);
					current = crossPlan;
					if (better(current,best)) best = current;
				}
			}
			int passes = 4+pick(5);
			for (int r = 0; r < passes && !expired(); ++r) {
				int style = r == 0 ? 5 : chooseStyle(novel,r,hunting);
				if (r == 1) style = 4;
				Plan child;
				if (!assemble(current,a,style,-1,novel,
							  hunting || current.cost > budget,child))
					continue;
				if (better(child,current)) {
					novel = learn(current,a,b,child);
					current = child;
				}
				if (better(child,best)) best = child;
				if (hunting && champion.cost <= budget) break;
			}
		}

		admit(best);
		if (current.cost <= budget || champion.cost > budget) admit(current);
		if (!feasible && champion.cost <= budget) {
			feasible = true;
			hunting = false;
			pressure = 1;
			compact(0);
			refresh(quality+champion.gain,true);
		}
		if (lastImprovement == generation) {
			stale = 0;
			admit(champion);
		} else {
			++stale;
		}
		if (stale >= 34 && poolSize > 4) {
			compact(2+pick(3));
			stale = 0;
			if (!expired()) {
				Plan seed = construct(pick(2),n > 300 ? 6 : 14,
									  feasible ? 3 : 2,
									  pressure*(.3+1.5*uniform()));
				admit(seed);
			}
		}
	}
}

long long exactVisits;
bool stopExact;

/** 小规模实例枚举合法拓扑前缀，并使用剩余费用下界剪枝。 */
void enumerate(Plan& a, int t, unsigned used, i64 length,
			   i64 paid, i64 remaining, i64 fixed) {
	if (stopExact) return;
	if (!(++exactVisits&4095) && expired()) {
		stopExact = true;
		return;
	}
	if (paid+length*remaining+fixed > budget) return;
	if (t > n) {
		evaluate(a);
		remember(a);
		return;
	}
	for (int x = 1; x <= n; ++x)
		if (!(used&(1u<<x)) && latest[x] < t) return;

	for (int x = 1; x <= n; ++x) {
		if ((used&(1u<<x)) || earliest[x] > t) continue;
		bool ready = true;
		for (int y : pred[x]) {
			if (!(used&(1u<<y))) {
				ready = false;
				break;
			}
		}
		if (!ready) continue;
		a.v[t] = x;
		i64 own = i64(output[x])*outputPrice[x];
		enumerate(a,t+1,used|(1u<<x),length+output[x],
				  paid+length*price[x]+own,remaining-price[x],fixed-own);
	}
}

/** 从启动时刻计时，构造完整路径并输出唯一一行任务编号。 */
int run() {
	startup = Clock::now();
	readInstance();
	prepare();
	if (n <= 10) {
		remember(construct(false,1,0,1));
		i64 sumPrice = 0, fixed = 0;
		for (int i = 1; i <= n; ++i) {
			sumPrice += price[i];
			fixed += i64(output[i])*outputPrice[i];
		}
		Plan a;
		enumerate(a,1,0,initialLength,0,sumPrice,fixed);
	} else {
		compileRecipes();
		initialize();
		search();
	}
	for (int i = 1; i <= n; ++i)
		printf("%d%c",champion.v[i],i == n ? '\n' : ' ');
	return 0;
}

} // namespace circuit

/** 进入独立求解器命名空间。 */
int main() {
	return circuit::run();
}
