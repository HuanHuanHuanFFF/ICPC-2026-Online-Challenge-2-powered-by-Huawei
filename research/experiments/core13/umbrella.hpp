// An expedition along a shell of fixed Hamming distance in successor space.
// Each batch uses the linearized derivative of a penalty on that distance.
// Suppress reactions that collapse the excursion before its paid phase.
namespace umbrella {
using namespace defect;
struct Meters{
    long long rounds,shellCount,shellSpan,accepted,hit,large,steps;
    double deficit;
} obs;
void run(double until,int width,int mode) {
    if(elapsed()>=until)return;
    priceEdges(best.quality);
    tree[0].edit={};
    int old[N],changed[N],rev[N];
    Arc backup[N];
    while(elapsed()<until){
        cur=best;refresh(1,n);
        double first=bestValue;
        int target=mode==1||mode==4?16:mode==2||mode==5?36:mode==3||mode==6?68:
                        mode==8?48:9+rnd(63);
        int pivot=choose(0,n),num=0;
        for(int i=0;i<=n;++i){
            int x=cur.a[i];
            rev[old[x]=cur.a[i+1]]=x;
            backup[x]=tab[x][old[x]];
        }
        ++obs.rounds;
        int duration=min(1152,target*(mode==7?27:15));
        auto findRoot=[&](double time){
            if(!num)return pivot;
            if(mode<=3&&rnd(6)==0&&time<.48)return choose(0,n);
            if(mode==9&&rnd(4)==0)return choose(0,n);
            int h=changed[rnd(num)];
            if(!rnd(3))return h;
            if(mode==8){
                int x=rev[cur.a[h+1]];
                if(x&&rnd(2))h=pos[x];
            }
            int d=2+rnd(time>.6?8:18);
            return choose(max(0,h-d),min(n,h+d));
        };
        double integral=.05;
        for(int i=0;i<duration;i+=6){
            if(elapsed()>=until)break;
            double t=double(i)/duration;
            double zone=mode==10?.25:.59;
            double error=(target-num)/double(target);
            integral=clamp(integral+.045*error,-.17,.42);
            double force=t<zone?clamp(integral+.18*error,-.19,.60):0.;
            for(int x=0;x<=n;++x)
                tab[x][old[x]]={float(backup[x].value-force),max(0.f,float(backup[x].credit+force))};
            double temp=t<zone?(mode==7?.23:mode>3?.14:.20):.21*exp(-2.2*(t-zone)/(1.-zone));
            for(int j=0;j<6;++j){
                int h=findRoot(t);
                int p=rnd(12),r=p==0?43:p<6?18:10;
                if(!width&&p<4)r=-1-rnd(5);
                ++obs.steps;
                if(!descend<true>(h,int(7+14*t),r,.70+.03*rnd(11),.035+.15*temp,temp,width))continue;
                ++obs.accepted;
                num=0;
                for(int q=0;q<=n;++q)
                    if(old[cur.a[q]]!=cur.a[q+1])changed[num++]=q;
            }
            if(t>.22&&t<zone){
                ++obs.shellCount;obs.shellSpan+=num;
                obs.deficit+=(first-cur.value())/edgeScale;
            }
            if(!num&&t>zone)break;
        }
        for(int x=0;x<=n;++x)tab[x][old[x]]=backup[x];
        if(bestValue>first+1.e-13){
            ++obs.hit;
            int d=0;
            for(int j=0;j<=n;++j)d+=old[best.a[j]]!=best.a[j+1];
            obs.large+=d>=10;
        }
    }
}
}
