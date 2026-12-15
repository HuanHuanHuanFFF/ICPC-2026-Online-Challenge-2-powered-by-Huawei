#pragma once
// Entire-route dynamic tiling. Each atom is 1 unchanged task, AB -> BA,
// or A M B -> B M A for nonempty M and |A|=|B|=h. Consecutive atoms are coupled
// by a new seam determined by the previous terminal and next incoming port.
// With no noise the DP finds the best linearized tiling among enumerated atoms
// (before budget filtering). The first-successor cap is conservative: it may
// exclude an atom with a precedence wholly internal to its moving left packet.
namespace tiling {
constexpr int D=98;
struct Back { unsigned char span,old,inner; };
float dp[N][D], jit[32768], w[N][N], beta, temp;
Back back[N][D];
int firstSucc[N],leeway[N],give[N],reach[N];
int calls,mb,rot,arcs,wins,skips,ref;
inline float roll(){return temp*jit[rnd(32768)];}
void price() {
    ref=max(1,cur.quality);
    beta=.001*ref/budget;
    for(int i=0;i<=n;++i)
        for(int j=0;j<=n;++j)
            w[i][j]=.001f*edge[i][j].gain-(ref*2.e-9f)*edge[i][j].risk;
}
inline ll cross(int l,int t,int r) {
    return (sumLen[r]-sumLen[t])*(sumPrice[t]-sumPrice[l])
         - (sumPrice[r]-sumPrice[t])*(sumLen[t]-sumLen[l]);
}
int sweep(int radius,int h) {
    auto &a=cur.a;
    if(abs(ref-max(1,cur.quality))>.009*max(1,cur.quality)) price();
    refresh(1,n);
    for(int i=1;i<=n;++i) {
        int x=a[i],r=n;
        for(int y:succ[x]) r=min(r,pos[y]-1);
        firstSucc[i]=r;
        leeway[i]=i-lo[x];
        give[i]=hi[x]-i;
        fill(dp[i],dp[i]+radius,-1e30f);
        reach[i]=0;
    }
    dp[0][0]=0;
    for(int l=0;l<n;++l) {
        int last=min(l+radius,n),cnt=reach[l];
        // All atoms starting at l+1 and with first port t+1 share this maximum.
        auto seam=[&](int t) {
            int which=0,x=a[t+1];
            float high=dp[l][0]+w[a[l]][x];
            for(int o=1;o<=cnt;++o) {
                float z=dp[l][o]+w[a[l-o]][x];
                if(z>high) high=z,which=o;
            }
            return pair{high-w[a[l]][a[l+1]],(unsigned char)which};
        };
        auto [single,pr]=seam(l);
        dp[l+1][0]=single;
        back[l+1][0]={1,pr,0};
        int room=last,upto=last;
        for(int t=l+1;t<last;++t) {
            room=min(room,give[t]);
            upto=min(upto,firstSucc[t]);
            int end=min(upto,t+room);
            if(t>=end)break;
            if(leeway[t+1]<t-l) continue;
            auto [z,prev]=seam(t);
            z-=w[a[t]][a[t+1]];
            ll o=sumLen[t]-sumLen[l],p=sumPrice[t]-sumPrice[l];
            for(int r=t+1;r<=end;++r) {
                if(leeway[r]<t-l)break;
                ll dc=(sumLen[r]-sumLen[t])*p-(sumPrice[r]-sumPrice[t])*o;
                float v=z+w[a[r]][a[l+1]]-beta*dc+roll();
                if(v>dp[r][r-t]) {
                    dp[r][r-t]=v;
                    back[r][r-t]={(unsigned char)(r-l),prev,0};
                    reach[r]=max(reach[r],r-t);
                }
            }
        }
        if(!h || l+2*h>=last)continue;
        int u=l+h;
        for(int i=l+1;i<=u;++i)last=min({last,u+give[i],firstSucc[i]});
        for(int r=u+h+1;r<=last;++r) {
            int t=r-h;
            bool ok=true;
            for(int i=t+1;i<=r&&ok;++i) {
                if(leeway[i]<t-l) ok=false;
                for(int y:pred[a[i]])if(pos[y]<=t&&pos[y]>l)ok=false;
            }
            if(!ok)continue;
            auto [z,prev]=seam(t);
            ll dc=cross(l,t,r)+cross(l,u,t);
            float v=z+w[a[r]][a[u+1]]-w[a[u]][a[u+1]]+w[a[t]][a[l+1]]-w[a[t]][a[t+1]]-beta*dc+roll();
            if(v>dp[r][r-u]){
                dp[r][r-u]=v;
                back[r][r-u]={(unsigned char)(r-l),prev,(unsigned char)h};
                reach[r]=max(reach[r],r-u);
            }
        }
    }
    int o=int(max_element(dp[n],dp[n]+reach[n]+1)-dp[n]);
    Route trial;
    int changed=0;
    for(int r=n;r>0;) {
        auto b=back[r][o];
        int l=r-b.span;
        if(!o) trial.a[r]=a[r];
        else {
            int k=l;
            auto emit=[&](int from,int to) {
                while(from<to)trial.a[++k]=a[++from];
            };
            int u=r-o;
            if(!b.inner) {
                emit(u,r); emit(l,u); ++rot; changed+=2;
            } else {
                emit(r-b.inner,r);emit(u,r-b.inner);emit(l,u);++mb;changed+=3;
            }
        }
        o=b.old;r=l;
    }
    if(!changed)return 0;
    trial.measure();
#ifdef ASSEMBLE_VERIFY
    assert(rescue13::valid(trial));
#endif
    if(trial.cost>budget){++skips;return 0;}
    cur=trial;
    if(cur.value()>bestValue)++wins;
    record(cur);
    return changed;
}
void run(double until,double initial=13.,double finish=.60,double mobile=.235) {
    double start=elapsed();
    cur=best;
    price();
    for(int i=0;i<32768;++i)jit[i]=-log(-log((i+.5)/32768.));
    double offset=0;
    int sample=0,steps=0;
    calls=mb=rot=arcs=wins=skips=0;
    for(double now=start;now<until;now=elapsed()){
        double t=(now-start)/(until-start);
        if(steps>=16) {
            double target=mobile*exp(-4.3*t);
            offset=clamp(.955*offset+clamp(.065*log(target*steps*n/(sample+.25)),-.10,.10),-1.15,1.);
            sample=steps=0;
        }
        temp=initial*exp(log(finish/initial)*t+offset);
        int v=rnd(32);
        int r=v<10?5:v<20?9:v<27?15:v<30?24:v<31?38:64;
        int h=rnd(6);h=h<3?1:h<5?2:3;
        int num=sweep(r,h);
        ++steps; ++calls;
        sample+=num;arcs+=num;
    }
#ifdef ASSEMBLE_LOG
    cerr<<" dp="<<calls<<" rot="<<rot<<" gap="<<mb<<" wins="<<wins<<" skip="<<skips<<" offset="<<offset;
#endif
}
}
