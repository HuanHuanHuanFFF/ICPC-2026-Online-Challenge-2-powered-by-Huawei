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
    double val=log(double(max(1,G)))-2e-6*R-double(C)/B;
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
        if(seconds>elapsed()+0.1)anneal(seconds);
    }
    for(int i=1;i<=n;i++)cout<<best[i]<<(i==n?'\n':' ');
}

