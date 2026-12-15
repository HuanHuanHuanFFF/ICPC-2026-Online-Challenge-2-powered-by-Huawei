// Sparse alternating cycles of successors. Changes a set of cuts across the
// whole route; the blocks between the chosen cuts keep their internal arcs.
#pragma once
#include "f13.hpp"

namespace blankf13 {
struct Cycles {
    static constexpr int DEP=20, LIST=40;
    const Problem &z;
    const int n;
    const Config cfg;
    int *seq;
    Time end;
    mt19937 rng{193121};
    struct Candidate {float w; int dest;};
    struct Bound {short l,h;};
    State val;
    Stats stats;
    I os[N],ps[N];
    int lo[N],hi[N];
    bitset<N> before[N], after[N];
    Candidate go[N][LIST];
    float weight[N][N], gain[N][N];
    Bound span[N][N];
    int cnt[N], path[DEP], count[DEP], plan[N];
    bool used[N]{};
    int root, depth;
    float slack,price;
    double scale;
    int best[DEP],bestD=0;
    double bestGain;
    Cycles(const Problem &w,int *a,Time until,Config c) :
        z(w),n(z.n),cfg(c),seq(a),end(until),val(z.eval(a)) {}

    void constraints(){
        for(int j=1;j<=n;++j){
            int u=seq[j];
            before[u]=z.pre[u];lo[u]=z.l[u];hi[u]=z.h[u];
            for(int i=1;i<j;++i) if(z.pre[u][seq[i]]){
                before[u]|=before[seq[i]];
                lo[u]=max(lo[u],lo[seq[i]]+1);
            }
            lo[u]=max(lo[u],int(before[u].count())+1);
        }
        for(int j=n;j>=1;--j){
            int u=seq[j];
            for(int i=j+1;i<=n;++i) if(before[seq[i]][u]){
                after[u].set(seq[i]);
                hi[u]=min(hi[u],hi[seq[i]]-1);
            }
            hi[u]=min(hi[u],n-int(after[u].count()));
        }
    }
    // Exact change in C when slot t is relocated to the gap just after k.
    inline I move(int t,int k) const {
        int u=seq[t];
        if(k<t) return I(z.o[u])*(ps[t-1]-ps[k])-I(z.p[u])*(os[t-1]-os[k]);
        return I(z.p[u])*(os[k]-os[t])-I(z.o[u])*(ps[k]-ps[t]);
    }
    inline double edge(int u,int v) const {
        return z.s[u][v]*.001-2e-6*scale*z.r[u][v];
    }
    void prep(int pass){
        scale=max(1.,val.d*.001);
        os[0]=ps[0]=0;
        float base[N];
        for(int i=0;i<=n;++i){
            int u=seq[i];
            if(i) os[i]=os[i-1]+z.o[u],ps[i]=ps[i-1]+z.p[u];
            base[i]=float(edge(u,seq[i+1]));
            int l=-n,h=n;
            for(int j=i+1;j<=n;++j){
                int v=seq[j];
                l=max(l,lo[v]-j); h=min(h,hi[v]-j);
                span[i][j]={short(l),short(h)};
            }
        }
        float ratio=pass%3==1?.8f:pass%3==2?.2f:.5f;
        price=cfg.hscale*(pass%4==1?.5f:pass%4==2?1.7f:1.f);
        float noise=pass<3?0.f:float(3+pass%7);
        const double multiplier=scale/z.budget;
        for(int i=0;i<=n;++i){
            int u=seq[i],nc=0;
            Candidate list[N];
            for(int j=0;j<=n;++j){
                int v=seq[j+1];
                weight[i][j]=1e8f;
                if(i==j||u==v) continue;
                if(!u){ if(lo[v]>1) continue; }
                else if(!v){ if(hi[u]<n) continue; }
                else if(lo[u]>=hi[v]||hi[u]+1<lo[v]||before[u][v]||(after[u]&before[v]).any()) continue;
                double change;
                if(!u) change=double(move(j+1,0));
                else if(!v) change=double(move(i,n));
                else{
                    int k=(i+j)/2;
                    I m1=move(i,j),m2=move(j+1,i);
                    I m3=move(i,k)+move(j+1,k);
                    if(i>j) m3-=I(z.o[u])*z.p[v]-I(z.o[v])*z.p[u];
                    change=double(min({m1,m2,m3}));
                }
                float g=float(edge(u,v));
                gain[i][j]=g-base[i];
                float pen=float(change*multiplier);
                pen=max(pen,-24.f);
                float w=ratio*base[i]+(1-ratio)*base[j]-g+price*pen;
                weight[i][j]=w;
                if(noise) w+=noise*(int(rng()%1025)-512)/512.f;
                list[nc++]={w,j};
            }
            int k=min(LIST,nc);
            partial_sort(list,list+k,list+nc,[](auto &x,auto &y){return x.w<y.w;});
            copy_n(list,k,go[i]); cnt[i]=k;
        }
    }
    // d cut positions; dest[t] is the index of the gap now following path[t].
    // Visit those intact blocks in their induced order, rejecting subtours.
    template<bool materialize=false>
    bool route(int d,double dg,const int *dest=nullptr) {
        int next[DEP],head=0;
        for(int i=0;i<d;++i){
            int h=0,k=n+1,x=path[i];
            for(int j=0;j<d;++j) if(x<path[j]&&path[j]<k) h=j+1,k=path[j];
            next[i]=h-1;
            if(x<path[head]) head=i;
        }
        int pos=path[head];
        I cur=os[pos],dc=0;
        if constexpr(materialize) copy_n(seq,n+2,plan);
        for(int e=1;e<d;++e){
            int t=dest?dest[head]:(head==d-1?0:head+1);
            if(next[t]<0) return false;
            head=next[t];
            int l=path[t],r=path[head];
            Bound b=span[l][r];int shift=pos-l;
            if(shift<b.l||shift>b.h) return false;
            dc+=(cur-os[l])*(ps[r]-ps[l]);
            cur+=os[r]-os[l];
            if constexpr(materialize) copy(seq+l+1,seq+r+1,plan+pos+1);
            pos+=r-l;
        }
        if constexpr(materialize) return true;
        double ub=dg-double(dc)*scale/z.budget;
        if(ub<=bestGain||val.c+dc>z.budget) return false;
        ++stats.children;
        route<true>(d,dg,dest);
        if(!z.valid(plan)) return false;
        auto c=z.eval(plan);
        double diff=(c.f(z.budget)-val.f(z.budget))*scale;
        if(diff>bestGain&&c.c<=z.budget){
            bestGain=diff;bestD=d;copy_n(path,d,best);
            return true;
        }
        return false;
    }
    void dfs(int d,int last,float w,float dg){
        if((d&1)&&d>=3&&w+weight[last][root]<=slack*2){
            ++stats.tried;
            route(d,dg+gain[last][root]);
        }
        if(d>=depth) return;
        int bound=min(cnt[last],count[d]);
        for(int i=0;i<bound;++i){
            auto [key,j]=go[last][i];
            if(w+key>slack) break;
            if(used[j]) continue;
            if(d+1==depth&&w+weight[last][j]+weight[j][root]>slack*2) continue;
            used[j]=true;path[d]=j;
            ++stats.groups;
            dfs(d+1,j,w+weight[last][j],dg+gain[last][j]);
            used[j]=false;
        }
    }
    Stats run(){
        constraints();
        iota(plan,plan+n+1,0);
        vector<int> roots(n+1);
        iota(roots.begin(),roots.end(),0);
        depth=clamp(cfg.len|1,3,15);
        int stale=0;
        for(int pass=0;Clock::now()<end;++pass){
            prep(pass);
            bestD=0;bestGain=1e-5;
            slack=cfg.anchor;
            if(pass%3==2) slack+=7;
            for(int d=1;d<depth;++d) count[d]=clamp(cfg.width-d+1,2,LIST);
            shuffle(roots.begin(),roots.end(),rng);
            int processed=0;
            for(int start:roots){
                root=path[0]=start;used[start]=true;
                dfs(1,start,0,0);
                used[start]=false;
                ++processed;
                if(Clock::now()>=end) break;
            }
            if(!bestD){++stale;continue;}
            copy_n(best,bestD,path);
            if(!route<true>(bestD,0)||!z.valid(plan)) break;
            auto newVal=z.eval(plan);
            if(newVal.f(z.budget)<=val.f(z.budget)||newVal.c>z.budget) break;
            if(cfg.verbose){
                fprintf(stderr,"pass %d/%d stale=%d gain=%g k=%d cuts",pass,processed,stale,bestGain,bestD);
                for(int i=0;i<bestD;++i) fprintf(stderr," %d",path[i]);
                fprintf(stderr,"\n");
            }
            val=newVal;copy_n(plan,n+2,seq);
            ++stats.wins;stats.seams+=bestD;stats.worst=max(stats.worst,bestD);
            stale=0;
        }
        return stats;
    }
};
inline Stats cycles(const Problem &z,int *a,Time until,Config c){
    auto p=new Cycles(z,a,until,c);
    auto stats=p->run();
    delete p;return stats;
}
}
