#pragma once
// Clean reconstruction after cloud rollback. New implementation, not prior byte stream.
// 0-based physical positions and closed windows. Geometry only, never a fee oracle.
#include <algorithm>
#include <functional>
#include <queue>
#include <stdexcept>
#include <tuple>
#include <utility>
#include <vector>
namespace cf_named {
using Window = std::pair<int,int>;
using Arc = std::pair<int,int>;

struct Native {
    int n, c;
    std::vector<Window> win;
    std::vector<std::vector<int>> out,in;
    std::vector<int> topo,rank;
    bool ok=true;
    Native(int slots,const std::vector<Window>& original,const std::vector<Arc>& edges):
        n(slots),c((int)original.size()),win(original),out(c),in(c),rank(c) {
        if(n<0) throw std::invalid_argument("negative slot count");
        if(c>n) ok=false;
        std::vector<int> deg(c);
        for(auto [u,v]:edges) {
            if(u<0||v<0||u>=c||v>=c) throw std::invalid_argument("arc id");
            out[u].push_back(v);in[v].push_back(u);++deg[v];
        }
        for(int v=0;v<c;++v) {
            if(win[v].first<0||win[v].second>=n||win[v].first>win[v].second) ok=false;
            if(!deg[v]) topo.push_back(v);
        }
        for(size_t p=0;p<topo.size();++p) {
            int u=topo[p];rank[u]=(int)p;
            for(int v:out[u]) {
                win[v].first=std::max(win[v].first,win[u].first+1);
                if(!--deg[v]) topo.push_back(v);
            }
        }
        if((int)topo.size()!=c) {ok=false;return;}
        for(auto it=topo.rbegin();it!=topo.rend();++it) {
            int u=*it;
            for(int v:out[u]) win[u].second=std::min(win[u].second,win[v].second-1);
            if(win[u].first>win[u].second) ok=false;
        }
    }
};

// Maximum matching of interval rows to available slots; -1 marks an unmatched row.
// tie_priority, if given, resolves equal deadlines by original topological rank.
// A full returned matching of jointly monotone windows is then topological.
inline std::vector<int> interval_edf(int n,const std::vector<Window>& rows,
                                     const std::vector<char>& avail={},
                                     const std::vector<int>& tie_priority={}) {
    if(n<0||(!avail.empty()&&(int)avail.size()!=n)||
       (!tie_priority.empty()&&tie_priority.size()!=rows.size()))
        throw std::invalid_argument("EDF dimensions");
    std::vector<std::vector<int>> at(n);std::vector<int> seat(rows.size(),-1);
    for(int j=0;j<(int)rows.size();++j) {
        auto [l,r]=rows[j];if(l<=r&&l>=0&&r<n) at[l].push_back(j);
    }
    using Entry=std::tuple<int,int,int>;
    std::priority_queue<Entry,std::vector<Entry>,std::greater<Entry>> pending;
    for(int t=0;t<n;++t) {
        for(int j:at[t]) pending.emplace(rows[j].second,tie_priority.empty()?j:tie_priority[j],j);
        while(!pending.empty()&&std::get<0>(pending.top())<t) pending.pop();
        if((avail.empty()||avail[t])&&!pending.empty()) {
            int j=std::get<2>(pending.top());pending.pop();seat[j]=t;
        }
    }
    return seat;
}
inline bool all_seated(const std::vector<int>& s) {
    return std::find(s.begin(),s.end(),-1)==s.end();
}

struct CanonicalExterior {
    int n;
    bool feasible=false;
    std::vector<Window> rows;     // per original exterior label
    std::vector<int> color;       // -1 pinned, otherwise 0..n-c-1
    CanonicalExterior(int slots,const std::vector<Window>& win,const std::vector<Arc>& arcs={}):
        CanonicalExterior(Native(slots,win,arcs)) {}
    explicit CanonicalExterior(const Native& g):n(g.n) {
        if(!g.ok)return;
        auto L=interval_edf(n,g.win,{},g.rank);if(!all_seated(L))return;
        std::vector<Window> mirror(g.c);
        std::vector<int> reverse_rank(g.c);
        for(int i=0;i<g.c;++i) {
            mirror[i]={n-1-g.win[i].second,n-1-L[i]};
            reverse_rank[i]=-g.rank[i];
        }
        auto rev=interval_edf(n,mirror,{},reverse_rank);if(!all_seated(rev))return;
        feasible=true;rows.resize(g.c);
        std::vector<int> next(n,-1),prev(n,-1);color.assign(n,-2);
        for(int i=0;i<g.c;++i) {
            int R=n-1-rev[i];rows[i]={L[i],R};
            next[L[i]]=R;prev[R]=L[i];if(R==L[i])color[R]=-1;
        }
        int col=0;
        for(int s=0;s<n;++s)if(prev[s]==-1) {
            for(int t=s;t!=-1;t=next[t])color[t]=col;
            ++col;
        }
    }
    // Exact interval-matching rank of the date-propagated exterior rows. Full rank
    // is equivalent to realizing all original labels with their DAG. At partial rank
    // it does not promise an arbitrary semantic notion of optional predecessor jobs.
    int rank(const std::vector<char>& avail) const {
        if(!feasible)throw std::logic_error("unrepresentable exterior");
        auto seat=interval_edf(n,rows,avail);
        return (int)std::count_if(seat.begin(),seat.end(),[](int t){return t>=0;});
    }
    // Exterior rows necessarily lost when the complete interval is reserved.
    int interval_shortage(int a,int b) const {
        if(!feasible||a<0||b>=n||b<a)throw std::invalid_argument("interval");
        int distinct=0;std::vector<char> seen(n,0);
        for(int t=a;t<=b;++t)if(color[t]>=0&&!seen[color[t]]) {
            seen[color[t]]=1;++distinct;
        }
        return b-a+1-distinct;
    }
};
} // namespace cf_named
