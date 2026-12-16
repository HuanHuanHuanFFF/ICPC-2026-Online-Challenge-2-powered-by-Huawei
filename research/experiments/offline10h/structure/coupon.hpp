namespace Calendar {
struct Entry {
 int piv,next,changed,moves,opens,cycles;
 double raw,est,worst,two;Plan p;
};
inline double weak(int x,int y){
 return clamp(double(-W[x][y]),0.,3.*edgeScale);
}
bool propose(int first,int length,int num,int rad,double alpha,double gamma,double sigma,Entry& a){
 auto& z=model;
 if(!z.begin(cur,length,num,nullptr,first)||!z.prepare(rad,1.,sigma))return false;
 int u=1;while(u<=z.k&&z.cargo[u].start!=first)u++;
 if(u>z.k||z.cnt[u]<2)return false;
 int t=z.home[u],end=cur.a[first+length-1];
 auto debt=[&](int i,int h){
  int pos=z.cargo[i].start;
  return max(weak(z.b[h],cur.a[pos]),weak(cur.a[pos+length-1],z.b[h+1]));
 };
 for(int k=0;k<z.cnt[u];k++){
  int h=z.to[u][k];
  if(h!=t)z.w[u][h]+=llround(16.*alpha*debt(u,h));
 }
 double empty=weak(z.b[t],z.b[t+1]);
 for(int i=1;i<=z.k;i++)if(i!=u&&z.w[i][t]!=Network::NEG)
  z.w[i][t]+=llround(16.*gamma*(debt(i,t)-empty));
 z.w[u][t]-=llround(16.*edgeScale*20.);
 double high=-1e100;
 while(z.cycles<10&&z.augment()){
  if(z.slot[u]==t)continue;
  Plan p;z.materialize(p);
#ifdef CALENDAR_ASSERT
  z.audit(p);
#endif
  if(p.c>B)continue;
  int succ[N];
  for(int i=0;i<=n;i++)succ[cur.a[i]]=cur.a[i+1];
  double worst=-1,two=-1;int k1=-1,k2=-1,count=0;
  for(int i=0;i<=n;i++)if(succ[p.a[i]]!=p.a[i+1]){
   ++count;
   double cost=weak(p.a[i],p.a[i+1]);
   if(cost>worst)two=worst,k2=k1,worst=cost,k1=i;
   else if(cost>two)two=cost,k2=i;
  }
  if(k2<0||count>120)continue;
  double raw=(p.value()-cur.value())*cur.g/edgeScale;
  double est=raw+(worst+.68*two)/edgeScale;
  if(est>high){
   high=est;
   int moves=0,gaps=0;
   for(int i=1;i<=z.k;i++)moves+=z.slot[i]!=z.home[i];
   for(int h=0;h<=z.m;h++)gaps+=z.owner[h]&&!z.origin[h];
   a={k1,k2,count,moves,gaps,z.cycles,raw,est,worst/edgeScale,two/edgeScale,p};
  }
 }
 return high>-1e90;
}
}
