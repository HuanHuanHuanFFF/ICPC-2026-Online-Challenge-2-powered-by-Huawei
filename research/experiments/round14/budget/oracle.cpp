#define main solverMain
#include "../../../solvers/CF2291A-Direct-Budget-Codex-V37.cpp"
#undef main

namespace test {
mt19937 gen(871105);
int next(int n){return gen()%n;}
Route a,b;
void build(int n0,int mode) {
    n=n0;
    a={};b={};cheap={};best={};cur={};
    c0=123456789123LL;B=1;record=-1;
    for(int x=1;x<=n;x++){
        O[x]=mode==1?next(2)*50000:mode==2?0:next(50001);
        P[x]=mode==1?1+next(2)*9999:1+next(10000);
        in[x].clear();out[x].clear();
        a.a[x]=x;
    }
    shuffle(a.a+1,a.a+n+1,gen);
    b=a;
    if(mode==3 && n>20){
        for(int i=1;i<=n;i+=7)shuffle(b.a+i,b.a+min(i+7,n+1),gen);
    }else shuffle(b.a+1,b.a+n+1,gen);
    a.count();b.count();
    int edges=0,odds=1+next(8);
    for(int i=1;i<=n;i++){
        int x=a.a[i];
        int l=min(a.pos[x],b.pos[x]),r=max(a.pos[x],b.pos[x]);
        L[x]=mode==4?1:1+next(l);
        H[x]=mode==4?n:r+next(n+1-r);
        for(int j=1;j<i && edges<5000;j++){
            int y=a.a[j];
            if(b.pos[y]<b.pos[x] && !next(odds)) {
                in[x].push_back(y);out[y].push_back(x);edges++;
                L[x]=max(L[x],L[y]+1);
            }
        }
    }
    for(int i=n;i>=1;i--){
        int x=a.a[i];
        for(int y:out[x])H[x]=min(H[x],H[y]-1);
    }
    assert(legal(a)&&legal(b));
    cheap=a;
}
// 独立反向枚举子集，不复用活动窗口、着色或时限剪枝。
ll reverseDP(){
    int all=(1<<n)-1;
    vector<int> sum(all+1);
    vector<ll> cost(all+1,LLONG_MAX);
    cost[0]=c0;
    for(int s=1;s<=all;s++){
        int k=__builtin_popcount(s);
        for(int x=1;x<=n;x++)if(s>>(x-1)&1)sum[s]+=O[x];
        for(int x=1;x<=n;x++)if(s>>(x-1)&1){
            int r=s^(1<<(x-1));
            if(cost[r]==LLONG_MAX || k<L[x] || k>H[x])continue;
            if(k<min(a.pos[x],b.pos[x])-2||k>max(a.pos[x],b.pos[x])+2)continue;
            bool ok=true;
            for(int y:in[x])if(!(r>>(y-1)&1))ok=false;
            if(ok)cost[s]=min(cost[s],cost[r]+1LL*sum[r]*P[x]);
        }
    }
    return cost[all];
}
ll cycle(int start,int d){
    ll best=a.c;
    int len=d==1?n-start:start-1;
    for(int mask=1;mask<(1<<len);mask++) {
        Route c=a;
        int hole=start;
        for(int j=1;j<=len;j++)if(mask>>(j-1)&1){
            int k=start+d*j;
            c.a[hole]=a.a[k];hole=k;
        }
        c.a[hole]=a.a[start];c.count();
        if(legal(c))best=min(best,c.c);
    }
    return best;
}
void run(){
    for(int i=0;i<65536;i++)Fee::table[i]=-log((i+.5)/65536.);
    int exact=0,changed=0,paths=0,merges=0,ops=0;
    for(int i=0;i<1800;i++){
        build(3+next(11),next(5));
        ll target=reverseDP();
        Fee::fuse(a,b,1e9);
        if(target!=cheap.c){cerr<<"fuse mismatch "<<n<<" "<<i<<" "<<target<<" "<<cheap.c<<endl; abort();}
        exact++;changed+=cheap.c<a.c;
        if(n<=10)for(int l=1;l<=n;l++)for(int d:{-1,1}) {
            Fee::t=a;
            if(d>0)Fee::path<1>(l); else Fee::path<-1>(l);
            ll goal=cycle(l,d);
            if(Fee::t.c!=goal){cerr<<"cycle mismatch "<<n<<" "<<i<<" "<<l<<" "<<d<<" "<<goal<<" "<<Fee::t.c<<endl;abort();}
            paths++;
        }
    }
    cerr<<"fuse exact="<<exact<<" improved="<<changed<<" monotone cycles="<<paths<<" time="<<seconds()<<"\n";
    for(int i=0;i<125;i++){
        build(i%5?20+next(481):500,next(5));
        Fee::freeCount=0;
        for(int j=1;j<=n;j++)if(L[a.a[j]]<H[a.a[j]])Fee::slot[Fee::freeCount++]=j;
        Fee::t=a;
        if(Fee::freeCount>1)for(int j=0;j<2500;j++){Fee::step(5e9);ops++;}
        for(int j=0;j<200;j++){
            int l=1+next(n),r=1+next(n);
            if(l>r)swap(l,r);
            if(j%2)Fee::drag<1>(l,r-l+1,5e10);
            else Fee::drag<-1>(r,r-l+1,5e10);
            ops++;
        }
        Fee::t.count();assert(legal(Fee::t));
        for(int k=0;k<4;k++){Fee::merge4(1,n,k);merges++;}
        Fee::paths(1e9);
        Fee::t.count();assert(legal(Fee::t));
        Fee::fuse(a,Fee::t,1e9);
        Fee::fuse(a,b,1e9);
        assert(legal(cheap));
    }
    cerr<<"large random cases=125 steps="<<ops<<" merge4="<<merges<<" time="<<seconds()<<"\n";
}
}
int main(){test::run();}
