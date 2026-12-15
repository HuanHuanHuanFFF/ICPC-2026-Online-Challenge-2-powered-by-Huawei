// CF2291A: local excursion through infeasible orders. C++23. The prefix solver
// and feasibility fallback are v5. Build without LOCAL for stdin -> stdout.
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wreturn-type"
#define main v5_entry_soft13
#include "../../solvers/CF2291A-Legacy-Start-Unknown-V5.cpp"
#undef main
#pragma GCC diagnostic pop

namespace soft {
using U = uint64_t;
constexpr int W=64;
int mode=4;
double strength=1, heat=1, rounds=1;
struct Stats {
    ll zones=0, accepts=0, dirty=0, reopened=0, closed=0, hits=0, wins=0;
    ll winW=0,winP=0,moveW=0,moveP=0;
    double after=0, profit=0;
} stats;
double points(const Route& s) {
    return 100.*s.quality/max(1,qsum+100000*(n-1))*exp(-s.cost/double(budget)-2e-6*s.risk);
}
// Region [first+1,first+h] with 1..h locally renumbered jobs. A job
// outside never crosses a job inside, so only induced precedences matter.
struct Zone {
    int first,h, job[W+2],id[N],L[W+2],R[W+2];
    U pre[W+2],nxt[W+2],used[W+2];
    int seq[W+2],loc[W+2],o[W+2],p[W+2];
    double w[W+2][W+2],bias[W+2],wt[W+2],costUnit;
    ll cost;
    int win,inv,tmp[W+2];
    double value,leader,temp,fee;
    int chosen[4],cw,ci;
    ll dc;
    double top,delta;
    bool soft, seenW, seenP;
    static int bad(int x,int l,int r){
        int d=max(l-x,x-r);
        return d>0 ? d+1 : 0;
    }
    void update(int a,int b) {
        for(int t=a;t<=b;t++) {
            int x=seq[t];
            loc[x]=t;
            used[t]=used[t-1] | (U(1)<<x);
            o[t]=o[t-1]+int(len[job[x]]);
            p[t]=p[t-1]+int(price[job[x]]);
        }
        for(int t=a-1;t<=b;t++) {
            wt[t]=w[seq[t]][seq[t+1]];
            int x=seq[t],y=seq[t+1];
            bias[t]=globalSearch::loss[job[x]][job[y]]/edgeScale;
            if((t && (t<L[x] || t>R[x] || (pre[x]&~used[t]))) ||
               (t<h && (t+1<L[y] || t+1>R[y] || (nxt[y]&used[t]))))bias[t]=INF;
        }
    }
    void init(int left,int width,bool allow) {
        first=left;h=width; soft=allow;
        cost=best.cost;
        costUnit=1.0/(budget*edgeScale);
        double q=1.0/max(1,best.quality);
        fill(id,id+n+1,0);
        for(int t=0;t<=h+1;t++) {
            job[t]=best.a[first+t];seq[t]=t;
            if(t>0 && t<=h)id[job[t]]=t;
        }
        for(int t=0;t<=h+1;t++) {
            int x=job[t]; L[t]=lo[x]-first;R[t]=hi[x]-first;
            pre[t]=nxt[t]=0;
            if(t>0 && t<=h) {
                for(int y:pred[x]) if(id[y])pre[t]|=U(1)<<id[y];
                for(int y:succ[x]) if(id[y])nxt[t]|=U(1)<<id[y];
            }
            for(int v=1;v<=h+1;v++){
                const Edge e=edge[x][job[v]];
                w[t][v]=(e.gain*q-e.risk*2e-6)/edgeScale;
            }
        }
        o[0]=p[0]=0;used[0]=0;
        win=inv=0;value=leader=0;
        seenW=seenP=false;
        update(1,h);
    }
    // Number of new minus removed inverted direct precedences if we
    // exchange adjacent ranges x=(i,j], y=(a,b]. Endpoints are cuts.
    int cross(int i,int j,int a,int b) const {
        if(i==j || a==b)return 0;
        int d=0;
        if(j-i<=b-a) {
            U y=used[b]^used[a];
            for(int t=i+1;t<=j;t++) {
                int x=seq[t];
                if(nxt[x]&y)d+=__builtin_popcountll(nxt[x]&y);
                if(pre[x]&y)d-=__builtin_popcountll(pre[x]&y);
            }
        } else {
            U y=used[j]^used[i];
            for(int t=a+1;t<=b;t++) {
                int x=seq[t];
                if(pre[x]&y)d+=__builtin_popcountll(pre[x]&y);
                if(nxt[x]&y)d-=__builtin_popcountll(nxt[x]&y);
            }
        }
        return d;
    }
    int shift(int l,int r,int d) const {
        int v=0;
        if(!d)return 0;
        for(int t=l+1;t<=r;t++) {
            int x=seq[t];
            v+=bad(t+d,L[x],R[x]);
            if(win) v-=bad(t,L[x],R[x]);
        }
        return v;
    }
    // A M B -> B M A. New violations are priced exactly; skipping the
    // penalty gives an upper bound and saves checks on most proposals.
    template<bool adjacent>
    inline void offer(int i,int j,int k,int r) {
        int a=seq[i+1], b=seq[k+1];
        if(!soft && (L[b]>i+1 || R[seq[j]]<r))return;
        double gain=w[seq[i]][b]+w[seq[j]][seq[r+1]]-wt[i]-wt[j]-wt[r];
        if constexpr(adjacent) gain+=w[seq[r]][a];
        else gain+=w[seq[k]][a]+w[seq[r]][seq[j+1]]-wt[k];
        ll oa=o[j]-o[i],pa=p[j]-p[i], ob=o[r]-o[k],pb=p[r]-p[k];
        ll c=ob*pa-pb*oa;
        if constexpr(!adjacent)c+=(o[k]-o[j])*(pa-pb)+(p[k]-p[j])*(ob-oa);
        if(cost+c>budget)return;
        gain-=c*costUnit;
        double z=gain+temp*globalSearch::gumbel[rnd(16384)];
        if(z<=top)return;
        int v=win+shift(i,j,r-j)+shift(k,r,i-k);
        if constexpr(!adjacent)v+=shift(j,k,r-k-j+i);
        if(z-v*fee<=top)return;
        int d=inv+cross(i,j,k,r);
        if constexpr(!adjacent)d+=cross(i,j,j,k)+cross(j,k,k,r);
        z-=(v+5*d)*fee;
        if(z<=top || (!soft && (v||d)))return;
        chosen[0]=i; chosen[1]=j; chosen[2]=k; chosen[3]=r;
        top=z;delta=gain;dc=c; cw=v;ci=d;
    }
#ifdef AUDIT
    void audit() {
        Route s=best;int v=0,d=0;
        U m=0;
        for(int t=1;t<=h;t++) {
            int x=seq[t];assert(!(m>>x&1));m|=U(1)<<x;
            assert(m==used[t] && loc[x]==t);
            s.a[first+t]=job[x];
            v+=bad(t,L[x],R[x]);
            for(int y:pred[job[x]])d+=id[y] && loc[id[y]]>=t;
        }
        s.measure();
        assert(v==win && d==inv && cost==s.cost);
    }
#endif
    void apply() {
        int i=chosen[0],j=chosen[1],k=chosen[2],r=chosen[3];
        int *to=copy(seq+k+1,seq+r+1,tmp);
        to=copy(seq+j+1,seq+k+1,to);
        to=copy(seq+i+1,seq+j+1,to);
        copy(tmp,to,seq+i+1);
        update(i+1,r);
        bool old=win||inv;
        win=cw;inv=ci;
        value+=delta;cost+=dc;
        stats.accepts++;
        stats.dirty+=bool(win||inv);
        stats.reopened+=!old && (win||inv);
        stats.closed+=old && !win && !inv;
        stats.moveW+=win>0;stats.moveP+=inv>0;
        seenW|=win>0;seenP|=inv>0;
#ifdef AUDIT
        audit();
#endif
        if(!win && !inv && value>leader+1e-10) {
            Route s=best;
            for(int t=1;t<=h;t++)s.a[first+t]=job[seq[t]];
            s.measure();
            if(s.cost==cost && s.value()>bestValue) {
                leader=value;
                double up=points(s)-points(best);
                stats.profit+=up;
                if(seenW||seenP)stats.after+=up;
                stats.hits++;stats.winW+=seenW;stats.winP+=seenP;
                record(s);
            }
        }
    }
    int weak() const {
        int a=rnd(h+1);
        int cnt=(win||inv)?6:rnd(4);
        while(cnt--) {
            int b=rnd(h+1);
            if(bias[b]>bias[a])a=b;
        }
        return a;
    }
    void step() {
        int u=weak(), v=rnd(h);
        if(v>=u)v++;
        top=temp*globalSearch::gumbel[rnd(16384)]-fee*(win+5*inv);
        chosen[0]=-1;
        if(rnd(6)<5) {
            // Fix one half-link u -> v+1; resample its third cut.
            if(rnd(2)) {
                for(int t=0;t<4;t++) {
                    int y=rnd(h+1);
                    if(y!=u && w[seq[u]][seq[y+1]]-wt[y]*.5 > w[seq[u]][seq[v+1]]-wt[v]*.5)v=y;
                }
            }
            if(u<v) {
                for(int i=0;i<u;i++)offer<true>(i,u,u,v);
                for(int r=v+1;r<=h;r++)offer<true>(u,v,v,r);
            } else {
                for(int j=v+1;j<u;j++)offer<true>(v,j,j,u);
            }
        } else {
            if(u>v)swap(u,v);
            if(v-u<3)return;
            int l=1+rnd(min(4,(v-u-1)/2));
            int r=rnd(2)?l:1+rnd(min(4,(v-u-1)/2));
            offer<false>(u,u+l,v-r,v);
        }
        if(chosen[0]>=0)apply();
    }
    void walk(int steps,double warm,double fee0) {
        double before=bestValue;
        stats.zones++;
        for(int seg=0;seg<16;seg++) {
            double f=seg/15.;
            temp=warm*(1.-.965*f);
            fee=soft ? (seg<13 ? fee0*(1.+f*f*5) : 2.+(seg-13)*4.) : 100;
            for(int it=0;it<steps;it++)step();
        }
        stats.wins+=bestValue>before;
    }
} z;
void run(double until,bool allow) {
    while(elapsed()<until) {
        int h=min(n,19+rnd(42));
        int l=rnd(n-h+1);
        z.init(l,h,allow);
        double t=(0.25+0.001*rnd(340))*heat;
        double f=(.055+.001*rnd(145))*strength;
        z.walk(max(1,int(h*(2+rnd(6))*rounds)),t,f);
    }
}
void report() {
#ifdef LOCAL
    auto &s=stats;
    cerr<<fixed<<setprecision(10)<<"score="<<points(best)<<" t="<<elapsed()<<" zones="<<s.zones
        <<" wins="<<s.wins<<" hits="<<s.hits<<" plus="<<s.profit<<" after="<<s.after
        <<" accepts="<<s.accepts<<" dirty="<<s.dirty<<" enter="<<s.reopened<<" close="<<s.closed
        <<" window="<<s.moveW<<" inv="<<s.moveP<<" winW="<<s.winW<<" winP="<<s.winP<<"\n";
#endif
}
}
#include "drop.h"
#include "stitch.inc"
namespace soft {
void tail(double until) {
    if(mode==-1)return;
    if(mode==3) return drop::run(until);
    if(mode==4 || mode==5)return stitch::run(until,mode==4);
    if(mode==8)return stitch::run(until,true,true);
    if(mode==9) {
        double open=clamp((double(globalSearch::numArcs)/n/(n-1)-.40)/.54,0.,1.);
        double t=elapsed(),span=until-t;
        if(open>0)circuits::search(t+.28*open*span);
        stitch::run(until);
        return;
    }
    if(mode==6 || mode==7) {
        double open=clamp((double(globalSearch::numArcs)/n/(n-1)-.40)/.54,0.,1.);
        double t=elapsed(),span=until-t;
        circuits::search(t+span*(.07+.30*open));
        run(t+span*(.38+.14*open),mode==6);
        relink::search(until);
        return;
    }
    if(mode==0) {
        double free=double(globalSearch::numArcs)/n/(n-1);
        double open=clamp((free-.40)/.54,0.,1.);
        circuits::search(elapsed()+(until-elapsed())*(.03+.24*open)/(.31+.11*open));
        relink::search(until);
    } else run(until,mode!=2);
}
void solve13(double seconds) {
    if(n<=10) {
        enumerate(1,0,0,fixedCost,accumulate(price+1,price+n+1,0LL));
        return;
    }
    timeLimit=min(seconds,.4+.034*n);
    prepare();
    for(int m=0;m<5;m++)for(bool rev:{false,true})construct(rev,m);
    bool fixed=true;
    for(int x=1;x<=n;x++)if(lo[x]<hi[x])fixed=false;
    if(fixed)return;
    if(best.cost>budget && n<=20)minimumCost();
    if(best.cost>budget)bandDP(cheapest,5,true);
    for(int run=0;best.cost>budget && elapsed()<timeLimit;run++){
        anneal(cheapest,min(timeLimit,elapsed()+.20),costScale*(run%2?9:2),0,true);
        if(best.cost>budget)bandDP(cheapest,6,true);
    }
    if(best.cost>budget)return;
    double start=elapsed(),span=timeLimit-start;
    if(span<.12)return;
    globalSearch::priceArcs();
    chainPath::solve(false,76,start+.08*span);
    chainPath::solve(true,76,start+.16*span);
    double free=double(globalSearch::numArcs)/n/(n-1);
    double open=clamp((free-.40)/.54,0.,1.);
    start=elapsed();span=timeLimit-start;
    if(span<=0)return;
    auto until=[&](double f){return start+span*f;};
    double end=until(.69-open*.11);
    cur=best;
    auto band=[]{
        Route s=cur;
        bandDP(best,5,false);
        cur=s;
    };
    pivot::run(until(.34-open*.06),0,start,end);
    band();
    pivot::run(until(.56-open*.09),1,start,end);
    band();
    pivot::run(end,2,start,end);
#ifdef LOCAL
    cerr<<std::fixed<<setprecision(10)<<"pivot="<<points(best)<<" t="<<elapsed()<<" free="<<free<<"\n";
#endif
    tail(timeLimit);
}
}
int main(int argc,char** argv) {
    readInput();
    double seconds=4.2;
#ifdef LOCAL
    if(argc>=2)soft::mode=atoi(argv[1]);
    if(argc>=3)seconds=atof(argv[2]);
    if(argc>=4)soft::heat=atof(argv[3]);
    if(argc>=5)soft::strength=atof(argv[4]);
    if(argc>=6)soft::rounds=atof(argv[5]);
    if(argc>=7){
        prepare();
        ifstream in(argv[6]);
        Route s;
        for(int i=1;i<=n;i++){in>>s.a[i];assert(in);}
        s.measure();record(s);assert(s.cost<=budget);
        globalSearch::priceArcs();
        cerr<<fixed<<setprecision(10)<<"warm="<<soft::points(best)<<" t="<<elapsed()<<"\n";
        timeLimit=elapsed()+seconds;
        soft::tail(timeLimit);
    } else
#endif
    soft::solve13(seconds);
    soft::report();
    auto &s=best.cost<=budget?best:cheapest;
    for(int i=1;i<=n;i++)cout<<s.a[i]<<(i==n?'\n':' ');
}
