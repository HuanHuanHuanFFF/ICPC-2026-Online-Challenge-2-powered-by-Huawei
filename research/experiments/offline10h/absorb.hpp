// T82. Interleave two inherited lists. Neither order is taken from an external answer.
namespace Absorb{
struct Lane{int p[N],o[N],need[N],m;};
Lane a[2];
int rank0[N];
unsigned char path[N][N][2];
double score[N][N][2];
double join(const Plan &base,bitset<N> tag,Plan &result){
    a[0].m=a[1].m=0;
    for(int i=1;i<=n;i++){
        int x=base.a[i],u=tag[x];
        Lane &r=a[u];int k=rank0[x]=++r.m;
        r.p[k]=x;r.o[k]=r.o[k-1]+V[x].o;
        int z=0;for(int y:V[x].pre)if(tag[y]!=u)z=max(z,rank0[y]);
        r.need[k]=z;
    }
    double c=base.g*invB,d=base.g*.000002;
    int m=a[0].m,h=a[1].m;
    score[0][0][0]=score[0][0][1]=0.;
    for(int i=0;i<=m;i++)for(int j=!i;j<=h;j++){
        for(int u=0;u<2;u++){
            auto &r=a[u];
            int k=u?j:i,b=u?i:j,x=r.p[k];
            auto &best=score[i][j][u];best=-1.e80;
            if(!k||r.need[k]>b||V[x].l>i+j||V[x].r<i+j)continue;
            int y=i-!u,z=j-u;
            auto alt=[&](int t){
                auto e=E[a[t].p[t?z:y]][x];
                return score[y][z][t]+e.g-d*e.e;
            };
            double v=alt(0),w=alt(1);
            path[i][j][u]=w>v;
            best=max(v,w)-c*V[x].p*(a[0].o[y]+a[1].o[z]);
        }
    }
    int s=score[m][h][1]>score[m][h][0];
    double gain=score[m][h][s]-(base.g-Q-d*base.e-c*(base.c-Cbase));
    if(gain>1.e-4){
        for(int i=n;i;i--){
            auto v=path[m][h][s];
            result.a[i]=a[s].p[s?h--:m--];s=v;
        }
        result.assess();
    }
    return gain;
}
}
