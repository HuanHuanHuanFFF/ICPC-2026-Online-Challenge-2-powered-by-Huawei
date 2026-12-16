// T33. Interval order with fewest ideals or labelled states.
// Saturation does not change any answer strictly below CAP.
namespace Schedule {
using U=unsigned long long;
constexpr U CAP=1000000000000000ULL;
struct Metric {U sets,labels;int peak;};
U bill(int w,bool labels){
    if(w>=51)return CAP;
    U x=1ULL<<(w-1);
    return labels?min(CAP,(x*(w+1))>>1):x;
}
U dp[N][N];unsigned char via[N][N];short active[N][N];int ab[N],ba[N];
int event[2*N],opened[N],closed[N],node[N],sweep[N];
void prepare(const int *a,const int *b){
    for(int i=1;i<=n;i++){ab[a[i]]=i;ba[b[i]]=i;}
    for(int j=0;j<=n;j++)active[0][j]=j;
    for(int i=1;i<=n;i++){
        int t=ba[a[i]];
        for(int j=0;j<=n;j++)active[i][j]=active[i-1][j]+1-2*(j>=t);
    }
}
Metric choose(const int *a,const int *b,int mode){
    if(mode<2){
        U cost[N+2]={};
        for(int i=1;i<=n;i++)cost[i]=bill(i,mode==1);
        dp[0][0]=0;
        for(int i=0;i<=n;i++)for(int j=!i;j<=n;j++){
            int u=active[i][j]+1;
            U x=i?dp[i-1][j]+(j>=ba[a[i]]?cost[u]:0):CAP*3;
            U y=j?dp[i][j-1]+(i>=ab[b[j]]?cost[u]:0):CAP*3;
            dp[i][j]=min(CAP,min(x,y));via[i][j]=x<=y;
        }
        int i=n,j=n;
        while(i+j){int k=i+j;event[k]=via[i][j]?a[i--]:b[j--];}
    }else{
        for(int i=1;i<=n;i++)event[2*i-1]=a[i],event[2*i]=b[i];
    }
    for(int i=1;i<=n;i++)opened[i]=0;
    int done=0,w=0,peak=0;
    U z=0,v=0;
    for(int k=1;k<=2*n;k++){
        int x=event[k];
        if(!opened[x]){opened[x]=k;w++;peak=max(peak,w);}
        else{
            node[++done]=x;closed[x]=done;sweep[done]=k;
            v=min(CAP,v+bill(w,false));z=min(CAP,z+bill(w,true));w--;
        }
    }
    assert(!w&&done==n);
    if(mode<2)assert((mode==1?z:v)==dp[n][n]);
    return {min(CAP,v+1),z,peak};
}
}
