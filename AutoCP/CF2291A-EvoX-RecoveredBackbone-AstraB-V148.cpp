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

namespace orbit {

using namespace std;
using i64 = long long;
using u64 = uint64_t;
using Clock = chrono::steady_clock;

constexpr int N = 505;
constexpr int K = 6;
constexpr int W = 42;
constexpr int BEAM = 24;
constexpr int POP = 12;
constexpr int NEAR = 30;
constexpr double NEG = -1e90;
constexpr i64 INF = numeric_limits<i64>::max();

Clock::time_point startup;
int n, initialLength;
i64 budget;
int output[N], price[N], outputPrice[N], earliest[N], latest[N];
double quality, synergy[N][N], risk[N][N], profit[N][N];
double density[N], mass[N], loss[2][N][N], totalLoss[2][N];
double flow[2][N], potential[2][N];
double scaleValue, unit, ratio, pairCost, pressure = 1;
int neighbor[2][N][NEAR], neighborCount[2][N], strongMate[N];
bool possible[N][N];
vector<int> pred[N], succ[N], topo;
vector<pair<int,int>> edges;
bitset<N> ancestors[N], descendants[N];

u64 randomState = 0x7a6a3e49b1d27853ULL, fingerprint[N];
int generation, lastImprovement;

/** 生成独立的随机整数流。 */
inline uint32_t random32() {
	randomState ^= randomState << 7;
	randomState ^= randomState >> 9;
	randomState ^= randomState << 8;
	return uint32_t(randomState >> 16);
}

/** 均匀选取半开区间内的整数。 */
inline int pick(int count) {
	return int((u64(random32())*unsigned(count)) >> 32);
}

/** 生成半开单位区间内的随机实数。 */
inline double uniform() {
	return random32()*(1.0/4294967296.0);
}

/** 计时包含输入、预处理及全部搜索。 */
inline bool expired() {
	return chrono::duration_cast<chrono::milliseconds>(
		Clock::now()-startup).count() >= SEARCH_MS;
}

struct Reader {
	char buffer[65536];
	int at = 0, size = 0;

	/** 从标准输入缓冲区取字符。 */
	inline int next() {
		if (at == size) {
			size = int(fread(buffer,1,sizeof(buffer),stdin));
			at = 0;
			if (!size) return -1;
		}
		return buffer[at++];
	}

	/** 精确解析非负整数。 */
	i64 integer() {
		int c = next();
		while (c >= 0 && c <= 32) c = next();
		i64 x = 0;
		while (c >= '0' && c <= '9') {
			x = x*10+c-'0';
			c = next();
		}
		return x;
	}

	/** 解析至多三位小数的矩阵字段。 */
	double real() {
		int c = next();
		while (c >= 0 && c <= 32) c = next();
		int x = 0, d = 1;
		while (c >= '0' && c <= '9') {
			x = x*10+c-'0';
			c = next();
		}
		if (c == '.') {
			c = next();
			while (c >= '0' && c <= '9') {
				x = x*10+c-'0';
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

/** 重算完整排列的整数费用和真实非线性目标。 */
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
			- double(a.cost)/budget-.002*a.danger;
}

/** 可行路径按得分竞争，超支路径优先降低费用。 */
inline bool better(const Plan& a, const Plan& b) {
	if (a.cost <= budget)
		return b.cost > budget || a.score > b.score+1e-13;
	return b.cost > budget &&
		(a.cost < b.cost ||
		 (a.cost == b.cost && a.score > b.score+1e-13));
}

/** 独立验证每条新的全局纪录。 */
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

/** 以不共享的有向连接数衡量路径差异。 */
int distanceOf(const Plan& a, const Plan& b) {
	int d = 0;
	for (int i = 2; i <= n; ++i)
		d += b.pos[a.v[i-1]]+1 != b.pos[a.v[i]];
	return d;
}

/** 维护每条连接在精英库中的出现次数。 */
void countPlan(const Plan& a, int delta) {
	for (int i = 2; i <= n; ++i)
		support[a.v[i-1]][a.v[i]] += delta;
}

/** 相似个体直接竞争，保留不同的高质量路径。 */
void admit(const Plan& a) {
	if (a.cost == INF) return;
	remember(a);
	if (champion.cost <= budget && a.cost > budget) return;
	int near = -1, minimum = n+1, worst = -1;
	for (int i = 0; i < poolSize; ++i) {
		int d = distanceOf(a,pool[i]);
		if (d < minimum) {
			minimum = d;
			near = i;
		}
		if (worst < 0 || better(pool[worst],pool[i])) worst = i;
	}
	int slot;
	if (near >= 0 && minimum <= max(2,n/18)) {
		if (!better(a,pool[near])) return;
		slot = near;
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

/** 压缩精英库并清除过期的超支路径。 */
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

/** 通过随机规模锦标赛选择构造母本。 */
const Plan& parent() {
	if (!poolSize || pick(100) < 48) return champion;
	int k = pick(poolSize);
	for (int r = pick(5); r; --r) {
		int j = pick(poolSize);
		if (better(pool[j],pool[k])) k = j;
	}
	return pool[k];
}

/** 按连接互补程度挑选第二父本。 */
const Plan& partner(const Plan& a) {
	if (!poolSize) return champion;
	int k = pick(poolSize), d = distanceOf(a,pool[k]);
	for (int t = 0; t < 4; ++t) {
		int j = pick(poolSize), e = distanceOf(a,pool[j]);
		if (e > d && (pick(3) || better(pool[j],pool[k]))) {
			k = j;
			d = e;
		}
	}
	return pool[k];
}

/** 读取任务属性、两个有向矩阵、偏序及位置窗。 */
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
	int m = int(input.integer());
	edges.reserve(m);
	while (m--) {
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

/** 利用全部祖先及后代的紧排容量界收紧位置窗。 */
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
		int cnt = 0;
		for (int y = 1; y <= n; ++y)
			if (ancestors[x][y]) times[cnt++] = earliest[y];
		sort(times,times+cnt);
		int t = 1;
		for (int j = 0; j < cnt; ++j) t = max(t,times[j])+1;
		earliest[x] = max(earliest[x],t);
	}
	for (int k = n-1; k >= 0; --k) {
		int x = topo[k], cnt = 0;
		for (int y = 1; y <= n; ++y)
			if (descendants[x][y]) times[cnt++] = latest[y];
		sort(times,times+cnt);
		int t = n;
		for (int j = cnt-1; j >= 0; --j) t = min(t,times[j])-1;
		latest[x] = min(latest[x],t);
	}
}

/** 更新风险切线、行列机会价值和双向候选连接表。 */
void refresh(double target, bool rebuild) {
	scaleValue = max(1.0,target);
	double spread = 0;
	for (int i = 1; i <= n; ++i) {
		double best = NEG, sum = 0;
		int count = 0;
		for (int j = 1; j <= n; ++j) {
			double w = synergy[i][j]-.002*scaleValue*risk[i][j];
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
					potential[d^1][i] = .5*(potential[d^1][i]+best);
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
				double w = profit[x][y]-.74*potential[d][j]
						 - unit*.26*abs(density[x]-density[y]);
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

/**
 * 对价格密度做带权保序投影，并保留投影产生的对偶流。
 * 费用可分解成投影密度逆序损失和依赖边之间的累计质量。
 * 后者度量阻塞任务与高价后继应当共同迁移的程度。
 */
void prepare() {
	tightenWindows();
	double sumO = 0, sumP = 0;
	for (int i = 1; i <= n; ++i) {
		sumO += output[i];
		sumP += price[i];
	}
	ratio = sumP/max(1.0,sumO);
	pairCost = max(1.0,sumO*sumP/(double(n)*n));
	for (int i = 1; i <= n; ++i) {
		mass[i] = price[i]+ratio*output[i];
		density[i] = price[i]/mass[i];
	}

	vector<double> dual(edges.size());
	for (int pass = 0; pass < 80; ++pass) {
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
		if (change < 1e-9) break;
	}

	double strongest[N]{};
	for (int i = 0; i < int(edges.size()); ++i) {
		auto [x,y] = edges[i];
		flow[1][x] += dual[i];
		flow[0][y] += dual[i];
		if (dual[i] > strongest[x]) {
			strongest[x] = dual[i];
			strongMate[x] = y;
		}
		if (dual[i] > strongest[y]) {
			strongest[y] = dual[i];
			strongMate[y] = x;
		}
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
			double v = max(0.0,density[j]-density[i])
					   *mass[i]*mass[j]/ratio;
			loss[0][j][i] = loss[1][i][j] = v;
			totalLoss[0][i] += v;
			totalLoss[1][j] += v;
		}
	}
	refresh(quality+80.0*(n-1),true);
}

struct Prefix {
	int16_t v[N], degree[N], count[N];
	double regret[N], value, open;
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
 * 双向束搜索按已执行集合与末任务合并前缀。
 * 最早饱和截止期保证剩余窗口可匹配。
 * 每一步同时支付新确定的逆序费用及跨越本任务的对偶流费用。
 */
Plan construct(bool rev, int width, int mode, double factor,
			   const Plan* guide = nullptr) {
	int lo[N], hi[N];
	Prefix& root = beams[0][0];
	root.signature = 0;
	root.value = root.open = 0;
	fill(root.count,root.count+n+1,0);
	for (int x = 1; x <= n; ++x) {
		lo[x] = rev ? n+1-latest[x] : earliest[x];
		hi[x] = rev ? n+1-earliest[x] : latest[x];
		root.degree[x] = int16_t(rev ? succ[x].size() : pred[x].size());
		++root.count[hi[x]];
		root.regret[x] = totalLoss[rev][x];
	}
	double noise = mode == 0 ? 0 :
				   mode < 3 ? 1.6*uniform() : unit*.13*uniform();
	double urgent = mode < 3 ? .6 : unit*(.07+.30*uniform());
	double inherit = guide ? unit*(.12+.45*uniform()) : 0;
	double correction = .45+.52*uniform();
	double rate = factor*scaleValue/budget;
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
					double gap = max(0.0,s.open-flow[rev][x]);
					double cost = max(0.0,s.regret[x])+gap*mass[x]/ratio;
					value = s.value-rate*cost;
					if (mode == 2) {
						value += .015*priority;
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
					u64 z = signature;
					if (mode != 2) z += fingerprint[x]*0x9e3779b97f4a7c15ULL;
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
			s.open += flow[rev^1][x]-flow[rev][x];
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
	int item[6]{}, size = 0, cursor = 0;

	/** 环形记录最近出现的不同协作对象。 */
	void insert(int x) {
		if (!x) return;
		for (int i = 0; i < size; ++i)
			if (item[i] == x) return;
		item[cursor] = x;
		cursor = (cursor+1)%6;
		size = min(6,size+1);
	}

	/** 从协作记录中抽样。 */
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
 * 统计双亲均未提供的新连接。
 * 同时记录争用同一端点和共同迁移的任务，供下一次分解使用。
 */
int learn(const Plan& old, const Plan& a, const Plan& b,
		  const Plan& child, int& hot) {
	int novel = 0, changed = 0;
	int moving[2]{};
	for (int i = 1; i <= n; ++i) {
		int y = child.v[i], x = child.v[i-1];
		int shift = i-old.pos[y];
		if (abs(shift) >= 2) {
			int d = shift > 0;
			int z = moving[d];
			if (z && abs(old.pos[y]-old.pos[z]) > 1) {
				coupled[y].insert(z);
				coupled[z].insert(y);
			}
			moving[d] = y;
		}
		if (!x) continue;
		bool escape = a.pos[x]+1 != a.pos[y] &&
					  b.pos[x]+1 != b.pos[y];
		novel += escape;
		if (old.pos[x]+1 == old.pos[y]) continue;
		if (!pick(++changed)) hot = i-1;
		int z = old.v[old.pos[y]-1];
		coupled[x].insert(z);
		if (z) coupled[z].insert(x);
		z = old.v[old.pos[x]+1];
		coupled[y].insert(z);
		if (z) coupled[z].insert(y);
		if (escape) {
			learned[0][x].insert(y);
			learned[1][y].insert(x);
		}
	}
	return novel;
}

/** 计算当前构造目标下的连接权重。 */
inline double edgeValue(int x, int y) {
	return (hunting ? 0.0 : profit[x][y])-toll[x][y];
}

const Plan *source, *donor;
i64 prefixO[N], prefixP[N];
double weakness[N];
int leftBound[N], rightBound[N];

/** 建立全序费用坐标和每个任务的直接迁移边界。 */
void preparePath(const Plan& a, const Plan& b) {
	source = &a;
	donor = &b;
	prefixO[0] = prefixP[0] = 0;
	double consensus = unit*(.02+.11*uniform())/max(1,poolSize);
	double disagreement = unit*.13*uniform();
	weakness[0] = weakness[n] = 0;
	for (int i = 1; i <= n; ++i) {
		int x = a.v[i], y = a.v[i+1];
		prefixO[i] = prefixO[i-1]+output[x];
		prefixP[i] = prefixP[i-1]+price[x];
		leftBound[x] = earliest[x];
		rightBound[x] = latest[x];
		if (i == n) continue;
		double gap = potential[1][x]+potential[0][y]-profit[x][y];
		double inversion = max(0.0,density[y]-density[x]);
		weakness[i] = (hunting ? 0.0 : gap)+toll[x][y]
					+ unit*(hunting ? 2.0 : .21)*inversion
					- consensus*support[x][y]
					+ (b.pos[x]+1 != b.pos[y] ? disagreement : 0);
	}
	for (auto [x,y] : edges) {
		leftBound[y] = max(leftBound[y],a.pos[x]+1);
		rightBound[x] = min(rightBound[x],a.pos[y]-1);
	}
}

/** 在给定区间中通过锦标赛挑选弱连接。 */
inline int weakCut(int l, int r, int draws) {
	int x = l+pick(r-l+1);
	while (--draws > 0) {
		int y = l+pick(r-l+1);
		if (weakness[y] > weakness[x]) x = y;
	}
	return x;
}

/** 计算一个任务迁至指定切口的完整费用差。 */
inline i64 movingCost(int x, int from, int target) {
	return (prefixO[target]-prefixO[from])*price[x]
		 - (prefixP[target]-prefixP[from])*output[x];
}

/** 由连接两端各自承担迁移时的最低代价估计协作价值。 */
inline double connectionCost(int p, int q) {
	int x = source->v[p], y = source->v[q+1];
	if (!x || !y) return 0;
	double rate = hunting ? unit/pairCost : pressure*scaleValue/budget;
	double first = rate*double(movingCost(x,p,q));
	double second = rate*double(movingCost(y,q+1,p));
	int tx = q+(p > q), ty = p+(p <= q);
	if (tx < leftBound[x] || tx > rightBound[x]) first += unit*.78;
	if (ty < leftBound[y] || ty > rightBound[y]) second += unit*.78;
	return clamp(min(first,second),-unit,unit*1.8);
}

/** 综合供体、历史连接及迁移费用选择另一处切口。 */
int companion(int p, int d) {
	int x = source->v[p+d], kind = pick(100);
	if (!x) return pick(n+1);
	if (kind < 14) {
		int y = donor->v[donor->pos[x]+(d?-1:1)];
		if (y && source->pos[y]-(d?0:1) != p)
			return source->pos[y]-(d?0:1);
	}
	if (kind < 29) {
		int y = coupled[x].sample();
		if (y) return source->pos[y]-pick(2);
	}
	if (kind < 42) {
		int y = learned[d][x].sample();
		if (y) return source->pos[y]-(d?0:1);
	}

	int count = neighborCount[d][x];
	int result = p;
	double best = NEG;
	int draws = 4+pick(8);
	for (int t = 0; t < draws; ++t) {
		int y;
		if (count && pick(4)) {
			int k = pick(count);
			if (pick(2)) k = min(k,pick(count));
			y = neighbor[d][x][k];
		} else {
			int radius = 4+pick(max(3,min(n,40)));
			int l = max(1,p-radius), r = min(n,p+radius);
			y = source->v[l+pick(r-l+1)];
		}
		int q = source->pos[y]-(d?0:1);
		if (q == p || x == y) continue;
		int a = d ? q : p, b = d ? p : q;
		int u = source->v[a], v = source->v[b+1];
		if (!possible[u][v]) continue;
		double score = edgeValue(u,v)+.32*weakness[q]
					 - .52*connectionCost(a,b)+unit*.18*uniform();
		if (!hunting) score -= .68*potential[d][y];
		if (score > best) {
			best = score;
			result = q;
		}
	}
	return result == p ? pick(n+1) : result;
}

// 核心构造图由有序骨架和自由片段子集共同定义。
// 骨架的任意一段可分为两段或三段重新连接。
// 自由片段既能独立插入，也能作为两段反序之间的桥梁。
// 因而一次求解可同时决定远距离迁移、片段次序和跨区域协作。

struct Piece {
	int l, r, lo, hi, out, pay, need;
};

struct Bound {
	int16_t lo, hi, prev;
	uint16_t need;
};

struct Label {
	double value;
	int previous, split;
};

Piece piece[N];
Bound bounds[N][W+1];
int owner[N], head[N], tail[N];
int m, freeCount, width, stride, blockLimit;
int freeLeft[K], freeRight[K], required[K][N];
int coordL[N], maskLength[1<<K], maskOut[1<<K];
int maskDeadline[1<<K];
i64 coordO[N], coordP[N];
double linkValue[N][N];
bool selected[N];
int flying[N];

constexpr int MAX_STATE = N*(1<<K);
constexpr int MAX_LABEL = MAX_STATE*(W+K);
Label labels[MAX_LABEL];
u64 present[MAX_STATE];

/** 从原路径提取一个可整体迁移的连续片段。 */
bool releasePiece(int l, int r) {
	if (l < 0 || r > n || l >= r || freeCount >= K) return false;
	for (int t = l+1; t <= r; ++t)
		if (flying[t]) return false;
	freeLeft[freeCount] = l;
	freeRight[freeCount] = r;
	++freeCount;
	for (int t = l+1; t <= r; ++t) flying[t] = freeCount;
	selected[l] = selected[r] = true;
	return true;
}

/** 以某任务为左端或右端，优先释放弱边包围的片段。 */
bool releaseAround(int position, bool rightEnd, int cap) {
	if (position < 1 || position > n) return false;
	int l = position-1, r = position;
	if (cap > 1 && pick(100) < 47) {
		if (rightEnd)
			l = weakCut(max(0,position-cap),position-1,2+pick(4));
		else
			r = weakCut(position,min(n,position+cap-1),2+pick(4));
	}
	return releasePiece(l,r) || releasePiece(position-1,position);
}

/**
 * 沿候选连接释放两端及其阻塞者。
 * 对偶流强的依赖对和历史共同迁移者可进入同一自由子集。
 */
void selectFree(int wanted, int p, int q, int d) {
	freeCount = 0;
	fill(flying,flying+n+1,0);
	if (!wanted) return;
	int a = d ? q : p, b = d ? p : q;
	int cap = 2+pick(max(2,min(15,n/8)));
	if (a < b && b-a <= cap && !pick(4))
		releasePiece(a,b);
	bool first = pick(2);
	for (int k = 0; k < 2 && freeCount < wanted; ++k) {
		bool side = first^(k != 0);
		int position = side ? b+1 : a;
		if (position < 1 || position > n) continue;
		releaseAround(position,!side,cap);
	}

	for (int trial = 0; trial < 8*wanted && freeCount < wanted; ++trial) {
		int position = 0;
		if (freeCount && pick(100) < 67) {
			int k = pick(freeCount);
			int l = freeLeft[k], r = freeRight[k];
			int x = source->v[l+1+pick(r-l)];
			int y = 0;
			int kind = pick(5);
			if (!kind) y = strongMate[x];
			else if (kind <= 2) y = coupled[x].sample();
			else {
				const auto& adj = pick(2) ? pred[x] : succ[x];
				if (!adj.empty()) y = adj[pick(int(adj.size()))];
			}
			if (y) position = source->pos[y];
			else position = pick(2) ? l : r+1;
		}
		if (position < 1 || position > n || flying[position]) {
			int best = 0;
			double value = NEG;
			int draws = 2+pick(7);
			for (int j = 0; j < draws; ++j) {
				int z = 1+pick(n);
				if (flying[z]) continue;
				int x = source->v[z-1], y = source->v[z];
				int v = source->v[z+1];
				double utility = edgeValue(x,v)-edgeValue(x,y)
							   - edgeValue(y,v)+unit*.25*uniform();
				utility += .3*(weakness[z-1]+weakness[z]);
				if (utility > value) {
					value = utility;
					best = z;
				}
			}
			position = best;
		}
		releaseAround(position,pick(2),cap);
	}
}

/** 计算压缩片段的起点窗、费用向量和端点。 */
void makePiece(int id, int l, int r, bool satellite) {
	Piece f{l,r,0,n,0,0,0};
	for (int t = l+1; t <= r; ++t) {
		int x = source->v[t];
		owner[x] = id;
		f.lo = max(f.lo,earliest[x]-t+l);
		f.hi = min(f.hi,latest[x]-t+l);
		f.out += output[x];
		f.pay += price[x];
	}
	piece[id] = f;
	head[id] = source->v[l+1];
	tail[satellite ? id : id+1] = source->v[r];
}

/**
 * 多尺度切口同时覆盖连续弱区与远端协作区。
 * 不同模式调整自由片段数和骨架重排跨度，控制实际状态数。
 */
void partition(int mode, int focus) {
	int p = focus > 0 && focus < n ? focus : weakCut(1,n-1,3+pick(5));
	int d = pick(2), q = companion(p,d);
	int target, wanted, aperture;
	if (mode == 0) {
		wanted = 0;
		target = 18+pick(15);
		aperture = W;
	} else if (mode == 1) {
		wanted = 1+pick(2);
		target = 17+pick(13);
		aperture = 12+pick(12);
	} else if (mode == 2) {
		wanted = 3+pick(2);
		target = 16+pick(16);
		aperture = 5+pick(6);
	} else if (mode == 3) {
		wanted = 3+pick(n > 220 ? 2 : 4);
		target = n+1;
		aperture = 1;
	} else {
		wanted = !pick(4);
		target = pick(3) ? n+1 : 55+pick(70);
		aperture = 5+pick(7);
	}
	wanted = min(wanted,n-1);
	target = min(target,n+1);
	fill(selected,selected+n+1,false);
	selected[0] = selected[n] = selected[p] = selected[q] = true;
	selectFree(wanted,p,q,d);

	if (target >= n+1) {
		fill(selected,selected+n+1,true);
	} else {
		int list[N], count = 0;
		for (int i = 0; i <= n; ++i)
			if (selected[i]) list[count++] = i;
		auto add = [&](int x) {
			if (x < 0 || x > n || selected[x]) return;
			if (x && x < n && flying[x] && flying[x] == flying[x+1])
				return;
			selected[x] = true;
			list[count++] = x;
		};
		int style = pick(100);
		if (style < 72) {
			int regions = style < 29 ? 1 : 2+pick(2);
			int length = max(4,(target-2)/regions);
			for (int r = 0; r < regions; ++r) {
				int center = !r ? p : r == 1 ? q : list[pick(count)];
				int l = clamp(center-pick(length),0,n+1-length);
				for (int j = 0; j < length; ++j) add(l+j);
			}
		}
		for (int t = 0; count < target && t < 4*target; ++t) {
			int x = pick(2) ? list[pick(count)] : weakCut(0,n,1+pick(5));
			int side = x == 0 ? 1 : x == n ? 0 : pick(2);
			int y = pick(5) ? companion(x,side) : pick(n+1);
			add(x);
			add(y);
			if (pick(100) < 68) {
				add(x+(pick(2)?1:-1));
				add(y+(pick(2)?1:-1));
			}
		}
		int start = pick(n+1);
		for (int i = 0; i <= n && count < target; ++i)
			add((start+i)%(n+1));
	}

	m = 0;
	tail[0] = 0;
	for (int l = 0; l < n;) {
		if (flying[l+1]) {
			l = freeRight[flying[l+1]-1];
			continue;
		}
		int r = l+1;
		while (r < n && !selected[r] && !flying[r+1]) ++r;
		makePiece(m++,l,r,false);
		l = r;
	}
	for (int h = 0; h < freeCount; ++h)
		makePiece(m+1+h,freeLeft[h],freeRight[h],true);
	width = max(1,min(m,aperture));
	stride = width+freeCount;
	blockLimit = mode == 0 && m <= 27 ? width :
				 mode <= 1 ? 2+pick(6) : 1+pick(2);
}

/**
 * 将片段间依赖转换为骨架前缀界和自由片段位掩码。
 * 对骨架连续段只记录外部前驱，内部顺序已由原路径保证。
 */
void prepareFrame() {
	coordL[0] = 0;
	coordO[0] = coordP[0] = 0;
	for (int i = 0; i < m; ++i) {
		const Piece& f = piece[i];
		coordL[i+1] = coordL[i]+f.r-f.l;
		coordO[i+1] = coordO[i]+f.out;
		coordP[i+1] = coordP[i]+f.pay;
	}
	for (int h = 0; h < freeCount; ++h) {
		int id = m+1+h;
		const Piece& f = piece[id];
		for (int t = f.l+1; t <= f.r; ++t) {
			for (int y : succ[source->v[t]]) {
				int b = owner[y];
				if (b != id) piece[b].need |= 1<<h;
			}
		}
	}

	int last[N]{};
	for (int i = 0; i <= m; ++i) {
		if (i) {
			const Piece& f = piece[i-1];
			for (int t = f.l+1; t <= f.r; ++t)
				for (int y : succ[source->v[t]])
					last[owner[y]] = i;
		}
		for (int h = 0; h < freeCount; ++h)
			required[h][i] = last[m+1+h];
		int lo = -n, hi = n, prev = 0, need = 0;
		for (int j = i; j < min(m,i+width); ++j) {
			const Piece& f = piece[j];
			lo = max(lo,f.lo-coordL[j]);
			hi = min(hi,f.hi-coordL[j]);
			prev = max(prev,last[j]);
			need |= f.need;
			bounds[i][j-i+1] = {
				int16_t(lo),int16_t(hi),int16_t(prev),uint16_t(need)
			};
		}
	}

	int full = (1<<freeCount)-1;
	maskLength[0] = maskOut[0] = 0;
	for (int mask = 0; mask <= full; ++mask) {
		if (mask) {
			int h = countr_zero(unsigned(mask));
			int prior = mask&(mask-1);
			const Piece& f = piece[m+1+h];
			maskLength[mask] = maskLength[prior]+f.r-f.l;
			maskOut[mask] = maskOut[prior]+f.out;
		}
		int deadline = n;
		for (int h = 0; h < freeCount; ++h)
			if (!(mask&(1<<h)))
				deadline = min(deadline,piece[m+1+h].hi);
		maskDeadline[mask] = deadline;
	}

	// 按新连接的头部扣除骨架原连接，整段内部边自动抵消。
	double original[N]{};
	for (int j = 0; j < m; ++j)
		original[j] = edgeValue(tail[j],head[j]);
	for (int i = 0; i <= m+freeCount; ++i) {
		int l = i <= m ? max(0,i-width) : 0;
		int r = i <= m ? min(m,i+2*width) : m;
		for (int j = l; j < r; ++j)
			linkValue[i][j] = edgeValue(tail[i],head[j])-original[j];
		for (int j = m+1; j <= m+freeCount; ++j)
			linkValue[i][j] = edgeValue(tail[i],head[j]);
	}
}

/** 用两个区间的费用向量叉积计算跨段费用差。 */
inline i64 cross(int a, int b, int c, int d) {
	return (coordO[b]-coordO[a])*(coordP[d]-coordP[c])
		 - (coordP[b]-coordP[a])*(coordO[d]-coordO[c]);
}

/** 更新相同骨架前缀、自由子集和暴露尾端的最优标签。 */
inline void relax(int state, int slot, double value,
				  int previous, int split) {
	u64 bit = u64(1)<<slot;
	Label& dest = labels[state*stride+slot];
	if (!(present[state]&bit) || value > dest.value+1e-10) {
		present[state] |= bit;
		dest = {value,previous,split};
	}
}

double incoming[N];
int previousLabel[N];

/** 合并同一执行集合的所有尾端，求每个候选首段的最佳入口。 */
inline void connect(int state, int i, int end) {
	u64 bits = present[state];
	bool first = true;
	while (bits) {
		int slot = countr_zero(bits);
		bits &= bits-1;
		int id = state*stride+slot;
		int u = slot < width ? i-slot : m+1+slot-width;
		double value = labels[id].value;
		const double* row = linkValue[u];
		for (int j = i; j < end; ++j) {
			double v = value+row[j];
			if (first || v > incoming[j]) {
				incoming[j] = v;
				previousLabel[j] = id;
			}
		}
		for (int j = m+1; j <= m+freeCount; ++j) {
			double v = value+row[j];
			if (first || v > incoming[j]) {
				incoming[j] = v;
				previousLabel[j] = id;
			}
		}
		first = false;
	}
}

/**
 * 骨架两段 A B 可生成 B A、B 自由段 A。
 * 三段 A B C 可生成 C B A。
 * 同一构造边精确支付所有跨段任务对的费用。
 */
inline void bridge(int state, int mask, int i, int end, double rate) {
	int tau = maskLength[mask];
	i64 extra = maskOut[mask];
	int remaining = ((1<<freeCount)-1)^mask;
	for (int j = i+1; j < end; ++j) {
		const Bound& a = bounds[i][j-i];
		if (a.hi <= tau) break;
		int missing = a.need&remaining;
		if (missing&(missing-1)) break;
		int lenA = coordL[j]-coordL[i];
		int shiftB = tau-lenA;
		int maxK = j-i > blockLimit ? min(end,j+blockLimit) : end;

		for (int k = j+1; k <= maxK; ++k) {
			const Bound& b = bounds[j][k-j];
			if (b.prev > i || (b.need&remaining)) break;
			int lenB = coordL[k]-coordL[j];
			int shiftA = tau+lenB;
			if (shiftA > a.hi) break;
			bool validB = shiftB >= b.lo && shiftB <= b.hi;
			if (validB) {
				i64 delta = extra*(coordP[k]-coordP[i])
						  + cross(j,k,i,j);
				double base = incoming[j]-rate*double(delta);
				if (!missing && shiftA >= a.lo) {
					relax(state+k-i,k-j,base+linkValue[k][i],
						  previousLabel[j],0);
				}

				unsigned options = unsigned(missing ? missing : remaining);
				while (options) {
					int h = countr_zero(options);
					options &= options-1;
					int id = m+1+h;
					const Piece& f = piece[id];
					int shift = shiftA+f.r-f.l;
					if (shift < a.lo || shift > a.hi ||
						(f.need&remaining) || required[h][j] > i ||
						required[h][m] > k) continue;
					int start = coordL[i]+shiftA;
					if (start < f.lo || start > f.hi) continue;

					i64 more = (coordO[i]+extra+coordO[k]-coordO[j])*f.pay
							 + i64(f.out)*(coordP[j]-coordP[i]);
					double value = base+linkValue[k][id]+linkValue[id][i]
								 - rate*double(more);
					int dest = state+k-i+(1<<h)*(m+1);
					relax(dest,k-j,value,previousLabel[j],id);
				}
			}
			if (missing || j-i > blockLimit || k == end) continue;

			int shiftC = tau+coordL[i]-coordL[k];
			double base = incoming[k]+linkValue[k][i];
			int limit = min(end,k+blockLimit);
			for (int l = k+1; l <= limit; ++l) {
				const Bound& c = bounds[k][l-k];
				int lenC = coordL[l]-coordL[k];
				if (shiftA+lenC > a.hi || shiftB+lenC > b.hi ||
					c.prev > i || (c.need&remaining) ||
					shiftC < c.lo || shiftC > c.hi) break;
				if (shiftA+lenC < a.lo || shiftB+lenC < b.lo) continue;
				i64 delta = extra*(coordP[l]-coordP[i])+cross(j,l,i,k);
				double value = base+linkValue[l][j]-rate*double(delta);
				relax(state+l-i,l-j,value,previousLabel[k],k);
			}
		}
	}
}

/** 从标签中恢复骨架片段与自由片段的实际执行顺序。 */
bool recover(int id, Plan& answer) {
	while (id) {
		const Label& z = labels[id];
		int state = id/stride, slot = id%stride;
		int end = state%(m+1);
		int priorState = z.previous/stride;
		int i = priorState%(m+1), mask = priorState/(m+1);
		int write = coordL[i]+maskLength[mask]+1;

		auto append = [&](int x) {
			const Piece& f = piece[x];
			copy_n(source->v.data()+f.l+1,f.r-f.l,answer.v.data()+write);
			write += f.r-f.l;
		};
		auto range = [&](int l,int r) {
			for (int k = l; k < r; ++k) append(k);
		};

		if (slot >= width) {
			append(m+1+slot-width);
		} else if (!slot) {
			append(i);
		} else {
			int j = end-slot;
			if (z.split && z.split <= m) {
				range(z.split,end);
				range(j,z.split);
			} else {
				range(j,end);
				if (z.split > m) append(z.split);
			}
			range(i,j);
		}
		if (write != coordL[end]+maskLength[state/(m+1)]+1)
			return false;
		id = z.previous;
	}
	evaluate(answer);
	return true;
}

/**
 * 在骨架前缀与自由子集的乘积图上求最长路径。
 * 已执行集合唯一决定累计输出和位置，尾端槽仅用于相邻收益。
 */
bool solveFrame(double rate, Plan& answer) {
	int full = (1<<freeCount)-1;
	int states = (full+1)*(m+1);
	fill(present,present+states,u64(0));
	labels[0] = {0,-1,0};
	present[0] = 1;
	int work = 0;

	for (int mask = 0; mask <= full; ++mask) {
		int tau = maskLength[mask];
		i64 extra = maskOut[mask];
		int remaining = full^mask;
		for (int i = 0; i <= m; ++i) {
			int state = mask*(m+1)+i;
			if (!present[state]) continue;
			if (!(++work&127) && expired()) return false;
			int time = coordL[i]+tau;
			if (time > maskDeadline[mask]) break;
			if (i == m && mask == full) break;
			int end = min(m,i+width);
			connect(state,i,end);

			unsigned available = unsigned(remaining);
			while (available) {
				int h = countr_zero(available);
				available &= available-1;
				int x = m+1+h;
				const Piece& f = piece[x];
				if ((f.need&remaining) || required[h][m] > i ||
					time < f.lo || time > f.hi) continue;
				double value = incoming[x]-rate*double(coordO[i]+extra)*f.pay;
				relax(state+(1<<h)*(m+1),width+h,value,
					  previousLabel[x],0);
			}
			if (i == m) continue;
			const Piece& f = piece[i];
			if (!(f.need&remaining) && time >= f.lo && time <= f.hi) {
				double value = incoming[i]-rate*double(extra)*f.pay;
				relax(state+1,0,value,previousLabel[i],0);
			}
			if (end > i+1) bridge(state,mask,i,end,rate);
		}
	}

	int terminal = states-1, best = -1;
	u64 bits = present[terminal];
	while (bits) {
		int slot = countr_zero(bits);
		bits &= bits-1;
		int id = terminal*stride+slot;
		if (best < 0 || labels[id].value > labels[best].value) best = id;
	}
	return best >= 0 && recover(best,answer);
}

// 全跨度位置图补充骨架有限跨度未覆盖的远端组合。
// 使用统一的三段费用叉积，允许左右片段之一为空。

int packetA, packetB, upper[N], lower[N], stopAt[N];

/** 为远距离片段生成精确的先后界和中间链平移界。 */
void preparePackets() {
	int cap = max(2,min(22,n/5));
	int kind = pick(100);
	int a = kind < 55 ? 1 : 1+pick(cap);
	int b = kind < 30 || (kind >= 55 && kind < 76)
		  ? 0 : kind < 86 ? a : 1+pick(cap);
	if (pick(2)) swap(a,b);
	if (a+b >= n) a = 1, b = 0;
	packetA = a;
	packetB = b;

	for (int i = 0; i <= n; ++i) {
		upper[i] = n;
		lower[i] = 0;
		if (i+a <= n) {
			for (int t = i+1; t <= i+a; ++t) {
				int x = source->v[t];
				upper[i] = min(upper[i],i+a+latest[x]-t);
				for (int y : succ[x])
					if (source->pos[y] > i+a)
						upper[i] = min(upper[i],source->pos[y]-1);
			}
		}
		if (i+b <= n) {
			for (int t = i+1; t <= i+b; ++t) {
				int x = source->v[t];
				lower[i] = max(lower[i],i+earliest[x]-t);
				for (int y : pred[x])
					if (source->pos[y] <= i)
						lower[i] = max(lower[i],source->pos[y]);
			}
		}
	}
	stopAt[n] = n;
	for (int i = n-1; i >= 0; --i) {
		int x = source->v[i+1], t = i+1+b-a;
		stopAt[i] = t < earliest[x] || t > latest[x] ? i : stopAt[i+1];
	}
}

/** 联合选择任意多组互不干扰的远端重接。 */
bool solvePackets(double rate, Plan& answer) {
	int a = packetA, b = packetB;
	const int* v = source->v.data();
	double dp[N], original[N];
	int from[N];
	fill(dp,dp+n+2,NEG);
	dp[0] = 0;
	for (int i = 0; i <= n; ++i)
		original[i] = edgeValue(v[i],v[i+1]);

	for (int i = 0; i <= n; ++i) {
		if (dp[i] > dp[i+1]) {
			dp[i+1] = dp[i];
			from[i+1] = i;
		}
		int mid = i+a;
		if (mid >= n) continue;
		int limit = min({n-b,upper[i]-b,stopAt[mid]});
		if (limit <= mid) continue;
		double base = dp[i]-original[i];
		if (a) base -= original[mid];
		if (!b) base += edgeValue(v[i],v[mid+1]);

		for (int j = mid+1; j <= limit; ++j) {
			if (lower[j] > i) continue;
			int end = j+b;
			double value = base-original[j];
			if (b) {
				value += edgeValue(v[i],v[j+1])
					   + edgeValue(v[end],v[mid+1])-original[end];
			}
			if (a) {
				value += edgeValue(v[j],v[i+1])
					   + edgeValue(v[mid],v[end+1]);
			} else {
				value += edgeValue(v[j],v[end+1]);
			}
			i64 delta = (prefixO[end]-prefixO[mid])*
						(prefixP[j]-prefixP[i])
					  - (prefixP[end]-prefixP[mid])*
						(prefixO[j]-prefixO[i]);
			value -= rate*double(delta);
			if (value > dp[end+1]+1e-10) {
				dp[end+1] = value;
				from[end+1] = i;
			}
		}
	}
	answer.v = source->v;
	for (int k = n+1; k > 0;) {
		int i = from[k];
		if (i+1 != k) {
			int end = k-1, j = end-b, write = i+1;
			for (int t = j+1; t <= end; ++t) answer.v[write++] = v[t];
			for (int t = i+a+1; t <= j; ++t) answer.v[write++] = v[t];
			for (int t = i+1; t <= i+a; ++t) answer.v[write++] = v[t];
		}
		k = i;
	}
	evaluate(answer);
	return true;
}

/** 计算包含本代临时价格的加性连接收益。 */
double linearGain(const Plan& a) {
	double value = 0;
	for (int i = 2; i <= n; ++i)
		value += edgeValue(a.v[i-1],a.v[i]);
	return value;
}

/**
 * 固定构造图后调整预算影子价格。
 * 对超支路径利用收益费用割线重新求解，避免简单丢弃整张图。
 */
bool assemble(const Plan& a, const Plan& b, int mode, int focus,
			  double factor, Plan& child) {
	preparePath(a,b);
	bool packets = mode == 5;
	if (packets) {
		preparePackets();
	} else {
		partition(mode,focus);
		prepareFrame();
	}

	auto decode = [&](double rate,Plan& result) {
		return packets ? solvePackets(rate,result) : solveFrame(rate,result);
	};

	double rate = hunting ? unit/pairCost
						  : pressure*factor*scaleValue/budget;
	if (!decode(rate,child)) return false;
	remember(child);
	if (hunting) return true;

	if (a.cost <= budget) {
		if (child.cost > budget)
			pressure = min(1e7,pressure*1.088+.024);
		else if (child.cost < .996*budget)
			pressure = max(1.0,pressure*.968);
		else
			pressure = max(1.0,pressure*.996);
	}
	if (child.cost <= budget || a.cost > budget) return true;

	double base = linearGain(a);
	Plan expensive = child;
	for (int attempt = 0; attempt < 3 && !expired(); ++attempt) {
		double slope = (linearGain(expensive)-base)/
					   max(1.0,double(expensive.cost-a.cost));
		rate = max(rate*1.24,slope*1.008);
		Plan other;
		if (!decode(rate,other)) break;
		remember(other);
		if (better(other,child)) child = other;
		if (other.cost <= budget) break;
		expensive = other;
	}
	if (child.cost > budget) child = a;
	return true;
}

// 双排名图以两个已执行前缀的并集为状态。
// 两个首个未取任务都满足拓扑约束，状态只需额外区分首项。

struct CrossCell {
	unsigned stamp;
	int next[2];
	double value[2];
};

CrossCell grid[N*N];
unsigned version;
const Plan *leftParent, *rightParent;
bool reverseCross, interrupted;
double crossRate;
int visits;

/** 按构造方向取得父路径第 i 项。 */
inline int taskAt(const Plan& a, int i) {
	return a.v[reverseCross ? n+1-i : i];
}

/** 按构造方向取得任务的父路径排名。 */
inline int rankOf(const Plan& a, int x) {
	return reverseCross ? n+1-a.pos[x] : a.pos[x];
}

/** 交叉构造使用未折价的真实收益切线。 */
inline double crossReward(int x, int y) {
	if (hunting) return 0;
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
	int position = reverseCross ? n+1-t : t;
	if (reverseCross ? position < max(earliest[x],earliest[y])
					 : position > min(latest[x],latest[y])) return;

	for (int d = 0; d < 2; ++d) {
		if (d && x == y) break;
		int z = d ? y : x;
		if (position < earliest[z] || position > latest[z]) continue;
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

/** 从双排名图恢复一条完整的最优联合路径。 */
bool combine(const Plan& a, const Plan& b, Plan& result) {
	leftParent = &a;
	rightParent = &b;
	reverseCross = pick(2);
	crossRate = hunting ? 1.0 : pressure*scaleValue/budget;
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
 * 对重复出现且机会损失较大的连接设置临时价格。
 * 每次重建均确定性求解完整构造图，精英始终按真实得分比较。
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
	int draws = 4+pick(10);
	for (int k = 0; k < draws; ++k) {
		int i = l+pick(r-l+1);
		int x = a.v[i], y = a.v[i+1];
		double gap = potential[1][x]+potential[0][y]-profit[x][y];
		double inv = max(0.0,density[y]-density[x]);
		double value = ((hunting ? 0.0 : gap)
					  + unit*(.11+.30*uniform()
					  + (hunting ? 2.0 : .29)*inv
					  + .15*support[x][y]/max(1,poolSize)))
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
	toll[x][y] += unit*strength*(.76+.48*uniform());
	return chosen;
}

/** 清除本代价格，保留跨代的协作记忆。 */
void clearCharges() {
	for (auto [x,y] : taxed) {
		toll[x][y] = 0;
		tollCount[x][y] = 0;
	}
	taxed.clear();
}

struct Feedback {
	double success = .22, escape = .18;
};

Feedback feedback[6];

/** 由真实改进率和双亲之外的新连接率分配构造图类型。 */
int chooseMode(int novel, int unchanged, int step) {
	if (!step && pick(100) < 45) return pick(2) ? 4 : 5;
	if (unchanged >= 4 && !pick(3)) return pick(2) ? 2 : 3;
	static constexpr double base[] = {22,25,20,12,10,11};
	double weight[6], total = 0;
	for (int i = 0; i < 6; ++i) {
		weight[i] = base[i]*(.60+1.45*feedback[i].success
							+.60*feedback[i].escape);
		if (novel < 2 && (i == 1 || i == 2)) weight[i] *= 1.32;
		if (hunting && (i == 3 || i == 5)) weight[i] *= 1.43;
		if (n > 260 && i >= 3) weight[i] *= .74;
		total += weight[i];
	}
	double r = total*uniform();
	for (int i = 0; i < 6; ++i)
		if ((r -= weight[i]) <= 0) return i;
	return 5;
}

/** 通过双向费用构造及不同费用权重的收益束建立初始路径库。 */
void initialize() {
	for (int k = 0; k < 6; ++k) {
		if (k && expired()) break;
		admit(construct(k&1,1,k/2,1));
	}
	if (champion.cost > budget) {
		for (int k = 0; k < 4 && !expired(); ++k) {
			admit(construct(k&1,n > 300 ? 12 : BEAM,2,1+k));
			if (champion.cost <= budget) break;
		}
	}
	for (int k = 0; k < 8 && !expired(); ++k) {
		constexpr double factors[] = {.24,.58,1.0,1.58};
		int w = k < 2 ? 1 : n > 350 ? 8 : n > 180 ? 15 : BEAM;
		admit(construct(k&1,w,3,factors[k/2]));
	}
	compact(POP);
	if (champion.cost <= budget) refresh(quality+champion.gain,true);
}

/**
 * 每代先由双排名继承互补连接，再联合解码多张骨架子集图。
 * 新连接不足时增加自由片段，已产生大量新连接时加强骨架协调。
 * 收益、风险和费用最终均按原始公式评价。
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
				refresh(target,abs(target-scaleValue) > .025*scaleValue);
		}

		Plan a = parent();
		if (!hunting && a.cost > budget) a = champion;
		Plan b = partner(a);
		if (!hunting && b.cost > budget) b = champion;
		Plan current = a, best = a;
		int novel = 0, hot = -1;

		bool fresh = pick(100) < (hunting ? 18 : 4);
		if (fresh) {
			int w = pick(5) ? 1 : n > 300 ? 5 : 12;
			int mode = hunting ? (w > 1 ? 2 : pick(3)) : 3;
			Plan seed = construct(pick(2),w,mode,
							pressure*(.25+1.65*uniform()),
							pick(4) ? &a : nullptr);
			if (seed.cost != INF) {
				if (hunting || seed.cost <= budget) current = seed;
				else b = seed;
				if (better(seed,best)) best = seed;
			}
		}
		if (distanceOf(current,b) > 1 && pick(100) < 74 && !expired()) {
			Plan child;
			if (combine(current,b,child) &&
				(hunting || child.cost <= budget)) {
				novel = learn(current,a,b,child,hot);
				current = child;
				if (better(child,best)) best = child;
			}
		}

		int rounds = hunting ? 14+pick(25) :
					 26+pick(max(18,min(170,n/2+22)));
		if (!hunting && stale > 10) rounds += min(95,n/3+6);
		double strength = hunting ? .16+.55*uniform()
								  : .11+.22*uniform();
		double tilt = !hunting && !pick(5) ? 1.07+.33*uniform() : 1.0;
		int unchanged = 0, noBest = 0, charged = 0;
		int warmup = fresh ? 5 : 2+pick(4);
		int cap = max(10,n*(3+pick(7))/10);
		int focus = -1;

		for (int step = 0; step < rounds && !expired(); ++step) {
			if (hunting && champion.cost <= budget) break;
			if (step >= warmup && (unchanged || !pick(4))) {
				int amount = 1+(unchanged >= 3)+(novel == 0 && !pick(4));
				for (int j = 0; j < amount; ++j) {
					focus = charge(current,strength,focus);
					++charged;
				}
			} else if (hot > 0 && pick(100) < 42) {
				focus = hot;
			} else if (!unchanged) {
				focus = -1;
			}

			int mode = chooseMode(novel,unchanged,step);
			Plan child;
			if (!assemble(current,b,mode,focus,tilt,child)) continue;

			bool improved = better(child,current);
			if (better(child,best)) {
				best = child;
				noBest = 0;
			} else {
				++noBest;
			}
			int changed = distanceOf(current,child);
			int escaped = 0;

			if (changed && (hunting || child.cost <= budget)) {
				escaped = learn(current,a,b,child,hot);
				novel = escaped;
				current = child;
				unchanged = 0;
				if (pick(2)) focus = -1;
			} else {
				++unchanged;
				novel = 0;
			}

			Feedback& f = feedback[mode];
			f.success += .035*(double(improved)-f.success);
			double escape = changed ?
				min(1.0,double(escaped)/max(3,changed)) : 0;
			f.escape += .035*(escape-f.escape);

			if (hunting && champion.cost <= budget) break;
			if (unchanged > (hunting ? 9 : 13)) break;
			if (charged >= cap) break;
			if (!hunting && noBest > 16 &&
				current.score < best.score-.016-.018*uniform()) break;

			if (!hunting && step > 5 && !(step%23) && !expired()) {
				Plan crossPlan;
				const Plan& other = pick(2) ? best : b;
				if (combine(current,other,crossPlan) &&
					crossPlan.cost <= budget && better(crossPlan,current)) {
					novel = learn(current,a,b,crossPlan,hot);
					current = crossPlan;
					if (better(current,best)) best = current;
				}
			}
		}

		bool hadCharges = !taxed.empty();
		clearCharges();
		if (hadCharges && !expired() &&
			!(hunting && champion.cost <= budget)) {
			if (distanceOf(current,best) > 3) {
				Plan child;
				if (combine(current,best,child) && better(child,current)) {
					novel = learn(current,a,b,child,hot);
					current = child;
					if (better(child,best)) best = child;
				}
			}
			int passes = 5+pick(6);
			for (int r = 0; r < passes && !expired(); ++r) {
				int mode = r == 0 ? 5 : r == 1 ? 4 :
						   chooseMode(novel,0,r);
				Plan child;
				if (!assemble(current,a,mode,r < 2 ? -1 : hot,1,child))
					continue;
				if (better(child,current)) {
					novel = learn(current,a,b,child,hot);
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
		if (stale >= 35 && poolSize > 4) {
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

/** 小规模实例枚举所有合法拓扑前缀，并用剩余费用下界剪枝。 */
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

/** 启动计时，执行全局构造，输出最佳完整排列。 */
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
		initialize();
		search();
	}

	for (int i = 1; i <= n; ++i)
		printf("%d%c",champion.v[i],i == n ? '\n' : ' ');
	return 0;
}

} // namespace orbit

/** 进入独立求解器。 */
int main() {
	return orbit::run();
}
