// V7 cost-seed plug-in. All ids one-based. No assumptions about feasible slack.
namespace iso13 {
struct Link { int i,j; double f; };
struct Projection {
    vector<Link> e;
    double m[N]{},z[N]{},v[N]{},D;
    double pure=0;
    void init(bool closure=false){
        ll A=max(1LL,accumulate(len+1,len+n+1,0LL)),B=max(1LL,accumulate(price+1,price+n+1,0LL));
        D=.5*double(A)*B/budget;
        for(int i=1;i<=n;++i){
            double a=len[i]/double(A),b=price[i]/double(B);
            m[i]=max(1e-15,a+b);
            z[i]=v[i]=(a-b)/m[i];
            if(!closure)for(int j:succ[i])e.push_back({i,j,0});
        }
        if(closure){
            bitset<N> a[N],b[N];
            for(int i=1;i<=n;++i)for(int j=1;j<=n;++j)
                if(i!=j&&(before[j][i]||hi[i]<=lo[j]))a[i][j]=1,b[j][i]=1;
            for(int i=1;i<=n;++i)for(int j=1;j<=n;++j)
                if(a[i][j]&&(a[i]&b[j]).none())e.push_back({i,j,0});
        }
        // All signs of the normalized financial coordinate are allowed.
        // Transfer momentum only along a precedence constraint.
        int cap=min(256,int(2500000/max<size_t>(1,e.size())));
        for(int r=0;r<cap;++r){
            double change=0;
            for(auto &a:e){
                int i=a.i,j=a.j;
                double d=max(-a.f,(v[i]-v[j])/(1/m[i]+1/m[j]));
                a.f+=d;v[i]-=d/m[i];v[j]+=d/m[j];change+=abs(d);
            }
            if(change<1e-11)break;
        }
        int idx[N];iota(idx,idx+n+1,0);
        sort(idx+1,idx+n+1,[&](int i,int j){return v[i]<v[j];});
        double t=0;
        ll prefix=0;
        pure=double(fixedCost)/budget;
        for(int k=1;k<=n;++k){
            int i=idx[k];
            pure+=double(prefix)*price[i]/budget+D*m[i]*(z[i]-v[i])*(t+.5*m[i]);
            prefix+=len[i];t+=m[i];
        }
        for(auto [i,j,f]:e)pure+=D*f*.5*(m[i]+m[j]);
    }
    Route generate(bool rev,double edgeWeight,int mode=0)const{
        auto lo1=[&](int i){return rev?n+1-hi[i]:lo[i];};
        auto hi1=[&](int i){return rev?n+1-lo[i]:hi[i];};
        auto at=[&](int k){return rev?n+1-k:k;};
        int cnt[N]{},deg[N]{};
        for(int i=1;i<=n;++i)++cnt[hi1(i)],deg[i]=int((rev?succ[i]:pred[i]).size());
        Route r;
        int last=0;
        double sign=rev?-1.:1.;
        double ref=max(1.,qsum+(n-1)*89000.);
        // Add a cheap upper estimate of the value lost by consuming the next
        // right port; the true score will always be evaluated on the route.
        double quote[N]{};
        if(edgeWeight>0)for(int u=1;u<=n;++u){
            auto &p=rev?goodNext[u]:goodPrev[u];
            if(p.empty())continue;
            auto q=rev?edge[u][p[0]]:edge[p[0]][u];
            quote[u]=q.gain/ref-2.e-6*q.risk;
        }
        for(int k=1;k<=n;++k){
            int t=k,sum=cnt[k];
            while(t<n&&sum<t-k+1)sum+=cnt[++t];
            double key=1e100,first=1e100;
            int pick=0;
            if(edgeWeight>0)for(int i=1;i<=n;++i)if(!deg[i]&&lo1(i)<=k&&hi1(i)<=t)first=min(first,sign*v[i]);
            for(int i=1;i<=n;++i)if(!deg[i]&&lo1(i)<=k&&hi1(i)<=t){
                double raw=sign*(v[i]+(mode==1?.06:mode==2?.18:1e-6)*z[i]);
                double s=raw;
                if(edgeWeight>0){
                    auto q=rev?edge[i][last]:edge[last][i];
                    double benefit=q.gain/ref-2.e-6*q.risk-.28*quote[i];
                    double d=raw-first;
                    s=D*m[i]*d*(.03+.5*abs(d))-edgeWeight*benefit;
                }
                if(s<key)key=s,pick=i;
            }
            if(!pick)return Route{};
            --cnt[hi1(pick)];deg[pick]=-1;
            for(int y:(rev?pred[pick]:succ[pick]))--deg[y];
            r.a[at(k)]=pick;last=pick;
        }
        r.measure();return r;
    }
};
inline void propose(bool withQuality=false){
    Projection p;p.init();
    for(bool rev:{false,true}){
        record(p.generate(rev,0));
        record(p.generate(rev,0,1));
        if(withQuality)for(double e:{.15,.65,2.})record(p.generate(rev,e));
    }
}
}
