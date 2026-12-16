namespace Motion {
int mode,guide[N],pref[N],updates;
double next,weight,damp,ema[N];
inline double tilt(int a,int b,int c,int d){
    if(!weight)return 0;
    int t=(pref[b]-pref[a])*(d-b)+(pref[c]-pref[b])*(d-c-b+a)-(pref[d]-pref[c])*(c-a);
    double loss=.5*((b-a)*(d-b)*(d-b)+(c-b)*(d-c-b+a)*(d-c-b+a)+(d-c)*(c-a)*(c-a));
    return clamp(weight*(t+damp*loss),-.83*edgeScale,.83*edgeScale);
}
inline void tick(double progress){
    if(!mode||progress<next)return;
    next=progress+.027;
    if(progress<.065||(mode==7&&progress<.55))return;
    if(progress>.90){weight=0.;return;}
    ++updates;
    weight=edgeScale*(mode==1?.00017:mode==2?.0006:mode==7?.0005:mode==6?.00037:.00025);
    if(mode==5||mode==8){
        if(progress<.52)weight=-edgeScale*.00016;
        else if(mode==5)weight=0.;
    }
    damp=mode==3||mode==5||mode==8;
    for(int i=1;i<=n;i++){
        int x=best.a[i];
        ema[x]=updates==1?i:.78*ema[x]+.22*i;
        guide[x]=mode==4?int(ema[x]+.5):mode==6?i-int(ema[x]+.5):i;
    }
    for(int i=1;i<=n;i++)pref[i]=pref[i-1]+guide[cur.a[i]];
}
}
