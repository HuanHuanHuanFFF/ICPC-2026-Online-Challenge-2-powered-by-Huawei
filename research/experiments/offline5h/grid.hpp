// Two designated tasks. All ranks below count movable slots, never physical time.
namespace Twin {
const I Forbid=1000000000000000LL;
int z[2],row[N],prev[N];
I table[4][N][N],pref[4][N],zero;
struct Path{
    int order,l,r;
    I fixed,low=-INF;
    bool seen=false;
    int state(int k)const{return k<=l?0:k<=r?1<<order:3;}
};
vector<Path> paths;
bool removePair(){
    prepare();
    vector<int> start;
    if(num<3||field(0,start))return false;
    int b[N],s=num;
    copy_n(all,s+1,b);
    for(int x:start){
        num=0;
        for(int i=1;i<=s;i++)if(b[i]!=x)all[++num]=b[i];
        vector<int> other;
        if(field(0,other))continue;
        for(int y:other)if(field(y,other)){
            num=s;copy_n(b,s+1,all);
            z[0]=x;z[1]=y;
            return true;
        }
    }
    return false;
}
I mark(int x,int j){
    return L[j]*V[x].p+R[j]*V[x].o;
}
bool fits(int x,int j){return V[x].l<=slot[j]&&slot[j]<=V[x].r;}
int setup(){
    for(int i=1;i<=m;i++)row[id[i]]=i;
    for(int S=0;S<4;S++)for(int k=1;k<=m;k++){
        int j=k+__builtin_popcount(unsigned(S));
        I l=L[j],r=R[j];
        for(int t=0;t<2;t++)if(S>>t&1)l+=V[z[t]].o;else r+=V[z[t]].p;
        for(int i=1;i<=m;i++){
            int x=id[i];bool ok=fits(x,j);
            for(int t=0;t<2;t++)if((S>>t&1)?pre[z[t]][x]:pre[x][z[t]])ok=false;
            table[S][k][i]=ok?(m-k)*h[x]+l*V[x].p+r*V[x].o:Forbid;
        }
    }
    int root=-1;
    for(int d=0;d<2;d++){
        int x=z[d],y=z[1-d];
        if(pre[x][y])continue;
        for(int a=0;a<=m;a++)if(fits(x,a+1))for(int b=a;b<=m;b++)if(fits(y,b+2)){
            I f=mark(x,a+1)+mark(y,b+2)+I(V[x].o)*V[y].p;
            if(all[a+1]==x&&all[b+2]==y)root=int(paths.size());
            paths.push_back({d,a,b,f});
        }
    }
    assert(root>=0);
    auto &p=paths[root];zero=cheap.c-p.fixed;
    for(int k=1;k<=m;k++){
        int s=p.state(k),i=row[all[k+__builtin_popcount(unsigned(s))]];
        I val=table[s][k][i];
        assert(i&&val!=Forbid);
        zero-=val;
    }
    fill_n(prev,m+1,-1);
    return root;
}
int updates=0;
void match(const Path& p){
    int removed[N],cnt=0;
    I delta=v[1];
    for(int k=1;k<=m;k++)u[k]+=delta,v[k]-=delta;
    for(int k=1;k<=m;k++){
        int s=p.state(k);if(prev[k]==s)continue;
        ++updates;prev[k]=s;
        removed[cnt++]=at[k]?at[k]:k;at[k]=0;v[k]=INF;
        for(int i=1;i<=m;i++){
            a[i][k]=table[s][k][i];
            v[k]=min(v[k],a[i][k]-u[i]);
        }
    }
    for(int j=0;j<cnt;j++)augment(removed[j]);
}
I candidate(const Path &p){
    Plan out=cheap;
    out.a[slot[p.l+1]]=z[p.order];
    out.a[slot[p.r+2]]=z[1-p.order];
    I total=zero+p.fixed;bool valid=true;
    for(int k=1;k<=m;k++){
        total+=a[at[k]][k];valid&=a[at[k]][k]!=Forbid;
        out.a[slot[k+__builtin_popcount(unsigned(p.state(k)))]]=id[at[k]];
    }
    if(!valid)return total;
    bool placed[N]={};
    for(int k=1;k<=n;k++){
        int x=out.a[k];
        if(placed[x]||k<V[x].l||k>V[x].r)return total;
        for(int y:V[x].pre)if(!placed[y])return total;
        placed[x]=true;
    }
    out.assess();assert(out.c==total);
    if(out.c<cheap.c){cur=out;retain();}
    return total;
}
int update(Path& p,I solved){
    I base=zero;
    for(int i=1;i<=m;i++)base+=u[i];
    for(int s=0;s<4;s++)for(int k=1;k<=m;k++){
        I b=INF;for(int i=1;i<=m;i++)b=min(b,table[s][k][i]-u[i]);
        pref[s][k]=pref[s][k-1]+b;
    }
    int best=-1;
    for(int r=0;r<int(paths.size());r++){
        auto &q=paths[r];int s=1<<q.order;
        I b=base+q.fixed+pref[0][q.l]+(pref[s][q.r]-pref[s][q.l])+(pref[3][m]-pref[3][q.r]);
        if(&q==&p)assert(b==solved&&q.low<=b);
        q.low=max(b,q.low);
        if(!q.seen&&q.low<cheap.c&&(best<0||q.low<paths[best].low))best=r;
    }
    return best;
}
void run(double end){
    if(!removePair()){puts("refuse");return;}
    int now=setup(),rounds=0;
    printf("%d %d %d %lld %d\n",z[0],z[1],m,zero,int(paths.size()));
    for(int i=1;i<=m;i++)printf("%d %lld\n",id[i],h[id[i]]);
    while(now>=0&&rounds<2000){
        auto &p=paths[now];p.seen=true;match(p);
        I f=candidate(p);
        ++rounds;
        printf("%d %d %d %lld",p.order,p.l,p.r,f);
        for(int i=1;i<=m;i++)printf(" %lld",u[i]);
        puts("");
        now=update(p,f);
        if(cpu()>=end)break;
    }
    I lb=cheap.c;int missing=0;
    for(auto &q:paths)lb=min(lb,q.low),missing+=q.low<cheap.c;
    printf("END %d %d %lld %lld %d %.6f\n",rounds,updates,lb,cheap.c,missing,cpu());
    for(int i=1;i<=n;i++)printf("%d%c",cheap.a[i],i==n?'\n':' ');
}
}
