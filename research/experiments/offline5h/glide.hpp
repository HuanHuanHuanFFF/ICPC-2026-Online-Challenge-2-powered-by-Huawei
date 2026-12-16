// First-step ordered-subsequence proposal. Score with at most one discounted new weak arc.
namespace Glide {
int mode;
long long calls,paths,installed,accepts,records,span,invalid,feebad,changed0;
bool active;
struct Label{
    double value;
    int parent,kind,count;
};
struct Result {
    double value=-1.e90;
    int size=0,idx[96];
};
template<int D>void query(Repair &r,int maxLen,Result& best0){
    int s=D==1?r.pivot:r.pivot+1;
    if(s<1||s>n)return;
    int *p=cur.a,root=p[s];
    int len=min(maxLen,D==1?ri(root)-s:s-le(root));
    if(len<2)return;
    ++calls;
    Label dp[96][4];
    for(int i=0;i<=len;i++)for(auto &v:dp[i])v={-1.e90,-1,-1,0};
    dp[0][0]={0.,-1,-1,1};
    auto w=[](int a,int b){return D==1?W[a][b]:W[b][a];};
    double beta=mode==1?0.:r.beta;
    for(int j=1;j<=len;j++){
        int v=s+D*j,y=p[v];
        int limit=D==1?max(V[y].l,le(y)-1):min(V[y].r,ri(y)+1);
        int low=max(0,D*(limit-s));
        for(int i=low;i<j;i++){
            if(dp[i][0].value< -1.e80&&dp[i][2].value< -1.e80)continue;
            ++scanned;
            int u=s+D*i,x=p[u];
            bool adj=i+1==j;
            ll dc=ll(V[y].o-V[x].o)*(pp[n]-pp[u-(D<0)])+ll(V[y].p-V[x].p)*po[u-(D<0)];
            int tail=adj?0:w(y,p[u+D]);
            double base=(adj?0:tail-w(x,p[u+D]))-r.coeff*dc-w(p[u-D],x);
            Label* to=dp[j]+2*int(adj);
            for(int b:{0,2}){
                auto from=dp[i]+b;
                if(from[0].value< -1.e80)continue;
                int head=w(b?x:p[u-D],y);
                double z=base+head;
                double credit=beta*min(250000,max({0,-tail,b&&adj?0:-head}));
                if(from[0].value+z>to[0].value)to[0]={from[0].value+z,i,b,from[0].count+1};
                int k=from[1].value>from[0].value+credit;
                double q=z+(k?from[1].value:from[0].value+credit);
                if(q>to[1].value)to[1]={q,i,b+k,from[k].count+1};
            }
        }
        if(j<3)continue;
        ll dc=ll(V[root].o-V[y].o)*(pp[n]-pp[v-(D<0)])+ll(V[root].p-V[y].p)*po[v-(D<0)];
        int tail=w(root,p[v+D]);
        double base=tail-w(y,p[v+D])-r.coeff*dc-w(p[v-D],y);
        for(int b:{0,2})if(dp[j][b].value>-1.e80){
            auto from=dp[j]+b;
            int head=w(b?y:p[v-D],root);
            double credit=beta*min(250000,max({0,-tail,-head}));
            int k=from[1].value>from[0].value+credit;
            double z=base+head+(k?from[1].value:from[0].value+credit);
            if(from[k].count<3||from[k].count==j+1)continue;
            ++paths;
            if(z>best0.value){
                best0.size=0;best0.value=z;
                int at=j,h=b+k;
                while(at>=0){
                    best0.idx[best0.size++]=s+D*at;
                    Label a=dp[at][h];at=a.parent;h=a.kind;
                }
            }
        }
    }
}
bool fire(Repair &r,double progress,Ledger::Book &book,Pend::Hold &wait){
    active=false;
    if(!mode||progress>.76||pick(100)>=(mode==6?7:26))return false;
    Result res;
    int len=mode==6?86:mode==3?64:28;
    if(mode==4){query<1>(r,len,res);query<-1>(r,len,res);}
    else if(rng()&1)query<1>(r,len,res);else query<-1>(r,len,res);
    if(!res.size||res.value+(mode==5?.24*edgeScale:0.)+r.temp*jitter()<=r.highest)return false;
    Plan q=cur;
    for(int j=0;j<res.size;j++)q.a[res.idx[j]]=cur.a[res.idx[j?j-1:res.size-1]];
    int seen[N]={};
    for(int i=1;i<=n;i++){
        int x=q.a[i];
        if(seen[x]||V[x].l>i||V[x].r<i){++invalid;return false;}
        seen[x]=i;
        for(int y:V[x].pre)if(!seen[y]){++invalid;return false;}
    }
    q.assess();if(q.c>B){++feebad;return false;}
    int next[N],low=100000000,at=-1;
    for(int i=0;i<=n;i++)next[cur.a[i]]=cur.a[i+1];
    for(int i=0;i<=n;i++){
        int x=q.a[i],y=q.a[i+1];
        if(next[x]==y)continue;
        book.mark(W[x][next[x]],-Ledger::S);
        if(W[x][y]<low)low=W[x][y],at=i;
    }
    assert(at>=0&&book.used<=88);
    cur=q;reset();
    for(int i=0;i<=n;i++)oldW[q.a[i]]=W[q.a[i]][q.a[i+1]];
    for(int i=0;i<=n;i++){
        int x=q.a[i],y=q.a[i+1],v=oldW[x];if(i==at||next[x]==y||v>=-Pend::minimum*edgeScale)continue;
        int k=wait.count;
        if(k==3){if(oldW[wait.x[2]]<=v)continue;k--;}else wait.count++;
        while(k&&oldW[wait.x[k-1]]>v){wait.x[k]=wait.x[k-1];wait.y[k]=wait.y[k-1];--k;}
        wait.x[k]=x;wait.y[k]=y;
    }
    r.pivot=at;active=true;++installed;span+=res.size;
    return true;
}
}
