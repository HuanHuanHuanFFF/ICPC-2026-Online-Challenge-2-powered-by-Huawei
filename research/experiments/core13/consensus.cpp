// Price whether a third node occurs before or after a prospective arc.
// A feasible tour agrees on a pair in four copies, one in each incident
// in/out arc (incl. the dummy's two links). Split a signed price among
// those copies and take a subgradient step towards agreement.
#define main oldmain
#include "../../solvers/CF2291A-Relay-Search-Astra-V12.2.cpp"
#undef main
namespace relax {
struct Prices {
    double u[N][N],v[N][N];
} row,col;
double scale,b0,ref,arc[N][N],raw[N][N];
int signOut[N][N],signIn[N][N],to[N];
bool valid[N][N];
bitset<N> early[N];
void setup(){
    scale=1./(budget*edgeScale);
    ref=max(1,best.quality);
    b0=fixedCost*scale;
    for(int i=1;i<=n;++i){
        early[i]=before[i];
        for(int j=1;j<=n;++j)if(i!=j&&hi[j]<=lo[i])early[i].set(j);
    }
    for(int i=1;i<=n;++i)for(int j=1;j<=n;++j)
        if(early[j][i])early[j]|=early[i];
    for(int i=1;i<=n;++i)for(int j=1;j<=n;++j)if(i!=j){
        double x=len[i]*price[j]*scale,y=len[j]*price[i]*scale;
        double k=(x-y)*.125;
        row.u[i][j]=col.u[i][j]=k;
        if(i<j)b0+=(x+y)*.5;
    }
    for(int i=0;i<=n;++i){
        for(int j:goodNext[i])valid[i][j]=true;
        if(i)valid[i][0]=hi[i]==n,valid[0][i]=lo[i]==1;
        for(int j=0;j<=n;++j)if(valid[i][j]){
            if(early[i][j])valid[i][j]=false;
            raw[i][j]=(edge[i][j].risk*2.e-6-edge[i][j].gain/ref)/edgeScale;
        }
    }
}
constexpr double no=1e9;
void cost(){
    // row positive = third vertex comes after this edge.
    // For the tail itself we force negative, for the head positive.
    for(int i=1;i<=n;++i){
        for(int t=1;t<=n;++t){
            row.v[i][t]=-row.u[i][t]+(early[t][i]?no:0.);
            col.v[i][t]=-col.u[i][t]+(early[t][i]||i==t?no:0.);
            if(early[i][t]||i==t)row.u[i][t]=no;
            if(early[i][t])col.u[i][t]=no;
        }
        row.v[0][i]=no;
        col.u[0][i]=no;
    }
    for(int i=0;i<=n;++i)for(int j=0;j<=n;++j){
        double z=no;
        if(valid[i][j]){
            z=raw[i][j];
            for(int t=1;t<=n;++t){
                double a=row.u[i][t]+col.u[j][t],b=row.v[i][t]+col.v[j][t];
                z+=min(a,b);
            }
        }
        arc[i][j]=z;
    }
}
double relax(int epoch,int total){
    cost();
    auto [lower,pattern]=minAssignment(n+1,[](int i,int j){return arc[i][j];});
    double gap=((best.cost*scale)-(best.quality-qsum)/ref/edgeScale+2e-6*best.risk/edgeScale)-(b0+lower);
    double check=0,used=0,base=0,hit=0;
    for(int j=0;j<=n;++j){
        int i=pattern[j];to[i]=j;
        check+=arc[i][j];
        int x=best.a[j],y=best.a[j+1];used+=arc[x][y];
        base+=raw[x][y];
        if(pattern[y]==x)++hit;
        for(int t=1;t<=n;++t){
            double a=row.u[i][t]+col.u[j][t],b=row.v[i][t]+col.v[j][t];
            signOut[i][t]=signIn[j][t]=a<b?1:a>b?-1:0;
        }
    }
    if(abs(check-lower)>1.e-6||gap< -1.e-5||used-base+b0>best.cost*scale+1.e-5)abort();
    double norm=0;
    for(int i=1;i<=n;++i)for(int j=1;j<i;++j){
        if(early[i][j]||early[j][i])continue;
        double m=(signOut[i][j]+signIn[i][j]-signOut[j][i]-signIn[j][i])*.25;
        norm+=pow(signOut[i][j]-m,2)+pow(signIn[i][j]-m,2)
             +pow(signOut[j][i]+m,2)+pow(signIn[j][i]+m,2);
    }
    if(epoch==0||epoch==total||!(epoch&(epoch-1))){
        double pts=1.e2*exp(best.value())/(qsum+1.e5*(n-1));
        cout<<epoch<<" "<<elapsed()<<" "<<pts*expm1(gap*edgeScale)<<" "
            <<(used-lower)*edgeScale*pts<<" "<<(gap-used+lower)*edgeScale*pts<<" "
            <<hit/(n+1)<<" "<<sqrt(norm)<<"\n";
    }
    double step=gap/max(1.,norm)*.55;
    for(int i=1;i<=n;++i)for(int j=1;j<=n;++j)if(i!=j){
        if(early[i][j])row.u[i][j]=-row.v[i][j],col.u[i][j]=-col.v[i][j];
        if(early[i][j]||early[j][i])continue;
        double m=(signOut[i][j]+signIn[i][j]-signOut[j][i]-signIn[j][i])*.25;
        row.u[i][j]+=step*(signOut[i][j]-m);
        col.u[i][j]+=step*(signIn[i][j]-m);
    }
    for(int i=1;i<=n;++i)row.u[i][i]=0;
    return gap;
}
}
int main(int,char**argv){
    readInput();prepare();
    ifstream f(argv[1]);
    for(int i=1;i<=n;++i)f>>best.a[i];
    if(!f)return 2;
    best.measure();assert(rescue13::valid(best));
    relax::setup();
    int steps=atoi(argv[2]);
    for(int i=0;i<=steps;++i)relax::relax(i,steps);
}
