// Fail-first propagation on paths instead of prefixes. A block carries
// position bounds, every outside ancestor, and every outside descendant.
namespace weld {
using namespace bottleneck;
struct Block{
    int size,tail,l,r;
    bitset<N> here,pre,post;
    bool fits(const Block &b)const{
        return l+size<=b.r&&b.l<=r+size&&!(pre&b.here).any()&&!(post&b.pre).any();
    }
    bool add(const Block &b){
        l=max(l,b.l-size);
        r=min(r,b.r-size);
        size+=b.size;tail=b.tail;
        here|=b.here;
        pre=(pre|b.pre)&~here;
        post=(post|b.post)&~here;
        l=max(l,1+int(pre.count()));r=min(r,n+1-size-int(post.count()));
        return !(post&pre).any()&&l<=r;
    }
} parts[N];
struct Choice{int u,v;double key;};
int nextId[N],ins[N],outs[N],head,last,depthReached,scheme;
vector<Choice> opts[N+2];
int parentOfTail[N];
void dfs(int depth){
    if(++tries%4==0&&elapsed()>=deadline){expired=true;return;}
    depthReached=max(depth,depthReached);
    if(depth==n+1){
        int k=0;
        for(int p=head;p;p=nextId[p])build.a[++k]=p;
        if(k!=n)abort();
        build.measure();
        if(!rescue13::valid(build)||build.cost>budget)return;
        ++solutions;lastChoice=tries;
        record(build);
        return;
    }
    fill_n(ins,n+1,0);fill_n(outs,n+1,0);
    auto pass=[&](int u,auto &&accept){
        if(!u){
            if(!head)for(int v:go[0])if(parts[v].size&&parts[v].l==1)
                accept(0,v);
            return;
        }
        auto &a=parts[u];
        if(!a.size||u==last)return;
        if(!last&&a.r+a.size==n+1)accept(u,0);
        for(int v:go[a.tail]){
            if(!parts[v].size||u==v||v==head)continue;
            if(a.fits(parts[v]))accept(u,v);
        }
    };
    for(int u=0;u<=n;++u)pass(u,[](int x,int y){++outs[x];++ins[y];});
    int fewest=N,row=-1,col=-1;
    double top=0;
    for(int x=0;x<=n;++x){
        if(x&&!parts[x].size)continue;
        for(int side=0;side<2;++side){
            if(side?(x?x==head:last>0):(x?x==last:head>0))continue;
            int degree=side?ins[x]:outs[x];
            double merit=x?(parts[x].size+.001*(n+parts[x].l-parts[x].r)):0;
            if(degree<fewest||(degree==fewest&&merit>top)){
                fewest=degree;col=side?x:-1;row=side?-1:x;top=merit;
            }
        }
    }
    if(fewest<=0||fewest==N)return;
    auto &options=opts[depth];options.clear();
    auto push=[&](int u,int v){
        if(u!=row&&v!=col)return;
        auto &a=parts[u],&b=parts[v];
        double delta=u&&v?abs(a.l+a.r+2*a.size-b.l-b.r):0.;
        double k=-(row>=0?ins[v]:outs[u])-.0002*delta;
        if(scheme==2)k=-delta;
        if(scheme==3)k+=.5*globalSearch::gumbel[rnd(16384)];
        options.push_back({u,v,k});
    };
    if(row>=0)pass(row,push);
    else for(int i=0;i<=n;++i)pass(i,push);
    if(fewest==1)++forced;
    else sort(options.begin(),options.end(),[](auto &a,auto &b){return a.key>b.key;});
    for(auto [u,v,k]:options){
        int oldHead=head,oldLast=last;
        if(!u){
            int r=parts[v].r;
            head=v;parts[v].r=1;
            dfs(depth+1);
            parts[v].r=r;
        }else if(!v){
            int l=parts[u].l;
            last=u;parts[u].l=n+1-parts[u].size;
            dfs(depth+1);
            parts[u].l=l;
        }else{
            auto a=parts[u];int sz=parts[v].size;
            if(parts[u].add(parts[v])){
                nextId[a.tail]=v;
                parts[v].size=0;
                if(last==v)last=u;
                dfs(depth+1);
                nextId[a.tail]=0;
                parts[v].size=sz;
            }
            parts[u]=a;
        }
        head=oldHead;last=oldLast;
        if(expired||solutions>=4)break;
    }
}
void solve(double until,int mode){
    // Use only the top-band construction, without the prefix search.
    bottleneck::run(until,-1);
    head=last=depthReached=0;scheme=mode;
    if(gap<.18)return;
    for(int x=1;x<=n;++x){
        nextId[x]=0;
        parts[x]={1,x,lo[x],hi[x],{},before[x],after[x]};
        parts[x].here.set(x);
    }
    dfs(0);
}
}
