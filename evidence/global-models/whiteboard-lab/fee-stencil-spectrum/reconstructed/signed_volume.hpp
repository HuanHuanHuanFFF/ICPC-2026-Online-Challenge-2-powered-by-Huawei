// Exact native physical displacement chart only. Standard determinant identities are used on this signed three-diagonal pattern.
#pragma once
#include <gmpxx.h>
#include <vector>
#include <array>
#include <algorithm>
#include <numeric>
#include <cassert>
#include <functional>
namespace SV {
using Z=mpz_class;using Mat=std::vector<std::vector<Z>>;using std::vector;
inline Mat zeros(int m,int n){return Mat(m,vector<Z>(n));}
inline Mat eye(int n){Mat m=zeros(n,n);for(int i=0;i<n;i++)m[i][i]=1;return m;}
inline Z divx(const Z&a,const Z&b){assert(b>0);Z c;mpz_divexact(c.get_mpz_t(),a.get_mpz_t(),b.get_mpz_t());return c;}
inline Mat mul(const Mat&a,const Mat&b){int h=a.size(),k=b.size(),w=b[0].size();Mat c=zeros(h,w);for(int i=0;i<h;i++)for(int t=0;t<k;t++)if(a[i][t]!=0)for(int j=0;j<w;j++)if(b[t][j]!=0)c[i][j]+=a[i][t]*b[t][j];return c;}
inline vector<Z> poly(const Mat&c){int h=c.size();vector<Z>z{1};Mat b=eye(h);for(int k=1;k<=h;k++){b=mul(c,b);Z t=0;for(int i=0;i<h;i++)t+=b[i][i];assert(mpz_divisible_ui_p(t.get_mpz_t(),k));t/=k;assert(t>=0);z.push_back(t);for(int i=0;i<h;i++){for(auto&v:b[i])v=-v;b[i][i]+=t;}}return z;}
inline std::pair<Z,Mat> adj(Mat a,bool inverse){int n=a.size();Mat b=inverse?eye(n):Mat{};Z prev=1;if(!inverse){for(int k=0;k+1<n;k++){Z piv=a[k][k];assert(piv>0);for(int i=k+1;i<n;i++){Z v=a[i][k];for(int j=k+1;j<n;j++){Z x=piv*a[i][j]-v*a[k][j];a[i][j]=(prev==1?x:divx(x,prev));}a[i][k]=0;}prev=piv;}assert(a[n-1][n-1]>0);return {a[n-1][n-1],{}};}
 for(int k=0;k<n;k++){Z p=a[k][k];assert(p>0);for(int i=0;i<n;i++)if(i!=k){Z v=a[i][k];for(int j=0;j<n;j++){if(j!=k){Z x=p*a[i][j]-v*a[k][j];a[i][j]=(prev==1?x:divx(x,prev));}Z x=p*b[i][j]-v*b[k][j];b[i][j]=(prev==1?x:divx(x,prev));}a[i][k]=0;}prev=p;}
 return {prev,std::move(b)};}
struct Slot {int to=-1,w=0;};
struct Part {Z z=1;vector<int> site;Mat inverseNum;vector<int>sign;vector<Z>poly;int side=0;};
struct Family {
 int n,u,v,g,l;vector<std::array<Slot,2>> mov;vector<int> comp;
 Family(int N,int U,int V,const vector<int>&lo,const vector<int>&hi,int weights=0):n(N),u(U),v(V),g(std::gcd(U,V)),l((U+V)/g),mov(N),comp(N,-1){
  for(int i=0;i<n;i++)for(int k=0;k<2;k++){int j=i+(k?-v:u);mov[i][k].to=j;if(j>=0&&j<n&&lo[i]<=j&&j<=hi[i]){mov[i][k].w=weights?1+(unsigned(301*i+197*j+71*weights+((i+1)*(j+5)*(weights+9))%127)%3):1;}}
 }
 vector<vector<int>> prune(){int tick=0,count=0;vector<int>df(n,-1),low(n),stack;vector<char>on(n);
  auto dfs=[&](auto&&self,int i)->void{df[i]=low[i]=tick++;stack.push_back(i);on[i]=1;for(auto z:mov[i])if(z.w){int j=z.to;if(df[j]<0){self(self,j);low[i]=std::min(low[i],low[j]);}else if(on[j])low[i]=std::min(low[i],df[j]);}if(low[i]==df[i]){while(true){int j=stack.back();stack.pop_back();on[j]=0;comp[j]=count;if(j==i)break;}count++;}};
  for(int i=0;i<n;i++)if(df[i]<0)dfs(dfs,i);vector<vector<int>>parts(count);for(int i=0;i<n;i++){parts[comp[i]].push_back(i);for(auto&z:mov[i])if(z.w&&comp[z.to]!=comp[i])z.w=0;}return parts;
 }
 Part calc(const vector<int>&ss,bool inv,bool pol){Part r;r.site=ss;int m=ss.size();r.sign.assign(m,1);if(m==1){if(inv)r.inverseNum=eye(1);if(pol)r.poly={1};return r;}
  int residue=ss[0]%g,step=u/g;vector<vector<int>> group(l);vector<int> local(n,-1),index(n,-1);for(int i=0;i<m;i++){int x=ss[i];assert(x%g==residue);group[((x-residue)/g)%l].push_back(x);local[x]=i;}
  int st=0;for(int i=0;i<l;i++){assert(!group[i].empty());if(group[i].size()<group[st].size())st=i;}
  vector<vector<int>> lay(l);for(int t=0;t<l;t++){lay[t]=group[(st+t*step)%l];for(int j=0;j<(int)lay[t].size();j++)index[lay[t][j]]=j;}
  int h=r.side=lay[0].size();Mat P=eye(h);vector<Mat>prefix;if(inv)prefix.reserve(l);
  for(int t=0;t<l;t++){if(inv)prefix.push_back(P);int w=lay[(t+1)%l].size();Mat q=zeros(h,w);for(int j=0;j<(int)lay[t].size();j++){int x=lay[t][j];if(t==l-1&&l%2==0)r.sign[local[x]]=-1;for(const auto &z:mov[x])if(z.w){int y=index[z.to];for(int i=0;i<h;i++)if(P[i][j]!=0)q[i][y]+=P[i][j]*z.w;}}P.swap(q);}
  if(pol)r.poly=poly(P);for(int i=0;i<h;i++)P[i][i]+=1;auto [den,N]=adj(std::move(P),inv);r.z=den;if(pol)assert(std::accumulate(r.poly.begin(),r.poly.end(),Z(0))==den);if(!inv)return r;
  Mat A=zeros(m,m);for(int t=0;t<l;t++){Mat q=mul(N,prefix[t]);for(int x=0;x<h;x++)for(int y=0;y<(int)lay[t].size();y++)A[local[lay[0][x]]][local[lay[t][y]]]=t&1?-q[x][y]:q[x][y];}
  for(int t=l-1;t>=1;t--)for(int i:lay[t]){int ii=local[i];A[ii][ii]=den;for(auto z:mov[i])if(z.w){int jj=local[z.to];for(int j=0;j<m;j++)if(A[jj][j]!=0)A[ii][j]-=r.sign[ii]*z.w*A[jj][j];}}
  r.inverseNum=std::move(A);return r;
 }
};
struct Cell{int src,dst,w;Z one;};
struct Vol {
 Family f;vector<vector<int>> groups;Z D=1;Mat G;vector<Cell>cells;vector<vector<int>>inc,out;vector<Z>poly;vector<int>widths,csizes;int live=0;
 Vol(int n,int u,int v,const vector<int>&lo,const vector<int>&hi,int weights,bool inv,bool pol):f(n,u,v,lo,hi,weights),inc(n),out(n){groups=f.prune();vector<Part>parts;poly={1};
  for(auto &ss:groups){auto r=f.calc(ss,inv,pol);D*=r.z;if(ss.size()>1){widths.push_back(r.side);csizes.push_back(ss.size());}if(pol&&r.poly.size()>1){vector<Z>o(poly.size()+r.poly.size()-1);for(int i=0;i<(int)poly.size();i++)for(int j=0;j<(int)r.poly.size();j++)o[i+j]+=poly[i]*r.poly[j];poly.swap(o);}if(inv)parts.push_back(std::move(r));}
  if(pol)assert(std::accumulate(poly.begin(),poly.end(),Z(0))==D);if(!inv)return;G=zeros(n,n);
  for(auto&r:parts){Z div=divx(D,r.z);int k=r.site.size();for(int i=0;i<k;i++)for(int j=0;j<k;j++)if(r.inverseNum[i][j]!=0)G[r.site[i]][r.site[j]]=r.inverseNum[i][j]*div;
   for(int i=0;i<k;i++){int p=r.site[i];auto add=[&](int j,int sw){Z N=G[j][p]*sw;if(N==0)return;assert(N>0&&N<=D);int id=cells.size();cells.push_back({p,j,sw,N});out[p].push_back(id);inc[j].push_back(id);if(p!=j)live++;};add(p,1);for(auto z:f.mov[p])if(z.w)add(z.to,r.sign[i]*z.w);}
  }for(int i=0;i<n;i++){Z a=0,b=0;for(int h:inc[i])a+=cells[h].one;for(int h:out[i])b+=cells[h].one;assert(a==D&&b==D);}
 }
 Z cross(const Cell&a,const Cell&b)const{if(f.comp[a.dst]!=f.comp[b.src]||f.comp[b.dst]!=f.comp[a.src])return 0;const Z&x=G[a.dst][b.src],&y=G[b.dst][a.src];if(x==0||y==0)return 0;return (a.w*b.w)*x*y;}
 Z pair2(const Cell&a,const Cell&b)const{if(a.src==b.src&&a.dst==b.dst)return a.one*D;if(a.src==b.src||a.dst==b.dst)return 0;Z h=a.one*b.one-cross(a,b);assert(h>=0&&h<=a.one*D&&h<=b.one*D);return h;}
};
}
