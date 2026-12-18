namespace Stitch {
constexpr int K=32;
int h[K][N],r;
void save(){copy_n(best.a+1,n,h[r++%K]+1);}
struct State{bitset<N>b;int key,o,l,u;};
struct Cell{double v;int x;};
int link[N][K*K];
void finish(){
    if(!feasible||n<2||best.g<1||r<2)return;
    int m=min(r,K),w=1;
    State p[K]{},s[2][K]{};
    Cell a[2][K*K];
    a[0][0]={0.,0};s[0][0].u=1;
    double c=best.g*invB,e=best.g*.000002;
    for(int t=1;t<=n;t++){
        if(!(t&63)&&cpu()>LIMIT+.08)return;
        State *old=s[1-(t&1)],*next=s[t&1];
        Cell *f=a[1-(t&1)],*g=a[t&1];
        int count=0,len=0;
        for(int i=0;i<m;i++){
            int x=h[i][t];auto&v=p[i];
            v.b[x]=1;v.o+=V[x].o;v.key^=x+x*x*512;
            int j=0;
            while(j<count&&(next[j].key!=v.key||next[j].b!=v.b))++j;
            if(j<count)continue;
            v.l=len;
            for(int b=0;b<w;b++){
                auto&z=old[b];
                int y=z.key^v.key,k=y&511;
                if(!k||k>n||y!=k+k*k*512)continue;
                auto q=z.b;q[k]=1;
                if(q!=v.b)continue;
                double top=-1.e100;int at=-1;
                for(int j=z.l;j<z.u;j++){
                    auto u=E[f[j].x][k];
                    double d=f[j].v+u.g-e*u.e;
                    if(d>top)top=d,at=j;
                }
                link[t][len]=(at<<9)|k;
                g[len++]={top-c*(ll(z.o)*V[k].p),k};
            }
            v.u=len;next[count++]=v;
        }
        w=count;
    }
    auto&z=s[n&1][0];
    auto*f=a[n&1];int x=z.l;
    for(int i=x+1;i<z.u;i++)if(f[i].v>f[x].v)x=i;
    Plan out=best;
    for(int i=n;i;i--){int k=link[i][x];out.a[i]=k&511;x=k>>9;}
    out.assess();
    if(out.c<=B&&out.value()>bestVal+1.e-14)best=out,bestVal=out.value();
}
}
