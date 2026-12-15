/**
 * 父代 910.125 的五弧搜索与独立降费救援。
 * 新机制：按接缝价格切块，在指派对偶引导下生成新的前缀集合。
 * 每个集合同时跟踪最低可能费用和按原序补全的费用，区分预算两侧。
 * 完整候选回流到 Mosaic，用多个费用价格和未来收益投影保留标签。
 * 风险：有限束宽会漏掉需要较大暂时损失的路径，故限制额外搜索耗时。
 */
#pragma GCC optimize("O3,unroll-loops")
#include <algorithm>
#include <array>
#include <bitset>
#include <chrono>
#include <cmath>
#include <climits>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <utility>
#include <vector>

#ifndef PAIR_PROPOSAL
#define PAIR_PROPOSAL 1
#endif
#ifndef PAIR_RATE
#define PAIR_RATE 9
#endif
#ifndef PAIR_MATES
#define PAIR_MATES 6
#endif
#ifndef PAIR_GAPS
#define PAIR_GAPS 4
#endif

#ifndef SEARCH_MS
#define SEARCH_MS 4500
#endif

#ifndef MOSAIC_CUTS
#define MOSAIC_CUTS 1
#endif
#ifndef MOSAIC_LABELS
#define MOSAIC_LABELS 4
#endif
static_assert(MOSAIC_LABELS>=1 && MOSAIC_LABELS<=4);

namespace routing {
using namespace std;
using ll = long long;
using U64 = uint64_t;
using Clock = chrono::steady_clock;
const auto started = Clock::now();

constexpr int N=504;
constexpr float NEG=-1e20f;
constexpr double deadline=SEARCH_MS*.001;

/** 从程序启动起计时，包含读入和预处理。 */
inline double seconds() {
	return chrono::duration<double>(Clock::now()-started).count();
}

int n,m,Q,L[N],H[N],O[N],P[N],S[N][N],R[N][N];
ll B,c0;
vector<int> out[N],in[N],topo;
bitset<N> before[N],after[N];

unsigned seed=172944199;
inline unsigned rnd() {
	seed^=seed<<13; seed^=seed>>17; seed^=seed<<5;
	return seed;
}
inline int pick(int k) {return (uint64_t(rnd())*k)>>32;}
inline float uniform01() {return (rnd()+1.)*2.3283064365386963e-10;}
float noise[65536];
unsigned short noiseIndex;
inline float gumbel() {return noise[++noiseIndex];}

struct Input {
	char buf[1<<16];
	int k=0,s=0;
	inline int get() {
		if(k==s) k=0,s=int(fread(buf,1,sizeof buf,stdin));
		return k<s?buf[k++]:-1;
	}
	/** 小数直接转为千分单位，避免累计舍入误差。 */
	ll read(bool real=false) {
		int c=get();
		while(c<=32 && c!=-1)c=get();
		ll v=0;
		while(c>='0' && c<='9')v=v*10+c-48,c=get();
		if(!real)return v;
		int d=1000;
		if(c=='.') {
			c=get();
			while(c>='0' && c<='9')v=v*10+c-48,d/=10,c=get();
		}
		return v*d;
	}
} io;

struct Route {
	ll c;
	int g,e;
	int a[N],pos[N],u[N],v[N];

	/** 仅重建次序发生变化的区间。 */
	inline void rebuild(int l,int r) {
		for(int i=l;i<=r;i++) {
			int x=a[i];
			pos[x]=i;
			u[i]=u[i-1]+O[x];
			v[i]=v[i-1]+P[x];
		}
	}

	/** 从原始整数数据精确重算三项目标。 */
	void count() {
		c=c0;g=Q;e=0;
		rebuild(1,n);
		for(int i=1;i<=n;i++) {
			int x=a[i-1],y=a[i];
			c+=1LL*u[i-1]*P[y];
			g+=S[x][y];e+=R[x][y];
		}
	}
	double value() const {return g*exp(-double(c)/B-.000002*e);}
} best,cheap,cur;

double record=-1;

/** 费用最低解和真实得分最高解分别保存。 */
inline void keep(const Route& t) {
	if(t.c<cheap.c)cheap=t;
	if(t.c<=B) {
		double z=t.value();
		if(z>record)best=t,record=z;
	}
}

int fixedCount,openWindows;
bool wide,pinned,repair;

/** 计算传递闭包，并用祖先和后继的窗口收紧每个任务的可用位置。 */
void input() {
	n=int(io.read());
	ll len=io.read();B=io.read();
	for(int i=1;i<=n;i++) {
		Q+=int(io.read(true));
		O[i]=int(io.read());P[i]=int(io.read());
		c0+=len*P[i]+io.read()*O[i];
	}
	for(int i=1;i<=n;i++)for(int j=1;j<=n;j++)S[i][j]=int(io.read(true));
	for(int i=1;i<=n;i++)for(int j=1;j<=n;j++)R[i][j]=int(io.read(true));
	m=int(io.read());
	for(int i=0;i<m;i++) {
		int x=int(io.read()),y=int(io.read());
		out[x].push_back(y);in[y].push_back(x);
	}
	int deg[N]={};
	for(int i=1;i<=n;i++) {
		L[i]=int(io.read());H[i]=int(io.read());
		openWindows+=H[i]-L[i]==n-1;
		deg[i]=int(in[i].size());
		if(!deg[i])topo.push_back(i);
	}
	for(int i=0;i<n;i++) {
		int x=topo[i];
		vector<int> d;
		for(int y:in[x])before[x]|=before[y],before[x].set(y);
		for(int y=1;y<=n;y++)if(before[x][y])d.push_back(L[y]);
		sort(d.begin(),d.end());
		int t=0;
		for(int j:d)t=max(t+1,j);
		L[x]=max(L[x],t+1);
		for(int y:out[x])if(!--deg[y])topo.push_back(y);
	}
	int freedom=0;
	for(int i=n-1;i>=0;i--) {
		int x=topo[i];
		vector<int> d;
		for(int y:out[x])after[x]|=after[y],after[x].set(y);
		for(int y=1;y<=n;y++)if(after[x][y])d.push_back(H[y]);
		sort(d.rbegin(),d.rend());
		int t=n+1;
		for(int j:d)t=min(t-1,j);
		H[x]=min(H[x],t-1);
		fixedCount+=H[x]==L[x];
		pinned|=H[x]==L[x] && L[x]!=1 && H[x]!=n;
		freedom+=H[x]-L[x];
	}
	wide=freedom>.43*n*n;
	cheap.c=LLONG_MAX;
	for(float& x:noise)x=-logf(-logf(min(uniform01(),.9999999f)));
}

/** 独立验证排列、窗口、依赖与增量维护结果。 */
bool legal(const Route& s) {
	int pos[N]={};
	for(int i=1;i<=n;i++) {
		int x=s.a[i];
		if(x<1 || x>n || pos[x] || i<L[x] || i>H[x])return false;
		pos[x]=i;
	}
	for(int i=1;i<=n;i++)for(int y:out[i])if(pos[i]>=pos[y])return false;
	Route t=s;t.count();
	return s.c==t.c && s.g==t.g && s.e==t.e;
}

double priorityPath[2][N];

/** 参数化最长路近似计算有向链的最高密度前缀。 */
void pathPricing(bool rev) {
	for(int k=0;k<=512;k++) {
		double f[N]={};
		for(int i=0;i<n;i++) {
			int x=topo[rev?i:n-1-i];
			double r=0;
			for(int y:rev?in[x]:out[x])r=max(r,f[y]);
			double a=rev?O[x]:5.*P[x],b=rev?5.*P[x]:O[x];
			f[x]=r+512*a-k*(a+b);
			if(f[x]>=0)priorityPath[rev][x]=k/512.;
		}
	}
}

/** 正反向构造，在最早饱和的截止日前选择可执行任务。 */
void construct(bool rev,int mode) {
	int lb[N],ub[N],cnt[N]={},deg[N];
	bool used[N]={};
	Route t{};
	for(int i=1;i<=n;i++) {
		lb[i]=rev?n+1-H[i]:L[i];
		ub[i]=rev?n+1-L[i]:H[i];
		++cnt[ub[i]];
		deg[i]=int(rev?out[i].size():in[i].size());
	}
	int last=0;
	for(int k=1;k<=n;k++) {
		int end=k,space=1;
		while(end<n && (space-=cnt[end])>0)++end,++space;
		int x=0;
		double top=-1e100;
		for(int y=1;y<=n;y++)if(!used[y] && !deg[y] && lb[y]<=k && ub[y]<=end) {
			int i=rev?y:last,j=rev?last:y;
			double ratio=double(P[y])/(P[y]+O[y]*.2)*(rev?-1:1);
			double edge=(S[i][j]-.000002*(Q+85000.*n)*R[i][j])*1e-5;
			double val;
			if(mode==0)val=ratio;
			else if(mode==1)val=-ub[y]+.5*ratio;
			else if(mode==2)val=edge+ratio*1.45;
			else if(mode==3)val=edge;
			else if(mode==4)val=rev?y:-y;
			else if(mode==5)val=priorityPath[rev][y]+.001*ratio;
			else val=priorityPath[rev][y]+edge*(mode==6?.075:.37);
			if(val>top)top=val,x=y;
		}
		if(!x)return;
		t.a[rev?n+1-k:k]=last=x;
		used[x]=true;--cnt[ub[x]];
		for(int y:rev?in[x]:out[x])--deg[y];
	}
	t.count();keep(t);
}

unsigned exactVisits;
bool exactExpired;

/** 小规模实例直接枚举可行拓扑序。 */
void exact(int k,ll c,int len,bitset<N> used) {
	if(c>B || exactExpired)return;
	if(!(++exactVisits&16383) && seconds()>=deadline-.003) {
		exactExpired=true;
		return;
	}
	if(k>n) {cur.count();keep(cur);return;}
	for(int i=1;i<=n;i++)if(!used[i] && L[i]<=k && H[i]>=k && (before[i]&~used).none()) {
		cur.a[k]=i;used[i]=1;
		exact(k+1,c+1LL*len*P[i],len+O[i],used);
		used[i]=0;
	}
}

/** 用子集费用动态规划寻找小规模预算内首解。 */
void minimumDP() {
	int size=1<<n;
	vector<ll> d(size,LLONG_MAX);
	vector<int> parent(size),sum(size);
	d[0]=c0;
	for(int s=1;s<size;s++)sum[s]=sum[s&(s-1)]+O[1+__builtin_ctz(s)];
	int need[N]={};
	for(int i=1;i<=n;i++)need[i]=int(before[i].to_ulong()>>1);
	for(int s=0;s<size;s++)if(d[s]<=B) {
		int k=__builtin_popcount(s)+1;
		for(int rem=(size-1)^s;rem;rem&=rem-1) {
			int i=__builtin_ctz(rem)+1;
			if((need[i]&~s) || k<L[i] || k>H[i])continue;
			int t=s|(1<<(i-1));
			ll z=d[s]+ll(sum[s])*P[i];
			if(z<d[t])d[t]=z,parent[t]=i;
		}
	}
	if(d.back()<=B) {
		int t=size-1;
		for(int i=n;i>0;i--)cur.a[i]=parent[t],t^=1<<(parent[t]-1);
		cur.count();keep(cur);
	}
}

constexpr int K=24;
struct List {int size,to[K];};
List go[N],backTo[N];
float loss[N][N],original[N][N];
double scale,slope,mult=1,price;
int quality;

/** 对弧做行列减价，估计断开端口的机会成本，并生成双向候选表。 */
void market(const Route& t) {
	static float kernel[N][N],score[N][N];
	int cnt=0;
	double sum=0,sq=0;
	quality=max(1,t.g);
	for(int i=0;i<=n;i++)for(int j=0;j<=n;j++) {
		bool ok=!i?j && L[j]==1:!j?H[i]==n:
			i!=j && L[i]+1<=H[j] && H[i]+1>=L[j] &&
			!before[i][j] && (after[i]&before[j]).none();
		float w=float(S[i][j]-.000002*quality*R[i][j]);
		score[i][j]=ok?w:NEG;
		if(ok && i && j)++cnt,sum+=w,sq+=double(w)*w;
	}
	cnt=max(1,cnt);
	double mean=double(t.u[n])*t.v[n]/n/n;
	scale=max({10.,sqrt(max(0.,sq/cnt-pow(sum/cnt,2))),quality*mean*3/B});
	slope=quality/scale/B;
	if(repair)scale=1e30,slope=1/max(1.,mean);
	float row[N]={},col[N]={},maxRow[N]={};
	for(int i=0;i<=n;i++) {
		float high=NEG;
		for(int j=0;j<=n;j++)if(score[i][j]>NEG/2) {
			float cost=0;
			if(i && j) {
				int a=t.pos[i],b=t.pos[j],l=min(a,b),r=max(a,b)-1;
				auto delta=[&](int h) {
					ll u=t.u[h],v=t.v[h];
					return (u-t.u[a])*P[i]-(v-t.v[a])*O[i]
						 +(u-t.u[b])*P[j]-(v-t.v[b])*O[j];
				};
				ll d=min({delta(l),delta(r),delta((l+r)/2)});
				if(a>b)d+=1LL*O[i]*P[j]-1LL*O[j]*P[i];
				cost=float(clamp(d*slope,-.18,1.65)+(wide?.0016:.005)*abs(b-a-1));
			}
			score[i][j]=float(score[i][j]/scale)-cost;
			high=max(high,score[i][j]);
		}
		maxRow[i]=high;
		for(int j=0;j<=n;j++) {
			float d=(score[i][j]-high)*8;
			kernel[i][j]=d<-30?0:expf(d);
		}
		col[i]=1;
	}
	for(int k=0;k<9;k++) {
		float tmp[N]={};
		for(int i=0;i<=n;i++) {
			float z=0;
			for(int j=0;j<=n;j++)z+=kernel[i][j]*col[j];
			row[i]=1/max(z,1e-19f);
			for(int j=0;j<=n;j++)tmp[j]+=kernel[i][j]*row[i];
		}
		for(int j=0;j<=n;j++)col[j]=1/max(tmp[j],1e-19f);
	}
	for(int i=0;i<=n;i++) {
		row[i]=maxRow[i]-.125f*logf(row[i]);
		col[i]=-.125f*logf(col[i]);
	}
	for(int i=0;i<=n;i++)for(int j=0;j<=n;j++) {
		loss[i][j]=original[i][j]=repair?0:
			float(row[i]+col[j]-(S[i][j]-.000002*quality*R[i][j])/scale);
		score[i][j]-=row[i]+col[j];
	}
	for(int x=0;x<=n;x++)for(int rev=0;rev<2;rev++) {
		pair<float,int> rank[N];
		List& list=rev?backTo[x]:go[x];
		int k=0;
		for(int y=0;y<=n;y++) {
			float z=rev?score[y][x]:score[x][y];
			if(z>NEG/2)rank[k++]={-z,y};
		}
		list.size=min(k,K);
		partial_sort(rank,rank+list.size,rank+k);
		for(int i=0;i<list.size;i++)list.to[i]=rank[i].second;
	}
}

// 三切口旋转与任意长度四切口交换共享一种表示。
// 原次序 A B C 变成 C B A，各段内部不变。
struct Move {
	int a,b,c,d;
#if PAIR_PROPOSAL
	// kind=0: original block move; kind=1: extract a,b and insert after c.
	// The payload is positional in the immutable parent route of this Arc.
	int kind=0;
#endif

	inline ll charge(const Route& t) const {
#if PAIR_PROPOSAL
		if(kind) {
			int x=t.a[a],y=t.a[b];
			auto shift=[&](int p,int z) {
				return 1LL*(t.u[c]-t.u[p])*P[z]
					 -1LL*(t.v[c]-t.v[p])*O[z];
			};
			ll fix=1LL*O[x]*P[y]-1LL*O[y]*P[x];
			return shift(a,x)+shift(b,y)+fix*(1+(a<b)-(c<b)-(c>=a));
		}
#endif
		return 1LL*(t.u[d]-t.u[b])*(t.v[c]-t.v[a])
			  -1LL*(t.v[d]-t.v[b])*(t.u[c]-t.u[a]);
	}

	/** 检查跨段依赖和每段的统一位置偏移。 */
	bool ok(const Route& t) const {
#if PAIR_PROPOSAL
		if(kind) {
			if(a<1 || a>n || b<1 || b>n || abs(a-b)<2 ||
			   c<0 || c>n || c==a || c==b || c+1==a || c+1==b)return false;
			int x=t.a[a],y=t.a[b],q=c+1-(c>=a)-(c>=b);
			if(q<L[x] || q>H[x] || q+1<L[y] || q+1>H[y])return false;
			auto where=[&](int z) {
				if(z==x)return q;
				if(z==y)return q+1;
				int k=t.pos[z];
				return k-(k>a)-(k>b)+2*(k>c);
			};
			// All other tasks retain their mutual order.
			for(int z:in[x])if(where(z)>=q)return false;
			for(int z:out[x])if(where(z)<=q)return false;
			for(int z:in[y])if(where(z)>=q+1)return false;
			for(int z:out[y])if(where(z)<=q+1)return false;
			if(openWindows<n)for(int k=min({a,b,c+1});k<=max({a,b,c});k++) {
				int z=t.a[k],p=where(z);
				if(p<L[z] || p>H[z])return false;
			}
			return true;
		}
#endif
		if(b==c) {
			bool left=b-a<=d-c;
			if(left || openWindows!=n)
				for(int i=a+1;i<=b;i++) {
					int x=t.a[i];
					if(H[x]<i+d-c)return false;
					if(left)for(int y:out[x])if(t.pos[y]>b && t.pos[y]<=d)return false;
				}
			if(!left || openWindows!=n)
				for(int i=c+1;i<=d;i++) {
					int x=t.a[i];
					if(L[x]>i-b+a)return false;
					if(!left)for(int y:in[x])if(t.pos[y]>a && t.pos[y]<=c)return false;
				}
		} else {
			for(int i=a+1;i<=b;i++) {
				int x=t.a[i];
				if(H[x]<i+d-b)return false;
				for(int y:out[x])if(t.pos[y]>b && t.pos[y]<=d)return false;
			}
			for(int i=c+1;i<=d;i++) {
				int x=t.a[i];
				if(L[x]>i-c+a)return false;
				for(int y:in[x])if(t.pos[y]>a && t.pos[y]<=c)return false;
			}
			int shift=d-c-b+a;
			if(shift>0) {
				for(int i=b+1;i<=c;i++)if(i+shift>H[t.a[i]])return false;
			} else if(shift<0) {
				for(int i=b+1;i<=c;i++)if(i+shift<L[t.a[i]])return false;
			}
		}
		return true;
	}

	template<class F> inline void arcs(F f) const {
#if PAIR_PROPOSAL
		if(kind) {
			// old l->x,x->r,u->y,y->v,b->c becomes
			//     l->r,u->v,b->x,x->y,y->c (five distinct cut positions).
			f(a-1,a);f(b-1,b);f(c,a-1);f(a,b-1);f(b,c);
			return;
		}
#endif
		f(a,c);f(b,d);f(d,b==c?a:b);
		if(b!=c)f(c,a);
	}

	/** 更新受影响的弧和费用，再执行实际的块置换。 */
	void play(Route& t) const {
		t.c+=charge(t);
		arcs([&](int i,int j) {
			int x=t.a[i],y=t.a[i+1],z=t.a[j+1];
			t.g+=S[x][z]-S[x][y];t.e+=R[x][z]-R[x][y];
		});
#if PAIR_PROPOSAL
		if(kind) {
			int x=t.a[a],y=t.a[b];
			int first=min({a,b,c+1}),last=max({a,b,c});
			int temp[N],size=0;
			for(int k=first-1;k<=last;k++) {
				if(k>=first && k!=a && k!=b)temp[size++]=t.a[k];
				if(k==c)temp[size++]=x,temp[size++]=y;
			}
			memcpy(t.a+first,temp,(last-first+1)*sizeof(int));
			t.rebuild(first,last);
#ifdef CHECK
			if(size!=last-first+1 || !legal(t))abort();
#endif
			return;
		}
#endif
		if(b==c)rotate(t.a+a+1,t.a+b+1,t.a+d+1);
		else if(b-a==d-c)swap_ranges(t.a+a+1,t.a+b+1,t.a+c+1);
		else {
			int temp[N];
			int ka=b-a,kb=c-b,kc=d-c;
			memcpy(temp,t.a+c+1,kc*sizeof(int));
			memcpy(temp+kc,t.a+b+1,kb*sizeof(int));
			memcpy(temp+kc+kb,t.a+a+1,ka*sizeof(int));
			memcpy(t.a+a+1,temp,(d-a)*sizeof(int));
		}
		t.rebuild(a+1,d);
#ifdef CHECK
		if(!legal(t))abort();
#endif
	}
};

constexpr int Width=4,Limit=32;
struct Arc {
	Move move;
	float key,gain;
	int port;
};
struct Node {
	Route t;
	Arc next[Width];
	int root;
	float gain;
} node[Limit];

unsigned removed[N][N],lineage[Limit];
int previous[N];
float heat,credit;
int radius,band,thin,cap,active;
bool farStep,hot;
float target;
Arc answer;
int winner;
int splitRate;

struct Search {
	const Route& t;
	Node& state;
	int h;
	Search(const Route& t,Node& state,int h):t(t),state(state),h(h) {}
	struct Side {float prev,to,from;int u,v;};
	Side side[N];
	unsigned char ready[N];
	short lo[N],hi[N];
	int low,high,count=0;
	float base,threshold=NEG,amp=.033f+.58f*heat;
	unsigned mask;

	inline float old(int i) const {return loss[t.a[i]][t.a[i+1]];}

	/** 复用相对根切口的弧代价和两个前缀差。 */
	inline Side& use(int i) {
		if(!(ready[i]&1)) {
			ready[i]|=1;
			side[i]={old(i),loss[t.a[h]][t.a[i+1]],loss[t.a[i]][t.a[h+1]],
					 t.u[i]-t.u[h],t.v[i]-t.v[h]};
		}
		return side[i];
	}

	inline const Side& nearby(int i) {
		if(i<low || i>high) {
			if(i<low)low=i;else high=i;
			side[i]={old(i),loss[t.a[h]][t.a[i+1]],loss[t.a[i]][t.a[h+1]],
					 t.u[i]-t.u[h],t.v[i]-t.v[h]};
		}
		return side[i];
	}

	/** 每个分支保留少量具有不同后续修复机会的移动。 */
	inline void store(Move move,float key,float gain,int port) {
		auto a=state.next;
		int k=min(count,Width-1);
		while(k && a[k-1].key<key)a[k]=a[k-1],--k;
		a[k]={move,key,gain,port};
		if(count<Width)++count;
		if(count==Width)threshold=a[Width-1].key;
	}

	/** 枚举三切口旋转，允许下一层继续修复最昂贵的新接缝。 */
	template<bool checked>
	[[gnu::always_inline]] inline void triangle(int i,int j,const Side& u,const Side& v) {
		float x=u.to,y=loss[t.a[i]][t.a[j+1]],z=v.from;
		ll dc=1LL*v.u*u.v-1LL*v.v*u.u;
		float gain=base+u.prev+v.prev-x-y-z-float(dc*price);
		float close=gain+(hot?heat*gumbel():0);
		float worst=max({0.f,x,y,z});
		float key=gain+credit*worst+amp*gumbel();
		if(close<=answer.key && key<=threshold)return;
		int a=t.a[h],b=t.a[i],c=t.a[j];
		bool undo=(removed[a][t.a[i+1]]|removed[b][t.a[j+1]]|
				   removed[c][t.a[h+1]])&mask;
		if(undo && (gain<=.00001f || close<=answer.key))return;
		Move move=h<i?(i<j?Move{h,i,i,j}:Move{j,h,h,i}):Move{i,j,j,h};
		if(!checked && !move.ok(t))return;
		if(close>answer.key) {
			winner=active;answer={move,close,gain,0};threshold=-NEG;
		}
		if(!undo && key>threshold)store(move,key,gain,x==worst?a:y==worst?b:c);
	}

	/** 完整四切口交换，两个交叉的端口对共同决定收益。 */
	template<bool checked>
	inline void four(int a,int b,int c,int d) {
		int x=t.a[a],y=t.a[b],u=t.a[c],v=t.a[d];
		float w0=loss[x][t.a[c+1]],w1=loss[y][t.a[d+1]];
		float w2=loss[u][t.a[a+1]],w3=loss[v][t.a[b+1]];
		Move move{a,b,c,d};
		float gain=state.gain+old(a)+old(b)+old(c)+old(d)
				  -w0-w1-w2-w3-float(move.charge(t)*price);
		float close=gain+(hot?heat*gumbel():0);
		float worst=max(max(w0,w1),max(w2,w3));
		float key=gain+credit*max(0.f,worst)+amp*gumbel();
		if(close<=answer.key && key<=threshold)return;
		bool undo=(removed[x][t.a[c+1]]|removed[y][t.a[d+1]]|
				   removed[u][t.a[a+1]]|removed[v][t.a[b+1]])&mask;
		if(undo && (gain<=.00001f || close<=answer.key))return;
		if(!checked && !move.ok(t))return;
		if(close>answer.key) {
			winner=active;answer={move,close,gain,0};threshold=-NEG;
		}
		if(!undo && key>threshold)
			store(move,key,gain,worst==w0?x:worst==w1?y:worst==w2?u:v);
	}

	inline void bridge(int a,int c,int len) {
		int b=a+len,d=c+len;
		if(a<0 || d>n || b>=c)return;
		if(H[t.a[a+1]]<=c || L[t.a[c+1]]>a+1)return;
		four<false>(a,b,c,d);
	}

#if PAIR_PROPOSAL
	// The five-arc move is ranked and accepted exactly like triangle/four.
	// No secondary annealing decision, nested tree or temporary trajectory.
	inline void pairCandidate(int x,int y,int gap) {
		if(!x || !y)return;
		int i=t.pos[x],j=t.pos[y];
		if(abs(i-j)<2 || gap==i || gap==j || gap+1==i || gap+1==j)return;
		int q=gap+1-(gap>=i)-(gap>=j);
		if(q<L[x] || q>H[x] || q+1<L[y] || q+1>H[y])return;
		Move move{i,j,gap,0,1};
		float gain=state.gain-float(move.charge(t)*price),worst=0;
		int port=t.a[gap];
		unsigned undo=0;
		move.arcs([&](int a,int b) {
			int u=t.a[a],v=t.a[b+1];
			float w=loss[u][v];
			gain+=old(a)-w;
			if(w>worst)worst=w,port=u;
			undo|=removed[u][v]&mask;
		});
		float close=gain+(hot?heat*gumbel():0);
		float key=gain+credit*worst+amp*gumbel();
		if(close<=answer.key && key<=threshold)return;
		if(undo && (gain<=.00001f || close<=answer.key))return;
		if(!move.ok(t))return;
		if(close>answer.key) {
			winner=active;answer={move,close,gain,0};threshold=-NEG;
		}
		if(!undo && key>threshold)store(move,key,gain,port);
	}

	void pairProposals() {
		auto trial=[&](int x,int y) {
			if(!x || !y || abs(t.pos[x]-t.pos[y])<2)return;
			for(int k=0;k<min(PAIR_GAPS,go[y].size);k++) {
				int z=go[y].to[k];
				pairCandidate(x,y,z?t.pos[z]-1:n);
			}
			for(int k=0;k<min(PAIR_GAPS,backTo[x].size);k++)
				pairCandidate(x,y,t.pos[backTo[x].to[k]]);
			pairCandidate(x,y,(t.pos[x]+t.pos[y])/2);
		};
		int x=t.a[h],y=t.a[h+1];
		for(int k=0;k<min(PAIR_MATES,go[x].size);k++)trial(x,go[x].to[k]);
		for(int k=0;k<min(PAIR_MATES,backTo[y].size);k++)trial(backTo[y].to[k],y);
	}
#endif

	/** 连续扩张两段，遇到首个不可跨越的任务就截断。 */
	template<bool rev,bool center> void local() {
		static unsigned stamp,blocked[N];
		int bound=n;
		++stamp;
		int size=(rev || center)?h:n-h;
		for(int q=1;q<=size;q++) {
			int k=(rev || center)?h-q+1:h+q;
			int x=t.a[k];
			bound=min(bound,rev?k-L[x]:H[x]-k);
			if(!bound)break;
			for(int y:rev?in[x]:out[x])blocked[y]=stamp;
			int range=center?n-h:size-q;
			range=min({range,bound,q<=thin?n:q<=radius?radius:thin});
			int fixed=rev || center?h-q:h+q;
			const Side& e=nearby(fixed);
			for(int r=1;r<=range;r++) {
				int j=center?h+r:rev?h-q-r+1:h+q+r;
				int y=t.a[j];
				if((rev?H[y]-j:j-L[y])<q || blocked[y]==stamp)break;
				int other=rev?j-1:j;
				const Side& f=nearby(other);
				if(rev || center)triangle<true>(other,fixed,f,e);
				else triangle<true>(fixed,other,e,f);
			}
			if(q>=radius && thin==0)break;
		}
	}

	inline int cut(int y) const {return y?t.pos[y]-1:n;}

	/** 缓存旋转中心两侧任务最早和最晚能到达的位置。 */
	inline bool possible(int a,int b,int c) {
		if(!(ready[b]&2)) {
			int x=t.a[b],y=t.a[b+1],l=L[y]-1,r=H[x];
			for(int z:in[y])l=max(l,t.pos[z]);
			for(int z:out[x])r=min(r,t.pos[z]-1);
			lo[b]=short(l);hi[b]=short(r);ready[b]|=2;
		}
		return a>=lo[b] && c<=hi[b];
	}

	inline void extra(int i,int j) {
		if(unsigned(i)>unsigned(n) || unsigned(j)>unsigned(n))return;
		if(abs(i-h)<=radius && abs(j-h)<=radius)return;
		int a,b,c;
		if(i>h && j>i)a=h,b=i,c=j;
		else if(j<h && i>h)a=j,b=h,c=i;
		else if(i<j && j<h)a=i,b=j,c=h;
		else return;
		if(m*3>=n && !possible(a,b,c))return;
		triangle<false>(i,j,use(i),use(j));
	}

	/** 从双向候选表挑选替换后净代价较低的远端切口。 */
	template<bool rev> int wing(int *v,int k) {
		List& p=rev?backTo[t.a[h+1]]:go[t.a[h]];
		pair<float,int> q[K];
		int last=0;
		for(int j=0;j<p.size;j++) {
			int x=p.to[j],i=rev?t.pos[x]:cut(x);
			if(i==h)continue;
			Side& a=use(i);
			float d=(rev?a.from:a.to)-a.prev*.68f+.0018f*abs(i-h)+.01f*j;
			q[last++]={d,i};
		}
		k=min(k,last);
		if(last>k)nth_element(q,q+k,q+last);
		for(int i=0;i<k;i++)v[i]=q[i].second;
		return k;
	}

	void remote() {
		int l[K],r[K];
		int k=active?5:7;
		int nl=wing<false>(l,k),nr=wing<true>(r,k);
		for(int a=0;a<nl;a++) {
			int i=l[a];
			for(int b=0;b<nr;b++)extra(i,r[b]);
			List& adj=go[t.a[i]];
			for(int b=0;b<min(9,adj.size);b++)extra(i,cut(adj.to[b]));
			for(int z=1;z<=5;z++)extra(i,i+z),extra(i,h-z);
		}
		for(int b=0;b<nr;b++) {
			int j=r[b];
			List& adj=backTo[t.a[j+1]];
			for(int a=0;a<min(9,adj.size);a++)extra(t.pos[adj.to[a]],j);
			for(int z=1;z<=5;z++)extra(j-z,j),extra(h+z,j);
		}
	}

	// 新机制一：先交换两条弧形成暂时分离的子环。
	// 固定子环的两个切口 a,c，再联合寻找交叉切口 b,d。
	// 中间无需构造可行排列，因此能一次跨过普通旋转的障碍。
	template<bool rev> void split(int a,int c) {
		int w=c-a;
		if(w<2 || c>=n)return;
		auto task=[&](int i){return t.a[rev?n+1-i:i];};
		auto pos=[&](int x){return rev?n+1-t.pos[x]:t.pos[x];};
		auto early=[&](int i,int x){return rev?H[x]-(n+1-i):i-L[x];};
		auto late=[&](int i,int x){return rev?n+1-i-L[x]:H[x]-i;};

		// C 整体左移 w 位。依赖和窗口共同限制其最大长度。
		int ext=min(n-c,5+190/w);
		ext=min(ext,active?20:35);
		int right=0;
		for(int z=1;z<=ext;z++) {
			int i=c+z,x=task(i);
			if(early(i,x)<w)break;
			bool fail=false;
			for(int y:rev?out[x]:in[x]) {
				int p=pos(y);
				if(p>a && p<=c){fail=true;break;}
			}
			if(fail)break;
			right=z;
		}
		if(!right)return;

		int slack[N],bound=n;
		for(int i=a+1;i<c;i++) {
			int x=task(i);
			slack[i]=bound=min(bound,late(i,x));
		}
		int first=n+1,leftSlack=n,rightSlack=n;
		for(int b=c-1;b>a;b--) {
			int i=b+1,x=task(i);
			leftSlack=min(leftSlack,early(i,x));
			rightSlack=min(rightSlack,late(i,x));
			for(int y:rev?out[x]:in[x]) {
				int p=pos(y);
				if(p>a)first=min(first,p);
			}
			// B 内任务的所有区间内前驱都必须留在 B。
			if(first<=b)continue;
			int lo=max(1,b-a-leftSlack);
			int hi=min({right,slack[b]-(c-b),b-a+rightSlack});
			for(int z=lo;z<=hi;z++) {
				int d=c+z;
				if constexpr(rev)four<true>(n-d,n-c,n-b,n-a);
				else four<true>(a,b,c,d);
			}
		}
	}

	/** 按两条对接弧的联合代价选择子环，同时保留随机探索。 */
	void doubleExchange() {
		int span=active?12+pick(15):17+pick(27);
		int pivot=-1,second=-1;
		float high=NEG,next=NEG;
		float temp=.13f+heat*.67f;
		auto consider=[&](int i) {
			int a=min(i,h),c=max(i,h);
			if(c-a<2 || c-a>96 || (a==0 && c==n))return;
			if(before[t.a[c]][t.a[a+1]])return;
			bool right=c<n && L[t.a[c+1]]<=a+1;
			bool left=a>0 && H[t.a[a]]>=c;
			if(!right && !left)return;
			Side& e=use(i);
			float z=e.prev-e.to-e.from+.44f*max({0.f,e.to,e.from})
				   -.005f*(c-a)+temp*gumbel();
			if(z>high)second=pivot,next=high,pivot=i,high=z;
			else if(z>next && i!=pivot)next=z,second=i;
		};
		for(int i=max(0,h-span);i<=min(n,h+span);i++)consider(i);
		if(!active || farStep) {
			List& l=go[t.a[h]];
			List& r=backTo[t.a[h+1]];
			for(int j=0;j<min(7,l.size);j++)consider(cut(l.to[j]));
			for(int j=0;j<min(7,r.size);j++)consider(t.pos[r.to[j]]);
		}
		auto expand=[&](int i) {
			if(i<0)return;
			int a=min(h,i),c=max(h,i);
			split<false>(a,c);
			split<true>(n-c,n-a);
		};
		expand(pivot);
		if(!active && second!=pivot && !pick(3))expand(second);
	}

	/** 组合三切口、子环重接和固定槽交换三类邻域。 */
	void enumerate() {
		for(Arc& a:state.next)a.key=NEG;
		threshold=active+1<cap?-.930001f-heat*8:-NEG;
		low=high=h;
		mask=lineage[active];
		base=state.gain+old(h);
		local<false,false>();local<true,false>();local<false,true>();
		bool dual=pick(100)<(active?splitRate/2:splitRate);
		if(farStep || dual) {
			memset(ready,0,n+1);
			if(low<h)memset(ready+low,1,h-low);
			if(high>h)memset(ready+h+1,1,high-h);
			if(farStep)remote();
			if(dual)doubleExchange();
		}
		if(band) {
			int size=pinned && !active?3:2;
			for(int i=max(0,h-band);i<=min(n,h+band);i++) {
				int a=min(h,i),c=max(h,i);
				for(int len=1;len<=size;len++)bridge(a,c,len),bridge(a-len,c-len,len);
			}
			List& p=go[t.a[h]];
			for(int i=0;i<min(8,p.size);i++) {
				int j=cut(p.to[i]),a=min(h,j),c=max(h,j);
				bridge(a,c,1);bridge(a-1,c-1,1);
			}
		}
#if PAIR_PROPOSAL
		if(!repair && !hot && !active && !pick(PAIR_RATE))pairProposals();
#endif
	}
};

/** 最佳优先展开未修复的接缝，每条分支独立继承禁忌弧。 */
bool tree(int h,int depth) {
	cap=depth;
	// 根直接引用当前解，只有真正展开的分支需要复制排列。
	node[0].root=cur.a[h];
	node[0].gain=0;
	target=heat*(hot?gumbel():logf(uniform01()));
	answer.key=target;
	noiseIndex=static_cast<unsigned short>(rnd());
	// Up to five original arcs are removed by each pair proposal.
#if PAIR_PROPOSAL
	int undoX[5*Limit],undoY[5*Limit],size=0;
#else
	int undoX[4*Limit],undoY[4*Limit],size=0;
#endif
	for(active=0;active<cap;active++) {
		Node& u=node[active];
		const Route& route=active?u.t:cur;
		Search s{route,u,route.pos[u.root]};
		s.enumerate();
		if(answer.key>target || active+1==cap)break;
		float priority=NEG;
		int parent=-1;
		for(int i=0;i<=active;i++)if(node[i].next[0].key>priority)
			priority=node[i].next[0].key,parent=i;
		if(parent<0 || priority<-.93f-heat*8)break;
		Node& p=node[parent];
		Arc v=p.next[0];
		for(int i=1;i<Width;i++)p.next[i-1]=p.next[i];
		p.next[Width-1].key=NEG;
		Node& child=node[active+1];
		const Route& source=parent?p.t:cur;
		child.t=source;child.root=v.port;child.gain=v.gain;
		unsigned bit=1u<<(active+1);
		lineage[active+1]=lineage[parent]|bit;
		v.move.arcs([&](int i,int) {
			int x=source.a[i],y=source.a[i+1];
			removed[x][y]|=bit;
			undoX[size]=x;undoY[size]=y;++size;
		});
		v.move.play(child.t);
		keep(child.t);
	}
	for(int i=0;i<size;i++)removed[undoX[i]][undoY[i]]=0;
	if(answer.key<=target)return false;
	if(winner)cur=node[winner].t;
	answer.move.play(cur);
	keep(cur);
	return true;
}

namespace Mosaic {
constexpr int W=18,Extra=6,All=W+Extra,Cap=MOSAIC_LABELS;
constexpr int MaxTrace=N*All*All*Cap+8;
struct Trace {int prev,x;};
struct Cell {
	ll c;
	int g,e,id,last;
};
struct State {
	U64 key;
	int sum,output,size;
	ll tail;
	int future;
	Cell cell[All*Cap];
};
Route pool[All],archive[Extra];
int size,archived,writeAt;
U64 salt[N];
Trace trace[MaxTrace];
State layer[2][All];

/** 保存切块搜索产生的竞争路径，允许超支路径参与后续拼接。 */
void remember(const Route& t) {
	for(int i=0;i<archived;i++)
		if(t.c==archive[i].c && t.g==archive[i].g && t.e==archive[i].e)return;
	archive[writeAt]=t;
	writeAt=(writeAt+1)%Extra;
	archived=min(Extra,archived+1);
}

/** 固定任务指纹，不消耗主搜索的随机序列。 */
void init() {
	for(int i=1;i<=n;i++) {
		U64 z=U64(i)*0x9e3779b97f4a7c15ULL;
		z=(z^(z>>30))*0xbf58476d1ce4e5b9ULL;
		z=(z^(z>>27))*0x94d049bb133111ebULL;
		salt[i]=z^(z>>31);
	}
}

/** 采样完整可行轨迹，保留最后一个位置给全局最优解。 */
inline void sample(const Route& t) {
	if(size<W-1)pool[size++]=t;
}

/** 用未来收益的二阶近似、费用切线和预算容量选择互补标签。 */
bool fuse(double end,double lambda) {
	if(size<2)return false;
	pool[size++]=best;
	for(int i=0;i<archived;i++)pool[size++]=archive[i];
	int count=size;
	size=0;
	U64 keys[All]={};
	int sums[All]={},output[All]={},future[All];
	ll tail[All];
	for(int k=0;k<count;k++) {
		tail[k]=pool[k].c-c0;
		future[k]=pool[k].g-Q;
	}
	int used=1,prevCount=1;
	State& start=layer[0][0];
	start.key=0;start.sum=start.output=0;start.size=1;
	start.cell[0]={c0,Q,0,0,0};
	double g0=max(1,best.g),mu=g0/B,rho=g0*.000002;
	bool tight=best.c>.992*B || lambda>1.001;
	int modes=min(Cap,tight?4:2);
	double premium=mu*(max(1.22,lambda)-1.);
	double high=record;
	int finish=0;
	for(int i=1;i<=n;i++) {
		if(!(i&15) && seconds()>=end)return false;
		State *prev=layer[(i-1)&1],*next=layer[i&1];
		int nextCount=0;
		for(int k=0;k<count;k++) {
			int x=pool[k].a[i];
			tail[k]-=1LL*output[k]*P[x];
			future[k]-=S[pool[k].a[i-1]][x];
			keys[k]^=salt[x];sums[k]+=x;output[k]+=O[x];
			int j=0;
			while(j<nextCount && (next[j].key!=keys[k] ||
				  next[j].sum!=sums[k] || next[j].output!=output[k]))++j;
			if(j==nextCount) {
				State& s=next[nextCount++];
				s.key=keys[k];s.sum=sums[k];s.output=output[k];s.size=0;
				s.tail=tail[k];s.future=future[k];
			} else if(tail[k]<next[j].tail) {
				next[j].tail=tail[k];next[j].future=future[k];
			}
		}
		for(int b=0;b<nextCount;b++) {
			State& dest=next[b];
			ll allowance=B-dest.tail;
			for(int a=0;a<prevCount;a++) {
				const State& src=prev[a];
				int x=dest.sum-src.sum;
				if(unsigned(x-1)>=unsigned(n) || (src.key^salt[x])!=dest.key)continue;
				if(i<L[x] || i>H[x] || src.output+O[x]!=dest.output)continue;
				if(!src.size)continue;
				ll fee=1LL*src.output*P[x];
				Cell chosen[4];
				double top[4]={-1e100,-1e100,-1e100,-1e100};
				for(int j=0;j<src.size;j++) {
					const Cell& c=src.cell[j];
					ll cost=c.c+fee;
					if(cost>B)continue;
					int g=c.g+S[c.last][x],e=c.e+R[c.last][x];
					if(i==n) {
						double z=g*exp(-double(cost)/B-.000002*e);
						if(z>high && used<MaxTrace) {
							high=z;finish=used;
							trace[used++]={c.id,x};
						}
						continue;
					}
					Cell t{cost,g,e,c.id,x};
					if(src.size==1) {
						chosen[0]=t;top[0]=0;
						break;
					}
					double v=g-rho*e-mu*cost;
					double error=g+dest.future-g0;
					double projected=v-.5*error*error/g0;
					double values[4]={v,tight?v-premium*cost:projected,
									  cost<=allowance?projected:-1e100,-double(cost)};
					for(int z=0;z<modes;z++)if(values[z]>top[z]) {
						top[z]=values[z];chosen[z]=t;
					}
				}
				for(int z=0;z<modes;z++)if(top[z]>-1e99) {
					bool duplicate=false;
					for(int q=0;q<z;q++)if(top[q]>-1e99 &&
						chosen[q].id==chosen[z].id)duplicate=true;
					if(duplicate)continue;
					if(used>=MaxTrace || dest.size>=All*Cap)return false;
					Cell t=chosen[z];
					trace[used]={t.id,x};
					t.id=used++;
					dest.cell[dest.size++]=t;
				}
			}
		}
		prevCount=nextCount;
	}
	if(!finish)return false;
	Route t{};
	for(int i=n;i>=1;i--) {
		if(!finish)return false;
		t.a[i]=trace[finish].x;
		finish=trace[finish].prev;
	}
	t.count();
	if(t.c>B || !legal(t))return false;
	double old=record;
	keep(t);
	return record>old;
}
}

namespace CutDP {
// 切块后的子集可以任意增长，支持范围不依赖两条已有排列的前缀。
// 指派对偶估计未使用端口的最低接续损失，费用由任务对精确分摊。
constexpr int D=32,Width=192,Hash=16384;
constexpr double Inf=1e12;
struct Block {
	int len,lo,hi,first,last,o,p;
	unsigned need,follow;
};
struct Cost {
	ll regret,shift;
};
struct Path {
	ll c,forecast;
	double paid,key;
	unsigned rem;
	int g,e,last,parent,pos,changes;
};
Block block[D];
Path beam[D][Width],candidate[D*Width];
Cost toll[D][D],due[2][Width][D];
double red[D][D];
int rowOrder[D][D],colOrder[D][D],slot[Hash];
int cut[D],k;
bool rev,tight;
Route base;
double mu,rho,limit,blend,diversity;
int trials,hits;

/** 反向时交换输出长度和输入单价，保持所有交叉费用。 */
inline int physical(int p) {return rev?n+1-p:p;}
inline int task(int p) {return base.a[physical(p)];}
inline int gain(int i,int j) {
	int x=block[i].last,y=block[j].first;
	return rev?S[y][x]:S[x][y];
}
inline int risk(int i,int j) {
	int x=block[i].last,y=block[j].first;
	return rev?R[y][x]:R[x][y];
}

/** 优先切开昂贵或与当前轨迹意见不一致的接缝。 */
void partition() {
	rev=pick(2);
	k=min(n,18+pick(13));
	int span=k;
	int style=pick(10);
	if(style>=3)span=min(n,k+pick(style<8?k+1:3*k+1));
	int center=1+pick(n);
	float high=NEG;
	auto weakness=[&](int p) {
		int x=task(p),y=task(p+1);
		if(rev)swap(x,y);
		float z=original[x][y];
		if(x && cur.a[cur.pos[x]+1]!=y)z+=.16f;
		return z;
	};
	for(int i=0;i<9;i++) {
		int p=pick(n+1);
		float z=weakness(p)+.38f*gumbel();
		if(z>high)high=z,center=p;
	}
	cut[0]=clamp(center-span/4-pick(span/2+1),0,n-span);
	cut[k]=cut[0]+span;
	if(span==k) {
		for(int i=1;i<k;i++)cut[i]=cut[0]+i;
	} else {
		pair<float,int> rank[N];
		float noise=.16f+.48f*uniform01();
		int count=0;
		for(int i=cut[0]+1;i<cut[k];i++)
			rank[count++]={-weakness(i)-noise*gumbel(),i};
		nth_element(rank,rank+k-1,rank+count);
		for(int i=1;i<k;i++)cut[i]=rank[i-1].second;
		sort(cut+1,cut+k);
	}
	int id[N];
	fill(id,id+n+1,-1);
	for(int i=0;i<k;i++) {
		Block& b=block[i];
		b={};
		b.len=cut[i+1]-cut[i];
		b.first=task(cut[i]+1);b.last=task(cut[i+1]);
		b.lo=cut[0]+1;b.hi=cut[k]-b.len+1;
		for(int j=0;j<b.len;j++) {
			int x=task(cut[i]+1+j);
			b.o+=rev?P[x]:O[x];
			b.p+=rev?O[x]:P[x];
			b.lo=max(b.lo,(rev?n+1-H[x]:L[x])-j);
			b.hi=min(b.hi,(rev?n+1-L[x]:H[x])-j);
			for(int y:rev?out[x]:in[x])if(id[y]>=0 && id[y]!=i)
				b.need|=1u<<id[y];
			id[x]=i;
		}
		for(int j=i-1;j>=0;j--) {
			if(block[j].hi<b.lo+b.len)b.need|=1u<<j;
			if(b.need>>j&1u)b.need|=block[j].need;
		}
		for(unsigned s=b.need;s;s&=s-1)
			block[__builtin_ctz(s)].follow|=1u<<i;
	}
	block[k]={};
	block[k].last=task(cut[0]);
	block[k].first=task(cut[k]+1);
}

/** 排除不可能相邻的块，区间外两个端口共用虚拟结点。 */
inline bool adjacent(int i,int j) {
	if(i==j)return false;
	const Block& a=block[i];
	const Block& b=block[j];
	if(i==k)return !b.need && b.lo<=cut[0]+1;
	if(j==k)return !a.follow && a.hi+a.len>=cut[k]+1;
	return !(a.need>>j&1u) && !(a.follow&b.need) &&
		   a.lo+a.len<=b.hi && a.hi+a.len>=b.lo;
}

/** 匈牙利算法给出端口指派的行列势，并按约化代价排列候选。 */
bool assignment() {
	double u[D]={},v[D]={};
	int match[D],parent[D];
	fill(match,match+D,-1);
	for(int i=0;i<=k;i++)for(int j=0;j<=k;j++) {
		red[i][j]=adjacent(i,j)?(rho*risk(i,j)-gain(i,j))/scale:Inf;
		rowOrder[i][j]=colOrder[i][j]=j;
	}
	for(int i=0;i<=k;i++) {
		double dist[D];
		fill(dist,dist+D,Inf);
		bool seen[D]={};
		int col=k+1;
		match[col]=i;
		do {
			seen[col]=true;
			int x=match[col],next=-1;
			double step=Inf;
			for(int j=0;j<=k;j++)if(!seen[j]) {
				double z=red[x][j]-u[x]-v[j];
				if(z<dist[j])dist[j]=z,parent[j]=col;
				if(dist[j]<step)step=dist[j],next=j;
			}
			if(next<0 || step>Inf/4)return false;
			for(int j=0;j<=k+1;j++) {
				if(seen[j])u[match[j]]+=step,v[j]-=step;
				else dist[j]-=step;
			}
			col=next;
		} while(match[col]>=0);
		while(col!=k+1) {
			int prev=parent[col];
			match[col]=match[prev];col=prev;
		}
	}
	for(int i=0;i<=k;i++)for(int j=0;j<=k;j++)
		if(red[i][j]<Inf/2)red[i][j]=max(0.,red[i][j]-u[i]-v[j]);
	for(int i=0;i<=k;i++) {
		sort(rowOrder[i],rowOrder[i]+k+1,[&](int a,int b) {
			return red[i][a]<red[i][b];
		});
		sort(colOrder[i],colOrder[i]+k+1,[&](int a,int b) {
			return red[a][i]<red[b][i];
		});
	}
	return true;
}

/** 预付每对块最低费用，选择首块时只支付其方向造成的差额。 */
void initialize() {
	Path& p=beam[0][0];
	p={};
	p.c=p.forecast=base.c;
	p.g=base.g;p.e=base.e;p.last=k;p.pos=cut[0]+1;
	p.rem=(1u<<k)-1;
	limit=0;
	for(int i=0;i<=k;i++) {
		int a=i?i-1:k,b=i;
		p.g-=gain(a,b);p.e-=risk(a,b);
		limit+=red[a][b];
	}
	for(int i=0;i<k;i++) {
		Cost sum{};
		for(int j=0;j<k;j++) {
			ll d=1LL*block[i].o*block[j].p-1LL*block[j].o*block[i].p;
			bool forced=((block[i].need|block[i].follow)>>j)&1u;
			Cost t{forced?0LL:max(0LL,d),j<i?d:0LL};
			toll[j][i]=t;
			sum.regret+=t.regret;
			sum.shift+=t.shift;
			if(i<j)p.c-=t.regret;
		}
		due[0][0][i]=sum;
	}
	limit+=mu*(base.c-p.c)+1.1;
}

/** 对剩余列求最便宜的入弧，用于估计未来端口短缺。 */
inline double column(int j,unsigned rows) {
	const int* order=colOrder[j];
	int h=0;
	while(!(rows>>order[h]&1u))++h;
	return min(1e6,red[order[h]][j]);
}

/** 回溯块顺序，按原始整数目标和全部依赖重新验证。 */
void submit(Path p,bool donor) {
	Route t=base;
	ll expected=p.c;
	int g=p.g,e=p.e,right=cut[k];
	for(int d=k;d>0;d--) {
		int i=p.last;
		right-=block[i].len;
		for(int j=1;j<=block[i].len;j++)
			t.a[physical(right+j)]=task(cut[i]+j);
		p=beam[d-1][p.parent];
	}
	t.count();
	if(t.c!=expected || t.g!=g || t.e!=e || !legal(t))return;
	keep(t);
	if(donor)Mosaic::remember(t);
}

/**
 * 分层展开任意未执行块。用剩余入弧与出弧的较强下界排序。
 * 原序补全费用在预算两侧的标签分别竞争，保留不同费用轨迹。
 */
bool search(double end,double lambda) {
	if(n<11 || seconds()>=end)return false;
	base=best;
	tight=base.c>.992*B || lambda>1.001;
	double weight=1.;
	if(tight && pick(3))weight=max(1.08,lambda)*(.86+.38*uniform01());
	mu=weight*max(1,base.g)/scale/B;
	rho=.000002*max(1,base.g);
	blend=pick(3)?.06+.33*uniform01():0.;
	diversity=pick(4)?0.:.025+.075*uniform01();
	partition();
	if(!assignment())return false;
	initialize();
	int width=64+pick(65);
	if(!pick(5))width=Width;
	int count=1;
	double old=record,high=record,alternative=1e100;
	Path winner{},donor{};
	bool won=false,found=false;
	for(int depth=1;depth<=k;depth++) {
		if(seconds()>=end)return false;
		fill(slot,slot+Hash,-1);
		int nc=0;
		for(int s=0;s<count;s++) {
			const Path& p=beam[depth-1][s];
			unsigned rem=p.rem,live=rem|(1u<<k);
			double extra[D]={},col[D];
			double rows=0,cols=column(k,rem);
			int deadline1=n+2,deadline2=n+2,urgent=-1;
			// 去掉候选入口后，只有原先依靠它的行需要改选次优入口。
			for(unsigned bits=rem;bits;bits&=bits-1) {
				int i=__builtin_ctz(bits);
				int h=block[i].hi;
				if(h<deadline1)deadline2=deadline1,deadline1=h,urgent=i;
				else if(h<deadline2)deadline2=h;
				const int* order=rowOrder[i];
				int z=0;
				while(!(live>>order[z]&1u))++z;
				int j=order[z];
				double first=min(1e6,red[i][j]);
				rows+=first;
				if(j!=k) {
					do ++z;while(!(live>>order[z]&1u));
					extra[j]+=min(1e6,red[i][order[z]])-first;
				}
				col[i]=column(i,rem);
				cols+=col[i];
			}
			if(deadline1<p.pos)continue;
			const Cost* priceTable=due[(depth-1)&1][s];
			for(unsigned bits=rem;bits;bits&=bits-1) {
				int j=__builtin_ctz(bits);
				const Block& b=block[j];
				if((b.need&rem) || p.pos<b.lo || p.pos>b.hi)continue;
				if(p.pos+b.len>(urgent==j?deadline2:deadline1))continue;
				double paid=p.paid+red[p.last][j]+mu*priceTable[j].regret;
				if(paid>limit)continue;
				double bound=paid+max(rows+extra[j],cols-col[j]);
				if(bound>limit)continue;
				Path t;
				t.c=p.c+priceTable[j].regret;
				t.forecast=p.forecast+priceTable[j].shift;
				t.paid=paid;
				t.rem=rem^(1u<<j);
				t.g=p.g+gain(p.last,j);
				t.e=p.e+risk(p.last,j);
				t.last=j;t.parent=s;t.pos=p.pos+b.len;
				t.changes=p.changes+(j!=(p.last==k?0:p.last+1));
				t.key=bound+blend*mu*(t.forecast-t.c)-diversity*t.changes;
				if(depth==k) {
					if(t.c!=t.forecast)continue;
					t.g+=gain(j,k);t.e+=risk(j,k);
					t.changes+=j!=k-1;
					t.paid+=red[j][k];
					if(t.c<=B) {
						double value=t.g*exp(-double(t.c)/B-.000002*t.e);
						if(value>high)high=value,winner=t,won=true;
					}
					double merit=t.paid-.065*t.changes;
					if(t.changes>=3 && merit<alternative)
						alternative=merit,donor=t,found=true;
					continue;
				}
				bool side=tight && t.forecast>B;
				unsigned hash=(t.rem*2654435761u+unsigned(j)*2246822519u+
							   unsigned(side)*3266489917u)>>(32-14);
				int at;
				while((at=slot[hash])>=0) {
					const Path& q=candidate[at];
					if(q.rem==t.rem && q.last==j &&
					   (tight && q.forecast>B)==side)break;
					hash=(hash+1)&(Hash-1);
				}
				if(at<0) {
					slot[hash]=nc;
					candidate[nc++]=t;
				} else if(t.key<candidate[at].key)candidate[at]=t;
			}
		}
		if(depth==k)break;
		if(!nc)return false;
		// 保留原序集合，后半段仍可从未受破坏的前缀重新出发。
		unsigned reference=((1u<<k)-1)^((1u<<depth)-1);
		for(int i=0;i<nc;i++)if(candidate[i].rem==reference &&
		   candidate[i].last==depth-1)candidate[i].key=-1e10;
		count=min(width,nc);
		if(nc>count)nth_element(candidate,candidate+count,candidate+nc,
			[](const Path& a,const Path& b){return a.key<b.key;});
		for(int s=0;s<count;s++) {
			const Path& t=candidate[s];
			beam[depth][s]=t;
			Cost* dst=due[depth&1][s];
			const Cost* src=due[(depth-1)&1][t.parent];
			for(int j=0;j<k;j++) {
				dst[j].regret=src[j].regret-toll[t.last][j].regret;
				dst[j].shift=src[j].shift-toll[t.last][j].shift;
			}
		}
	}
	if(won)submit(winner,false);
	if(found)submit(donor,true);
	return record>old;
}

/** 按实际用时控制新增前缀搜索，长期未改善时减少其份额。 */
void spend(double& bank,double elapsed,double end,double lambda) {
	if(!MOSAIC_CUTS || n<11)return;
	double share=trials<16?.19:hits*6>=trials?.26:hits*18>=trials?.16:.075;
	if(lambda>1.05)share+=.025;
	bank=min(.012,bank+elapsed*share);
	for(int j=0;j<5 && bank>.00015;j++) {
		double start=seconds();
		if(start+.001>=end)return;
		bool improved=search(min(end,start+.016),lambda);
		bank-=seconds()-start;
		++trials;hits+=improved;
		if(trials>=64)trials/=2,hits/=2;
	}
}
}

namespace Fee {
// 预算不足时，允许一个任务越过多个不连续的自由槽。
// 动态规划按被腾出的槽位编号记录最小附加费用。
Route t;

/** 推动任务沿单调方向换槽，上一槽的任务填入更早的空位。 */
template<int d>
void path(int l) {
	int *a=t.a,*p=t.pos,*u=t.u,*v=t.v;
	int x=a[l],last=d==1?H[x]:L[x];
	for(int y:d==1?out[x]:in[x])
		if(d*(p[y]-last)<=0)last=p[y]-d;
	if(d*(last-l)<1)return;
	ll dist[N];int parent[N];
	dist[l]=0;
	int bestAt=l;
	for(int j=l+d;j!=last+d;j+=d) {
		int y=a[j],first=d==1?max(l,L[y]):min(l,H[y]);
		for(int z:d==1?in[y]:out[y])if(d*(p[z]-first)>0)first=p[z];
		ll dx=P[x]-P[y],dy=O[y]-O[x];
		int q=d==1?j-1:j;
		ll base=dx*u[q]+dy*v[q]+d*(1LL*O[y]*P[x]-1LL*O[x]*P[y]);
		ll value=1LL<<58;
		int at=l;
		for(int i=first;i!=j;i+=d) {
			int k=d==1?i:i-1;
			ll z=dist[i]-dx*u[k]-dy*v[k];
			if(z<value)value=z,at=i;
		}
		dist[j]=value+base;parent[j]=at;
		if(dist[j]<dist[bestAt])bestAt=j;
	}
	if(bestAt==l)return;
	int y=x;
	for(int i=bestAt;i!=l;i=parent[i])swap(a[i],y);
	a[l]=y;
	t.rebuild(min(l,bestAt),max(l,bestAt));
	t.c+=dist[bestAt];
}

/** 正反两轮槽位路径搜索，结束时重新验证费用。 */
void improve(double end) {
	t=cheap;
	for(int pass=0;pass<4 && record<0;pass++) {
		ll old=t.c;
		for(int j=1;j<=n;j++) {
			if(!(j&7) && seconds()>=end) {
				t.count();
				if(legal(t))keep(t);
				return;
			}
			if(pass&1)path<-1>(j);else path<1>(n+1-j);
			if(t.c<=B) {
				t.count();
				if(legal(t))keep(t);
				return;
			}
		}
		t.count();
		if(legal(t))keep(t);
		else return;
		if((pass&1) && old==t.c)break;
	}
}

/** 对连续的一批自由槽精确优化费用，固定任务的交叉费用作为一元项。 */
void slots(double end) {
	constexpr int K=13;
	static ll dp[1<<K];
	static int sum[1<<K],from[1<<K];
	int place[N],cnt=0;
	for(int i=1;i<=n;i++)if(L[cheap.a[i]]<H[cheap.a[i]])place[cnt++]=i;
	for(int start=0;start<cnt && seconds()<end && record<0;start+=K/2) {
		int k=min(K,cnt-start);
		if(k<2)break;
		int id[N]={},x[K],need[K]={},allow[K]={};
		ll unary[K][K];
		int *slot=place+start;
		int pre=0,post=0;
		for(int i=0;i<k;i++) {
			x[i]=cheap.a[slot[i]];
			id[x[i]]=1<<i;post+=P[x[i]];
		}
		for(int i=0;i<k;i++) {
			int v=x[i],l=L[v],r=H[v];
			for(int y:in[v]) {
				if(id[y])need[i]|=id[y];
				else l=max(l,cheap.pos[y]+1);
			}
			for(int y:out[v])if(!id[y])r=min(r,cheap.pos[y]-1);
			for(int j=0;j<k;j++)if(l<=slot[j] && slot[j]<=r)allow[j]|=1<<i;
		}
		for(int i=0;i<k;i++) {
			int p=slot[i];post-=P[x[i]];
			for(int j=0;j<k;j++)
				unary[i][j]=1LL*P[x[j]]*(cheap.u[p-1]-pre)
						   +1LL*O[x[j]]*(cheap.v[n]-cheap.v[p]-post);
			pre+=O[x[i]];
		}
		int full=(1<<k)-1;
		fill(dp+1,dp+full+1,LLONG_MAX);
		for(int s=0;s<full;s++)if(dp[s]!=LLONG_MAX) {
			int i=__builtin_popcount(s);
			for(int rem=allow[i]&~s;rem;rem&=rem-1) {
				int j=__builtin_ctz(rem);
				if(need[j]&~s)continue;
				int u=s|(1<<j);
				ll z=dp[s]+unary[i][j]+1LL*sum[s]*P[x[j]];
				if(z<dp[u])dp[u]=z,from[u]=j,sum[u]=sum[s]+O[x[j]];
			}
		}
		if(dp[full]!=LLONG_MAX) {
			Route r=cheap;
			int s=full;
			for(int i=k-1;i>=0;i--) {
				int j=from[s];s^=1<<j;r.a[slot[i]]=x[j];
			}
			r.count();
			if(legal(r))keep(r);
		}
		if(start+k==cnt)break;
	}
}
}

/** 按预算偏差调整交叉费用的搜索价格。 */
inline void updatePrice() {
	if(!repair) {
		double over=(double(cur.c)-B)/max(1.,double(B-cheap.c));
		mult=clamp(mult*exp(clamp(.15*over,-.055,.06)),1.,2048.);
	}
	price=mult*slope;
}

/** 退火探索、连续接缝搜索和局部破坏重构共享同一套移动算子。 */
void solve(double end,bool rescue) {
	repair=rescue;
	cur=repair?cheap:best;
	market(cur);
	mult=1;
	double begin=seconds(),update=begin;
	if(begin>=end)return;
	int tries=0,ok=0,epoch=0;
	float bias=0;
	double cutBank=0;
	Mosaic::size=0;
	while(seconds()<end) {
		double cycleStart=seconds();
		double f=(cycleStart-begin)/(end-begin);
		hot=repair || f<.215;
		bool burst=!repair && f>.655;
		if(burst || (!repair && f>.21 && epoch%12==0))cur=best;
		if(burst && Mosaic::archived && !pick(7)) {
			// 偶尔从高质量的异构块顺序启动，允许接缝树继续修复。
			const Route& alt=Mosaic::archive[pick(Mosaic::archived)];
			if(alt.value()>record*.994 && alt.c<=B+max(0LL,B-cheap.c)/8)
				cur=alt;
		}
		if(!repair && seconds()-update>.19 && end-seconds()>.055) {
			market(cur);update=seconds();
		}
		++epoch;
		int rounds=hot?256:burst?300+pick(300):max(256,n*2);
		int root=pick(n+1),changed[N],nd=0;
		int width=15+pick(64);
		float strength=.04f,amplitude=.1f+uniform01()*.16f;
		float goal=min(.35f*n,float(16+pick(44)));
		bool sweep=!hot && !burst && pick(5)<2;
		int direction=pick(2)?1:-1;
		int sampleStep=max(20,rounds/(Mosaic::W-3));
		bool collect=!repair && !hot && (burst || f>.32);
		if(collect) {
			Mosaic::size=0;
			Mosaic::sample(cur);
		}
		for(int i=0;i<=n;i++) {
			int x=cur.a[i];
			previous[x]=cur.a[i+1];
		}
		for(int z=0;z<rounds;z++) {
			float phase=float(z)/rounds;
			if(!(z&7)) {
				if(seconds()>=end || (repair && record>=0))return;
				updatePrice();
				nd=0;
				if(!hot) {
					for(int i=0;i<=n;i++) {
						int x=cur.a[i];
						if(previous[x]!=cur.a[i+1])changed[nd++]=x;
					}
					float e=(goal-nd)/goal;
					strength=clamp(strength+.056f*e,-.23f,.59f);
					float rent=burst?(phase<.54f?clamp(strength+.21f*e,-.25f,.75f):0)
									:amplitude*max(0.f,1.f-1.58f*phase);
					for(int i=0;i<=n;i++) {
						int y=previous[i];
						loss[i][y]=original[i][y]+rent;
					}
				}
			}
			int h=pick(n+1);
			if(!hot) {
				float top=NEG;
				bool local=burst && nd && pick(10)<8;
				int center=sweep?(root+n+1+direction*int(phase*(n+1)))%(n+1):root;
				for(int i=0;i<5;i++) {
					int a;
					if(local)a=clamp(cur.pos[changed[pick(nd)]]+pick(5)-2,0,n);
					else if((burst || sweep) && pick(4))
						a=clamp(center+pick(2*width+1)-width,0,n);
					else a=pick(n+1);
					float value=loss[cur.a[a]][cur.a[a+1]]+.245f*gumbel();
					if(value>top)top=value,h=a;
				}
			}
			if(hot)heat=repair?float(.72*exp(-5*f)):float(.42*exp(-12*f+bias));
			else heat=burst?.18f*expf(-5.2f*max(0.f,phase-.53f))
						   :.255f*expf(-4.5f*float(f-.215));
			int k=pick(10);
			radius=hot?10+pick(9):k<5?8:k<9?12:20;
			thin=k==8 && !pinned?1+pick(3):0;
			farStep=m*3>=n?k<(wide?2:1):k<7;
			band=pinned?(k<6?15:0):k==9?14:0;
			splitRate=repair?31:hot?27:burst?46:39;
			if(m>5*n)splitRate-=10;
			credit=.876f+.14f*uniform01();
			int depth=hot?(repair?1:(k<3?5:1)):burst?8+int(phase*15):9+int(f*14);
			bool did=tree(h,depth);
			if(collect && z%sampleStep==sampleStep-1)Mosaic::sample(cur);
			if(hot && !repair) {
				ok+=did;
				if(++tries==256) {
					float rate=float(.69*exp(-10*f)+.025);
					bias=clamp(bias+.31f*(rate-ok/256.f),-1.f,.65f);
					tries=ok=0;
				}
			}
		}
		for(int i=0;i<=n;i++)loss[i][previous[i]]=original[i][previous[i]];
		if(collect && seconds()+.002<end) {
			Mosaic::sample(cur);
			double old=record;
			CutDP::spend(cutBank,seconds()-cycleStart,end,mult);
			if(seconds()+.0003<end)Mosaic::fuse(end,mult);
			if(record>old && !burst && !pick(2))cur=best;
		}
		if(repair && epoch%10==0 && seconds()+.008<end) {
			Fee::improve(min(end,seconds()+.018));
			if(record>=0)return;
			if(epoch%30==0)cur=cheap;
		}
	}
}

// 已有合法解不调用这一支。若槽位路径仍不足，转入允许整体携带后继的降费搜索。
namespace Rescue {
Route t;
int *a=t.a,*u=t.u,*v=t.v,*p=t.pos;
double table[65536];
int freeCount, slot[N];
void save() {
	if(t.c>=cheap.c) return;
	t.count();
	#ifdef CHECK
	if(!legal(t)) abort();
	#endif
	if(legal(t)) keep(t);
}
inline bool check(int l,int i,int j,int r) {
	for(int k=l;k<i;k++) {
		int x=a[k];
		if(H[x]-k<r-i+1) return false;
		for(int y:out[x]) if(p[y]<=r && p[y]>=i) return false;
	}
	for(int k=j;k<=r;k++) {
		int x=a[k];
		if(k-L[x]<j-l) return false;
		for(int y:in[x]) if(p[y]>=l && p[y]<j) return false;
	}
	int diff=r-j+1-(i-l);
	if(diff>0) {
		for(int k=i;k<j;k++) if(k+diff>H[a[k]]) return false;
	} else if(diff<0) {
		for(int k=i;k<j;k++) if(k+diff<L[a[k]]) return false;
	}
	return true;
}
inline ll delta(int l,int i,int j,int r) {
	ll oa=u[i-1]-u[l-1], ob=u[j-1]-u[i-1], oc=u[r]-u[j-1];
	ll pa=v[i-1]-v[l-1], pb=v[j-1]-v[i-1], pc=v[r]-v[j-1];
	return pa*(ob+oc)-oa*(pb+pc)+oc*pb-ob*pc;
}
inline void apply(int l,int i,int j,int r,ll d) {
	int b[40];
	int ka=i-l,kc=r-j+1;
	for(int k=0;k<ka;k++) b[k]=a[l+k];
	for(int k=0;k<kc;k++) b[ka+k]=a[j+k];
	if(kc!=ka) memmove(a+l+kc,a+i,(j-i)*sizeof(int));
	for(int k=0;k<ka;k++) a[r-ka+1+k]=b[k];
	for(int k=0;k<kc;k++) a[l+k]=b[ka+k];
	t.rebuild(l,r); t.c+=d;
	#ifdef CHECK
	Route cp=t; cp.count(); if(!legal(cp)||cp.c!=t.c) abort();
	#endif
}
int mark[N],shadow[N],where[N],tick;
// 顺次将一项向右推，碰到它仍在窗内的后继就一起携带。
// 扫到的其他任务可以不动，或填入前方任意合法空位。反向时交换先后关系。
template<int d>
void drag(int l,int len,double temp){
	constexpr int Max=7;
	int queue[Max]={a[l]},hole[Max]={0},k=1;
	mark[a[l]]=++tick;
	int extra=pick(5)?0:1+pick(2);
	int jump=pick(4)?0:1+pick(3);
	int skip=pick(16);
	if(skip>5) skip=0;
	int end=0;
	for(int s=1;s<len;s++) {
		int p0=l+d*s, x=a[p0];
		int low=d==1 ? L[x]-l:l-H[x];
		bool wait=s<=extra;
		for(int y:(d==1?in[x]:out[x])) {
			if(mark[y]==tick) {wait=true; break;}
			int pos=d*(p[y]-l);
			if(pos>=0) low=max(low,where[y]+1);
		}
		if(wait) {
			if(k==Max)break;
			queue[k]=x;hole[k++]=s;
			mark[x]=tick;
		} else {
			int z=0;
			while(z<k && hole[z]<low) ++z;
			if(z<k && (!skip || pick(8)>=skip)){
				if(jump && z+1<k) z+=pick(k-z);
				where[x]=hole[z]; shadow[hole[z]]=x;
				for(int h=z+1;h<k;h++) hole[h-1]=hole[h];
				hole[k-1]=s;
			} else where[x]=s,shadow[s]=x;
		}
		for(int h=0;h<k;h++){
			int q=l+d*hole[h];
			if(q<L[queue[h]] || q>H[queue[h]])return;
		}
		end=s;
	}
	if(!hole[0]) return;
	for(int h=0;h<k;h++) shadow[hole[h]]=queue[h];
	int r=l+d*end,lo=min(l,r),hi=max(l,r);
	ll diff=0,sz=0;
	for(int i=lo;i<=hi;i++) {
		int x=shadow[(i-l)*d];
		diff+=sz*P[x]-1LL*(u[i-1]-u[lo-1])*P[a[i]]; sz+=O[x];
	}
	if(diff>0 && diff>temp*table[rnd()&65535]) return;
	for(int h=0;h<=end;h++) a[l+d*h]=shadow[h];
	t.rebuild(lo,hi); t.c+=diff;
	#ifdef CHECK
	Route cp=t; cp.count(); if(!legal(cp)||cp.c!=t.c)abort();
	#endif
}

/** 复用槽位路径救援，每次越过预算边界立即提交验证。 */
void paths(double end) {
	if(record<0)Fee::improve(end);
	t=cheap;
}


// 将区间按受窗限制程度和紧邻的依赖簇分成四条子序列，保留各子序列的相对顺序。
// 只需限制三条子序列相对原前缀的数量偏移，第四条由总长度决定。
void merge4(int lo,int hi,int mode) {
	constexpr int D=4, W=2*D+1, stride[]={W*W,W,1,0},M=W*W*W;
	static ll dp[2][M];
	static unsigned char from[N][M];
	int color[N],idx[N],len[4]={},q[4][N],s[4][N]={},req[N][4]={};
	int div=pick(8)+3,gap=pick(11)+2,slack=pick(4);
	for(int i=lo;i<=hi;i++) {
		int x=a[i],c=pick(div);
		if(mode==0) c=c<2?c:min(i-L[x],H[x]-i)<=slack?2:3;
		if(mode==1) c=c<2?c:2+pick(2);
		if(mode==2) c=c<2?c:2+(L[x]+H[x]>2*i);
		if(mode==3) c=pick(4);
		if(mode!=3) for(int y:in[x]) if(p[y]>=lo && i-p[y]<=gap && (color[y]<2 || !pick(2))) c=color[y];
		color[x]=c;
		idx[x]=++len[c];q[c][len[c]]=x;s[c][len[c]]=s[c][len[c]-1]+O[x];
		for(int y:in[x])if(p[y]>=lo)req[x][color[y]]=max(req[x][color[y]],idx[y]);
	}
	int goal=M/2,at[4]={};
	fill(dp[0],dp[0]+M,LLONG_MAX);
	dp[0][goal]=0;
	for(int j=lo;j<=hi;j++) {
		int t0=(j-lo)&1,ori=color[a[j]];
		auto old=dp[t0],cur=dp[t0^1];
		fill(cur,cur+M,LLONG_MAX);
		for(int z=0;z<M;z++)if(old[z]!=LLONG_MAX){
			int h[4]={z/(W*W)-D,z/W%W-D,z%W-D,0};
			int count[4]={at[0]+h[0],at[1]+h[1],at[2]+h[2],at[3]-h[0]-h[1]-h[2]};
			int sum=s[0][count[0]]+s[1][count[1]]+s[2][count[2]]+s[3][count[3]];
			for(int c=0;c<4;c++){
				if(count[c]==len[c] || (c!=ori&&(h[c]==D||h[ori]==-D)))continue;
				int x=q[c][count[c]+1];
				if(j<L[x] || j>H[x])continue;
				int *r=req[x];
				if(r[0]>count[0]||r[1]>count[1]||r[2]>count[2]||r[3]>count[3])continue;
				int id=z+stride[c]-stride[ori];
				ll val=old[z]+1LL*sum*P[x];
				if(val<cur[id])cur[id]=val,from[j][id]=c;
			}
		}
		++at[ori];
	}
	ll old=0;
	for(int j=lo;j<=hi;j++) old+=1LL*(u[j-1]-u[lo-1])*P[a[j]];
	ll newC=dp[(hi-lo+1)&1][goal];
	if(newC>=old)return;
	int z=goal;
	for(int j=hi;j>=lo;j--) {
		int c=from[j][z];
		z+=stride[color[a[j]]]-stride[c];
		a[j]=q[c][at[c]--];
	}
	t.rebuild(lo,hi); t.c+=newC-old;
	#ifdef CHECK
	Route cp=t;cp.count();if(cp.c!=t.c||!legal(cp))abort();
	#endif
	save();
}
void localDP(int tries,double end) {
	for(int j=0;j<tries && record<0 && seconds()<end;j++) {
		int width=min(n,64+pick(168)),l=1+pick(n-width+1);
		int mode=pick(10);
		merge4(l,l+width-1,mode<5?0:mode<7?1:mode<9?2:3);
	}
}

// 两个局部解即使有任务相差上百个位置，每条前缀上的集合差仍可能很小。
// 取两位置的包络窗，给相交的窗分配不同颜色。状态只记已到达、尚未执行的颜色。
// 常数项和已选总长度由状态确定，故每种状态只需保存费用最低的一条前缀。
void fuse(const Route& x,const Route& y,double end) {
	constexpr int W=16, M=1<<W;
	static int list[2][M],sum[2][M],who[N][W],req[N][W];
	static ll dp[2][M];
	static unsigned char way[N][M];
	int L0[N],H0[N],color[N],enter[N],leave[N];
	for(int ext=2;ext>=0;ext--) {
		int cnt[N]={};
		for(int i=1;i<=n;i++){
			L0[i]=max(L[i],min(x.pos[i],y.pos[i])-ext);
			H0[i]=min(H[i],max(x.pos[i],y.pos[i])+ext);
			++cnt[L0[i]];--cnt[H0[i]+1];
		}
		int peak=0;
		for(int i=1;i<=n;i++) peak=max(peak,cnt[i]+=cnt[i-1]);
		if(peak<=W)break;
		if(!ext)return;
	}
	fill(leave,leave+n+1,0);
	int free=M-1;
	for(int i=1;i<=n;i++){
		free|=leave[i-1];enter[i]=0;
		for(int j=1;j<=n;j++) if(L0[j]==i) {
			int c=color[j]=__builtin_ctz(free);
			enter[i]|=1<<c;leave[H0[j]]|=1<<c;
			free^=1<<c;
			for(int k=i;k<=H0[j];k++) who[k][c]=j,req[k][c]=0;
		}
	}
	for(int i=1;i<=n;i++) for(int j:in[i])
		for(int k=L0[i];k<=H0[j];k++)req[k][color[i]]|=1<<color[j];
	fill(dp[0],dp[0]+M,LLONG_MAX);
	fill(dp[1],dp[1]+M,LLONG_MAX);
	int size=1;
	dp[0][0]=c0; list[0][0]=sum[0][0]=0;
	for(int i=1;i<=n;i++){
		if((i%4==0 || size>1000) && seconds()>=end)return;
		int a=(i-1)&1,b=a^1,ns=0;
		for(int k=0;k<size;k++) {
			int m=list[a][k],live=m|enter[i],due=live&leave[i];
			ll val=dp[a][m];
			dp[a][m]=LLONG_MAX;
			if(due&(due-1))continue;
			for(int rem=due?due:live;rem;rem&=rem-1) {
				int c=__builtin_ctz(rem);
				if(live&req[i][c]) continue;
				int u=who[i][c],next=live^(1<<c);
				ll z=val+1LL*sum[a][m]*P[u];
				if(z>=dp[b][next])continue;
				if(dp[b][next]==LLONG_MAX)list[b][ns++]=next;
				dp[b][next]=z;way[i][next]=c;sum[b][next]=sum[a][m]+O[u];
			}
		}
		size=ns;
	}
	if(dp[n&1][0]>=cheap.c)return;
	Route ans{};
	int m=0;
	for(int i=n;i>0;i--){
		int c=way[i][m];
		ans.a[i]=who[i][c];
		m=(m|(1<<c))&~enter[i];
	}
	ans.count();
	#ifdef CHECK
	if(ans.c!=dp[n&1][0] || !legal(ans))abort();
	#endif
	if(legal(ans))keep(ans);
}

inline void step(double temp) {
	int f=pick(freeCount), e=pick(16);
	int k=e<4?2:e<9?7:e<13?24:e<15?67:freeCount-1;
	int g=f+1+pick(min(k,freeCount-1));
	if(g>=freeCount) g-=freeCount;
	if(!pick(32)){
		int z=slot[f],hop=pick(2)?33:n;
		if(rnd()&1) drag<1>(z,1+pick(min(n-z,hop)+1),temp);
		else drag<-1>(z,1+pick(min(z-1,hop)+1),temp);
		return;
	}
	if(f>g) swap(f,g);
	int l=slot[f],r=slot[g],len=r-l+1;
	int ka=1,kc=1,mode=pick(16);
	if(mode>=6) {
		int b=pick(10)<6?1:2+pick(5);
		if(mode<13) {
			b=min(b,len-1);
			if(rnd()&1) ka=b,kc=0; else kc=b,ka=0;
		} else if(mode<15) {
			ka=kc=min(b+1,len/2);
		} else {
			ka=min(b,len/2);kc=min(1+pick(5),len-ka);
		}
	}
	int i=l+ka,j=r-kc+1;
	if((ka && H[a[l]]<l+len-ka) || (kc && L[a[r]]>r+kc-len))return;
	ll d=delta(l,i,j,r);
	if(d>0 && d>temp*table[rnd()&65535]) return;
	if(!check(l,i,j,r))return;
	apply(l,i,j,r,d);
}
}
void cheapSearch(double end) {
	using namespace Rescue; seed=487312721;
	for(int i=1;i<=n;i++) if(L[cheap.a[i]]<H[cheap.a[i]]) slot[freeCount++]=i;
	if(freeCount<2) return;
	for(int i=0;i<65536;i++) table[i]=-log((i+.5)/65536.);
	double mean=double(cheap.u[n])*cheap.v[n]/(n*n);
	Route init=cheap;
	for(int run=0;seconds()<end && record<0;run++){
		Route elite=cheap;
		bool fresh=run>=4 && run%3;
		if(fresh) cheap=init;
		t=cheap;
		int batches=(run==0?14:fresh?18:6)*n;
		double high=run==0?5.5:fresh?4.5+uniform01()*9:.35+uniform01()*2;
		for(int z=0;z<batches;z++) {
			if(seconds()>=end) {keep(elite);return;}
			double temp=high*mean*exp(-7.8*z/batches);
			for(int r=0;r<512;r++) {
				step(temp);
				// 首次可行可能只持续一步，下一次退火移动前必须保存。
				if(t.c<=B) {
					save();
					if(record>=0)return;
					t=cheap;
				}
			}
			save();
			if(record>=0)return;
		}
		t=cheap;
		paths(end);
		if(record<0) Fee::slots(end);
		t=cheap;
		localDP(run==0?160:72,end);
		Route local=cheap;
		keep(elite);
		if(record<0 && seconds()<end) {
			fuse(elite,local,end);
			t=cheap;
			paths(end);
		}
	}
}

/** 先确保费用可行，再将剩余时间全部投入真实目标。 */
int run() {
	input();
	Mosaic::init();
	construct(false,1);
	if(n<=10) {
		if(record<0)minimumDP();
		exact(1,c0,0,{});
	} else {
		pathPricing(true);pathPricing(false);
		for(int i=0;i<8;i++)for(int r=0;r<2;r++)construct(r,i);
		if(record<0 && n<=20)minimumDP();
		if(fixedCount<n && cheap.c!=LLONG_MAX) {
			double end=deadline-.003;
			if(record<0)Fee::improve(min(end,seconds()+.06));
			if(record<0)Fee::slots(min(end,seconds()+.10));
			if(record<0 && seconds()<end)cheapSearch(end);
			if(record<0 && seconds()<end)solve(end,true);
			if(record>=0 && seconds()+.025<end)solve(end,false);
		}
	}
	const Route& ans=record>=0 && legal(best)?best:cheap;
	for(int i=1;i<=n;i++)printf("%d%c",ans.a[i],i==n?'\n':' ');
	return 0;
}
}

int main() {
	return routing::run();
}