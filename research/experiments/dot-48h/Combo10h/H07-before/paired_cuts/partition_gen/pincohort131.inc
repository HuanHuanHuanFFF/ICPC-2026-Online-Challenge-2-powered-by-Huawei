// Optional input-derived restart. Expects a legal parent and original propagated windows.
// On failure leaves candidate unchanged; no scoring floor beyond exact budget and structural legality.
namespace PinCohort131 {
int L[N],R[N],cut,at[N];
bool oracle(Plan* out=nullptr){
 int l[N],r[N],heads[N]={},next[N],heap[N],sz=0;
 copy(L,L+n+1,l);copy(R,R+n+1,r);
 for(int i=0;i<n;++i){int x=top[i];if(l[x]>r[x])return false;for(int y:V[x].suc)l[y]=max(l[y],l[x]+1);}
 for(int i=n-1;i>=0;--i){int x=top[i];if(l[x]>r[x])return false;for(int y:V[x].pre)r[y]=min(r[y],r[x]-1);}
 for(int x=1;x<=n;++x){next[x]=heads[l[x]];heads[l[x]]=x;}
 for(int t=1;t<=n;++t){
  for(int x=heads[t];x;x=next[x]){
   int v=r[x]*512+x,j=++sz;while(j>1&&v<heap[j/2])heap[j]=heap[j/2],j/=2;heap[j]=v;
  }
  if(!sz||heap[1]/512<t)return false;if(out)out->a[t]=heap[1]&511;
  int v=heap[sz--],j=1;
  while(2*j<=sz){int a=2*j;if(a<sz&&heap[a+1]<heap[a])++a;if(heap[a]>=v)break;heap[j]=heap[a];j=a;}heap[j]=v;
 }
 return true;
}
bool project(const Plan& old,const Plan& membership,Plan& q,double end){
 int site[N]={},oldAt[N],rank[N],l[N],r[N],side[N];
 for(int i=1;i<=n;++i){oldAt[old.a[i]]=i;side[membership.a[i]]=i<cut?1:i>cut?2:0;}
 for(int x=1;x<=n;++x){
  l[x]=side[x]==1?V[x].l:side[x]==2?max(cut+1,V[x].l):cut;
  r[x]=side[x]==1?min(cut-1,V[x].r):side[x]==2?V[x].r:cut;
  if(l[x]>r[x])return false;
  int t=oldAt[x];rank[x]=0;if(l[x]<=t&&t<=r[x])rank[x]=t,site[t]=x;
 }
 for(int x=1;x<=n;++x)if(!rank[x]){
  if(cpu()>=end)return false;
  bitset<N> seen;
  auto aug=[&](auto self,int y)->bool{
   int c=clamp(oldAt[y],l[y],r[y]);
   for(int pass=0;pass<2;++pass)for(int d=0;c-d>=l[y]||c+d<=r[y];++d)for(int t:{c-d,c+d}){
    if(t<l[y]||t>r[y]||seen[t]||(!pass&&site[t])||(pass&&!site[t]))continue;seen.set(t);
    if(!site[t]||self(self,site[t])){site[t]=y;rank[y]=t;return true;}
   }
   return false;
  };
  if(!aug(aug,x))return false;
 }
 for(int k=0;k<n&&cpu()<end;++k){
  bool ok=true;
  for(int x=1;x<=n;++x)for(int y:V[x].suc)if(rank[x]>rank[y]){
   if(side[x]!=side[y]||rank[y]<l[x]||rank[y]>r[x]||rank[x]<l[y]||rank[x]>r[y])return false;
   swap(site[rank[x]],site[rank[y]]);swap(rank[x],rank[y]);ok=false;
  }
  if(ok){copy(site+1,site+n+1,q.a+1);q.assess();return true;}
 }
 return false;
}

bool run(const Plan& root,Plan& candidate,double end){
 if(n<5||root.c>B||cpu()>=end)return false;
 int pin=0;double pick=1e90;
 for(int i=1;i<=n;++i)at[root.a[i]]=i,L[i]=V[i].l,R[i]=V[i].r;
 for(int x=1;x<=n;++x)if(L[x]==R[x]&&L[x]>=max(3,n/9)&&L[x]<=n-max(3,n/9)){
  int t=L[x],w=0;for(int i=1;i<=n;++i)w+=L[i]<t&&t<R[i];
  if(w>=2&&abs(t-.5*n)-.15*w<pick)pick=abs(t-.5*n)-.15*w,pin=x;
 }
 if(!pin)return false;cut=L[pin];
 bool mobile[N]={};vector<int> M;
 for(int x=1;x<=n;++x)if(L[x]<cut&&R[x]>cut){
  if(cpu()>end-.002)return false;
  int a=L[x],b=R[x];if(at[x]<cut)L[x]=cut+1;else R[x]=cut-1;
  mobile[x]=oracle();L[x]=a;R[x]=b;if(mobile[x])M.push_back(x);
 }
 if(M.size()<2)return false;
 const double gInv=1./max(1,root.g);
 auto u=[&](int x,int y){return E[x][y].g*gInv-.000002*E[x][y].e;};
 struct Edge{int x,y;double v;};
 vector<Edge> es;double bestIn[N],bestOut[N];
 fill(bestIn,bestIn+n+1,-1e10);fill(bestOut,bestOut+n+1,-1e10);
 for(int x=1;x<=n;++x)if(x!=pin)for(int y=1;y<=n;++y)if(y!=pin&&(mobile[x]||mobile[y])&&
  x!=y&&!anc[x][y]&&(desc[x]&anc[y]).none()&&
  max(L[x],L[y]-1)<=min(R[x],R[y]-1)&&((L[x]<cut&&L[y]<cut)||(R[x]>cut&&R[y]>cut))){
   double v=u(x,y);bestIn[y]=max(bestIn[y],v);bestOut[x]=max(bestOut[x],v);
   if(mobile[x]&&mobile[y]&&(at[x]<cut)==(at[y]<cut))es.push_back({x,y,v});
 }
 for(auto&e:es)e.v=2.6*e.v-bestOut[e.x]-bestIn[e.y];
 sort(es.begin(),es.end(),[](auto a,auto b){return a.v>b.v;});
 int dsu[N],size[N],nxt[N]={},pre[N]={};iota(dsu,dsu+n+1,0);fill(size,size+n+1,1);
 auto get=[&](auto self,int x)->int{return dsu[x]==x?x:dsu[x]=self(self,dsu[x]);};
 for(auto e:es){
  if(e.v<-.0008)break;
  int x=get(get,e.x),y=get(get,e.y);
  if(x==y||nxt[e.x]||pre[e.y]||size[x]+size[y]>6)continue;
  dsu[y]=x;size[x]+=size[y];nxt[e.x]=e.y;pre[e.y]=e.x;
 }
 struct Group {vector<int> a;ll o=0,p=0;double gain=0;};
 vector<Group> sides[2];ll leftO=0,rightP=0;bitset<N> oldLeft;
 for(int i=1;i<cut;++i){leftO+=V[root.a[i]].o;oldLeft.set(root.a[i]);}
 for(int i=cut+1;i<=n;++i)rightP+=V[root.a[i]].p;
 for(int x:M)if(!pre[x]){
  int d=at[x]>cut;Group a;
  for(int y=x;y;y=nxt[y]){
   a.a.push_back(y);a.p+=V[y].p;a.o+=V[y].o;
   double b[2]={};for(int z=1;z<=n;++z)if(z!=pin&&!mobile[z])b[at[z]>cut]=max(b[at[z]>cut],max(u(y,z),u(z,y)));
   a.gain+=b[1-d]-b[d];
  }
  sides[d].push_back(move(a));
 }
 vector<Edge> options;
 for(int a=0;a<(int)sides[0].size();++a)for(int b=0;b<(int)sides[1].size();++b){
  auto&x=sides[0][a];auto&y=sides[1][b];if(x.a.size()!=y.a.size())continue;
  ll delta=(leftO-x.o+y.o)*(rightP-y.p+x.p)-leftO*rightP;
  options.push_back({a,b,x.gain+y.gain-.3*delta*invB+.0006*x.a.size()});
 }
 sort(options.begin(),options.end(),[](auto a,auto b){return a.v>b.v;});
 bool got=false;int decoded=0,examined=0;Plan best;
 for(auto e:options){
  if(cpu()>end-.001||decoded>=12||examined++>=100)break;
  auto&a=sides[0][e.x].a;auto&b=sides[1][e.y].a;
  bitset<N> left=oldLeft;for(int x:a)left.reset(x);for(int x:b)left.set(x);
  bool valid=true;
  for(size_t x=left._Find_first();x<N;x=left._Find_next(x))if((anc[x]&~left).any()){valid=false;break;}
  if(!valid)continue;
  for(int x=1;x<=n;++x){
   L[x]=V[x].l;R[x]=V[x].r;
   if(x==pin)L[x]=R[x]=cut;else if(left[x])R[x]=min(R[x],cut-1);else L[x]=max(L[x],cut+1);
  }
  Plan shape,q;
  if(!oracle(&shape))continue;
  ++decoded;
  if(!project(root,shape,q,end-.0005)||q.c>B)continue;
  if(!got||q.value()>best.value())best=q,got=true;
 }
 if(got)candidate=best;
 return got;
}
}
