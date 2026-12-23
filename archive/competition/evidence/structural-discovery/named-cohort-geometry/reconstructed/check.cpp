#include "PhysicalCohort.hpp"
#include <cstdint>
#include <iostream>
#include <map>
#include <numeric>
#include <random>
#include <set>
#include <tuple>
using namespace cf_named;
using namespace std;
static void chk(bool x,const char* msg){if(!x){cerr<<msg<<"\n";exit(1);}}
static bool legal(const vector<int>& word,const vector<Window>& win,const vector<Arc>& edges) {
    vector<int> pos(win.size(),-1);
    for(int t=0;t<(int)word.size();++t)if(word[t]>=0) {
        int j=word[t];if(j>=(int)win.size()||pos[j]>=0||t<win[j].first||t>win[j].second)return false;pos[j]=t;
    }
    for(int t:pos)if(t<0)return false;
    for(auto [i,j]:edges)if(pos[i]>=pos[j])return false;
    return true;
}
// Independent arbitrary bipartite augmenting paths; uses no EDF or normalization.
static int brute_rank(const vector<Window>& rows,int n,int a) {
    vector<int> who(n,-1);int cnt=0;
    for(int i=0;i<(int)rows.size();++i) {
        vector<int> used(n,0);
        auto aug=[&](auto&& self,int j)->bool {
            for(int t=0;t<n;++t)if((a>>t&1)&&!used[t]&&t>=rows[j].first&&t<=rows[j].second) {
                used[t]=1;if(who[t]<0||self(self,who[t])){who[t]=j;return true;}
            }
            return false;
        };
        cnt+=aug(aug,i);
    }
    return cnt;
}
static bool colors_allow(const vector<int>& col,int holes) {
    int n=(int)col.size();
    for(int a=0;a<n;++a) {
        int seen=0,h=0;
        for(int b=a;b<n;++b){
            h+=(holes>>b)&1;if(col[b]>=0)seen|=1<<col[b];
            if(h>__builtin_popcount((unsigned)seen))return false;
        }
    }return true;
}
int main(){
    mt19937 rng(20261219);long long fullperm=0,extperm=0,wordcount=0,sites=0,rank_masks=0,availability=0,witnesscount=0,canonical_cases=0;
    for(int rep=0;rep<96;++rep) {
        int n=2+(rep%6);vector<int> order(n),pos(n);iota(order.begin(),order.end(),0);shuffle(order.begin(),order.end(),rng);
        for(int t=0;t<n;++t)pos[order[t]]=t;
        vector<Window> win(n);vector<Arc> edges;
        for(int i=0;i<n;++i) {
            int l=rng()%(pos[i]+1),r=pos[i]+rng()%(n-pos[i]);if(rep%4==0){l=0;r=n-1;}
            if(rep%11==2)l=r=rng()%n;
            win[i]={l,r};
            for(int j=0;j<n;++j)if(pos[i]<pos[j]&&rng()%7==0)edges.push_back({i,j});
        }
        PhysicalCohort p(n,win,edges);map<vector<int>,set<int>> has;
        vector<int> perm(n);iota(perm.begin(),perm.end(),0);
        do{
            ++fullperm;if(!legal(perm,win,edges))continue;
            for(int k=1;k<=min(4,n);++k)for(int u=0;u+k<=n;++u)has[vector<int>(perm.begin()+u,perm.begin()+u+k)].insert(u);
        }while(next_permutation(perm.begin(),perm.end()));
        for(int k=1;k<=min(4,n);++k) {
            vector<int> w;
            auto gen=[&](auto&& self)->void {
                if((int)w.size()<k){for(int i=0;i<n;++i)if(find(w.begin(),w.end(),i)==w.end()){w.push_back(i);self(self);w.pop_back();}return;}
                ++wordcount;auto S=p.starts(w);auto it=has.find(w);chk((int)S.size()==n-k+1,"site dimension");
                for(int u=0;u+k<=n;++u){++sites;bool truth=it!=has.end()&&it->second.count(u);chk(bool(S[u])==truth,"calendar differs from true original orders");
                    auto wit=p.witness(w,u);chk(wit.empty()!=truth,"witness existence differs");
                    if(truth){++witnesscount;chk(legal(wit,win,edges)&&equal(w.begin(),w.end(),wit.begin()+u),"witness not actual");}}
            };
            gen(gen);
        }
        // Remove some labels; keep all original arcs/windows of the induced instance.
        int c=1+rng()%n;vector<Window> raw(win.begin(),win.begin()+c);vector<Arc> E;
        for(auto [i,j]:edges)if(i<c&&j<c)E.push_back({i,j});
        Native g(n,raw,E);CanonicalExterior can(g);
        vector<char> fullavail(1<<n,0);vector<int> v(n,-1);
        for(int i=0;i<c;++i)v[n-c+i]=i;
        do{
            ++extperm;if(!legal(v,raw,E))continue;int occupied=0;for(int t=0;t<n;++t)if(v[t]>=0)occupied|=1<<t;
            fullavail[occupied]=1;
        }while(next_permutation(v.begin(),v.end()));
        bool valid=find(fullavail.begin(),fullavail.end(),char(1))!=fullavail.end();
        chk(valid==can.feasible,"normalizer feasibility");if(!valid)continue;++canonical_cases;
        for(int i=0;i<n;++i)for(int A=0;A<(1<<n);++A)if(A>>i&1)fullavail[A]|=fullavail[A^(1<<i)];
        set<int> cs;for(int x:can.color){chk(x>=-1,"uncolored seat");if(x>=0)cs.insert(x);}
        chk((int)cs.size()==n-c,"wrong vacancy path count");
        for(auto [a,b]:E)chk(can.rows[a].first<can.rows[b].first&&can.rows[a].second<can.rows[b].second,"canon not native topo");
        for(int A=0;A<(1<<n);++A) {
            vector<char> avail(n);for(int t=0;t<n;++t)avail[t]=(A>>t)&1;
            ++rank_masks;int q=brute_rank(g.win,n,A);chk(q==can.rank(avail),"arbitrary rank changed");
            ++availability;chk((q==c)==bool(fullavail[A]),"full native geometry mismatch");
            chk(colors_allow(can.color,((1<<n)-1)^A)==bool(fullavail[A]),"color span mismatch");
        }
        for(int a=0;a<n;++a)for(int b=a;b<n;++b) {
            int I=((1<<(b-a+1))-1)<<a;int z=c-brute_rank(g.win,n,((1<<n)-1)^I);
            chk(z==can.interval_shortage(a,b),"interval color shortage wrong");
        }
    }
    cout<<"{\n  \"scope\": \"new independent recovery run, small public-shape self-generated data only\",\n"
        <<"  \"models\": 96,\n  \"original_full_permutations\": "<<fullperm<<",\n  \"named_words\": "<<wordcount
        <<",\n  \"physical_starts_compared\": "<<sites<<",\n  \"legal_labelled_witnesses\": "<<witnesscount
        <<",\n  \"exterior_injections\": "<<extperm<<",\n  \"normalizable_exteriors\": "<<canonical_cases
        <<",\n  \"fragmented_masks_independent_rank\": "<<rank_masks<<",\n  \"actual_DAG_vacancy_and_color_decisions\": "<<availability<<"\n}\n";
}
