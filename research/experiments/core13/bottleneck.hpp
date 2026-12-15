// Find paths on a sparse, disconnected top band of arc utilities.
// At each prefix the incoming choices for every unvisited task are the
// present tail plus unused tails. Dually, unused heads give outgoing choices.
namespace bottleneck {
vector<int> go[N],back[N];
int incoming[N],outgoing[N],deg[N],used[N],endings;
int tries,solutions,forced,jump,lastChoice;
double deadline,gap;
bool expired;
Route build;
inline double utility(int x,int y){
    return edge[x][y].gain/double(max(1,best.quality))-2.e-6*edge[x][y].risk;
}
void walk(int i,int p){
    if(++tries%256==0&&elapsed()>=deadline){expired=true;return;}
    if(i>n){
        build.measure();
        ++solutions;lastChoice=tries;
        record(build);
        return;
    }
    int chosen=0;
    for(int y:go[p]){
        if(!used[y]&&incoming[y]==1){
            if(chosen)return;
            chosen=y;
        }
    }
    if(chosen)++forced;
    for(int y:go[p])--incoming[y];
    for(int x:go[p]){
        if((chosen&&chosen!=x)||used[x]||deg[x]||lo[x]>i||hi[x]<i)continue;
        build.a[i]=x;
        used[x]=1;
        if(!outgoing[p]&&p)--endings;
        for(int z:succ[x])--deg[z];
        for(int u:back[x])if(--outgoing[u]==0&&(!used[u]||u==x))++endings;
        if(endings<=1&&(outgoing[x]||i==n))walk(i+1,x);
        for(int u:back[x])if(outgoing[u]++==0&&(!used[u]||u==x))--endings;
        for(int z:succ[x])++deg[z];
        if(!outgoing[p]&&p)++endings;
        used[x]=0;
        if(expired||solutions>=8)break;
    }
    for(int y:go[p])++incoming[y];
}
void run(double until,int mode){
    expired=false;deadline=until;
    tries=solutions=forced=endings=lastChoice=0;gap=-1;jump=0;
    vector<double> candidates;
    for(int i=0;i<=n;++i){
        go[i].clear();back[i].clear();
        deg[i]=pred[i].size();
        for(int j:goodNext[i])candidates.push_back(utility(i,j));
    }
    int full=candidates.size(),cap=min(full,24*n);
    if(cap<n)return;
    if(cap<full)nth_element(candidates.begin(),candidates.begin()+cap,candidates.end(),greater<>());
    sort(candidates.begin(),candidates.begin()+cap,greater<>());
    gap=-1;
    for(int i=n-1;i<cap;++i){
        double loss=(candidates[i-1]-candidates[i])/edgeScale;
        if(loss>gap)gap=loss,jump=i;
    }
    if(gap<.18&&mode<2)return;
    if(mode>=2)jump=min(cap-1,n*(mode==2?4:mode==3?8:15));
    double cutoff=(candidates[jump-1]+candidates[jump])*.5;
    for(int x=1;x<=n;++x){
        if(lo[x]==1)go[0].push_back(x);
        for(int y:goodNext[x])if(utility(x,y)>=cutoff)go[x].push_back(y),back[y].push_back(x);
    }
    for(int x=1;x<=n;++x){
        outgoing[x]=go[x].size();endings+=!outgoing[x];
        incoming[x]=back[x].size()+(lo[x]==1);
        if(!incoming[x])return;
    }
    if(endings>1)return;
    for(int x=0;x<=n;++x)sort(go[x].begin(),go[x].end(),[&](int a,int b){
        return mode==1?pair(hi[a],incoming[a])<pair(hi[b],incoming[b]):
                       pair(incoming[a],hi[a])<pair(incoming[b],hi[b]);
    });
    if(mode>=0)walk(1,0);
}
}
