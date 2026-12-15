// Full binary orientation grammar on each interval, arbitrary forest on top.
// A relaxation: tangent log, ignore the hard resource cap. All precedence edges
// and position windows hold exactly. No approximations on ports or tree depth.
#define main original_main
#include "../../solvers/CF2291A-Relay-Search-Astra-V12.cpp"
#undef main
namespace gram {
constexpr int M=25;
double w[N][N];
int head[M][2*M][N];
vector<double> states;
double dp[N][N],saved[N];
int W;
long long joins;
inline double* state(int l,int m,int off){
    return &states[head[m][off+M][l]];
}
// A(i,j)+link(j,k)+B(k,z) => C(i,z); max-plus hook.
inline void cat(double *c,int m,int shift1,int shift2,int a,int b,
                int l1,int l2,int x1,int x2,double adj){
    double *u=state(l1,a,x1),*v=state(l2,b,x2);
    double hook[M];
    for(int i=0;i<a;++i){
        fill_n(hook,b,-INF);
        for(int j=0;j<a;++j){
            double z=u[i*a+j];
            if(z<=-INF/2)continue;
            z+=adj;
            for(int k=0;k<b;++k)hook[k]=max(hook[k],z+w[l1+j][l2+k]);
        }
        double *q=c+(i+shift1)*m+shift2;
        for(int k=0;k<b;++k){
            double z=hook[k];
            if(z<=-INF/2)continue;
            for(int j=0;j<b;++j)q[j]=max(q[j],z+v[k*b+j]);
        }
    }
    ++joins;
}
double bound(int width){
    W=min(n,width);
    int size=0;
    for(int m=1;m<=W;++m)
        for(int d=m-W;d<=W-m;++d)
            for(int l=1;l+m-1<=n;++l){
                head[m][d+M][l]=size;
                size+=m*m;
            }
    states.assign(size,-INF);
    for(int i=0;i<=n;++i)for(int j=1;j<=n;++j){
        auto e=edge[cur.a[i]][cur.a[j]];
        w[i][j]=e.gain/double(cur.quality)-e.risk*2e-6;
    }
    for(int l=1;l<=n;++l){
        int x=cur.a[l];
        for(int d=max(1-W,lo[x]-l);d<=min(W-1,hi[x]-l);++d)
            *state(l,1,d)=0;
    }
    for(int m=2;m<=W;++m)
        for(int l=1;l+m-1<=n;++l){
            int r=l+m-1;
            int last=l-1;
            for(int a=1;a<m;++a){
                int b=m-a,u=l+a;
                for(int y:succ[cur.a[u-1]])if(pos[y]<=r)last=max(last,pos[y]);
                bool swapOk=last<u;
                double fee=w[u-1][u];
                ll dc=(sumLen[r]-sumLen[u-1])*(sumPrice[u-1]-sumPrice[l-1])
                     -(sumLen[u-1]-sumLen[l-1])*(sumPrice[r]-sumPrice[u-1]);
                double both=-fee-dc/double(budget);
                for(int d=max(m-W,1-l);d<=min(W-m,n-r);++d){
                    double *c=state(l,m,d);
                    cat(c,m,0,a,a,b,l,u,d,d,-fee);
                    if(swapOk)cat(c,m,a,0,b,a,u,l,d-a,d+b,both);
                }
            }
        }
    for(int i=0;i<=n;++i)fill_n(dp[i],n+1,-INF);
    dp[0][0]=0;
    for(int i=0;i<n;++i){
        for(int j=i+1;j<=min(n,i+W);++j){
            saved[j]=-INF;
            for(int k=max(0,i-W+1);k<=i;++k)
                saved[j]=max(saved[j],dp[i][k]+w[k][j]-w[i][i+1]);
        }
        for(int m=1;m<=min(W,n-i);++m){
            double *c=state(i+1,m,0);
            for(int j=0;j<m;++j)for(int k=0;k<m;++k){
                auto &v=dp[i+m][i+1+k];
                v=max(v,saved[i+1+j]+c[j*m+k]);
            }
        }
    }
    return *max_element(dp[n]+1,dp[n]+n+1);
}
}
#ifndef CHECK_PARSE
int main(int,char**argv){
    readInput();prepare();
    ifstream f(argv[1]);
    for(int i=1;i<=n;++i)f>>cur.a[i];
    if(!f)return 2;
    cur.measure();record(cur);refresh(1,n);
    int w=atoi(argv[2]);
    if(w<=0||w>22||!cur.quality)return 4;
    double cap=gram::bound(w);
    assert(cap>=-1.e-9);
    cout<<setprecision(13)<<cap<<" "<<gram::states.size()<<" "<<gram::joins<<" "<<elapsed()<<"\n";
}
#endif
