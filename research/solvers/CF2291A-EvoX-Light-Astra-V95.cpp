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
using Clock = chrono::steady_clock;
const auto startTime = Clock::now();

constexpr int N = 503, K = 28;
constexpr double RR = 0.000002;
constexpr double limit = SEARCH_MS - 18.0;

/*
费用按有序任务对分解，用前缀和常数时间估价块交换。
全局退火建立初解，局部退火与双向束搜索交替优化。
束搜索优先拆分弱连接，并尝试从每个前缀按原序补齐。
部分搜索临时奖励替换旧边，再在附近恢复真实目标进行精修，
使搜索能够越过需要同时改变多条连接的局部最优点。
最终始终按原始非线性得分保存答案。预算修复为启发式搜索。
未经编译及官方评测验证。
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
uint64_t seed = 0xb317f9656ad24e83ULL;

// 计算从程序初始化开始的运行毫秒数。
double elapsed() {
  return chrono::duration<double,milli>(Clock::now()-startTime).count();
}

// 生成均匀的32位伪随机数。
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
  if (at==size) {
    at=0;
    size=int(fread(buf,1,sizeof(buf),stdin));
    if (!size) return -1;
  }
  return buf[at++];
}

// 精确读取整数或千分制定点数。
i64 number(int digits=0) {
  int c=nextChar();
  while (c>=0 && c<=32) c=nextChar();
  i64 x=0;
  while (c>='0' && c<='9') {
    x=x*10+c-'0';
    c=nextChar();
  }
  if (c=='.') {
    c=nextChar();
    while (c>='0' && c<='9') {
      if (digits>0) {
        x=x*10+c-'0';
        --digits;
      }
      c=nextChar();
    }
  }
  while (digits-->0) x*=10;
  return x;
}

// 解包压缩存储的有向边收益和风险。
inline Edge edge(int u, int v) {
  int x=matrix[u][v];
  return {x>>10,x&1023};
}

// 返回切口i左端连接切口j右端形成的边。
inline Edge arc(int i, int j) {
  return edge(path[i],path[j+1]);
}

// 读取实例并合并与排列无关的固定费用。
void input() {
  n=int(number());
  int initial=int(number());
  budget=number();
  invB=1.0/budget;
  for (int i=1; i<=n; ++i) {
    quality+=int(number(3));
    out[i]=int(number());
    price[i]=int(number());
    baseCost+=i64(initial)*price[i]+number()*out[i];
  }
  for (int i=1; i<=n; ++i)
    for (int j=1; j<=n; ++j)
      matrix[i][j]=int(number(3))<<10;
  for (int i=1; i<=n; ++i)
    for (int j=1; j<=n; ++j)
      matrix[i][j]|=int(number(3));

  int m=int(number());
  constraints=m!=0;
  while (m--) {
    int u=int(number()), v=int(number());
    pred[v].push_back(u);
    succ[u].push_back(v);
  }
  for (int i=1; i<=n; ++i) {
    lo[i]=int(number());
    hi[i]=int(number());
    windows|=lo[i]!=1 || hi[i]!=n;
  }
}

// 传播拓扑位置界，在最早饱和截止期内优先安排低费用比任务。
void construct() {
  int deg[N]={}, topo[N], due[N]={}, tail=0;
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

// 可行前保存最低费用，可行后保存真实得分最高的排列。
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

// 重建位置索引、费用前缀和以及完整目标值。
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

// 按收益、风险和距离建立区域内的双向候选表。
double prepare(int l, int r) {
  double ref=0.65*gain+0.35*(quality+88000.0*(n-1));
  double distance=ref*costScale*invB*(0.04+pick(18)*0.01);
  double sum=0, sq=0;
  int total=0;
  pair<double,int> list[N];

  for (int dir=0; dir<2; ++dir) {
    for (int x=l; x<=r; ++x) {
      int u=path[x+dir], size=0;
      if (!u) continue;
      for (int y=l; y<=r; ++y) {
        int v=path[y+1-dir];
        if (!v || v==u) continue;
        int a=dir?v:u, b=dir?u:v;
        if (before[a][b] || lo[a]>=hi[b] || lo[b]>hi[a]+1)
          continue;
        if (constraints && (after[a]&before[b]).any()) continue;
        Edge e=edge(a,b);
        double w=e.g-ref*RR*e.r;
        list[size++]={distance*abs(x-y)-w,v};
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

// 偏向排名靠前的候选前驱或后继。
inline int partner(int x, int dir) {
  int u=path[x+dir], k=countCand[dir][u];
  if (!k) return -1;
  int v=cand[dir][u][pick(k)*pick(k)/k];
  return pos[v]+dir-1;
}

// 从两个切口中选择当前边际价值较低的一条。
inline int weaker(int x, int y) {
  Edge a=arc(x,x), b=arc(y,y);
  return b.g-a.g<gain*RR*(b.r-a.r)?y:x;
}

// 对数目标退火，超预算部分使用动态罚项。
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

// 将A、M、B重排为B、M、A，估价后验证所有跨块约束。
inline bool exchangeBlocks(int a, int b, int c, int d) {
  int s=b-a, t=d-c;
  if (hi[path[a+1]]<d-s+1 || lo[path[d]]>a+t) return false;
  if (constraints && after[path[a+1]][path[d]]) return false;

  i64 oa=sumO[b]-sumO[a], pa=sumP[b]-sumP[a];
  i64 ob=sumO[d]-sumO[c], pb=sumP[d]-sumP[c];
  i64 ot=sumO[d]-sumO[a], pt=sumP[d]-sumP[a];
  i64 dc=ot*pa-oa*pt+ob*(pt-pa)-pb*(ot-oa);

  Edge de=arc(a,c)+arc(b,d)-arc(a,a)-arc(b,b)-arc(d,d);
  if (b==c) de=de+arc(d,a);
  else de=de+arc(d,b)+arc(c,a)-arc(c,c);
  if (!accept(dc,de)) return false;

  if (windows) {
    for (int i=a+1; i<=b; ++i)
      if (hi[path[i]]<i+d-b) return false;
    for (int i=c+1; i<=d; ++i)
      if (lo[path[i]]>i+a-c) return false;
    if (s!=t) {
      for (int i=b+1; i<=c; ++i) {
        int p=i+t-s;
        if (p<lo[path[i]] || p>hi[path[i]]) return false;
      }
    }
  }
  if (constraints) {
    if (b!=c || s<=t)
      for (int i=a+1; i<=b; ++i)
        for (int v: succ[path[i]])
          if (pos[v]>b && pos[v]<=d) return false;
    if (b!=c || s>t)
      for (int i=c+1; i<=d; ++i)
        for (int v: pred[path[i]])
          if (pos[v]>a && pos[v]<=c) return false;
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
  return true;
}

// 固定一条候选边，尝试通过第三个切口形成定向旋转。
inline bool rotateAt(int x, int y, int z) {
  if (x>y) return exchangeBlocks(y,z,z,x);
  if (z<x) return exchangeBlocks(z,x,x,y);
  return exchangeBlocks(x,y,y,z);
}

// 优先替换弱连接，先尝试双候选旋转，再尝试短块移动。
inline void guided(int l, int r) {
  int dir=pick(2), x=l+pick(r-l+1);
  if (pick(3)) x=weaker(x,l+pick(r-l+1));
  int y=partner(x,dir);
  if (y<l || y>r || x==y) return;
  if (dir) swap(x,y);

  if (!pick(5)) {
    int a=min(x,y), c=max(x,y);
    int cap=min({c-a,r-c,7});
    if (cap) {
      int k=1+pick(cap);
      if (exchangeBlocks(a,a+k,c,c+k)) return;
    }
  }

  if (pick(4)) {
    int z=pick(2)?partner(x,1):partner(y,0);
    if (z>=l && z<=r &&
        (x>y ? y<z && z<x : z<x || z>y)) {
      if (rotateAt(x,y,z)) return;
    }
  }

  int z;
  if (x>y) {
    int cap=x-y-1;
    if (!cap) return;
    int k=1+pick(pick(4)?min(6,cap):cap);
    z=pick(2)?x-k:y+k;
  } else {
    if (x==l && y==r) return;
    if (y==r || (x>l && pick(2)))
      z=x-1-pick(min(6,x-l));
    else z=y+1+pick(min(6,r-y));
  }
  rotateAt(x,y,z);
}

// 混合可行插入、单点交换、块旋转和候选边邻域。
inline void propose(int l, int r) {
  int len=r-l;
  int kind=pick(bestCost<=budget?100:65);
  if (kind<38) {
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
    if (kind&1) exchangeBlocks(a-1,a,b-1,b);
    else if (i<j) exchangeBlocks(i-1,i,i,j);
    else exchangeBlocks(j-1,i-1,i-1,i);
  } else if (kind<65) {
    static constexpr int radius[]={6,17,60,500};
    int gap=1+pick(min(len-1,radius[pick(4)]));
    int a=l+pick(len-gap), d=a+gap+1;
    if (kind<52) {
      int k=1+pick(pick(4)?min(6,gap):gap);
      int b=pick(2)?a+k:d-k;
      exchangeBlocks(a,b,b,d);
    } else {
      int cap=min(7,(gap+1)/2);
      int s=1+pick(cap), t=pick(2)?s:1+pick(cap);
      exchangeBlocks(a,a+s,d-t,d);
    }
  } else guided(l,r);
}

namespace beam {

constexpr int M=31, W=256;
constexpr double BAD=-1e80;

struct State {
  double value;
  i64 dc;
  unsigned mask;
  int at, last, parent;
};

State dp[M+1][W+1];
double link[M+1][M+1];
int cut[M+1], len[M], early[M], late[M], o[M], p[M];
unsigned need[M], expired[N];

// 按原序接回剩余块，只结算各连续段之间改变的连接。
inline double complete(const State &s, int m) {
  double value=s.value;
  int last=s.last;
  unsigned rem=s.mask;
  while (rem) {
    value+=link[last][__builtin_ctz(rem)];
    unsigned next=rem+(rem&-rem);
    last=__builtin_ctz(next);
    rem&=next;
  }
  return value+link[last][m];
}

// 原序补齐只会推迟剩余块，因此检查最晚位置即可。
inline bool canFinish(const State &s) {
  int at=s.at;
  for (unsigned rem=s.mask; rem; rem&=rem-1) {
    int j=__builtin_ctz(rem);
    if (at>late[j]) return false;
    at+=len[j];
  }
  return true;
}

// 重排随机连续块，可临时奖励替换旧边以产生新的搜索起点。
void optimize(int l, int r, double shake=0) {
  int span=r-l;
  if (span<2) return;
  bool saving=bestCost>budget;
  int m=min(span,16+pick(16));

  if (span>m && (shake || pick(8))) {
    int cap=min(span,m<<(shake?1:pick(3)));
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
    int trials=saving?0:pick(3);
    for (int i=1; i<m; ++i) {
      int x=-1;
      if (!saving && i>1 && !pick(4))
        x=partner(cut[pick(i)],pick(2));
      if (x<=l || x>=r || used[x]) {
        do x=l+1+pick(span-1); while (used[x]);
        for (int k=0; k<trials; ++k) {
          int y=l+1+pick(span-1);
          if (!used[y]) x=weaker(x,y);
        }
      }
      used[x]=true;
      cut[i]=x;
    }
    sort(cut+1,cut+m);
  }

  // 反向搜索时交换输出量和输入单价，逆序费用公式保持不变。
  bool rev=pick(2);
  if (rev) reverse(cut,cut+m+1);
  fill(expired,expired+span+1,0u);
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
          need[i]|=1u<<id[v];
    }
    expired[late[i]+1]|=1u<<i;
  }
  for (int i=1; i<=span; ++i) expired[i]|=expired[i-1];

  // 将旧连接的价值分摊到入口和出口，降低前缀估价偏差。
  double ref=max(1,gain);
  double money=saving?1.0:ref*invB;
  if (!saving && cost*invB>0.965 && pick(2))
    money*=1+penalty*(0.05+0.01*pick(96));

  double share=0.25*pick(5), old[M+1];
  int pivot=pick(m+1);
  for (int i=0; i<=m; ++i) {
    Edge e=arc(cut[i],cut[i]);
    old[i]=e.g-ref*RR*e.r;
    if (shake && (i==pivot || !pick(5)))
      old[i]-=shake*(0.65+0.01*pick(81));
  }
  for (int i=0; i<=m; ++i) {
    for (int j=0; j<=m; ++j) {
      Edge e=rev?arc(cut[j],cut[i]):arc(cut[i],cut[j]);
      link[i][j]=(saving || i==j)?0:
          e.g-ref*RR*e.r-share*old[i]-(1-share)*old[j];
    }
  }

  // 哈希合并相同剩余集合和末块的状态，限制每层内存与计算量。
  int bits=5+pick(4);
  int width=1<<bits;
  unsigned salt=random32()|1u;
  unsigned full=(1u<<m)-1;
  double improvement=1e-7;
  int winDepth=-1, winSlot=0;
  bool finishAll=shake || !pick(3);

  for (int d=0; d<=m; ++d) {
    State *row=dp[d];
    State *next=d<m?dp[d+1]:nullptr;
    if (next)
      for (int h=0; h<width; ++h) next[h].value=BAD;

    // 固定保留原序前缀，允许从任意深度开始局部重排。
    unsigned original=full&(~0u<<d);
    row[width]={0,0,original,abs(cut[d]-cut[0]),d,-1};

    for (int h=d?0:width; h<=width; ++h) {
      const State &s=row[h];
      if (s.value==BAD) continue;

      if (h!=width && (saving || cost+s.dc<=budget)) {
        if (s.mask==original) {
          double value=s.value+link[s.last][d];
          if (value>improvement) {
            improvement=value;
            winDepth=d;
            winSlot=h;
          }
        } else if (finishAll) {
          double value=complete(s,m);
          if (value>improvement && canFinish(s)) {
            improvement=value;
            winDepth=d;
            winSlot=h;
          }
        }
      }
      if (d==m) continue;

      int so=0, sp=0;
      for (unsigned left=s.mask; left; left&=left-1) {
        int j=__builtin_ctz(left);
        unsigned bit=1u<<j, rest=s.mask^bit;
        int end=s.at+len[j];

        // 新块越过尚未选择的前方块，立即结算这些逆序费用。
        i64 add=i64(o[j])*sp-i64(p[j])*so;
        so+=o[j];
        sp+=p[j];
        if (s.at<early[j] || (need[j]&s.mask) ||
            (expired[end]&rest)) continue;

        double value=s.value+link[s.last][j]-money*add;
        unsigned hash=rest*salt+unsigned(j)*0x9e3779b9u;
        State &dest=next[hash>>(32-bits)];
        if (value>dest.value)
          dest={value,s.dc+add,rest,end,j+1,h};
      }
    }
  }
  if (winDepth<0) return;

  // 回溯前缀并按原序补齐剩余块，恢复到正向任务序列。
  int order[M], at=winDepth, h=winSlot;
  unsigned rem=dp[winDepth][h].mask;
  while (rem) {
    order[at++]=__builtin_ctz(rem);
    rem&=rem-1;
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

// 随机选取局部区域，部分区域围绕当前弱连接展开。
void region(int len, int &l, int &r) {
  l=pick(n-len+1);
  if (!pick(7)) l=pick(2)?0:n-len;
  else if (pick(2)) {
    int x=weaker(pick(n+1),pick(n+1));
    x=weaker(x,pick(n+1));
    l=clamp(x-len/4-pick(len/2+1),0,n-len);
  }
  r=l+len;
}

// 交替执行全局退火、局部重热及带扰动的束搜索精修。
void search() {
  if (n<=1 || elapsed()>=limit) return;
  costScale=max(1.0,double(sumO[n])*sumP[n]/n/n);
  for (int i=0; i<4096; ++i)
    negLog[i]=-log((i+0.5)/4096);

  double unit=max(1.0,(limit-elapsed())/(6.5+230.0/n));
  if (bestCost>budget) {
    double end=min(limit,elapsed()+0.26*unit);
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
      int len=14+pick(min(n-13,26<<pick(4)));
      region(len,l,r);
      duration=max(3.0,(len+9)*(0.065+0.001*pick(61)));
    } else {
      duration=unit*(saving?0.60:(!cycle?1.65:0.74));
      if (!saving) localUntil=begin+duration+1.18*unit;
    }

    double end=min(limit,begin+duration);
    double fraction=saving?0.72:(!cycle?0.80:(local?0.68:0.61));
    double annealEnd=begin+(end-begin)*fraction;
    double scale=saving?costScale:prepare(l,r);
    bool shaken=local && !pick(3);

    // 有选择地改变几条旧连接，再以较低温度修复附近结构。
    if (shaken && elapsed()<annealEnd)
      beam::optimize(l,r,scale*(0.60+0.01*pick(101)));

    double heat=saving?3.0:(!cycle?0.82:
                (shaken?0.17:(local?0.29:0.20))+0.01*pick(34));
    double cold=saving?0.012:0.045;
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

      // 按超预算比例控制罚项，按实际接受率校准温度。
      if (!saving) {
        if (over>batch/4) penalty*=1.14;
        else if (over<batch/25) penalty*=0.96;
        penalty=clamp(penalty,0.2,1000000.0);
      }
      double target=saving?0.06:(!cycle?0.035:
                    (shaken?0.005:(local?0.016:0.007)));
      target*=batch*pow(0.003,phase);
      adjust*=pow((target+1)/(changes+1.0),local?0.085:0.045);
      adjust=clamp(adjust,0.22,2.8);
      now=elapsed();
    }

    if (saving && bestCost<=budget) continue;
    restore();
    int rounds=0, a=l, b=r;
    while (elapsed()<end) {
      double kick=0;
      if (rounds%10==0) {
        restore();
        a=l;
        b=r;
        if (!saving && rounds && !pick(3)) {
          if (b-a>40) {
            int len=24+pick(min(65,b-a-23));
            a+=pick(b-a-len+1);
            b=a+len;
          }
          kick=scale*(0.55+0.01*pick(101));
        }
      }
      if (local && !kick && !pick(6))
        beam::optimize(0,n);
      else
        beam::optimize(a,b,kick);
      if (saving && bestCost<=budget) break;
      ++rounds;
    }
    if (!saving) ++cycle;
  }
}

// 构造初始解并输出搜索期间保存的最佳排列。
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