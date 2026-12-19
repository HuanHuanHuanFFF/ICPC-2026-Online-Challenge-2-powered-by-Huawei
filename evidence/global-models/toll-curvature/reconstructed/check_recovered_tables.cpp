// Independent post-reset scalar checker for exact old PortTables.inc fragment; no timing.
#include <algorithm>
#include <array>
#include <bitset>
#include <cassert>
#include <cstdint>
#include <cstring>
#include <iostream>
#include <queue>
#include <string>
#include <vector>
using namespace std;
using ll=long long;
constexpr int N=508;
struct Job{int o,p,l,r;};
Job V[N];int n;
#include "PortTables.inc"
int main(){
 ios::sync_with_stdio(false);cin.tie(nullptr);
 int L;ll B;std::string decimal;
 if(!(cin>>n>>L>>B)||n<1||n>500)return 1;
 for(int i=1;i<=n;++i){int q;cin>>decimal>>V[i].o>>V[i].p>>q;}
 for(int i=0;i<2*n*n;++i)cin>>decimal;
 int m;cin>>m;
 vector<int> out[N],at;int degree[N]={};bitset<N> adj[N],pre[N];
 for(int k=0;k<m;++k){int u,v;cin>>u>>v;out[u].push_back(v);++degree[v];adj[u].set(v);}
 for(int u=1;u<=n;++u){cin>>V[u].l>>V[u].r;}
 queue<int> ready;
 for(int u=1;u<=n;++u)if(!degree[u])ready.push(u);
 while(!ready.empty()){
  int u=ready.front();ready.pop();at.push_back(u);
  for(int v:out[u]){V[v].l=max(V[v].l,V[u].l+1);if(!--degree[v])ready.push(v);}
 }
 if(int(at.size())!=n)return 2;
 for(int j=n-1;j>=0;--j){
  int u=at[j];for(int v:out[u])V[u].r=min(V[u].r,V[v].r-1);
 }
 for(int u=1;u<=n;++u) for(int v=1;v<=n;++v)if(V[u].r<V[v].l)adj[u].set(v);
 for(int k=1;k<=n;++k)for(int u=1;u<=n;++u)if(adj[u].test(k))adj[u]|=adj[k];
 for(int u=1;u<=n;++u)for(int v=1;v<=n;++v)if(adj[u].test(v))pre[v].set(u);
 PortTables::init(adj,pre);
 auto d=[&](int a,int b)->ll{return adj[a].test(b)?0:max(0,V[a].o*V[b].p-V[b].o*V[a].p);};
 ll cells=0,hi=0;uint64_t seal=0;
 for(int u=1;u<=n;++u)for(int v=1;v<=n;++v){
  if(u==v||adj[v].test(u)||(adj[u]&pre[v]).any()||max(V[u].l,V[v].l-1)>min(V[u].r,V[v].r-1))continue;
  ll amount=2*d(u,v);
  for(int k=1;k<=n;++k)if(k!=u&&k!=v){
    const bool before=!adj[u].test(k)&&!adj[v].test(k);
    const bool after=!pre[u].test(k)&&!pre[v].test(k);
    if(!before&&!after)return 3;
    amount+=min(before?d(k,u)+d(k,v):INT64_MAX,after?d(u,k)+d(v,k):INT64_MAX);
  }
  ll observed=PortTables::price(u,v,adj[u].test(v));
  if(amount!=observed){cerr<<u<<' '<<v<<' '<<amount<<' '<<observed<<'\n';return 4;}
  ++cells;hi=max(hi,amount);seal=(seal^uint64_t(amount))*UINT64_C(0x9e3779b185ebca87)+1;
 }
 cout<<cells<<' '<<hi<<' '<<seal<<'\n';
}
