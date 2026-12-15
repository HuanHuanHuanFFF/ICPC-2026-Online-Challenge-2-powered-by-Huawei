#include <bits/stdc++.h>
using namespace std;
using ll = long long;
constexpr int N=505;
int n,L,m;
ll B;
int O[N],P[N],Q[N],lo[N],hi[N],s[N][N],r[N][N],nearby[2][N][N];
int a[N],pos[N],sumO[N],sumP[N],best[N],tmp[N];
vector<int> out[N], in[N],topo;
int G,R;
ll C, bestC=LLONG_MAX;
double bestVal=-1e30;
using Clock=chrono::steady_clock;
auto startTime=Clock::now();
double elapsed(){return chrono::duration<double>(Clock::now()-startTime).count();}
unsigned state=12938712;
inline unsigned draw(){
    state^=state<<13;
    state^=state>>17;
    return state^=state<<5;
}
inline int rnd(int x){return (uint64_t(draw())*x)>>32;}
struct Scanner {
    char buf[1<<16];
    int ptr=0,len=0;
    int get(){
        if(ptr==len){
            ptr=0; len=fread(buf,1,sizeof(buf),stdin);
            if(!len)return -1;
        }
        return buf[ptr++];
    }
    template<class T> Scanner& operator>>(T& value){
        int c=get();
        while(c<=32 && c>=0)c=get();
        value=0;
        while(c>32){value=10*value+c-'0';c=get();}
        return *this;
    }
} input;
int readReal(){
    int c=input.get(),x=0,unit=1000;
    while(c<=32 && c>=0)c=input.get();
    while(c>='0'){x=x*10+c-'0';c=input.get();}
    if(c=='.'){
        c=input.get();
        while(c>='0'){x=x*10+c-'0';unit/=10;c=input.get();}
    }
    return x*unit;
}
void readData(){
    input>>n>>L>>B;
    for(int i=1;i<=n;i++){int q; Q[i]=readReal(); input>>O[i]>>P[i]>>q; C+=ll(q)*O[i];}
    for(int i=1;i<=n;i++) for(int j=1;j<=n;j++)s[i][j]=readReal();
    for(int i=1;i<=n;i++) for(int j=1;j<=n;j++)r[i][j]=readReal();
    input>>m;
    int deg[N]={};
    for(int i=0;i<m;i++){
        int u,v;input>>u>>v;out[u].push_back(v);in[v].push_back(u);deg[v]++;
    }
    for(int i=1;i<=n;i++){
        input>>lo[i]>>hi[i];
        if(!deg[i])topo.push_back(i);
        C+=ll(L)*P[i];
    }
    for(int i=0;i<n;i++){
        int u=topo[i];
        for(int v:out[u]){
            lo[v]=max(lo[v],lo[u]+1);
            if(!--deg[v])topo.push_back(v);
        }
    }
    for(int i=n-1;i>=0;i--){
        int u=topo[i];
        for(int v:out[u])hi[u]=min(hi[u],hi[v]-1);
    }
}
ll constC;
inline void refresh(int l,int h){
    int o=sumO[l-1],p=sumP[l-1];
    for(int i=l;i<=h;i++){
        int u=a[i];
        pos[u]=i;
        sumO[i]=(o+=O[u]);sumP[i]=(p+=P[u]);
    }
}
void evaluate(){
    refresh(1,n);
    C=constC;G=R=0;
    for(int i=1;i<=n;i++){
        int u=a[i];C+=ll(sumO[i-1])*P[u];
        G+=Q[u]+s[a[i-1]][u];
        R+=r[a[i-1]][u];
    }
}
void save(){
    double val=log(max(1e-12,double(G)))-2e-6*R-double(C)/B;
    if(bestC>B ? (C<bestC || (C==bestC && val>bestVal)) : (C<=B && val>bestVal)){
        bestC=C; bestVal=val; copy(a+1,a+n+1,best+1);
    }
}
// 传播后任一边上两个端点的截止时刻严格递增。
// 若剩余截止时刻 <= d 的任务恰满 [t,d]，本步必须从中选择。
void construct(){
    int cnt[N]={},deg[N]={};
    bool used[N]={};
    for(int i=1;i<=n;i++){cnt[hi[i]]++;deg[i]=in[i].size();}
    for(int t=1;t<=n;t++){
        int d=t,k=0;
        while((k+=cnt[d])<d-t+1)d++;
        int u=0;
        for(int v=1;v<=n;v++)if(!used[v] && !deg[v] && lo[v]<=t && hi[v]<=d){
            if(!u || ll(O[v])*P[u]<ll(O[u])*P[v])u=v;
        }
        a[t]=u;used[u]=true;cnt[hi[u]]--;
        for(int v:out[u])deg[v]--;
    }
    evaluate();save();
}
void prepareEdges(){
    double factor=0.002*(accumulate(Q+1,Q+n+1,0)+85000*(n-1));
    for(int d=0;d<2;d++)for(int u=1;u<=n;u++){
        double weight[N];
        int *order=nearby[d][u];int k=0;
        for(int v=1;v<=n;v++)if(u!=v){
            int x=d?v:u,y=d?u:v;
            if(lo[x]>=hi[y])continue;
            order[k++]=v;
            weight[v]=s[x][y]-factor*r[x][y]*0.001;
        }
        sort(order,order+k,[&](int i,int j){return weight[i]>weight[j];});
    }
}
inline bool canMove(int i,int j,int aLen,int bLen){
    int l=i+aLen,h=j+bLen;
    int step=h-l;
    for(int t=i;t<l;t++){
        int u=a[t];if(t+step>hi[u])return false;
        for(int v:out[u])if(pos[v]>=l && pos[v]<h)return false;
    }
    step=j-i;
    for(int t=j;t<h;t++){
        int u=a[t];if(t-step<lo[u])return false;
        for(int v:in[u])if(pos[v]>=i && pos[v]<j)return false;
    }
    int delta=bLen-aLen;
    if(delta<0){
        for(int t=l;t<j;t++)if(t+delta<lo[a[t]])return false;
    }else if(delta>0){
        for(int t=l;t<j;t++)if(t+delta>hi[a[t]])return false;
    }
    return true;
}
// [i,i+x) Z [j,j+y) 交换两端，Z 相对顺序保持，可令任一端为空。
inline bool propose(int i,int j,int x,int y,double T){
    if(i<1 || j+y>n+1 || j<i+x || (!x && !y))return false;
    if(j==i+x && (!x || !y))return false;
    if(!canMove(i,j,x,y))return false;
    int l=i+x,h=j+y;
    int dg=0,dr=0;
    auto link=[&](int u,int v,int z){
        dg+=z*s[u][v];dr+=z*r[u][v];
    };
    auto join=[&](int b,int c,int d,int e,int sign){
        int last=a[i-1];
        if(b<c){link(last,a[b],sign);last=a[c-1];}
        if(l<j){link(last,a[l],sign);last=a[j-1];}
        if(d<e){link(last,a[d],sign);last=a[e-1];}
        link(last,a[h],sign);
    };
    join(i,l,j,h,-1);join(j,h,i,l,1);
    ll ox=sumO[l-1]-sumO[i-1],oy=sumO[h-1]-sumO[j-1],oz=sumO[j-1]-sumO[l-1];
    ll px=sumP[l-1]-sumP[i-1],py=sumP[h-1]-sumP[j-1],pz=sumP[j-1]-sumP[l-1];
    ll dc=oy*(px+pz)-py*(ox+oz)+oz*px-ox*pz;
    ll dv=max(0LL,C+dc-B)-max(0LL,C-B);
    double scale=max(G,10000*n);
    double profit=dg-scale*((dc+(bestC<=B?6.0:200.0)*dv)/B+2e-6*dr);
    if(profit<0 && (profit<-18*T || profit<T*log((draw()+1.)/4294967296.)))return false;
    int *p=tmp;
    p=copy(a+j,a+h,p);
    p=copy(a+l,a+j,p);
    p=copy(a+i,a+l,p);
    copy(tmp,p,a+i);
    refresh(i,h-1);
    G+=dg;R+=dr;C+=dc;
    save();
    return true;
}
int width;
inline int blockSize(unsigned k){
    return k<64?1:k<84?2:k<93?3:k<98?4:5+rnd(5);
}
inline void moveStep(double T){
    int x=blockSize(rnd(100)),u=1+rnd(n);
    int y=0,type=rnd(100);
    if(type<32)y=x;
    else if(type<44)y=blockSize(rnd(100));
    int i,j;
    if(rnd(100)<39){
        int d=rnd(2);
        int v=nearby[d][a[u]][rnd(min(n-1,1+rnd(15)))];
        if(!v)return;
        int k=pos[v];
        bool last=rnd(2);
        if(last^d)swap(k,u);
        if(last){i=k-x+1;j=u-y;}
        else {i=k;j=u+1;}
    }else{
        i=u;
        int range=rnd(100);
        int rad=range<40?8:range<72?max(3,width/3):width;
        j=i+(rnd(2)?1:-1)*(1+rnd(rad));
    }
    if(i>j){swap(i,j);swap(x,y);}
    propose(i,j,x,y,T);
}
void anneal(double limit){
    width=0;
    for(int i=1;i<=n;i++)width+=hi[i]-lo[i];
    width=max(4,width/n);
    prepareEdges();
    double initial=elapsed(); if(initial>=limit)return;
    while(true){
        double t=(elapsed()-initial)/(limit-initial);
        if(t>=1)break;
        double phase;
        if(t<0.44)phase=t/0.44;
        else{
            phase=(t-0.44)/0.14;
            phase-=floor(phase);
            phase=0.25+0.75*phase;
        }
        double T=24000*exp(-phase*3.8);
        for(int i=0;i<8192;i++)moveStep(T);
    }
}
namespace flow {
struct Turn {
    int lo,mid,hi,hole;
    ll dc;
};
struct Snapshot {
    int order[N];
    ll cost;
    int gain,risk;
    void read(){
        copy(a+1,a+n+1,order+1);
        cost=C;gain=G;risk=R;
    }
    void reset(){
        copy(order+1,order+n+1,a+1);
        C=cost;G=gain;R=risk;
        refresh(1,n);
    }
};
int w[N][N],edge[N],normal;
bool locked[N];
double factor,stepPenalty,noise,rho;
int scale;
int ngain=0,paths=0,longGain=0,steps=0;
ll examined=0;
Turn choice,closeTurn;
double vStep,vClose;

void weights(){
    scale=max(G,10000*n);
    factor=double(scale)/B;
    ll total=0;
    for(int i=1;i<=n;i++){
        for(int j=1;j<=n;j++)w[i][j]=s[i][j]-lround(scale*2e-6*r[i][j]);
        if(i<n)total+=w[a[i]][a[i+1]];
    }
    normal=total/(n-1);
    for(int i=0;i<=n;i++)w[i][0]=w[0][i]=normal;
    for(int i=0;i<=n;i++)edge[i]=w[a[i]][a[i+1]];
}
inline void check(int i,int j,int k){
    int qi=w[a[i]][a[j+1]];
    int qj=w[a[j]][a[k+1]];
    int qk=w[a[k]][a[i+1]];
    int weak=min({qi,qj,qk});
    ll dc=ll(sumO[k]-sumO[j])*(sumP[j]-sumP[i])-ll(sumO[j]-sumO[i])*(sumP[k]-sumP[j]);
    double dv=max(0LL,C+dc-B)-max(0LL,C-B);
    double val=qi+qj+qk-edge[i]-edge[j]-edge[k]-factor*(dc+stepPenalty*dv);
    int hole=weak==qi?a[i]:weak==qj?a[j]:a[k];
    if(val>vClose){vClose=val;closeTurn={i,j,k,hole,dc};}
    // 直接结束按当前净增益选；继续延长则把最弱新边的潜在修复计入估值。
    double opt=val+rho*(normal-weak);
    if(opt+noise>vStep){
        opt+=noise*(draw()*(1./4294967296));
        if(opt>vStep){vStep=opt;choice={i,j,k,hole,dc};}
    }
#ifdef TRACE
    ++examined;
#endif
}
// 当前切口 x 既可以在三断点的左端、右端，也可以在中间。
// 由内向外延伸两段，每次只检查新加入的任务。
void findTurn(int x,int lim,int span){
    vStep=vClose=-1e100;
    int cap=lim;
    for(int j=x+1;j<min(n,x+span);j++){
        cap=min(cap,hi[a[j]]-j);
        if(!cap)break;
        if(locked[a[j]])continue;
        int end=min(n,j+cap);
        for(int k=j+1;k<=end;k++){
            int v=a[k];
            if(k-(j-x)<lo[v])break;
            bool ok=true;
            for(int u:in[v])if(pos[u]>x && pos[u]<=j){ok=false;break;}
            if(!ok)break;
            if(!locked[v])check(x,j,k);
        }
    }
    cap=lim;
    for(int j=x-1;j>max(0,x-span);j--){
        cap=min(cap,j+1-lo[a[j+1]]);
        if(!cap)break;
        if(locked[a[j]])continue;
        int end=max(0,j-cap);
        for(int i=j-1;i>=end;i--){
            int v=a[i+1];
            if(i+1+x-j>hi[v])break;
            bool ok=true;
            for(int u:out[v])if(pos[u]>j && pos[u]<=x){ok=false;break;}
            if(!ok)break;
            if(!locked[a[i]])check(i,j,x);
        }
    }
    int y=min(n,x+max(2*lim,10));
    for(int i=x-1;i>=max(0,x-max(2*lim,10));i--){
        int v=a[i+1];
        y=min(y,x+hi[v]-i-1);
        for(int u:out[v])if(pos[u]>x)y=min(y,pos[u]-1);
        if(y<=x)break;
        if(locked[a[i]])continue;
        for(int k=x+1;k<=y;k++){
            if(k-x+i<lo[a[k]])break;
            if(!locked[a[k]])check(i,x,k);
        }
    }
}
// 旋转两个相邻区间，留下最弱的一条新边给下一步，其余两条在链内锁定。
void apply(Turn turn){
    auto [i,j,k,hole,dc]=turn;
    int u=a[i],v=a[j],z=a[k];
    auto relink=[&](int x,int p,int q){
        G+=s[x][q]-s[x][p];
        R+=r[x][q]-r[x][p];
        locked[x]=x!=hole;
    };
    relink(u,a[i+1],a[j+1]);
    relink(v,a[j+1],a[k+1]);
    relink(z,a[k+1],a[i+1]);
    rotate(a+i+1,a+j+1,a+k+1);
    refresh(i+1,k);
    for(int t=i;t<=k;t++)edge[t]=w[a[t]][a[t+1]];
    C+=dc;
#ifdef VERIFY
    ll c0=C;int g0=G,r0=R;
    evaluate();
    assert(C==c0&&G==g0&&R==r0);
    for(int t=1;t<=n;t++){
        int v=a[t];assert(pos[v]==t && t>=lo[v] && t<=hi[v]);
        for(int u:in[v])assert(pos[u]<t);
    }
#endif
}
double realProfit(const Snapshot& base){
    double d=log(max(1e-12,double(G))/max(1e-12,double(base.gain)))-(R-base.risk)*2e-6;
    double dv=max(0LL,C-B)-max(0LL,base.cost-B);
    return scale*(d-(C-base.cost+stepPenalty*dv)/B);
}
void chain(double temp){
    ++paths;
    Snapshot base;
    base.read();
    fill(locked,locked+n+1,false);
    int x=rnd(n+1),count=1+rnd(10);
    for(int h=0;h<count;h++){
        int k=1+rnd(n-1);
        if(edge[k]<edge[x])x=k;
    }
    int lim=2+rnd(7);
    int span=rnd(3)?max(16,min(width,96)):n;
    int maxDepth=4+rnd(13);
    noise=3000+rnd(18000);
    rho=0.8+rnd(230)*.001;
    stepPenalty=bestC<=B?6:200;
    double total=0;
    double threshold=temp*log((draw()+1.)/4294967296.);
    bool firstWorse=false;
    for(int d=0;d<maxDepth;d++){
        ++steps;
        findTurn(x,lim,span);
        if(vClose<-1e90)break;
        bool finish=total+vClose>(d?threshold:4.);
        if(!finish && (total+vStep < -55000 || d+1==maxDepth))break;
        Turn turn=finish?closeTurn:choice;
        apply(turn);
        total=realProfit(base);
        if(!d)firstWorse=total<0.;
        if(total>0 || (d && finish && total>threshold)){
            if(total>0){
                ngain++;
                longGain+=firstWorse;
            }
            save();return;
        }
        x=pos[turn.hole];
    }
    base.reset();
    for(int i=0;i<=n;i++)edge[i]=w[a[i]][a[i+1]];
}
namespace window {
constexpr int K=18;
int count,nodes,wins,bound;
int job[K+2],latest[K+2],earliest[K+2],require[K+2],chosen[K+2],answer[K+2];
int endJob,length,full;
double arc[K+2][K+2],penalty[K+2][K+2],incumbent;
int ranks[K+2][K+2],degree[K+2];
static constexpr int H=(1<<16)-1;
struct Entry {int key,stamp;double score;};
Entry memo[H+1];
// 向前枚举一个短区间。路费取 Smith 理想次序为下界，选定队首时补入所有新逆序对的代价。
// 每条弧同时折算起点与终点的乐观界，剩余增益只能下降。
void dfs(int mask,int last,int depth,double cost){
    if(++nodes>bound || cost>=incumbent)return;
    if(!mask){
        cost+=arc[last][length];
        if(cost+1e-5<incumbent){
            incumbent=cost;
            copy(chosen,chosen+length,answer);
        }
        return;
    }
    unsigned key=unsigned(mask)*32+last;
    auto &e=memo[(key*2654435761u)>>16];
    if(e.stamp==count && e.key==(int)key && e.score<=cost)return;
    e={(int)key,count,cost};
    int allowed=mask;
    for(int z=mask;z;z&=z-1){
        int u=__builtin_ctz(z);
        if(latest[u]<depth)return;
        if(latest[u]==depth)allowed&=1<<u;
    }
    for(int z=0;z<degree[last];z++){
        int u=ranks[last][z];
        double loss=cost+arc[last][u];
        if(loss>=incumbent || nodes>bound)break;
        if(!(allowed>>u&1) || (require[u]&mask) || earliest[u]>depth)continue;
        int rest=mask^(1<<u);
        for(int bits=rest;bits;bits&=bits-1)
            loss+=penalty[u][__builtin_ctz(bits)];
        if(loss>=incumbent)continue;
        chosen[depth]=u;
        dfs(rest,u,depth+1,loss);
    }
}
void solve(int limit){
    ++count;
    length=min(n,limit);
    int left=1+rnd(n-length+1);
    int right=left+length-1;
    endJob=a[right+1];
    full=(1<<length)-1;
    double alpha=G,lambda=alpha/B*(bestC>B?201.:1.);
    for(int i=0;i<length;i++){
        int v=job[i]=a[left+i];
        earliest[i]=lo[v]-left;
        latest[i]=hi[v]-left;
        require[i]=0;
        for(int u:in[v])if(pos[u]>=left)require[i]|=1<<(pos[u]-left);
    }
    job[length]=a[left-1];
    double row[K+1],col[K+1];
    fill(row,row+length+1,-1e90);fill(col,col+length+1,-1e90);
    for(int i=0;i<=length;i++)for(int j=0;j<=length;j++){
        int u=job[i],v=j==length?endJob:job[j];
        bool ok=i!=j;
        if(i==length)ok=(j<length && earliest[j]<=0 && !require[j]);
        else if(j==length)ok&=latest[i]>=length-1;
        else ok&=earliest[i]<latest[j] && earliest[j]<=latest[i]+1 && !(require[i]>>j&1);
        double val=ok?s[u][v]-alpha*2e-6*r[u][v]:-1e50;
        arc[i][j]=val;
        row[i]=max(row[i],val);col[j]=max(col[j],val);
        if(i<length && j<length)
            penalty[i][j]=lambda*max(0LL,ll(O[u])*P[v]-ll(O[v])*P[u]);
    }
    for(int i=0;i<=length;i++){
        degree[i]=0;
        for(int j=0;j<=length;j++){
            arc[i][j]=.5*(row[i]+col[j])-arc[i][j];
            if(j<length && arc[i][j]<1e20)ranks[i][degree[i]++]=j;
        }
        sort(ranks[i],ranks[i]+degree[i],[&](int u,int v){return arc[i][u]<arc[i][v];});
    }
    incumbent=arc[length][0]+arc[length-1][length];
    for(int i=0;i<length;i++){
        if(i)incumbent+=arc[i-1][i];
        for(int j=i+1;j<length;j++)incumbent+=penalty[i][j];
    }
    double baseScore=incumbent;
    nodes=0;bound=4000;
    dfs(full,length,0,0.);
    if(incumbent+1e-4>=baseScore)return;
    Snapshot base;base.read();
    for(int i=0;i<length;i++)a[left+i]=job[answer[i]];
    evaluate();
    if(realProfit(base)<=0)base.reset();
    else{save();wins++;}
    for(int i=left-1;i<=right;i++)edge[i]=w[a[i]][a[i+1]];
#ifdef VERIFY
    for(int t=1;t<=n;t++){
        int v=a[t];assert(pos[v]==t && t>=lo[v] && t<=hi[v]);
        for(int u:in[v])assert(pos[u]<t);
    }
#endif
}
}

void run(double seconds){
    double enter=elapsed();
    anneal(enter+(seconds-enter)*.26);
    copy(best+1,best+n+1,a+1);
    evaluate();
    weights();
    double t0=elapsed();
    if(t0>=seconds)return;
    int ticks=0,dense=width<.38*n || m>n*1.4;
    while(true){
        double t=(elapsed()-t0)/(seconds-t0);
        if(t>=1)break;
        if((++ticks&1023)==0)weights();
        double tloc=fmod(t*5.,1.);
        double temp=(t<.10?0.:9700*exp(-3.2*tloc));
        if(ticks%(dense?16:64)==0){
            stepPenalty=bestC<=B?6:200;
            window::solve(10+rnd(9));
        }else chain(temp);
    }
#ifdef TRACE
    cerr<<paths<<" chains "<<steps<<" steps "<<examined<<" tried "<<ngain<<" gain "<<longGain<<" barriers "<<window::wins<<"/"<<window::count<<" windows\n";
#endif
}
}

int main(){
    ios::sync_with_stdio(false);cin.tie(nullptr);
    readData();constC=C;
    construct();
    if(n<=10){
        iota(a+1,a+n+1,1);
        do{
            bool ok=true;
            for(int i=1;i<=n && ok;i++){
                pos[a[i]]=i;ok=lo[a[i]]<=i && i<=hi[a[i]];
            }
            if(!ok)continue;
            for(int u=1;u<=n && ok;u++)for(int v:out[u])if(pos[u]>=pos[v]){ok=false;break;}
            if(ok){evaluate();save();}
        }while(next_permutation(a+1,a+n+1));
    }else{
        double seconds=4.57;
#ifdef LOCAL_TIME
        seconds=LOCAL_TIME;
#endif
        if(seconds>elapsed()+0.1)flow::run(seconds);
    }
    for(int i=1;i<=n;i++)cout<<best[i]<<(i==n?'\n':' ');
}

