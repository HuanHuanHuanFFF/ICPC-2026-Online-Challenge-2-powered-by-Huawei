// AL262 namespace. Exact rank costs on the mobile pairs whose order is not certified.
namespace Affine {
using I=long long;
constexpr I INF=1LL<<60;
int id[N],slot[N],at[N],way[N],len,assign[N];
I h[N],U[N],D[N],L[N],R[N],cost[N][N];
bool valid(int i,int j){
    int x=id[i];
    return V[x].l<=slot[j] && slot[j]<=V[x].r;
}
bool field(){
    len=0;
    I o=0,p=0;
    for(int i=1;i<=n;i++){
        int x=cheap.a[i];
        if(V[x].l==V[x].r)p+=V[x].p;
    }
    for(int i=1;i<=n;i++){
        int x=cheap.a[i];
        if(V[x].l==V[x].r){o+=V[x].o;p-=V[x].p;continue;}
        id[++len]=x;slot[len]=i;L[len]=o;R[len]=p;h[len]=INF;
    }
    if(!len)return false;
    int q[N];
    for(int root=1;root<=len;root++)if(h[root]==INF){
        int b=0,t=0;
        q[t++]=root;h[root]=0;
        while(b<t){
            int i=q[b++],x=id[i];
            for(int j=1;j<=len;j++){
                int y=id[j];
                if(i==j||anc[x][y]||anc[y][x]||V[x].r<=V[y].l||V[y].r<=V[x].l)continue;
                I hj=h[i]-I(V[x].o)*V[y].p+I(V[y].o)*V[x].p;
                if(h[j]==INF)h[j]=hj,q[t++]=j;
                else if(h[j]!=hj)return false;
            }
        }
    }
    for(int i=1;i<=len;i++){
        int x=id[i];
        for(int j=1;j<=len;j++)cost[i][j]=(len-j)*h[i]+L[j]*V[x].p+R[j]*V[x].o;
    }
    return true;
}
bool solve(double end){
    if(!field())return false;
    fill_n(U,len+1,0);fill_n(D,len+1,0);fill_n(at,len+1,0);
    for(int i=1;i<=len;i++){
        I dist[N];fill_n(dist,len+1,INF);
        bool seen[N]={};
        at[0]=i;int j=0;
        do{
            int x=at[j],nxt=0;I delta=INF;
            seen[j]=true;
            for(int y=1;y<=len;y++)if(!seen[y]){
                if(valid(x,y)){
                    I c=cost[x][y]-U[x]-D[y];
                    if(c<dist[y])dist[y]=c,way[y]=j;
                }
                if(dist[y]<delta)delta=dist[y],nxt=y;
            }
            if(!nxt)return false;
            for(int y=0;y<=len;y++){
                if(seen[y])U[at[y]]+=delta,D[y]-=delta;
                else if(dist[y]<INF)dist[y]-=delta;
            }
            j=nxt;
        }while(at[j]);
        do{int x=way[j];at[j]=at[x];j=x;}while(j);
        if(cpu()>=end)return false;
    }
    Plan ans=cheap;
    int pos[N]={};
    for(int j=1;j<=len;j++)ans.a[slot[j]]=id[at[j]];
    for(int i=1;i<=n;i++)pos[ans.a[i]]=i;
    // A violating pair may be uncrossed for free on an optimal assignment face.
    int rank[N]={};for(int j=1;j<=len;j++)rank[id[j]]=j;
    int count=0;bool change;
    do {
        change=false;
        for(int i=1;i<=len;i++){
            int x=id[i];
            for(int y:V[x].suc)if(pos[x]>pos[y]){
                int j=rank[y];if(!j)return false;
                int a=int(lower_bound(slot+1,slot+len+1,pos[y])-slot);
                int b=int(lower_bound(slot+1,slot+len+1,pos[x])-slot);
                if(!valid(i,a)||!valid(j,b)||cost[i][a]+cost[j][b]!=cost[i][b]+cost[j][a])return false;
                swap(ans.a[pos[x]],ans.a[pos[y]]);swap(pos[x],pos[y]);swap(at[a],at[b]);
                change=true;
            }
        }
        if((++count&7)==0&&cpu()>=end)return false;
    }while(change);
    for(int i=1;i<=n;i++){
        int x=ans.a[i];
        if(pos[x]!=i||V[x].l>i||V[x].r<i)return false;
        for(int y:V[x].pre)if(pos[y]>=i)return false;
    }
    ans.assess();cur=ans;retain();return true;
}
}
