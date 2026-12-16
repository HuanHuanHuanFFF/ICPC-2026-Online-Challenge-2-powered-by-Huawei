#include "../assignment.hpp"
#include <cstdio>
#include <vector>
#include <cassert>
#include <cmath>
#include <numeric>
#include <algorithm>
#include <ctime>
using namespace std;
constexpr int N=510;
double v[N],mu[N],t0[N],std0[N],initial[N],x[N],w[N][N],cost[N][N],z[N],target[N],temp[N][N],u[N],vv[N],mid[N];
int n,m,l[N],r[N],ord[N],succ[N],prevv[N];
vector<int> pre[N],post[N];
double relaxed(int i,int j,double strength,bool variance){
    double dist=x[i]+1-(j?x[j]:n+1);
    double scale=variance?1600./(std0[i]*std0[i]+std0[j]*std0[j]+400.):1.;
    return strength*min(scale,4.)*dist*dist-w[i][j];
}
int weak=0;
void assign1(double strength,bool variance=false){
    for(int i=0;i<=n;i++)for(int j=0;j<=n;j++)cost[i][j]=relaxed(i,j,strength,variance);
    auto result=minAssignment(n+1,[](int a,int b){return cost[a][b];});
    for(int i=0;i<=n;i++)succ[result.second[i]]=i,prevv[i]=result.second[i];
    for(int i=0;i<=n;i++)if(cost[i][succ[i]]>1.e5)weak++;
}
void adjust(double kappa,int reps,double cap,double alpha,bool variable){
    for(int i=1;i<=n;i++)ord[i]=i;
    for(int h=0;h<reps;h++){
        if(h%3==0){
            sort(ord+1,ord+n+1,[](int a,int b){return x[a]!=x[b]?x[a]<x[b]:a<b;});
            for(int i=1;i<=n;i++)target[ord[i]]=i;
        }
        for(int j=1;j<=n;j++){
            int i=h%2?n+1-j:j;
            double a=variable?clamp(800./(100.+std0[i]*std0[i]),.2,8.):1.;
            double wa=a+cap;
            double val=a*mu[i]+cap*target[i];
            if(alpha>0){
                for(int k:pre[i])if(x[k]+1>=x[i]){val+=alpha*(x[k]+1);wa+=alpha;}
                for(int k:post[i])if(x[k]-1<=x[i]){val+=alpha*(x[k]-1);wa+=alpha;}
            }
            int before=prevv[i],after=succ[i];
            double right=after?x[after]:double(n+1);
            double newx=(val+kappa*(x[before]+right))/(wa+2*kappa);
            x[i]=clamp(newx,(double)l[i],(double)r[i]);
        }
    }
}
void soft(double strength,double heat,double ratio){
    for(int i=0;i<=n;i++){
        u[i]=vv[i]=1;
        for(int j=0;j<=n;j++)temp[i][j]=w[i][j]< -1.e5?0.:exp(clamp(-relaxed(i,j,strength,false)/heat,-55.,28.));
    }
    for(int k=0;k<10;k++){
        for(int i=0;i<=n;i++){
            double a=0;for(int j=0;j<=n;j++)a+=temp[i][j]*vv[j];
            u[i]=1./max(1.e-40,a);
        }
        fill(mid,mid+n+1,0.);
        for(int i=0;i<=n;i++)for(int j=0;j<=n;j++)mid[j]+=temp[i][j]*u[i];
        for(int j=0;j<=n;j++)vv[j]=1./max(1.e-40,mid[j]);
    }
    for(int k=0;k<9;k++){
        double a[N]={},p[N]={};
        for(int i=0;i<=n;i++)for(int j=0;j<=n;j++){
            double weight=temp[i][j]*u[i]*vv[j];
            a[i]+=weight*(j?x[j]-1:n);
            a[j]+=weight*(x[i]+1);
            p[i]+=weight;p[j]+=weight;
        }
        for(int i=1;i<=n;i++)x[i]=clamp((mu[i]+ratio*a[i])/(1.+ratio*p[i]),double(l[i]),double(r[i]));
    }
}
template<class T>void load(T *p,int n){assert(fread(p,sizeof(T),n,stdin)==size_t(n));}
void artifact(const char* filename){
    auto f=freopen(filename,"rb",stdin);assert(f);
    load(&n,1);load(&m,1);assert(n<=500&&n>=2);
    for(auto y:{mu,t0,std0,initial})load(y+1,n);
    load(l+1,n);load(r+1,n);
    for(int i=0;i<m;i++){int a,b;load(&a,1);load(&b,1);post[a].push_back(b);pre[b].push_back(a);}
    for(int i=0;i<=n;i++)load(w[i],n+1);
    assert(fgetc(stdin)==EOF);fclose(stdin);
}
int main(int argc,char**argv){
    assert(argc==2);
    artifact(argv[1]);
    for(int mode=0;mode<18;mode++){
        auto start=clock();weak=0;
        for(int i=1;i<=n;i++)x[i]=mode==10?t0[i]:mode==11?initial[i]:mu[i];
        if(mode==0)fill(x+1,x+n+1,0.);
        if(mode>=2){
            double power=mode==3?.00035:mode==4?.00004:.000115;
            double reg=mode==5?14.:mode==6?1.2:4.;
            double cap=mode==8?1.0:mode==9||mode==12?.35:0.;
            double penalty=mode==9||mode==12?2.0:0.;
            if(mode>=13){
                int rounds=mode>=16?3:1;
                for(int k=0;k<rounds;k++)soft(power,mode==13||mode==16?.18:mode==14||mode==17?.085:.046,2.8);
            }else{
                int rounds=mode>=7&&mode<=9?4:1;
                for(int k=0;k<rounds;k++){
                    assign1(power,mode==12);
                    adjust(reg,18,cap,penalty,mode==12);
                }
            }
        }
        printf("%d %.6f %d",mode,(clock()-start)*(1./CLOCKS_PER_SEC),weak);
        for(int i=1;i<=n;i++)printf(" %.6f",x[i]);
        printf("\n");
    }
}
