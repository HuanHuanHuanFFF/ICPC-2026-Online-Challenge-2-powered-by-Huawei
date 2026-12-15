// Stable binary partition of a feasible order. One unit per position.
// Implications go from a selected task to each predecessor it needs.
namespace part13 {
struct Flow {
    struct E {int to,back; ll cap;};
    vector<vector<E>> g;
    vector<int> level,at;
    int sink;
    explicit Flow(int k):g(k+1),level(k+1),at(k+1),sink(k){}
    void add(int x,int y,ll c=1LL<<55){
        int i=g[x].size(),j=g[y].size();
        g[x].push_back({y,j,c}); g[y].push_back({x,i,0});
    }
    ll send(int x,ll amount){
        if(x==sink)return amount;
        for(int &j=at[x];j<(int)g[x].size();++j){
            auto &e=g[x][j];
            if(!e.cap||level[e.to]!=level[x]+1)continue;
            ll z=send(e.to,min(e.cap,amount));
            if(z){e.cap-=z;g[e.to][e.back].cap+=z;return z;}
        }
        return 0;
    }
    void solve(){
        for(;;){
            fill(level.begin(),level.end(),-1);
            int q[3*N+2],head=0,tail=1;
            q[0]=0;level[0]=0;
            while(head<tail){
                int x=q[head++];
                for(auto &e:g[x])if(e.cap&&level[e.to]<0)
                    level[e.to]=level[x]+1,q[tail++]=e.to;
            }
            if(level[sink]<0)return;
            fill(at.begin(),at.end(),0);
            while(send(0,1LL<<55)){}
        }
    }
};
struct Plan {Route route;bitset<N> take;};
Plan divide(const Route &s,int l,int r,ll a,ll b){
    Flow flow(3*n+1);
    int where[N]{};
    for(int i=l;i<=r;++i)where[s.a[i]]=i;
    for(int i=l;i<=r;++i){
        int x=s.a[i];
        ll w=price[x]*b-len[x]*a;
        if(w>0)flow.add(0,i,w);
        if(w<0)flow.add(i,flow.sink,-w);
        for(int y:pred[x])if(where[y])flow.add(i,where[y]);
        // Prefix and suffix hubs replace O(n^2) window implications.
        flow.add(n+i,i); flow.add(i,2*n+i);
        if(i>l){flow.add(n+i,n+i-1);flow.add(2*n+i,2*n+i-1);}
        if(lo[x]>l)flow.add(i,n+lo[x]-1);
        if(hi[x]<r)flow.add(2*n+hi[x]+1,i);
    }
    flow.solve();
    Plan z{s,{}};
    int dst=l;
    for(int i=l;i<=r;++i)if(flow.level[i]>=0){
        z.take.set(i);z.route.a[dst++]=s.a[i];
    }
    for(int i=l;i<=r;++i)if(!z.take[i])z.route.a[dst++]=s.a[i];
    z.route.measure();
    return z;
}
}
