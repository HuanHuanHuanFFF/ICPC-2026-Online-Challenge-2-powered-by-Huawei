// T05. Exact integral of a piecewise-linear convex function over a weighted slot.
namespace Rent{
struct Axis {
    long double p[N],o[N],rho[N],f[N],g[N],t[N],base[N],lo[N],flow[N][N],fixed;
    int rank[N],order[N];
    void init(long double a,int reps){
        fixed=0;
        for(int i=1;i<=n;i++){
            p[i]=V[i].p+a*V[i].o; o[i]=V[i].o; order[i]=i;
            fixed-=.5*o[i]*p[i];
            for(int j=1;j<i;j++)fixed-=a*o[i]*o[j];
        }
        for(int z=0;z<reps;z++){
            for(int i=1;i<=n;i++)for(int j:V[i].suc){
                long double d=(o[i]/p[i]-o[j]/p[j])/(1/p[i]+1/p[j]);
                d=max(d,-flow[i][j]);flow[i][j]+=d;o[i]-=d;o[j]+=d;
            }
        }
        sort(order+1,order+n+1,[&](int i,int j){return o[i]*p[j]<o[j]*p[i];});
        for(int k=1;k<=n;k++){
            int j=order[k];rank[j]=k;rho[k]=o[j]/p[j];lo[j]=t[k-1];
            t[k]=lo[j]+p[j];
            f[k]=f[k-1]+o[j];
            g[k]=g[k-1]+p[j]*(f[k-1]+.5*o[j]);
            base[j]=g[k]-g[k-1]-o[j]*(lo[j]+.5*p[j]);
        }
        for(int i=1;i<=n;i++){
            fixed+=V[i].o*t[n]-o[i]*(lo[i]+.5*p[i]);
            for(int j:V[i].suc)fixed+=flow[i][j]*.5*(p[i]+p[j]);
        }
    }
    long double area(long double a)const{
        if(a<=0.)return 0;
        if(a>=t[n])return g[n];
        int k=lower_bound(t+1,t+n+1,a)-t;
        long double d=a-t[k-1];
        return g[k-1]+d*(f[k-1]+.5*d*rho[k]);
    }
    long double fee(int x,long double a)const{
        return x?area(a+p[x])-area(a)-o[x]*(a+.5*p[x])-base[x]:0.;
    }
    long double verify(const Plan& plan)const{
        long double pos[N],sum=fixed+Cbase,a=0.;
        for(int i=1;i<=n;i++){
            int x=plan.a[i];pos[x]=a+.5*p[x];
            long double v=fee(x,a);
            if(v<-.001)abort();
            sum+=v;
            for(int j:V[x].pre)sum+=flow[j][x]*(pos[x]-pos[j]-.5*(p[j]+p[x]));
            a+=p[x];
        }
        if(abs(sum-plan.c)>.01)abort();
        return sum-plan.c;
    }
} ax[3];
void init(){ax[0].init(0.,0);ax[1].init(.2L,0);ax[2].init(.2L,18);}
int count;
void add(double *x,int i,long double unit){
    if(++count%32==1)for(auto& a:ax)a.verify(cur);
    int v=cur.a[i],u=cur.a[i+1];
    for(int j=0;j<3;j++){
        auto& a=ax[j];long double t=pp[i]+(j?.2L:0.L)*po[i];
        *x++=a.fee(v,t-a.p[v])*unit;*x++=a.fee(u,t)*unit;
        *x++=v?(t-a.p[v]-a.lo[v])/a.t[n]:0;
        *x++=u?(t-a.lo[u])/a.t[n]:0;
    }
    auto val=[](int v,int i)->long double{
        if(!v)return 0;
        int t=clamp(i-1,Mast::lo[v],Mast::hi[v]);
        return Mast::y0[v][t];
    };
    *x++=val(v,i)*unit;*x++=val(u,i+1)*unit;
}
}
