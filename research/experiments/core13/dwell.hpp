// Windowed multi-trajectory frequency memory. Unlike a lease, penalties on
// abandoned arcs survive. Remove the oldest snapshot in O(n) via a ring.
namespace dwell {
using namespace defect;
int cnt[N][N],ring[32][N],taken[N][N],last[N],stamp;
long long ticks,returns,migrations,expansions,land;
void run(double until,int width,int mode){
    if(elapsed()>=until)return;
    cur=best;refresh(1,n);priceEdges(cur.quality);
    tree[0].edit={};
    int depth=mode==1?1:mode==2||mode==6?4:mode==3||mode==7?8:mode==4||mode==8?16:24;
    int period=mode==9?n/8:mode==10?2*n:mode<=5?n/2:n/3;
    double base=mode<=5?.20:mode==11?.52:mode==12?.10:.31;
    double amp=base;
    double begin=elapsed();
    fill_n(last,n+1,-1);
    int t=0;
    ++stamp;
    while(elapsed()<until){
        int *h=ring[t%depth];
        if(t>=depth)for(int x=0;x<=n;++x){
            int y=h[x];
            --cnt[x][y];
            auto a=tab[x][y];a.value+=float(amp/depth);a.credit-=float(amp/depth);
            tab[x][y]={a.value,max(0.f,a.credit)};
        }
        ++ticks;
        for(int i=0;i<=n;++i){
            int x=cur.a[i],y=cur.a[i+1];
            if(last[x]!=y){
                ++migrations;
                if(taken[x][y]==stamp)++returns;
                taken[x][y]=stamp;last[x]=y;
            }
            h[x]=y;
            ++cnt[x][y];
            tab[x][y].value-=float(amp/depth);tab[x][y].credit+=float(amp/depth);
        }
        ++t;
        for(int q=0;q<period;q+=8){
            double now=elapsed();
            if(now>=until)break;
            double f=(now-begin)/(until-begin);
            if(f>.72&&mode!=12){
                double next=base*max(0.,1-(f-.72)/.22);
                if(next<amp-.025*base||(!next&&amp)){
                    for(int k=0;k<min(t,depth);++k)for(int x=0;x<=n;++x){
                        Arc &a=tab[x][ring[k][x]];
                        a.value+=float((amp-next)/depth);
                        a.credit=max(0.f,a.credit-float((amp-next)/depth));
                    }
                    amp=next;
                }
            }
            double temp=.36*exp(-2.28*f);
            for(int k=0;k<8;++k){
                int pivot=choose(0,n),v=rnd(12);
                int r=v==0?51:v<5?22:11;
                if(!width&&v<4)r=-1-rnd(5);
                double discount=.70+.03*rnd(11),jitter=.026+.019*rnd(6)+temp*.35;
                auto limit=int(6+14*f);
                ++expansions;
                land+=descend<true>(pivot,limit,r,discount,.55*jitter,temp,width)>0;
            }
        }
    }
    for(int k=0;k<min(t,depth);++k)for(int x=0;x<=n;++x)cnt[x][ring[k][x]]=0;
}
}
