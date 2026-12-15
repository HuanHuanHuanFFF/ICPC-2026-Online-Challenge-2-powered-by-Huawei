// CF2291A · https://codeforces.com/contest/2291/problem/A
// Q1 · 两项相邻时，第三项只能在它们之前或之后。将这部分不可避免的顺序费用分到边上，按集合退回已计费用。
// 这份对照不使用退火、换位、区间重排或已知解作种子。
#include <algorithm>
#include <bitset>
#include <chrono>
#include <cmath>
#include <cstdio>
#include <cstdint>
#include <limits>
#include <vector>

#ifndef SEARCH_MS
#define SEARCH_MS 2250
#endif

namespace beam {
using namespace std;
using ll = long long;
using Clock = chrono::steady_clock;
const auto start=Clock::now();
inline double elapsed(){ return chrono::duration<double,milli>(Clock::now()-start).count(); }
constexpr int N=502,W=32;
int n,L0,Q,lo[N],hi[N],p[N],o[N],indeg[N],rowMax[N],colMax[N];
ll budget,base,floorCost;
vector<int> out[N],topo;
bitset<N> before[N];
uint32_t edge[N][N],extra[N][N];
uint64_t salt[N],seed=137122901;
inline uint64_t nextRand(){
    seed^=seed<<13; seed^=seed>>7; seed^=seed<<17;
    return seed;
}
inline double uniform(){return ((nextRand()>>32)+.5)/4294967296.;}
inline int gain(int x,int y){return edge[x][y]>>10;}
inline int risk(int x,int y){return edge[x][y]&1023;}

struct Reader {
    int at=0,size=0;
    char buf[65536];
    int get(){
        if(at==size){
            size=fread(buf,1,sizeof buf,stdin);at=0;
            if(!size)return -1;
        }
        return buf[at++];
    }
    ll read(bool decimal=false){
        int c=get();while(c>=0 && c<=32)c=get();
        ll v=0;
        while(c>='0' && c<='9'){v=v*10+c-'0';c=get();}
        if(decimal){
            int k=1000;
            if(c=='.'){
                c=get();
                while(c>='0' && c<='9'){v=v*10+c-'0';k/=10;c=get();}
            }
            v*=k;
        }
        return v;
    }
} io;

void input(){
    n=io.read();L0=io.read();budget=io.read();
    for(int i=1;i<=n;i++){
        Q+=io.read(true);o[i]=io.read();p[i]=io.read();
        base+=1LL*L0*p[i]+o[i]*io.read();
        salt[i]=nextRand();
    }
    for(int i=1;i<=n;i++)for(int j=1;j<=n;j++)edge[i][j]=io.read(true)<<10;
    for(int i=1;i<=n;i++)for(int j=1;j<=n;j++)edge[i][j]+=io.read(true);
    for(int e=io.read();e;e--){
        int a=io.read(),b=io.read();
        out[a].push_back(b);indeg[b]++;
    }
    int deg[N];
    for(int i=1;i<=n;i++){
        lo[i]=io.read();hi[i]=io.read();deg[i]=indeg[i];
        if(!deg[i])topo.push_back(i);
    }
    for(int i=0;i<n;i++){
        int x=topo[i];
        lo[x]=max(lo[x],int(before[x].count())+1);
        for(int y:out[x]){
            lo[y]=max(lo[y],lo[x]+1);
            before[y]|=before[x];before[y].set(x);
            if(--deg[y]==0)topo.push_back(y);
        }
    }
    for(int t=n-1;t>=0;t--){
        int x=topo[t];
        for(int y:out[x])hi[x]=min(hi[x],hi[y]-1);
    }
    floorCost=base;
    for(int a=1;a<=n;a++)for(int b=1;b<=n;b++)if(a!=b){
        bool ab=before[b][a] || hi[a]<=lo[b];
        bool ba=before[a][b] || hi[b]<=lo[a];
        ll left=1LL*o[a]*p[b],right=1LL*o[b]*p[a];
        ll least=ab?left:ba?right:min(left,right);
        if(a<b)floorCost+=least;
        // 选定 a 时必须付出的额外费用。被约束强制排在 a 之前的 b
        // 不会出现在合法的剩余集合中，此时额外费用置零。
        extra[b][a]=ba?0:left-least;
        if(!ba && lo[a]+1<=hi[b] && lo[b]<=hi[a]+1){
            rowMax[a]=max(rowMax[a],gain(a,b));
            colMax[b]=max(colMax[b],gain(a,b));
        }
    }
}

struct State {
    ll regret[N],gap[N],cost,uncertain,crossing;
    int riskLeft;
    unsigned short cursor[N];
    int mass,riskSum,rows,cols;
    short seq[N],deg[N],due[N];
    uint64_t hash;
    bitset<N> used;
} bank[2][W];
struct Offer {
    int parent,item;
    uint64_t hash;
    double value;
    bool operator<(const Offer &b)const{return value>b.value;}
};
short best[N];
double record=-1;
ll cheapest=numeric_limits<ll>::max();

void save(const State& s){
    ll cost=base,length=0;
    int g=Q,e=0;
    for(int k=1;k<=n;k++){
        int x=s.seq[k];
        cost+=length*p[x];length+=o[x];
        g+=gain(s.seq[k-1],x);e+=risk(s.seq[k-1],x);
    }
    if(cost!=s.cost || g!=s.mass || e!=s.riskSum)return;
    double score=g*exp(-double(cost)/budget-.000002*e);
    if((cost<=budget && score>record) || (record<0 && cost<cheapest)){
        copy_n(s.seq,n+1,best);
        if(cost<=budget)record=score;
    }
    cheapest=min(cheapest,cost);
}


// 真实点 1..n，0 兼作虚起点的出端口和虚终点的入端口。
namespace ports {
bitset<N> direct[N],descendants[N];
double price[N],slope;
int maxRisk[N];
short ordinary[N][N],tail[N][N],length[N],lastLength[N];
constexpr double unavailable=-1e9;
inline bool possible(int i,int j){
    if(!i)return j && lo[j]==1;
    if(!j)return hi[i]==n;
    return i!=j && !before[i][j] && lo[i]+1<=hi[j] && lo[j]<=hi[i]+1 && (descendants[i]&before[j]).none();
}
// d(i,j) 是 i 在 j 前面超出该对最低费用的部分。若顺序已定，两向都记零。
// 始终存四倍弧价，避免取整。任一对任务最多各连两条弧，直接相邻时
// 两次第三方贡献改成一次双倍贡献，故所有弧费相加不超过实际多付费用。
ll fee4[N][N];
void allocate(){
    for(int i=1;i<=n;i++){
        for(int h=1;h<=n;h++){
            fee4[0][i]+=extra[h][i];
            fee4[i][0]+=extra[i][h];
        }
        for(int j=1;j<=n;j++)if(i!=j && possible(i,j)){
            ll total=2LL*extra[j][i];
            for(int h=1;h<=n;h++)if(h!=i && h!=j)
                total+=min(extra[i][h]+extra[j][h],extra[h][i]+extra[h][j]);
            fee4[i][j]=total;
        }
    }
}
inline double score(int i,int j,bool current){
    // 当前端点与普通端点统一定价，前缀计费在 after 中单独冲回。
    return slope*gain(i,j)-.000002*risk(i,j)-(.25*fee4[i][j]/budget);
}
inline double value(int i,int j,bool current){return score(i,j,current)-price[j];}
void prepare(){
    for(int v=1;v<=n;v++)direct[v].reset();
    for(int u=1;u<=n;u++)for(int v:out[u])direct[v].set(u);
    for(int i=1;i<=n;i++)for(int j=1;j<=n;j++)if(before[j][i])descendants[i].set(j);
    allocate();
    slope=1./max(1,Q+100000*(n-1));
    // 在负边权的最小指派上求列对偶，反号得到收益形式的价格。
    double u[N]{},v[N]{};
    int match[N]{},from[N]{};
    const int size=n+1;
    for(int x=1;x<=size;x++){
        match[0]=x;
        double dist[N];bool used[N]={};
        fill(dist,dist+size+1,1e100);
        int j=0;
        do{
            used[j]=true;
            int row=match[j],next=0;
            double delta=1e100;
            for(int y=1;y<=size;y++)if(!used[y]){
                double c=possible(row-1,y-1)?-score(row-1,y-1,false):1e6;
                double z=c-u[row]-v[y];
                if(z<dist[y])dist[y]=z,from[y]=j;
                if(dist[y]<delta)delta=dist[y],next=y;
            }
            for(int y=0;y<=size;y++){
                if(used[y])u[match[y]]+=delta,v[y]-=delta;
                else dist[y]-=delta;
            }
            j=next;
        }while(match[j]);
        while(j){
            int y=from[j];match[j]=match[y];j=y;
        }
    }
    for(int y=0;y<=n;y++)price[y]=-v[y+1];
    for(int i=1;i<=n;i++){
        for(int j=0;j<=n;j++)if(possible(i,j)){
            ordinary[i][length[i]++]=j;
            if(j)tail[i][lastLength[i]++]=j;
            maxRisk[j]=max(maxRisk[j],risk(i,j));
        }
        sort(ordinary[i],ordinary[i]+length[i],[&](int a,int b){return value(i,a,false)>value(i,b,false);});
        sort(tail[i],tail[i]+lastLength[i],[&](int a,int b){return value(i,a,true)>value(i,b,true);});
    }
}
inline ll gap(int u,int v){return ll(extra[u][v])+extra[v][u];}
struct Bound{
    double rows=0,columns=price[0],first[N]{},loss[N]{};
    int one=N,zero=N;
    bool kill[N]{};
    void collect(State& s,int pos){
        int slack=0;
        for(int t=pos;t<=n;t++){
            slack+=1-s.due[t];
            // 给下一步用的饱和点，必须在本次填完的位置之后。
            if(t>pos && slack==1 && one==N)one=t;
            if(t>pos && slack==0){zero=t;break;}
        }
        for(int i=1;i<=n;i++)if(s.deg[i]>=0){
            columns+=price[i];
            int j=0,a=-1,b=-1;
            for(j=s.cursor[i];j<length[i];j++){
                int col=ordinary[i][j];
                if(!col || (s.deg[col]>=0 && hi[col]>pos && s.cost+extra[col][i]<=budget)){
                    if(a<0)a=col,s.cursor[i]=j;
                    else {b=col;break;}
                }
            }
            if(a<0)first[i]=unavailable;
            else{
                first[i]=value(i,a,false);
                if(b<0)kill[a]=true;
                else loss[a]+=first[i]-value(i,b,false);
            }
            rows+=first[i];
        }
    }

    double after(const State& s,int k,int j,int limit,ll lb,int q,int raw){
        if(k==n)return log(max(1,q));
        if(kill[j])return unavailable;
        int due=one<hi[j]?min(one,zero):zero;
        double last=unavailable;
        for(int idx=0;idx<lastLength[j];idx++){
            int v=tail[j][idx];
            // 达到扫描上限后只能把未检查的首项作为上界，不能直接宣称无解。
            if(idx>=8 || (s.deg[v]>=0 && s.deg[v]==int(direct[v][j])
                && lo[v]<=k+1 && hi[v]>=k+1 && hi[v]<=due
                && lb+s.regret[v]-extra[j][v]<=budget)){
                last=value(j,v,true);
                break;
            }
        }
        if(last==unavailable)return unavailable;
        // 前缀到剩余项的交叉费 X。选 j 后新增交叉费 dx，已提前支付
        // 的未来端口份额为 (2X + 2*delta + dx)/4。扣除后每一步余费都非负。
        ll dx=s.gap[j]-fee4[j][0];
        ll refund=2*s.crossing+2*s.regret[j]+dx;
        double bound=columns-price[j]+rows-first[j]-loss[j]+last+.25*refund/budget;
        double maxPenalty=double(min(budget-lb,s.uncertain-s.gap[j]))/budget
                          +.000002*(s.riskLeft-maxRisk[j]);
        double xmax=min(double(raw),max(0.,(bound+maxPenalty+1e-9)/slope));
        double x=clamp(max(bound/slope,1/slope-q),0.,xmax);
        return log(max(1.,q+x))-max(0.,slope*x-bound);
    }
};
}

// 已用集合相同的前缀可互换，接同一项时只有连接收益、风险依赖旧末项。
// 记录每层被保留的状态，终局用本轮最优质量线性化，再选一次通往终局的历史。
namespace paths {
struct Step { uint32_t sources; int item; ll fee; } graph[N][W];
struct Label { ll cost; int mass,riskSum,parent; double value; } dp[N][W];
int width[N];
void resolve(State *final,int count){
    double ref=0,bestValue=-1;
    for(int z=0;z<count;z++){
        State &s=final[z];
        double v=s.mass*exp(-double(s.cost)/budget-.000002*s.riskSum);
        if(v>bestValue)bestValue=v,ref=s.mass;
    }
    if(!ref)return;
    dp[0][0]={floorCost,Q,0,-1,double(Q)};
    for(int k=1;k<=n;k++)for(int x=0;x<width[k];x++){
        const Step &arc=graph[k][x];
        Label &cur=dp[k][x];
        cur.value=-1e100;
        for(uint32_t bits=arc.sources;bits;bits&=bits-1){
            int p=__builtin_ctz(bits);
            const Label &from=dp[k-1][p];
            if(from.value<-1e90 || from.cost+arc.fee>budget)continue;
            int prev=graph[k-1][p].item;
            int q=from.mass+gain(prev,arc.item),e=from.riskSum+risk(prev,arc.item);
            ll c=from.cost+arc.fee;
            double v=q-ref*(double(c)/budget+.000002*e);
            if(v>cur.value)cur={c,q,e,p,v};
        }
    }
    State s{};
    for(int x=0;x<count;x++){
        const Label &h=dp[n][x];
        if(h.value<-1e90)continue;
        if(h.mass*exp(-double(h.cost)/budget-.000002*h.riskSum)<=record)continue;
        for(int k=n,z=x;k;k--){
            s.seq[k]=graph[k][z].item;
            z=dp[k][z].parent;
        }
        s.cost=h.cost;s.mass=h.mass;s.riskSum=h.riskSum;
        save(s);
    }
}
}

// 每轮完全从空前缀生成。首轮只按费用下界选择，保留一条满足 DAG 和位置的退路。
bool build(int width,double weight,double noise,bool first){
    State *a=bank[0],*b=bank[1];
    a[0]=State{};
    a[0].mass=Q;a[0].cost=floorCost;
    for(int i=1;i<=n;i++){
        a[0].deg[i]=indeg[i];a[0].due[hi[i]]++;
        a[0].rows+=rowMax[i];a[0].cols+=colMax[i];
        a[0].riskLeft+=ports::maxRisk[i];
        for(int j=1;j<=n;j++){
            a[0].regret[i]+=extra[j][i];
            a[0].gap[i]+=ports::gap(i,j);
            if(i<j)a[0].uncertain+=ports::gap(i,j);
        }
    }
    int count=1;
    for(int k=1;k<=n;k++){
        if(!first && (k&3)==1 && elapsed()>SEARCH_MS-18)return false;
        Offer pool[W*8];
        int total=0;
        for(int z=0;z<count;z++){
            const State &s=a[z];
            int limit=k,capacity=0;
            for(;limit<=n;limit++){
                capacity+=1-s.due[limit];
                if(capacity<=0)break;
            }
            if(capacity<0)continue;
            // 截止位置首次饱和时，下一个任务必须属于这个区间。
            int from=s.seq[k-1],size=0;
            ports::Bound price;
            if(!first)price.collect(a[z],k);
            Offer local[8];
            for(int j=1;j<=n;j++){
                if(s.deg[j] || lo[j]>k || hi[j]<k || hi[j]>limit)continue;
                ll lb=s.cost+s.regret[j];
                if(!first && lb>budget)continue;
                int mass=s.mass+gain(from,j),raw=min(s.cols-colMax[j],s.rows);
                double key=first ? -double(lb) :
                    price.after(s,k,j,limit,lb,mass,raw)-.000002*(s.riskSum+risk(from,j))-weight*lb/budget;
                if(!first && key<=ports::unavailable/2)continue;
                if(noise)key+=noise*(uniform()+uniform()-1);
                if(size==8 && key<=local[7].value)continue;
                int pos=min(size,7);
                while(pos && local[pos-1].value<key){
                    local[pos]=local[pos-1];--pos;
                }
                local[pos]={z,j,s.hash^salt[j],key};
                size=min(8,size+1);
            }
            for(int j=0;j<size;j++)pool[total++]=local[j];
        }
        if(!total)return false;
        sort(pool,pool+total);
        uint32_t group[W]{};
        for(int i=0;i<count;i++){
            group[i]|=1u<<i;
            for(int j=0;j<i;j++)if(a[i].hash==a[j].hash && a[i].used==a[j].used)
                group[i]|=1u<<j,group[j]|=1u<<i;
        }
        count=0;
        for(int x=0;x<total && count<width;x++){
            Offer h=pool[x];
            int j=h.item;
            // 限制重复的集合和末项组合。这是束宽截断，不宣称严格支配。
            bool duplicate=false;
            for(int c=0;c<count;c++)if(b[c].hash==h.hash && b[c].seq[k]==j && a[h.parent].used==(b[c].used & ~bitset<N>().set(j))){
                duplicate=true;break;
            }
            if(duplicate)continue;
            State &t=b[count++];t=a[h.parent];
            t.used.set(j);
            paths::graph[k][count-1]={group[h.parent],j,t.regret[j]};
            t.mass+=gain(t.seq[k-1],j);t.riskSum+=risk(t.seq[k-1],j);
            t.crossing+=t.gap[j]-ports::fee4[j][0];
            t.cost+=t.regret[j];t.rows-=rowMax[j];t.cols-=colMax[j];
            t.hash=h.hash;t.seq[k]=j;t.deg[j]=-1;
            --t.due[hi[j]];
            for(int v:out[j])--t.deg[v];
            t.riskLeft-=ports::maxRisk[j];t.uncertain-=t.gap[j];
            for(int v=1;v<=n;v++){
                t.regret[v]-=extra[j][v];
                t.gap[v]-=ports::gap(j,v);
            }
        }
        paths::width[k]=count;
        swap(a,b);
    }
    for(int z=0;z<count;z++)save(a[z]);
    if(!first)paths::resolve(a,count);
    return true;
}

void small(int k,ll cost,int len,int mass,int riskSum,State& s){
    if(cost>budget)return;
    if(k>n){s.cost=cost;s.mass=mass;s.riskSum=riskSum;save(s);return;}
    for(int i=1;i<=n;i++)if(!indeg[i] && lo[i]<=k && k<=hi[i]){
        s.seq[k]=i;indeg[i]=-1;
        for(int v:out[i])--indeg[v];
        small(k+1,cost+1LL*len*p[i],len+o[i],mass+gain(s.seq[k-1],i),
              riskSum+risk(s.seq[k-1],i),s);
        for(int v:out[i])++indeg[v];
        indeg[i]=0;
    }
}

int run(){
    input();
    if(n<=9)small(1,base,0,Q,0,bank[0][0]);
    else {
        ports::prepare();
        build(1,1,0,true);
        for(int rep=0;elapsed()<SEARCH_MS-18 && rep<500;rep++){
            double weight=rep==0?1.0:record<0?5.+25.*uniform():.55+1.1*uniform();
            double noise=rep==0?0:(.08+.75*uniform())/n;
            build(W,weight,noise,false);
        }
    }
    for(int k=1;k<=n;k++)printf("%d%c",best[k],k==n?'\n':' ');
    return 0;
}
}
int main(){return beam::run();}
