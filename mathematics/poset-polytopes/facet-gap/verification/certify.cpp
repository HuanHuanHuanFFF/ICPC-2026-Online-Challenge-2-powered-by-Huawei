// C++17; exact completeness and nonduplication check for the supplied catalogues.
// Input: consecutive McKay Hasse rows for n=1,...,N<=9, one per line (not gzip).
#include <algorithm>
#include <array>
#include <cstdint>
#include <iostream>
#include <limits>
#include <set>
#include <sstream>
#include <stdexcept>
#include <string>
#include <tuple>
#include <vector>
using namespace std;
using U=uint64_t;
using Rows=array<unsigned,9>;
static int pop(unsigned x){int s=0;while(x){x&=x-1;++s;}return s;}

struct Graph{
    int n=0;
    Rows next{},prev{},strict{};
    void prep(){
        prev={}; strict=next;
        for(int k=0;k<n;++k)for(int i=0;i<n;++i)
            if((strict[i]>>k)&1u)strict[i]|=strict[k];
        for(int i=0;i<n;++i){
            if((strict[i]>>i)&1u)throw runtime_error("cycle");
            for(int j=0;j<n;++j)if((next[i]>>j)&1u){
                prev[j]|=1u<<i;
                for(int k=0;k<n;++k)
                    if(((strict[i]>>k)&1u)&&((strict[k]>>j)&1u))
                        throw runtime_error("redundant arc");
            }
        }
    }
    // A complete isomorphism invariant: lexicographically least full Hasse code
    // among tier-ordered labelings. Tiers are invariant and topologically ordered.
    U canon()const{
        array<int,9> height{};
        for(int k=0;k<n;++k)for(int i=0;i<n;++i)for(int j=0;j<n;++j)
            if((next[i]>>j)&1u)height[j]=max(height[j],height[i]+1);
        array<tuple<int,int,int,int>,9> sig{};array<int,9> ids{},order{};
        for(int i=0;i<n;++i){
            int neighbor_degrees=0;
            for(int j=0;j<n;++j)if((next[i]>>j)&1u)neighbor_degrees+=pop(prev[j]);
            sig[i]={height[i],pop(prev[i]),pop(next[i]),neighbor_degrees}; ids[i]=i;
        }
        sort(ids.begin(),ids.begin()+n,[&](int a,int b){return sig[a]<sig[b];});
        U best=numeric_limits<U>::max();
        auto dfs=[&](auto&& self,int j,unsigned used,U code)->void{
            if(j==n){best=min(best,code);return;}
            unsigned seen=0;
            for(int i=0;i<n;++i)if(!(used>>i&1u)&&sig[i]==sig[ids[j]]){
                // Identical rows and columns are interchangeable by a transposition.
                bool twin=false;
                for(int k=0;k<i;++k)if(((seen>>k)&1u)&&next[i]==next[k]&&prev[i]==prev[k])
                    twin=true;
                if(twin)continue;
                seen|=1u<<i;
                unsigned col=0;
                for(int k=0;k<j;++k)if((next[order[k]]>>i)&1u)col|=1u<<k;
                order[j]=i;self(self,j+1,used|(1u<<i),(code<<j)|col);
            }
        };
        dfs(dfs,0,0,0);
        return best;
    }
};

int main(){
    try{
        array<vector<Graph>,10> byn; string line;int N=0;
        while(getline(cin,line)){
            if(line.empty())continue;
            istringstream in(line);Graph p;int e;
            if(!(in>>p.n>>e)||p.n<1||p.n>9||e<0)throw runtime_error("bad row");
            for(int k=0;k<e;++k){
                string ab;if(!(in>>ab)||ab.size()!=2)throw runtime_error("bad arc");
                int a=ab[0]-'0',b=ab[1]-'0';
                if(a<0||b<0||a>=p.n||b>=p.n||((p.next[a]>>b)&1u))
                    throw runtime_error("arc out of range or duplicate");
                p.next[a]|=1u<<b;
            }
            string extra;if(in>>extra)throw runtime_error("extra field");p.prep();
            byn[p.n].push_back(p);N=max(N,p.n);
        }
        if(!N)throw runtime_error("empty input");
        byn[0].push_back(Graph{});
        cout<<"n catalogue_rows distinct_classes extensions_checked covered_classes\n";
        for(int n=1;n<=N;++n){
            set<U> want,hit;long long count=0;
            for(const auto &p:byn[n])if(!want.insert(p.canon()).second)
                throw runtime_error("duplicate isomorphism type at "+to_string(n));
            for(const auto &p:byn[n-1]){
                // The set of immediate predecessors of a new maximal element is
                // an arbitrary antichain, including empty. Every poset arises by
                // deleting one maximal element and reversing this construction.
                for(unsigned a=0;a<(1u<<p.n);++a){
                    bool ant=true;
                    for(int i=0;i<p.n && ant;++i)if(((a>>i)&1u)&&(a&p.strict[i]))ant=false;
                    if(!ant)continue;
                    ++count;Graph q=p;q.n++;
                    for(int i=0;i<p.n;++i)if((a>>i)&1u)q.next[i]|=1u<<p.n;
                    q.prep();U key=q.canon();
                    if(!want.count(key))throw runtime_error("missing extension at "+to_string(n));
                    hit.insert(key);
                }
            }
            if(want!=hit)throw runtime_error("catalogue differs from exhaustive extensions");
            cout<<n<<' '<<byn[n].size()<<' '<<want.size()<<' '<<count<<' '<<hit.size()<<endl;
        }
    }catch(const exception&e){cerr<<e.what()<<'\n'; return 1;}
}
