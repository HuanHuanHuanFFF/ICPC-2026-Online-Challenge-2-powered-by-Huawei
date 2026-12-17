// T102. Exact quotas on old tails, old heads and the multiset of bucket pairs.
// Only the forced deletions and the integer agreement certificate are exact.
namespace Traffic{
using namespace Junction;
struct Entry{
    int x,y,q;
    L gain;
    double v[3],m[3];
};
struct Group{vector<int> terms;int amount;};
struct Record{
    int free,arcs,forced,marks,complete,start,closed,strict,legal,inside,rounds,decide,sign;
    L score,unpaid;
};
vector<Group> nodes;
vector<Entry> edges;
int width,labels,size0,kind,goal[N][N],ship[N],turn[N],where[N],who[N],perm[N];
int early[N],late[N];
bool forbidden[N][N];
Record M;
int origin(int i){return i/width;}
bool gate(int a,int b){
    if(a==b)return true;
    return a!=b+1&&!forbidden[a][b]&&max(early[a]+1,early[b+1])<=min(late[a]+1,late[b+1]);
}
L bill(int x,int y){
    if(!kind&&x==y)return 0;
    return L(S[root[x]][root[y+1]])*500000-L(d)*R[root[x]][root[y+1]];
}
void build(){
    assert(width>=1&&width<=8);M={};M.unpaid=-1;edges.clear();nodes.clear();
    for(int i=0;i<=n;i++)fill(forbidden[i],forbidden[i]+n+1,false);
    for(int j=1;j<=n;j++){
        early[j]=lo[root[j]];late[j]=hi[root[j]];
        for(int a:pre0[j])early[j]=max(early[j],early[a]+1),forbidden[j][a-1]=true;
    }
    for(int j=n;j;j--)for(int a:pre0[j])late[a]=min(late[a],late[j]-1);
    early[0]=late[0]=0;early[n+1]=late[n+1]=n+1;
    size0=n+1;
    nodes.resize(2*size0);
    for(auto &a:nodes)a.amount=1;
    int incoming[N]={},outgoing[N]={};
    auto add=[&](int i,int j,int g){
        int p=int(edges.size());L z=bill(i,j);
        nodes[i].terms.push_back(p);nodes[size0+j].terms.push_back(p);nodes[g].terms.push_back(p);
        edges.push_back({i,j,g,z,{z/3.,z/3.,z/3.},{}});
    };
    for(int a=0;a<labels;a++)for(int b=0;b<labels;b++){
        int h=goal[a][b];if(!h)continue;
        int g=nodes.size();nodes.push_back({{},h});
        outgoing[a]+=h;incoming[b]+=h;
        for(int x=a*width;x<min(n+1,(a+1)*width);x++)
        for(int y=b*width;y<min(n+1,(b+1)*width);y++)if(x!=y&&gate(x,y))add(x,y,g);
    }
    for(int a=0;a<labels;a++){
        int h=min(n+1,(a+1)*width)-a*width-outgoing[a];
        assert(h>=0&&incoming[a]==outgoing[a]);
        if(!h)continue;
        int g=nodes.size();nodes.push_back({{},h});
        for(int x=a*width;x<min(n+1,(a+1)*width);x++)add(x,x,g);
    }
    M.arcs=edges.size();
}
struct State{
    vector<signed char> use;
    vector<int> need,room;
    int live=0;
    State(){
        use.assign(edges.size(),-1);live=int(edges.size());
        for(auto &a:nodes){need.push_back(a.amount);room.push_back(a.terms.size());}
    }
    // Exact propagation after a list of stipulated edges or on initialization.
    bool extend(int seed){
        vector<int> q;
        auto apply=[&](int p,int v){
            use[p]=v;--live;
            auto &x=edges[p];
            for(int g:{x.x,x.y+size0,x.q}){
                need[g]-=v;room[g]--;
                if(need[g]<0||need[g]>room[g])return false;
                if(room[g]&&(need[g]==0||need[g]==room[g]))q.push_back(g);
            }
            return true;
        };
        if(seed>=0){
            if(use[seed]!=-1)return use[seed]==1;
            if(!apply(seed,1))return false;
        }else{
            for(int g=0;g<int(nodes.size());g++){
                if(need[g]>room[g])return false;
                if(need[g]==room[g]||need[g]==0)q.push_back(g);
            }
        }
        while(!q.empty()){
            int g=q.back();q.pop_back();
            if(!room[g])continue;
            int v=need[g]!=0;
            for(int p:nodes[g].terms)if(use[p]<0&&!apply(p,v))return false;
        }
        return true;
    }
};
struct Proposal{double gap;int i,vote;};
bool refine(State &s,int passes,bool first){
    vector<Proposal> q;
    for(int iter=0;iter<passes;iter++){
        ++M.rounds;
        for(int g=0;g<int(nodes.size());g++){
            if(!s.room[g])continue;
            int j=g/size0;if(j>2)j=2;
            double t[128];int len=0,k=s.need[g];
            for(int p:nodes[g].terms)if(s.use[p]<0)t[len++]=edges[p].v[j];
            assert(len==s.room[g]&&k>0&&k<len&&len<=128);
            nth_element(t,t+k,t+len,greater<double>());
            double b=t[k],a=*min_element(t,t+k);
            for(int p:nodes[g].terms)if(s.use[p]<0){
                auto &e=edges[p];e.m[j]=e.v[j]-(e.v[j]>=a?b:a);
            }
        }
        q.clear();bool agree=true;
        for(int p=0;p<int(edges.size());p++)if(s.use[p]<0){
            auto &e=edges[p];double m=(e.m[0]+e.m[1]+e.m[2])/3.;
            int cnt=(e.m[0]>0)+(e.m[1]>0)+(e.m[2]>0);
            if(cnt!=3&&!(e.m[0]<0&&e.m[1]<0&&e.m[2]<0))agree=false;
            if(cnt||iter==passes-1)q.push_back({m,p,cnt});
            for(int j=0;j<3;j++)e.v[j]+=.45*(m-e.m[j]);
        }
        if(agree){
            for(auto a:q)if(a.vote==3&&!s.extend(a.i))return false;
            if(!s.live)return true;
        }
    }
    sort(q.begin(),q.end(),[](auto a,auto b){return a.gap>b.gap;});
    int quota=max(1,int(q.size())/(first?4:7));
    for(auto a:q)if(s.use[a.i]<0){
        if(quota<=0)break;
        if(a.vote<3&&quota<max(1,int(q.size())/(first?4:7)))break;
        if(!s.extend(a.i))return false;
        --quota;++M.decide;
        if(!s.live)return true;
    }
    return true;
}
L bound(const State &st){
    // Independent integer upper bound. Truncate two columns, restore the
    // exact original edge weight in the third. No convergence assumption.
    L ans=0;
    for(int p=0;p<int(edges.size());p++)if(st.use[p]==1)ans+=edges[p].gain;
    for(int g=0;g<int(nodes.size());g++){
        if(!st.room[g])continue;
        L a[128];int m=0;
        for(int p:nodes[g].terms)if(st.use[p]<0){
            auto &e=edges[p];L x=llround(clamp(e.v[0],-1.e14,1.e14)),y=llround(clamp(e.v[1],-1.e14,1.e14));
            a[m++]=g<size0?x:g<2*size0?y:e.gain-x-y;
        }
        sort(a,a+m,greater<L>());
        for(int j=0;j<st.need[g];j++)ans+=a[j];
    }
    return ans;
}
int cycles(){
    int k=0;fill(turn,turn+n+1,0);
    for(int i=0;i<=n;i++)if(!turn[i]){
        ++k;int j=i;
        while(!turn[j]){turn[j]=k;j=(ship[j]+1)%size0;}
        assert(j==i);
    }
    return k;
}
void invariant(){
    int cnt[N]={};
    for(int i=0;i<=n;i++){
        assert(ship[i]>=0&&ship[i]<=n&&gate(i,ship[i]));
        cnt[ship[i]]++;
        if(ship[i]!=i)goal[origin(i)][origin(ship[i])]--;
    }
    for(int i=0;i<=n;i++)assert(cnt[i]==1);
    for(int i=0;i<labels;i++)for(int j=0;j<labels;j++)assert(goal[i][j]==0);
    for(int i=0;i<=n;i++)if(ship[i]!=i)goal[origin(i)][origin(ship[i])]++;
}
void assemble(){
    invariant();M.start=cycles();
    for(int k=M.start;k>1;k--){
        int x=-1,y=-1;L top=-(1LL<<61);
        for(int i=0;i<=n;i++)if(ship[i]!=i)for(int j=i+1;j<=n;j++)if(ship[j]!=j&&turn[i]!=turn[j]){
            int a=ship[i],b=ship[j];
            if(origin(i)!=origin(j)&&origin(a)!=origin(b))continue;
            if(i==b||j==a||!gate(i,b)||!gate(j,a))continue;
            L v=bill(i,b)+bill(j,a)-bill(i,a)-bill(j,b);
            if(v>top)x=i,y=j,top=v;
        }
        if(x<0)return;
        swap(ship[x],ship[y]);assert(cycles()==k-1);
    }
    invariant();M.closed=1;
    int a=0;
    for(int i=1;i<=n;i++){
        a=ship[a]+1;assert(1<=a&&a<=n);
        where[a]=i;perm[i]=root[a];
    }
    assert(ship[a]==n);
    Solution u;copy_n(perm,n+1,u.plan);u.price();
    bool ok=true;
    for(int i=1;i<=n;i++){
        if(where[i]<lo[root[i]]||where[i]>hi[root[i]])ok=false;
        for(int y:pre0[i])if(where[y]>=where[i])ok=false;
    }
    M.strict=ok;M.legal=ok&&u.cost<=cap;
}
void solve(int mode,int passes,int batches){
    kind=mode;build();State start;assert(start.extend(-1));
    M.free=start.live;
    M.forced=count(start.use.begin(),start.use.end(),1);
    State s=start;
    for(int t=0;t<batches&&s.live;t++){
        int old=s.live;
        if(!refine(s,t?max(4,passes/4):passes,t==0))return;
        if(s.live>=old)break;
    }
    if(s.live)return;
    M.complete=1;
    L exact=0;
    for(int p=0;p<int(edges.size());p++)if(s.use[p]){
        auto &e=edges[p];ship[e.x]=e.y;exact+=e.gain;
    }
    M.score=exact;M.unpaid=bound(start)-exact;assert(M.unpaid>=0);M.sign=M.unpaid==0;
    assemble();
}
}
