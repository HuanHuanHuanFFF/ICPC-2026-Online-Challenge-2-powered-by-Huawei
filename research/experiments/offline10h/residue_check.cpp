// T93. Literal inversion form, integer elimination and independent cycle contractions.
#include <cstdio>
#include <cstdlib>
#include <algorithm>
#include <numeric>
#include <cassert>
#include <random>
#include <vector>
using namespace std;
const int V=28;
using I=long long;
struct UF{
    int p[V];
    UF(){iota(p,p+V,0);}
    int get(int i){return p[i]==i?i:p[i]=get(p[i]);}
    bool link(int i,int j){i=get(i);j=get(j);if(i==j)return false;p[i]=j;return true;}
};
int a[V],F[V],G[V],B[V],K[V][V],E[V][V],N;
struct Ring{
    int id[V],size[V],count,even;
    unsigned support[V];
    Ring(const int *p){
        count=even=0;fill(id,id+V,-1);
        for(int i=0;i<N;i++)if(id[i]<0){
            int j=i,k=0;unsigned mask=0;
            do{
                assert(id[j]<0);id[j]=count;mask|=1u<<j;
                k++;j=p[j];
            }while(j!=i);
            support[count]=mask;size[count++]=k;even+=!(k&1);
        }
    }
    int full(unsigned s){
        int x=0;
        for(int i=0;i<count;i++)x+=!(support[i]&~s);
        return x;
    }
};
I expansion(int u,int v){return u&&v&&u<N&&v<N?K[u][v]:0;}
struct Totals{
    I orders,rank0,rank2,principal,nonsing,tree,unit,even,bip;
    int largest;
};
int rank0(unsigned mask,I &det){
    I m[V][V];int index[V],h=0;
    for(unsigned u=mask;u;u&=u-1)index[h++]=__builtin_ctz(u);
    for(int i=0;i<h;i++)for(int j=0;j<h;j++)m[i][j]=E[index[i]][index[j]];
    int t=0,sign=1;I last=1;
    for(int j=0;j<h;j++){
        int u=t;while(u<h&&m[u][j]==0)u++;
        if(u==h)continue;
        if(t!=u){for(int k=j;k<h;k++)swap(m[u][k],m[t][k]);sign=-sign;}
        I pivot=m[t][j];
        for(int r=t+1;r<h;r++)for(int k=j+1;k<h;k++){
            I v=pivot*m[r][k]-m[r][j]*m[t][k];assert(v%last==0);m[r][k]=v/last;
        }
        last=pivot;t++;
    }
    det=t<h?0:last*sign;
    return t;
}
void one(Totals &s,int sample,mt19937&gen){
    int pos[V],f2[V];s.orders++;
    for(int i=0;i<N;i++){pos[a[i]]=i;B[a[i]]=a[(i+1)%N];}
    for(int i=0;i<N;i++)F[i]=(B[i]+N-1)%N;
    for(int i=0;i<N;i++){
        G[i]=F[B[i]];f2[i]=(F[F[i]]+1)%N;
        for(int j=0;j<N;j++)K[i][j]=(pos[j]<=pos[i])-(j<=i);
    }
    Ring x(F),y(G),z(f2);
    int r=N+1-x.count-y.count;
    assert(r>=0&&r%2==0&&r>=x.even&&z.count==y.count);
    s.rank0+=r==0;s.rank2+=r==2;s.even+=x.even;s.largest=max(s.largest,r);
    for(int i=0;i<N;i++)for(int j=0;j<N;j++){
        E[i][j]=expansion(i,j)-expansion(i+1,j)-expansion(i,j+1)+expansion(i+1,j+1)-(F[i]==j)+(F[j]==i);
        if(j<=i)assert(E[i][j]==-E[j][i]);
        assert(abs(E[i][j])<=1);
    }
    // Independent signed double-occurrence word in B order.
    int chord[V][V]{},sum[V]{};
    for(int j=0;j<N;j++){
        int u=F[a[j]],v=a[j];
        for(int p=0;p<N;p++)chord[u][p]-=sum[p];
        --sum[u];
        for(int p=0;p<N;p++)chord[v][p]+=sum[p];
        ++sum[v];
    }
    for(int i=0;i<N;i++)for(int j=0;j<N;j++)assert(chord[i][j]+(i==j)==E[i][j]);
    for(int i=0;i<N;i++){
        int u[V]={},v[V]={};
        for(int j=0;j<N;j++){u[x.id[j]]+=E[i][j];v[y.id[j]]+=E[i][j];}
        for(int k=0;k<N;k++)assert(!u[k]&&!v[k]);
    }
    static bool found=false;
    if(!found){
        for(int i=0;i<N&&!found;i++)for(int j=i+1;j<N&&!found;j++)for(int k=0;k<N&&!found;k++)for(int l=k+1;l<N&&!found;l++){
            int v=E[i][k]*E[j][l]-E[j][k]*E[i][l];
            if(abs(v)>1){
                found=true;fprintf(stderr,"nonprincipal %d %d %d %d %d %d :",N-1,i,j,k,l,v);
                for(int q=1;q<N;q++)fprintf(stderr," %d",a[q]);
                fputc('\n',stderr);
            }
        }
    }
    unsigned all=(1u<<N)-1;
    I full;assert(rank0(all,full)==r);
    for(unsigned h=0;h<(sample?unsigned(sample+2):all+1);h++){
        unsigned mask=sample?(h<2?(h?all:0):gen()&all):h;
        int len=__builtin_popcount(mask);
        I det;int rk=rank0(mask,det);
        auto skip=[&](int *q,int i){do i=q[i];while(mask>>i&1u);return i;};
        int nr=N-len;UF set;
        for(unsigned u=all^mask;u;u&=u-1){
            int p=__builtin_ctz(u);
            nr-=set.link(skip(F,p),skip(G,p));
        }
        assert(len-rk==x.full(mask)+y.full(mask)+nr-1);
        assert(det==int(len==rk));
        ++s.principal;s.nonsing+=det!=0;
        if(len==r){
            UF forest;bool acyclic=true;
            for(unsigned u=all^mask;u;u&=u-1){
                int i=__builtin_ctz(u);
                acyclic&=forest.link(x.id[i],x.count+y.id[i]);
            }
            assert(acyclic==(det!=0));s.tree+=acyclic;++s.bip;
        }
        s.unit+=det==1;
    }
}
int main(int argc,char**argv){
    // Only the small tested sizes are admitted so the integer elimination is bounded.
    int hold=argc>1?atoi(argv[1]):7;assert(hold>=5&&hold<=8);
    mt19937 gen(386617);
    puts("n,full,orders,zero,two,principal,nonsingular,tree,even,tree_candidates,largest");
    for(N=2;N<=14;N++){
        bool all=N<=hold+1;
        Totals t{};iota(a,a+N,0);
        if(all){
            do one(t,0,gen);while(next_permutation(a+1,a+N));
        }else for(int j=0;j<80;j++){shuffle(a+1,a+N,gen);one(t,256,gen);}
        printf("%d,%d,%lld,%lld,%lld,%lld,%lld,%lld,%lld,%lld,%d\n",N-1,int(all),t.orders,t.rank0,t.rank2,t.principal,t.nonsing,t.tree,t.even,t.bip,t.largest);
        fflush(stdout);
    }
}
