// T39b. Only completed records are in the input. Slot t=0 is the dummy.
#include <cstdio>
#include <cmath>
#include <cassert>
#include <algorithm>
#include <vector>
#include <array>
#include <cstdint>
#include <chrono>
#ifdef _WIN32
#include <io.h>
#include <fcntl.h>
#endif
using namespace std;
constexpr int N=505;
int n;
struct Arc {int i,j;double p;};
double w[N][N],d0[N][N],a[N],b[N];
int pref[N],posterior[N];
using Row=array<int,N>;
int main(){
#ifdef _WIN32
    _setmode(_fileno(stdin),_O_BINARY);
#endif
    auto rd=[](int *x,int k){if(fread(x,4,k,stdin)!=size_t(k))abort();};
    int q;rd(&n,1);rd(&q,1);
    int cases;vector<Row> rows(q);
    for(auto &r:rows){
        int x=0;
        for(int i=1;i<=n;i++){
            int y;rd(&y,1);r[x]=y;x=y;
        }
        r[x]=0;
    }
    rd(&cases,1);
    while(cases--){
        int start,stop,mode;rd(&start,1);rd(&stop,1);rd(&mode,1);
        const auto &root=rows[stop];int len=stop-start;
        const double eps=1.e-12;
        auto begin=chrono::steady_clock::now();
        int k=mode==0?1:mode==1?4:32;k=min(k,len);
        assert(k&&n>0);
        vector<int> used;
        vector<Arc> edges;
        double total=0.;
        for(int h=1;h<=k;h++){
            const auto &r=rows[stop-h];
            double z=mode==3||mode>=7?1./h:1.;
            total+=z;
            for(int i=0;i<=n;i++){
                int j=r[i];
                if(!w[i][j])used.push_back(N*i+j);
                w[i][j]+=z;
            }
        }
        double changes=n+1;
        for(int i=0;i<=n;i++)changes-=w[i][root[i]]/total;
        double portion=mode>=4?min(.5,(mode==4?.4:mode==5?1.:mode==6?2.:.85)/max(1.e-20,changes)):mode==3?total/(1.+total):double(k)/(k+1);
        for(int id:used)w[id/N][id%N]*=portion/total;
        for(int i=0;i<=n;i++){
            int j=root[i];
            if(!w[i][j])used.push_back(i*N+j);
            w[i][j]+=1.-portion;
        }
        if(mode==7){
            // Literal support of archived solutions is preserved in every cell.
            // Smaller weight for the newest parent, proportional recency otherwise.
            assert(portion<=.5+eps);
        }
        double qknown=0,qr=0;
        for(int h=0;h<=k;h++){
            int e=stop-h;bool same=false;
            for(int z=e+1;z<=stop;z++)if(equal(rows[e].begin(),rows[e].begin()+n+1,rows[z].begin())){same=true;break;}
            if(same)continue;
            double u=1.;
            for(int i=0;i<=n;i++)u*=w[i][rows[e][i]];
            qknown+=u;if(!h)qr=u;
        }
        // Eliminate common internal arcs (constant successor for all parents).
        // Compute det(I-W) on the remaining branch vertices only; the dummy
        // is absorbing. An entirely deterministic chain has determinant one.
        int nx[N]={},id[N]={},m=0;
        for(int i=1;i<=n;i++){
            if(w[i][root[i]]>=1.-1.e-11)nx[i]=root[i];
            else id[i]=++m;
        }
        for(int i=1;i<=m;i++){fill(d0[i]+1,d0[i]+m+1,0.);d0[i][i]=1.;}
        for(int u:used){
            int i=u/N,j=u%N;
            edges.push_back({i,j,w[i][j]});
            if(!id[i])continue;
            int x=j;while(x&&!id[x])x=nx[x];
            if(x)d0[id[i]][id[x]]-=w[i][j];
        }
        double det=1.;
        for(int k0=1;k0<=m;k0++){
            double h=d0[k0][k0];assert(h>0);det*=h;
            for(int i=k0+1;i<=m;i++)if(d0[i][k0]){
                double p=d0[i][k0]/h;
                for(int j=k0+1;j<=m;j++)d0[i][j]-=p*d0[k0][j];
            }
        }
        double *u=a,*v=b;fill(u,u+n+1,0.);u[0]=1;
        double all=0.,same=0.,err=0.,minmass=1.;
        for(int t=1;t<=n+1;t++){
            fill(v,v+n+1,0.);
            for(auto&e:edges)v[e.j]+=e.p*u[e.i];
            if(t==n+1)same=v[0];
            all+=v[0];v[0]=0;
            if(t<=n){
                posterior[t]=int(max_element(v+1,v+n+1)-v);
                minmass=min(minmass,v[posterior[t]]);
            }
            swap(u,v);
        }
        int best[N]={};bool cycle=true,active=false;
        int x=0;double product=1.,mass=0.;
        for(int i=0;i<=n;i++){
            int j=int(max_element(w[x],w[x]+n+1)-w[x]);
            if(!(w[x][j]>.5))active=true;
            product*=w[x][j];mass+=1.-w[x][j];
            if(same>.5+eps){
                assert(w[x][j]>=same-1.e-9);
                assert(j==(i<n?posterior[i+1]:0));
            }
            if(best[x]||(i<n?!j:j!=0)){cycle=false;break;}
            best[x]=j;x=j;
        }
        bool known=false;
        if(cycle)for(int i=stop-k;i<=stop;i++)if(equal(rows[i].begin(),rows[i].begin()+n+1,best)){known=true;break;}
        if(same>.5+eps)assert(cycle&&!active&&product*product+1.e-8>=2*same-1);
        double threshold=pow(1.-1./n,n);
        double residual=qknown+(1.-qknown/det)*threshold;
        assert(det>=qknown-1.e-7&&same>=qknown-1.e-7);
        auto end=chrono::steady_clock::now();long long ns=chrono::duration_cast<chrono::nanoseconds>(end-begin).count();
        printf("%d %d %d %d %d %d %.12g %.12g %.12g %.12g %.12g %.12g %.12g %.12g %.12g %d %d %d %lld",
             start,stop,mode,k,m,int(edges.size()),portion,changes*portion,same,all,minmass,det,qknown,qr,residual,cycle,known,!active,ns);
        if(cycle){x=0;for(int j=0;j<n;j++){x=best[x];printf(" %d",x);}}
        puts("");
        for(int v0:used)w[v0/N][v0%N]=0.;
    }
}
