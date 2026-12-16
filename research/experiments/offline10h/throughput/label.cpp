// Included after the instance reader, used only on first-order gaps.
#include "mosaic.hpp"
using rotation_frontier::Wide;
constexpr int K=8;
struct Triple {
    Wide val;long long c;int g,e,prev;
};
struct Band {
    int used=0;
    Triple x[K];
    inline void add(Triple item){
        if(used==K&&item.val<=x[K-1].val)return;
        int i=0;
        while(i<used&&item.val<=x[i].val){
            if(item.val==x[i].val&&item.c==x[i].c&&item.e==x[i].e&&item.g==x[i].g)return;
            i++;
        }
        if(used<K)used++;
        for(int q=used-1;q>i;q--)x[q]=x[q-1];
        x[i]=item;
    }
    inline void append(const Band& source,int dg,int de,long long dc,int price,int prev){
        Wide gain=Wide(B)*(500000LL*dg-1LL*price*de)-Wide(500000)*price*dc;
        for(int i=0;i<source.used;i++){
            auto t=source.x[i];t.val+=gain;
            if(used==K&&x[K-1].val>=t.val)break;
            t.g+=dg;t.e+=de;t.c+=dc;
            if(prev>=0)t.prev=prev*K+i;
            add(t);
        }
    }
};
struct End {int p,t;Band values;};
void solve(const string& name,const string& label,int price,long long targetFee,int targetRisk) {
    Value root=check();
    rotation_frontier::Table tab;tab.build(n,a,v);
    int count[505]={},startAt[505]={};
    vector<vector<int>> finishes(n+1);
    vector<vector<rotation_frontier::Row>> begins(n+1);
    for(auto row:tab.rows){
        if(row.h==1)count[row.b]=row.w;
        begins[row.b-row.h].push_back(row);
    }
    vector<End> nodes;nodes.reserve(n+1+tab.first);
    for(int b=0;b<=n;b++){
        startAt[b]=int(nodes.size());
        for(int w=0;w<=count[b];w++){
            finishes[b+w].push_back(int(nodes.size()));
            nodes.push_back({b+w,b,{}});
        }
    }
    nodes[0].values.add({0,0,0,0,-1});
    for(int i=0;i<n;i++){
        auto old=h[a[i]][a[i+1]];
        auto prefix=[&](int blockStart,Band& res){
            for(int u:finishes[i]){
                auto& p=nodes[u];auto s=h[a[p.t]][a[blockStart]];
                res.append(p.values,s.g-old.g,s.e-old.e,0,price,u);
            }
        };
        prefix(i+1,nodes[startAt[i+1]].values);
        for(auto row:begins[i]){
            Band tmp;int b=row.b;
            prefix(b+1,tmp);
            auto loss=h[a[b]][a[b+1]];
            for(int w=1;w<=row.w;w++){
                int d=b+w;
                auto edge=h[a[d]][a[i+1]];
                long long dc=1LL*(po[d]-po[b])*(pp[b]-pp[i])-1LL*(pp[d]-pp[b])*(po[b]-po[i]);
                nodes[startAt[b]+w].values.append(tmp,edge.g-loss.g,edge.e-loss.e,dc,price,-1);
            }
        }
    }
    Band result;
    for(int id:finishes[n])result.append(nodes[id].values,0,0,0,price,id);
    auto threshold=Wide(B)*(500000LL*(price-root.g)-1LL*price*(targetRisk-root.e))-Wide(500000)*price*(targetFee-root.c);
    int lead=0;
    for(int i=0;i<result.used;i++){
        auto x=result.x[i];
        auto objective=Wide(B)*(500000LL*x.g-1LL*price*x.e)-Wide(500000)*price*x.c;
        assert(x.val==objective);
        if(x.val>threshold)lead++;
        if(x.val<threshold&&i==0)abort();
        vector<int> perm(n+1);
        for(int k=x.prev;k>=K;){
            auto& q=nodes[k/K];int d=q.p,b=q.t;
            k=q.values.x[k%K].prev;
            int l=nodes[k/K].p;
            if(b==d)perm[d]=a[d];
            else{
                int r=l;for(int z=b+1;z<=d;z++)perm[++r]=a[z];for(int z=l+1;z<=b;z++)perm[++r]=a[z];
            }
        }
        cout<<name<<' '<<label<<' '<<i<<' '<<root.g+x.g<<' '<<root.e+x.e<<' '<<root.c+x.c<<' '<<(x.val>threshold);
        for(int j=1;j<=n;j++)cout<<' '<<perm[j];cout<<'\n';
    }
    cerr<<name<<' '<<label<<' '<<lead<<' '<<result.used<<'\n';
}
int main(){
    string name,label;int price,risk,N;long long cost;
    while(cin>>name>>label>>N>>price>>risk>>cost){
        read(name);assert(n==N);
        for(int i=1;i<=n;i++)cin>>a[i];a[n+1]=0;
        solve(name,label,price,cost,risk);
    }
}
