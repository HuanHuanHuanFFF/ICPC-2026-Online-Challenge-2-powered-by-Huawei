#include <cstdio>
#include <cstdlib>
#include <vector>
#include <cmath>
#include <cassert>
#include <algorithm>
#include <numeric>
#include <ctime>
using namespace std;
const int N=505;
struct Arc{int i,j;double w,t;};
struct Path{
    vector<Arc> links;
    double prior[N][N],val[N][N],p[N][N],q[N][N],s[N][N],mass[N],adj[N][N];
    double mu[N],sd[N],order[N],occ[N],pos[N],rates[N],gain[N][N],g0[N][N];
    int n,hint[N];bool allowed[N][N];
    double solve(int rep,bool keep){
        for(int t=0;t<n;t++)for(int i=0;i<n;i++)val[t][i]=p[t][i]*rates[i];
        double norm=0.;
        for(int t=0;t<n;t++){
            auto row=q[t];
            if(t==0)fill(row,row+n,1.);
            else{
                fill(row,row+n,0.);auto bef=q[t-1];
                for(auto [i,j,w,h]:links)row[j]+=w*bef[i];
            }
            double d=0.;
            for(int i=0;i<n;i++){row[i]*=val[t][i];d+=row[i];}
            if(d<=0||!isfinite(d)){fprintf(stderr,"empty %d %d\n",rep,t);exit(7);}
            norm+=log(d);mass[t]=d;double z=1./d;
            for(int i=0;i<n;i++)row[i]*=z;
        }
        fill(occ,occ+n,0.);fill(pos,pos+n,0.);
        for(auto& e:links)e.t=0.;
        for(int t=n-1;t>=0;t--){
            double* r=s[t];
            if(t==n-1)fill(r,r+n,1.);
            else{
                double g[N],*nxt=s[t+1],coef=1./mass[t+1];
                for(int i=0;i<n;i++)g[i]=nxt[i]*val[t+1][i]*coef;
                fill(r,r+n,0.);
                if(keep){for(auto& e:links){
                    double a=e.w*g[e.j];
                    r[e.i]+=a;e.t+=q[t][e.i]*a;
                }}else{for(auto [i,j,w,h]:links)r[i]+=w*g[j];}
            }
            double total=0.;
            for(int i=0;i<n;i++){
                double a=r[i]*q[t][i];
                occ[i]+=a;pos[i]+=(t+1)*a;total+=a;
            }
            if(abs(total-1.)>1.e-6||!isfinite(total)){fprintf(stderr,"mass %d %g\n",rep,total);exit(6);}
        }
        return norm;
    }
    void input(){
        if(fread(&n,4,1,stdin)!=1||n<1||n>500)abort();
        for(int i=0;i<n;i++)if(fread(prior[i],8,n,stdin)!=size_t(n))abort();
        for(int i=0;i<n;i++)if(fread(gain[i],8,n,stdin)!=size_t(n))abort();
        if(fread(mu,8,n,stdin)!=size_t(n)||fread(hint,4,n,stdin)!=size_t(n))abort();
        for(int i=0;i<n;i++){
            sd[i]=0.;for(int j=0;j<n;j++)sd[i]+=prior[i][j]*(j+1-mu[i])*(j+1-mu[i]);
            sd[i]=sqrt(sd[i]+5.);
        }
    }
    double experiment(int mode,int k,double temp,double power,double local,int rep,double rate){
        links.clear();int i0[N];
        for(int i=0;i<n;i++)for(int j=0;j<n;j++){
            double gap=(mu[i]+1-mu[j]);
            double bias=local*gap*gap/(sd[i]*sd[i]+sd[j]*sd[j]);
            g0[i][j]=gain[i][j]-bias;
            allowed[i][j]=false;
        }
        for(int j=1;j<n;j++)allowed[hint[j-1]][hint[j]]=true;
        for(int axis=0;axis<2;axis++)for(int i=0;i<n;i++){
            iota(i0,i0+n,0);
            auto cmp=[&](int a,int b){return (axis?g0[a][i]:g0[i][a])>(axis?g0[b][i]:g0[i][b]);};
            if(k<n)nth_element(i0,i0+k,i0+n,cmp);
            for(int h=0;h<min(k,n);h++)if(axis)allowed[i0[h]][i]=true;else allowed[i][i0[h]]=true;
        }
        for(int i=0;i<n;i++){
            double m=*max_element(prior[i],prior[i]+n);
            for(int t=0;t<n;t++)p[t][i]=prior[i][t]==0?0.:pow(max(1.e-15,prior[i][t]/m),power);
            rates[i]=1.;
            for(int j=0;j<n;j++)if(i!=j&&allowed[i][j]&&gain[i][j]>=-1.e4)
                links.push_back({i,j,exp(clamp(g0[i][j]/temp,-22.,18.)),0.});
        }
        double norm=0.;
        for(int it=0;it<=rep;it++){
            norm=solve(it,it==rep);
            if(it<rep)for(int i=0;i<n;i++)rates[i]*=exp(clamp(-rate*log(max(1.e-30,occ[i])),-2.,2.));
        }
        return norm;
    }
    void output(){
        if(fwrite(occ,8,n,stdout)!=size_t(n)||fwrite(pos,8,n,stdout)!=size_t(n))abort();
        for(int i=0;i<n;i++)fill(adj[i],adj[i]+n,0.);
        for(auto e:links)adj[e.i][e.j]=e.t;
        for(int i=0;i<n;i++)if(fwrite(adj[i],8,n,stdout)!=size_t(n))abort();
    }
} f;
int main(int argc,char**argv){
    if(!freopen(argv[1],"rb",stdin)||!freopen(argv[2],"wb",stdout))return 4;
    f.input();int n=f.n;
    if(argc==4){
        double q=f.experiment(0,n,.2,1.,0.,0,0.);
        fprintf(stderr,"%.14g\n",q);f.output();
    }else{
        for(int i=0;i<9;i++){
            auto tick=clock();
            double norm=f.experiment(i,i==8?32:10,i==2?.18:i==3?.30:.24,i==4?.27:i==5?1.2:.65,i==6?.14:.0,i==0?0:i==7?12:5,.50);
            fprintf(stderr,"%d %.6f %d %.8f\n",i,(clock()-tick)*(1./CLOCKS_PER_SEC),int(f.links.size()),norm);
            f.output();
        }
    }
    return fclose(stdout);
}
