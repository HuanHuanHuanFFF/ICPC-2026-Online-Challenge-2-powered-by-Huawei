// Exact full-date original slot count n<=500, partitioned by its actually present two signed displacements.
#include "signed_volume.hpp"
#include <map>
#include <iostream>
#include <tuple>
#include <string>
using namespace std;using SV::Z;
map<tuple<int,int,int>,Z> memo;
Z countLane(int n,int a,int b){
 if(a>b)swap(a,b);int l=a+b;if(n<l)return 1;auto key=tuple(n,a,b);if(memo.count(key))return memo[key];Z val;
 if(l<=8){int w=1<<l,goal=(1<<b)-1;vector<Z>m(w),v(w);m[goal]=1;for(int i=0;i<n;i++){for(auto&x:v)x=0;for(int k=0;k<w;k++)if(m[k]!=0)for(int j:{i-b,i,i+a})if(0<=j&&j<n){int s=j-i+b;if(k>>s&1)continue;int changed=k|(1<<s);if(changed&1)v[changed>>1]+=m[k];}m.swap(v);}val=m[goal];}
 else{vector<int>L(n,0),U(n,n-1),sites(n);iota(sites.begin(),sites.end(),0);SV::Family f(n,a,b,L,U);val=f.calc(sites,false,false).z;}memo.emplace(key,val);return val;
}
int main(int argc,char**argv){int n=argc>1?stoi(argv[1]):500;assert(n>=2&&n<=500);cout<<"u,v,date_words\n";
 for(int u=1;u<n;u++)for(int v=u;v<n;v++){int g=gcd(u,v),q=n/g,r=n%g;Z z=1;if(u+v-g<n){Z lo=countLane(q,u/g,v/g),hi=r?countLane(q+1,u/g,v/g):Z(1),A,B;mpz_pow_ui(A.get_mpz_t(),lo.get_mpz_t(),g-r);mpz_pow_ui(B.get_mpz_t(),hi.get_mpz_t(),r);z=A*B;}cout<<u<<','<<v<<','<<z<<'\n';}
 return 0;}
