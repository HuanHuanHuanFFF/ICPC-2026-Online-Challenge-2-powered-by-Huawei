// Identical prefix sets can carry the boundary across distinct local times.
// This relaxes the agreement of event counts; time order is no longer
// required, but legality and exact measure are checked on every result.
struct Epoch{
    uint64_t key;
    ll length;
    int sum,begin,end;
};
struct History{
    int tail,prev;
    double value;
};
struct Bridge{
    uint64_t target;
    int tail,from;
};
vector<History> state[N];
int rich;
long long extras,prefixes,edges;
Route clocks(int tangent){
    using globalSearch::fingerprint;
    double inv=1./max(1,tangent),unit=1./budget;
    ++ctr.passes;ctr.events+=steps;ctr.cells+=entries;
    vector<Epoch> older={{0,0,0,0,1}},newer;
    vector<Bridge> transitions;
    vector<int> names={0};
    vector<uint64_t> ids;
    state[0]={{0,-1,0}};
    for(int i=1;i<=n;++i){
        const auto &prev=state[i-1];
        auto &curr=state[i];
        transitions.clear();ids.clear();curr.clear();
        for(auto &v:line[i]){
            int a=names[v.left];
            uint64_t target=older[a].key^fingerprint[v.id];
            transitions.push_back({target,v.id,a});
            if(v.right==int(ids.size()))ids.push_back(target);
            else assert(ids[v.right]==target);
        }
        auto less=[](const Bridge &a,const Bridge &b){
            return a.target!=b.target?a.target<b.target:a.tail<b.tail;
        };
        sort(transitions.begin(),transitions.end(),less);
        newer.clear();
        uint64_t k=0;
        int last=-1;
        for(const auto &b:transitions){
            if(newer.empty()||k!=b.target){
                const auto &old=older[b.from];
                k=b.target;last=-1;
                auto m=int(curr.size());
                newer.push_back({k,old.length+len[b.tail],old.sum+b.tail,m,m});
            }
            if(b.tail==last)continue;
            last=b.tail;
            auto emitOne=[&](int origin,int x){
                if(i<lo[x]||i>hi[x])return;
                double value=-INF;
                int via=-1;
                auto &g=older[origin];
                for(int j=g.begin;j<g.end;++j){
                    double z=prev[j].value+arc(prev[j].tail,x,inv);
                    if(z>value)value=z,via=j;
                }
                ctr.links+=g.end-g.begin;
                if(via<0)return;
                curr.push_back({x,via,value-g.length*price[x]*unit});
            };
            emitOne(b.from,b.tail);
            ++edges;
            newer.back().end=curr.size();
        }
        if(rich){
            vector<History> all;
            for(auto &g:newer){
                int start=all.size();
                all.insert(all.end(),curr.begin()+g.begin,curr.begin()+g.end);
                for(auto &p:older){
                    int x=g.sum-p.sum;
                    if(x<1||x>n||i<lo[x]||i>hi[x]||(p.key^fingerprint[x])!=g.key)continue;
                    bool found=false;
                    for(int j=g.begin;j<g.end;++j)if(curr[j].tail==x){found=true;break;}
                    if(found)continue;
                    ++extras;
                    double value=-INF;
                    int via=-1;
                    for(int j=p.begin;j<p.end;++j){
                        double z=prev[j].value+arc(prev[j].tail,x,inv);
                        if(z>value)value=z,via=j;
                    }
                    if(via>=0)all.push_back({x,via,value-p.length*price[x]*unit});
                    ctr.links+=p.end-p.begin;
                }
                g.begin=start;g.end=all.size();
            }
            curr.swap(all);
        }
        names.clear();prefixes+=newer.size();
        for(uint64_t h:ids){
            auto p=lower_bound(newer.begin(),newer.end(),h,[](const Epoch &x,uint64_t z){return x.key<z;});
            assert(p!=newer.end()&&p->key==h);
            names.push_back(int(p-newer.begin()));
        }
        older.swap(newer);
    }
    Route result;
    assert(!state[n].empty());
    int choice=0;
    for(int j=1;j<int(state[n].size());++j)if(state[n][j].value>state[n][choice].value)choice=j;
    double score=state[n][choice].value;
    for(int j=n;j;--j){
        auto q=state[j][choice];choice=q.prev;result.a[j]=q.tail;
    }
    result.measure();
    assert(rescue13::valid(result));
    assert(abs((result.quality-qsum)*inv-result.risk*2.e-6-(result.cost-fixedCost)*unit-score)<1.e-8);
    auto base=project(tangent);
    auto f=[&](const Route &v){return (v.quality-qsum)*inv-v.risk*2.e-6-(v.cost-fixedCost)*unit;};
    assert(f(base)<=f(result)+1.e-9);
    return result;
}
