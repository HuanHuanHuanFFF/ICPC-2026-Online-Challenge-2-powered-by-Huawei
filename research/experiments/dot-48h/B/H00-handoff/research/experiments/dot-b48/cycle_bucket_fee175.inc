namespace cycleBucketB{
constexpr int K=255,W=15;
constexpr i64 Inf=1LL<<60;
using Bits=bitset<K>;
int cycles=0,nVars=0,at[M],height=0,nRows=0,tries=0,good=0,solves=0,capHit=0;
Bits need[K],reachs[K],direct[K];
i64 unary[K],coef[K][K];
bool prepare(const State&a,const State&z,double end){
 cycles=nVars=0;fill_n(at,n+2,-1);
 for(int i=1;i<=n;i++)if(at[i]<0){
  if(a.a[i]==z.a[i]){at[i]=0;continue;}
  if(++cycles>=K)return false;
  int t=i;do{at[t]=cycles;t=a.pos[z.a[t]];}while(t!=i);
 }
 if(!cycles)return false;
 for(int i=0;i<=cycles;i++){need[i].reset();reachs[i].reset();direct[i].reset();}
 for(int x=1;x<=n;x++)for(int y:to[x]){
  int i=at[a.pos[x]],j=at[a.pos[y]];
  if(i==j)continue;
  if(a.pos[x]>=z.pos[y]){if(!i||!j)return false;direct[j].set(i);}
  if(z.pos[x]>=a.pos[y]){if(!i||!j)return false;direct[i].set(j);}
 }
 for(int i=1;i<=cycles;i++)reachs[i]=direct[i];
 for(int j=1;j<=cycles;j++)for(int i=1;i<=cycles;i++)if(reachs[i][j])reachs[i]|=reachs[j];
 int id[K]={};
 for(int i=1;i<=cycles;i++)if(!id[i]){
  id[i]=++nVars;
  for(int j=i+1;j<=cycles;j++)if(reachs[i][j]&&reachs[j][i])id[j]=nVars;
 }
 for(int i=1;i<=cycles;i++)for(size_t j=direct[i]._Find_first();j<direct[i].size();j=direct[i]._Find_next(j))
  if(id[i]!=id[j])need[id[i]].set(id[j]);
 for(int i=1;i<=n;i++)at[i]=id[at[i]];
 for(int i=0;i<=nVars;i++){unary[i]=0;fill_n(coef[i],nVars+1,0);}
 for(int x=1;x<=n;x++){
  if((x&31)==0&&elapsed()>=end)return false;
  for(int y=x+1;y<=n;y++){
   int av=a.pos[x],aw=a.pos[y],zv=z.pos[x],zw=z.pos[y],i=at[av],j=at[aw];if(!i&&!j)continue;
   i64 l=i64(o[x])*p[y],r=i64(o[y])*p[x];
   auto b=[&](int x,int y){return x<y?l:r;};
   i64 e0=b(av,aw),e1=b(zv,aw),e2=b(av,zw),e3=b(zv,zw);
   if(i==j){unary[i]+=e3-e0;continue;}
   if(i)unary[i]+=e1-e0;
   if(j)unary[j]+=e2-e0;
   if(i&&j){i64 e=e3-e1-e2+e0;coef[i][j]+=e;coef[j][i]+=e;}
  }
 }
 #ifdef VERIFY
 i64 check=a.C;
 for(int i=1;i<=nVars;i++){check+=unary[i];for(int j=i+1;j<=nVars;j++)check+=coef[i][j];}
 assert(check==z.C);
 #endif
 return true;
}
struct Factor{vector<int>var;vector<i64>cost;};
bool scan(const State&a,const State&z,State&best,double end){
 ++tries;if(!prepare(a,z,end))return false;
 Bits adj[K],live;
 for(int i=1;i<=nVars;i++){
  live.set(i);
  for(int j=1;j<=nVars;j++)if(i!=j&&(coef[i][j]||need[i][j]||need[j][i]))adj[i].set(j);
 }
 vector<int> order,neighbors[K];int rank[K]={},wid=0;
 for(int i=1;i<=nVars;i++){
  if(elapsed()>=end)return false;
  int x=0,minD=K,minFill=K*K;
  for(size_t j=live._Find_first();j<live.size();j=live._Find_next(j)){
   Bits b=adj[j]&live;int d=b.count();if(d>minD)continue;
   int c=0;for(size_t z=b._Find_first();z<b.size();z=b._Find_next(z))c+=(b&~adj[z]).count();
   if(d<minD||c<minFill)x=j,minD=d,minFill=c;
  }
  if(!x||minD>W){capHit++;return false;}
  wid=max(wid,minD);height=max(height,wid);order.push_back(x);rank[x]=i;
  live.reset(x);Bits b=adj[x]&live;
  for(size_t j=b._Find_first();j<b.size();j=b._Find_next(j)){neighbors[x].push_back(j);adj[j]|=b;adj[j].reset(j);}
 }
 vector<Factor> bucket[K];vector<unsigned char> route[K];i64 constant=0;int rows=0;
 for(int i=1;i<=nVars;i++){
  bucket[i].push_back({{i},{0,unary[i]}});
  for(int j=i+1;j<=nVars;j++)if(coef[i][j]||need[i][j]||need[j][i]){
   int x=i,y=j;if(rank[x]>rank[y])swap(x,y);
   bucket[x].push_back({{x,y},{0,need[x][y]?Inf:0,need[y][x]?Inf:0,coef[i][j]}});
  }
 }
 int id[K];vector<unsigned short> label;
 auto add=[](i64 a,i64 b){return a>=Inf||b>=Inf?Inf:a+b;};
 for(int x:order){
  if(elapsed()>=end)return false;
  const auto &v=neighbors[x];int k=v.size(),N=1<<k;
  rows+=N;nRows=max(nRows,rows);if(rows>1150000){capHit++;return false;}
  for(int j=0;j<k;j++)id[v[j]]=j;
  vector<i64> a(N),b(N);label.resize(N);label[0]=0;
  for(auto &q:bucket[x]){
   int mark[W+1]={};
   for(int j=1;j<int(q.var.size());j++)mark[id[q.var[j]]]=1<<(j-1);
   for(int y=1;y<N;y++)label[y]=label[y&(y-1)]|mark[__builtin_ctz(unsigned(y))];
   for(int y=0;y<N;y++){int u=label[y]<<1;a[y]=add(a[y],q.cost[u]);b[y]=add(b[y],q.cost[u+1]);}
   if(elapsed()>=end)return false;
  }
  bucket[x].clear();route[x].resize(N);
  for(int y=0;y<N;y++)if(b[y]<a[y])a[y]=b[y],route[x][y]=1;
  if(k==0)constant=add(constant,a[0]);
  else{
   int y=*min_element(v.begin(),v.end(),[&](int a,int b){return rank[a]<rank[b];});
   // Indexing of a[] currently follows v. Rotate bit y to the least-significant
   // position so bucket[y] can always drop its first variable without ambiguity.
   vector<int> next=v;int j=id[y];rotate(next.begin(),next.begin()+j,next.begin()+j+1);
   if(j){vector<i64> z(N);int mask=(1<<j)-1;
    for(int p=0;p<N;p++)z[(p&~((1<<(j+1))-1))|((p&mask)<<1)|((p>>j)&1)]=a[p];
    a.swap(z);
   }
   bucket[y].push_back({move(next),move(a)});
  }
 }
 ++solves;if(a.C+constant>=min(a.C,z.C))return false;
 Bits take;
 for(auto it=order.rbegin();it!=order.rend();it++){
  int x=*it,q=0,i=0;for(int y:neighbors[x]){if(take[y])q|=1<<i;i++;}
  if(route[x][q])take.set(x);
 }
 State s=a;
 for(int i=1;i<=n;i++)if(at[i]&&take[at[i]])s.a[i]=z.a[i];
 s.recalc();if(s.C!=a.C+constant||!s.valid())return false;
 best=s;good++;return true;
}
}
