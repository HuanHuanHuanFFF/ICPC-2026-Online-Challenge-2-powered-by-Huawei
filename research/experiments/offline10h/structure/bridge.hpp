// Entropic Markov path relaxation. Use before Learn::init, then update snapshot prices.
namespace Bridge {
struct Arc{int j;double v;};
struct Model {
 vector<Arc> adj[N];
 double H[N][N],F[N][N],G[N][N],alpha[N],level[N],mass[N],start[N],finish[N];
 int dyn[N][N],charge[N],initial[N];
 double tau=0.,first=0.,last=0.,worst=0.,spent=0.;
 int arcs=0,updates=0;
 bool ready=false;
 static bool norm(double* f){
  double h=accumulate(f+1,f+n+1,0.);
  if(!isfinite(h)||h<1e-185)return false;
  double d=1./h;
  for(int i=1;i<=n;i++)f[i]*=d;
  return true;
 }
 bool pass(){
  for(int i=1;i<=n;i++)alpha[i]=exp(level[i]),mass[i]=0.;
  for(int t=1;t<=n;t++){
   auto f=F[t];fill(f+1,f+n+1,0.);
   if(t==1)copy_n(start+1,n,f+1);
   else for(int i=1;i<=n;i++)if(double h=F[t-1][i])
     for(auto a:adj[i])f[a.j]+=h*a.v;
   for(int i=1;i<=n;i++)f[i]*=H[t][i]*alpha[i];
   if(!norm(f))return false;
  }
  double z[N];
  for(int t=n;t>=1;t--){
   auto f=G[t];
   if(t==n)copy_n(finish+1,n,f+1);
   else{
    for(int i=1;i<=n;i++)z[i]=G[t+1][i]*H[t+1][i]*alpha[i];
    for(int i=1;i<=n;i++){
     f[i]=0.;if(H[t][i]){
      double v=0.;for(auto a:adj[i])v+=a.v*z[a.j];
      f[i]=v;
     }
    }
   }
   if(!norm(f))return false;
   double v=0.;
   for(int i=1;i<=n;i++)v+=F[t][i]*f[i];
   if(v<1e-185||!isfinite(v))return false;
   double k=1./v;
   for(int i=1;i<=n;i++)mass[i]+=k*F[t][i]*f[i];
  }
  last=worst=0.;
  for(int i=1;i<=n;i++){
   worst=max(worst,abs(mass[i]-1.));last+=abs(mass[i]-1.);
  }
  last/=n;
  return true;
 }
 void update(double rate){
  for(int i=1;i<=n;i++)level[i]=clamp(level[i]-rate*log(max(1.e-8,mass[i])),-7.,7.);
 }
 int qprice(double x)const{return lround(clamp(x*tau,-.8*edgeScale,.8*edgeScale));}
 void prices(){
  double center=accumulate(level+1,level+n+1,0.)/n;
  for(int i=1;i<=n;i++)charge[i]=qprice(.5*(level[i]-center));
  for(int t=1;t<=n;t++){
   double a[N],v=0.,z=0.;
   for(int i=1;i<=n;i++){
    double d=F[t][i]*G[t][i];
    a[i]=d>1e-210?.5*(log(F[t][i])-log(G[t][i])-log(H[t][i])-level[i]):0.;
    v+=a[i]*d;z+=d;
   }
   v/=z;
   for(int i=1;i<=n;i++)dyn[t][i]=F[t][i]*G[t][i]>1.e-210?qprice(a[i]-v):0;
  }
 }
 // Retain each row's strongest arcs, all incumbent arcs and a few best incoming.
 void prepare(double soft,int k,double prior){
  tau=edgeScale*soft;
  int fixed[N]={};
  for(int i=1;i<=n;i++)if(V[i].l==V[i].r)fixed[V[i].l]=i;
  arcs=0;
  for(int i=1;i<=n;i++){
   int lo=Mast::lo[i],hi=Mast::hi[i];
   ll floor=*min_element(Mast::y0[i]+lo,Mast::y0[i]+hi+1);
   for(int t=1;t<=n;t++){
    H[t][i]=0.;
    if(t-1<lo||t-1>hi||(fixed[t]&&fixed[t]!=i))continue;
    double d=(t-ix[i])/max(16.,n*.094);
    double rho=(Mast::y0[i][t-1]-floor)*price*invB/edgeScale;
    H[t][i]=exp(-min(20.,prior*d*d+.30*rho));
   }
   level[i]=0.;adj[i].clear();
  }
  static bitset<N> allow[N],keep[N];
  for(int i=1;i<=n;i++){
   allow[i].reset();keep[i].reset();
   for(int j=0;j<topK[i];j++)allow[i].set(nbr[i][j]);
   if(ix[i]<n)keep[i].set(cur.a[ix[i]+1]);
  }
  auto score=[](int i,int j){return W[i][j]-wk[i][j];};
  for(int i=1;i<=n;i++)for(int side=0;side<2;side++){
   int slot[N],count=0,num=side?k/2:k;
   for(int j=1;j<=n;j++)if(side?allow[j][i]:allow[i][j])slot[count++]=j;
   if(count>num){
    nth_element(slot,slot+num,slot+count,[&](int a,int b){return side?score(a,i)>score(b,i):score(i,a)>score(i,b);});
    count=num;
   }
   for(int h=0;h<count;h++){
    int j=slot[h];if(side)keep[j].set(i);else keep[i].set(j);
   }
  }
  auto weight=[&](int i,int j){return exp(clamp(score(i,j)/tau,-21.,15.));};
  for(int i=1;i<=n;i++){
   start[i]=weight(0,i);finish[i]=weight(i,0);
   for(int j=1;j<=n;j++)if(keep[i][j])adj[i].push_back({j,weight(i,j)}),++arcs;
  }
 }
 bool fit(int rounds=5,double rate=.36){
  for(int s=0;s<rounds;s++){
   if(!pass())return false;
   if(!s)first=last;
   if(s+1<rounds)update(rate);
  }
  prices();
  return true;
 }
} m;
int mode;
int dynamicPrice(int i){return m.ready&&i&&mode>=2&&mode!=6?(mode==5?-1:1)*m.dyn[ix[i]][i]:0;}
void init(){
 double start=cpu();
 if(!mode)return;
 m.prepare(.25,10,mode==7?0.:.44);
 m.ready=m.fit();
 if(m.ready){
  int v[N]={};
  for(int i=1;i<=n;i++){
   v[i]=(mode==4||mode==5||mode==6)?0:m.charge[i];
   m.initial[i]=dynamicPrice(i);
  }
  for(int i=0;i<=n;i++)for(int j=0;j<=n;j++)
    W[i][j]+=v[i]+v[j]+m.initial[i]-m.initial[j];
 }
 m.spent=cpu()-start;
}
void adjust(int* a,int* b){
 if(!m.ready||mode<3||mode==6)return;
 ++m.updates;
 for(int i=1;i<=n;i++){
  int d=m.initial[i]-dynamicPrice(i);a[i]+=d;b[i]-=d;
 }
}
}
