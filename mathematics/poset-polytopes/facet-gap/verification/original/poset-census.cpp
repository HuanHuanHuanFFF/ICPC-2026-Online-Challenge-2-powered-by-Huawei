// Exhaustive check of Theorem 10, arXiv:2405.17646, on 1..9 vertices.
// g++ -std=c++17 -O3 poset-census.cpp -o census && ./census
// Optional: ./census --list > witnesses.txt   (all size-eight failures as cover lists)
// Vertices are numbered from 0. Counts are of abstract posets, not labelled
// posets or marked pairs. A dual counts separately unless isomorphic.
// An inclusion-maximal antichain has no proper antichain superset.
// A maximum antichain has the largest cardinality among all antichains.
#include <algorithm>
#include <array>
#include <iostream>
#include <map>
#include <set>
#include <string>
#include <vector>
#include <utility>
using namespace std;
using Order = array<int,9>; // down[v] = bit set of all vertices strictly below v
int bit(int i) { return 1 << i; }
int sizeOf(int x) { return __builtin_popcount((unsigned)x); }
Order reverseOf(int n, const Order& down) {
    Order up{};
    for(int v=0;v<n;v++) for(int w=0;w<n;w++)
        if(down[v]&bit(w)) up[w]|=bit(v);
    return up;
}
// Sort vertices by (#strict predecessors, #strict successors), which is
// isomorphism-invariant and puts every predecessor before its successors.
// Enumerate ALL choices within tied groups and minimize the complete
// predecessor matrix. At depth i, all entries of row i are already known.
// Two matrices with equal canonical codes exhibit an order isomorphism.
Order canonical(int n, const Order& down) {
    Order up=reverseOf(n,down), color{}, group{}, order{}, rows{}, best{};
    for(int i=0;i<n;i++) color[i]=10*sizeOf(down[i])+sizeOf(up[i]);
    Order sorted=color;
    sort(sorted.begin(),sorted.begin()+n);
    for(int i=0;i<n;i++) for(int j=0;j<n;j++)
        if(sorted[i]==color[j]) group[i]|=bit(j);
    best.fill(1024);
    auto visit=[&](auto&& self,int i,int used)->void {
        if(i==n) {best=min(best,rows);return;}
        for(int mask=group[i]&~used;mask;mask&=mask-1) {
            int v=__builtin_ctz((unsigned)mask);
            order[i]=v;
            rows[i]=0;
            for(int j=0;j<i;j++) if(down[v]&bit(order[j])) rows[i]|=bit(j);
            if(!lexicographical_compare(best.begin(),best.begin()+i+1,
                                         rows.begin(),rows.begin()+i+1))
                self(self,i+1,used|bit(v));
        }
    };
    visit(visit,0,0);
    return best;
}
struct Counts {
    int antichains=0, badUpper=0, badLower=0, badMaximum=0, badPure=0, badBoth=0;
    map<int,int> byEdges;
};
void check(int n, const Order& down, Counts& stats, bool list) {
    Order up=reverseOf(n,down), succ{}, pred{}, d{}, u{}, shortest{}, longest{};
    int edges=0, minima=0, maxima=0, chains=0, shortLen=n, longLen=0;
    for(int i=0;i<n;i++) for(int j=i+1;j<n;j++)
        if((down[j]&bit(i)) && !(up[i]&down[j])) {
            pred[j]|=bit(i);succ[i]|=bit(j);edges++;
        }
    for(int i=0;i<n;i++){
        if(!pred[i]) { minima++; d[i]=1;shortest[i]=longest[i]=1; }
        else shortest[i]=n;
        for(int j=0;j<i;j++) if(pred[i]&bit(j)) {
            d[i]+=d[j];
            shortest[i]=min(shortest[i],shortest[j]+1);
            longest[i]=max(longest[i],longest[j]+1);
        }
        if(!succ[i]) {
            maxima++; chains+=d[i];
            shortLen=min(shortLen,shortest[i]);longLen=max(longLen,longest[i]);
        }
    }
    for(int i=n-1;i>=0;i--){
        if(!succ[i]) u[i]=1;
        for(int j=i+1;j<n;j++) if(succ[i]&bit(j)) u[i]+=u[j];
    }
    const int gap=n+chains-minima-maxima-edges;
    int width=0, badWidth=0;
    vector<pair<int,int>> failed;
    bool lowerFailed=false;
    for(int a=1;a<bit(n);a++){
        int seen=a, lo=0, hi=0;
        bool antichain=true;
        for(int mask=a;mask;mask&=mask-1) {
            int v=__builtin_ctz((unsigned)mask);
            if(down[v]&a){antichain=false;break;}
            seen|=up[v]|down[v];
            lo+=(d[v]-1)*(u[v]-1);
            hi+=d[v]*u[v]-1; // Never substitute chains - |A| here.
        }
        // Every outside vertex must be comparable with a member of A.
        if(!antichain || seen!=bit(n)-1) continue;
        stats.antichains++;
        width=max(width,sizeOf(a));
        if(lo>gap) lowerFailed=true;
        if(hi>=gap) continue;
        badWidth=max(badWidth,sizeOf(a));
        if(list && n==8) failed.emplace_back(a,hi);
    }
    for(auto [a,hi]:failed){
            cout<<"covers:";
            for(int i=0;i<n;i++) for(int j=i+1;j<n;j++)
                if(succ[i]&bit(j)) cout<<" "<<i<<"<"<<j;
            cout<<" A:";
            for(int i=0;i<n;i++) if(a&bit(i)) cout<<" "<<i;
            cout<<" gap="<<gap<<" upper="<<hi<<" missed="<<chains-hi-sizeOf(a)
                <<" edges="<<edges<<" pure="<<(shortLen==longLen)
                <<" width="<<width<<" maximum="<<(sizeOf(a)==width)<<"\n";
    }
    if(lowerFailed) stats.badLower++;
    if(badWidth){
        stats.badUpper++;
        stats.byEdges[edges]++;
        if(badWidth==width) stats.badMaximum++;
        if(shortLen==longLen && badWidth==width) stats.badBoth++;
        if(shortLen==longLen) stats.badPure++; // all maximal chains equally long
    }
}
int main(int argc,char** argv) {
    bool list=argc==2 && string(argv[1])=="--list";
    // OEIS A000112 used solely as a cross-check, never to prune.
    const int expected[]={1,1,2,5,16,63,318,2045,16999,183231};
    set<Order> layer{Order{}};
    cout<<"n posets maximal-antichains upper-fail lower-fail upper-fail-at-maximum upper-fail-pure upper-fail-both [covers:posets]\n";
    for(int n=1;n<=9;n++){
        set<Order> next;
        // Deleting any maximal point leaves a smaller poset. Its strict
        // predecessors form an ideal there. Conversely adding a new maximal
        // point above any ideal always gives a poset. This covers every class.
        for(auto p:layer) for(int ideal=0;ideal<bit(n-1);ideal++){
            bool ok=true;
            for(int i=0;i<n-1;i++) if((ideal&bit(i)) && (p[i]&~ideal)){ok=false;break;}
            if(!ok) continue;
            p[n-1]=ideal;
            next.insert(canonical(n,p));
        }
        layer.swap(next);
        if((int)layer.size()!=expected[n]){cerr<<"Count mismatch at n="<<n<<endl;return 1;}
        Counts stats;
        for(const auto& p:layer) check(n,p,stats,list);
        cout<<n<<" "<<layer.size()<<" "<<stats.antichains<<" "<<stats.badUpper
            <<" "<<stats.badLower<<" "<<stats.badMaximum<<" "<<stats.badPure<<" "<<stats.badBoth;
        for(auto [e,c]:stats.byEdges) cout<<" "<<e<<":"<<c;
        cout<<endl;
    }
}
