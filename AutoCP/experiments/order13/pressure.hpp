// V7 adapter. Reestimate the quality/price tradeoff around an incumbent,
// and anneal locally, resetting only the melted interval each round.
namespace pressure13 {
float gap[N],var[N],width,temp0;
double pressureStart=0;
long long cnt;
int tests,hits,big,dist;
void calibrate(){
    auto &v=cur.a;
    vector<float> tail;
    double beta=.001*cur.quality/budget;
    double risk=cur.quality*2.e-9;
    auto score=[&](int x,int y){return float(.001*edge[x][y].gain-risk*edge[x][y].risk);};
    for(int i=1;i<=n;++i){
        int u=v[i];float base=score(u,v[i+1]);
        float top[5];fill(top,top+5,-1e10f);
        int deg=0;
        for(int y:goodNext[u]){
            int j=pos[y];
            if(j==i+1||abs(i-j)>75)continue;
            // Conditional transport: half of the cheaper *common* endpoint
            // cost; never used for accepting a route or as an exact bound.
            int l=min(i,j),r=max(i,j)-1;
            ll p=sumLen[r]-sumLen[l],w=sumPrice[r]-sumPrice[l];
            ll a=len[u]*w-price[u]*p,b=len[y]*w-price[y]*p;
            ll both=(i<j?min(-a,b):min(a,-b));
            float q=score(u,y)-float(.55*beta*both);
            ++deg;
            for(int k=0;k<5;++k)if(q>top[k])swap(q,top[k]);
        }
        gap[i]=deg?top[0]-base:0;
        var[i]=deg>=5?.5f*(top[0]-top[4]):0;
        if(deg>=5)tail.push_back(var[i]);
    }
    sort(tail.begin(),tail.end());
    temp0=clamp(tail.empty()?8.f:tail[tail.size()/2],2.f,25.f);
}
void run(double until,int argc=0,char** argv=nullptr){
    cur=best;refresh(1,n);
    for(int i=0;i<32768;++i)twin::jit[i]=float(-log(-log((i+.5)/32768.)));
    double start=elapsed();
    calibrate();
    int block=argc?atoi(argv[0]):52,steps=argc>1?atoi(argv[1]):25;
    float mul=argc>2?atof(argv[2]):.50;
    float press=argc>3?atof(argv[3]):.4;
    for(int it=0;elapsed()<until;++it){
        int w=min(n,max(7,block/2+rnd(block+1)));
        int center=1+rnd(n-1);
        if(rnd(3))for(int t=0;t<3;++t){
            int x=rnd(n-1)+1;
            if(gap[x]>gap[center])center=x;
        }
        int left=clamp(center-w/2+1,1,n-w+1),right=left+w-1;
        double val=bestValue;
        cur=best;refresh(1,n);twin::price();
        float ref=twin::beta;
        float t0=temp0*mul*(.6f+.001f*rnd(900));
        float weight=press*(rnd(2001)-1000)*.001f;
        int nsteps=steps*w;
        for(int begin=0;begin<nsteps;begin+=32){
            float t=float(begin)/nsteps;
            twin::temperature=t0*expf(-1.9f*t);
            twin::beta=ref*(1.f+weight*max(0.f,1.f-1.7f*t));
            for(int q=0;q<32;++q){
                int j=left+rnd(w-1),r=rnd(10),h=r<3?5:r<6?11:r<9?20:43;
                h=min({h,j-left+1,right-j});
                if(h<2)continue;
                twin::draw(j,h,h);
                ++cnt;
            }
        }
        ++tests;
        if(bestValue>val)++hits;
    }
}
}
