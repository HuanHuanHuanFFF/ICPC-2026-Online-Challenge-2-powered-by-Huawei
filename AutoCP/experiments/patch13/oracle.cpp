#define PATCH_ORACLE
#include "probe.cpp"
using namespace patch13;
constexpr int D=14;
double dp[1<<D][D];int via[1<<D][D];
ll pre[1<<D];
// Maximize log-tangent over all reassignments; hard budget is relaxed.
// Returns -INF if the arc at the proposed destination cannot be realized.
// lock=1 fixes both the arc and destination, lock=2 fixes the arc anywhere.
double optimal(const Engine &e,int lock,Match &opt){
    int k=e.k;
    if(k>D)abort();
    int all=(1<<k)-1;
    M accept[D]{};
    for(int s=0;s<k;s++){
        for(int i=0;i<k;i++)if(e.fits[i]&bit(s))accept[s]|=bit(i);
        if(lock==1){
            if(s==e.t)accept[s]&=bit(e.A);
            else if(s==e.t+1)accept[s]&=bit(e.B);
            else accept[s]&=~(bit(e.A)|bit(e.B));
        }
    }
    for(int mask=0;mask<=all;mask++)fill_n(dp[mask],k,-INF);
    for(int mask=0;mask<all;mask++){
        int s=popcount((unsigned)mask);
        if(mask)pre[mask]=pre[mask&(mask-1)]+len[e.id[low(mask)]];
        bool adj=s&&e.p[s-1]+1==e.p[s];
        M allowed=accept[s]&~M(mask);
        if(lock==2){
            if((mask&bit(e.A))&&!(mask&bit(e.B))){
                if(!adj)continue;
                allowed&=bit(e.B);
            }else allowed&=~bit(e.B);
        }
        double before=0;
        if(!adj&&s)before=*max_element(dp[mask],dp[mask]+k);
        if(before<=-INF)continue;
        for(M b=allowed;b;b&=b-1){
            int x=low(b),u=e.id[x],to=mask|(1<<x);
            double val=-INF;
            int prev=-1;
            if(!adj){
                if(s)prev=max_element(dp[mask],dp[mask]+k)-dp[mask];
                val=before+e.w(e.src.a[e.p[s]-1],u);
            }else for(int z=mask;z;z&=z-1){
                int i=low(z);double v=dp[mask][i]+e.w(e.id[i],u);
                if(v>val)val=v,prev=i;
            }
            if(val<=-INF)continue;
            if(s+1==k||e.p[s+1]!=e.p[s]+1)val+=e.w(u,e.src.a[e.p[s]+1]);
            ll c=(pre[mask]+e.prefix[s])*price[u]+len[u]*e.suffix[s];
            dp[to][x]=val-c/double(budget);via[to][x]=prev;
        }
    }
    int last=max_element(dp[all],dp[all]+k)-dp[all];
    if(dp[all][last]<=-INF)return -INF;
    double value=dp[all][last]+(e.src.cost-e.base)/double(budget)
        +(e.gain-e.src.quality)*e.inv-2e-6*(e.risk-e.src.risk);
    for(int j=k-1;j>=0;j--){
        opt.a[j]=last;int prev=via[all][last];
        all^=1<<last;last=prev;
    }
    Route r=e.make(opt);
    double check=(r.quality-e.src.quality)*e.inv-2e-6*(r.risk-e.src.risk)
        -(r.cost-e.src.cost)/double(budget);
    if(!rescue13::valid(r)||abs(check-value)>1.e-10)abort();
    return value;
}
void hallcheck(){
    int tests=0;
    for(int rep=0;rep<1200;rep++){
        Engine e;int k=e.k=2+rnd(7);
        Match m;
        M free=bit(k)-1;
        for(int i=0;i<k;i++){
            int l=rnd(i+1),r=i+rnd(k-i);
            e.fits[i]=bit(r+1)-bit(l);m.a[i]=i;
        }
        if(k>=4)free^=bit(rnd(k));
        while(free){
            for(int s:{low(free),high(free)}){
                M choices=0;int v[D],cnt=0;
                for(M z=free;z;z&=z-1)v[cnt++]=low(z);
                do{
                    bool ok=true;int j=0,f=-1;
                    for(M z=free;z;z&=z-1){
                        int i=low(z);int u=v[j++];
                        if(!(e.fits[m.a[u]]&bit(i))){ok=false;break;}
                        if(i==s)f=u;
                    }
                    if(ok)choices|=bit(f);
                }while(next_permutation(v,v+cnt));
                if(e.hall(m,free,s)!=choices)abort();
                ++tests;
            }
            int s=rnd(2)?high(free):low(free);
            int f=high(e.hall(m,free,s));
            if(!e.force(m,free,s,f,rnd(2)))abort();
            free^=bit(s);
        }
    }
    cerr<<"hall "<<tests<<'\n';
}
double pts(Route s){
    return 100.*s.quality/(qsum+100000.*(n-1))*exp(-s.cost/double(budget)-2.e-6*s.risk);
}
#ifndef PATCH_BOUND
int main(int argc,char **argv){
    if(argc==2){hallcheck();return 0;}
    init(argv[1],0);
    Engine e;e.reset(best);int samples=atoi(argv[2]),k=atoi(argv[3]);
    double base=pts(best);
    Route out[6];for(auto &r:out)r=best;
    auto test=[&](int index,Route r){
        if(r.cost>budget)return -1.;
        if(r.value()>out[index].value())out[index]=r;
        return pts(r)-base;
    };
    for(int i=0;i<samples;i++){
        if(!e.select(k,false))continue;
        Match opt,fix;
        double upper=optimal(e,false,opt),forced=optimal(e,true,fix);
        if(upper< -1.e-11||forced>upper+1.e-11)abort();
        double vg=test(0,e.make(opt)),vf=forced<=-INF?-1:test(1,e.make(fix));
        int hint=-1,arcs=0;
        double rank=-INF;
        for(int j=0;j<e.k-1;j++)if(e.p[j+1]==e.p[j]+1){
            int u=e.id[opt.a[j]],v=e.id[opt.a[j+1]];
            if(e.at[u]+1==e.at[v])continue;
            double z=e.w(u,v);
            ++arcs;
            if(z>rank)rank=z,hint=j;
        }
        auto rs=seed;
        auto trial=[&](int index,bool lock,bool stable){
            seed=rs;best=e.src;bestValue=e.src.value();
            e.st={};e.rebuild(lock,stable);
            if(index==2&&((forced>-INF)!=bool(e.st.matched)))abort();
            return test(index,best);
        };
        double original=trial(2,true,false),free=trial(3,false,false);
        double gift=0,stable=0;int init=0,term=0,paid=0;
        if(vg>1.e-10&&hint>=0){
            e.A=opt.a[hint];e.B=opt.a[hint+1];e.t=hint;
            gift=trial(4,true,false);
            if(!e.st.matched)abort();
            init=e.st.initial;term=e.st.terminal;paid=e.st.paid;
            stable=trial(5,true,true);
        }
        seed=rs;
        cerr<<setprecision(13)<<i<<' '<<upper<<' '<<forced<<' '<<vg<<' '<<vf<<' '
            <<original<<' '<<free<<' '<<arcs<<' '<<gift<<' '<<stable<<' '
            <<init<<' '<<term<<' '<<paid<<'\n';
    }
    for(auto &r:out)output(r);
}
#endif
