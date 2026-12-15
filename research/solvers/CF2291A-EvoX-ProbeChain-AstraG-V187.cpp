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

#ifndef SEARCH_MS
#define SEARCH_MS 4500
#endif

namespace routing {
using namespace std;
using ll=long long;
using U64=uint64_t;
using Clock=chrono::steady_clock;
const auto started=Clock::now();
constexpr double deadline=SEARCH_MS*.001;
constexpr int N=504;
constexpr float NEG=-1e20f;

/** 从启动时刻计时，读入和预处理均占用搜索预算。 */
inline double seconds() {
	return chrono::duration<double>(Clock::now()-started).count();
}

int n,m,Q,L[N],H[N],O[N],P[N],S[N][N],R[N][N];
ll B,c0;
vector<int> in[N],out[N],topo;
bitset<N> before[N],after[N];
int fixedCount,openWindows;
bool wide,pinned,repair,chainGraph;

unsigned seed=172944199;
inline unsigned rnd() {
	seed^=seed<<13;seed^=seed>>17;seed^=seed<<5;
	return seed;
}
inline int pick(int k) {return (U64(rnd())*k)>>32;}
inline float uniform01() {return (rnd()+1.)*2.3283064365386963e-10;}
float noise[65536];
unsigned short noiseIndex;
inline float gumbel() {return noise[++noiseIndex];}

struct Input {
	char buf[1<<16];
	int k=0,s=0;
	inline int get() {
		if(k==s)k=0,s=int(fread(buf,1,sizeof buf,stdin));
		return k<s?buf[k++]:-1;
	}

	/** 把输入实数精确转换成千分单位。 */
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

	/** 重建发生变化的区间及其前缀量。 */
	inline void rebuild(int l,int r) {
		for(int i=l;i<=r;i++) {
			int x=a[i];
			pos[x]=i;
			u[i]=u[i-1]+O[x];
			v[i]=v[i-1]+P[x];
		}
	}

	/** 由完整排列精确重算费用、收益和风险。 */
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
} cur,best,cheap;

double record=-1;

/** 分别保存最低费用解和预算内真实得分最高解。 */
inline void keep(const Route& t) {
	if(t.c<cheap.c)cheap=t;
	if(t.c<=B) {
		double z=t.value();
		if(z>record)best=t,record=z;
	}
}

/** 检查排列、依赖、时间窗及所有增量字段。 */
bool legal(const Route& t) {
	int p[N]={};
	for(int i=1;i<=n;i++) {
		int x=t.a[i];
		if(x<1 || x>n || p[x] || i<L[x] || i>H[x])return false;
		p[x]=i;
	}
	for(int i=1;i<=n;i++)for(int y:out[i])if(p[i]>=p[y])return false;
	Route r=t;r.count();
	return r.c==t.c && r.g==t.g && r.e==t.e;
}

/** 传递约简后统计链的长度和分叉比例。 */
void classify() {
	int di[N]={},de[N]={},depth[N]={};
	int longest=0,links=0,serial=0,branch=0,inside=0;
	for(int x:topo) {
		depth[x]=max(depth[x],1);
		longest=max(longest,depth[x]);
		for(int y:out[x])if((after[x]&before[y]).none()) {
			++di[y];++de[x];++links;
			depth[y]=max(depth[y],depth[x]+1);
		}
	}
	for(int i=1;i<=n;i++) {
		if(di[i]<=1 && de[i]<=1) {
			serial+=di[i]+de[i]>0;
			inside+=di[i] && de[i];
		} else ++branch;
	}
	chainGraph=n>=35 && n-fixedCount>=24 && longest>=4 &&
		((serial*2>=n && branch*4<n && inside*7>=n) ||
		 (serial*3>=n && longest>=8 && links*2<3*n && branch*3<n));
}

/** 计算依赖闭包，并用祖先和后继的可调度位置收紧窗口。 */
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
	for(int x=1;x<=n;x++) {
		L[x]=int(io.read());H[x]=int(io.read());
		openWindows+=H[x]-L[x]==n-1;
		deg[x]=int(in[x].size());
		if(!deg[x])topo.push_back(x);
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
	classify();
	cheap.c=LLONG_MAX;
	for(float& x:noise)x=-logf(-logf(min(uniform01(),.9999999f)));
}

double priorityPath[2][N];

/** 参数化最长路估计从每个任务出发的最高密度链段。 */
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

/** 在最早饱和的截止日前按多种优先级正向或反向调度。 */
void construct(bool rev,int mode) {
	int lb[N],ub[N],cnt[N]={},deg[N];
	bool used[N]={};
	Route t{};
	for(int x=1;x<=n;x++) {
		lb[x]=rev?n+1-H[x]:L[x];
		ub[x]=rev?n+1-L[x]:H[x];
		++cnt[ub[x]];
		deg[x]=int(rev?out[x].size():in[x].size());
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

/** 小规模实例枚举所有满足约束的拓扑序。 */
void exact(int k,ll c,int len,bitset<N> used) {
	if(c>B || exactExpired)return;
	if(!(++exactVisits&16383) && seconds()>=deadline-.003) {
		exactExpired=true;return;
	}
	if(k>n) {cur.count();keep(cur);return;}
	for(int i=1;i<=n;i++)if(!used[i] && L[i]<=k && H[i]>=k &&
							  (before[i]&~used).none()) {
		cur.a[k]=i;used[i]=1;
		exact(k+1,c+1LL*len*P[i],len+O[i],used);
		used[i]=0;
	}
}

/** 子集动态规划寻找小规模预算内首解。 */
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
		int mask=size-1;
		for(int i=n;i>0;--i) {
			int x=parent[mask];
			cur.a[i]=x;mask^=1<<(x-1);
		}
		cur.count();keep(cur);
	}
}

constexpr int K=24;
struct List {int size,to[K];};
List go[N],backTo[N];
float loss[N][N],original[N][N];
double scale,slope,mult=1,price;
int quality;

/** 行列减价估计端口机会成本，并生成两个方向的候选弧。 */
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

// 将区间内 A B C 变成 C B A。B 为空时退化为三切口旋转。
struct Move {
	int a,b,c,d;

	/** 前缀向量的叉积给出三段全部交叉费用增量。 */
	inline ll charge(const Route& t) const {
		return 1LL*(t.u[d]-t.u[b])*(t.v[c]-t.v[a])
			  -1LL*(t.v[d]-t.v[b])*(t.u[c]-t.u[a]);
	}

	/** 按各段统一偏移检查时间窗和跨段依赖。 */
	bool ok(const Route& t) const {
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

	/** 枚举本次移动替换的所有接缝。 */
	template<class F> inline void arcs(F f) const {
		f(a,c);f(b,d);f(d,b==c?a:b);
		if(b!=c)f(c,a);
	}

	/** 执行块重排，并精确维护三个目标。 */
	void play(Route& t) const {
		t.c+=charge(t);
		arcs([&](int i,int j) {
			int x=t.a[i],y=t.a[i+1],z=t.a[j+1];
			t.g+=S[x][z]-S[x][y];
			t.e+=R[x][z]-R[x][y];
		});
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
int winner,splitRate;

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

	/** 缓存切口与根切口之间的价格和前缀差。 */
	inline Side& use(int i) {
		if(!(ready[i]&1)) {
			ready[i]|=1;
			side[i]={old(i),loss[t.a[h]][t.a[i+1]],loss[t.a[i]][t.a[h+1]],
					 t.u[i]-t.u[h],t.v[i]-t.v[h]};
		}
		return side[i];
	}

	/** 连续扫描时以覆盖区间代替逐项初始化标记。 */
	inline const Side& nearby(int i) {
		if(i<low || i>high) {
			if(i<low)low=i;else high=i;
			side[i]={old(i),loss[t.a[h]][t.a[i+1]],loss[t.a[i]][t.a[h+1]],
					 t.u[i]-t.u[h],t.v[i]-t.v[h]};
		}
		return side[i];
	}

	/** 每个结点保留少量最有希望继续修复的接缝。 */
	inline void store(Move move,float key,float gain,int port) {
		auto a=state.next;
		int k=min(count,Width-1);
		while(k && a[k-1].key<key)a[k]=a[k-1],--k;
		a[k]={move,key,gain,port};
		if(count<Width)++count;
		if(count==Width)threshold=a[Width-1].key;
	}

	/** 三切口旋转同时估算立即收束和继续修复的收益。 */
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

	/** 计算任意长度的四切口交换及最值得修复的新弧。 */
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

	/** 等长块可以越过固定位置。 */
	inline void bridge(int a,int c,int len) {
		int b=a+len,d=c+len;
		if(a<0 || d>n || b>=c)return;
		if(H[t.a[a+1]]<=c || L[t.a[c+1]]>a+1)return;
		four<false>(a,b,c,d);
	}

	/** 连续扩张旋转区间，遇到不可跨越的约束立即停止。 */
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

	/** 缓存中间切口两侧任务可到达的位置范围。 */
	inline bool possible(int a,int b,int c) {
		if(!(ready[b]&2)) {
			int x=t.a[b],y=t.a[b+1],l=L[y]-1,r=H[x];
			for(int z:in[y])l=max(l,t.pos[z]);
			for(int z:out[x])r=min(r,t.pos[z]-1);
			lo[b]=short(l);hi[b]=short(r);ready[b]|=2;
		}
		return a>=lo[b] && c<=hi[b];
	}

	/** 检查远端两个切口是否能与根构成有向旋转。 */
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

	/** 从候选表挑选扣除原接缝代价后最便宜的切口。 */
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

	/** 从两个方向延伸候选弧，补充远距离旋转。 */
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

	/** 固定分离子环的两个切口，联合求解其余两个重接切口。 */
	template<bool rev> void split(int a,int c) {
		int w=c-a;
		if(w<2 || c>=n)return;
		auto task=[&](int i){return t.a[rev?n+1-i:i];};
		auto pos=[&](int x){return rev?n+1-t.pos[x]:t.pos[x];};
		auto early=[&](int i,int x){return rev?H[x]-(n+1-i):i-L[x];};
		auto late=[&](int i,int x){return rev?n+1-i-L[x]:H[x]-i;};
		int ext=min({n-c,5+190/w,active?20:35});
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
			if(first<=b)continue;
			int l=max(1,b-a-leftSlack);
			int r=min({right,slack[b]-(c-b),b-a+rightSlack});
			for(int z=l;z<=r;z++) {
				int d=c+z;
				if constexpr(rev)four<true>(n-d,n-c,n-b,n-a);
				else four<true>(a,b,c,d);
			}
		}
	}

	/** 按两条候选重接弧的联合价格提名子环。 */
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

	/** 组合三切口、四切口和固定槽交换三个邻域。 */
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
	}
};

/** 最佳优先接续搜索，各分支以位掩码继承自己的禁忌弧。 */
bool tree(int h,int depth) {
	cap=depth;
	// 根结点直接引用当前排列，只有实际展开的分支才复制。
	node[0].root=cur.a[h];
	node[0].gain=0;
	target=heat*(hot?gumbel():logf(uniform01()));
	answer.key=target;
	noiseIndex=static_cast<unsigned short>(rnd());
	int undoX[4*Limit],undoY[4*Limit],size=0;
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

namespace Frontier {
// 接收双向动态规划找到的低损失远端逆序。
// 仅在后续局部搜索的前半程保留这条临时依赖。
Route starter;
bool ready;
int leftBound,rightBound,forceU,forceV;

/** 临时固定一个已经实现的逆序，允许其余任务自由重排。 */
struct Gate {
	int u=0,v=0;
	void lock() {
		if(!forceU || !forceV || cur.pos[forceU]>=cur.pos[forceV])return;
		u=forceU;v=forceV;
		out[u].push_back(v);
		in[v].push_back(u);
	}
	void release() {
		if(!u)return;
		out[u].pop_back();in[v].pop_back();
		u=v=0;
	}
	~Gate() {release();}
};
}

#ifndef MOSAIC_LANE
#define MOSAIC_LANE 32
#endif
#ifndef MOSAIC_KICK
#define MOSAIC_KICK 1
#endif
#ifndef MOSAIC_LABELS
#define MOSAIC_LABELS 6
#endif

namespace Mosaic {
// 父代为 Frontier / Mosaic 双桥版。
// 新机制把一组依赖链段与其余任务交织，固定任务继续占据原槽。
// 每条新接缝同时取得最佳前缀和后缀，能提取跨越多段的低损失逆序。
// 切线无改进时仍可产生下一轮起点，避免只利用立即获利的支持图。
// 截断标签前先尝试真实后缀接续，降低预算边缘的收益损失。
// 风险是分组会限制组内次序，过宽的交织图也会挤占局部搜索时间。
// LANE、KICK、LABELS 可分别消融扩张、逆序起点和多标签。
// 降费救援独立运行，所有实验图解均经整数重算和合法性验证。
constexpr int W=18,Pool=W+1;
constexpr int Lane=MOSAIC_LANE,Front=Lane+1,Cap=MOSAIC_LABELS;
static_assert(Lane>=0 && Lane<=48);
static_assert(Cap>=1 && Cap<=12);
constexpr int MaxV=N*(Pool+Front)+8;
constexpr int MaxE=N*(Pool*Pool+2*Front)+8;
constexpr ll INF=1LL<<60;
constexpr double Bad=-1e100;

struct Vertex {
	U64 key;
	int sum,total,first,head;
	ll low,high;
};
struct Edge {
	int to,x,next,minGain,maxGain;
	int follow,tailG,tailR;
	ll fee,plan;
	double upper;
};
struct Label {
	ll c;
	double key;
	int g,e,x,parent,link;
};

Vertex vertex[MaxV];
Edge edge[MaxE];
Label label[MaxE*Cap+2];
Route pool[Pool],history[4];
int size,turn,nv,ne,layerStart,indexTable[128];
U64 salt[N];
bool rev;
double unit,rho,mu,threshold;

/** 独立生成任务指纹，正反方向共用同一集合索引。 */
void init() {
	for(int i=1;i<=n;i++) {
		U64 z=U64(i)*0x9e3779b97f4a7c15ULL;
		z=(z^(z>>30))*0xbf58476d1ce4e5b9ULL;
		z=(z^(z>>27))*0x94d049bb133111ebULL;
		salt[i]=z^(z>>31);
	}
}

/** 保留本轮轨迹，末尾两个位置供最优解及历史解使用。 */
inline void sample(const Route& t) {
	if(size<W-1)pool[size++]=t;
}

/** 反向构图时交换产出和单价，交叉费用保持不变。 */
inline int amount(int x) {return rev?P[x]:O[x];}
inline int payment(int x) {return rev?O[x]:P[x];}
inline int gain(int x,int y) {return rev?S[y][x]:S[x][y];}
inline int risk(int x,int y) {return rev?R[y][x]:R[x][y];}
inline int position(int k) {return rev?n+1-k:k;}

/** 以层首编号作为时间戳，在开放寻址表中合并相同的前缀。 */
inline int extend(int from,int x) {
	const Vertex& u=vertex[from];
	U64 key=u.key^salt[x];
	int sum=u.sum+x,total=u.total+amount(x);
	int h=int(key&127);
	while(indexTable[h]>=layerStart) {
		int id=indexTable[h];
		const Vertex& v=vertex[id];
		if(v.key==key && v.sum==sum && v.total==total)return id;
		h=(h+1)&127;
	}
	indexTable[h]=nv;
	vertex[nv]={key,sum,total,-1,-1,INF,-INF};
	return nv++;
}

/** 每条转移只支付当前任务和已经执行集合之间的费用。 */
inline void connect(int from,int to,int x,bool unique) {
	Vertex& u=vertex[from];
	if(unique)for(int j=u.first;j>=0;j=edge[j].next)
		if(edge[j].to==to)return;
	Edge& e=edge[ne];
	e.to=to;e.x=x;e.next=u.first;
	e.fee=1LL*u.total*payment(x);
	u.first=ne++;
}

struct Ribbon {
	int seq[2][N],len[2],rank[N],side[N],need[2][N];
	int at[Front],used;

	/** 以弱接缝为起点，沿依赖闭包或亲本分歧抽取短序列。 */
	bool prepare(const Route& donor) {
		int freeCount=n-fixedCount;
		if(!Lane || freeCount<3)return false;
		int goal=min({Lane,freeCount-1,7+pick(max(1,Lane-6))});
		int mode=pick(5);
		if(chainGraph && pick(3))mode=1;
		float high=NEG;
		int pivot=0;
		for(int h=0;h<16;h++) {
			int k=1+pick(n),p=position(k),x=best.a[p];
			if(L[x]==H[x])continue;
			int a=best.a[p-1],b=best.a[p+1];
			float z=original[a][x]+original[x][b]
				   -.43f*min(1.6f,original[a][b]);
			z+=.11f*logf(1.f+abs(p-donor.pos[x]))+.31f*gumbel();
			if(z>high)high=z,pivot=k;
		}
		if(!pivot)return false;
		bitset<N> chosen,required;
		int left=goal;
		int start=max(1,pivot-pick(goal));
		float glue=.34f+.48f*uniform01();
		bool previousTaken=false;
		int cut=1+pick(n);
		for(int k=1;k<=n && left;k++) {
			int p=position(k),x=best.a[p];
			if(L[x]==H[x]) {
				previousTaken=false;
				continue;
			}
			bool take=k==pivot;
			if(mode==0)take|=k>=start;
			else {
				int y=best.a[position(k-1)];
				float arc=rev?original[x][y]:original[y][x];
				bool linked=previousTaken &&
					uniform01()<glue*clamp(.94f-arc,.13f,1.f);
				take|=linked;
				if(mode==1)take|=required[x];
				if(mode==2)take|=pick(n)<max(1,goal/2);
				if(mode==3)take|=k>cut && position(donor.pos[x])<=cut;
				if(mode==4) {
					int d=position(donor.pos[x])-k;
					take|=d>2 && pick(n)<min(n,goal*2+3*d);
				}
			}
			if(take) {
				chosen.set(x);--left;
				if(mode==1)required|=rev?before[x]:after[x];
			}
			previousTaken=take;
		}
		if(chosen.none())return false;
		len[0]=len[1]=used=0;
		fill(rank,rank+n+1,0);
		for(int k=1;k<=n;k++) {
			int x=best.a[position(k)];
			if(L[x]==H[x])continue;
			int s=side[x]=chosen[x]?0:1;
			rank[x]=++len[s];
			seq[s][rank[x]]=x;
		}
		if(!len[0] || !len[1])return false;
		// 每条序列的前驱集合只需记录最大的已需求序号。
		for(int x=1;x<=n;x++) {
			need[0][x]=need[1][x]=0;
			for(int y:rev?out[x]:in[x])if(rank[y]) {
				int s=side[y];
				need[s][x]=max(need[s][x],rank[y]);
			}
		}
		fill(at,at+Front,-1);
		at[0]=0;
		return true;
	}

	/** 从每个可达交织前缀扩展两种首项，固定槽只扩展其指定任务。 */
	void advance(int p) {
		int next[Front];
		fill(next,next+len[0]+1,-1);
		int anchor=best.a[p];
		bool fixed=L[anchor]==H[anchor];
		int lo=max(0,used-len[1]),hi=min(len[0],used);
		for(int i=lo;i<=hi;i++)if(at[i]>=0) {
			int j=used-i;
			auto add=[&](int x,int ni) {
				if(p<L[x] || p>H[x] || need[0][x]>i || need[1][x]>j)return;
				int& id=next[ni];
				if(id<0)id=extend(at[i],x);
				connect(at[i],id,x,true);
			};
			if(fixed)add(anchor,i);
			else {
				if(i<len[0])add(seq[0][i+1],i+1);
				if(j<len[1])add(seq[1][j+1],i);
			}
		}
		if(!fixed)++used;
		memcpy(at,next,(len[0]+1)*sizeof(int));
	}
} ribbon;

/** 将交织网格与采样图的相同集合合并，允许两种路径在途中互换。 */
bool build(double end,int count,bool extra) {
	nv=1;ne=0;
	vertex[0]={0,0,0,-1,-1,INF,-INF};
	memset(indexTable,0,sizeof indexTable);
	int at[Pool]={},first=0,last=1;
	for(int k=1;k<=n;k++) {
		if(!(k&15) && seconds()>=end)return false;
		int p=position(k);
		layerStart=nv;
		for(int i=0;i<count;i++)at[i]=extend(at[i],pool[i].a[p]);
		int nativeEnd=nv;
		for(int u=first;u<last;u++) {
			const Vertex& a=vertex[u];
			for(int v=layerStart;v<nativeEnd;v++) {
				const Vertex& b=vertex[v];
				int x=b.sum-a.sum;
				if(unsigned(x-1)>=unsigned(n) || (a.key^salt[x])!=b.key)continue;
				if(a.total+amount(x)!=b.total || p<L[x] || p>H[x])continue;
				connect(u,v,x,false);
			}
		}
		if(extra)ribbon.advance(p);
		first=layerStart;last=nativeEnd;
	}
	return nv==layerStart+1 && ne>0;
}

/** 反向求后缀费用范围、收益区间和给定价格的最优后缀费用。 */
bool bounds(double end,double lambda,double& gap,ll& predicted) {
	mu=unit*lambda;
	threshold=best.g-rho*best.e-unit*best.c-(mu-unit)*B;
	int finish=nv-1;
	vertex[finish].low=vertex[finish].high=0;
	for(int i=finish-1;i>=0;--i) {
		if(!(i&255) && seconds()>=end)return false;
		Vertex& u=vertex[i];
		u.low=INF;u.high=-INF;
		for(int j=u.first;j>=0;j=edge[j].next) {
			Edge& e=edge[j];
			const Vertex& v=vertex[e.to];
			e.upper=Bad;
			if(v.low==INF)continue;
			double high=Bad;
			int lo=INT_MAX,hi=INT_MIN;
			ll plan=0;
			e.follow=-1;e.tailG=e.tailR=0;
			if(e.to==finish)high=0,lo=hi=0;
			else for(int k=v.first;k>=0;k=edge[k].next) {
				const Edge& f=edge[k];
				if(f.upper<Bad/2)continue;
				int g=gain(e.x,f.x),r=risk(e.x,f.x);
				double z=f.upper+g-rho*r;
				if(z>high) {
					high=z;plan=f.fee+f.plan;
					e.follow=k;
					e.tailG=g+f.tailG;
					e.tailR=r+f.tailR;
				}
				lo=min(lo,g+f.minGain);
				hi=max(hi,g+f.maxGain);
			}
			if(high<Bad/2)continue;
			e.minGain=lo;e.maxGain=hi;e.plan=plan;
			e.upper=high-mu*e.fee;
			u.low=min(u.low,e.fee+v.low);
			u.high=max(u.high,e.fee+v.high);
		}
	}
	if(vertex[0].low==INF || vertex[0].low+c0>B)return false;
	double high=Bad;
	predicted=c0;
	for(int j=vertex[0].first;j>=0;j=edge[j].next) {
		const Edge& e=edge[j];
		if(e.upper>high)high=e.upper,predicted=c0+e.fee+e.plan;
	}
	gap=Q-mu*c0+high-threshold;
	return high>Bad/2;
}

/** 拼接指定接缝两侧的最优路径，按正反扫描方向恢复完整排列。 */
bool decode(Route& t,int prefix,int suffix) {
	int stack[N],count=0,k=0;
	for(int j=prefix;j>=0;j=label[j].parent) {
		if(count>=n)return false;
		stack[count++]=label[j].x;
	}
	while(count)t.a[position(++k)]=stack[--count];
	for(int j=suffix;j>=0;j=edge[j].follow) {
		if(k>=n)return false;
		t.a[position(++k)]=edge[j].x;
	}
	if(k!=n)return false;
	t.count();
	return t.c<=B && legal(t);
}

int lastUse[N];

/** 正向求各末任务最优前缀，与反向表组合得到每条逆序接缝的完整代价。 */
void marginal(double end) {
	static int head[MaxV];
	fill(head,head+nv,-1);
	int prefix=-1,suffix=-1,chosenU=0,chosenV=0;
	float highest=NEG;
	int distance=min(12,max(3,n/28));
	double reference=best.g-rho*best.e-mu*best.c;
	for(int i=0;i<nv-1;i++) {
		if(!(i&127) && seconds()>=end)return;
		for(int j=vertex[i].first;j>=0;j=edge[j].next) {
			const Edge& e=edge[j];
			if(e.upper<Bad/2)continue;
			Label winner{};
			winner.key=Bad;
			if(!i)winner={c0+e.fee,Q-mu*(c0+e.fee),Q,0,e.x,-1,-1};
			for(int p=head[i];p>=0;p=label[p].link) {
				const Label& a=label[p];
				int g=gain(a.x,e.x),r=risk(a.x,e.x);
				double z=a.key+g-rho*r;
				double value=z-mu*e.fee;
				if(value>winner.key)
					winner={a.c+e.fee,value,a.g+g,a.e+r,e.x,p,-1};

				int span=position(best.pos[a.x])-position(best.pos[e.x]);
				if(span<distance || a.c+e.fee+e.plan>B)continue;
				double delta=(z+e.upper-reference)/scale;
				if(delta< -3.8)continue;
				int u=rev?e.x:a.x,v=rev?a.x:e.x;
				// 保留实际收益曲率，避免切线偏爱收益波动过大的起点。
				if(best.g) {
					double d=double(a.g+g+e.tailG-best.g)/best.g;
					if(d<=-1.)continue;
					delta+=best.g*(log1p(d)-d)/scale;
				}
				float key=float(delta)+.145f*logf(float(span))
						 -.24f*max(0.f,original[u][v])+.17f*gumbel();
				key-=.105f*max(0,6-(turn-lastUse[u]));
				key-=.105f*max(0,6-(turn-lastUse[v]));
				if(key>highest) {
					highest=key;prefix=p;suffix=j;
					chosenU=u;chosenV=v;
				}
			}
			if(winner.key<Bad/2)continue;
			winner.link=head[e.to];
			label[j]=winner;
			head[e.to]=j;
		}
	}
	if(prefix<0 || suffix<0)return;
	Route t{};
	if(!decode(t,prefix,suffix) || t.pos[chosenU]+1!=t.pos[chosenV])return;
	Frontier::starter=t;
	Frontier::forceU=chosenU;Frontier::forceV=chosenV;
	Frontier::leftBound=best.pos[chosenV];
	Frontier::rightBound=best.pos[chosenU];
	Frontier::ready=true;
	lastUse[chosenU]=lastUse[chosenV]=turn;
}

/** 两条指数加权直线的差为线性函数，只需检查最不利的后缀收益。 */
inline bool dominates(const Label& a,const Label& b,const Edge& e) {
	if(a.c>b.c && a.c+vertex[e.to].high>B)return false;
	if(a.g>=b.g && a.e<=b.e && a.c<=b.c)return true;
	double d=double(a.c-b.c)/B+.000002*(a.e-b.e);
	int tail=d>=0?e.maxGain:e.minGain;
	double ratio;
	// 小指数的保守上界，数值临界时保留两个标签。
	if(abs(d)<.25)ratio=d+d*d*(d<0?.5:.55);
	else ratio=expm1(d);
	return double(a.g-b.g)>(b.g+double(tail))*ratio+1e-7;
}

/** 容量不足时保护最低费用、最高切线收益和能接上预测后缀的标签。 */
inline void reduce(Label* a,int& count,ll allowance) {
	int cheapest=0,highest=0,fit=-1;
	double fitValue=Bad;
	for(int i=0;i<count;i++) {
		if(a[i].c<a[cheapest].c)cheapest=i;
		if(a[i].key>a[highest].key)highest=i;
		if(a[i].c<=allowance) {
			double z=a[i].key+(mu-unit)*a[i].c;
			if(z>fitValue)fitValue=z,fit=i;
		}
	}
	int drop=-1;
	double worst=1e100;
	for(int i=0;i<count;i++) {
		if(i==cheapest || i==highest || (Cap>=3 && i==fit))continue;
		// 估计删除该标签后，较便宜的标签可以替代多少收益。
		double value=a[i].key+(mu-unit)*a[i].c;
		double replacement=Bad;
		for(int j=0;j<count;j++)if(j!=i && a[j].c<=a[i].c)
			replacement=max(replacement,a[j].key+(mu-unit)*a[j].c);
		double regret=replacement<Bad/2?1e20:max(0.,value-replacement);
		double merit=regret+.15*(a[i].key-a[highest].key)
					 -.08*mu*max(0LL,a[i].c-allowance);
		if(merit<worst)worst=merit,drop=i;
	}
	if(drop<0)drop=highest?0:1;
	a[drop]=a[--count];
}

/** 对同一集合与末任务的候选维护有界未来目标包络。 */
inline void insert(Label* a,int& count,const Label& t,const Edge& e) {
	if constexpr(Cap==1) {
		if(!count || t.key>a[0].key)a[0]=t;
		count=1;
		return;
	}
	for(int i=0;i<count;) {
		if(dominates(a[i],t,e))return;
		if(dominates(t,a[i],e))a[i]=a[--count];
		else ++i;
	}
	a[count++]=t;
	if(count>Cap)reduce(a,count,B-e.plan);
}

/** 切线上界剪枝，丢弃标签前先实际接上其最优后缀并更新可行下界。 */
bool optimize(double end,double lambda,bool kick) {
	unit=double(best.g)/B;
	rho=.000002*best.g;
	double gap;
	ll predicted;
	if(!bounds(end,1.,gap,predicted))return false;
	if(predicted>B && unit>0 && gap>1e-7 && seconds()+.0003<end) {
		double d=gap/(unit*max(1LL,predicted-best.c));
		double price2=1.+clamp(.94*d,0.,max(4.,2.*lambda));
		if(price2>1.00001 && !bounds(end,price2,gap,predicted))return false;
	}
	// 即使图内不存在立即改进，也能利用带指定逆序的近优路径。
	if(kick && seconds()+.0003<end)marginal(end);
	if(gap<=1e-7 || seconds()>=end)return false;

	label[0]={c0,Q-mu*c0,Q,0,0,-1,-1};
	vertex[0].head=0;
	int used=1,finish=nv-1;
	double high=record,initial=threshold;
	Label winner{};
	int following=-1;
	bool found=false;
	for(int i=0;i<finish;i++) {
		if(!(i&63) && seconds()>=end)break;
		const Vertex& u=vertex[i];
		if(u.head<0)continue;
		for(int j=u.first;j>=0;j=edge[j].next) {
			const Edge& e=edge[j];
			if(e.upper<Bad/2)continue;
			Vertex& v=vertex[e.to];
			Label candidate[Cap+1];
			int count=0;
			for(int p=u.head;p>=0;p=label[p].link) {
				const Label& a=label[p];
				ll cost=a.c+e.fee;
				if(cost+v.low>B)continue;
				int g=gain(a.x,e.x),r=risk(a.x,e.x);
				double seam=g-rho*r;
				double bound=a.key+seam+e.upper;
				if(bound<threshold-1e-6)continue;
				Label t{cost,a.key+seam-mu*e.fee,a.g+g,a.e+r,e.x,p,-1};
				ll complete=cost+e.plan;
				if(complete<=B &&
				   bound+(mu-unit)*(complete-B)>=threshold-1e-6) {
					int tg=t.g+e.tailG,tr=t.e+e.tailR;
					double z=tg*exp(-double(complete)/B-.000002*tr);
					if(z>high) {
						high=z;winner=t;following=e.follow;
						winner.c=complete;winner.g=tg;winner.e=tr;
						found=true;
						if(record>0)threshold=initial+best.g*log(high/record);
					}
				}
				if(e.to!=finish && bound>=threshold-1e-6)
					insert(candidate,count,t,e);
			}
			for(int k=0;k<count;k++) {
				candidate[k].link=v.head;
				label[used]=candidate[k];
				v.head=used++;
			}
		}
	}
	if(!found)return false;
	// 保存的是接续前最后一条边，后缀由反向决策表恢复。
	Route t{};
	int stack[N],length=0,k=0;
	for(Label a=winner;a.x;a=label[a.parent]) {
		if(length>=n || a.parent<0 || a.parent>=used)return false;
		stack[length++]=a.x;
	}
	while(length)t.a[position(++k)]=stack[--length];
	for(int j=following;j>=0;j=edge[j].follow) {
		if(k>=n)return false;
		t.a[position(++k)]=edge[j].x;
	}
	if(k!=n)return false;
	t.count();
	if(t.c!=winner.c || t.g!=winner.g || t.e!=winner.e ||
	   t.c>B || !legal(t))return false;
	double old=record;
	keep(t);
	return record>old;
}

/** 正反交替抽取短序列，复用采样图并按额度选择是否计算接缝边际。 */
bool fuse(double end,double lambda,bool expand,bool kick) {
	if(size<2 || seconds()>=end)return false;
	int count=size;
	size=0;
	int donor=count-1;
	if(!memcmp(pool[donor].a+1,best.a+1,n*sizeof(int)))donor=count*2/3;
	pool[count++]=best;
	rev=(turn&1);
	if(expand && turn && turn%3) {
		int age=min(turn,1+int((unsigned(turn)*2654435761u)>>30));
		pool[count]=history[(turn-age)&3];
		if(!pick(3))donor=count;
		++count;
	}
	history[turn&3]=cur;
	++turn;
	bool extra=expand && ribbon.prepare(pool[donor]);
	if(!build(end,count,extra))return false;
	double old=record;
	optimize(end,lambda,kick && extra && MOSAIC_KICK);
	if(Frontier::ready)keep(Frontier::starter);
	return record>old;
}
}

namespace Fee {
Route t;

/** 沿单调方向移动一个任务，用最短路选择被依次腾出的槽位。 */
template<int D>
void path(int l) {
	int *a=t.a,*p=t.pos,*u=t.u,*v=t.v;
	int x=a[l],last=D==1?H[x]:L[x];
	for(int y:D==1?out[x]:in[x])
		if(D*(p[y]-last)<=0)last=p[y]-D;
	if(D*(last-l)<1)return;
	ll dist[N];int parent[N];
	dist[l]=0;
	int bestAt=l;
	for(int j=l+D;j!=last+D;j+=D) {
		int y=a[j],first=D==1?max(l,L[y]):min(l,H[y]);
		for(int z:D==1?in[y]:out[y])if(D*(p[z]-first)>0)first=p[z];
		ll dx=P[x]-P[y],dy=O[y]-O[x];
		int q=D==1?j-1:j;
		ll base=dx*u[q]+dy*v[q]+D*(1LL*O[y]*P[x]-1LL*O[x]*P[y]);
		ll value=1LL<<58;
		int at=l;
		for(int i=first;i!=j;i+=D) {
			int k=D==1?i:i-1;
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

/** 正反两向搜索槽位路径，完成一轮后验证全解。 */
void improve(double end) {
	t=cheap;
	for(int pass=0;pass<4 && record<0;pass++) {
		ll old=t.c;
		for(int j=1;j<=n;j++) {
			// 中断时也提交已完成的合法降费路径。
			if(!(j&7) && (seconds()>=end || t.c<=B)) {
				t.count();
				if(legal(t))keep(t);
				return;
			}
			if(pass&1)path<-1>(j);else path<1>(n+1-j);
			// 首次进入预算就结束本轮，立即验证并提交。
			if(t.c<=B)break;
		}
		t.count();
		if(legal(t))keep(t);
		else return;
		if(record>=0 || ((pass&1) && old==t.c))break;
	}
}

/** 固定背景任务，把交叉费用化为一元项，精确优化一组自由槽。 */
void slots(double end) {
	constexpr int W=13;
	static ll dp[1<<W];
	static int sum[1<<W],from[1<<W];
	int place[N],cnt=0;
	for(int i=1;i<=n;i++)if(L[cheap.a[i]]<H[cheap.a[i]])place[cnt++]=i;
	for(int start=0;start<cnt && seconds()<end && record<0;start+=W/2) {
		int k=min(W,cnt-start);
		if(k<2)break;
		int id[N]={},x[W],need[W]={},allow[W]={};
		ll unary[W][W];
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

/** 独立的纯费用交织动态规划，剔除固定槽后计算其全部交叉费用。 */
void weave(double end,bool annealed=false) {
	static unsigned char parent[N][N];
	static unsigned turn;
	constexpr ll inf=1LL<<60;
	for(int batch=0;batch<512 && record<0 && seconds()<end;batch++) {
		Route r=annealed && batch%3==0?cur:cheap;
		int a[2][N],sum[2][N]={},len[2]={};
		int group[N]={},rank[N]={},need[N]={};
		int slot[N],left[N],right[N],cnt=0;
		int fixedO=0,fixedP=0;
		for(int i=1;i<=n;i++)if(L[r.a[i]]==H[r.a[i]])
			fixedP+=P[r.a[i]];
		int mode=turn++%6;
		int l=1+pick(n),h=1+pick(n);
		if(l>h)swap(l,h);
		int color=pick(2),chunk=2+pick(12);
		double cut=.13+.74*uniform01();
		for(int i=1;i<=n;i++) {
			int x=r.a[i];
			if(L[x]==H[x]) {
				fixedO+=O[x];fixedP-=P[x];
				continue;
			}
			int c;
			if(mode==0)c=double(P[x])/(P[x]+.2*O[x])>cut;
			else if(mode==1)c=pick(2);
			else if(mode==2)c=i>=l && i<=h;
			else if(mode==3)c=priorityPath[0][x]>cut;
			else if(mode==4) {
				if(!pick(chunk))color^=1;
				c=color;
			} else c=(i+pick(4))&1;
			group[x]=c;
			int j=rank[x]=++len[c];
			a[c][j]=x;sum[c][j]=sum[c][j-1]+O[x];
			slot[++cnt]=i;left[cnt]=fixedO;right[cnt]=fixedP;
		}
		if(!len[0] || !len[1])continue;
		for(int i=1;i<=cnt;i++) {
			int x=r.a[slot[i]];
			for(int y:in[x])if(rank[y] && group[x]!=group[y])
				need[x]=max(need[x],rank[y]);
		}
		ll d[N];
		fill(d,d+len[1]+1,inf);
		d[0]=0;
		for(int i=0;i<=len[0];i++) {
			if(!(i&31) && seconds()>=end)return;
			for(int j=0;j<=len[1];j++) {
				int k=i+j;
				if(!k)continue;
				int p=slot[k],u=sum[0][i]+sum[1][j]+left[k];
				ll val=inf;
				int from=0;
				if(i && d[j]<inf) {
					int x=a[0][i];
					if(need[x]<=j && L[x]<=p && p<=H[x])
						val=d[j]+1LL*(u-O[x])*P[x]+1LL*right[k]*O[x];
				}
				if(j && d[j-1]<inf) {
					int x=a[1][j];
					if(need[x]<=i && L[x]<=p && p<=H[x]) {
						ll z=d[j-1]+1LL*(u-O[x])*P[x]+1LL*right[k]*O[x];
						if(z<val)val=z,from=1;
					}
				}
				d[j]=val;parent[i][j]=from;
			}
		}
		if(d[len[1]]==inf)continue;
		int i=len[0],j=len[1];
		for(int k=cnt;k;k--) {
			if(parent[i][j])r.a[slot[k]]=a[1][j--];
			else r.a[slot[k]]=a[0][i--];
		}
		r.count();
		if(r.c<cheap.c && legal(r)) {
			keep(r);
			if(r.c<=B)return;
		}
	}
}

/** 正反方向扫描稳定二分，强制携带所有依赖后继并累计准确节省量。 */
template<int D>
void scanClosure(int start,ll& high,Route& winner) {
	bitset<N> required;
	int color[N],carried=0,advanced=0,room=n+1;
	ll u=0,v=0,saving=0;
	int limit=D==1?n-start+1:start;
	for(int i=0;i<limit;i++) {
		int p=start+D*i,x=cheap.a[p];
		if(!i || required[x]) {
			color[i]=1;
			required|=D==1?after[x]:before[x];
			room=min(room,advanced+(D==1?H[x]-p:p-L[x]));
			++carried;u+=O[x];v+=P[x];
		} else {
			if(advanced>=room || (D==1?p-L[x]:H[x]-p)<carried)break;
			color[i]=0;
			saving+=D*(u*P[x]-v*O[x]);
			++advanced;
			if(saving<=high)continue;
			high=saving;
			winner=cheap;
			int k=0;
			for(int type=0;type<2;type++)
				for(int j=0;j<=i;j++)if(color[j]==type)
					winner.a[start+D*k++]=cheap.a[start+D*j];
			if(cheap.c-high<=B)return;
		}
	}
}

/** 交替使用闭包搬移和槽位路径，消除跨链的大范围费用逆序。 */
void closure(double end) {
	for(int pass=0;pass<16 && record<0 && seconds()<end;pass++) {
		ll high=0;
		Route winner{};
		for(int i=1;i<=n;i++) {
			if(!(i&15) && seconds()>=end)break;
			scanClosure<1>(i,high,winner);
			if(cheap.c-high<=B)break;
			scanClosure<-1>(i,high,winner);
			if(cheap.c-high<=B)break;
		}
		if(!high)return;
		winner.count();
		if(winner.c!=cheap.c-high || !legal(winner))return;
		keep(winner);
		if(record>=0)return;
		if(pass%4==3)improve(end);
	}
}
}

/** 用预算偏差更新费用乘子，最终验收始终使用原始目标。 */
inline void updatePrice() {
	if(!repair) {
		double over=(double(cur.c)-B)/max(1.,double(B-cheap.c));
		mult=clamp(mult*exp(clamp(.15*over,-.055,.06)),1.,2048.);
	}
	price=mult*slope;
}

/** 在退火、接缝搜索和次序翻转之间分配剩余时间。 */
void solve(double end,bool rescue) {
	repair=rescue;
	cur=repair?cheap:best;
	market(cur);
	mult=1;
	double begin=seconds(),update=begin;
	if(begin>=end)return;
	int tries=0,ok=0,epoch=0;
	float bias=0;
	Mosaic::size=0;
	Frontier::ready=false;
	int macroAttempts=0,macroHits=0;
	double macroStartScore=record;
	// 交织图按实际耗时扣款，直接改进和逆序起点的效果分别统计。
	double mosaicBudget=.003;
	int mosaicTries=0,mosaicHits=0;

	while(seconds()<end) {
		double cycleStart=seconds();
		double f=(cycleStart-begin)/(end-begin);
		hot=repair || f<.215;
		bool burst=!repair && f>.655;
		if(burst || (!repair && f>.21 && epoch%12==0))cur=best;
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

		for(int i=0;i<=n;i++) {
			int x=cur.a[i];
			previous[x]=cur.a[i+1];
		}

		Frontier::Gate gate;
		bool flipped=false;
		// 从已经具有完整低损失前后缀的逆序出发，集中修复其附近的接缝。
		if(!hot && Frontier::ready && seconds()+.006<end) {
			macroStartScore=record;
			cur=Frontier::starter;
			flipped=true;
			++macroAttempts;
			gate.lock();
			int l=Frontier::leftBound,r=Frontier::rightBound;
			root=(l+r)/2;
			width=min(n,(r-l)/2+10);
			rounds=min(500,178+2*(r-l)+pick(95));
			goal=min(.24f*n,float(9+pick(21)));
			sweep=false;
		}
		Frontier::ready=false;

		int sampleStep=max(20,rounds/(Mosaic::W-3));
		bool collect=!repair && !hot && (burst || f>.32 || flipped);
		if(collect) {
			Mosaic::size=0;
			Mosaic::sample(cur);
		}

		for(int z=0;z<rounds;z++) {
			float phase=float(z)/rounds;
			if(!(z&7)) {
				if(seconds()>=end || (repair && record>=0))return;
				// 新次序的接缝恢复后撤去临时约束，允许搜索自行选择最终方向。
				if(flipped && phase>.62f)gate.release();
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
					if(flipped)rent=.12f*max(0.f,1.f-2.1f*phase);
					for(int i=0;i<=n;i++) {
						int y=previous[i];
						loss[i][y]=original[i][y]+rent;
					}
				}
			}
			int h=pick(n+1);
			if(!hot) {
				float top=NEG;
				bool local=(burst || flipped) && nd && pick(10)<(flipped?7:8);
				int center=sweep?(root+n+1+direction*int(phase*(n+1)))%(n+1):root;
				for(int i=0;i<5;i++) {
					int a;
					if(local)a=clamp(cur.pos[changed[pick(nd)]]+pick(5)-2,0,n);
					else if((burst || sweep || flipped) && pick(4))
						a=clamp(center+pick(2*width+1)-width,0,n);
					else a=pick(n+1);
					float value=loss[cur.a[a]][cur.a[a+1]]+.245f*gumbel();
					if(value>top)top=value,h=a;
				}
			}

			if(hot)heat=repair?float(.72*exp(-5*f)):float(.42*exp(-12*f+bias));
			else if(flipped)
				heat=.175f*expf(-4.8f*max(0.f,phase-.25f));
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
			int depth=hot?(k<3 && !repair?5:1):burst?8+int(phase*15):9+int(f*14);
			if(flipped)depth=9+int(phase*13);
			bool did=tree(h,depth);
			if(repair && record>=0)return;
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

		gate.release();
		for(int i=0;i<=n;i++)loss[i][previous[i]]=original[i][previous[i]];
		if(collect) {
			double now=seconds();
			double share=mosaicTries<10?.115:
						 mosaicHits*5>=mosaicTries?.17:
						 mosaicHits*15>=mosaicTries?.095:.045;
			if(mult>1.05)share+=.035;
			if(macroHits*4>macroAttempts && macroAttempts>=4)share+=.025;
			mosaicBudget=min(.014,mosaicBudget+(now-cycleStart)*share);
			if(now+.001<end && mosaicBudget>-.0015) {
				Mosaic::sample(cur);
				bool expand=mosaicBudget>0;
				int chance=burst?44:12;
				if(chainGraph)chance+=15;
				if(macroAttempts>=8 && !macroHits)chance/=2;
				if(macroAttempts>=5 && macroHits*4>macroAttempts)chance+=12;
				bool kick=expand && !flipped && pick(100)<chance;
				double stop=min(end,now+max(.003,mosaicBudget+.005));
				bool improved=Mosaic::fuse(stop,mult,expand,kick);
				mosaicBudget-=seconds()-now;
				if(expand) {
					++mosaicTries;
					mosaicHits+=improved;
					if(mosaicTries>=64)mosaicTries/=2,mosaicHits/=2;
				}
				if(improved && !burst && !pick(2))cur=best;
			}
		}
		if(flipped) {
			macroHits+=record>macroStartScore;
			if(!burst && cur.value()<record*.993)cur=best;
			if(macroAttempts>=24) {
				macroAttempts/=2;macroHits/=2;
			}
		}
		if(repair && epoch%10==0 && seconds()+.008<end) {
			Fee::improve(min(end,seconds()+.018));
			if(record>=0)return;
			if(epoch%30==0) {
				Fee::weave(min(end,seconds()+.015),true);
				if(record>=0)return;
				if(m && seconds()+.012<end) {
					Fee::closure(min(end,seconds()+.026));
					if(record>=0)return;
				}
				cur=cheap;
			}
		}
	}
}

/** 优先确保预算可行，再用全部剩余时间优化真实得分。 */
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
			if(record<0)Fee::weave(min(end,seconds()+.065));
			if(record<0 && m)Fee::closure(min(end,seconds()+.085));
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