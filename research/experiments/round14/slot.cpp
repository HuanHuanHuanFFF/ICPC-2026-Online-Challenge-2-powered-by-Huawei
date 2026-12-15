#define main original_main
#include "../../solvers/CF2291A-Fusion-FourWay-Astra-V29.cpp"
#undef main
// 在互不紧邻的槽中联合换人。两侧固定边及与固定任务的全部费用都只算一次。
// 选完同一任务集合后，后续费用只依赖它的输出总量，与此前排列无关。
namespace slots {
constexpr int M=14, MX=1<<M;
int slot[M],job[M],lo[M],hi[M],need[M],id[N];
int len,full,freeMask[M],parent[MX],outSum[MX];
ll unary[M][M],low[MX],paid[MX];
double adjacent[M][M],dp[MX];
int tests,wins;
ll marginal(int t,int j,int mask){
    return unary[t][j]+1LL*outSum[mask]*P[job[j]];
}
bool step(){
    tests++;
    full=(1<<len)-1;
    fill(id,id+n+1,-1);
    for(int i=0;i<len;i++) id[job[i]=best.a[slot[i]]]=i;
    double f=max(1,best.g)*.000002,rate=max(1,best.g)/double(B);
    for(int j=0;j<len;j++){
        int x=job[j];
        lo[j]=L[x];hi[j]=H[x];need[j]=0;
        for(int a:in[x]){
            if(id[a]>=0)need[j]|=1<<id[a];
            else lo[j]=max(lo[j],best.pos[a]+1);
        }
        for(int a:out[x])if(id[a]<0)hi[j]=min(hi[j],best.pos[a]-1);
    }
    int pre=0,post=0;
    for(int i=0;i<len;i++)post+=P[job[i]];
    ll base=best.c;
    for(int i=0;i<len;i++){
        int p=slot[i],u=best.a[p-1],v=best.a[p+1];
        post-=P[job[i]];
        freeMask[i]=0;
        for(int j=0;j<len;j++){
            int x=job[j];
            unary[i][j]=1LL*(best.u[p-1]-pre)*P[x]+1LL*(best.v[n]-best.v[p]-post)*O[x];
            adjacent[i][j]=S[u][x]+S[x][v]-f*(R[u][x]+R[x][v]);
            if(lo[j]<=p && p<=hi[j])freeMask[i]|=1<<j;
        }
        base-=unary[i][i]+1LL*pre*P[job[i]];
        pre+=O[job[i]];
    }
    for(int s=1;s<=full;s++)outSum[s]=outSum[s&(s-1)]+O[job[__builtin_ctz(s)]];
    // 精确求每个状态可实现的最低后缀费用。按它过滤后，单标签截断也不会令路径全灭。
    low[full]=0;
    for(int s=full-1;s>=0;s--){
        ll res=LLONG_MAX/2;
        int i=__builtin_popcount(s);
        for(int m=freeMask[i]&~s;m;m&=m-1){
            int j=__builtin_ctz(m);
            if(need[j]&~s)continue;
            res=min(res,low[s|(1<<j)]+marginal(i,j,s));
        }
        low[s]=res;
    }
    if(base+low[0]>B)abort();
    fill(dp+1,dp+full+1,-1e100);
    paid[0]=base;
    for(int s=0;s<full;s++)if(dp[s]>-1e90){
        int i=__builtin_popcount(s);
        for(int m=freeMask[i]&~s;m;m&=m-1){
            int j=__builtin_ctz(m),t=s|(1<<j);
            if(need[j]&~s)continue;
            ll c=marginal(i,j,s);
            if(paid[s]+c+low[t]>B)continue;
            double z=dp[s]+adjacent[i][j]-rate*c;
            if(z>dp[t])dp[t]=z,parent[t]=j,paid[t]=paid[s]+c;
        }
    }
    if(dp[full]<-1e90)abort();
    Route trial=best;
    int rem=full;
    for(int i=len-1;i>=0;i--){
        int j=parent[rem];
        trial.a[slot[i]]=job[j];rem^=1<<j;
    }
    trial.count();
    if(trial.c!=paid[full] || !legal(trial))abort();
    double was=record;keep(trial);
    if(record>was)wins++;
    return record>was;
}
float table[N][N];
int pickSlots(int goal){
    // 先找一串相互争抢空槽的任务。这里只作提名，动态规划不受提名弧限制。
    int occ[N]={};
    int root=pick(n)+1;
    for(int p=1;p<=n;p++)if(H[best.a[p]]==L[best.a[p]])occ[p]=1;
    for(int i=0;i<n && occ[root];i++)root=root%n+1;
    if(occ[root])return 0;
    int count=0;
    float heat=.08f+uniform01()*.52f;
    bool rev=pick(2);
    while(count<goal){
        slot[count++]=root;
        occ[root-1]=occ[root]=occ[root+1]=1;
        int t=0;
        float mx=neg;
        for(int i=1;i<=n;i++)if(!occ[i]){
            int a=rev?i:root,b=rev?root:i;
            int x=best.a[a];
            if(L[x]>b || H[x]<b)continue;
            float z=table[a][b]+heat*gumbel();
            if(z>mx)mx=z,t=i;
        }
        if(!t){
            if(count>3)break;
            for(int i=1;i<=n;i++)if(!occ[i]){t=i;break;}
            if(!t)break;
        }
        root=t;
    }
    sort(slot,slot+count);
    return count;
}
void fillTable(){
    auto w=[&](int i,int j){return (S[i][j]-best.g*.000002*R[i][j])/scale;};
    for(int i=1;i<=n;i++){
        int x=best.a[i];
        for(int j=L[x];j<=H[x];j++){
            int a=best.a[j-1],b=best.a[j+1],y=best.a[j];
            ll c=1LL*(best.u[j-1]-best.u[i-1])*P[x]+1LL*(best.v[i]-best.v[j])*O[x];
            table[i][j]=w(a,x)+w(x,b)-w(a,y)-w(y,b)-slope*c;
        }
    }
}
void run(double end){
    cur=best;market(cur);fillTable();
    while(seconds()<end){
        len=pickSlots(7+pick(5));
        if(len<3)break;
        if(step())fillTable();
    }
}
}

int main(int argc,char** argv){
    input();
    if(argc!=2)return 2;
    ifstream f(argv[1]);
    if(!f)return 2;
    for(int i=1;i<=n;i++)f>>cur.a[i];
    cur.count();
    if(!legal(cur) || cur.c>B)abort();
    keep(cur);
    double before=record;
    if(n==13){
        slots::len=6;
        for(int i=0;i<6;i++)slots::slot[i]=2*i+2;
        slots::step();
    }else slots::run(seconds()+.75);
    cerr<<slots::tests<<" "<<slots::wins<<" "<<setprecision(9)<<(record-before)*100/(Q+100000*(n-1))<<"\n";
    for(int i=1;i<=n;i++)printf("%d%c",best.a[i],i==n?'\n':' ');
}
