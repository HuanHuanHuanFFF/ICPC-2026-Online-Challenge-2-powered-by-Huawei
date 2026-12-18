// Weighted inverse-assignment experiment. Mode 0 reveals a certificate, mode 1
// receives only a sparse list of pins, never the withheld matching.
#include <algorithm>
#include <vector>
#include <cassert>
#include <cstdio>
#include <numeric>
#include <chrono>
#include <random>
#ifdef _WIN32
#include <io.h>
#include <fcntl.h>
#endif
using namespace std;
using L=long long;
constexpr int N=510;constexpr L NEG=-(1LL<<56);
int n,f[N],where0[N];
L score[N][N],delta[N][N],dist0[N][N],u[N],v[N];
L tick(){return chrono::duration_cast<chrono::nanoseconds>(chrono::steady_clock::now().time_since_epoch()).count();}
vector<int> match(const vector<pair<int,int>>& given){
    int p[N]={},way[N]={};L low[N];bool seen[N],a[N]={},b[N]={};
    fill(u,u+n+1,0);fill(v,v+n+1,0);
    vector<int> ans(n,-1);
    for(auto [x,y]:given){assert(!a[x]&&!b[y]);a[x]=b[y]=true;ans[x]=y;}
    for(int i=0;i<n;i++)if(!a[i]){
        p[n]=i;int j=n;
        fill(seen,seen+n+1,false);fill(low,low+n+1,-NEG);
        do{
            seen[j]=true;int x=p[j];L best=-NEG;int y=-1;
            for(int k=0;k<n;k++)if(!b[k]&&!seen[k]){
                if(score[x][k]>NEG){
                    L d=-score[x][k]-u[x]-v[k];
                    if(d<low[k])low[k]=d,way[k]=j;
                }
                if(low[k]<best)best=low[k],y=k;
            }
            assert(y!=-1);
            for(int k=0;k<=n;k++)if(seen[k])u[p[k]]+=best,v[k]-=best;
            else if(low[k]!=-NEG)low[k]-=best;
            j=y;
        }while(where0[j]);
        while(j!=n){int k=way[j];p[j]=p[k];where0[j]=1;j=k;}
    }
    for(int j=0;j<n;j++)if(!b[j])ans[p[j]]=j;
    fill(where0,where0+n,0);
    for(int i=0;i<n;i++){
        assert(ans[i]>=0&&score[i][ans[i]]>NEG);
        if(!a[i])for(int j=0;j<n;j++)if(!b[j]&&score[i][j]>NEG)assert(-score[i][j]>=u[i]+v[j]);
    }
    return ans;
}
struct Force {
    vector<int> keep,pin,order;
    vector<L> potential;
    void solve(){
        L to[N],from[N];keep.clear();pin.clear();
        for(int x:order){
            int l=int(keep.size());
            for(int t=0;t<l;t++)to[t]=delta[keep[t]][x],from[t]=delta[x][keep[t]];
            bool bad=false;
            // Maximum old path from x to each retained vertex.
            for(int i=0;i<l;i++)if(delta[x][keep[i]]>NEG)
                for(int j=0;j<l;j++)if(dist0[i][j]>NEG)
                    from[j]=max(from[j],delta[x][keep[i]]+dist0[i][j]);
            for(int i=0;i<l;i++)if(from[i]>NEG&&to[i]>NEG&&from[i]+to[i]>0){bad=true;break;}
            if(bad){pin.push_back(x);continue;}
            for(int j=0;j<l;j++)if(delta[keep[j]][x]>NEG)
                for(int i=0;i<l;i++)if(dist0[i][j]>NEG)
                    to[i]=max(to[i],dist0[i][j]+delta[keep[j]][x]);
            for(int i=0;i<l;i++){
                dist0[i][l]=to[i];dist0[l][i]=from[i];
                if(to[i]>NEG)for(int j=0;j<l;j++)if(from[j]>NEG)
                    dist0[i][j]=max(dist0[i][j],to[i]+from[j]);
            }
            dist0[l][l]=0;keep.push_back(x);
        }
        potential.assign(n,0);
        for(int j=0;j<int(keep.size());j++)
            for(int i=0;i<int(keep.size());i++)potential[keep[j]]=max(potential[keep[j]],dist0[i][j]);
        for(int x:keep)for(int y:keep)assert(potential[y]-potential[x]>=delta[x][y]);
    }
};
L fallback,firstpass;
int main(){
#ifdef _WIN32
    _setmode(_fileno(stdin),_O_BINARY);
#endif
    auto get=[](){int a;if(fread(&a,4,1,stdin)!=1)abort();return a;};
    int jobs=get();
    while(jobs--){
        n=get();int mode=get();assert(n>0&&n<N);
        for(int i=0;i<n;i++)if(fread(score[i],8,n,stdin)!=size_t(n))abort();
        if(mode==1){
            vector<pair<int,int>> fixed;
            int k=get();
            while(k--){int x=get(),y=get();fixed.push_back({x,y});}
            auto t=tick();auto decoded=match(fixed);
            printf("%lld",tick()-t);for(int x:decoded)printf(" %d",x);puts("");
            continue;
        }
        for(int i=0;i<n;i++){f[i]=get();assert(f[i]>=0&&f[i]<n&&score[i][f[i]]>NEG);}
        int rev[N];for(int i=0;i<n;i++)rev[f[i]]=i;
        auto start=tick();auto ans=match({});auto begin=tick();
        L err[N];int missed=0,degree[N]={};
        for(int i=0;i<n;i++){
            missed+=ans[i]!=f[i];err[i]=-score[i][f[i]]-u[i]-v[f[i]];
            for(int j=0;j<n;j++)delta[i][j]=(i==j||score[i][f[j]]==NEG)?NEG:
                (n+1)*(score[i][f[j]]-score[i][f[i]])+1;
        }
        vector<vector<int>> cert,cycles;
        bool seen[N]={};
        for(int i=0;i<n;i++)if(!seen[i]){
            vector<int> c;
            for(int t=i;!seen[t];t=rev[ans[t]])seen[t]=true,c.push_back(t);
            if(c.size()>=2)cycles.push_back(c);
        }
        bool used[N]={};
        for(int i=0;i<n;i++)for(int j=i+1;j<n;j++)if(delta[i][j]+delta[j][i]>0)degree[i]++,degree[j]++;
        vector<int> nodes(n);iota(nodes.begin(),nodes.end(),0);
        sort(nodes.begin(),nodes.end(),[&](int a,int b){return degree[a]<degree[b];});
        for(int i:nodes)if(!used[i])for(int j:nodes)if(i!=j&&!used[j]&&delta[i][j]+delta[j][i]>0){
            used[i]=used[j]=true;cert.push_back({i,j});break;
        }
        for(int i:nodes)if(!used[i]){
            for(int j=0;j<n&&!used[i];j++)if(!used[j]&&delta[i][j]>NEG)
                for(int k=0;k<n;k++)if(!used[k]&&delta[i][j]+delta[j][k]+delta[k][i]>0){
                    used[i]=used[j]=used[k]=true;cert.push_back({i,j,k});break;
                }
        }
        for(auto c:cycles)if(none_of(c.begin(),c.end(),[&](int t){return used[t];}))cert.push_back(c);
        if(cycles.size()>cert.size())cert=cycles;
        Force best;mt19937 rng(5229197);
        for(int step=0;step<4;step++){
            Force candidate;candidate.order=nodes;
            shuffle(candidate.order.begin(),candidate.order.end(),rng);
            stable_sort(candidate.order.begin(),candidate.order.end(),[&](int a,int b){
                if(step==0)return err[a]<err[b];
                if(step==1)return degree[a]<degree[b]||(degree[a]==degree[b]&&err[a]<err[b]);
                if(step==2)return degree[a]<degree[b];
                return (err[a]>0)<(err[b]>0);
            });
            candidate.solve();
            if(step==0||candidate.pin.size()<best.pin.size())best=move(candidate);
        }
        assert(best.pin.size()>=cert.size());auto finish=tick();
        printf("%d %d %d %lld %lld",missed,int(best.pin.size()),int(cert.size()),begin-start,finish-begin);
        for(int i:best.pin)printf(" %d",i);
        for(L x:best.potential)printf(" %lld",x);
        for(auto &c:cert){printf(" %d",int(c.size()));for(int x:c)printf(" %d",x);}
        puts("");
    }
}
