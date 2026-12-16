namespace Drift {
int mode,guide[N],H[N];
double c,cap,timecost;
long long edges;
inline double change(int a,int b,int k,int d){
    int v=(H[b]-H[a])*(d-b)+(H[k]-H[b])*(d-k-b+a)-(H[d]-H[k])*(k-a);
    double z=v;
    if(mode==6)z+=.5*((b-a)*(d-b)*(d-b)+(k-b)*(d-k-b+a)*(d-k-b+a)+(d-k)*(k-a)*(k-a));
    return clamp(c*z,-cap,cap);
}
}
