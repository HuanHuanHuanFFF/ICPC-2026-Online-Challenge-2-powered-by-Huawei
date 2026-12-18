// T04. Offline-only advice. Same initial solution and ranking machinery across arms.
namespace Motion {
int mode,guide[N],pref[N],goal[N],warm[N],age,limitK;
int steps0,flip;
double scale,weight;
uint64_t k0=189034172319ULL;
unsigned rnd(){k0^=k0<<7;k0^=k0>>9;return k0;}
void enter(){
    auto f=fopen(getenv("GUIDE"),"r");if(!f)abort();
    for(int i=1;i<=n;++i){
        int x;if(fscanf(f,"%d",&x)!=1||x<1||x>n)abort();
        goal[x]=i;warm[cur.a[i]]=i;
    }
    fclose(f);
}
void tick(double progress){
    double s=.0006*edgeScale*clamp((.78-progress)*4.,0.,1.);
    if(!mode||(mode==5&&progress>.30)||(mode==6&&progress<.30))s=0.;
    scale=s;
    if(age++&&(mode!=11&&mode!=14||age%64))return;
    for(int i=1;i<=n;i++){
        int x=cur.a[i];int t=goal[x];
        if(mode==7||mode==8){int q=mode==7?32:16;t=(t-1)/q*q+q/2;}
        if(mode==9)t+=int(rnd()%33)-16;
        if(mode==10||mode==11)t=16*((t>i)-(t<i));
        if(mode==12)t=(rnd()%4==0)?t:warm[x];
        if(mode==14)t=clamp(t-i,-12,12);
        if(mode==15)t=(t+warm[x]+1)/2;
        if(mode==16)t=t+int(rnd()%65)-32;
        guide[x]=t;
        pref[i]=pref[i-1]+t;
    }
}
inline double shift(int a,int b,int c,int d){
    int t=(pref[b]-pref[a])*(d-b)+(pref[c]-pref[b])*(d-c-b+a)-(pref[d]-pref[c])*(c-a);
    return clamp(scale*t,-.95*edgeScale,.95*edgeScale);
}
inline double tilt(int a,int b,int c,int d){
    return weight?shift(a,b,c,d):0.;
}
inline void choose(int k){
    weight=scale&&mode!=13&&!(mode==2&&k)&&!(mode==3&&k>=3)&&!(mode==4&&k<3);
}
}
