#include "../src/RootlessWordBudget.hpp"
using namespace std;
using rootless_word::I;
using rootless_word::inf;
int main(){
 mt19937 rng(60142433);
 long long graphs=0,raw=0,records=0,good=0,strict=0,compact=0,holes=0;
 for(int e=0;e<2200;++e){
  int n=4+rng()%5;ownedprobe::Input g;g.n=n;g.B=1e15;
  g.O.resize(n+1);g.P.resize(n+1);g.S.resize((n+1)*(n+1));g.R=g.S;
  g.lo.resize(n+1,1);g.hi.resize(n+1,n);
  vector<vector<int>> d(n+1,vector<int>(n+1,-n-1));
  for(int i=1;i<=n;++i){
   g.O[i]=rng()%27;g.P[i]=1+rng()%15;g.Cbase+=g.O[i]+g.P[i];
   if(e%3!=0){g.lo[i]=max(1,i-int(rng()%n));g.hi[i]=min(n,i+int(rng()%n));}
   for(int j=1;j<i;++j)if(rng()%8==0)d[j][i]=1,g.arcs.emplace_back(j,i);
  }
  for(int k=1;k<=n;++k)for(int i=1;i<=n;++i)for(int j=1;j<=n;++j)
   if(d[i][k]>0&&d[k][j]>0)d[i][j]=max(d[i][j],d[i][k]+d[k][j]);
  auto l=g.lo,r=g.hi;
  for(int i=1;i<=n;++i)for(int j=1;j<=n;++j)if(d[i][j]>0)l[j]=max(l[j],g.lo[i]+d[i][j]),r[i]=min(r[i],g.hi[j]-d[i][j]);
  vector<int> A(n),W; iota(A.begin(),A.end(),1);W=A;shuffle(W.begin(),W.end(),rng);
  int k=1+rng()%min(4,n);W.resize(k);if(e%2==0)sort(W.begin(),W.end());
  vector<bool>use(n+1);
  for(int x:W)use[x]=true;
  vector<int> X;for(int i=1;i<=n;++i)if(!use[i])X.push_back(i);
  rootless_word::Model m(g);assert(m.ok);
  I B=ownedprobe::full(g,A).c+int(rng()%200)-80;
  auto z=m.examine(W,B);
  auto price=[&](int x,int y){return I(g.O[x])*g.P[y];};
  auto forced=[&](int x,int y){return d[x][y]>0||r[x]<=l[y];};
  vector<I> expected(n+1,inf);
  for(int t=1;t+k-1<=n;++t){
   vector<int> pin(n+1);
   bool base=true;
   for(int j=0;j<k;++j){
    int x=W[j];pin[x]=t+j;
    base&=l[x]<=pin[x]&&pin[x]<=r[x];
    for(int i=0;i<j;++i)if(forced(x,W[i])||d[W[i]][x]>j-i)base=false;
   }
   if(!base)continue;
   for(unsigned s=0;s<(1u<<X.size());++s)if(popcount(s)==t-1){
    vector<int> where(n+1);
    for(int x:W)where[x]=1;
    bool valid=true;
    for(int j=0;j<int(X.size());++j){
     int x=X[j];bool left=s>>j&1;where[x]=left?0:2;
     int p=l[x],q=r[x];
     if(left)q=min(q,t-1);else p=max(p,t+k);
     for(int y:W){
      if(forced(x,y)&&!left)valid=false;
      if(forced(y,x)&&left)valid=false;
      if(d[x][y]>0)q=min(q,pin[y]-d[x][y]);
      if(d[y][x]>0)p=max(p,pin[y]+d[y][x]);
     }
     if(!valid||p>q){valid=false;break;}
    }
    if(!valid)continue;
    I c=g.Cbase;
    for(int i=1;i<=n;++i)for(int j=1;j<i;++j){
     if(use[i]&&use[j])c+=(pin[i]<pin[j]?price(i,j):price(j,i));
     else if(use[i]||use[j])c+=(where[i]<where[j]?price(i,j):price(j,i));
     else if(forced(i,j))c+=price(i,j);
     else if(forced(j,i))c+=price(j,i);
     else c+=min(price(i,j),price(j,i));
    }
    expected[t]=min(expected[t],c);++compact;
   }
  }
  assert(expected==z.lower);
  for(int t=1;t+k-1<=n;++t)if(z.lower[t]!=inf){
   ++records;auto[a,b]=z.memberships(t);assert(int(a.size())==t-1&&int(a.size()+b.size())==n-k);
   assert((find(z.affordable.begin(),z.affordable.end(),t)!=z.affordable.end())==(z.lower[t]<=B));
  }
  for(int j=2;j<n;++j)if(z.lower[j]>B&&z.lower[j-1]<=B&&z.lower[j+1]<=B)++holes;
  do{
   ++raw;
   auto v=ownedprobe::full(g,A);
   if(v.reason)continue;
   auto it=find(A.begin(),A.end(),W[0]);
   int p=it-A.begin()+1;
   if(p+k-1>n||!equal(W.begin(),W.end(),it))continue;
   assert(v.c>=z.lower[p]);
   ++good;strict+=v.c>z.lower[p];
  }while(next_permutation(A.begin(),A.end()));
  ++graphs;
 }
 cout<<graphs<<" original arbitrary-length word graphs "<<raw<<" literal orders "<<good<<" legal true anchors "
  <<strict<<" strict fee lower gaps, "<<records<<" exact role-bound starts "<<compact<<" external membership assignments, "
  <<holes<<" internal budget holes\n";
}
