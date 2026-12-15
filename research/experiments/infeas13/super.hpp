// Perturbation of the latent order by disjoint arbitrary rotations, followed
// by an exact Viterbi repair over a different disjoint cover. Each inverse
// rotation is representable, so the old feasible schedule remains available.
namespace super13 {
constexpr int W=64;
constexpr float low=-1.e25f;
struct Link{short u,p;};
Link from[N][W+1];
float dp[N][W+1],field[N][N],jitter[16384],temp,beta;
int ref,steps,changes,viol,imp;
inline float noise(){return temp*jitter[rnd(16384)];}
void prices(){
    ref=max(1,cur.quality);beta=.001*ref/budget;
    for(int i=0;i<=n;++i)
        for(int j=0;j<=n;++j)
            field[i][j]=.001f*edge[i][j].gain-2.e-9f*ref*edge[i][j].risk;
}
int sweep(int cap,int disrupt) {
    Route src=cur;
    auto &a=src.a;
    if(disrupt){
        for(int i=1;i<n;){
            if(rnd(100)>=disrupt){++i;continue;}
            int h=1+rnd(min(7,cap));
            int u=min(n-i,1+rnd(h)),v=min(n-i-u+1,1+rnd(h));
            rotate(&a[i],&a[i+u],&a[i+u+v]);
            i+=u+v;
        }
    }
    int where[N],inv[N]{},cross[N]{};
    ll l[N]{},p[N]{};
    float cost[N];
    int bad=0;
    for(int i=1;i<=n;++i){
        int x=a[i];
        where[x]=i;
        l[i]=l[i-1]+len[x];p[i]=p[i-1]+price[x];
        bad+=lo[x]>i||hi[x]<i;
    }
    if(disrupt)for(int i=1;i<=n;++i) {
        for(int y:succ[a[i]])if(where[y]<i){
            int t=where[y];
            cross[t]=max(cross[t],i);
            inv[i]=max(inv[i],t);++bad;
        }
        inv[i]=max(inv[i],inv[i-1]);
    }
    viol+=bad;
    for(int i=0;i<=n;++i){
        if(i && disrupt)cross[i]=max(cross[i],cross[i-1]);
        fill_n(dp[i],cap+1,low);
        cost[i]=field[a[i]][a[i+1]]+noise();
    }
    dp[0][0]=0;
    auto choose=[&](int i,int target,float &z,int &par){
        z=low;int end=min(cap,i-1);
        if(!i)end=0;
        for(int h=0;h<=end;++h){
            if(dp[i][h]<=low)continue;
            float v=dp[i][h];
            if(h||target!=i+1)v+=field[a[i-h]][a[target]]+noise()-cost[i];
            if(v>z)z=v,par=h;
        }
    };
    for(int j=1;j<=n;++j){
        int x=a[j];
        if(cross[j]<=j&&lo[x]<=j&&j<=hi[x]){
            int pr=0;
            choose(j-1,j,dp[j][0],pr);
            from[j][0]={0,short(pr)};
        }
        if(j==n)break;
        int room=min(cap,n-j),need=1;
        for(int i=j-1;i>=max(0,j-cap);--i){
            if(inv[j]>i)break;
            int v=a[i+1],u=j-i;
            need=max(need,lo[v]-i-1);
            room=min(room,hi[v]-i-1);
            for(int y:succ[v])if(where[y]>j)room=min(room,where[y]-1-j);
            if(need>room)break;
            if(cross[i]>i)continue;
            int pr=0;
            float z;
            choose(i,j+1,z,pr);
            if(z<=low)continue;
            z-=cost[j];
            ll o=l[j]-l[i],q=p[j]-p[i];
            for(int h=1;h<=room;++h){
                int r=j+h,y=a[r];
                if(r-u<lo[y] || inv[r]>j){room=h-1;break;}
                if(r-u>hi[y])break;
                if(h<need||cross[r]>r)continue;
                ll dc=(l[r]-l[j])*q-(p[r]-p[j])*o;
                float test=z+field[y][v]-beta*dc+noise();
                if(test>dp[r][h]){
                    dp[r][h]=test;
                    from[r][h]={short(u),short(pr)};
                }
            }
        }
    }
    int last=0;
    float top;
    choose(n,n+1,top,last);
    if(top<=low){
#ifdef WAIVER_VERIFY
        abort();
#endif
        return 0;
    }
    Route t;
    for(int k=n;k;){
        auto [u,h]=from[k][last];
        if(!last)t.a[k]=a[k],--k;
        else{
            int i=k-last-u;
            copy_n(&a[i+1+u],last,&t.a[i+1]);
            copy_n(&a[i+1],u,&t.a[i+1+last]);
            k=i;
        }
        last=h;
    }
    t.measure();
#ifdef WAIVER_VERIFY
    if(!rescue13::valid(t))abort();
#endif
    if(t.cost>budget)return 0;
    int nxt[N],cnt=0;
    for(int i=0;i<=n;++i)nxt[cur.a[i]]=cur.a[i+1];
    for(int i=0;i<=n;++i)cnt+=nxt[t.a[i]]!=t.a[i+1];
    if(cnt){
        cur=t;
        if(t.value()>bestValue)++imp;
        record(cur);
    }
    changes+=cnt;
    return cnt;
}
void run(double until,int density=6,int target=14,int width=0,int peak=127){
    cur=best;
    steps=changes=viol=imp=0;
    for(int i=0;i<16384;++i)jitter[i]=-log(-log((i+.5)/16384))-.577216;
    prices();
    double start=elapsed(),offset=0.,fl=0.,sum=0;
    for(double now=start;now<until;now=elapsed()){
        double t=(now-start)/(until-start);
        if(abs(ref-cur.quality)>.01*ref)prices();
        if(steps&&!(steps&15)){
            double want=.01*target*exp(-3.6*t);
            offset=clamp(.985*offset+clamp(.14*log(want*(sum+1)/(fl+1)),-.16,.16),-1.3,1.2);
            sum=fl=0;
        }
        temp=.1*peak*exp(-1.65*t+offset);
        int v=rnd(24),span=width?min(width,W):v<7?4:v<15?7:v<21?11:v<23?17:28;
        fl+=sweep(span,density);
        sum+=n;++steps;
    }
}
}
