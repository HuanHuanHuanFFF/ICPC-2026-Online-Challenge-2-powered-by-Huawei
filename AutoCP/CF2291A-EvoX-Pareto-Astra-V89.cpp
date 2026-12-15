/*
  改进重点：
  1. 将逐次随机试探改为热浴采样。固定移动块后扫描全部可行落点，
     利用 Gumbel 扰动一次完成选择，低温时更容易发现稀少的改进。
  2. 统一处理插入、等长交换、变长交换及块内旋转，复用费用前缀和。
     大部分候选只需要常数次算术运算，昂贵的约束检查延迟执行。
  3. 随机划分多条保序链，用混合进制 DP 联合优化各条链的交织顺序，
     弥补普通局部移动难以同时调整多个任务的问题。
  4. 结合自适应全局退火、局部再加热和独立费用修复。
     搜索使用近似边际收益，历史最优解始终按真实目标比较。

  极紧预算下的可行性搜索仍为启发式。未调用外部工具编译或实测。
*/
#pragma GCC optimize("O3")
#include <bits/stdc++.h>
using namespace std;

#ifndef SEARCH_MS
#define SEARCH_MS 4500
#endif

namespace Routing {

using ll = long long;
using ull = unsigned long long;
using Clock = chrono::steady_clock;
const auto startup = Clock::now();

constexpr int N = 505;
constexpr int K = 17;
constexpr int CAP = 1 << K;
constexpr double INF = 1e100;

int n, quality, outLen[N], price[N], lo[N], hi[N];
ll budget, fixedFee;
vector<int> pred[N], succ[N];
bool hasWindows;

struct Edge {
    int g, r;

    // 累加千分整数表示的收益与风险。
    Edge operator+(Edge b) const { return {g+b.g,r+b.r}; }

    // 同时扣除两种边权。
    Edge operator-(Edge b) const { return {g-b.g,r-b.r}; }
};

struct State {
    ll cost;
    Edge e;
    double value;
};

Edge edge[N][N], trans[N][N], gap[N];
State cur, best{LLONG_MAX,{},-INF};

int path[N], answer[N], pos[N], sumO[N], sumP[N];
int slackL[N], slackR[N], smith[N];
int L, R;
double scale, pairMean, baseTemp, temperature, penalty;
double learned = 1;
int eligible, changed;
bool hardLimit;

ull seed = 0x9e3779b97f4a7c15ULL;
unsigned noiseSeed = 123456789;
float noiseTable[16384];

// 从启动时刻计算毫秒数，包含读入及预处理。
inline double elapsed() {
    return chrono::duration<double,milli>(Clock::now()-startup).count();
}

// 使用固定缓冲区读取标准输入。
inline int getByte() {
    static unsigned char buf[65536];
    static int p, len;
    if (p==len) {
        len = int(fread(buf,1,sizeof(buf),stdin));
        p = 0;
        if (!len) return -1;
    }
    return buf[p++];
}

// 精确解析非负整数和至多三位小数。
ll readNum(int factor=1) {
    int c = getByte();
    while (c>=0 && c<=32) c=getByte();
    ll x=0;
    while (c>='0' && c<='9') {
        x=x*10+c-'0';
        c=getByte();
    }
    x*=factor;
    if (c=='.') {
        c=getByte();
        while (c>='0' && c<='9') {
            factor/=10;
            x+=(c-'0')*factor;
            c=getByte();
        }
    }
    return x;
}

// 生成用于选择移动类型和区间的随机数。
inline unsigned rnd() {
    seed^=seed>>12;
    seed^=seed<<25;
    seed^=seed>>27;
    return unsigned((seed*2685821657736338717ULL)>>32);
}

// 均匀抽取半开区间中的整数。
inline int draw(int m) {
    return int((ull(rnd())*unsigned(m))>>32);
}

// 用独立快速随机流查表生成 Gumbel 扰动。
inline double noise() {
    noiseSeed=noiseSeed*1664525u+1013904223u;
    return noiseTable[noiseSeed>>18];
}

// 读取实例并分离所有排列共有的固定费用。
void input() {
    n=int(readNum());
    ll initial=readNum();
    budget=readNum();
    for (int i=1;i<=n;++i) {
        quality+=int(readNum(1000));
        outLen[i]=int(readNum());
        price[i]=int(readNum());
        ll q=readNum();
        fixedFee+=initial*price[i]+q*outLen[i];
    }
    for (int i=1;i<=n;++i)
        for (int j=1;j<=n;++j)
            edge[i][j].g=int(readNum(1000));
    for (int i=1;i<=n;++i)
        for (int j=1;j<=n;++j) {
            edge[i][j].r=int(readNum(1000));
            trans[j][i]=edge[i][j];
        }
    int m=int(readNum());
    while (m--) {
        int x=int(readNum()), y=int(readNum());
        pred[y].push_back(x);
        succ[x].push_back(y);
    }
    for (int i=1;i<=n;++i) {
        lo[i]=int(readNum());
        hi[i]=int(readNum());
        hasWindows|=lo[i]>1 || hi[i]<n;
    }
}

// 利用拓扑传播和传递闭包收紧位置界，删除冗余先后边。
void tighten() {
    static bitset<N> anc[N], des[N];
    int deg[N]={};
    vector<int> order;
    for (int i=1;i<=n;++i) {
        deg[i]=int(pred[i].size());
        if (!deg[i]) order.push_back(i);
    }
    for (int t=0;t<n;++t) {
        int x=order[t];
        lo[x]=max(lo[x],1+int(anc[x].count()));
        for (int y:succ[x]) {
            anc[y]|=anc[x];
            anc[y].set(x);
            lo[y]=max(lo[y],lo[x]+1);
            if (!--deg[y]) order.push_back(y);
        }
    }
    for (int t=n-1;t>=0;--t) {
        int x=order[t];
        hi[x]=min(hi[x],n-int(des[x].count()));
        for (int y:pred[x]) {
            des[y]|=des[x];
            des[y].set(x);
            hi[y]=min(hi[y],hi[x]-1);
        }
    }
    for (int x=1;x<=n;++x) {
        erase_if(succ[x],[&](int y) {
            return (des[x]&anc[y]).any();
        });
        erase_if(pred[x],[&](int y) {
            return (des[y]&anc[x]).any();
        });
    }
}

// 根据边权残差及任务两两交换费用估计退火尺度。
void prepare() {
    int ids[N];
    iota(ids,ids+n,1);
    sort(ids,ids+n,[](int x,int y) {
        ll a=ll(outLen[x])*price[y];
        ll b=ll(outLen[y])*price[x];
        return a!=b ? a<b : x<y;
    });
    for (int i=0;i<n;++i) smith[ids[i]]=i;

    double upper=0;
    for (int i=1;i<=n;++i) {
        int mx=0;
        for (int j=1;j<=n;++j) mx=max(mx,edge[i][j].g);
        upper+=mx;
    }
    scale=max(1.0,quality+0.90*upper);

    double row[N]={}, col[N]={}, pairs=0;
    double count=max(1,n*(n-1));
    for (int i=1;i<=n;++i)
        for (int j=1;j<=n;++j) if (i!=j) {
            Edge e=edge[i][j];
            double w=e.g-0.000002*scale*e.r;
            row[i]+=w;
            col[j]+=w;
            pairs+=abs(ll(outLen[i])*price[j]
                      -ll(outLen[j])*price[i]);
        }

    double s=0, ss=0;
    for (int i=1;i<=n;++i)
        for (int j=1;j<=n;++j) if (i!=j) {
            Edge e=edge[i][j];
            double v=e.g-0.000002*scale*e.r
                -0.75*(row[i]+col[j])/max(1,n-1);
            s+=v;
            ss+=v*v;
        }

    pairMean=max(1.0,pairs/count);
    double sigma=sqrt(max(0.0,ss/count-s/count*(s/count)));
    baseTemp=max(1e-7,0.48*sigma+2.6*scale/budget*pairs/count);
    for (int i=0;i<16384;++i)
        noiseTable[i]=float(-log(-log((i+0.5)/16384.0)));
}

// 更新变化区间的排位、切口前缀和、边权及位置余量。
inline void refresh(int l,int r) {
    for (int t=l;t<r;++t) {
        int x=path[t];
        pos[x]=t;
        sumO[t+1]=sumO[t]+outLen[x];
        sumP[t+1]=sumP[t]+price[x];
        gap[t]=edge[path[t-1]][x];
        slackL[t]=t-lo[x];
        slackR[t]=hi[x]-t;
    }
    gap[r]=edge[path[r-1]][path[r]];
}

// 使用真实对数得分保留最佳合法排列，超预算时优先降低费用。
inline void remember() {
    cur.value=log(max(1e-12,double(cur.e.g)))
             -double(cur.cost)/budget-0.000002*cur.e.r;
    bool good=best.cost>budget
        ? cur.cost<best.cost ||
          (cur.cost==best.cost && cur.value>best.value)
        : cur.cost<=budget && cur.value>best.value+1e-14;
    if (good) {
        best=cur;
        memcpy(answer+1,path+1,n*sizeof(int));
    }
}

// 从完整排列重新计算统计量，消除增量维护的依赖。
void evaluate() {
    refresh(1,n+1);
    cur={fixedFee,{quality,0},0};
    for (int t=1;t<=n;++t) {
        cur.cost+=ll(sumO[t])*price[path[t]];
        cur.e=cur.e+gap[t];
    }
    remember();
}

// 恢复历史最佳排列作为下一轮搜索的起点。
inline void restore() {
    memcpy(path+1,answer+1,n*sizeof(int));
    refresh(1,n+1);
    cur=best;
}

// 在首个容量恰好用满的截止期之前选择就绪任务。
void construct(bool rev,bool earliest) {
    int release[N], due[N], deg[N], hist[N]={};
    bool used[N]={};
    for (int i=1;i<=n;++i) {
        release[i]=rev ? n+1-hi[i] : lo[i];
        due[i]=rev ? n+1-lo[i] : hi[i];
        deg[i]=int((rev?succ[i]:pred[i]).size());
        ++hist[due[i]];
    }
    for (int t=1;t<=n;++t) {
        int count=0, limit=n;
        for (int d=t;d<=n;++d) {
            count+=hist[d];
            if (count==d-t+1) {
                limit=d;
                break;
            }
        }
        int x=0;
        for (int i=1;i<=n;++i) {
            if (used[i] || deg[i] || release[i]>t || due[i]>limit)
                continue;
            if (!x || (earliest && due[i]!=due[x]
                ? due[i]<due[x]
                : rev ? smith[i]>smith[x] : smith[i]<smith[x]))
                x=i;
        }
        if (!x) return;
        path[rev?n+1-t:t]=x;
        used[x]=true;
        --hist[due[x]];
        for (int y:(rev?pred[x]:succ[x])) --deg[y];
    }
    evaluate();
}

// 在候选有机会胜出时才检查第二个移动块的先后约束。
inline bool secondFits(int i,int a,int k,int b) {
    if (k<i) {
        int target=i+a-b;
        for (int t=0;t<b;++t) {
            int x=path[k+t];
            if (target+t>hi[x]) return false;
            for (int y:succ[x])
                if (pos[y]>=k+b && pos[y]<i+a) return false;
        }
    } else {
        for (int t=0;t<b;++t) {
            int x=path[k+t];
            if (i+t<lo[x]) return false;
            for (int y:pred[x])
                if (pos[y]>=i && pos[y]<k) return false;
        }
    }
    return true;
}

// 将两个不相交块交换，中间任务保持原有顺序。
inline void applyBlocks(int i,int a,int k,int b) {
    if (k<i) {
        swap(i,k);
        swap(a,b);
    }
    int h=k+b;
    if (!a || !b) {
        rotate(path+i,path+(a?i+a:k),path+h);
    } else if (a==b) {
        for (int t=0;t<a;++t) swap(path[i+t],path[k+t]);
    } else {
        int tmp[N];
        memcpy(tmp,path+k,b*sizeof(int));
        memcpy(tmp+b,path+i+a,(k-i-a)*sizeof(int));
        memcpy(tmp+b+k-i-a,path+i,a*sizeof(int));
        memcpy(path+i,tmp,(h-i)*sizeof(int));
    }
    refresh(i,h);
}

// 固定第一块，扫描左右全部落点，用热浴分布选出一次移动。
template<bool Exchange,bool Repair>
inline void sweep(int i,int a,int b,int cut) {
    int j=i+a;
    int low=L, high=R-a;

    // 块内旋转时分别计算两段的新偏移，并排除内部逆序。
    for (int t=i;t<j;++t) {
        int x=path[t];
        int off=t<cut ? t-i+j-cut : t-cut;
        low=max(low,lo[x]-off);
        high=min(high,hi[x]-off);
        for (int y:pred[x]) {
            int p=pos[y];
            if (p<i) low=max(low,p+1);
            else if (t>=cut && p<cut) return;
        }
        for (int y:succ[x])
            if (pos[y]>=j) high=min(high,pos[y]-a);
    }
    if (low>high) return;
    if (low>=i-b && high<=i+b) return;

    int first=path[cut], last=path[cut==i?j-1:cut-1];
    Edge base=Edge{}-gap[i]-gap[j];
    ll internal=0;
    if (cut!=i) {
        base=base+edge[path[j-1]][path[i]]-gap[cut];
        internal=ll(sumO[j]-sumO[cut])*(sumP[cut]-sumP[i])
                -ll(sumP[j]-sumP[cut])*(sumO[cut]-sumO[i]);
    }
    if constexpr (!Exchange)
        base=base+edge[path[i-1]][path[j]];

    ll oa=sumO[j]-sumO[i], pa=sumP[j]-sumP[i];
    ll leftBudget=budget-cur.cost;
    double raw=max(1,cur.e.g);
    double cp=raw/budget, risk=0.000002*raw;
    double curvature=0.5/max(500000.0,raw);
    double initialOver=double(max(0LL,-leftBudget));
    double temp=Repair ? temperature*pairMean : temperature;
    double winner=temp*noise();
    ll bestDelta=0;
    Edge bestEdge{};
    int chosen=0;
    bool any=false;

    // 左右扩展时单调检查被平移区间的时间窗。
    for (int side=0;side<2;++side) {
        int dir=side ? 1 : -1;
        int start=side ? j+1 : i-b-1;
        int stop=side ? min(R-b,high+a-b) : max(L,low);
        for (int k=start;side?k<=stop:k>=stop;k+=dir) {
            int shift=side ? b-a : a-b;
            if (hasWindows && shift) {
                int t=side ? k-1 : k+b;
                if (shift>slackR[t] || -shift>slackL[t]) break;
            }
            int target=side ? k+b-a : k;
            if (target<low || target>high) continue;
            any=true;

            // 三段交叉费用可以化为两个前缀差的行列式。
            ll dc;
            if constexpr (Exchange) {
                dc=ll(sumO[k+b]-sumO[j])*(sumP[k]-sumP[i])
                  -ll(sumP[k+b]-sumP[j])*(sumO[k]-sumO[i]);
            } else {
                dc=pa*(sumO[k]-sumO[i])-oa*(sumP[k]-sumP[i]);
            }
            dc+=internal;
            if (!Repair && hardLimit && dc>leftBudget) continue;

            Edge de=base;
            if constexpr (Exchange) {
                de=de+edge[path[i-1]][path[k]]
                     +trans[first][path[k-1]]
                     +edge[last][path[k+b]]
                     +trans[path[j]][path[k+b-1]]
                     -gap[k]-gap[k+b];
            } else {
                de=de+trans[first][path[k-1]]
                     +edge[last][path[k]]-gap[k];
            }

            double v;
            if constexpr (Repair) {
                v=-double(dc);
            } else {
                double g=de.g;
                v=g*(1-curvature*g)-risk*de.r-cp*dc;
                if (dc>leftBudget || leftBudget<0)
                    v-=penalty*(double(max(0LL,dc-leftBudget))
                               -initialOver);
            }
            v+=temp*noise();
            if (v<=winner) continue;
            if constexpr (Exchange)
                if (!secondFits(i,a,k,b)) continue;

            winner=v;
            chosen=k;
            bestDelta=dc;
            bestEdge=de;
        }
    }

    if (!Exchange && cut==i && any) {
        ++eligible;
        changed+=chosen!=0;
    }
    if (!chosen) return;

    if (cut!=i) rotate(path+i,path+cut,path+j);
    applyBlocks(i,a,chosen,b);
    cur.cost+=bestDelta;
    cur.e=cur.e+bestEdge;
    remember();
}

// 估计删除某个块后形成的新连接价值。
inline double closure(int i,int a,bool rotated) {
    int j=i+a;
    Edge e=edge[path[i-1]][path[j]]-gap[i]-gap[j];
    if (rotated) e=e+edge[path[j-1]][path[i]];
    return e.g-0.000002*cur.e.g*e.r;
}

// 混合短块、长块、变长交换和带内部旋转的重新插入。
template<bool Repair>
inline void propose() {
    int span=R-L, kind=draw(100);
    bool sw=kind<32;
    int a=1, b=0;

    if (sw) {
        if (kind>=20) a=2+draw(1+draw(6));
        b=kind<26 ? a : 1+draw(1+draw(9));
        if (a+b>=span) a=b=1;
    } else if (kind>=59) {
        int m=kind<82 ? 6 : kind<95 ? 23 : max(2,span/2);
        a=min(span-1,2+draw(1+draw(m)));
    }
    if (a>=span || a+b>=span) return;

    int i=L+draw(span-a+1);
    bool rot=!Repair && a>1 && draw(100)<19;

    // 小规模锦标赛偏向易于重新连接的切口，保留随机探索。
    if (!Repair && !sw && (rot || !draw(3))) {
        double v=closure(i,a,rot);
        int trials=rot ? 6 : 3;
        while (trials--) {
            int t=L+draw(span-a+1);
            double z=closure(t,a,rot);
            if (z>v) i=t,v=z;
        }
    }
    int cut=rot ? i+1+draw(a-1) : i;

    if (sw) sweep<true,Repair>(i,a,b,cut);
    else sweep<false,Repair>(i,a,0,cut);
}

struct Block {
    int start,len,low,high,o,p,first,last;
    int need[K];
};

double dp[CAP][K];
unsigned char parentDP[CAP][K];
unsigned live[CAP];

// 随机切块并分配到多条保序链，用混合进制状态优化链间交织。
void refine(double deadline,bool repair) {
    restore();
    static const int profiles[][2]={
        {3,57},{4,34},{6,21},{8,16},{12,12}
    };
    int mode=draw(5);
    int m=min(n,profiles[mode][1]);
    int k=min(m,profiles[mode][0]);
    if (repair && n<=K) k=m=n;

    int span=m;
    if (m<n && draw(3))
        span+=draw(1+min(n-m,draw(4)?2*m:n));
    int l=1+draw(n-span+1), r=l+span;

    int cut[N], pool[N], color[N], rankOf[N]={};
    int owner[N]={}, seq[K][N], count[K]={}, stride[K];
    cut[0]=l;
    cut[m]=r;
    for (int i=1;i<span;++i) pool[i]=l+i;
    for (int i=1;i<m;++i) {
        swap(pool[i],pool[i+draw(span-i)]);
        cut[i]=pool[i];
    }
    sort(cut+1,cut+m);
    for (int i=0;i<m;++i) {
        color[i]=i%k;
        swap(color[i],color[draw(i+1)]);
    }

    Block b[N]={};
    int prefLen[K][N]={}, prefOut[K][N]={};
    for (int i=0;i<m;++i) {
        int c=color[i], z=++count[c];
        seq[c][z]=i;
        Block &u=b[i];
        u.start=cut[i];
        u.len=cut[i+1]-cut[i];
        u.first=path[cut[i]];
        u.last=path[cut[i+1]-1];
        u.o=sumO[cut[i+1]]-sumO[cut[i]];
        u.p=sumP[cut[i+1]]-sumP[cut[i]];
        u.low=l;
        u.high=r-u.len;
        prefLen[c][z]=prefLen[c][z-1]+u.len;
        prefOut[c][z]=prefOut[c][z-1]+u.o;

        for (int t=cut[i];t<cut[i+1];++t) {
            int x=path[t];
            owner[x]=c;
            rankOf[x]=z;
            u.low=max(u.low,lo[x]-t+cut[i]);
            u.high=min(u.high,hi[x]-t+cut[i]);
            for (int y:pred[x])
                if (pos[y]>=l && owner[y]!=c)
                    u.need[owner[y]]=max(u.need[owner[y]],rankOf[y]);
        }
    }

    int states=1;
    for (int c=0;c<k;++c) {
        stride[c]=states;
        states*=count[c]+1;
    }
    if (states>CAP) return;

    double raw=max(1,cur.e.g);
    double cp=repair ? 1.0 : raw/budget;
    if (!repair && cur.cost>0.985*budget && draw(2))
        cp*=1.5+draw(5);

    fill(live,live+states,0u);
    live[0]=1;
    dp[0][0]=0;
    int used[K], last[K], finalChain=-1;

    // 每位表示一条链已取的块数，末块所属链决定相邻收益。
    for (int id=0;id<states;++id) {
        if (!(id&511) && elapsed()>=deadline) return;
        if (!live[id]) continue;

        int at=l, before=0;
        for (int c=0;c<k;++c) {
            int z=id/stride[c]%(count[c]+1);
            used[c]=z;
            at+=prefLen[c][z];
            before+=prefOut[c][z];
            last[c]=z ? b[seq[c][z]].last : path[l-1];
        }

        if (id==states-1) {
            double opt=-INF;
            for (unsigned bits=live[id];bits;bits&=bits-1) {
                int y=__builtin_ctz(bits);
                Edge e=edge[last[y]][path[r]];
                double v=dp[id][y]+(repair?0.0:e.g-0.000002*raw*e.r);
                if (v>opt) opt=v,finalChain=y;
            }
            break;
        }

        for (int c=0;c<k;++c) {
            if (used[c]==count[c]) continue;
            Block &u=b[seq[c][used[c]+1]];
            if (at<u.low || at>u.high) continue;
            bool ok=true;
            for (int z=0;z<k;++z)
                if (u.need[z]>used[z]) {
                    ok=false;
                    break;
                }
            if (!ok) continue;

            double val=-INF;
            int from=0;
            for (unsigned bits=live[id];bits;bits&=bits-1) {
                int y=__builtin_ctz(bits);
                Edge e=edge[last[y]][u.first];
                double v=dp[id][y]+(repair?0.0:e.g-0.000002*raw*e.r);
                if (v>val) val=v,from=y;
            }
            val-=cp*double(before)*u.p;
            int to=id+stride[c];

            // 纯费用模式的后续贡献与末块无关。
            if (repair && live[to]) {
                int y=__builtin_ctz(live[to]);
                if (dp[to][y]>=val) continue;
                live[to]=0;
            }
            live[to]|=1u<<c;
            dp[to][c]=val;
            parentDP[to][c]=static_cast<unsigned char>(from);
        }
    }

    if (finalChain<0) return;
    int at=r, c=finalChain;
    for (int id=states-1;id;) {
        int z=id/stride[c]%(count[c]+1);
        Block &u=b[seq[c][z]];
        at-=u.len;
        memcpy(path+at,answer+u.start,u.len*sizeof(int));
        int prev=parentDP[id][c];
        id-=stride[c];
        c=prev;
    }
    evaluate();
    restore();
}

// 根据有效插入的改变比例校准温度，随后逐渐冻结并收紧预算。
template<bool Repair>
void anneal(int l,int r,double deadline,int batches,double heat) {
    restore();
    L=l;
    R=r;
    if (R-L<2) return;
    double start=elapsed();
    if (start>=deadline) return;

    double adjust=Repair ? 1.0 : learned;
    bool reset=false;
    eligible=changed=0;

    for (int step=0;;++step) {
        double now=elapsed();
        if (now>=deadline || (batches && step>=batches)
            || (Repair && best.cost<=budget)) break;
        double f=batches ? double(step)/batches
                         : (now-start)/(deadline-start);
        if constexpr (Repair) {
            temperature=heat*exp(-7.0*f);
            hardLimit=false;
        } else {
            if (!batches && f<0.19 && eligible>=1200) {
                double rate=double(changed)/eligible;
                if (rate<0.105) adjust*=1.095;
                if (rate>0.285) adjust*=0.915;
                adjust=clamp(adjust,0.38,1.80);
                eligible=changed=0;
            }
            temperature=baseTemp*heat*adjust*
                ((1-f)*(1-0.32*f)+0.009);
            penalty=scale/budget*(2.0+95.0*f*f*f*f);
            hardLimit=f>0.86;
            if (hardLimit && !reset) {
                restore();
                reset=true;
            }
        }
        for (int t=0;t<64;++t) propose<Repair>();
    }
    if (!Repair && !batches && heat>=0.99) learned=adjust;
    restore();
}

// 极小规模直接枚举，精确比较所有满足约束的排列。
void tiny() {
    int where[N];
    iota(path+1,path+n+1,1);
    do {
        bool ok=true;
        for (int i=1;i<=n;++i) {
            int x=path[i];
            where[x]=i;
            if (i<lo[x] || i>hi[x]) {
                ok=false;
                break;
            }
        }
        for (int x=1;x<=n && ok;++x)
            for (int y:pred[x])
                if (where[y]>=where[x]) {
                    ok=false;
                    break;
                }
        if (ok) evaluate();
    } while (next_permutation(path+1,path+n+1));
}

// 按剩余时间分配预算修复、全局搜索、局部再加热和链式 DP。
void search() {
    const double deadline=SEARCH_MS-7.0;
    if (n<=9) {
        tiny();
        return;
    }
    for (int t=0;t<4;++t) construct(t&1,t&2);
    if (best.cost==LLONG_MAX) return;

    int flexible=0;
    for (int i=1;i<=n;++i) flexible+=lo[i]<hi[i];
    if (flexible<2) return;

    if (best.cost>budget && n<=K) refine(deadline,true);
    int repairRound=0;
    while (best.cost>budget && elapsed()<deadline) {
        double begin=elapsed();
        double end=min(deadline,begin+min(300.0,SEARCH_MS*0.15));
        anneal<true>(1,n+1,begin+0.79*(end-begin),0,
                     (repairRound++&1)?6.5:2.5);
        while (best.cost>budget && elapsed()<end) refine(end,true);
    }
    if (best.cost>budget) return;

    double start=elapsed(), remaining=deadline-start;
    if (remaining<=0) return;
    int rounds=clamp(int(0.00076*remaining*sqrt(450.0/n)+0.5),2,16);
    static const double heats[]={0.67,0.85,0.50,0.96,0.60};

    for (int round=0;round<rounds;++round) {
        double begin=elapsed();
        if (begin>=deadline) break;
        double end=start+remaining*pow(double(round+1)/rounds,0.76);
        if (begin>=end) continue;

        double duration=end-begin;
        double globalShare=n<40 ? 0.82 : (round?0.48:0.69);
        double dpShare=n<=14 ? 0.025 : 0.085;
        double heat=round ? heats[(round-1)%5] : 1.0;
        anneal<false>(1,n+1,begin+duration*globalShare,0,heat);

        // 各次局部搜索独立从最佳解出发，避免破坏已优化的其他区间。
        double localEnd=end-duration*dpShare;
        while (elapsed()<localEnd) {
            int span=min(n,12+draw(1<<(4+draw(4))));
            if (!draw(6)) span=min(n,35+draw(180));
            int l=1+draw(n-span+1);
            if (!draw(8)) l=draw(2)?1:n-span+1;

            int batches=max(14,span*(35+draw(105))/64);
            double localHeat=0.46+0.01*draw(76);
            anneal<false>(l,l+span,localEnd,batches,localHeat);
        }
        while (elapsed()<end) refine(end,false);
    }
}

// 完成预处理和限时优化，仅向标准输出写入任务排列。
int run() {
    input();
    tighten();
    prepare();
    seed^=ull(Clock::now().time_since_epoch().count());
    if (!seed) seed=1357913579ULL;
    noiseSeed=rnd();
    search();
    for (int i=1;i<=n;++i)
        printf("%d%c",answer[i],i==n?'\n':' ');
    return 0;
}

} // namespace Routing

// 程序入口。
int main() {
    return Routing::run();
}