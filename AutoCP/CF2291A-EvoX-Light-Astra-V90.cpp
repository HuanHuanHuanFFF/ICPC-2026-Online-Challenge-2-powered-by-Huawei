#include <algorithm>
#include <bitset>
#include <chrono>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <cstdint>
#include <climits>
#include <utility>
#include <vector>

#ifndef SEARCH_MS
#define SEARCH_MS 4500
#endif

namespace routing {
using namespace std;
using i64 = long long;
using Mask = uint64_t;
using Clock = chrono::steady_clock;
const auto startTime = Clock::now();

constexpr int N = 503, K = 30;
constexpr double RR = 0.000002;
constexpr double limit = SEARCH_MS - 18.0;

/*
先利用拓扑传播和最早饱和截止期构造排列，再交替执行退火与束搜索。
费用按有序任务对分解，交换连续块时仅计算跨块费用变化。

束搜索允许同时重排最多60个块。对已经拆开的连接，分别估计
尚未匹配的入口和出口的替代收益，减少贪心选择造成的后续损失。
每个前缀都尝试按原序接回全部剩余块，因此能够提前发现改进。
预算修复属于启发式搜索，最终按真实非线性得分保存可行答案。
*/

struct Edge {
  int g, r;
  Edge operator+(Edge b) const { return {g+b.g,r+b.r}; }
  Edge operator-(Edge b) const { return {g-b.g,r-b.r}; }
};

int n, quality, out[N], price[N], lo[N], hi[N];
int matrix[N][N];
i64 budget, baseCost, cost, bestCost = LLONG_MAX;
double invB, bestValue = -1;
vector<int> pred[N], succ[N];
bitset<N> before[N], after[N];
bool windows, constraints;

int path[N], best[N], pos[N], work[N];
int sumO[N], sumP[N], gain, risk;
short cand[2][N][K];
int countCand[2][N];
double temperature, penalty = 2, costScale, negLog[4096];
int changes;
uint64_t seed = 0x76d7b82a3e954fc1ULL;

// 返回从初始化开始经过的毫秒数，包含输入时间。
double elapsed() {
  return chrono::duration<double,milli>(Clock::now()-startTime).count();
}

// 使用异或移位生成快速伪随机数。
inline uint32_t random32() {
  seed ^= seed >> 12;
  seed ^= seed << 25;
  seed ^= seed >> 27;
  return uint32_t(seed*2685821657736338717ULL >> 32);
}

// 将随机数映射到半开区间。
inline int pick(int k) {
  return int(uint64_t(random32())*k >> 32);
}

// 分批读取标准输入字符。
int nextChar() {
  static unsigned char buf[32768];
  static int at, size;
  if (at == size) {
    at = 0;
    size = int(fread(buf,1,sizeof(buf),stdin));
    if (!size) return -1;
  }
  return buf[at++];
}

// 将有限小数精确转换为指定精度的定点整数。
i64 number(int digits = 0) {
  int c = nextChar();
  while (c >= 0 && c <= 32) c = nextChar();
  i64 x = 0;
  while (c >= '0' && c <= '9') {
    x = x*10+c-'0';
    c = nextChar();
  }
  if (c == '.') {
    c = nextChar();
    while (c >= '0' && c <= '9') {
      x = x*10+c-'0';
      --digits;
      c = nextChar();
    }
  }
  while (digits-- > 0) x *= 10;
  return x;
}

// 解包千分制收益和风险。
inline Edge edge(int u, int v) {
  int x = matrix[u][v];
  return {x>>10,x&1023};
}

// 连接切口i的左端与切口j的右端。
inline Edge arc(int i, int j) {
  return edge(path[i],path[j+1]);
}

// 读入实例，预先合并与执行顺序无关的费用。
void input() {
  n = int(number());
  int initial = int(number());
  budget = number();
  invB = 1.0/budget;
  for (int i=1; i<=n; ++i) {
    quality += int(number(3));
    out[i] = int(number());
    price[i] = int(number());
    baseCost += i64(initial)*price[i]+number()*out[i];
  }
  for (int i=1; i<=n; ++i)
    for (int j=1; j<=n; ++j)
      matrix[i][j] = int(number(3))<<10;
  for (int i=1; i<=n; ++i)
    for (int j=1; j<=n; ++j)
      matrix[i][j] |= int(number(3));

  int m = int(number());
  constraints = m != 0;
  while (m--) {
    int u = int(number()), v = int(number());
    pred[v].push_back(u);
    succ[u].push_back(v);
  }
  for (int i=1; i<=n; ++i) {
    lo[i] = int(number());
    hi[i] = int(number());
    windows |= lo[i]!=1 || hi[i]!=n;
  }
}

// 传播位置界，在最早饱和截止期内优先选择低费用比任务。
void construct() {
  int deg[N]={}, topo[N], due[N]={};
  int tail=0;
  for (int i=1; i<=n; ++i) {
    deg[i]=int(pred[i].size());
    if (!deg[i]) topo[tail++]=i;
  }
  for (int k=0; k<n; ++k) {
    int u=topo[k];
    lo[u]=max(lo[u],1+int(before[u].count()));
    for (int v: succ[u]) {
      lo[v]=max(lo[v],lo[u]+1);
      before[v]|=before[u];
      before[v].set(u);
      if (!--deg[v]) topo[tail++]=v;
    }
  }
  for (int k=n-1; k>=0; --k) {
    int u=topo[k];
    hi[u]=min(hi[u],n-int(after[u].count()));
    for (int v: pred[u]) {
      hi[v]=min(hi[v],hi[u]-1);
      after[v]|=after[u];
      after[v].set(u);
    }
    deg[u]=int(pred[u].size());
    ++due[hi[u]];
  }
  for (int t=1; t<=n; ++t) {
    int d=t, total=0;
    for (; d<=n; ++d) {
      total+=due[d];
      if (total==d-t+1) break;
    }
    int u=0;
    for (int v=1; v<=n; ++v) {
      if (deg[v] || lo[v]>t || hi[v]>d) continue;
      i64 diff=i64(out[v])*price[u]-i64(out[u])*price[v];
      if (!u || diff<0 || (!diff && hi[v]<hi[u])) u=v;
    }
    best[t]=u;
    deg[u]=-1;
    --due[hi[u]];
    for (int v: succ[u]) --deg[v];
  }
}

// 可行之前保留最低费用，可行之后保留最高真实得分。
void remember() {
  if (cost>budget) {
    if (cost>=bestCost) return;
  } else {
    double value=gain*exp(-cost*invB-RR*risk);
    if (value<=bestValue) return;
    bestValue=value;
  }
  bestCost=cost;
  memcpy(best,path,sizeof(path));
}

// 重新计算位置索引、费用前缀和以及完整目标值。
void measure() {
  cost=baseCost;
  gain=quality;
  risk=0;
  for (int i=1; i<=n; ++i) {
    int u=path[i];
    pos[u]=i;
    cost+=i64(sumO[i-1])*price[u];
    sumO[i]=sumO[i-1]+out[u];
    sumP[i]=sumP[i-1]+price[u];
    Edge e=arc(i-1,i-1);
    gain+=e.g;
    risk+=e.r;
  }
}

// 恢复历史最优排列及其辅助数组。
void restore() {
  memcpy(path,best,sizeof(path));
  measure();
}

// 按收益、风险、移动距离及原连接强度建立双向候选表。
double prepare(int l, int r) {
  double ref=0.65*gain+0.35*(quality+88000.0*(n-1));
  double distance=ref*costScale*invB*(0.035+0.01*pick(17));
  double bias=pick(3)?0.08*pick(6):0;
  double old[N], sum=0, sq=0;
  int total=0;
  pair<double,int> list[N];

  for (int x=l; x<=r; ++x) {
    Edge e=arc(x,x);
    old[x]=e.g-ref*RR*e.r;
  }
  for (int dir=0; dir<2; ++dir) {
    for (int x=l; x<=r; ++x) {
      int u=path[x+dir], size=0;
      if (!u) continue;
      for (int y=l; y<=r; ++y) {
        int v=path[y+1-dir];
        if (!v || u==v || x==y) continue;
        int a=dir?v:u, b=dir?u:v;
        if (before[a][b] || lo[a]>=hi[b] || lo[b]>hi[a]+1)
          continue;
        if (constraints && (after[a]&before[b]).any()) continue;
        Edge e=edge(a,b);
        double w=e.g-ref*RR*e.r;
        list[size++]={distance*abs(x-y)+bias*old[y]-w,v};
        if (!dir) {
          sum+=w;
          sq+=w*w;
          ++total;
        }
      }
      int k=countCand[dir][u]=min(K,size);
      partial_sort(list,list+k,list+size);
      for (int j=0; j<k; ++j)
        cand[dir][u][j]=short(list[j].second);
    }
  }
  total=max(1,total);
  double mean=sum/total;
  return max(sqrt(max(1.0,sq/total-mean*mean)),
             2*ref*costScale*invB);
}

// 按偏向高排名的分布抽取候选切口。
inline int partner(int x, int dir) {
  int u=path[x+dir], k=countCand[dir][u];
  if (!k) return -1;
  int v=cand[dir][u][pick(k)*pick(k)/k];
  return pos[v]+dir-1;
}

// 在对数目标上退火，并对预算超额施加动态罚项。
inline bool accept(i64 dc, Edge de) {
  double loss=double(dc);
  if (bestCost<=budget) {
    i64 extra=max<i64>(0,cost+dc-budget)-max<i64>(0,cost-budget);
    double g=max(1,gain), reward=de.g;
    if (gain && gain+de.g>0) {
      if (abs(de.g)*12<gain)
        reward-=reward*reward/(2*g+reward);
      else reward=g*log1p(reward/g);
    } else if (gain) reward=-25*g;
    loss=g*((dc+penalty*extra)*invB+RR*de.r)-reward;
  }
  return loss<=0 || loss<temperature*negLog[random32()&4095];
}

// 交换两个连续块，保持两块之间的任务内部顺序。
inline void exchange(int a, int b, int c, int d) {
  int s=b-a, t=d-c;
  if (hi[path[a+1]]<d-s+1 || lo[path[d]]>a+t) return;
  if (constraints && after[path[a+1]][path[d]]) return;

  i64 oa=sumO[b]-sumO[a], pa=sumP[b]-sumP[a];
  i64 ob=sumO[d]-sumO[c], pb=sumP[d]-sumP[c];
  i64 ot=sumO[d]-sumO[a], pt=sumP[d]-sumP[a];
  i64 dc=ot*pa-oa*pt+ob*(pt-pa)-pb*(ot-oa);

  Edge de=arc(a,c)+arc(b,d)-arc(a,a)-arc(b,b)-arc(d,d);
  if (b==c) de=de+arc(d,a);
  else de=de+arc(d,b)+arc(c,a)-arc(c,c);
  if (!accept(dc,de)) return;

  if (windows) {
    for (int i=a+1; i<=b; ++i)
      if (hi[path[i]]<i+d-b) return;
    for (int i=c+1; i<=d; ++i)
      if (lo[path[i]]>i+a-c) return;
    if (s!=t) {
      for (int i=b+1; i<=c; ++i) {
        int p=i+t-s;
        if (p<lo[path[i]] || p>hi[path[i]]) return;
      }
    }
  }
  if (constraints) {
    if (b!=c || s<=t)
      for (int i=a+1; i<=b; ++i)
        for (int v: succ[path[i]])
          if (pos[v]>b && pos[v]<=d) return;
    if (b!=c || s>t)
      for (int i=c+1; i<=d; ++i)
        for (int v: pred[path[i]])
          if (pos[v]>a && pos[v]<=c) return;
  }

  for (int i=1; i<=t; ++i) work[a+i]=path[c+i];
  for (int i=b+1; i<=c; ++i) work[i+t-s]=path[i];
  for (int i=1; i<=s; ++i) work[d-s+i]=path[a+i];
  for (int i=a+1; i<=d; ++i) {
    int u=path[i]=work[i];
    pos[u]=i;
    sumO[i]=sumO[i-1]+out[u];
    sumP[i]=sumP[i-1]+price[u];
  }
  cost+=dc;
  gain+=de.g;
  risk+=de.r;
  changes+=dc || de.g || de.r;
  remember();
}

// 用一条或两条优质候选边引导三切口旋转及块交换。
inline void guided(int l, int r) {
  int dir=pick(2), x=l+pick(r-l+1);
  int y=partner(x,dir);
  if (y<l || y>r || x==y) return;
  if (dir) swap(x,y);

  if (!pick(6)) {
    int a=min(x,y), c=max(x,y);
    int cap=min({c-a,r-c,6});
    if (cap) {
      int k=1+pick(cap);
      exchange(a,a+k,c,c+k);
      return;
    }
  }

  int z=-1;
  if (pick(4)) z=pick(2)?partner(x,1):partner(y,0);
  if (x>y) {
    int cap=x-y-1;
    if (!cap) return;
    if (z<=y || z>=x) {
      int k=1+pick(pick(4)?min(6,cap):cap);
      z=pick(2)?x-k:y+k;
    }
    exchange(y,z,z,x);
  } else {
    if (z<l || z>r || (z>=x && z<=y)) {
      if (x==l && y==r) return;
      if (y==r || (x>l && pick(2)))
        z=x-1-pick(min(6,x-l));
      else z=y+1+pick(min(6,r-y));
    }
    if (z<x) exchange(z,x,x,y);
    else exchange(x,y,y,z);
  }
}

// 混合可行插入、单点交换、块旋转和候选边邻域。
inline void propose(int l, int r) {
  int len=r-l;
  int kind=pick(bestCost<=budget?100:63);
  if (kind<36) {
    int i=l+1+pick(len), u=path[i];
    int left=max(l+1,lo[u]), right=min(r,hi[u]);
    for (int v: pred[u]) left=max(left,pos[v]+1);
    for (int v: succ[u]) right=min(right,pos[v]-1);
    if (kind<10) {
      int radius=2+pick(14);
      left=max(left,i-radius);
      right=min(right,i+radius);
    }
    if (left>=right) return;
    int j=left+pick(right-left);
    if (j>=i) ++j;
    int a=min(i,j), b=max(i,j);
    if (kind&1) exchange(a-1,a,b-1,b);
    else if (i<j) exchange(i-1,i,i,j);
    else exchange(j-1,i-1,i-1,i);
  } else if (kind<63) {
    static constexpr int radius[]={6,17,60,500};
    int gap=1+pick(min(len-1,radius[pick(4)]));
    int a=l+pick(len-gap), d=a+gap+1;
    if (kind<50) {
      int k=1+pick(pick(4)?min(6,gap):gap);
      int b=pick(2)?a+k:d-k;
      exchange(a,b,b,d);
    } else {
      int cap=min(7,(gap+1)/2);
      int s=1+pick(cap), t=pick(2)?s:1+pick(cap);
      exchange(a,a+s,d-t,d);
    }
  } else guided(l,r);
}

namespace beam {

constexpr int M=60, W=256;
constexpr double BAD=-1e80;

struct State {
  double value, rank;
  i64 dc;
  Mask mask;
  int at, last, parent;
};

State dp[M+1][W+1];
double link[M+1][M+1], row[M+1], col[M+1];
int cut[M+1], len[M], early[M], late[M], o[M], p[M];
Mask need[M], expired[N];

// 返回最低有效位对应的块编号。
inline int first(Mask x) {
  return __builtin_ctzll(x);
}

// 将前缀接回剩余块的原序，仅计算各连续段之间的新连接。
inline double complete(const State &s, int m) {
  double value=s.value;
  int last=s.last;
  Mask rem=s.mask;
  while (rem) {
    value+=link[last][first(rem)];
    Mask next=rem+(rem&-rem);
    last=first(next);
    rem&=next;
  }
  return value+link[last][m];
}

// 检查按原序补齐时，被推迟的块是否超过最晚开始位置。
inline bool canFinish(const State &s) {
  int at=s.at;
  for (Mask rem=s.mask; rem; rem&=rem-1) {
    int j=first(rem);
    if (at>late[j]) return false;
    at+=len[j];
  }
  return true;
}

// 随机切分区间并执行带未匹配端点估价的双向束搜索。
void optimize(int l, int r) {
  int span=r-l;
  if (span<2) return;
  bool saving=bestCost>budget;
  int m=min(span,pick(4)?18+pick(19):37+pick(24));
  if (span>m && pick(8)) {
    int cap=min(span,m<<pick(3));
    int width=m+pick(cap-m+1);
    l+=pick(span-width+1);
    r=l+width;
    span=width;
  }

  cut[0]=l;
  cut[m]=r;
  if (span==m) {
    for (int i=1; i<m; ++i) cut[i]=l+i;
  } else {
    bool used[N]={};
    int trials=saving?0:pick(4);
    for (int i=1; i<m; ++i) {
      int x;
      do x=l+1+pick(span-1); while (used[x]);
      for (int k=0; k<trials; ++k) {
        int y=l+1+pick(span-1);
        Edge a=arc(x,x), b=arc(y,y);
        if (!used[y] && b.g-a.g<gain*RR*(b.r-a.r)) x=y;
      }
      used[x]=true;
      cut[i]=x;
    }
    sort(cut+1,cut+m);
  }

  // 反向搜索交换输出量与输入单价，保持逆序费用公式不变。
  bool rev=pick(2);
  if (rev) reverse(cut,cut+m+1);
  fill(expired,expired+span+1,Mask(0));
  int id[N];

  for (int i=0; i<m; ++i) {
    len[i]=abs(cut[i+1]-cut[i]);
    int start=abs(cut[i]-cut[0]);
    early[i]=0;
    late[i]=span-len[i];
    need[i]=0;
    o[i]=abs(sumO[cut[i+1]]-sumO[cut[i]]);
    p[i]=abs(sumP[cut[i+1]]-sumP[cut[i]]);
    if (rev) swap(o[i],p[i]);

    for (int z=0; z<len[i]; ++z) {
      int k=rev?cut[i]-z:cut[i]+1+z;
      int u=path[k];
      id[u]=i;
      early[i]=max(early[i],start+(rev?k-hi[u]:lo[u]-k));
      late[i]=min(late[i],start+(rev?k-lo[u]:hi[u]-k));
      for (int v: (rev?succ[u]:pred[u]))
        if (pos[v]>l && pos[v]<=r && id[v]!=i)
          need[i]|=Mask(1)<<id[v];
    }
    expired[late[i]+1]|=Mask(1)<<i;
  }
  for (int i=1; i<=span; ++i) expired[i]|=expired[i-1];

  // 将原连接价值分摊到入口和出口，完整排列的总增量保持不变。
  double ref=max(1,gain);
  double money=saving?1.0:ref*invB;
  if (!saving && cost*invB>0.966 && pick(2))
    money*=1+penalty*(0.05+0.01*pick(96));

  double share=0.2+0.1*pick(7), old[M+1];
  double distance=ref*costScale*invB*(0.03+0.01*pick(13));
  for (int i=0; i<=m; ++i) {
    Edge e=arc(cut[i],cut[i]);
    old[i]=e.g-ref*RR*e.r;
    row[i]=col[i]=-65000;
  }

  // 估计每个未匹配端点能够获得的最佳替代连接。
  for (int i=0; i<=m; ++i) {
    for (int j=0; j<=m; ++j) {
      Edge e=rev?arc(cut[j],cut[i]):arc(cut[i],cut[j]);
      double w=saving?0:e.g-ref*RR*e.r
                    -share*old[i]-(1-share)*old[j];
      link[i][j]=i==j?0:w;
      if (saving || i==j || i==j+1 || (!i && j==m)) continue;
      if (i && j<m) {
        if (need[i-1]&(Mask(1)<<j)) continue;
        if (early[i-1]+len[i-1]>late[j] ||
            late[i-1]+len[i-1]<early[j]) continue;
      }
      if (!i && j<m && (early[j] || need[j])) continue;
      if (j==m && i && late[i-1]+len[i-1]<span) continue;
      w-=distance*abs(cut[i]-cut[j]);
      row[i]=max(row[i],w);
      col[j]=max(col[j],w);
    }
  }

  double factor=saving?0:0.1*pick(9);
  for (int i=0; i<=m; ++i) {
    row[i]*=factor;
    col[i]*=factor;
  }

  int bits=5+pick(4);
  if (m>42 && bits==8) bits=7;
  int width=1<<bits;
  Mask salt=(Mask(random32())<<32)|random32()|1;
  Mask full=(Mask(1)<<m)-1;
  double improvement=1e-7;
  int winDepth=-1, winSlot=0;
  int band=pick(3)?m:6+pick(14);

  for (int d=0; d<=m; ++d) {
    if ((d&15)==15 && elapsed()>=limit) break;
    State *cur=dp[d];
    State *next=d<m?dp[d+1]:nullptr;
    if (next)
      for (int h=0; h<width; ++h) next[h].rank=BAD;

    // 每层保留原序前缀，使重排可以从任意位置开始。
    Mask original=full&(~Mask(0)<<d);
    cur[width]={0,0,0,original,abs(cut[d]-cut[0]),d,-1};

    for (int h=d?0:width; h<=width; ++h) {
      const State &s=cur[h];
      if (s.rank==BAD) continue;

      if (h!=width && (saving || cost+s.dc<=budget)) {
        double value=complete(s,m);
        if (value>improvement && canFinish(s)) {
          improvement=value;
          winDepth=d;
          winSlot=h;
        }
      }
      if (d==m) continue;

      int so=0, sp=0, i=s.last;
      Mask destinations=s.mask|(Mask(1)<<m);
      Mask sources=(s.mask<<1)|1;
      double open=s.rank-s.value;
      double left=(destinations&(Mask(1)<<i))?col[i]:-row[i];

      for (Mask todo=s.mask; todo; todo&=todo-1) {
        int j=first(todo);
        if (j>d+band) break;
        Mask bit=Mask(1)<<j, rest=s.mask^bit;
        int end=s.at+len[j];

        // 当前块越过所有尚未选择的前方块，立即结算逆序费用。
        i64 add=i64(o[j])*sp-i64(p[j])*so;
        so+=o[j];
        sp+=p[j];
        if (s.at<early[j] || (need[j]&s.mask) ||
            (expired[s.at]&bit) || (expired[end]&rest))
          continue;

        double value=s.value+link[i][j]-money*add;
        double rank=value+open;
        if (i!=j)
          rank+=left+((sources&bit)?row[j]:-col[j]);

        // 相同剩余集合和末块共用哈希槽，保留估价最高的前缀。
        Mask key=rest*salt+Mask(j)*0x9e3779b97f4a7c15ULL;
        State &dest=next[key>>(64-bits)];
        if (rank>dest.rank)
          dest={value,rank,s.dc+add,rest,end,j+1,h};
      }
    }
  }

  if (winDepth<0) return;
  int order[M], at=winDepth, h=winSlot;
  Mask rest=dp[winDepth][h].mask;
  while (rest) {
    order[at++]=first(rest);
    rest&=rest-1;
  }
  for (int d=winDepth; d>0; --d) {
    if (h==width) {
      for (int i=0; i<d; ++i) order[i]=i;
      break;
    }
    const State &s=dp[d][h];
    order[d-1]=s.last-1;
    h=s.parent;
  }

  // 回溯块顺序，然后重新计算真实费用与非线性得分。
  at=l;
  for (int i=0; i<m; ++i) {
    int j=order[rev?m-1-i:i];
    int start=min(cut[j],cut[j+1]);
    for (int k=1; k<=len[j]; ++k) work[++at]=path[start+k];
  }
  copy(work+l+1,work+r+1,path+l+1);
  measure();
  remember();
}

} // namespace beam

// 按剩余时间交替执行全局退火、区域退火及双向束搜索。
void search() {
  if (n<=1 || elapsed()>=limit) return;
  costScale=max(1.0,double(sumO[n])*sumP[n]/n/n);
  for (int i=0; i<4096; ++i)
    negLog[i]=-log((i+0.5)/4096);

  double unit=max(1.0,(limit-elapsed())/(6.7+225.0/n));
  if (bestCost>budget) {
    double end=min(limit,elapsed()+0.3*unit);
    while (bestCost>budget && elapsed()<end)
      beam::optimize(0,n);
  }

  int cycle=0;
  double localUntil=0;
  while (elapsed()<limit) {
    restore();
    double begin=elapsed();
    bool saving=bestCost>budget;
    bool local=!saving && n>24 && begin<localUntil;
    int l=0, r=n;
    double duration;

    if (local) {
      int len=14+pick(min(n-13,25<<pick(4)));
      l=pick(n-len+1);
      if (!pick(6)) l=pick(2)?0:n-len;
      r=l+len;
      duration=max(3.0,(len+10)*(0.064+0.001*pick(61)));
    } else {
      duration=unit*(saving?0.59:(!cycle?1.66:0.70));
      if (!saving) localUntil=begin+duration+1.25*unit;
    }

    double end=min(limit,begin+duration);
    double fraction=saving?0.67:(!cycle?0.81:(local?0.67:0.58));
    double annealEnd=begin+(end-begin)*fraction;
    double scale=saving?costScale:prepare(l,r);
    double heat=saving?3.0:(!cycle?0.82:
                (local?0.28:0.18)+0.01*pick(34));
    double cold=saving?0.012:0.042;
    double adjust=1, now=elapsed();
    int batch=local?768:2048;

    while (now<annealEnd) {
      double phase=(now-begin)/(annealEnd-begin);
      temperature=scale*heat*pow(cold/heat,phase)*adjust;
      if (phase>0.93) temperature*=(1-phase)/0.07;
      changes=0;
      int over=0;

      for (int i=0; i<batch; ++i) {
        propose(l,r);
        over+=cost>budget;
        if (saving && bestCost<=budget) break;
      }
      if (saving && bestCost<=budget) break;

      // 通过超预算比例调节罚项，通过实际接受率校准温度。
      if (!saving) {
        if (over>batch/4) penalty*=1.14;
        else if (over<batch/25) penalty*=0.96;
        penalty=clamp(penalty,0.2,1000000.0);
      }
      double target=saving?0.06:(!cycle?0.035:(local?0.015:0.006));
      target*=batch*pow(0.003,phase);
      adjust*=pow((target+1)/(changes+1.0),local?0.085:0.045);
      adjust=clamp(adjust,0.22,2.8);
      now=elapsed();
    }

    if (saving && bestCost<=budget) continue;
    restore();
    int rounds=0;
    while (elapsed()<end) {
      if (local && !pick(5)) beam::optimize(0,n);
      else beam::optimize(l,r);
      if (saving && bestCost<=budget) break;
      if (++rounds%9==0) restore();
    }
    if (!saving) ++cycle;
  }
}

// 构造初始解并输出搜索期间保存的最佳执行顺序。
int run() {
  input();
  construct();
  restore();
  remember();
  search();
  for (int i=1; i<=n; ++i)
    printf("%d%c",best[i],i==n?'\n':' ');
  return 0;
}

} // namespace routing

// 程序入口。
int main() {
  return routing::run();
}