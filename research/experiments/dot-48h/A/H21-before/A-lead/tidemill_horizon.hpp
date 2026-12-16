#pragma once
// Research draft only. No main, no production edit. Not compiled or tested.
// Insert in the global namespace after the AL262 definitions of N,n,ll,V,
// anc,desc and cpu(). Call choose() only after Fray::solve has assigned rank.
// In particular, do not store a correction in the child's exact bill.
namespace TideFloor {
struct Horizon {
    int until=0;       // use correction through this many emitted tasks
    ll base=0;
    ll add[N]{};       // indexed by the current Fray Smith rank 1..n
    ll next(int time, int smithRank, ll from) const {
        return time<=until ? from+add[smithRank] : 0;
    }
};
inline Horizon choose(bool backwards,const int *rank,double deadline) {
    Horizon best;
    int l[N]{},r[N]{},o[N]{},p[N]{};
    ll a[N]{};
    for(int i=1;i<=n;++i) {
        l[i]=backwards ? n+1-V[i].r : V[i].l;
        r[i]=backwards ? n+1-V[i].l : V[i].r;
        o[i]=backwards ? V[i].p : V[i].o;
        p[i]=backwards ? V[i].o : V[i].p;
    }
    for(int H=n-1;H>0;--H) {
        bool event=false;
        // Price only pairs whose later task cannot be released until
        // after H, and whose directional premium is not already in must.
        for(int g=1;g<=n;++g) if(l[g]==H+1) {
            event=true;
            for(int i=1;i<=n;++i) if(l[i]<=H && r[i]>l[g] &&
                !(backwards?anc[i][g]:desc[i][g])) {
                ll loss=ll(o[i])*p[g]-ll(o[g])*p[i];
                if(loss>0) a[i]+=loss;
            }
        }
        if(!event) continue;
        if(cpu()>=deadline) break;
        int out[N]{},in[N]{},cnt=0;
        ll h[N]{},s[N]{};
        for(int i=1;i<=n;++i) if(l[i]<=H) {
            h[i]=a[i];
            for(int j:(backwards?V[i].pre:V[i].suc))
                if(l[j]<=H) { ++out[i]; ++in[j]; }
        }
        // Transfers use unmodified a[], never the accumulating h[].
        for(int i=1;i<=n;++i) if(l[i]<=H)
            for(int j:(backwards?V[i].pre:V[i].suc))
                if(l[j]<=H && a[i]>a[j]) {
                    ll f=(a[i]-a[j])/(2*std::max(out[i],in[j]));
                    h[i]-=f; h[j]+=f;
                }
        for(int i=1;i<=n;++i) if(l[i]<=H) s[cnt++]=h[i];
        if(cnt<H) continue; // infeasible relaxation; no claim on this prefix
        std::nth_element(s,s+H-1,s+cnt);
        ll theta=s[H-1],D=0;
        for(int j=0;j<H;++j) D+=s[j];
        if(D<=best.base) continue;
        best.until=H; best.base=D;
        for(int i=1;i<=n;++i) best.add[rank[i]]=l[i]<=H ?
            std::max(0LL,h[i]-theta)-a[i] : 0;
    }
    return best;
}
} // namespace TideFloor

