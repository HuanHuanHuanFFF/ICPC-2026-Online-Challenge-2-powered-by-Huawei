/*
  改进重点是低温阶段的连续重连搜索。
  1. 暂时降低一条相邻边的权重，允许多步移动共同越过局部最优。
  2. 迭代平衡可行邻接矩阵的行列最大值，估计每条边的替代机会。
  3. 统一扫描块插入、交换、旋转、反转及向指定切口补入任务块。
  4. 根据近期实际得分增量，动态分配局部退火和连续重连的时间。
  5. 保留双向构造与限宽费用 DP，所有历史答案按原始目标验收。

  大规模极紧预算的可行性搜索仍为启发式。
  按要求未使用工具编译或实测，分数提升尚待评测验证。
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

constexpr int N=505, CAP=1<<21;
constexpr double INF=1e90, DEADLINE=SEARCH_MS-7.0;
constexpr int NORMAL=0, REPAIR=1, CHAIN=2;

struct Edge {
    int g,r;

    // 累加两种千分整数边权。
    Edge operator+(Edge b) const { return {g+b.g,r+b.r}; }

    // 扣除两种千分整数边权。
    Edge operator-(Edge b) const { return {g-b.g,r-b.r}; }
};

struct State {
    ll cost;
    Edge e;
    double value;
};

int n,quality,outLen[N],price[N],lo[N],hi[N];
ll budget,fixedFee;
vector<int> pred[N],succ[N];
bitset<N> anc[N],des[N];

Edge edge[N][N],trans[N][N],gap[N];
State cur,best{LLONG_MAX,{},-INF};

int path[N],answer[N],pos[N],sumO[N],sumP[N];
int slackL[N],slackR[N],L,R,hole;
int eligible,changed;
bool hasWindows,hardLimit;

double scale,pairMean,baseTemp,temperature,penalty;
double learned=1,discount;
float loss[N][N],noiseTable[16384];

ull seed=0x9e3779b97f4a7c15ULL;
unsigned noiseSeed=123456789;

// 从程序启动时刻计算毫秒数，包含输入时间。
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

// 将至多三位小数精确转换为指定倍率的整数。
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

// 使用 xorshift64* 生成移动选择随机数。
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

// 独立随机流查表产生 Gumbel 扰动。
inline double noise() {
    noiseSeed=noiseSeed*1664525u+1013904223u;
    return noiseTable[noiseSeed>>18];
}

// 读入任务及约束，分离顺序无关的费用。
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
        for (int j=1;j<=n;++j) {
            edge[i][j].r=int(readNum(1000));
            trans[j][i]=edge[i][j];
        }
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

// 拓扑传播时间窗，利用传递闭包删除冗余先后边。
void tighten() {
    int deg[N]={};
    vector<int> order;
    for (int x=1;x<=n;++x) {
        deg[x]=int(pred[x].size());
        if (!deg[x]) order.push_back(x);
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

// 根据边权残差和平均逆序费用估计初始温度。
void prepare() {
    double upper=0;
    for (int i=1;i<=n;++i) {
        int mx=0;
        for (int j=1;j<=n;++j) mx=max(mx,edge[i][j].g);
        upper+=mx;
    }
    scale=max(1.0,quality+0.90*upper);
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

// 平衡可行邻接矩阵，计算相对端点替代机会的损失。
void buildLoss() {
    double risk=0.000002*max(1,best.e.g);
    for (int i=0;i<=n;++i)
        for (int j=0;j<=n;++j) {
            bool ok=i!=j;
            if (!i) ok&=lo[j]<=1;
            else if (!j) ok&=hi[i]>=n;
            else ok&=lo[i]+1<=hi[j] && hi[i]+1>=lo[j]
                && !anc[i][j] && !(des[i]&anc[j]).any();
            Edge e=edge[i][j];
            loss[i][j]=ok?float(risk*e.r-e.g):1e9f;
        }
    for (int step=0;step<7;++step) {
        float a[N],b[N];
        fill(a,a+n+1,1e9f);
        fill(b,b+n+1,1e9f);
        for (int i=0;i<=n;++i)
            for (int j=0;j<=n;++j) {
                a[i]=min(a[i],loss[i][j]);
                b[j]=min(b[j],loss[i][j]);
            }
        for (int i=0;i<=n;++i)
            for (int j=0;j<=n;++j)
                loss[i][j]-=0.5f*(a[i]+b[j]);
    }
    for (int i=0;i<=n;++i)
        for (int j=0;j<=n;++j)
            if (loss[i][j]>1e8f) loss[i][j]=-1e8f;
}

// 局部更新位置、切口边权、费用前缀和及时间窗余量。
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

// 按真实对数得分保存答案，可行前优先降低费用。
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

// 从完整排列重新计算整数费用与边权。
void evaluate() {
    refresh(1,n+1);
    cur={fixedFee,{quality,0},0};
    for (int t=1;t<=n;++t) {
        cur.cost+=ll(sumO[t])*price[path[t]];
        cur.e=cur.e+gap[t];
    }
    remember();
}

// 恢复历史最佳排列。
inline void restore() {
    memcpy(path+1,answer+1,n*sizeof(int));
    refresh(1,n+1);
    cur=best;
}

// 在首个容量用满的截止期内按费用比率或截止期构造排列。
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

// 延迟验证第二个移动块的时间窗及跨越的先后关系。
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

// 执行 A X B 到 B X A 的变换，允许其中一块为空。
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

// 获取当前切口相对替代连接的损失。
inline float weakness(int t) {
    return loss[path[t-1]][path[t]];
}

// 扫描全部落点，分别支持插入、交换和向固定切口补块。
// 连续重连模式将新连接中损失最大的一条作为下一步切口。
template<int Kind,int Mode>
inline bool sweep(int i,int a,int b,int cut) {
    int j=i+a,low=L,high=R-a;
    bool flip=cut<0;
    Edge base=Edge{}-gap[i];
    if constexpr (Kind!=2) base=base-gap[j];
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
            base=base+edge[x][path[t-1]]-gap[t];
        }
    }
    if (low>high || (cut==i && low>=i-b && high<=i+b))
        return false;

    int first=path[flip?j-1:cut];
    int last=path[flip?i:cut==i?j-1:cut-1];
    if (!flip && cut!=i) {
        base=base+edge[path[j-1]][path[i]]-gap[cut];
        internal=ll(sumO[j]-sumO[cut])*(sumP[cut]-sumP[i])
                -ll(sumP[j]-sumP[cut])*(sumO[cut]-sumO[i]);
    }

    ll oa=sumO[j]-sumO[i],pa=sumP[j]-sumP[i];
    ll room=budget-cur.cost;
    double raw=max(1,cur.e.g);
    double cp=raw/budget,risk=0.000002*raw;
    double curvature=0.5/max(500000.0,raw);
    double oldOver=double(max(0LL,-room));
    double temp=Mode==REPAIR?temperature*pairMean:temperature;
    double winner=temp*noise();
    double oldLoss=Mode==CHAIN?weakness(hole):0;
    double goal=raw*(best.value-cur.value)+1e-6;
    int chosen=0;
    ll savedCost=0;
    Edge savedEdge{};
    bool any=false;

    // 二阶近似用于候选排序，最终保存仍计算真实目标。
    auto value=[&](ll dc,Edge de) {
        if constexpr (Mode==REPAIR) return -double(dc);
        double g=de.g;
        double v=g*(1-curvature*g)-risk*de.r-cp*dc;
        if constexpr (Mode==CHAIN)
            if (dc<=room && v>goal) return 1e13+v;
        if (dc>room || room<0)
            v-=penalty*(double(max(0LL,dc-room))-oldOver);
        return v;
    };

    if constexpr (Kind==0) {
        if (cut!=i && low<=i && i<=high &&
            (!hardLimit || internal<=room)) {
            Edge de=base+edge[path[i-1]][first]+edge[last][path[j]];
            double v=value(internal,de)+temp*noise();
            if (v>winner) {
                winner=v;
                chosen=i;
                savedCost=internal;
                savedEdge=de;
            }
        }
        base=base+edge[path[i-1]][path[j]];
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

            // 前缀差的行列式给出三段交叉费用变化。
            ll dc;
            if constexpr (Kind==0) {
                dc=pa*(sumO[k]-sumO[i])-oa*(sumP[k]-sumP[i]);
            } else {
                dc=ll(sumO[h]-sumO[j])*(sumP[k]-sumP[i])
                  -ll(sumP[h]-sumP[j])*(sumO[k]-sumO[i]);
            }
            dc+=internal;
            if (Mode!=REPAIR && hardLimit && dc>room) continue;

            Edge de=base-gap[k];
            if constexpr (Kind!=0)
                de=de-gap[h]+edge[path[i-1]][path[k]]
                     +trans[path[j]][path[h-1]];
            if constexpr (Kind!=2)
                de=de+trans[first][path[k-1]]+edge[last][path[h]];
            else
                de=de+edge[path[k-1]][path[h]];

            double v=value(dc,de);
            if constexpr (Mode==CHAIN) {
                if (v<1e12) {
                    float w;
                    if constexpr (Kind==0)
                        w=loss[path[i-1]][path[j]];
                    else
                        w=max(loss[path[i-1]][path[k]],
                              loss[path[h-1]][path[j]]);
                    if constexpr (Kind==2)
                        w=max(w,loss[path[k-1]][path[h]]);
                    else {
                        w=max(w,loss[path[k-1]][first]);
                        w=max(w,loss[last][path[h]]);
                    }
                    v+=discount*(w-oldLoss);
                }
            }
            v+=temp*noise();
            if (v<=winner) continue;
            if constexpr (Kind!=0)
                if (!secondFits(i,j,k,h)) continue;

            winner=v;
            chosen=k;
            savedCost=dc;
            savedEdge=de;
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
    cur.e=cur.e+savedEdge;
    remember();

    if constexpr (Mode==CHAIN) {
        int p=k<i?k:h-a,q=k<i?j-b:i;
        hole=p;
        for (int z:{p+a,q,q+b})
            if (weakness(z)>weakness(hole)) hole=z;
    }
    return true;
}

// 估计切出普通块或旋转块后的固定连接收益。
inline double closure(int i,int a,bool rot) {
    int j=i+a;
    Edge e=edge[path[i-1]][path[j]]-gap[i]-gap[j];
    if (rot) e=e+edge[path[j-1]][path[i]];
    return e.g-0.000002*cur.e.g*e.r;
}

// 混合不同长度的块移动，用锦标赛选择容易重新连接的切口。
template<int Mode>
inline void propose() {
    int m=R-L,kind=draw(100);
    if constexpr (Mode==NORMAL) {
        if (kind>=91) {
            int b=kind<96?1:2+draw(1+draw(6));
            if (b>=m) b=1;
            int i=L+draw(m+1);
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

// 从随机切口中偏向选择替代机会较多的连接。
inline void chooseHole() {
    hole=L+draw(R-L+1);
    int trials=draw(7);
    while (trials--) {
        int t=L+draw(R-L+1);
        if (weakness(t)>weakness(hole)) hole=t;
    }
}

// 围绕当前临时降权边扩展一步连续重连。
inline bool chainStep() {
    int m=R-L,kind=draw(100);
    if (kind<24) {
        int b=kind<13?1:2+draw(1+draw(9));
        b=min(b,m-1);
        return sweep<2,CHAIN>(hole,0,b,hole);
    }

    bool right=hole==L || (hole<R && draw(2));
    int limit=right?R-hole:hole-L;
    limit=min(limit,m-1);
    if (!limit) return false;

    int maxLen=draw(5)?7:draw(3)?24:limit;
    maxLen=min(maxLen,limit);
    int a=draw(100)<36?1:1+draw(1+draw(maxLen));
    int i=right?hole:hole-a;

    if (kind<41) {
        int b=draw(3)?a:1+draw(1+draw(6));
        if (a+b>=m) b=1;
        if (a+b<m) return sweep<1,CHAIN>(i,a,b,i);
    }

    if (draw(3)) {
        double v=closure(i,a,false);
        int trials=2+draw(9);
        while (trials--) {
            int len=1+draw(1+draw(maxLen));
            int t=right?hole:hole-len;
            double z=closure(t,len,false);
            if (z>v) i=t,a=len,v=z;
        }
    }
    return sweep<0,CHAIN>(i,a,0,i);
}

// 短链允许暂时保留一条弱连接，末段逐渐恢复全部边权。
void chainSearch(double deadline) {
    while (elapsed()<deadline) {
        restore();
        int span=min(n,15+draw(1<<(4+draw(4))));
        if (!draw(5)) span=n;
        L=1+draw(n-span+1);
        R=L+span;

        chooseHole();
        double heat=baseTemp*learned*(0.09+0.01*draw(48));
        double weight=0.82+0.002*draw(96);
        int batches=4+draw(10)+min(25,span/8);
        int stalled=0;
        bool strict=draw(3)==0;

        for (int step=0;step<batches;++step) {
            if (elapsed()>=deadline) return;
            double f=double(step)/batches;
            temperature=heat*(1.02-0.92*f);
            discount=weight*min(1.0,3.4*(1-f));
            penalty=scale/budget*(4+80*f*f*f);
            hardLimit=strict || f>0.80;

            if (hardLimit && cur.cost>budget) {
                restore();
                chooseHole();
            }
            for (int z=0;z<32;++z) {
                if (chainStep()) stalled=0;
                else if (++stalled>=26) {
                    chooseHole();
                    stalled=0;
                }
            }

            // 限制连续重连偏离历史最优解的幅度。
            double deficit=max(1,cur.e.g)*(best.value-cur.value);
            if (deficit>discount*weakness(hole)
                       +8*temperature+0.35*baseTemp) {
                restore();
                chooseHole();
            }
        }
    }
}

ll distanceDP[CAP];
int traceDP[CAP],maskOut[CAP];

// 记录最早未执行位置及已提前执行集合，优化受限逆序费用。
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
                int b=__builtin_ctz(unsigned(mask));
                maskOut[mask]=maskOut[mask&(mask-1)]
                             +outLen[path[t+b]];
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

// 根据有效插入改变率调温，末段恢复硬预算并集中细化。
template<int Mode>
void anneal(int l,int r,double deadline,int batches,double heat) {
    restore();
    L=l;
    R=r;
    if (R-L<2) return;

    double start=elapsed();
    if (start>=deadline) return;
    double adjust=Mode==REPAIR?1.0:learned;
    bool reset=false;
    eligible=changed=0;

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
                adjust=clamp(adjust,0.38,1.80);
                eligible=changed=0;
            }
            temperature=baseTemp*heat*adjust*
                ((1-f)*(1-0.32*f)+0.009);
            penalty=scale/budget*(2.0+95.0*f*f*f*f);
            hardLimit=f>0.86;
            if (hardLimit && !reset) {
                if (cur.cost>budget || cur.value<best.value-0.0008)
                    restore();
                reset=true;
            }
        }
        for (int t=0;t<48;++t) propose<Mode>();
    }
    if (Mode==NORMAL && !batches && heat>=0.99)
        learned=adjust;
    restore();
}

// 从最佳解出发，独立优化随机重叠区间。
void localSearch(double deadline) {
    while (elapsed()<deadline) {
        int span=min(n,12+draw(1<<(4+draw(4))));
        if (!draw(6)) span=min(n,35+draw(180));
        int l=1+draw(n-span+1);
        if (!draw(8)) l=draw(2)?1:n-span+1;

        int batches=max(15,span*(35+draw(105))/48);
        double heat=0.44+0.01*draw(78);
        anneal<NORMAL>(l,l+span,deadline,batches,heat);
    }
}

// 递归枚举极小实例的所有合法排列。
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

// 按近期单位时间真实增益分配两类局部搜索的时间。
void refine(double deadline) {
    double rate[2]={1e-9,1e-9};
    int step=0;
    while (elapsed()<deadline) {
        double start=elapsed();
        double portion=0.23+0.45*rate[1]/(rate[0]+rate[1]);
        bool chain=step<2?step==1:draw(1000)<int(1000*portion);
        double duration=min(27.0,7.0+0.04*n);
        double end=min(deadline,start+duration);
        double old=best.value;

        if (chain) chainSearch(end);
        else localSearch(end);

        double gain=max(0.0,best.value-old);
        double spent=max(0.01,elapsed()-start);
        rate[chain]=0.73*rate[chain]+0.27*(gain/spent+1e-10);
        ++step;
    }
}

// 优先修复预算，再交替执行全局降温与自适应局部优化。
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
    if (best.cost>budget) return;

    double start=elapsed(),remaining=DEADLINE-start;
    if (remaining<=0) return;

    int rounds=clamp(int(0.00076*remaining*sqrt(450.0/n)+0.5),2,16);
    static const double heats[]={0.66,0.84,0.49,0.95,0.59};

    for (int round=0;round<rounds;++round) {
        double begin=elapsed();
        if (begin>=DEADLINE) break;
        double end=start+remaining*pow(double(round+1)/rounds,0.76);
        if (begin>=end) continue;

        double share=n<40?0.74:(round?0.39:0.65);
        double heat=round?heats[(round-1)%5]:1.0;
        anneal<NORMAL>(1,n+1,begin+(end-begin)*share,0,heat);

        if (elapsed()+5>=end) continue;
        buildLoss();
        refine(end);
    }
}

// 完成预处理和限时搜索，仅输出最终排列。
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