// Inside Sweep, only for a full affine field. No exceptional slot.
namespace RankCut {
int row[N],nodes,dive,ways,leaves;
I zero,goal,first;
bool timeout;
double end;
bool check(const Plan& p){
    bool seen[N]={};
    for(int j=1;j<=n;j++){
        int x=p.a[j];if(x<1||x>n||seen[x]||j<V[x].l||j>V[x].r)return false;
        for(int y:V[x].pre)if(!seen[y])return false;
        seen[x]=true;
    }
    return true;
}
struct State {
    int l[N],r[N],col[N],pos[N];
    I U[N],V0[N];
    bool advance(int i){
        I d[N];fill_n(d,m+1,INF);bool seen[N]={};
        int j=0;col[0]=i;
        do{
            int x=col[j],next=0;I delta=INF;seen[j]=true;
            for(int y=1;y<=m;y++)if(!seen[y]){
                if(l[x]<=y&&y<=r[x]){
                    I val=a[x][y]-U[x]-V0[y];
                    if(val<d[y])d[y]=val,way[y]=j;
                }
                if(d[y]<delta||(d[y]==delta&&!col[y]))delta=d[y],next=y;
            }
            if(delta==INF)return false;
            U[i]+=delta;
            for(int y=1;y<=m;y++){
                if(seen[y])U[col[y]]+=delta,V0[y]-=delta;
                else if(d[y]<INF)d[y]-=delta;
            }
            j=next;
        }while(col[j]);
        do{int k=way[j];col[j]=col[k];pos[col[j]]=j;j=k;}while(j);
        return true;
    }
    bool refresh(int x,int y){
        int rem[2],s=0;
        for(int i:{x,y})if(l[i]>r[i])return false;
        else if(pos[i]<l[i]||pos[i]>r[i]){rem[s++]=i;col[pos[i]]=0;}
        for(int k=0;k<s;k++)if(!advance(rem[k]))return false;
        return true;
    }
    void penalties(int x,I *d)const{
        // Column j -> k corresponds to moving its matched row to k.
        // Reverse distances into x's old column, plus the cost of the first edge.
        fill_n(d,m+1,INF);d[pos[x]]=0;
        bool done[N]={};
        for(;;){
            int j=0;
            for(int k=1;k<=m;k++)if(!done[k]&&d[k]<d[j])j=k;
            if(!j)break;
            done[j]=true;
            for(int k=1;k<=m;k++)if(!done[k]){
                int i=col[k];
                if(l[i]<=j&&j<=r[i])d[k]=min(d[k],d[j]+a[i][j]-U[i]-V0[j]);
            }
        }
        for(int k=1;k<=m;k++)if(k<l[x]||r[x]<k)d[k]=INF;
        else if(d[k]<INF)d[k]+=a[x][k]-U[x]-V0[k];
    }
    void search(int depth);
};
void State::search(int depth){
    if(timeout||cheap.c<=goal)return;
    if(depth>128||cpu()>=end){timeout=true;return;}
    dive=max(dive,depth);++nodes;
    I low=zero;
    for(int k=1;k<=m;k++)low+=a[col[k]][k];
    if(depth==0)first=low;
    if(low>=cheap.c)return;
    int x=0,y=0,gap=0;
    for(int i=1;i<=m;i++)for(int task:V[id[i]].suc){
        int z=row[task];
        if(z&&pos[i]-pos[z]>gap)gap=pos[i]-pos[z],x=i,y=z;
    }
    if(!x){
        Plan q=cheap;
        for(int j=1;j<=m;j++)q.a[slot[j]]=id[col[j]];
        q.assess();++leaves;
        if(q.c==low&&check(q)){cur=q;retain();}
        else timeout=true;
        return;
    }
    I p[N+1],q[N+1];
    penalties(x,p);penalties(y,q);q[m+1]=INF;
    for(int j=2;j<=m;j++)p[j]=min(p[j],p[j-1]);
    for(int j=m-1;j>=1;j--)q[j]=min(q[j],q[j+1]);
    int t=-1;I lb=-1;
    for(int j=pos[y];j<=pos[x];j++){
        I v0=min(p[j-1],q[j+1]);
        if(v0>lb||(v0==lb&&abs(2*j-pos[x]-pos[y])<abs(2*t-pos[x]-pos[y])))lb=v0,t=j;
    }
    if(low+lb>=cheap.c)return;
    bool firstRight=q[t+1]<p[t-1];
    for(int pass=0;pass<2;pass++){
        bool right=firstRight^pass;
        if(low+(right?q[t+1]:p[t-1])>=cheap.c)continue;
        auto child=make_unique<State>(*this);
        if(right){
            child->l[x]=max(l[x],t);child->l[y]=max(l[y],t+1);
        }else child->r[x]=min(r[x],t-1);
        ++ways;
        if(child->refresh(x,y))child->search(depth+1);
        if(timeout||cheap.c<=goal)return;
    }
}
void run(double stop,I cutoff){
    end=stop;goal=cutoff;
    auto z=make_unique<State>();
    for(int j=1;j<=m;j++){z->col[j]=at[j];z->pos[at[j]]=j;row[id[j]]=j;}
    zero=cheap.c;
    for(int i=1;i<=m;i++){
        z->U[i]=u[i];z->V0[i]=v[i];
        int x=id[i];
        z->l[i]=int(lower_bound(slot+1,slot+m+1,V[x].l)-slot);
        z->r[i]=int(upper_bound(slot+1,slot+m+1,V[x].r)-slot)-1;
        zero-=a[row[cheap.a[slot[i]]]][i];
    }
    z->search(0);
}
}
