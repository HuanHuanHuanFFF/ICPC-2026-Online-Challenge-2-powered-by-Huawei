// g++ -std=gnu++23 -O2 star_gate.cpp -o star_gate
// Usage: star_gate original.in parentA.out parentB.out; stdin: 0-based start, k<=5, then 1-based target labels.
#include <algorithm>
#include <array>
#include <bitset>
#include <cassert>
#include <fstream>
#include <iostream>
#include <queue>
#include <string>
#include <vector>
using namespace std;
constexpr int N=505;
int n,l[N],h[N],pa[N],pb[N],a[N],b[N],H[N],L[N],FT[N+2];
bool inw[N];bitset<N> dag[N];
void resetFT(){fill(FT,FT+n+2,-1);} int prevmax(int i){int v=-1;for(;i;i-=i&-i)v=max(v,FT[i]);return v;} void setmax(int i,int v){for(++i;i<=n;i+=i&-i)FT[i]=max(FT[i],v);}
bool p(int u,int v){return pa[u]<pa[v]&&pb[u]<pb[v];}
int filter(int s,int k,int i){return i-clamp(i-s,0,k);}
bool feasible(int start,const vector<int>&w,int mask,vector<int>*out=nullptr){
 int k=w.size(),m=n-k;
 if(start<0||start>m)return false;
 for(int z=0;z<k;++z){
  int x=w[z];if(l[x]>start+z||h[x]<start+z)return false;
  for(int j=0;j<z;++j){int y=w[j];if(dag[x][y]||(!(mask>>z&1)&&!(mask>>j&1)&&p(x,y)))return false;}
 }
 for(int y=0;y<n;++y)if(!inw[y]){
   int u=l[y],v=h[y];
   for(int t=0;t<k;++t){int x=w[t]; if(dag[y][x]||(!(mask>>t&1)&&p(y,x)))v=min(v,start-1); if(dag[x][y]||(!(mask>>t&1)&&p(x,y)))u=max(u,start+k);}
   if(u>v)return false;
   L[y]=filter(start,k,u);H[y]=filter(start,k,v+1)-1;if(L[y]>H[y])return false;
 }
 resetFT();for(int j=0;j<n;++j){int y=a[j];if(inw[y])continue; L[y]=max(L[y],1+prevmax(pb[y]));if(L[y]>H[y])return false;setmax(pb[y],L[y]);}
 resetFT();for(int j=n-1;j>=0;--j){int y=a[j];if(inw[y])continue;int i=n-1-pb[y];int v=max(m-1-H[y],1+prevmax(i));H[y]=m-1-v;if(L[y]>H[y])return false;setmax(i,v);}
 int head[N],next[N];fill(head,head+m,-1);for(int y=0;y<n;++y)if(!inw[y]){assert(L[y]>=0&&L[y]<m);next[y]=head[L[y]];head[L[y]]=y;}
 using V=pair<int,int>;priority_queue<V,vector<V>,greater<V>> avail;
 if(out){out->assign(n,-1);for(int t=0;t<k;++t)(*out)[start+t]=w[t];}
 for(int j=0;j<m;++j){for(int z=head[j];z!=-1;z=next[z])avail.emplace(H[z],z); if(avail.empty()||avail.top().first<j)return false;int y=avail.top().second;avail.pop();if(out)(*out)[j+(j>=start?k:0)]=y;}
 return true;
}
void setup(ifstream&f,ifstream&g,ifstream&e){
 long long q;string v;f>>n>>q>>q;for(int t=0;t<4*n+2*n*n;t++)f>>v;
 int m;f>>m;for(int t=0;t<m;t++){int x,y;f>>x>>y;dag[x-1][y-1]=true;}for(int i=0;i<n;i++){f>>l[i]>>h[i];--l[i];--h[i];g>>a[i];--a[i];e>>b[i];--b[i];pa[a[i]]=pb[b[i]]=i;}
 for(int j=n-1;j>=0;j--){int x=a[j];for(int i=j+1;i<n;i++)if(dag[x][a[i]])dag[x]|=dag[a[i]];}
}
int main(int argc,char**argv){
 if(argc<4)return 2;
 ifstream f(argv[1]),g(argv[2]),e(argv[3]);if(!f||!g||!e)return 2;setup(f,g,e);int s,k;bool emit=(argc>=5&&string(argv[4])=="--witness");
 while(cin>>s>>k){if(k<1||k>5)return 3;vector<int>w(k);for(int &x:w){cin>>x;--x;if(x<0||x>=n||inw[x])return 3;inw[x]=1;} unsigned ok=0;int best=k+1,chosen=-1;
  for(int mask=0;mask<(1<<k);++mask){bool suc=false;for(int t=0;t<k;t++)if((mask>>t&1)&&(ok>>(mask^(1<<t))&1U))suc=true;
   if(suc||feasible(s,w,mask)){ok|=(1U<<mask);int pcs=__builtin_popcount((unsigned)mask);if(pcs<best){best=pcs;chosen=mask;}}}
  cout<<ok<<' '<<best;if(emit&&chosen>=0){vector<int>res;assert(feasible(s,w,chosen,&res));cout<<' '<<chosen;for(int x:res)cout<<' '<<x+1;}cout<<'\n';
  for(int x:w)inw[x]=0;
 }
 return 0;
}
