// Local path forest. One absent arc is lent its assignment regret.
// Expose one extra cut, enumerate feasible orders ONCE, and use the same
// permutation for both possible exchanges of mandatory edges.
namespace grove {
using U=uint64_t;
constexpr int W=62,M=8,B=7;
struct Routelet {
    int a[W+2],gap[M];
    ll cost;
    double value;
    U hash;
};
struct Branch {
    double rank;
    Routelet path;
};
struct Piece {
    U ids,req;
    ll o,p;
    int l,r,low,high;
};
long long scanned,states,merged,expanded,accepted,deep,tried;
int pricingQuality;
struct Grove {
    int base,w,k,maxSteps,size;
    int withHash;
    double discount,jitter,temp,cutoff;
    U ident[N],need[N];
    int follow[N],strict;
    U seen[64];
    Branch queue[B];
    Routelet parent,answer;
    Piece pre[W+1],post[W+1],whole[M],part[M];
    ll vol[W+1];
    int pi[M],split;
    float credit[M];
    U partial;
    double bestGain;
    int nseen;
    inline U edgeKey(int x,int y) const{
        U v=globalSearch::fingerprint[x]+0x9e3779b97f4a7c15ULL*globalSearch::fingerprint[y];
        v=(v^(v>>30))*0xbf58476d1ce4e5b9ULL;
        return v^(v>>27);
    }
    inline void add(Piece &a,int i){
        int x=parent.a[i];
        a.low=max(a.low,lo[x]-base-i);
        a.high=min(a.high,hi[x]-base-i);
        a.o+=len[x];a.p+=price[x];
        a.ids|=ident[x];a.req|=need[x];
    }
    // b[j] runs from the first to the last node of piece j (inclusive).
    // Prefix 0 and suffix k+1, possibly empty, contain the outside anchors.
    inline void prepareParts(){
        vol[0]=0;
        int a=0;
        for(int h=0;h<=k;++h){
            int b=h<k?parent.gap[h]:w;
            Piece p{0,0,0,0,a+1,a,-n,n};
            pre[a]=p;
            for(int j=a+1;j<=b;++j){
                int x=parent.a[j];
                vol[j]=vol[j-1]+len[x];
                add(p,j);p.r=j;pre[j]=p;
            }
            whole[h]=p;
            p={0,0,0,0,b+1,b,-n,n};
            post[b]=p;
            for(int j=b;j>a;--j){
                add(p,j);p.l=j;post[j-1]=p;
            }
            a=b;
        }
    }
    inline void materialize(Routelet &dst,int keep,ll cost,double gain,U key){
        dst.cost=cost;dst.value=gain;dst.hash=key;
        int pos=0,b=0;
        dst.a[0]=parent.a[0];
        dst.a[w+1]=parent.a[w+1];
        for(int j=0;j<=k+1;++j){
            const Piece &p=part[pi[j]];
            for(int i=p.l;i<=p.r;++i)dst.a[++pos]=parent.a[i];
            if(j<=k && j!=keep)dst.gap[b++]=pos;
        }
#ifdef GROVE_CHECK
        assert(b==k&&pos==w);
        Route rr=cur;
        copy_n(dst.a+1,w,rr.a.begin()+base+1);
        rr.measure();
        assert(rr.cost==dst.cost && rescue13::valid(rr));
        double x=(rr.quality-cur.quality)/double(max(1,pricingQuality))-2e-6*(rr.risk-cur.risk)
                   -(rr.cost-cur.cost)/double(budget);
        assert(abs(x/edgeScale-gain)<.001);
#endif
    }
    inline void offer(int keep,ll cost,double gain,float owed){
        double rank=gain+discount*owed+jitter*globalSearch::gumbel[rnd(16384)];
        if(rank<cutoff-.5 || (size==B && rank<=queue[B-1].rank))return;
        int x=parent.a[part[pi[keep]].r],y=parent.a[part[pi[keep+1]].l];
        U key=partial^edgeKey(x,y);
        if(withHash){
            for(int j=0;j<nseen;++j)if(seen[j]==key){++merged;return;}
        }
        int slot=size;
        if(withHash)for(int j=0;j<size;++j)if(queue[j].path.hash==key){
            ++merged;
            if(queue[j].rank>=rank)return;
            slot=j;break;
        }
        if(slot==size && size<B)++size;
        slot=min(slot,B-1);
        while(slot && queue[slot-1].rank<rank){
            queue[slot]=queue[slot-1];--slot;
        }
        queue[slot].rank=rank;
        materialize(queue[slot].path,keep,cost,gain,key);
    }
    inline void leaf(ll cost,double gain){
        if(cost>budget)return;
        ++scanned;
        int from=0,to=0;
        for(int j=0;j<=k;++j){
            if(pi[j]==split)from=j;
            if(pi[j+1]==split+1)to=j;
        }
        if(from==to)return; // the split did not modify the forest
        ++states;
        if(gain>bestGain){
            bestGain=gain;
            materialize(answer,from,cost,gain,0);
        }
        float both=0;
        for(int i=0;i<=k;++i)if(i!=from && i!=to)both=max(both,credit[i]);
        offer(from,cost,gain,max(both,credit[to]));
        offer(to,cost,gain,max(both,credit[from]));
    }
    inline void order(int j,int rem,U have,int at,ll out,ll cost,double gain){
        int tail=parent.a[part[pi[j-1]].r];
        if(!rem){
            int z=part[k+1].l,head=parent.a[z];
            if(strict && pi[j-1]!=k && follow[tail]==head)return;
            auto arc=defect::tab[tail][head];
            credit[k]=arc.credit;
            leaf(cost,gain+(arc.value-defect::tab[parent.a[z-1]][head].value));
            return;
        }
        for(int mask=rem;mask;mask&=mask-1){
            int i=__builtin_ctz(mask);
            const Piece &p=part[i];
            int shift=at-p.l;
            if(shift<p.low || shift>p.high || (p.req&~(p.ids|have)))continue;
            int head=parent.a[p.l];
            if(strict && pi[j-1]+1!=i && follow[tail]==head)continue;
            ll dc=(out-vol[p.l-1])*p.p;
            auto arc=defect::tab[tail][head];
            double dg=(arc.value-defect::tab[parent.a[p.l-1]][head].value)-dc*defect::unitCost;
            pi[j]=i;credit[j-1]=arc.credit;
            order(j+1,rem^(1<<i),have|p.ids,at+p.r-p.l+1,out+p.o,cost+dc,gain+dg);
        }
    }
    void expand(){
        ++expanded;
        prepareParts();
        pi[0]=0;pi[k+1]=k+1;
        for(int h=0;h<=k;++h){
            for(int i=0;i<h;++i)part[i]=whole[i];
            for(int i=h+1;i<=k;++i)part[i+1]=whole[i];
            split=h;
            int a=h?parent.gap[h-1]+1:0;
            int b=h<k?parent.gap[h]-1:w;
            for(int z=a;z<=b;++z){
                part[h]=pre[z];part[h+1]=post[z];
                partial=parent.hash^edgeKey(parent.a[z],parent.a[z+1]);
                order(1,(2<<k)-2,part[0].ids,part[0].r+1,part[0].o,parent.cost,parent.value);
            }
        }
    }
    void walk(int steps,int gaps,int width,int sample,double heat,int dedup){
        ++tried;
        maxSteps=steps;temp=heat;withHash=dedup&1;strict=dedup>1;
        discount=.76+.027*rnd(10);
        jitter=.025+.18*heat;
        cutoff=-temp*noise[rnd(16384)];
        w=min(n,width);k=gaps;
        int h=rnd(n+1);
        auto bad=[](int t){return defect::tab[cur.a[t]][cur.a[t+1]].credit;};
        for(int i=0;i<sample;++i){int q=rnd(n+1);if(bad(q)>bad(h))h=q;}
        base=clamp(h-w/2+rnd(max(1,w/3))-w/6,0,n-w);
        auto &a=parent.a;
        copy_n(cur.a.begin()+base,w+2,a);
        for(int j=0;j<=w;++j)follow[a[j]]=a[j+1];
        for(int i=1;i<=w;++i)ident[a[i]]=1ULL<<(i-1);
        for(int i=1;i<=w;++i){
            U m=0;
            for(int x:pred[a[i]])if(base<pos[x]&&pos[x]<=base+w)m|=ident[x];
            need[a[i]]=m;
        }
        parent.value=0;parent.hash=0;parent.cost=cur.cost;
        int cnt=0;
        auto put=[&](int cut){
            if(cut<base||cut>base+w)return;
            for(int i=0;i<cnt;++i)if(parent.gap[i]==cut-base)return;
            parent.gap[cnt++]=cut-base;
        };
        put(h);
        defect::Selector<true> s{discount,jitter,0,{},{}};
        auto test=[&](int p,int q,int r){if(p>=base&&r<=base+w)s(p,q,r);};
        defect::neighbors(h,w/2,test);
        const auto &e=s.branch[0];
        if(e.rank>-INF/2){
            put(e.p);put(e.q);put(e.r);
        }
        while(cnt<k)put(base+rnd(w+1));
        sort(parent.gap,parent.gap+k);
        size=nseen=0;
        bestGain=-INF;
        int improved=0;
        for(int it=0;it<maxSteps;++it){
            seen[nseen++]=parent.hash;
            double old=bestGain;
            expand();
            if(bestGain>old)improved=it;
            if(bestGain>1e-5||!size)break;
            parent=queue[0].path;
            --size;
            for(int i=0;i<size;++i)queue[i]=queue[i+1];
        }
        if(bestGain>cutoff){
            ++accepted;deep+=improved>0;
            copy_n(answer.a+1,w,cur.a.begin()+base+1);
            cur.measure();
            refresh(base+1,base+w);
            record(cur);
        }
    }
};

void run(double until,int steps,int gaps,int width,int dedup){
    static Grove g;
    cur=best;refresh(1,n);
    defect::priceEdges(pricingQuality=cur.quality);
    double start=elapsed();
    for(double t=start;t<until;t=elapsed()){
        double temp=.22*exp(-2.25*(t-start)/(until-start));
        g.walk(steps,gaps,width,rnd(6),temp,dedup);
    }
}
}
