// Keep the result of each pulse as the next pulse's launch state. Select
// one legal phase per rank, rather than reverting every pulse to a record.
void wave(double end,int width,int scheme){
    if(elapsed()>=end)return;
    priceEdges(best.quality);tree[0].edit={};
    int shape=(scheme-1)%6;
    int duration=shape==0||shape==3?132:shape==1||shape==4?288:480;
    int reach=shape<3?24:52;
    int count=shape<3?7:5;
    int old[N],changed[N];
    Arc backup[N];
    while(elapsed()<end){
        cur=best;refresh(1,n);
        if(surface::mode)surface::init(cur);
        int center=choose(0,n);
        int direction=rnd(2)?1:-1;
        for(int turn=0;turn<count;++turn){
            int l=max(0,center-reach),r=min(n,center+reach);
            int num=0;
            for(int i=0;i<=n;++i)old[cur.a[i]]=cur.a[i+1];
            for(int i=l;i<=r;++i){
                int x=cur.a[i];backup[i]=tab[x][old[x]];
            }
            int tails[N];
            for(int i=l;i<=r;++i)tails[i]=cur.a[i];
            double scale=.16;
            for(int i=0;i<duration;i+=6){
                if(elapsed()>=end)return;
                double time=i/double(duration);
                int target=shape<3?21:36;
                double error=1.-double(num)/target;
                scale=clamp(scale+.036*error,-.22,.55);
                double rent=time<.55?clamp(scale+.15*error,-.25,.6):0;
                double temperature=time<.55?.24:.24*exp(-2.3*(time-.55)/.45);
                for(int j=l;j<=r;++j){
                    int x=tails[j];
                    tab[x][old[x]]={float(backup[j].value-rent),max(0.f,float(backup[j].credit+rent))};
                }
                for(int rep=0;rep<6;++rep){
                    int h=choose(l,r);
                    if(num&&rnd(5)<(time<.4?2:4)){
                        h=changed[rnd(num)];
                        if(rnd(3))h=choose(max(0,h-6),min(n,h+6));
                    }
                    int p=rnd(12),radius=p==0?37:p<5?18:10;
                    if(!width&&p<4)radius=-1-rnd(5);
                    if(!descend<true>(h,int(6+15*time),radius,.73+.03*rnd(10),.034+.15*temperature,temperature,width))continue;
                    num=0;
                    for(int j=0;j<=n;++j)if(old[cur.a[j]]!=cur.a[j+1])changed[num++]=j;
                }
            }
            for(int i=l;i<=r;++i)tab[tails[i]][old[tails[i]]]=backup[i];
            if(shape==1||shape==4)center=choose(0,n);
            else center=(center+direction*reach+n+1)%(n+1);
        }
        projectOrbit();
    }
}
