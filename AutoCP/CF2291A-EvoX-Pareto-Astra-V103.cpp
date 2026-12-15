/*
  本版在原有热浴搜索和连续重连的基础上改进低温搜索。

  1. 将邻接收益与风险线性化，并通过行列势消除端点的公共贡献。
     搜索时只需查表计算连接变化，按原始整数边权和费用保存答案。
  2. 增加短期边频率记忆。记录最近六次排列快照，对反复出现的连接
     暂时施加惩罚，鼓励搜索跨越局部最优。降温末段逐步撤销惩罚。
  3. 保留普通区间退火与连续重连，根据三种策略的实际得分增量
     动态分配时间，降低单一策略不适合某类实例时的损失。
  4. 保留双向截止期构造、预算修复退火和有限逆序距离的费用 DP。
     使用启动时钟统一限制搜索时间，包含输入及预处理。

  大规模极紧预算的可行性搜索仍为启发式。
  按要求未调用工具编译或实测，实际分数提升需要评测验证。
*/
#pragma GCC optimize("O3")
#include <bits/stdc++.h>
using namespace std;

#ifndef SEARCH_MS
#define SEARCH_MS 4500
#endif

namespace Routing {

using ll=long long;
using ull=unsigned long long;
using Clock=chrono::steady_clock;
const auto startup=Clock::now();

constexpr int N=505,CAP=1<<21;
constexpr int NORMAL=0,REPAIR=1,CHAIN=2;
constexpr double DEADLINE=SEARCH_MS-8.0;

struct Edge {
    int g,r;
};

struct State {
    ll cost;
    int g,r;
    double value;
};

int n,quality,outLen[N],price[N],lo[N],hi[N];
ll budget,fixedFee;
vector<int> pred[N],succ[N];
bitset<N> anc[N],des[N];

Edge edge[N][N],oldEdge[N];
State cur,best{LLONG_MAX,0,0,-1e90};

int path[N],answer[N],pos[N],sumO[N],sumP[N];
int slackL[N],slackR[N],L,R,hole;
bool hasWindows,hardLimit;

float weight[N][N],trans[N][N],original[N][N],gap[N];
unsigned char frequency[N][N];
float noiseTable[16384];
double scale,mass,pairMean,baseTemp,temperature,penalty;
double learned=1,discount;
int eligible,changed;

ull seed=0x9e3779b97f4a7c15ULL;
unsigned noiseSeed=123456789;

// 返回程序启动以来的毫秒数。
inline double elapsed() {
    return chrono::duration<double,milli>(
        Clock::now()-startup).count();
}

// 分块读取标准输入。
inline int getByte() {
    static unsigned char buf[65536];
    static int p,len;
    if (p==len) {
        len=int(fread(buf,1,sizeof(buf),stdin));
        p=0;
        if (!len) return -1;
    }
    return buf[p++];
}

// 精确解析整数或至多三位小数。
ll readNum(int factor=1) {
    int c=getByte();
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

// 使用 xorshift64* 生成随机数。
inline unsigned rnd() {
    seed^=seed>>12;
    seed^=seed<<25;
    seed^=seed>>27;
    return unsigned((seed*2685821657736338717ULL)>>32);
}

// 在半开区间内均匀抽样。
inline int draw(int m) {
    return int((ull(rnd())*unsigned(m))>>32);
}

// 用独立随机流查表生成 Gumbel 扰动。
inline double noise() {
    noiseSeed=noiseSeed*1664525u+1013904223u;
    return noiseTable[noiseSeed>>18];
}

// 读入实例并分离所有排列共有的固定费用。
void input() {
    n=int(readNum());
    ll initial=readNum();
    budget=readNum();
    for (int i=1;i<=n;++i) {
        quality+=int(readNum(1000));
        outLen[i]=int(readNum());
        price[i]=int(readNum());
        fixedFee+=initial*price[i]+readNum()*outLen[i];
    }
    for (int i=1;i<=n;++i)
        for (int j=1;j<=n;++j)
            edge[i][j].g=int(readNum(1000));
    for (int i=1;i<=n;++i)
        for (int j=1;j<=n;++j)
            edge[i][j].r=int(readNum(1000));

    int m=int(readNum());
    while (m--) {
        int x=int(readNum()),y=int(readNum());
        pred[y].push_back(x);
        succ[x].push_back(y);
    }
    for (int i=1;i<=n;++i) {
        lo[i]=int(readNum());
        hi[i]=int(readNum());
        hasWindows|=lo[i]>1 || hi[i]<n;
    }
}

// 拓扑传播位置界，利用传递闭包消除冗余约束。
void tighten() {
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

// 根据边权残差和平均逆序费用计算温度尺度。
void prepare() {
    double upper=0;
    for (int i=1;i<=n;++i) {
        int mx=0;
        for (int j=1;j<=n;++j) mx=max(mx,edge[i][j].g);
        upper+=mx;
    }
    scale=max(1.0,quality+0.9*upper);
    mass=scale;

    double row[N]={},col[N]={},pairs=0;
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

    double s=0,ss=0;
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

// 对可行邻接矩阵交替平衡行列最大值，构建搜索权重。
void buildWeights(double reference) {
    mass=max(1.0,reference);
    double risk=0.000002*mass;
    for (int i=0;i<=n;++i)
        for (int j=0;j<=n;++j) {
            bool ok=i!=j;
            if (!i) ok&=lo[j]<=1;
            else if (!j) ok&=hi[i]>=n;
            else ok&=lo[i]+1<=hi[j] && hi[i]+1>=lo[j]
                && !anc[i][j] && !(des[i]&anc[j]).any();
            Edge e=edge[i][j];
            weight[i][j]=ok?float(e.g-risk*e.r):-1e9f;
        }

    for (int step=0;step<7;++step) {
        float a[N],b[N];
        fill(a,a+n+1,-1e9f);
        fill(b,b+n+1,-1e9f);
        for (int i=0;i<=n;++i)
            for (int j=0;j<=n;++j) {
                a[i]=max(a[i],weight[i][j]);
                b[j]=max(b[j],weight[i][j]);
            }
        for (int i=0;i<=n;++i)
            for (int j=0;j<=n;++j)
                weight[i][j]-=0.5f*(a[i]+b[j]);
    }

    for (int i=0;i<=n;++i)
        for (int j=0;j<=n;++j)
            original[i][j]=trans[j][i]=weight[i][j];
}

// 更新变化区间的前缀和、位置、窗口余量及真实边权。
inline void refresh(int l,int r) {
    for (int t=l;t<=r;++t) {
        int x=path[t],y=path[t-1];
        Edge e=edge[y][x];
        cur.g+=e.g-oldEdge[t].g;
        cur.r+=e.r-oldEdge[t].r;
        oldEdge[t]=e;
        gap[t]=weight[y][x];
        if (t==r) break;
        pos[x]=t;
        sumO[t+1]=sumO[t]+outLen[x];
        sumP[t+1]=sumP[t]+price[x];
        slackL[t]=t-lo[x];
        slackR[t]=hi[x]-t;
    }
}

// 使用原始对数得分保存答案，可行前优先降低费用。
inline void remember() {
    cur.value=log(max(1e-12,double(cur.g)))
             -double(cur.cost)/budget-0.000002*cur.r;
    bool good=best.cost>budget
        ? cur.cost<best.cost ||
          (cur.cost==best.cost && cur.value>best.value)
        : cur.cost<=budget && cur.value>best.value+1e-14;
    if (good) {
        best=cur;
        memcpy(answer+1,path+1,n*sizeof(int));
    }
}

// 从完整排列重新计算全部统计量。
void evaluate() {
    cur={fixedFee,quality,0,0};
    fill(oldEdge+1,oldEdge+n+2,Edge{});
    refresh(1,n+1);
    for (int t=1;t<=n;++t)
        cur.cost+=ll(sumO[t])*price[path[t]];
    remember();
}

// 恢复历史最佳排列及其搜索状态。
inline void restore() {
    memcpy(path+1,answer+1,n*sizeof(int));
    refresh(1,n+1);
    cur=best;
}

// 在首个容量用满的截止期内选择就绪任务，支持双向构造。
void construct(bool rev,bool earliest) {
    int release[N],due[N],deg[N],hist[N]={};
    bool used[N]={};
    for (int i=1;i<=n;++i) {
        release[i]=rev?n+1-hi[i]:lo[i];
        due[i]=rev?n+1-lo[i]:hi[i];
        deg[i]=int((rev?succ[i]:pred[i]).size());
        ++hist[due[i]];
    }
    for (int t=1;t<=n;++t) {
        int count=0,limit=n;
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
            ll diff=ll(outLen[i])*price[x]-ll(outLen[x])*price[i];
            if (!x || (earliest && due[i]!=due[x]
                ? due[i]<due[x] : rev?diff>0:diff<0))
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

// 延迟验证交换中第二个块的窗口和先后关系。
inline bool secondFits(int i,int j,int k,int h) {
    if (k<i) {
        for (int t=k;t<h;++t) {
            int x=path[t];
            if (j-h+t>hi[x]) return false;
            for (int y:succ[x])
                if (pos[y]>=h && pos[y]<j) return false;
        }
    } else {
        for (int t=k;t<h;++t) {
            int x=path[t];
            if (i+t-k<lo[x]) return false;
            for (int y:pred[x])
                if (pos[y]>=i && pos[y]<k) return false;
        }
    }
    return true;
}

// 将 A X B 重排为 B X A，允许其中一块为空。
inline void applyBlocks(int i,int j,int k,int h) {
    if (k<i) {
        swap(i,k);
        swap(j,h);
    }
    int a=j-i,b=h-k;
    if (!a || !b) {
        rotate(path+i,path+(a?j:k),path+h);
    } else if (a==b) {
        for (int t=0;t<a;++t) swap(path[i+t],path[k+t]);
    } else {
        int tmp[N];
        memcpy(tmp,path+k,b*sizeof(int));
        memcpy(tmp+b,path+j,(k-j)*sizeof(int));
        memcpy(tmp+b+k-j,path+i,a*sizeof(int));
        memcpy(path+i,tmp,(h-i)*sizeof(int));
    }
    refresh(i,h);
}

// 固定首块后扫描全部落点，热浴选择插入、交换或切口填补。
template<int Kind,int Mode>
inline bool sweep(int i,int a,int b,int cut) {
    int j=i+a,low=L,high=R-a;
    bool flip=cut<0;
    double base=-gap[i];
    if constexpr (Kind!=2) base-=gap[j];
    ll internal=0;

    for (int t=i;t<j;++t) {
        int x=path[t];
        int off=flip?j-1-t:t<cut?t-i+j-cut:t-cut;
        low=max(low,lo[x]-off);
        high=min(high,hi[x]-off);
        for (int y:pred[x]) {
            int p=pos[y];
            if (p<i) low=max(low,p+1);
            else if (flip || (t>=cut && p<cut)) return false;
        }
        for (int y:succ[x])
            if (pos[y]>=j) high=min(high,pos[y]-a);

        if (flip && t>i) {
            internal+=ll(outLen[x])*(sumP[t]-sumP[i])
                     -ll(price[x])*(sumO[t]-sumO[i]);
            base+=weight[x][path[t-1]]-gap[t];
        }
    }
    if (low>high || (cut==i && low>=i-b && high<=i+b))
        return false;

    int first=path[flip?j-1:cut];
    int last=path[flip?i:cut==i?j-1:cut-1];

    if (!flip && cut!=i) {
        base+=weight[path[j-1]][path[i]]-gap[cut];
        internal=ll(sumO[j]-sumO[cut])*(sumP[cut]-sumP[i])
                -ll(sumP[j]-sumP[cut])*(sumO[cut]-sumO[i]);
    }

    ll oa=sumO[j]-sumO[i],pa=sumP[j]-sumP[i];
    ll room=budget-cur.cost;
    double cp=mass/budget,oldOver=double(max(0LL,-room));
    double temp=Mode==REPAIR?temperature*pairMean:temperature;
    double winner=temp*noise();
    double goal=mass*(best.value-cur.value)+1e-5;
    int chosen=0;
    ll savedCost=0;
    bool any=false;

    // 搜索权重仅用于选择候选，历史答案始终使用真实目标。
    auto value=[&](ll dc,double gain) {
        if constexpr (Mode==REPAIR) return -double(dc);
        double v=gain-cp*dc;
        if constexpr (Mode==CHAIN)
            if (dc<=room && v>goal) return 1e13+v;
        if (dc>room || room<0)
            v-=penalty*(double(max(0LL,dc-room))-oldOver);
        return v;
    };

    float closing=weight[path[i-1]][path[j]];
    if constexpr (Kind==0) {
        if (cut!=i && low<=i && i<=high &&
            (!hardLimit || internal<=room)) {
            double gain=base+weight[path[i-1]][first]
                            +weight[last][path[j]];
            double v=value(internal,gain)+temp*noise();
            if (v>winner) {
                winner=v;
                chosen=i;
                savedCost=internal;
            }
        }
        base+=closing;
    }

    for (int side=0;side<2;++side) {
        int dir=side?1:-1;
        int start=side?j+1:i-b-1;
        int stop=side?min(R-b,high+a-b):max(L,low);
        int shift=side?b-a:a-b;

        for (int k=start;side?k<=stop:k>=stop;k+=dir) {
            int h=k+b;
            if (hasWindows && shift) {
                int t=side?k-1:h;
                if (shift>slackR[t] || -shift>slackL[t]) break;
            }
            int target=side?h-a:k;
            if (target<low || target>high) continue;
            any=true;

            // 两组前缀差的行列式给出三段交叉费用。
            ll dc;
            if constexpr (Kind==0) {
                dc=pa*(sumO[k]-sumO[i])-oa*(sumP[k]-sumP[i]);
            } else {
                dc=ll(sumO[h]-sumO[j])*(sumP[k]-sumP[i])
                  -ll(sumP[h]-sumP[j])*(sumO[k]-sumO[i]);
            }
            dc+=internal;
            if (Mode!=REPAIR && hardLimit && dc>room) continue;

            double gain=base-gap[k];
            float weak=closing;
            if constexpr (Kind!=0) {
                float u=weight[path[i-1]][path[k]];
                float v=trans[path[j]][path[h-1]];
                gain+=u+v-gap[h];
                weak=min(u,v);
            }
            if constexpr (Kind!=2) {
                float u=trans[first][path[k-1]];
                float v=weight[last][path[h]];
                gain+=u+v;
                weak=min(weak,min(u,v));
            } else {
                float u=weight[path[k-1]][path[h]];
                gain+=u;
                weak=min(weak,u);
            }

            double v=value(dc,gain);
            if constexpr (Mode==CHAIN)
                if (v<1e12) v+=discount*(gap[hole]-weak);
            v+=temp*noise();

            if (v<=winner) continue;
            if constexpr (Kind!=0)
                if (!secondFits(i,j,k,h)) continue;

            winner=v;
            chosen=k;
            savedCost=dc;
        }
    }

    if (Mode==NORMAL && Kind==0 && cut==i && any) {
        ++eligible;
        changed+=chosen!=0;
    }
    if (!chosen) return false;

    if (flip) reverse(path+i,path+j);
    else if (cut!=i) rotate(path+i,path+cut,path+j);

    int k=chosen,h=k+b;
    if (k==i) refresh(i,j);
    else applyBlocks(i,j,k,h);

    cur.cost+=savedCost;
    remember();

    if constexpr (Mode==CHAIN) {
        int p=k<i?k:h-a,q=k<i?j-b:i;
        hole=p;
        for (int z:{p+a,q,q+b})
            if (gap[z]<gap[hole]) hole=z;
    }
    return true;
}

// 估计切出任务块之后的固定连接收益。
inline double closure(int i,int a,bool rot) {
    int j=i+a;
    double v=weight[path[i-1]][path[j]]-gap[i]-gap[j];
    if (rot) v+=weight[path[j-1]][path[i]];
    return v;
}

// 从若干随机切口中选择连接质量较弱的位置。
inline int weakCut(int trials) {
    int i=L+draw(R-L+1);
    while (trials--) {
        int t=L+draw(R-L+1);
        if (gap[t]<gap[i]) i=t;
    }
    return i;
}

// 混合单点插入、变长块交换、内部旋转和反转。
template<int Mode>
inline void propose() {
    int m=R-L,kind=draw(100);

    if constexpr (Mode==NORMAL) {
        if (kind>=91) {
            int b=kind<96?1:2+draw(1+draw(7));
            if (b>=m) b=1;
            int i=weakCut(draw(4));
            sweep<2,NORMAL>(i,0,b,i);
            return;
        }
    }

    bool sw=kind<28;
    int a=1,b=0;
    if (sw) {
        if (kind>=18) a=2+draw(1+draw(6));
        b=kind<23?a:1+draw(1+draw(9));
        if (a+b>=m) a=b=1;
    } else if (kind>=53) {
        int limit=kind<75?6:kind<86?23:max(2,m/2);
        a=min(m-1,2+draw(1+draw(limit)));
    }
    if (a+b>=m) return;

    int i=L+draw(m-a+1);
    bool flip=Mode==NORMAL && !sw && a>1 && !draw(10);
    bool rot=Mode==NORMAL && !flip && a>1 && draw(100)<23;

    if (Mode==NORMAL && sw && !draw(3)) {
        for (int z=0;z<3;++z) {
            int t=L+draw(m-a+1);
            if (gap[t]+gap[t+a]<gap[i]+gap[i+a]) i=t;
        }
    }
    if (Mode==NORMAL && !sw && !flip && (rot || !draw(2))) {
        double v=closure(i,a,rot);
        int trials=rot?12:a>1?5:3;
        while (trials--) {
            int len=a;
            if (a>1 && !draw(3))
                len=min(m-1,2+draw(1+draw(min(m-1,32))));
            int t=L+draw(m-len+1);
            double z=closure(t,len,rot);
            if (z>v) i=t,a=len,v=z;
        }
    }

    int cut=flip?-1:rot?i+1+draw(a-1):i;
    if (sw) sweep<1,Mode>(i,a,b,cut);
    else sweep<0,Mode>(i,a,0,cut);
}

// 围绕当前临时降权的连接扩展一步重连。
inline bool chainStep() {
    int m=R-L,kind=draw(100);
    if (kind<24) {
        int b=kind<13?1:2+draw(1+draw(9));
        return sweep<2,CHAIN>(hole,0,min(b,m-1),hole);
    }

    bool right=hole==L || (hole<R && draw(2));
    int limit=min(m-1,right?R-hole:hole-L);
    if (!limit) return false;
    int maxLen=min(limit,draw(5)?7:draw(3)?24:limit);
    int a=draw(100)<36?1:1+draw(1+draw(maxLen));
    int i=right?hole:hole-a;

    if (kind<41) {
        int b=draw(3)?a:1+draw(1+draw(6));
        if (a+b>=m) b=1;
        if (a+b<m) return sweep<1,CHAIN>(i,a,b,i);
    }

    if (draw(3)) {
        double v=closure(i,a,false);
        int trials=2+draw(10);
        while (trials--) {
            int len=1+draw(1+draw(maxLen));
            int t=right?hole:hole-len;
            double z=closure(t,len,false);
            if (z>v) i=t,a=len,v=z;
        }
    }
    return sweep<0,CHAIN>(i,a,0,i);
}

// 使用短链搜索跨越单次重排无法克服的连接损失。
void chainSearch(double deadline) {
    while (elapsed()<deadline) {
        restore();
        int span=min(n,15+draw(1<<(4+draw(4))));
        if (!draw(5)) span=n;
        L=1+draw(n-span+1);
        if (!draw(9)) L=draw(2)?1:n-span+1;
        R=L+span;
        hole=weakCut(draw(7));

        double heat=baseTemp*learned*(0.09+0.01*draw(48));
        double strength=0.82+0.002*draw(96);
        int batches=4+draw(10)+min(25,span/8);
        int stalled=0;
        bool strict=!draw(3);

        for (int step=0;step<batches;++step) {
            if (elapsed()>=deadline) return;
            double f=double(step)/batches;
            temperature=heat*(1.02-0.92*f);
            discount=strength*min(1.0,3.4*(1-f));
            penalty=mass/budget*(4+80*f*f*f);
            hardLimit=strict || f>0.80;

            if (hardLimit && cur.cost>budget) {
                restore();
                hole=weakCut(draw(6));
            }
            for (int z=0;z<32;++z) {
                if (chainStep()) stalled=0;
                else if (++stalled>=24) {
                    hole=weakCut(draw(7));
                    stalled=0;
                }
            }
            double deficit=mass*(best.value-cur.value);
            if (deficit>-discount*gap[hole]
                       +8*temperature+0.35*baseTemp) {
                restore();
                hole=weakCut(draw(7));
            }
        }
    }
}

// 增删排列快照，仅修改其中实际出现的连接权重。
void changeMemory(const int *snapshot,int delta,double unit) {
    for (int t=L;t<=R;++t) {
        int x=snapshot[t-1],y=snapshot[t];
        int count=int(frequency[x][y])+delta;
        frequency[x][y]=static_cast<unsigned char>(count);
        float w=original[x][y];
        if (count) {
            double strength=0.55+min(1.0,-double(w)/baseTemp);
            w-=float(unit*count*strength);
        }
        weight[x][y]=trans[y][x]=w;
    }
}

// 自适应热浴降温，可同时维护最近六个排列的边频率。
template<int Mode>
void anneal(int l,int r,double deadline,int batches,
            double heat,bool memory=false) {
    restore();
    L=l;
    R=r;
    if (R-L<2) return;

    double start=elapsed();
    if (start>=deadline) return;
    double adjust=Mode==REPAIR?1.0:learned;
    bool reset=false;
    eligible=changed=0;

    constexpr int HISTORY=6;
    int snapshots[HISTORY][N];
    bool live[HISTORY]={};
    int cursor=0;
    int stride=max(1,(R-L)*(1+draw(3))/48);
    double unit=baseTemp*learned*(0.055+0.002*draw(86));

    for (int step=0;;++step) {
        double now=elapsed();
        if (now>=deadline || (batches && step>=batches)
            || (Mode==REPAIR && best.cost<=budget)) break;
        double f=batches?double(step)/batches
                        :(now-start)/(deadline-start);

        if constexpr (Mode==REPAIR) {
            temperature=heat*exp(-7.0*f);
            hardLimit=false;
            penalty=0;
        } else {
            if (!batches && f<0.19 && eligible>=1200) {
                double rate=double(changed)/eligible;
                if (rate<0.105) adjust*=1.095;
                if (rate>0.285) adjust*=0.915;
                adjust=clamp(adjust,0.38,1.8);
                eligible=changed=0;
            }

            // 高频连接暂时承担额外代价，后期停止加入新快照。
            if (memory && step%stride==0) {
                int *s=snapshots[cursor];
                if (live[cursor]) changeMemory(s,-1,unit);
                live[cursor]=f<0.62;
                if (live[cursor]) {
                    memcpy(s+L-1,path+L-1,(R-L+2)*sizeof(int));
                    changeMemory(s,1,unit);
                }
                cursor=(cursor+1)%HISTORY;
                for (int t=L;t<=R;++t)
                    gap[t]=weight[path[t-1]][path[t]];
            }

            temperature=baseTemp*heat*adjust*
                ((1-f)*(1-0.32*f)+0.009);
            penalty=mass/budget*(2.0+95.0*f*f*f*f);
            hardLimit=f>0.86;
            if (hardLimit && !reset) {
                if (cur.cost>budget || cur.value<best.value-0.0008)
                    restore();
                reset=true;
            }
        }

        for (int t=0;t<48;++t) propose<Mode>();
    }

    if (memory)
        for (int i=0;i<HISTORY;++i)
            if (live[i]) changeMemory(snapshots[i],-1,unit);

    if (Mode==NORMAL && !batches && heat>=0.99)
        learned=adjust;
    restore();
}

ll distanceDP[CAP];
int traceDP[CAP],maskOut[CAP];

// 以最早未执行位置和提前执行集合为状态，精确优化限宽费用。
void repairDP(double deadline) {
    restore();
    int w=min(n,21);
    while (ll(n-w+2)*(1<<(w-1))>CAP) --w;

    int offset[N]={},need[N]={};
    for (int t=1;t<=n;++t) {
        offset[t+1]=offset[t]+(1<<(min(w,n-t+1)-1));
        for (int y:pred[path[t]]) {
            int d=t-pos[y];
            if (d<=w) need[t]|=1<<(w-d);
        }
    }

    int finalId=offset[n+1];
    fill(distanceDP,distanceDP+finalId+1,LLONG_MAX);
    distanceDP[0]=fixedFee;

    for (int t=1;t<=n;++t) {
        int limit=1<<min(w,n-t+1);
        for (int mask=0;mask<limit;mask+=2) {
            int id=offset[t]+(mask>>1);
            if (!(id&2047) && elapsed()>=deadline) return;
            if (mask) {
                int d=__builtin_ctz(unsigned(mask));
                maskOut[mask]=maskOut[mask&(mask-1)]
                             +outLen[path[t+d]];
            }
            if (distanceDP[id]==LLONG_MAX) continue;

            int at=t+__builtin_popcount(unsigned(mask));
            int before=sumO[t]+maskOut[mask];
            int options=(limit-1)^mask;

            for (;options;options&=options-1) {
                int d=__builtin_ctz(unsigned(options));
                int x=path[t+d];
                if (at<lo[x] || at>hi[x]) continue;
                if ((need[t+d]>>(w-d))&~mask) continue;

                unsigned used=unsigned(mask)|(1u<<d);
                int shift=__builtin_ctz(~used);
                int to=offset[t+shift]+int(used>>(shift+1));
                ll v=distanceDP[id]+ll(before)*price[x];
                if (v<distanceDP[to]) {
                    distanceDP[to]=v;
                    traceDP[to]=id*32+d;
                }
            }
        }
    }

    if (distanceDP[finalId]>=best.cost) return;
    int id=finalId,t=n;
    for (int at=n;at>=1;--at) {
        int code=traceDP[id];
        id=code>>5;
        while (t>1 && offset[t]>id) --t;
        path[at]=answer[t+(code&31)];
    }
    evaluate();
}

// 枚举极小实例的所有满足窗口和前驱约束的排列。
void tiny(int t,int used) {
    if (t>n) {
        evaluate();
        return;
    }
    for (int x=1;x<=n;++x) {
        if ((used>>x&1) || t<lo[x] || t>hi[x]) continue;
        bool ok=true;
        for (int y:pred[x]) if (!(used>>y&1)) {
            ok=false;
            break;
        }
        if (ok) {
            path[t]=x;
            tiny(t+1,used|(1<<x));
        }
    }
}

// 从最佳解出发，在随机重叠区间执行普通或带记忆的退火。
void localSearch(double slice,double deadline,bool memory) {
    while (elapsed()<slice) {
        int span=min(n,12+draw(1<<(4+draw(4))));
        if (!draw(6)) span=min(n,35+draw(165));
        if (memory) span=min(n,span+6+draw(19));
        int l=1+draw(n-span+1);
        if (!draw(8)) l=draw(2)?1:n-span+1;

        int amount=memory?42+draw(100):35+draw(105);
        int batches=max(15,span*amount/48);
        double heat=memory?0.28+0.01*draw(57)
                          :0.44+0.01*draw(78);
        anneal<NORMAL>(l,l+span,deadline,batches,heat,memory);
    }
}

// 用近期单位时间增益分配三种局部搜索的运行时间。
void refine(double deadline) {
    double rate[3]={1e-9,1e-9,1e-9};
    int step=0;

    while (elapsed()<deadline) {
        double start=elapsed();
        int arm=step;
        if (step>=3) {
            double total=rate[0]+rate[1]+rate[2];
            double u=(draw(100000)+0.5)/100000;
            double p0=0.19+0.43*rate[0]/total;
            double p1=0.19+0.43*rate[1]/total;
            arm=u<p0?0:u<p0+p1?1:2;
        }

        double slice=min(deadline,start+min(27.0,7.0+0.04*n));
        double old=best.value;

        if (arm==1) chainSearch(slice);
        else localSearch(slice,deadline,arm==2);

        double gain=max(0.0,best.value-old);
        double spent=max(0.01,elapsed()-start);
        rate[arm]=0.72*rate[arm]+0.28*(gain/spent+1e-10);
        ++step;
    }
}

// 先解决费用可行性，再交替执行全局降温及多策略局部优化。
void search() {
    if (n<=9) {
        tiny(1,0);
        return;
    }

    for (int t=0;t<4;++t) construct(t&1,t&2);
    if (best.cost==LLONG_MAX) return;

    int flexible=0;
    for (int i=1;i<=n;++i) flexible+=lo[i]<hi[i];
    if (flexible<2) return;

    if (best.cost>budget && n<=21) repairDP(DEADLINE);
    int repairRound=0;
    while (best.cost>budget && elapsed()<DEADLINE) {
        double end=min(DEADLINE,elapsed()+min(260.0,SEARCH_MS*0.14));
        anneal<REPAIR>(1,n+1,end,0,(repairRound++&1)?6.5:2.5);
        if (best.cost>budget && elapsed()<DEADLINE)
            repairDP(min(DEADLINE,elapsed()+185.0));
    }

    if (best.cost>budget || elapsed()>=DEADLINE) return;

    buildWeights(0.70*scale+0.30*max(1,best.g));

    double start=elapsed(),remaining=DEADLINE-start;
    if (remaining<=0) return;
    int rounds=clamp(int(0.00076*remaining*sqrt(450.0/n)+0.5),2,16);
    static const double heats[]={0.66,0.84,0.49,0.95,0.59};

    for (int round=0;round<rounds;++round) {
        double begin=elapsed();
        if (begin>=DEADLINE) break;
        double end=start+remaining*pow(double(round+1)/rounds,0.76);
        if (begin>=end) continue;

        double share=n<40?0.73:(round?0.38:0.64);
        double heat=round?heats[(round-1)%5]:1.0;
        double globalEnd=begin+(end-begin)*share;

        // 首轮中途校准线性化系数，减小初始收益估计的偏差。
        if (!round && globalEnd-begin>170) {
            double warmEnd=begin+0.31*(globalEnd-begin);
            anneal<NORMAL>(1,n+1,warmEnd,0,1.0);
            if (elapsed()+10<globalEnd) {
                buildWeights(max(1,best.g));
                anneal<NORMAL>(1,n+1,globalEnd,0,0.82);
            }
        } else {
            anneal<NORMAL>(1,n+1,globalEnd,0,heat);
        }

        if (elapsed()+8>=end) continue;
        if (!round || abs(mass-best.g)>0.006*mass)
            buildWeights(max(1,best.g));

        refine(end);
    }
}

// 初始化计时搜索并只输出最终任务排列。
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

// 标准输入输出入口。
int main() {
    return Routing::run();
}