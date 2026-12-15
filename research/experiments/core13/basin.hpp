// A sequence of moving soft constraints. Save the best representative in
// every shell and rotate several shells between a common root and the bath.
namespace basin {
using namespace defect;
struct Counts{
    long long bursts,kept,steps,accepted,improved,far,plays,taken;
    double gain,debt;
} c;
struct Fork{Route s;double value;};
void run(double until,int width,int mode){
    if(elapsed()>=until)return;
    priceEdges(best.quality);
    tree[0].edit={};
    int old[N],changed[N];
    Arc backup[N];
    int fan=mode==1?2:mode==2?4:mode==3?8:mode==5?6:mode==7?4:1;
    while(elapsed()<until){
        Route anchor=best;
        double initial=bestValue;
        cur=anchor;refresh(1,n);
        int target=mode==6||mode==7?72:mode==8?18:36;
        int pivot=choose(0,n),num=0;
        for(int i=0;i<=n;++i){
            int x=cur.a[i];old[x]=cur.a[i+1];backup[x]=tab[x][old[x]];
        }
        ++c.bursts;
        auto restore=[&](const Route &x){
            cur=x;refresh(1,n);
            num=0;
            for(int j=0;j<=n;++j)if(old[cur.a[j]]!=cur.a[j+1])changed[num++]=j;
        };
        Fork pool[10],top[10];
        pool[0].s=anchor;
        int size=1;
        double force=.06;
        int phases=mode==9?3:mode==10?8:5;
        for(int stage=0;stage<phases;++stage){
            double time=double(stage)/phases,mid=(stage+.5)/phases;
            int explore=mid<.6;
            int want=explore?min(fan,1+int(fan*(1.3-1.85*time))):stage+1==phases?1:min(2,fan);
            int goal=explore?max(6,int(target*min(1.,mid*3.0+.28))):target;
            int steps=max(12,target*15/phases);
            int count=0;
            for(int attempt=0;attempt<want;++attempt){
                ++c.plays;
                restore(pool[attempt%size].s);
                if(!stage&&attempt)pivot=choose(0,n);
                double integral=force;
                double heat=explore?.20:.21*exp(-2.1*(time-.58)/.42);
                double local=-INF;
                Route selected=cur;
                int distance=num;
                for(int i=0;i<steps;i+=6){
                    if(elapsed()>=until)return;
                    double t=time+double(i)/(steps*phases);
                    double error=(goal-num)/double(goal);
                    integral=clamp(integral+.045*error,-.17,.42);
                    double fee=explore?clamp(integral+.18*error,-.19,.60):0.;
                    for(int x=0;x<=n;++x)tab[x][old[x]]={float(backup[x].value-fee),max(0.f,float(backup[x].credit+fee))};
                    if(!explore)heat=.21*exp(-2.1*(t-.58)/.42);
                    for(int j=0;j<6;++j){
                        int h;
                        if(!num)h=pivot;
                        else if(!rnd(6)&&t<.48)h=choose(0,n);
                        else{
                            h=changed[rnd(num)];
                            if(rnd(3)){
                                int d=2+rnd(t>.6?8:18);
                                h=choose(max(0,h-d),min(n,h+d));
                            }
                        }
                        int p=rnd(12),r=p==0?43:p<6?18:10;
                        if(!width&&p<4)r=-1-rnd(5);
                        ++c.steps;
                        if(!descend<true>(h,int(7+14*t),r,.70+.03*rnd(11),.035+.15*heat,heat,width))continue;
                        ++c.accepted;
                        num=0;
                        for(int q=0;q<=n;++q)if(old[cur.a[q]]!=cur.a[q+1])changed[num++]=q;
                    }
                    // Save a legal representative, trading off objective and
                    // progress. The last two stages are an unbiased quench.
                    if(i>steps/4){
                        double delta=double(num-goal);
                        double penalty=explore?.140*max(0.,-delta)+.018*abs(delta):0;
                        double quality=(cur.value()-initial)/edgeScale-penalty;
                        if(quality>local||mode==5){
                            local=quality;selected=cur;distance=num;
                        }
                    }
                }
                if(num!=distance)++c.taken;
                if(!attempt)force=integral;
                int i=count++;
                while(i&&top[i-1].value<local)top[i]=top[i-1],--i;
                top[i]={selected,local};
            }
            size=mode==3||mode==5?max(1,count/2):1;
            copy_n(top,size,pool);
            if(explore){++c.kept;c.debt-=top[0].value;}
        }
        for(int x=0;x<=n;++x)tab[x][old[x]]=backup[x];
        if(bestValue>initial+1.e-12){
            ++c.improved;c.gain+=(bestValue-initial)/edgeScale;
            int d=0;
            for(int j=0;j<=n;++j)d+=old[best.a[j]]!=best.a[j+1];
            c.far+=d>=10;
        }
    }
}
}
