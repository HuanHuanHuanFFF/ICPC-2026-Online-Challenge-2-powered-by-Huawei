namespace Arms {
using namespace Schedule;
struct Edge {int to,rev,cap,c;};
vector<Edge> adj[3*N+6];
void add(int i,int j,int k,int v){
    adj[i].push_back({j,int(adj[j].size()),k,v});
    adj[j].push_back({i,int(adj[i].size()-1),0,-v});
}
int left[N],right[N],preset[N][N],value0;
int optimize(int width){
    // 3*i is the start of cell i. Left gates end there, right gates begin there.
    int t=3*(n+1),V=t+2;
    for(int i=0;i<V;i++)adj[i].clear();
    for(int i=1;i<=n;i++){
        add(3*i,3*(i+1),width-1,0);
        add(3*i-1,3*i,1,0);add(3*(i+1),3*(i+1)+1,1,0);
        for(int j=1;j<i;j++)if(preset[i][j]>0)add(3*j,3*i-1,1,-preset[i][j]);
        for(int j=i+1;j<=n;j++)if(preset[i][j]>0)add(3*(i+1)+1,3*(j+1),1,-preset[i][j]);
    }
    // Shortest augmenting paths with integer reduced prices.
    int p[3*N+6]={},d[3*N+6],from[3*N+6],which[3*N+6];
    constexpr int inf=1000000000;
    for(int i=0;i<V;i++)for(auto &e:adj[i])if(e.cap)p[e.to]=min(p[e.to],p[i]+e.c);
    int total=0;
    for(int r=1;r<width;r++){
        fill(d,d+V,inf);d[3]=0;
        using PII=pair<int,int>;priority_queue<PII,vector<PII>,greater<PII>> todo;todo.push({0,3});
        while(!todo.empty()){
            auto [cost,x]=todo.top();todo.pop();if(d[x]!=cost)continue;
            for(int j=0;j<int(adj[x].size());j++){
                auto&e=adj[x][j];if(!e.cap)continue;
                int c=e.c+p[x]-p[e.to];assert(c>=0);
                if(cost+c<d[e.to]){
                    from[e.to]=x;which[e.to]=j;d[e.to]=cost+c;todo.push({cost+c,e.to});
                }
            }
        }
        assert(d[t]<inf);
        for(int i=0;i<V;i++)if(d[i]<inf)p[i]+=d[i];
        if(p[t]>=p[3])break;
        total+=p[3]-p[t];
        for(int x=t;x!=3;x=from[x]){
            auto&e=adj[from[x]][which[x]];e.cap--;adj[x][e.rev].cap++;
        }
    }
    for(int i=1;i<=n;i++)left[i]=right[i]=i;
    int proof=0;
    for(int x=3;x<V;x++)for(auto e:adj[x])if(e.c<0&&!e.cap){
        if(e.to%3==2)left[(e.to+1)/3]=x/3;
        else right[(x-1)/3-1]=e.to/3-1;
        proof-=e.c;
    }
    assert(total==proof);
    return total;
}
Metric alignment(const int *root){
    int k=0;
    for(int t=1;t<=n;t++){
        for(int i=1;i<=n;i++)if(left[i]==t)event[++k]=root[i];
        for(int i=1;i<=n;i++)if(right[i]==t)event[++k]=root[i];
    }
    assert(k==n*2);
    for(int i=1;i<=n;i++)opened[i]=0;
    int done=0,w=0,peak=0;U z=0,v=0;
    for(int k=1;k<=2*n;k++){
        int x=event[k];
        if(!opened[x]){opened[x]=k;w++;peak=max(peak,w);}
        else{node[++done]=x;closed[x]=done;sweep[done]=k;
            v=min(CAP,v+bill(w,false));z=min(CAP,z+bill(w,true));w--;}
    }
    assert(!w&&done==n);
    return {min(CAP,v+1),z,peak};
}
}
