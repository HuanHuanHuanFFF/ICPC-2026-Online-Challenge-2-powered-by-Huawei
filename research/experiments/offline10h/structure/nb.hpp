// Memory split: only a pair of reciprocal arcs can overlap the exclusion at a junction.
struct Back {
 struct Pair{int i,j;double w;int id,rev;};
 vector<Pair> two;
 vector<Arc> one[N];
 vector<double> cache;
 int width;
 void open(){
  two.clear();width=1;
  static short id[N][N];
  for(int i=1;i<=n;i++){
   one[i].clear();fill(id[i]+1,id[i]+n+1,0);
   for(auto a:m.adj[i])id[i][a.j]=-1;
  }
  for(int i=1;i<=n;i++)for(auto a:m.adj[i]){
   if(id[a.j][i])id[i][a.j]=width++;
   else one[i].push_back(a);
  }
  for(int i=1;i<=n;i++)for(auto a:m.adj[i])if(id[i][a.j]>0)
   two.push_back({i,a.j,a.v,id[i][a.j],id[a.j][i]});
  cache.resize((n+1)*width);
 }
 bool pass(){
  for(int i=1;i<=n;i++)m.alpha[i]=exp(m.level[i]),m.mass[i]=0.;
  double h[N],hs[N],v[N],overlap[N];
  for(int t=1;t<=n;t++){
   auto f=m.F[t],p=m.F[t-1],a=cache.data()+(t-1)*width,b=a+width;
   fill(f+1,f+n+1,0.);
   if(t==1){
    copy_n(m.start+1,n,f+1);fill(b,b+width,0.);
   }else{
    for(int i=1;i<=n;i++)if(p[i])for(auto e:one[i])f[e.j]+=p[i]*e.v;
    for(auto e:two){
     double q=max(0.,p[e.i]-a[e.rev])*e.w;
     b[e.id]=q;f[e.j]+=q;
    }
   }
   double z=0.;
   for(int i=1;i<=n;i++){
    h[i]=m.H[t][i]*m.alpha[i];f[i]*=h[i];z+=f[i];
   }
   if(!(z>1e-185)||!isfinite(z))return false;
   double r=1./z;
   for(int i=1;i<=n;i++)f[i]*=r,h[i]*=r;
   for(auto e:two)b[e.id]*=h[e.j];
  }
  vector<double> l(width),r(width);
  for(int t=n;t>=1;t--){
   auto f=m.F[t],g=m.G[t],next=m.G[t+1],a=cache.data()+t*width;
   fill(overlap+1,overlap+n+1,0.);
   if(t==n)copy_n(m.finish+1,n,g+1);
   else{
    for(int i=1;i<=n;i++)h[i]=m.H[t+1][i]*m.alpha[i],hs[i]=next[i]*h[i];
    for(int i=1;i<=n;i++){
     double z=0.;
     if(m.H[t][i])for(auto e:one[i])z+=e.v*hs[e.j];
     g[i]=z;
    }
    for(auto e:two){
     double q=m.H[t][e.i]?e.w*h[e.j]*max(0.,next[e.j]-r[e.rev]):0.;
     l[e.id]=q;g[e.i]+=q;overlap[e.i]+=a[e.rev]*q;
    }
   }
   double z=0.,total=0.;
   for(int i=1;i<=n;i++)z+=g[i],total+=(v[i]=max(0.,f[i]*g[i]-overlap[i]));
   if(!(z>1e-185&&total>1e-185)||!isfinite(z)||!isfinite(total))return false;
   z=1./z;total=1./total;
   for(int i=1;i<=n;i++)g[i]*=z,m.mass[i]+=v[i]*total;
   for(double& d:l)d*=z;
   l.swap(r);
  }
  m.last=m.worst=0.;
  for(int i=1;i<=n;i++)m.worst=max(m.worst,abs(m.mass[i]-1.)),m.last+=abs(m.mass[i]-1.);
  m.last/=n;
  return true;
 }
 bool fit(int rounds=5,double rate=.36){
  open();
  for(int s=0;s<rounds;s++){
   if(!pass())return false;
   if(!s)m.first=m.last;
   if(s+1<rounds)m.update(rate);
  }
  m.prices();
  return true;
 }
} back;
