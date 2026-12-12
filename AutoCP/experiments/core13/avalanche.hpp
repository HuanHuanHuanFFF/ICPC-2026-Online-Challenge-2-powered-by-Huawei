// Alternate controlled erosion and repair. Do not penalize the intact
// backbone: only arcs already removed in this expedition can be taboo.
namespace avalanche {
using namespace defect;
struct Meter{
    int attacks,tried,success,landed,large,peak,closed;
    double work,gain;
} meter;
void run(double until,int mask,int width){
    if(elapsed()>=until)return;
    priceEdges(best.quality);
    tree[0].edit={};
    int next[N],lost[N],focus[N],age[N]={};
    double push=.72;
    while(elapsed()<until){
        ++meter.attacks;
        cur=best;refresh(1,n);
        const double beginning=bestValue;
        for(int j=0;j<=n;++j)next[cur.a[j]]=cur.a[j+1];
        int root=choose(0,n);
        int target=mask==1?8:mask==2?17:mask==3?38:
            mask==4?6+rnd(22):mask==5?10+rnd(52):mask==6?16:mask==7?10:12+rnd(25);
        target=min(n,target);
        int count=0,peak=0;
        auto reindex=[&](){
            count=0;
            for(int j=0;j<=n;++j){
                int x=cur.a[j];
                if(next[x]!=cur.a[j+1])lost[count]=x,focus[count++]=j;
            }
            peak=max(peak,count);
        };
        auto weak=[&](bool campaign){
            if(!count)return root;
            int k=rnd(count);
            auto bad=[&](int t){
                int p=focus[t];auto &a=cur.a;
                float w=tab[a[p]][a[p+1]].credit;
                if(mask==8)w-=.65f*tab[lost[t]][next[lost[t]]].credit;
                return w;
            };
            for(int i=campaign?1:rnd(8);i;--i){
                int q=rnd(count);if(bad(q)>bad(k))k=q;
            }
            int j=focus[k];
            if(rnd(10)<(campaign?6:4)){
                int d=1+rnd(campaign?12:8);
                j=choose(max(0,j-d),min(n,j+d));
            }
            return j;
        };
        auto delta=[&](int h,double temp,int depth){
            ++meter.tried;
            int v=rnd(12),radius=v==0?39:v<5?18:10;
            if(!width&&v<4)radius=-1-rnd(4);
            double gate=.72+.035*rnd(9);
            int d=descend<true>(h,depth,radius,gate,.033+.12*temp,temp,width);
            if(d)++meter.success;
            return d;
        };
        int horizon=target*(mask==7?5:3),w=0;
        for(int i=0;i<horizon&&count<target;++i){
            if(i%8==0&&elapsed()>=until)return;
            int h=weak(true);
            if(count&&mask>=4&&!rnd(5))h=choose(0,n);
            if(count&&mask==7)h=focus[rnd(count)];
            Arc saved[N];
            for(int j=0;j<count;++j){
                int x=lost[j];Arc &a=tab[x][next[x]];saved[j]=a;
                if(mask<=3||mask==6||mask==7||mask==8)a={-1e5f,-1};
                else if(mask==4||mask==5)a.value-=1.5f,a.credit+=1.5f;
            }
            int d=delta(h,mask==6?1.85:push,mask==6?3:7);
            for(int j=0;j<count;++j){
                int x=lost[j];tab[x][next[x]]=saved[j];
            }
            if(d){reindex();++w;}
        }
        meter.peak=max(meter.peak,peak);meter.work+=peak;
        push=clamp(push*exp(clamp((target-peak)/double(target)*.20-.035,-.08,.08)),.22,1.55);
        if(!count)continue;
        int limit=clamp((mask==5?17:10)*peak,50,620);
        if(mask==7)limit=clamp(18*peak,100,600);
        for(int i=0;i<limit&&count;++i){
            if(i%8==0&&elapsed()>=until)return;
            double t=double(i)/limit;
            int h=weak(false);
            double heat=mask==7?.09:.25*exp(-2.38*t);
            if(delta(h,heat,int(7+17*t)))reindex();
        }
        if(!count)++meter.closed;
        if(bestValue>beginning+1.e-13){
            ++meter.landed;
            int diff=0;
            for(int i=0;i<=n;++i)diff+=next[best.a[i]]!=best.a[i+1];
            meter.large+=diff>=10;
            meter.gain+=(bestValue-beginning)/edgeScale;
        }
    }
}
}
