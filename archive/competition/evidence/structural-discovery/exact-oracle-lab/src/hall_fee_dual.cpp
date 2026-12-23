#include <bits/stdc++.h>
using namespace std;using ll=long long;
struct Edge{int id,er,lc;};
struct Win{int a,b,k,e,l,K;vector<Edge>ar;ll one=0,strong=0;};
struct D{
 int n;vector<int>O,p,L,R;vector<string>flex;vector<ll>wt;vector<Win>z;vector<vector<int>>stop;
 D(istream&in){in>>n;O.resize(n);p.resize(n);L.resize(n);R.resize(n);flex.resize(n);for(int i=0;i<n;i++)in>>O[i]>>p[i]>>L[i]>>R[i];for(auto&s:flex)in>>s;wt.resize(n*n);stop.resize(n);
  vector<vector<int>>ends(n);for(int i=0;i<n;i++)ends[L[i]].push_back(R[i]);vector<int>freq(n);
  for(int a=n-1;a>=0;a--){for(int j:ends[a])freq[j]++;int M=0;
   for(int b=a;b<n;b++){M+=freq[b];int k=b-a+1-M;assert(k>=0);if(k>12)continue;vector<int>E,F;
    for(int u=0;u<n;u++){if(L[u]<a&&a<=R[u]&&R[u]<=b)E.push_back(u);if(a<=L[u]&&L[u]<=b&&b<R[u])F.push_back(u);}
    int e=E.size(),l=F.size(),K=0;for(int i=0;i<=min(k,e);i++)K=max(K,i*min(k-i,l));if(e*l<=K)continue;
    Win s{a,b,k,e,l,K,{}};for(int i=0;i<e;i++)for(int j=0;j<l;j++){int x=E[i],y=F[j];ll w=(ll)O[x]*p[y]-(ll)O[y]*p[x];if(w>0&&flex[x][y]=='1'){int id=min(x,y)*n+max(x,y);assert(wt[id]==0||wt[id]==w);wt[id]=w;s.ar.push_back({id,i,j});}}
    stop[b].push_back(z.size());z.push_back(move(s));
   }
  }
 }
 ll captop(vector<ll>&v,int k){if(k<=0||v.empty())return 0;if((int)v.size()>k)nth_element(v.begin(),v.begin()+k,v.end(),greater<ll>());return accumulate(v.begin(),v.begin()+min<int>(k,v.size()),0LL);}
 pair<ll,ll> pricing(Win const&s,vector<ll>const&weight,bool heavy=true){
  vector<ll>all;ll sum=0;for(auto e:s.ar)if(weight[e.id]){all.push_back(weight[e.id]);sum+=weight[e.id];}
  if(all.empty())return {0,0};
  sort(all.begin(),all.end(),greater<ll>());vector<ll>pf{0};for(auto x:all)pf.push_back(pf.back()+x);ll one=sum-pf[min<int>(s.K,all.size())];if(!heavy)return {one,one};
  vector<vector<ll>>rw(s.e),cl(s.l);
  for(auto t:s.ar)if(weight[t.id]){rw[t.er].push_back(weight[t.id]);cl[t.lc].push_back(weight[t.id]);}
  auto prep=[&](vector<vector<ll>>&v){for(auto&r:v){sort(r.begin(),r.end(),greater<ll>());vector<ll>h(s.k+1);for(int i=1;i<=s.k;i++)h[i]=h[i-1]+(i<=(int)r.size()?r[i-1]:0);r.swap(h);}};prep(rw);prep(cl);ll best=0;
  for(int a=0;a<=min(s.k,s.e);a++){int b=min(s.k-a,s.l);if(!a||!b)continue;vector<ll>vv,ww;for(auto&r:rw)vv.push_back(r[b]);for(auto&c:cl)ww.push_back(c[a]);best=max(best,min({pf[min<int>(a*b,all.size())],captop(vv,a),captop(ww,b)}));}
  assert(sum-best>=one);return {one,sum-best};
 }
 pair<ll,vector<int>>pack(vector<ll>const&v){vector<ll>dp(n+1);vector<int>prev(n+1),which(n+1,-1);
  for(int t=0;t<n;t++){dp[t+1]=dp[t];prev[t+1]=t;for(int i:stop[t]){auto&s=z[i];ll x=dp[s.a]+v[i];if(x>dp[t+1]){dp[t+1]=x;prev[t+1]=s.a;which[t+1]=i;}}}
  vector<int>out;for(int j=n;j;j=prev[j])if(which[j]>=0)out.push_back(which[j]);reverse(out.begin(),out.end());return{dp[n],out};
 }
 void solve(){int m=z.size();vector<int>order(m);iota(order.begin(),order.end(),0);vector<ll>v(m),g(m),lam(m),load(wt.size());
  for(int i=0;i<m;i++)tie(v[i],g[i])=pricing(z[i],wt);ll one=m?*max_element(v.begin(),v.end()):0,strong=m?*max_element(g.begin(),g.end()):0;
  auto [dp,a]=pack(v);auto [ds,b]=pack(g);
  auto update=[&](int i){auto &s=z[i];ll old=lam[i];vector<ll>res;for(auto e:s.ar){ll r=wt[e.id]-load[e.id]+old;if(r>0)res.push_back(r);}ll q=0;
   if((int)res.size()>s.K){nth_element(res.begin(),res.begin()+s.K,res.end(),greater<ll>());q=res[s.K];}
   for(auto e:s.ar)load[e.id]+=q-old;lam[i]=q;
  };
  auto val=[&](){ll v0=0;for(size_t p=0;p<wt.size();p++)v0+=min(wt[p],load[p]);for(int i=0;i<m;i++)v0-=(ll)z[i].K*lam[i];return v0;};
  for(int i:a)update(i);ll lv=val();assert(lv==dp);
  sort(order.begin(),order.end(),[&](int a,int b){if(v[a]!=v[b])return v[a]>v[b];return tie(z[a].a,z[a].b)<tie(z[b].a,z[b].b);});
  vector<ll>sweep;
  for(int s:{0,1,1,0}){if(s)for(auto it=order.rbegin();it!=order.rend();++it)update(*it);else for(auto i:order)update(i);ll x=val();assert(x>=lv);lv=x;sweep.push_back(x);}
  cout<<"META "<<m<<' '<<one<<' '<<strong<<' '<<dp<<' '<<ds<<' '<<lv<<'\n';for(int i=0;i<m;i++)if(lam[i])cout<<"L "<<z[i].a<<' '<<z[i].b<<' '<<z[i].K<<' '<<lam[i]<<'\n';cout<<"SW";for(ll a:sweep)cout<<' '<<a;cout<<'\n';
  for(int use=0;use<=1;use++){vector<ll>w=wt;ll coll=use?lv:0;if(use)for(size_t j=0;j<w.size();j++)w[j]-=min(w[j],load[j]);
   for(int k=0;k<4;k++){vector<ll>y(m);for(int i=0;i<m;i++)y[i]=pricing(z[i],w).second;auto [gain,dom]=pack(y);if(!gain)break;ll x=0;
    for(int i:dom){auto&s=z[i];auto [v,g]=pricing(s,w);assert(y[i]==g&&g>0);cout<<"C "<<use<<' '<<k<<' '<<s.a<<' '<<s.b<<' '<<g<<'\n';x+=g;for(auto e:s.ar)w[e.id]=0;}assert(x==gain);coll+=gain;
   }
   cout<<"R "<<use<<' '<<coll<<'\n';
  }
 }
};
int main(int argc,char**argv){if(argc!=2)return 2;ifstream f(argv[1]);if(!f)return 3;D z(f);z.solve();}
