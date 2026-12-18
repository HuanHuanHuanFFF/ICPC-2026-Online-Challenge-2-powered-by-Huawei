#include <algorithm>
#include <cstdint>
#include <cstdio>
#include <numeric>
#include <cassert>
using namespace std;
const int N=14;
int n,p[N],f[N],b[N],ix[N];

bool identity0(){
    // Raw coefficients of [p_i O_j] for direct prices versus inversions.
    int rows[N]={};
    for(int i=n;i>=1;--i){
        rows[f[i]]++;rows[b[i]]--;
        int s=0;
        for(int j=n;j>i;--j){
            s+=rows[j];
            if(s!=int(ix[i]>ix[j]))return false;
        }
    }
    return true;
}
int form(){
    int c[N],a[N],r[N];
    fill(c,c+N,-1);
    int w=0;
    for(int i=0;i<=n;i++)if(c[i]<0){
        int l=0;
        for(int j=i;c[j]<0;j=f[j])c[j]=i,a[l++]=j;
        if(l==1)continue;
        if(l%2==0)return -1;
        ++w;sort(a,a+l);
        for(int j=0;j<l;j++){
            if(f[a[j]]!=a[(j+l/2)%l])return -1;
        }
    }
    int d=0;fill(r,r+N,-1);
    for(int j=0;j<=n;j++){
        if(c[j]!=j&&r[c[j]]<0)return -1;
        if(c[j]==j)r[j]=d++;
        else{
            for(int k=c[j]+1;k<j;k++)if(c[k]==k)r[k]=-1;
        }
    }
    return w;
}
int main(){
    puts("n,orders,linear,one,many");
    for(n=1;n<=10;n++){
        iota(p,p+n+1,0);
        long long a=0,l=0,t=0;
        do{
            for(int i=0;i<=n;i++){
                ix[p[i]]=i;
                int j=i<n?p[i+1]-1:n;
                f[p[i]]=j;b[j]=p[i];
            }
            auto ok=identity0();
            int x=form();assert(ok==(x>=0));
            a++;l+=ok;t+=x==1;
        }while(next_permutation(p+1,p+n+1));
        assert(t==(1<<n)-n-1);
        printf("%d,%lld,%lld,%lld,%lld\n",n,a,l,t,l-t-1);
    }
}
