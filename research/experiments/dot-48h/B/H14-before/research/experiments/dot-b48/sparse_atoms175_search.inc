bool prepare(double end){
 parts.clear();
 if(!partition(topo,12,end))return false;
 stable_sort(parts.begin(),parts.end(),[](const Group&a,const Group&b){return i64(a.O)*b.P<i64(b.O)*a.P;});
 i64 sum=0;cross0=C0;initialMin=0;int nontrivial=0;
 for(int i=0;i<int(parts.size());i++){
  const auto&g=parts[i];cross0+=sum*g.P;sum+=g.O;initialMin+=g.states[0].rest;
  nontrivial+=g.a.size()>1;
  for(int x:g.a)owner[x]=i;
 }
 if(cross0+initialMin>B||!nontrivial)return false;
 for(int x=1;x<=n;x++){
  for(int y:fr[x])need[x].set(y);
  if(need[x].none())zero.set(x);
  for(int t=lo[x];t<=hi[x];t++)opt[t].set(x);
  due[hi[x]].set(x);
 }
 for(int j=1;j<=n;j++)overdue[j]=overdue[j-1]|due[j-1];
 return elapsed()<end;
}
bool lift(double end){
 int nn=parts.size(),deg[M]={},high[M],low[M];
 bitset<M> edge[M],done;
 for(int i=0;i<nn;i++){
  int k=parts[i].a.size();low[i]=1;high[i]=n+1-k;
  for(int x:parts[i].a){low[i]=max(low[i],lo[x]-k+1);high[i]=min(high[i],hi[x]);}
 }
 for(int x=1;x<=n;x++)for(int y:to[x]){
  int a=owner[x],b=owner[y];if(a==b||edge[a][b])continue;
  if(i64(parts[a].O)*parts[b].P>i64(parts[b].O)*parts[a].P)return false;
  edge[a].set(b);deg[b]++;
 }
 State a=st;int t=1,first=0,work=0;
 vector<unsigned char> v;
 for(int i=0;i<nn;i++){
  if(elapsed()>=end)return false;
  while(first<nn&&done[first])first++;
  int last=first;
  while(last+1<nn&&i64(parts[last+1].O)*parts[first].P==i64(parts[first].O)*parts[last+1].P)last++;
  vector<int> q;
  for(int j=first;j<=last;j++)if(!done[j]&&!deg[j]&&low[j]<=t&&t<=high[j])q.push_back(j);
  stable_sort(q.begin(),q.end(),[&](int l,int r){
   return high[l]!=high[r]?high[l]<high[r]:parts[l].a.size()>parts[r].a.size();
  });
  int ok=-1;
  for(int j:q){
   const auto&g=parts[j];int Z=g.states.size();v.assign(Z,0);v.back()=1;
   for(int k=Z-2;k>=0;k--){
    if((++work&127)==0&&elapsed()>=end)return false;
    const auto&p0=g.states[k];int at=t+p0.deg;
    for(int e=p0.offset;e<p0.offset+p0.count;e++){
     auto [x,y]=g.arc[e];
     if(v[y]&&lo[x]<=at&&at<=hi[x]&&i64(p0.O)*p[x]+g.states[y].rest==p0.rest){v[k]=1;break;}
    }
   }
   if(!v[0])continue;
   int k=0;
   while(k!=Z-1){
    const auto&p0=g.states[k];int x0=0,k0=-1,from=a.a[t-1];
    for(int e=p0.offset;e<p0.offset+p0.count;e++){
     auto [x,y]=g.arc[e];
     if(!v[y]||lo[x]>t||t>hi[x]||i64(p0.O)*p[x]+g.states[y].rest!=p0.rest)continue;
     if(k0<0||A[from][x]>A[from][x0])x0=x,k0=y;
    }
    if(k0<0)return false;
    a.a[t++]=x0;k=k0;
   }
   ok=j;break;
  }
  if(ok<0)return false;
  done.set(ok);
  for(size_t j=edge[ok]._Find_first();j<edge[ok].size();j=edge[ok]._Find_next(j))deg[j]--;
 }
 a.recalc();if(a.C>B||!a.valid())return false;
 st=a;save();depth=n;floorHit++;return true;
}
struct Node{bitset<M> have,ready;array<unsigned short,M> local{};I spent; i64 rem; u64 hash; int last,tape;};
struct Child{int dad,x,target;I v,cost;i64 rem;double a;};
struct Trace{int dad,x;};
vector<Node> curr,next;
vector<Trace> tape;
bool beam(int width,int branch,double end){
 curr.clear();next.clear();tape.clear();tape.push_back({0,0});
 Node root{};root.ready=zero;root.rem=initialMin;root.spent=I(cross0)*Scale;curr.push_back(root);
 const I budget=I(B)*Scale;
 for(int t=1;t<=n;t++){
  if(elapsed()>=end)return false;
  vector<Child> q;q.reserve(curr.size()*branch);
  for(int i=0;i<int(curr.size());i++){
   const auto&a=curr[i];
   if((overdue[t]&~a.have).any())continue;
   auto can=a.ready&opt[t],must=due[t]&~a.have;
   if(must.any()){if(must.count()!=1)continue;can&=must;}
   if(can.none())continue;
   int hist[M]={},cap=n,cnt=0;
   for(int x=1;x<=n;x++)if(!a.have[x])hist[hi[x]]++;
   for(int j=t;j<=n;j++)if((cnt+=hist[j])==j-t+1){cap=j;break;}
   for(size_t x=can._Find_first();x<can.size();x=can._Find_next(x))if(hi[x]>cap)can.reset(x);
   if(can.none())continue;
   i64 E[M],rho=0,remainP=0,score[M],extra=0;int label[M];fill_n(label,M,-1);
   int k=parts.size();
   for(int j=0;j<k;j++){
    const auto&g=parts[j];const auto&u=g.states[a.local[j]];
    E[j]=i64((I(u.O)*g.P-I(g.O)*u.P)*Scale/g.P);extra+=E[j];
    score[j]=max<i64>(0,i64(I(g.O)*remainP*Scale/g.P)-rho);
    i64 w=g.P-u.P;remainP+=w;rho+=i64((I(g.O)*w*Scale+g.P-1)/g.P);
    for(int z=u.offset;z<u.offset+u.count;z++){auto [x,v]=g.arc[z];label[x]=v;}
   }
   vector<Child> b;
   for(size_t x=can._Find_first();x<can.size();x=can._Find_next(x)){
    int j=owner[x],s=a.local[j],y=label[x];if(y<0)continue;const auto&g=parts[j];const auto&u=g.states[s];
    i64 r=a.rem-u.rest+g.states[y].rest;
    I cost=a.spent+I(u.O)*p[x]*Scale+I(p[x])*(extra-E[j]+score[j]);
    I val=cost+I(r)*Scale;if(val>budget)continue;
    b.push_back({i,int(x),y,val,cost,r,A[a.last][x]+.0005*p[x]});
   }
   auto cmp=[](const Child&a,const Child&b){return a.v!=b.v?a.v<b.v:a.a>b.a;};
   int z=min(branch,int(b.size()));partial_sort(b.begin(),b.begin()+z,b.end(),cmp);
   for(int i=0;i<z;i++)q.push_back(b[i]);
  }
  if(q.empty())return false;
  sort(q.begin(),q.end(),[](const auto&a,const auto&b){return a.v!=b.v?a.v<b.v:a.a>b.a;});
  unordered_map<u64,vector<int>> seen;seen.reserve(width*2);next.clear();
  for(const auto& c:q){
   Node a=curr[c.dad];a.hash^=key(c.x);a.have.set(c.x);
   bool dupe=false;for(int i:seen[a.hash])if(next[i].have==a.have){dupe=true;break;}
   if(dupe)continue;
   a.ready.reset(c.x);
   for(int y:to[c.x])if((need[y]&~a.have).none())a.ready.set(y);
   a.last=c.x;a.spent=c.cost;a.rem=c.rem;a.local[owner[c.x]]=c.target;
   int z=a.tape;a.tape=tape.size();tape.push_back({z,c.x});
   seen[a.hash].push_back(next.size());next.push_back(move(a));beamStates++;
   if(next.size()>=size_t(width))break;
  }
  if(next.empty())return false;curr.swap(next);depth=t;
 }
 bool ok=false;
 for(auto &u:curr){
  State a=st;int p=u.tape;
  for(int j=n;j>=1;j--){a.a[j]=tape[p].x;p=tape[p].dad;}
  a.recalc();if(a.C>B||!a.valid())continue;
  st=a;save();ok=true;
 }
 return ok;
}
bool run(double end){
 if(!mode||n<24||elapsed()>=end)return false;
 double s=elapsed();
 if(!prepare(min(end,s+.125)))return false;
 bool ok=lift(min(end,elapsed()+.056));
 if(!ok)ok=beam(28,8,end);
 if(!ok&&elapsed()<end)ok=beam(60,12,end);
 used+=ok;seconds+=elapsed()-s;return ok;
}
}
