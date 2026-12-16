// T22. Enumerate complete two-parent support, then exactly one previously absent edge.
#include <cstdio>
#include <algorithm>
#include <cmath>
#include <cassert>
#include <vector>
#include <array>
#include <numeric>
#include <cstdint>
#include <ctime>
#include <cstring>
using namespace std;
using I=long long;
const int N=503;
int n,initial,S[N][N],R[N][N],P[N],O[N],lo[N],hi[N],A[N],B[N],f[N],cur[N],order[N],answer[N],ai,bi,bad0,bad1;
vector<int> pred[N];
int Q,nn;
I C0,cap;
bool noarc[N][N],before[N][N],emptyDag,unrestricted;
double best;
struct Count{I all=0,even=0,eval=0,legal=0;double sec=0.;};
Count cnt; int invalid=0;
uint32_t visited[N],id;
bool anyedge[N][N];
int direct[N],loops[N];
template<bool free>
inline void consider(int bad){
    cnt.eval++;
    int x=cur[0];I c=C0;int sum=0;
    if constexpr(!free)++id;
    for(int j=1;j<=n;++j,x=cur[x]){
        if(!x)return;
        if constexpr(!free){
            if(j<lo[x]||j>hi[x])return;
            if(!emptyDag){for(int i:pred[x])if(visited[i]!=id)return;visited[x]=id;}
        }
        c+=I(sum)*P[x];sum+=O[x];
        order[j]=x;
    }
    if(x||c>cap)return;
    cnt.legal++;int g=Q,r=0;
    for(int i=1;i<n;i++){
        int a=order[i],b=order[i+1];
        g+=S[a][b];r+=R[a][b];
    }
    double val=g*exp(-2e-6*r-double(c)/cap);
    if(val>best){
        best=val;memcpy(answer,order,sizeof(order));bad0=bad;bad1=bad>=0?cur[bad]:-1;
    }
}
int cnum,maxlen;
vector<int> part[N];
int ce[N];
void pieces(){
    for(int i=0;i<=n;i++)direct[A[i]]=i,loops[i]=0,cur[i]=A[i];
    cnum=maxlen=0;
    for(int i=0;i<=n;i++)f[i]=direct[B[i]];
    for(int i=0;i<=n;i++)if(!loops[i]&&f[i]!=i){
        auto& v=part[cnum];v.clear();
        int j=i;
        do{loops[j]=1;v.push_back(j);j=f[j];}while(j!=i);
        maxlen=max(maxlen,int(v.size()));ce[cnum]=int(v.size()-1)&1;
        cnum++;
    }
}
template<bool free>
void all1(int p,int skip,int parity){
    if(p<cnum){
        if(p==skip){all1<free>(p+1,skip,parity);return;}
        all1<free>(p+1,skip,parity);
        for(int i:part[p])cur[i]=B[i];
        all1<free>(p+1,skip,parity^ce[p]);
        for(int i:part[p])cur[i]=A[i];
        return;
    }
    if(skip<0){
        cnt.all++;
        if(!parity){cnt.even++;consider<free>(-1);}
        return;
    }
    auto& nodes=part[skip];int m=int(nodes.size());
    cnt.all+=I(m)*(m-2);
    cnt.even+=I(m)*((m-2+parity)/2);
    for(int i=0;i<m;i++){
        int z=nodes[i],a=A[z];
        int x=f[z];cur[z]=B[z];
        for(int k=1;k<=m-2;k++,x=f[x]){
            if((k&1)==parity&&(free||!noarc[x][a])){
                cur[x]=a;consider<free>(x);
            }
            cur[x]=B[x];
        }
        cur[z]=A[z];for(int j=f[z];j!=x;j=f[j])cur[j]=A[j];
    }
}
#ifdef _WIN32
#include <io.h>
#include <fcntl.h>
#endif
int main(int argc,char** argv){
#ifdef _WIN32
    _setmode(_fileno(stdin),_O_BINARY);
#endif
    // Binary input is generated from the original UTF-8 instance and archived orders.
    auto read=[](int* a,int m){if(fread(a,sizeof(int),m,stdin)!=size_t(m))abort();};
    int m;read(&n,1);read(&m,1);read(&nn,1);read(&Q,1);
    if(fread(&C0,8,1,stdin)!=1||fread(&cap,8,1,stdin)!=1)abort();
    assert(n<=500&&nn<3000);
    for(auto x:{P,O,lo,hi})read(x+1,n);
    for(int i=1;i<=n;i++)read(S[i]+1,n);
    for(int i=1;i<=n;i++)read(R[i]+1,n);
    for(int i=0;i<m;i++){int a,b;read(&a,1);read(&b,1);pred[b].push_back(a);before[a][b]=1;}
    for(int i=1;i<=n;i++)for(int j=1;j<=n;j++)if(hi[i]<=lo[j]&&i!=j)before[i][j]=1;
    for(int k=1;k<=n;k++)for(int i=1;i<=n;i++)if(before[i][k])for(int j=1;j<=n;j++)before[i][j]|=before[k][j];
    emptyDag=m==0;unrestricted=emptyDag;
    for(int i=1;i<=n;i++){
        noarc[0][i]=lo[i]>1;noarc[i][0]=hi[i]<n;
        if(noarc[0][i]||noarc[i][0])unrestricted=false;
        for(int j=1;j<=n;j++){
            noarc[i][j]=i==j||before[j][i]||lo[i]+1>hi[j]||hi[i]+1<lo[j];
            if(!noarc[i][j]&&before[i][j])for(int k=1;k<=n;k++)if(before[i][k]&&before[k][j])noarc[i][j]=true;
        }
    }
    noarc[0][0]=true;
    vector<array<int,N>> data(nn);
    for(auto& row:data){
        int a=0;
        for(int i=0;i<n;i++){int b;read(&b,1);assert(b>0&&b<=n);row[a]=b;a=b;}
        row[a]=0;
    }
    int calls;read(&calls,1);
    for(int task=0;task<calls;task++){
        int u,v,novel;read(&u,1);read(&v,1);read(&novel,1);
        auto t=clock();memcpy(A,data[u].data(),sizeof(A));memcpy(B,data[v].data(),sizeof(B));
        pieces();best=-1;cnt=Count();
        assert(cnum<32);
        if(unrestricted)all1<true>(0,-1,0);else all1<false>(0,-1,0);
        auto zero=cnt;double norm=100./(Q+100000.*(n-1)),base=norm*best;
        assert(best>=0.);
        double f0=(clock()-t)*(1./CLOCKS_PER_SEC);
        if(novel)for(int k=0;k<cnum;k++)if(part[k].size()>2){
            if(unrestricted)all1<true>(0,k,0);else all1<false>(0,k,0);
        }
        printf("%d %d %d %d %d %lld %lld %lld %lld %lld %lld %lld %.12f %.12f %.6f %.6f %d %d",u,v,novel,cnum,maxlen,
            zero.all,zero.even,zero.legal,cnt.all,cnt.even,cnt.eval,cnt.legal,base,best*norm,f0,(clock()-t)*(1./CLOCKS_PER_SEC),bad0,bad1);
        for(int i=1;i<=n;i++)printf(" %d",answer[i]);puts("");
    }
    return 0;
}
