namespace cross13 {
struct Stats {
    int calls=0,choices=0,steps=0;
    ll room=0;
};
// Fixed seed local to a run, never changes the RNG of the frozen solver.
#include "dice.hpp"
// Take two neighboring tasks from each of six separated slots.
// A good three-arc connection nominates its receiver and both donor slots.
// No assumption that the nomination is used in the final assignment.
vector<int> nominate(const Route &s,Dice &dice){
    const auto &p=s.a;
    int owner[N]{};
    vector<int> slots;
    int offset=1+dice(3);
    auto edgeval=[&](int x,int y){
        return edge[x][y].gain-2e-6*s.quality*edge[x][y].risk;
    };
    auto val=[&](int t,int u,int v){
        return edgeval(p[t-1],u)+edgeval(u,v)+edgeval(v,p[t+2]);
    };
    for(int i=offset;i<n;i+=3)if(lo[p[i]]!=hi[p[i]]||lo[p[i+1]]!=hi[p[i+1]]){
        slots.push_back(i);owner[p[i]]=owner[p[i+1]]=i;
    }
    if(slots.size()<2)return {};
    int t=slots[dice(slots.size())];
    for(int j=0;j<5;++j){
        int a=slots[dice(slots.size())];
        if(val(a,p[a],p[a+1])<val(t,p[t],p[t+1]))t=a;
    }
    double top=-INF;int first=t,second=t;
    for(int q:slots)for(int u:{p[q],p[q+1]}){
        if(lo[u]>t||hi[u]<t)continue;
        int count=0;
        for(int v:goodNext[u]){
            if(++count>12)break;
            if(!owner[v]||lo[v]>t+1||hi[v]<t+1||(q==t&&owner[v]==t))continue;
            double gain=val(t,u,v)+dice(5000);
            if(gain>top)top=gain,first=q,second=owner[v];
        }
    }
    vector<int> pool{t};
    if(first!=t)pool.push_back(first);
    if(second!=t&&second!=first)pool.push_back(second);
    while(pool.size()<min(size_t(6),slots.size())){
        double high=-INF;int take=0;
        for(int q:slots)if(find(pool.begin(),pool.end(),q)==pool.end()){
            double z=-INF;
            for(int a:pool){
                for(int i=0;i<2;++i)for(int j=0;j<2;++j){
                    int u=p[a+i],v=p[q+j];
                    if(lo[u]>q+j||hi[u]<q+j||lo[v]>a+i||hi[v]<a+i)continue;
                    double delta=val(a,i?p[a]:v,i?v:p[a+1])+val(q,j?p[q]:u,j?u:p[q+1])
                                 -val(q,p[q],p[q+1])-val(a,p[a],p[a+1]);
                    z=max(z,delta);
                }
            }
            if(z<=-INF/2)z=-1e7;
            z+=dice(36000);
            if(z>high)high=z,take=q;
        }
        if(!take)break;
        pool.push_back(take);
    }
    sort(pool.begin(),pool.end());
    return pool;
}
Route improve(Route s,int mode,bool costs,double until,Stats &st){
    Dice dice;
    vector<tuple<ll,int,int>> centers;
    size_t k=0;
    while(elapsed()<until){
        Route z;
        ++st.calls;
        if(mode==5){
            cheapest=s;best=Route{};bestValue=-INF;
            softBudget=double(budget);
            int pass=0;
            front13::escape(dice,pass,until);
            st.calls=pass;
            return cheapest;
        }else if(mode==0){
            z=pair13::swapBest(s,costs);
            if(z.a==s.a)break;
        }else if(mode==1){
            int d=st.calls%5==1?n:min(n,8+dice(n));
            int l=1+dice(n-d+1),r=l+d-1;
            ll a=0,b=0;
            for(int j=l;j<=r;++j)a+=price[s.a[j]],b+=len[s.a[j]];
            if(!b)break;
            // Use both local mean density and a range of prices on each side.
            if(st.calls%3)a=a*(30+dice(141))/100;
            auto cut=part13::divide(s,l,r,a,b);
            if(s.a==cut.route.a)continue;
            z=part13::crop(s,l,r,cut.take,costs);
        }else if(mode==4){
            z=front13::draw(s,dice,st.calls);
        }else if(mode==3){
            auto pool=nominate(s,dice);
            if(pool.empty())continue;
            auto ans=domino13::solve(s,pool);
            if(ans.linear.a!=s.a)++st.room;
            z=ans.feasible;
        }else{
            if(k==centers.size()){
                if(k)break;
                pair13::Index ind(s);
                for(int l=1;l<n;++l){
                    int u=s.a[l];
                    for(int r=l+1;r<=hi[u];++r){
                        int v=s.a[r];
                        if(lo[v]>l||before[v][u])continue;
                        ll h=ind.delta(l,r,u,v);
                        centers.emplace_back(h,l,r);
                    }
                }
                if(centers.empty())break;
                sort(centers.begin(),centers.end());
            }
            if(k%4==1)swap(centers[k],centers[k+dice(int(centers.size()-k))]);
            auto [fee,l,r]=centers[k++];
            z=star13::repair(s,l,r);
            if(z.cost==LLONG_MAX)continue;
        }
        ++st.choices;
        if(!part13::better(z,s,costs))continue;
        if(!rescue13::valid(z))abort();
        ++st.steps;
        s=z;
        if(costs&&s.cost<=budget)break;
        if(mode==2){centers.clear();k=0;}
    }
    return s;
}
}
