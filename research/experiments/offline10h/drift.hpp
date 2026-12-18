// T25. Signals from accepted, possibly sub-record, permutations.
namespace Motion {
int mode,pref[N],guide[N],age,origin[N],updates;
double alpha,fast[N],slow[N],next,sigma,dist,ema,lab;
void tick(double f){
   if(!mode)return;
   if(!updates){
       for(int i=1;i<=n;i++)fast[cur.a[i]]=slow[cur.a[i]]=i;
   }
   if((updates++&3)==0){
       for(int i=1;i<=n;i++){
            int x=cur.a[i];
            fast[x]+=.084*(i-fast[x]);
            slow[x]+=.012*(i-slow[x]);
       }
   }
   if(f<.06||f>.9){alpha=0;return;}
   if(f<next&&age++%32)return;
   age=1;next=f+.012;
   for(int i=1;i<=n;i++)origin[best.a[i]]=i;
   alpha=edgeScale*(mode==9?.00055:.00024)*clamp(6*(.9-f),0.,1.);
   if(mode==2||mode==4||mode==6)alpha*=-1;
   if(mode==11&&f<.5)alpha=0;
   double a=0;
   for(int i=1;i<=n;i++){
       int x=cur.a[i];double b=origin[x],u=fast[x],v=slow[x];
       double d=mode<=2||mode==9||mode>=11?v-i:mode<=4?u-v:mode<=6?u-b:mode==7?.5*(b+u)-i:mode==8?v-b:0.;
       if(mode==12)d=u-i;
       if(mode==13)d=b-i;
       if(mode==14)d=(.68*u+.55*b-.23*v)-i;
       guide[x]=lround(d);
       pref[i]=pref[i-1]+guide[x];
       a+=d*d;
   }
   dist+=a;lab+=f;
}
inline double tilt(int a,int b,int c,int d){
    if(!alpha)return 0.;
    int t=(pref[b]-pref[a])*(d-b)+(pref[c]-pref[b])*(d-c-b+a)-(pref[d]-pref[c])*(c-a);
    return clamp(alpha*t,-.55*edgeScale,.55*edgeScale);
}
}
