// Integer calendar circulation over free equal-length blocks. Include in AL262 after lists().
namespace Calendar {
struct Mass {ll o,p;
 Mass operator+(Mass b)const{return {o+b.o,p+b.p};}
 Mass operator-(Mass b)const{return {o-b.o,p-b.p};}
 ll det(Mass b)const{return o*b.p-p*b.o;}
};
Mass unit(int x){return {V[x].o,V[x].p};}
struct Cargo {int start,L,R,lo,hi;Mass mass;};
struct Network {
 static constexpr ll NEG=-(1LL<<60);
 int b[N],rank[N],selected[N],slot[N],origin[N],owner[N],home[N];
 int m,k,width,low[N],high[N],prefix[N],cnt[N],to[N][N];
 Cargo cargo[N];Mass field[N];
 Plan base;ll w[N][N],change;int cycles,largest,scans,iterations;
 Edge contribution(int i,int t)const{
  int l=cargo[i].start;
  return E[b[t]][base.a[l]]+E[base.a[l+width-1]][b[t+1]]-E[b[t]][b[t+1]];
 }
 // Input positions 1..n. Reject overlap, adjacency and direct edges between mobile blocks.
 bool add(int x){
  if(x<1||x+width>n+1||selected[x-1]||selected[x+width])return false;
  for(int u=x;u<x+width;u++){
   if(selected[u])return false;
   int v=base.a[u];
   for(int y:V[v].pre)if(selected[rank[y]])return false;
   for(int y:V[v].suc)if(selected[rank[y]])return false;
  }
  for(int u=x;u<x+width;u++)selected[u]=1;
  return true;
 }
 bool begin(const Plan& p,int length,int maxblocks,int const* specified=nullptr,int first=0) {
  width=length;base=p;k=m=cycles=largest=scans=iterations=0;change=0;
  if(width<1||width>n)return false;
  int a[N];
  fill(selected,selected+n+2,0);
  for(int i=1;i<=n;i++)a[i]=i,rank[p.a[i]]=i;
  if(specified){
   for(int z=0;z<maxblocks;z++)if(!add(specified[z]))return false;
  }else{
   int h=first&&add(first);
   for(int t=n-width+1;t>0&&h<maxblocks;t--){
    int j=1+pick(t);h+=add(a[j]);a[j]=a[t];
   }
  }
  fill(origin,origin+n+1,0);
  b[0]=0;
  for(int i=1;i<=n;){
   if(selected[i]){
    cargo[++k].start=i;home[k]=slot[k]=m;origin[m]=k;
    for(int s=0;s<width;s++)rank[base.a[i+s]]=-1;
    i+=width;
   }else {b[++m]=p.a[i++];rank[b[m]]=m;}
  }
  b[m+1]=0;
  return k>0;
 }
 bool prepare(int radius,double fee=1.,double sigma=0.) {
  low[0]=high[0]=0;low[m+1]=high[m+1]=k;
  int count=0;Mass v={};
  cargo[0].mass={};
  for(int t=0;t<=m;t++){
   if(t){
    int x=b[t];
    low[t]=max({0,(V[x].l-t+width-1)/width,count-radius});
    if(V[x].r<t)return false;
    high[t]=min({k,(V[x].r-t)/width,count+radius});
    v=v+unit(x);
   }
   int i=origin[t];
   if(i){
    auto& u=cargo[i];u.mass={};u.L=1;u.R=n+1-width;u.lo=0;u.hi=m;
    for(int q=0;q<width;q++){
     int x=base.a[u.start+q];
     u.L=max(u.L,V[x].l-q);u.R=min(u.R,V[x].r-q);
     for(int y:V[x].pre)if(rank[y]>=0)u.lo=max(u.lo,rank[y]);
     for(int y:V[x].suc)if(rank[y]>=0)u.hi=min(u.hi,rank[y]-1);
     u.mass=u.mass+unit(x);
    }
    low[t]=max(low[t],(u.L-t+width-2)/width);
    if(u.R<t+1)return false;
    high[t]=min(high[t],(u.R-t-1)/width);++count;
   }
   field[t]=v+v+cargo[i].mass;
   v=v+cargo[i].mass;
  }
  for(int t=1;t<=m+1;t++){
   low[t]=max(low[t],low[t-1]);high[t]=min(high[t],high[t-1]+1);
  }
  for(int t=m;t>=0;t--){
   low[t]=max(low[t],low[t+1]-1);high[t]=min(high[t],high[t+1]);
  }
  for(int t=0;t<=m+1;t++)if(low[t]>high[t])return false;
  for(int i=1;i<=k;i++){
   auto& u=cargo[i];
   fill(w[i],w[i]+m+1,NEG);cnt[i]=0;
   for(int t=u.lo;t<=u.hi;t++){
    int r=max(low[t],low[t+1]-1),s=min(high[t],high[t+1]-1);
    if(r>s||t+1+r*width<u.L||t+1+s*width>u.R)continue;
    Edge e=contribution(i,t);
    double h=e.g-base.g*(.000002*e.e+.5*fee*invB*field[t].det(u.mass));
    if(sigma)h+=sigma*(uni()+uni()+uni()-1.5);
    w[i][t]=llround(16.*clamp(h,-1.e12,1.e12));
    to[i][cnt[i]++]=t;
   }
   if(w[i][home[i]]==NEG)return false;
  }
  return refresh();
 }
 bool refresh(){
  fill(owner,owner+m+1,0);
  for(int i=1;i<=k;i++){
   int t=slot[i];
   if(t<0||t>m||owner[t]||w[i][t]==NEG)return false;
   owner[t]=i;
  }
  prefix[0]=0;
  for(int t=0;t<=m;t++){
   int z=prefix[t+1]=prefix[t]+!!owner[t];
   if(z<low[t+1]||z>high[t+1])return false;
  }
  return true;
 }
 ll weight()const{
  ll total=0;
  for(int i=1;i<=k;i++)total+=w[i][slot[i]];
  return total;
 }
 void materialize(Plan& p) const {
  p=base;
  int u=0;
  for(int t=0;t<=m;t++){
   if(t)p.a[++u]=b[t];
   if(int i=owner[t])for(int z=0;z<width;z++)p.a[++u]=base.a[cargo[i].start+z];
  }
  p.assess();
 }
 // Returns twice the signed-area remainder and checks the integer identity.
 ll audit(const Plan& p) const {
  int seen[N]={};
  for(int t=1;t<=n;t++){
   int i=p.a[t];if(i<1||i>n||seen[i]||t<V[i].l||t>V[i].r)abort();
   for(int j:V[i].pre)if(!seen[j])abort();
   seen[i]=t;
  }
  ll linear=0,area=0;Mass s={};Edge e={};
  for(int t=0;t<=m;t++){
   int i=owner[t],j=origin[t];
   Mass d=cargo[i].mass-cargo[j].mass;
   linear+=field[t].det(d);area+=s.det(d);s=s+d;
   if(i)e=e+contribution(i,t);
   if(j)e=e-contribution(j,t);
  }
  if(s.o||s.p||2*(p.c-base.c)!=linear+area||p.g-base.g!=e.g||p.e-base.e!=e.e)abort();
  return area;
 }
 // Compress each currently occupied gap onto its resident. Empty gaps keep a unit entrance.
 bool augment(){
  ll d[N]={};int prev[N]={},mark[N]={};
  int nodes=m+k+1;
  for(int it=1;it<=nodes+1;it++){
   bool update=false;++iterations;
   auto relax=[&](int a,int b,ll val){if(val>d[b]){d[b]=val;prev[b]=a;update=true;}};
   for(int i=1;i<=k;i++){
    scans+=cnt[i];
    for(int u=0;u<cnt[i];u++){
     int t=to[i][u],j=owner[t];
     if(!j)relax(i,k+1+t,d[i]+w[i][t]);
     else if(j!=i)relax(i,j,d[i]+w[i][t]-w[j][t]);
    }
   }
   for(int t=1;t<=m;t++)if(prefix[t]<high[t])relax(k+t,k+1+t,d[k+t]);
   for(int t=m;t>=1;t--)if(prefix[t]>low[t])relax(k+1+t,k+t,d[k+1+t]);
   for(int t=0;t<=m;t++)if(int i=owner[t])relax(k+1+t,i,d[k+1+t]-w[i][t]);
   if(!update)return false;
   fill(mark,mark+nodes+1,0);
   for(int x=1;x<=k;x++)if(!mark[x]){
    int t=x;
    while(t&&!mark[t])mark[t]=x,t=prev[t];
    if(t&&mark[t]==x){
     int v=t,c=0;
     int next[N];copy_n(slot,k+1,next);
     do{
      int u=prev[v];
      if(u<=k)next[u]=v<=k?slot[v]:v-k-1,++c;
      v=u;
     }while(v!=t);
     ll before=weight();copy_n(next,k+1,slot);
     if(!refresh()||weight()<=before)abort();
     ++cycles;largest=max(largest,c);change+=weight()-before;return true;
    }
   }
  }
  abort();
 }
};
Network model;
}
