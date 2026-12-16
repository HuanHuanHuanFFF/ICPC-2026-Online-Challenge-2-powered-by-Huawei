namespace triSupportB{
constexpr i64 INF=1LL<<60;
struct Group{vector<int> task,slot;vector<vector<int>> option;};
struct Factor{vector<int> id,step;vector<i64> f;};
int examined=0,largest=0,vars=0,maxDomain=0,maxScope=0,rows=0,terms=0,overflow=0;
bool scan(const State&a,const State&b,const State&c,State&out,double end){
 int dsu[M],varsAt[M],local[M];iota(dsu,dsu+n+1,0);
 auto find=[&](int u){while(dsu[u]!=u)u=dsu[u]=dsu[dsu[u]];return u;};
 for(int x=1;x<=n;x++){
  dsu[find(a.pos[x])]=find(b.pos[x]);dsu[find(a.pos[x])]=find(c.pos[x]);
 }
 vector<Group> z;int id[M]={};
 for(int t=1;t<=n;t++){
  int r=find(t);
  if(!id[r]){z.push_back({});id[r]=z.size();}
  auto&g=z[id[r]-1];g.slot.push_back(t);g.task.push_back(a.a[t]);
 }
 vector<Group> g;
 for(auto&u:z){
  if(u.slot.size()==1)continue;largest=max(largest,int(u.slot.size()));
  if(u.slot.size()>17){overflow=1;return false;}
  int k=u.slot.size();vector<int> v(k),given(k),available(k);
  vector<vector<int>> allow(k);
  for(int i=0;i<k;i++){
   int x=u.task[i];given[i]=u.slot[i];
   for(int y:{a.pos[x],b.pos[x],c.pos[x]})if(std::find(allow[i].begin(),allow[i].end(),y)==allow[i].end())allow[i].push_back(y);
   for(int y:allow[i])available[i]|=1<<(lower_bound(u.slot.begin(),u.slot.end(),y)-u.slot.begin());
  }
  bool stop=false;
  auto dfs=[&](auto&&self,int chosen,int occupied,int n0)->void{
   if(stop)return;
   if((++examined&255)==0&&elapsed()>=end){stop=true;return;}
   if(n0==k){u.option.push_back(v);if(u.option.size()>96)stop=true;return;}
   int who=-1,left=0,hi=99;
   for(int i=0;i<k;i++)if(!(chosen>>i&1)){
    int q=available[i]&~occupied,c=__builtin_popcount(unsigned(q));
    if(c<hi)who=i,left=q,hi=c;
   }
   int x=u.task[who];
   for(int q=left;q;q&=q-1){
    int j=__builtin_ctz(unsigned(q)),t=u.slot[j];bool okay=true;
    for(int w=chosen;w;w&=w-1){
     int i=__builtin_ctz(unsigned(w)),y=u.task[i];
     if((t>v[i]&&reach[x][y])||(t<v[i]&&reach[y][x])){okay=false;break;}
    }
    if(okay){v[who]=t;self(self,chosen|(1<<who),occupied|(1<<j),n0+1);}
   }
  };
  dfs(dfs,0,0,0);
  if(stop||u.option.empty()){overflow=2;return false;}
  auto a0=std::find(u.option.begin(),u.option.end(),given);if(a0==u.option.end())return false;
  swap(u.option[0],*a0);maxDomain=max(maxDomain,int(u.option.size()));g.push_back(move(u));
 }
 vars=g.size();if(!vars)return false;
 for(int x=1;x<=n;x++)varsAt[x]=-1;
 for(int j=0;j<vars;j++)for(int i=0;i<int(g[j].task.size());i++){varsAt[g[j].task[i]]=j;local[g[j].task[i]]=i;}
 vector<Factor> orig;
 const auto qFee=[&](int x,int y,int u,int v){return u<v?i64(o[x])*p[y]:i64(o[y])*p[x];};
 for(int j=0;j<vars;j++){
  if(elapsed()>=end)return false;
  const auto&x=g[j];vector<i64>d(x.option.size(),0);
  for(int k=1;k<int(x.option.size());k++){
   const auto&q=x.option[k];const auto&base=x.option[0];
   for(int i=0;i<int(x.task.size());i++){
    int u=x.task[i];if(q[i]==base[i])continue;
    for(int v=1;v<=n;v++)if(varsAt[v]!=j)
     d[k]+=qFee(u,v,q[i],a.pos[v])-qFee(u,v,base[i],a.pos[v]);
   }
   for(int i=0;i<int(x.task.size());i++)for(int j=i+1;j<int(x.task.size());j++)
    d[k]+=qFee(x.task[i],x.task[j],q[i],q[j])-qFee(x.task[i],x.task[j],base[i],base[j]);
  }
  orig.push_back({{j},{1},move(d)});
 }
 bitset<M> graph[M],live;
 for(int i=0;i<vars;i++)live.set(i);
 for(int i=0;i<vars;i++)for(int j=i+1;j<vars;j++){
  if(elapsed()>=end)return false;
  const auto&a=g[i];const auto&b=g[j];
  if(a.slot.back()<b.slot.front()||b.slot.back()<a.slot.front())continue;
  int D=a.option.size(),E=b.option.size();terms+=D*E;
  if(terms>220000){overflow=3;return false;}
  vector<i64> f(D*E,0);bool nonzero=false;
  for(int x=0;x<D;x++)for(int y=0;y<E;y++){
   const auto&xp=a.option[x],&yp=b.option[y],&xa=a.option[0],&ya=b.option[0];
   i64 delta=0;bool bad=false;
   for(int p=0;p<int(xp.size())&&!bad;p++)for(int q=0;q<int(yp.size())&&!bad;q++){
    int u=a.task[p],v=b.task[q];
    if((xp[p]>yp[q]&&reach[u][v])||(xp[p]<yp[q]&&reach[v][u])){bad=true;break;}
    if(xp[p]!=xa[p]&&yp[q]!=ya[q])
     delta+=qFee(u,v,xp[p],yp[q])+qFee(u,v,xa[p],ya[q])-qFee(u,v,xp[p],ya[q])-qFee(u,v,xa[p],yp[q]);
   }
   f[x+D*y]=bad?INF:delta;nonzero|=f[x+D*y]!=0;
  }
  if(nonzero){graph[i].set(j);graph[j].set(i);orig.push_back({{i,j},{1,D},move(f)});}
 }
 vector<int> order,nb[M];int rank[M];
 for(int t=0;t<vars;t++){
  if(elapsed()>=end)return false;
  int x=-1;double width=1e50;
  for(size_t j=live._Find_first();j<live.size();j=live._Find_next(j)){
   auto v=graph[j]&live;double d=g[j].option.size();
   for(size_t i=v._Find_first();i<v.size();i=v._Find_next(i))d*=g[i].option.size();
   if(d<width){x=j;width=d;}
  }
  if(x<0||width>130000){overflow=4;return false;}
  live.reset(x);auto v=graph[x]&live;rank[x]=t;order.push_back(x);
  for(size_t y=v._Find_first();y<v.size();y=v._Find_next(y)){
   nb[x].push_back(y);graph[y]|=v;graph[y].reset(y);
  }
  maxScope=max(maxScope,int(nb[x].size()));
 }
 vector<Factor> bucket[M];vector<unsigned char> choice[M];int value[M]={};i64 base=0;
 auto seat=[&](Factor t){
  int x=*min_element(t.id.begin(),t.id.end(),[&](int a,int b){return rank[a]<rank[b];});
  bucket[x].push_back(move(t));
 };
 for(auto&f:orig)seat(move(f));
 for(int x:order){
  if(elapsed()>=end)return false;
  Factor f;f.id=nb[x];f.step.resize(f.id.size());
  int N=1;for(int j=0;j<int(f.id.size());j++){f.step[j]=N;N*=g[f.id[j]].option.size();}
  rows+=N;if(rows>400000){overflow=5;return false;}
  f.f.assign(N,INF);choice[x].assign(N,0);
  auto&a=bucket[x];vector<int> at(a.size()),shift(a.size());
  for(int i=0;i<int(a.size());i++){
   for(int y=0;y<int(a[i].id.size());y++)if(a[i].id[y]==x)shift[i]=a[i].step[y];
  }
  for(int m=0;m<N;m++){
   if((m&63)==0&&elapsed()>=end)return false;
   for(int j=0;j<int(f.id.size());j++)value[f.id[j]]=m/f.step[j]%g[f.id[j]].option.size();
   for(int i=0;i<int(a.size());i++){
    at[i]=0;for(int j=0;j<int(a[i].id.size());j++)if(a[i].id[j]!=x)at[i]+=value[a[i].id[j]]*a[i].step[j];
   }
   for(int v=0;v<int(g[x].option.size());v++){
    i64 r=0;
    for(int j=0;j<int(a.size());j++){i64 c=a[j].f[at[j]+v*shift[j]];if(c>=INF){r=INF;break;}r+=c;}
    if(r<f.f[m])f.f[m]=r,choice[x][m]=v;
   }
  }
  bucket[x].clear();
  if(f.id.empty()){if(f.f[0]>=INF)return false;base+=f.f[0];}
  else seat(move(f));
 }
 State w=a;
 for(auto j=order.rbegin();j!=order.rend();j++){
  int x=*j,m=0,mult=1;
  for(int y:nb[x]){m+=mult*value[y];mult*=g[y].option.size();}
  int k=value[x]=choice[x][m];
  for(int i=0;i<int(g[x].task.size());i++)w.a[g[x].option[k][i]]=g[x].task[i];
 }
 w.recalc();if(w.C!=a.C+base||!w.valid())return false;out=w;return true;
}
}
