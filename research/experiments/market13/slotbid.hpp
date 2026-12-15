int marketMode;
namespace market {
// At the post-move cut k, how much could this port recover by stealing
// a partner? Take the best counterbid across *all* placements p, with
// both the buyer and the target allowed to move, and price the seller.
constexpr int bin=4, K=N/bin+2;
float U[N][K],V[N][K],coutside[N][K],cinside[N][K];
int slot[N],ref[N];
double last;
void prices(const Route &s) {
    last=elapsed();
    int mode=marketMode%10, m=n/bin;
    float owner=mode==2?0: .78f;
    bool shift=mode!=1;
    float drag=mode==5?.24f:.62f;
    for(int t=1;t<=n;++t)slot[s.a[t]]=t;
    for(int x=0;x<=n;++x) {
        int prev=x?slot[x]-1:n, next=x?slot[x]:0;
        int from[2]={prev,next};
        for(int b=0;b<2;++b) {
            float *cost=b?coutside[x]:cinside[x];
            if(!x){
                fill_n(cost,m+1,2.f);
                cost[from[b]/bin]=0;
                continue;
            }
            for(int d:{1,-1}) {
                int k=from[b];
                float acc=0;
                for(;;k+=d) {
                    if(k<0||k>n)break;
                    if(k!=from[b]) {
                        int y=s.a[k+(d==-1)];
                        double z=(len[y]*price[x]-len[x]*price[y])*unitCost;
                        bool conflict=d==1?after[x][y]:before[x][y];
                        int dest=k+1-b;
                        acc=clamp(acc+drag*float(d*z)+.0045f+
                             .30f*conflict+.28f*(dest<lo[x]||dest>hi[x]),-.52f,2.7f);
                    }
                    int j=k/bin;
                    if(k==from[b]||k%bin==(d<0?bin-1:0))cost[j]=acc;
                    else cost[j]=min(cost[j],acc);
                }
            }
        }
    }
    for(int x=0;x<=n;++x){
        fill_n(U[x],m+1,-1.1f);
        fill_n(V[x],m+1,-1.1f);
    }
    for(int t=0;t<=n;++t) {
        int x=s.a[t],y=s.a[t+1];
        float pay=owner*min(1.3f,tab[x][y].credit);
        for(int z=1;z<=n;++z){
            if(z!=x && globalSearch::loss[z][y]<1e20){
                float v=pay-tab[z][y].credit;
                if(v>-.85f)for(int k=0;k<=m;++k)
                    U[z][k]=max(U[z][k],v-cinside[y][k]);
            }
            if(z!=y && globalSearch::loss[x][z]<1e20){
                float v=pay-tab[x][z].credit;
                if(v>-.85f)for(int k=0;k<=m;++k)
                    V[z][k]=max(V[z][k],v-coutside[x][k]);
            }
        }
    }
    double mean=0;
    for(int x=1;x<=n;++x){
        if(shift&&mode!=4)for(int d:{1,-1}){
            for(int t=d>0?m-1:1;t>=0&&t<=m;t-=d){
                int h=min(t,t+d)*bin;
                float z=0;
                for(int r=1;r<=bin;++r) {
                    int y=s.a[h+r];
                    double step=(len[y]*price[x]-len[x]*price[y])*unitCost;
                    bool conflict=d==1?after[x][y]:before[x][y];
                    z+=drag*float(d*step)+.0045f+.30f*conflict+
                       .28f*(h+r<lo[x]||h+r>hi[x]);
                }
                U[x][t]=max(U[x][t],U[x][t+d]-z);
                V[x][t]=max(V[x][t],V[x][t+d]-z);
            }
        }
        if(!shift){
            float u=U[x][slot[x]/bin],v=V[x][(slot[x]-1)/bin];
            fill_n(U[x],m+1,u);
            fill_n(V[x],m+1,v);
        }
        mean+=U[x][slot[x]/bin]+V[x][(slot[x]-1)/bin];
    }
    float bias=mean/(2*n),scale=mode==5?.8f:.58f;
    for(int x=0;x<=n;++x)for(int k=0;k<=m;++k){
        U[x][k]=scale*clamp(U[x][k]-bias,-.55f,.55f);
        V[x][k]=scale*clamp(V[x][k]-bias,-.55f,.55f);
    }
}
inline float credit(int x,int y,int k,float c) {
    return marketMode ? c+U[x][k/bin]+V[y][k/bin] : c;
}
}
