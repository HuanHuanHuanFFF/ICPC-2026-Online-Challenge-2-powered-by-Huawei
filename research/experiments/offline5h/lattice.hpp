// Inside namespace Sweep. Offline certification, at most six marked exceptions.
namespace Lattice {
constexpr int CAP=128,K=6;
constexpr I F=1000000000000000LL,Never=4LL<<60;
int z[K],rank0[N],r,full,nstate,tries,ncut;
int width;
int original[N],index[N],marker[N],mode[N],old[N];
I constant,pr[N][CAP],bound=-Never,nodes,tests,pieces;
double stop;bool halted=false;
struct Node {
    int n,to[K],item[K];I cost[K];
    void add(int dest,int i,I c){to[n]=dest;item[n]=i;cost[n++]=c;}
};
vector<Node> graph;
vector<I> weight,w[CAP],tail[CAP];
inline I* column(int k){return weight.data()+size_t(k)*width;}
bool find(int depth,int limit){
    vector<int> fail;++tries;
    if(field(0,fail)){r=depth;return true;}
    if(depth==limit||cpu()>=stop)return false;
    for(int x:fail){
        int k=1;while(all[k]!=x)k++;
        swap(all[k],all[num]);--num;
        bool ok=find(depth+1,limit);
        ++num;swap(all[k],all[num]);
        if(ok){z[depth]=x;return true;}
        if(cpu()>=stop)return false;
    }
    return false;
}
void setup(){
    full=(1<<r)-1;width=m+1;nstate=(full+1)*width;
    graph.resize(nstate);weight.assign(size_t(nstate)*width,F);
    for(int i=1;i<=m;i++)index[id[i]]=i;
    for(int t=0;t<r;t++)marker[z[t]]=1<<t;
    for(int s=0;s<=full;s++){
        I prefix=0,suffix=0;
        for(int d=0;d<r;d++)if(s>>d&1)prefix+=V[z[d]].o;else suffix+=V[z[d]].p;
        for(int k=0;k<=m;k++){
            int q=s*width+k,j=__builtin_popcount(unsigned(s))+k+1;
            if(j>num)continue;
            for(int d=0;d<r;d++)if(!(s>>d&1)){
                int x=z[d];bool ok=V[x].l<=slot[j]&&slot[j]<=V[x].r;
                for(int i=0;i<r&&ok;i++)if(!(s>>i&1)&&pre[x][z[i]])ok=false;
                if(ok)graph[q].add(q+width*(1<<d),d,(L[j]+prefix)*V[x].p+R[j]*V[x].o);
            }
            if(k==m)continue;
            I *a=column(q);
            for(int i=1;i<=m;i++){
                int x=id[i];
                bool ok=V[x].l<=slot[j]&&slot[j]<=V[x].r;
                for(int d=0;d<r&&ok;d++)if((s>>d&1)?pre[z[d]][x]:pre[x][z[d]])ok=false;
                if(ok)a[i]=(m-k-1)*h[x]+(L[j]+prefix)*V[x].p+(R[j]+suffix)*V[x].o;
            }
        }
    }
    constant=cheap.c;
    int q=0;
    for(int j=1;j<=num;j++){
        int x=all[j];
        if(!marker[x]){
            I c=column(q)[index[x]];assert(c!=F);
            constant-=c;original[j]=-1;q++;
        }else{
            int d=__builtin_ctz(unsigned(marker[x]));original[j]=d;
            Node& t=graph[q];int u=0;while(u<t.n&&t.item[u]!=d)u++;
            assert(u<t.n);constant-=t.cost[u];q=t.to[u];
        }
    }
    assert(q==nstate-1);fill_n(old,m+1,-1);
}
void gauge(){I d=v[1];for(int j=1;j<=m;j++)v[j]-=d,u[j]+=d;}
I solve(){
    int q=0,k=0;I total=constant;
    for(int j=1;j<=num;j++){
        int d=original[j];
        if(d<0){mode[++k]=q++;continue;}
        auto &g=graph[q];int i=0;while(i<g.n&&g.item[i]!=d)++i;
        assert(i<g.n);total+=g.cost[i];q=g.to[i];
    }
    assert(q==nstate-1&&k==m);
    int del[N],changed=0;
    for(int j=1;j<=m;j++)if(old[j]!=mode[j]){
        old[j]=mode[j];I *b=column(mode[j]);v[j]=Never;
        del[changed++]=at[j]?at[j]:j;at[j]=0;
        for(int i=1;i<=m;i++)a[i][j]=b[i],v[j]=min(v[j],b[i]-u[i]);
    }
    pieces+=changed;
    for(int i=0;i<changed;i++)augment(del[i]);
    gauge();
    Plan plan=cheap;k=0;
    for(int j=1;j<=num;j++){
        if(original[j]>=0)plan.a[slot[j]]=z[original[j]];
        else{
            k++;plan.a[slot[j]]=id[at[k]];total+=a[at[k]][k];
        }
    }
    bool seen[N]={},ok=true;
    for(int j=1;j<=n;j++){
        int x=plan.a[j];
        ok&=!seen[x]&&V[x].l<=j&&j<=V[x].r;
        for(int y:V[x].pre)ok&=seen[y];
        seen[x]=true;
    }
    if(ok){
        plan.assess();assert(plan.c==total);
        if(plan.c<cheap.c){cur=plan;retain();}
    }else if(total<cheap.c)halted=true;
    return total;
}
void cut(I checked){
    int d=ncut++;
    w[d].resize(nstate);tail[d].assign(nstate,Never);tail[d].back()=0;
    pr[0][d]=constant;
    for(int i=1;i<=m;i++)pr[0][d]+=u[i];
    for(int q=nstate-2;q>=0;q--){
        I best=Never;
        if(q%width!=m){
            I* b=column(q);I t=Never;
            for(int i=1;i<=m;i++)t=min(t,b[i]-u[i]);
            w[d][q]=t;
            if(tail[d][q+1]<Never)best=t+tail[d][q+1];
        }
        Node &g=graph[q];
        for(int j=0;j<g.n;j++)best=min(best,g.cost[j]+tail[d][g.to[j]]);
        tail[d][q]=best;
    }
    I sum=pr[0][d];int q=0;
    for(int j=1;j<=num;j++){
        if(original[j]<0)sum+=w[d][q++];
        else{
            auto &g=graph[q];int i=0;while(g.item[i]!=original[j])++i;
            sum+=g.cost[i];q=g.to[i];
        }
    }
    assert(sum==checked);
    bound=max(bound,pr[0][d]+tail[d][0]);assert(bound<=cheap.c);
    printf("V %lld %lld",checked,pr[0][d]+tail[d][0]);
    for(int i=1;i<=m;i++)printf(" %lld",u[i]);puts("");
}
bool uncovered(int q,int step){
    if((++nodes&1023)==0&&(cpu()>=stop||nodes>5000000)){halted=true;return false;}
    if(q==nstate-1)return true;
    auto &g=graph[q];
    struct Child{I val;int k,next;};
    Child opts[K+1];int k0=0;
    for(int i=(q%width<m?-1:0);i<g.n;i++){
        int to=i<0?q+1:g.to[i];
        if(tail[0][to]==Never)continue;
        I mx=-Never;
        for(int d=ncut-1;d>=0;d--){
            ++tests;
            I z=pr[step][d]+(i<0?w[d][q]:g.cost[i])+tail[d][to];
            mx=max(mx,z);
            if(mx>=cheap.c)break;
        }
        if(mx>=cheap.c)continue;
        int pos=k0++;
        while(pos&&mx<opts[pos-1].val)opts[pos]=opts[pos-1],--pos;
        opts[pos]={mx,i,to};
    }
    for(int j=0;j<k0;j++){
        int i=opts[j].k;original[step+1]=i<0?-1:g.item[i];
        for(int d=0;d<ncut;d++)pr[step+1][d]=pr[step][d]+(i<0?w[d][q]:g.cost[i]);
        if(uncovered(opts[j].next,step+1))return true;
        if(halted)return false;
    }
    return false;
}
void run(int depth,double sec){
    prepare();stop=cpu()+sec;
    bool ok=false;
    for(int i=0;i<=depth&&!ok;i++)ok=find(0,i);
    if(!ok||!r||!m){puts("skip");return;}
    setup();
    printf("CORE %d %d %lld %d",m,r,constant,tries);
    for(int i=0;i<r;i++)printf(" %d",z[i]);puts("");
    for(int i=1;i<=m;i++)printf("%d %lld\n",id[i],h[id[i]]);
    bool complete=false;
    for(;;){
        I val=solve();cut(val);
        if(bound==cheap.c){complete=true;break;}
        if(halted||cpu()>=stop||ncut>=CAP)break;
        if(!uncovered(0,0)){complete=!halted;break;}
    }
    printf("END %d %lld %lld %lld %lld %lld %d %.6f\n",ncut,pieces,nodes,tests,bound,cheap.c,int(complete),cpu());
    for(int i=1;i<=n;i++)printf("%d%c",cheap.a[i],i==n?'\n':' ');
}
}
