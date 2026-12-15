// Max-plus DP over all partitions into singletons and disjoint rotations.
// Costs are exact; only the quality logarithm is linearized at the current route.
namespace ribbon13 {
constexpr int Rmax=88;
struct Node { float v; int prev; };
Node stop[N][Rmax+1],join[N][Rmax+1];
float tile[N][N],gumbel[32768],old[N],temp,rate;
int ref;
int sweeps,changed,largest;
double offset;
inline float draw(){return temp*gumbel[rnd(32768)];}
inline void price(){
    ref=max(1,cur.quality);
    float risk=ref*2.e-9f;
    for(int i=0;i<=n;++i)for(int j=0;j<=n;++j)tile[i][j]=.001f*edge[i][j].gain-risk*edge[i][j].risk;
    rate=float(.001*ref/budget);
}
inline int sweep(int rad){
    const auto &a=cur.a;
    // stop[k][r-k] is the best prefix ending in k at length r.
    // join[i][i-l-1] is the best prefix of length l connected to i next.
    for(int i=0;i<=n;++i)old[i]=tile[a[i]][a[i+1]]+draw();
    int high[N]{};
    for(int k=0;k<=n;++k){
        int mk=min(rad,n-k);
        float pass=k?join[k][0].v:0;
        stop[k][0]={pass,k-1};
        int count=0;
        float score[Rmax+1];
        int ends[Rmax+1];
        for(int b=1;b<=min(k,rad);++b)if(k-b>0&&high[k-b]>=b){
            auto d=stop[k-b][b];
            if(d.v>-1e15f){
                ends[count]=k-b;score[count++]=d.v;
            }
        }
        for(int y=k+1;y<=k+mk+1;++y){
            int v=a[y];
            Node top{pass+(y==k+1?0.f:tile[a[k]][v]+draw()-old[k]),k};
            for(int i=0;i<count;++i){
                float q=score[i]+tile[a[ends[i]]][v]+draw()-old[k];
                if(q>top.v)top={q,ends[i]};
            }
            join[y][y-k-1]=top;
        }
        if(!k||!mk)continue;
        int mx=min(rad,k);
        auto *d=stop[k];
        for(int b=1;b<=mk;++b)d[b]={-1e20f,-1};
        int last=k+mk;
        // As A=(l,k] grows leftward, its compatible B=(k,r] only shrinks.
        for(int l=k-1;l>=k-mx;--l){
            int x=a[l+1],p=k-l;
            last=min(last,k+hi[x]-l-1);
            for(int y:succ[x])if(pos[y]>k)last=min(last,pos[y]-1);
            if(last<=k)break;
            float base=join[k+1][p].v-old[k];
            float out=rate*float(sumLen[k]-sumLen[l]);
            float pin=rate*float(sumPrice[k]-sumPrice[l]);
            for(int r=k+1;r<=last;++r){
                int y=a[r];
                if(r-p<lo[y]){last=r-1;break;}
                if(p==1)high[k]=r-k;
                float dc=pin*float(sumLen[r]-sumLen[k])-out*float(sumPrice[r]-sumPrice[k]);
                float z=base+tile[y][x]+draw()-dc;
                if(z>d[r-k].v)d[r-k]={z,l};
            }
        }
    }
    int r=n,y=n+1,cnt=0,sz=0;
    Route trial;
    while(r){
        int k=join[y][y-r-1].prev;
        if(k==r){trial.a[r]=a[r];y=r--;continue;}
        int l=stop[k][r-k].prev;
        ++cnt;sz+=r-l;
        copy(a.begin()+k+1,a.begin()+r+1,trial.a.begin()+l+1);
        copy(a.begin()+l+1,a.begin()+k+1,trial.a.begin()+l+r-k+1);
        y=k+1;r=l;
    }
    if(!cnt)return 0;
    trial.measure();
#ifdef RIBBON_VERIFY
    assert(rescue13::valid(trial));
#endif
    if(trial.cost>budget)return 0;
    cur=trial;record(cur);refresh(1,n);
    largest=max(largest,cnt);
    return sz;
}
void run(double until,double heat=1.,double rate0=1.,double mix=1.){
    cur=best;refresh(1,n);
    for(int i=0;i<32768;++i)gumbel[i]=float(-log(-log((i+.5)/32768.)));
    price();sweeps=largest=changed=0;
    double start=elapsed();offset=0;
    int block=0,updates=0;
    double spread=0;
    for(int i=1;i<=n;++i)spread+=hi[i]-lo[i];
    spread/=n*n;
    for(double now=start;now<until;now=elapsed()){
        double t=(now-start)/(until-start);
        if(abs(ref-max(1,cur.quality))>.01*max(1,cur.quality))price();
        if(block>=8){
            double target=(.20+.16*spread)*exp(-3.9*t)*rate0;
            offset=clamp(offset*.978+clamp(.067*log(target*n*block/(updates+1)),-.095,.095),-1.8,1.4);
            block=updates=0;
        }
        temp=float(heat*8.0*exp(-1.95*t+offset));
        int z=rnd(24),r=z<7?4:z<14?7:z<19?12:z<22?21:z<23?34:55;
        int picked=sweep(min(Rmax,max(2,int(mix*r))));
        updates+=picked;changed+=picked;
        ++sweeps;++block;
    }
}
}
