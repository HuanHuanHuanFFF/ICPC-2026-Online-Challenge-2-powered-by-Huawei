namespace Motion{
int mode,pref[N],guide[N];
double rate,sec;
inline double tilt(int a,int b,int c,int d){
    if(!rate)return 0.;
    int t=(pref[b]-pref[a])*(d-b)+(pref[c]-pref[b])*(d-c-b+a)-(pref[d]-pref[c])*(c-a);
    return clamp(rate*t,-.95*edgeScale,.95*edgeScale);
}
inline void tick(double f){
    rate=(mode&&mode!=12?(mode==8?-.0006:mode==9?.0002:.0006)*edgeScale:0.)*clamp((.78-f)*4.,0.,1.);
}
}
