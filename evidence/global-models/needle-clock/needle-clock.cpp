// Exact cash-clock recognizer (CF2291A), scope-rejecting research entry point.
// No claim on unrecognized inputs. A feasible fallback is emitted if a time-limited
// nonlinear certificate cannot be completed.  No target solution or history needed.
#include <bits/stdc++.h>
using namespace std;
using I=long long; using J=__int128_t;
const I INF=1LL<<60;
struct Cell{I g=0,r=0; bool ok=true;};
struct Sol { vector<int> a; vector<I> u,v; I w=0; };
int dec(){string x;cin>>x;auto z=x.find('.');if(z==string::npos)return stoi(x)*1000;
  string y=x.substr(z+1);while(y.size()<3)y+='0';return stoi(x.substr(0,z))*1000+stoi(y);}
Sol hung(const vector<vector<Cell>>& E,I A){
 const int n=E.size();
 vector<I> u(n+1),v(n+1);
 vector<int> p(n+1),way(n+1);
 auto w=[&](int i,int j){auto q=E[i][j];return 500000*q.g-A*q.r;};
 for(int i=1;i<=n;i++){
  p[0]=i;int j=0;vector<I> m(n+1,INF);vector<char> seen(n+1);
  do{
   seen[j]=1;int a=p[j],b=-1;I d=INF;
   for(int k=1;k<=n;k++)if(!seen[k]){
    if(E[a-1][k-1].ok){I x=-w(a-1,k-1)-u[a]-v[k];
      if(x<m[k]) m[k]=x,way[k]=j;}
    if(m[k]<d)d=m[k],b=k;
   }
   if(b<0)throw runtime_error("no original date matching");
   for(int k=0;k<=n;k++)if(seen[k])u[p[k]]+=d,v[k]-=d;else if(m[k]<INF)m[k]-=d;
   j=b;
  }while(p[j]);
  do{int k=way[j];p[j]=p[k];j=k;}while(j);
 }
 Sol s; s.u=u;s.v=v;
 for(int j=1;j<=n;j++)s.a.push_back(p[j]-1),s.w+=w(p[j]-1,j-1);
 if(-s.w!=accumulate(u.begin()+1,u.end(),0LL)+accumulate(v.begin()+1,v.end(),0LL))
  throw runtime_error("matching dual mismatch");
 return s;
}
struct Label{I g=0,r=0,k=0;vector<pair<int,int>> at;};
int main(){
 ios::sync_with_stdio(false);cin.tie(nullptr);
 try{
  int n;I L,B;if(!(cin>>n>>L>>B)||n<2||n>500)return 2;
  vector<I> p(n),o(n),q(n);I Q=0;
  for(int i=0;i<n;i++){Q+=dec();cin>>o[i]>>p[i]>>q[i];}
  vector<vector<int>> S(n,vector<int>(n)),R=S;
  for(auto& a:S)for(int& x:a)x=dec(); for(auto& a:R)for(int& x:a)x=dec();
  int m;cin>>m;vector<pair<int,int>> D;vector<int> lo(n),hi(n),pin(n,-1),flex,free,pre(n,-1),nxt(n,-1);
  for(int j=0,x,y;j<m;j++){cin>>x>>y;D.push_back({x-1,y-1});}
  for(int i=0;i<n;i++){
   cin>>lo[i]>>hi[i];--lo[i];--hi[i];
   if(lo[i]==hi[i]){if(pin[lo[i]]>=0)return 2;pin[lo[i]]=i;}
   else free.push_back(i);
  }
  for(int t=0;t<n;t++)if(pin[t]<0)flex.push_back(t);
  if(flex.size()<2)return 2;
  for(auto [a,b]:D){if(lo[a]==hi[a]||lo[b]==hi[b]||nxt[a]>=0||pre[b]>=0)return 2;nxt[a]=b;pre[b]=a;}
  vector<vector<int>> W;
  int used=0;for(int i:free)if(pre[i]<0){W.emplace_back();for(int j=i;j>=0;j=nxt[j])W.back().push_back(j),used++;}
  int k=W.size(),d=k?W[0].size():0;
  if(!d||used!=(int)flex.size())return 2;
  I fp=0,fo=0;
  for(int j=1;j<(int)flex.size();j++){
   if(flex[j]==flex[j-1]+1)return 2;
   I dp=0,doo=0;for(int t=flex[j-1]+1;t<flex[j];t++)dp+=p[pin[t]],doo+=o[pin[t]];
   if(j==1)fp=dp,fo=doo;else if(fp!=dp||fo!=doo)return 2;
  }
  I P0=0,O0=0;for(auto const& u:W){
   if((int)u.size()!=d)return 2;
   I P1=0,O1=0;
   for(int x:u)P1+=p[x]+fp,O1+=o[x]+fo;
   if(!P0) P0=P1,O0=O1;else if(J(P0)*O1!=J(P1)*O0)return 2;
   I a=0,b=0;
   for(int i=0;i+1<d;i++){
    a+=p[u[i]]+fp;b+=o[u[i]]+fo;
    if(J(b)*P1<=J(a)*O1)return 2;
   }
  }
  auto render=[&](const vector<int>& a){
   auto w=pin;for(int j=0;j<k;j++)for(int i=0;i<d;i++)w[flex[j*d+i]]=W[a[j]][i];return w;};
  auto audit=[&](const vector<int>& w,bool geo){
   vector<int> t(n,-1);I C=0,z=L;
   for(int i=0;i<n;i++){int x=w[i];if(x<0||x>=n||t[x]>=0)throw runtime_error("inventory");
    t[x]=i;if(geo&&(i<lo[x]||i>hi[x]))throw runtime_error("date");C+=z*p[x]+o[x]*q[x];z+=o[x];}
   if(geo)for(auto [x,y]:D)if(t[x]>=t[y])throw runtime_error("DAG");
   return C;
  };
  vector<int> id(k);iota(id.begin(),id.end(),0);
  if(audit(render(id),false)!=B)return 2;
  I PG=0,PR=0;
  for(int i=0;i+1<n;i++)if(pin[i]>=0&&pin[i+1]>=0)PG+=S[pin[i]][pin[i+1]],PR+=R[pin[i]][pin[i+1]];
  vector<vector<Cell>> E(k,vector<Cell>(k));
  for(int i=0;i<k;i++)for(int j=0;j<k;j++)for(int t=0;t<d;t++){
   int x=W[i][t],y=flex[j*d+t];auto& z=E[i][j];
   if(y<lo[x]||y>hi[x])z.ok=false;
   if(y)z.g+=S[pin[y-1]][x],z.r+=R[pin[y-1]][x];
   if(y+1<n)z.g+=S[x][pin[y+1]],z.r+=R[x][pin[y+1]];
  }
  auto totals=[&](const vector<int>& a){Label z;z.g=PG;z.r=PR;
    for(int j=0;j<k;j++){auto c=E[a[j]][j];z.g+=c.g;z.r+=c.r;}return z;};
  auto logval=[&](const Label& a){return Q+a.g>0?logl(Q+a.g)-a.r/500000.L:-numeric_limits<long double>::infinity();};
  vector<int> win;long double best=-1e100L;bool cert=false;
  set<I> was;I A=max(1LL,Q+50000LL*(n-1));
  for(int it=0;it<8&&was.insert(A).second;it++){
   auto x=hung(E,A);auto z=totals(x.a);auto v=logval(z);
   if(win.empty()||v>best)best=v,win=x.a;
   if(Q+z.g==A){cert=true;break;}A=max(1LL,Q+z.g);
  }
  if(Q+totals(win).g==0){
   auto p=hung(E,0);win=p.a;auto z=totals(win);
   if(Q+z.g==0)cert=true;else best=logval(z);
  }
  if(!cert){
   const auto o=totals(win);A=Q+o.g;
   auto s=hung(E,A);
   const I cap=s.w-500000*(o.g-PG)+A*(o.r-PR);
   vector<vector<I>> c(k,vector<I>(k,INF));
   for(int i=0;i<k;i++)for(int j=0;j<k;j++)if(E[s.a[i]][j].ok){
    auto x=E[s.a[i]][j];c[i][j]=-500000*x.g+A*x.r-s.u[s.a[i]+1]-s.v[j+1];
    if(c[i][j]<0)throw runtime_error("dual edge");
   }
   auto a=c;for(int t=0;t<k;t++)for(int i=0;i<k;i++)for(int j=0;j<k;j++)
    a[i][j]=min(a[i][j],a[i][t]+a[t][j]);
   vector<vector<int>> z(k);vector<int> pa(k);iota(pa.begin(),pa.end(),0);
   auto f=[&](int x){while(x!=pa[x])x=pa[x]=pa[pa[x]];return x;};
   for(int i=0;i<k;i++)for(int j=0;j<k;j++)if(c[i][j]+a[j][i]<=cap)z[i].push_back(j),pa[f(i)]=f(j);
   vector<vector<int>> groups(k);for(int i=0;i<k;i++)groups[f(i)].push_back(i);
   vector<Label> all(1);all[0].g=PG;all[0].r=PR;
   vector<char> used(k);I work=0;bool cutoff=false;
   auto dominance=[](vector<Label>& L,Label x){
    for(auto const& a:L)if(a.g>=x.g&&a.r<=x.r&&a.k<=x.k)return;
    erase_if(L,[&](auto const& a){return x.g>=a.g&&x.r<=a.r&&x.k<=a.k;});
    L.push_back(move(x));
   };
   for(auto const& V:groups)if(!V.empty()){
    vector<Label> side;Label x;
    function<void(int)> rec=[&](int t){
     if(cutoff||++work>30000){cutoff=true;return;}
     if(t==(int)V.size()){dominance(side,x);return;}
     int i=V[t],a=s.a[i];
     for(int j:z[i])if(!used[j]&&x.k+c[i][j]<=cap){
      auto y=E[a][j];used[j]=1;x.g+=y.g;x.r+=y.r;x.k+=c[i][j];x.at.push_back({j,a});
      rec(t+1);x.at.pop_back();x.k-=c[i][j];x.r-=y.r;x.g-=y.g;used[j]=0;
     }
    };rec(0);if(cutoff)break;
    vector<Label> join;
    for(auto const& a:all)for(auto const& b:side)if(a.k+b.k<=cap){
     if(++work>30000){cutoff=true;break;}
     Label x{a.g+b.g,a.r+b.r,a.k+b.k,a.at};x.at.insert(x.at.end(),b.at.begin(),b.at.end());dominance(join,move(x));
    }
    if(cutoff)break;all=move(join);
   }
   if(!cutoff){
    if(all.empty())throw runtime_error("affordable residual empty");
    for(auto const& p:all)if(logval(p)>best){best=logval(p);for(auto [j,x]:p.at)win[j]=x;}
    cert=true;
   }
  }
  auto out=render(win);if(audit(out,true)!=B)return 3;
  cerr<<"true_c="<<B<<" certificate="<<cert<<" flexible_chains="<<k<<"\n";
  for(int i=0;i<n;i++)cout<<out[i]+1<<(i+1<n?' ':'\n');
 }catch(const exception& e){cerr<<e.what()<<'\n';return 2;}
}
