#define main contest_entry
#include "../../../solvers/CF2291A-Direct-Chains-Astra-V30.cpp"
#undef main

int main() {
    mt19937 g(6873012);
    int passes=0;
    long long checked=0,states=0;
    double maxDiff=0,maxCache=0;
    for(int test=0;test<80;test++) {
        n=5+g()%5; B=1000000000LL;
        using namespace interleave;
        for(int i=0;i<maxChains;i++) chains[i].clear();
        k=2+g()%3;
        for(int i=1;i<=n;i++) {
            id[i]=i<=k?i-1:g()%k;
            chains[id[i]].push_back(i);
            before[i].reset(); after[i].reset();
            O[i]=g()%50001; P[i]=1+g()%10000;
        }
        for(int i=1;i<=n;i++) for(int j=i+1;j<=n;j++) {
            if(id[i]==id[j] || g()%11==0) {
                before[j]|=before[i]; before[j].set(i);
            }
        }
        for(int i=1;i<=n;i++) for(int j=1;j<=n;j++) if(before[j][i]) after[i].set(j);
        coupled=true;
        for(bool rev:{false,true}) {
            double scale=950,rate=.93;
            memset(fee,0,sizeof(fee));
            pricePairs(scale,2.3,8,rev,rate);
            double ref=1e100;
            int head[maxChains]{};
            for(int i=0;i<k;i++) head[i]=chains[i][0];
            auto dfs=[&](auto&& self,int depth,bitset<N> used,double val,ll cost,ll acc)->void {
                ++states;
                if(depth==n) {
                    double d=val+cost*(rate*scale/B);
                    if(ref>1e90) ref=d;
                    maxDiff=max(maxDiff,abs(d-ref));
                    assert(abs(d-ref)<.01);
                    ++checked;
                    return;
                }
                for(int c=0;c<k;c++) if(int x=head[c]) {
                    const auto &need=rev?after[x]:before[x];
                    bool blocked=false;
                    for(int j=0;j<k;j++) blocked|=need[head[j]];
                    assert(blocked==bool((need&~used).any()));
                    if(blocked) continue;
                    double price=0;
                    for(int j=0;j<k;j++) {
                        int y=head[j];
                        price+=fee[x][y];
                        maxCache=max(maxCache,abs(double(fee[y][x])+delta[x][y]-fee[y][succ[x]]));
                    }
                    used[x]=true; head[c]=succ[x];
                    self(self,depth+1,used,val-price+entropy[x],cost+acc*(rev?O[x]:P[x]),acc+(rev?P[x]:O[x]));
                    used[x]=false; head[c]=x;
                }
            };
            dfs(dfs,0,{},0,0,0); ++passes;
        }
    }
    cout<<"passes="<<passes<<" prefixes="<<states<<" paths="<<checked<<" variation="<<maxDiff<<" cache="<<maxCache<<"\n";
}
