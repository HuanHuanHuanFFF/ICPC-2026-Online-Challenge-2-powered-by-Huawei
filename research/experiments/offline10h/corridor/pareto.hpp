// C18. Preserve the score champion on Tide paths with hard budget.
// Dominance and path deletion are integer tests. The final comparison is checked separately.
namespace Tide {
using Z=__int128_t;
struct Alternate{
    int dest,id,slot;
};
struct State{
    int count,degree;
    Alternate go[2];
    int last[2],low[2],high[2],start[2],end[2];
    ll output,tail,worst;
};
struct Partial{ll c;int g,e,from,x;};
bool certify(const Partial&a,const Partial&b,int lo,int hi){
    // True if a is no worse for every common future quality in [lo,hi].
    Z r=Z(b.e-a.e)*B+Z(500000)*(b.c-a.c);
    int x=r>=0?lo:hi;
    return Z(a.g-b.g)*500000*B+Z(a.g+x)*r>=0;
}
struct Archive{
    static constexpr ll INF=1LL<<61;
    Sweep sw;
    State states[N][H];
    int cols[N];
    vector<Partial> path,list;
    ll tested=0,priceCut=0,dominated=0;
    int largest=0,leaves=0,uncertain=0;
    void generate(const Plan&p,const Plan&q){
        sw.init(p,q);
        cols[0]=1;
        auto&root=states[0][0];
        root.output=0;root.count=1;root.last[0]=0;
        for(int t=0;t<n;t++){
            sw.advance(p.a[t+1],q.a[t+1],t);
            cols[t+1]=sw.w+1;
            for(int j=0;j<=sw.w;j++)states[t+1][j].count=0;
            for(int i=0;i<cols[t];i++){
                auto&u=states[t][i];u.degree=sw.count[i];assert(u.count>0);
                for(int k=0;k<u.degree;k++){
                    auto [d,x]=sw.edge[i][k];
                    auto&v=states[t+1][d];
                    int h=v.count++;
                    assert(h<2);
                    v.last[h]=x;
                    if(h)assert(v.output==u.output+V[x].o);
                    v.output=u.output+V[x].o;
                    u.go[k]={d,x,h};
                }
            }
        }
        auto&last=states[n][0];last.tail=last.worst=0;
        for(int j=0;j<last.count;j++)last.low[j]=last.high[j]=0;
        for(int t=n-1;t>=0;t--)for(int i=0;i<cols[t];i++){
            auto&u=states[t][i];u.tail=INF;u.worst=0;
            for(int h=0;h<u.count;h++){u.low[h]=1000000000;u.high[h]=0;}
            for(int k=0;k<u.degree;k++){
                auto [d,x,j]=u.go[k];auto&v=states[t+1][d];
                u.tail=min(u.tail,v.tail+u.output*V[x].p);
                u.worst=max(u.worst,v.worst+u.output*V[x].p);
                for(int h=0;h<u.count;h++){
                    int e=E[u.last[h]][x].g;
                    u.low[h]=min(u.low[h],e+v.low[j]);
                    u.high[h]=max(u.high[h],e+v.high[j]);
                }
            }
        }
    }
    bool expand=false;
    bool solve(const Plan&p,const Plan&q,Plan&answer,int maximum=250000,ll tests=6000000){
        generate(p,q);
        path.clear();list.clear();tested=priceCut=dominated=0;largest=leaves=uncertain=0;
        if(Cbase+states[0][0].tail>B)return false;
        auto&root=states[0][0];root.start[0]=0;root.end[0]=1;
        path.push_back({Cbase,Q,0,-1,0});
        for(int t=0;t<n;t++)for(int i=0;i<cols[t];i++){
            auto&u=states[t][i];
            for(int k=0;k<u.degree;k++){
                auto [d,x,j]=u.go[k];auto&v=states[t+1][d];
                list.clear();
                ll fee=u.output*V[x].p;
                for(int h=0;h<u.count;h++){
                    auto e=E[u.last[h]][x];
                    for(int b=u.start[h];b<u.end[h];b++){
                        auto&l=path[b];
                        if(l.c+fee+v.tail>B){++priceCut;continue;}
                        list.push_back({l.c+fee,l.g+e.g,l.e+e.e,b,x});
                    }
                }
                if(expand){
                    double x=.5*(v.low[j]+v.high[j]);
                    auto rank=[&](const Partial&a){
                        return log(max(1.e-10,a.g+x))-a.c*invB-a.e*.000002;
                    };
                    sort(list.begin(),list.end(),[&](const Partial&a,const Partial&b){
                        bool first=a.c+v.worst<=B,second=b.c+v.worst<=B;
                        if(first!=second)return first;
                        if(first)return rank(a)>rank(b);
                        return a.c!=b.c?a.c<b.c:a.e!=b.e?a.e<b.e:a.g>b.g;
                    });
                }else sort(list.begin(),list.end(),[](const Partial&a,const Partial&b){
                    return a.c!=b.c?a.c<b.c:a.e!=b.e?a.e<b.e:a.g>b.g;
                });
                int from=path.size();v.start[j]=from;
                for(auto&y:list){
                    bool skip=false;
                    for(int l=int(path.size())-1;l>=from;l--){
                        if(++tested>tests)return false;
                        assert(path[l].c<=y.c||path[l].c+v.worst<=B);
                        if(certify(path[l],y,v.low[j],v.high[j])){skip=true;break;}
                    }
                    if(skip){++dominated;continue;}
                    if(int(path.size())>=maximum)return false;
                    path.push_back(y);
                }
                v.end[j]=path.size();
                largest=max(largest,int(path.size())-from);
            }
        }
        int best=-1;
        auto&end=states[n][0];
        auto value=[](const Partial&z){return z.g?log(double(z.g))-z.c*invB-.000002*z.e:-1.e90;};
        for(int h=0;h<end.count;h++)for(int b=end.start[h];b<end.end[h];b++){
            ++leaves;
            if(best<0||value(path[b])>value(path[best]))best=b;
        }
        assert(best>=0);
        for(int h=0;h<end.count;h++)for(int b=end.start[h];b<end.end[h];b++)
            if(!certify(path[best],path[b],0,0))++uncertain;
        answer=p;
        for(int t=n,b=best;t>0;t--){
            auto&z=path[b];answer.a[t]=z.x;b=z.from;
        }
        answer.assess();
        assert(answer.g==path[best].g&&answer.e==path[best].e&&answer.c==path[best].c);
        return true;
    }
};
}
