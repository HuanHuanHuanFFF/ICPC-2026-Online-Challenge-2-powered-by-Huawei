namespace defect {
// A pressure wave over a subdomain, with a secondary anchor that may survive a
// small loss. Prices are on outgoing arcs and follow jobs, not their slots.
void surge(double until,int mode){
    priceEdges(best.quality);
    tree[0].edit={};
    int old[N],changed[N],untried[N],recent[N]{};
    float mask[N];
    Arc backup[N];
    Route parent=best;
    int trial=0,stale=0;
    while(elapsed()<until){
        bool walk=mode==31||mode==34;
        cur=walk?parent:best;refresh(1,n);
        Route anchor=cur,champ=cur;
        int target=mode==33?24:36;
        int pivot=choose(0,n),num=0;
        int radius=18+rnd(36);
        for(int i=0;i<=n;++i){
            int x=cur.a[i];
            old[x]=cur.a[i+1];
            backup[x]=tab[x][old[x]];
            mask[x]=1;
            if(mode==32||mode==34)mask[x]=(abs(i-pivot)>radius?.03f:1.5f);
            if(mode==33)mask[x]=clamp(.6f+.65f*backup[x].credit+.35f*rolls[rnd(16384)],0.f,2.f);
        }
        int duration=target*15;
        auto root=[&](double t){
            if(!num)return pivot;
            if(t<.45&&!rnd(6))return mode==32||mode==34?choose(max(0,pivot-radius),min(n,pivot+radius)):choose(0,n);
            int h=changed[rnd(num)];
            if(!rnd(3))return h;
            int d=2+rnd(t>.6?8:18);
            return choose(max(0,h-d),min(n,h+d));
        };
        double integral=.05;
        for(int i=0;i<duration;i+=6){
            if(elapsed()>=until)break;
            double t=double(i)/duration;
            double error=(target-num)/double(target);
            integral=clamp(integral+.045*error,-.17,.42);
            double force=t<.59?clamp(integral+.18*error,-.19,.60):0.;
            for(int x=0;x<=n;++x){
                float f=float(force)*mask[x];
                tab[x][old[x]]={backup[x].value-f,max(0.f,backup[x].credit+f)};
            }
            double temp=t<.59?0.2:.21*exp(-2.2*(t-.59)/.41);
            for(int j=0;j<6;++j){
                int h=root(t);
                if(!descend<true>(h,int(7+14*t),0,.70+.03*rnd(11),.035+.15*temp,temp,0))continue;
                num=0;
                for(int q=0;q<=n;++q)
                    if(old[cur.a[q]]!=cur.a[q+1])changed[num++]=q;
                if(champ.value()<cur.value())champ=cur;
            }
            if(!num&&t>.59)break;
        }
        slice::join(anchor,cur);
        for(int x=0;x<=n;++x)tab[x][old[x]]=backup[x];
        if(walk){
            if(champ.value()>parent.value())parent=champ;
            else if(cur.value()>parent.value()-.28*edgeScale*noise[rnd(16384)])parent=cur;
            if(parent.value()<=bestValue-.8*edgeScale||++stale>=6||parent.value()==bestValue)
                parent=best,stale=0;
            else slice::join(best,parent);
        }
    }
}
}
