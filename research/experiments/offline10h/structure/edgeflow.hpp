// Edge entropy relaxation. Layer sums are normalized exactly, without evaluating a long product.
namespace LocalFlow {
double L[N][N],R[N][N],eps,dual,drop,mismatch;
int nround;
void initialize(double base){
 eps=base;
 for(int i=1;i<=n;i++){
  m.level[i]=0.;
  for(int t=1;t<=n;t++)m.F[t][i]=m.G[t][i]=sqrt(m.H[t][i]);
 }
}
bool pass(){
 double score=0.,mass=0.;
 auto norm=[&](double* x,double* y){
  double z=accumulate(x+1,x+n+1,0.);
  if(!isfinite(z)||!(z>1.e-220))return false;
  score+=log(z);
  double v=1./z;
  for(int i=1;i<=n;i++)x[i]*=v;
  if(y)for(int i=1;i<=n;i++)y[i]*=v;
  return true;
 };
 for(int i=1;i<=n;i++)L[1][i]=m.G[1][i]*m.start[i],R[n][i]=m.F[n][i]*m.finish[i];
 if(!norm(L[1],nullptr)||!norm(R[n],nullptr))return false;
 for(int t=1;t<n;t++){
  auto x=m.F[t],y=m.G[t+1],r=R[t],l=L[t+1];
  double a=accumulate(x+1,x+n+1,0.)*eps/n;
  double b=accumulate(y+1,y+n+1,0.)*eps/n;
  fill(l+1,l+n+1,a);
  for(int i=1;i<=n;i++){
   double q=x[i];r[i]=0.;
   if(q>0){
    double u=b;
    for(auto e:m.adj[i]){
     u+=e.v*y[e.j];l[e.j]+=e.v*q;
    }
    r[i]=q*u;
   }
  }
  for(int j=1;j<=n;j++)l[j]*=y[j];
  if(!norm(r,l))return false;
 }
 dual=score-2.*accumulate(m.level+1,m.level+n+1,0.);
 m.last=m.worst=mismatch=drop=0.;
 for(int i=1;i<=n;i++){
  double a=0.,s=0.;
  for(int t=1;t<=n;t++)if(m.H[t][i]>0.){
   double l=L[t][i],r=R[t][i];
   if(!(l>0.)||!(r>0.))return false;
   double x=sqrt(l*r);
   a+=x;s+=.5*(l+r);mismatch+=abs(l-r);
   drop+=.5*(l+r)-x;
  }
  if(!(a>0.)||!isfinite(a))return false;
  m.mass[i]=a;drop+=a-1.-log(a);
  m.last+=abs(s-1.);m.worst=max(m.worst,abs(s-1.));
 }
 m.last/=n;mismatch/=n;
 return isfinite(dual)&&isfinite(drop);
}
void update(){
 for(int i=1;i<=n;i++){
  double inv=1./m.mass[i];m.level[i]-=.5*log(m.mass[i]);
  for(int t=1;t<=n;t++)if(m.H[t][i]>0.){
   double l=L[t][i],r=R[t][i],x=sqrt(l*r)*inv;
   m.F[t][i]*=sqrt(x/r);m.G[t][i]*=sqrt(x/l);
  }
 }
}
void prices(){
 double average=accumulate(m.level+1,m.level+n+1,0.)/n;
 for(int i=1;i<=n;i++)m.charge[i]=m.qprice(m.level[i]-average);
 for(int t=1;t<=n;t++){
  double v[N]={},center=0.;
  for(int i=1;i<=n;i++)if(m.H[t][i]>0.){
   v[i]=.5*log(m.F[t][i]/m.G[t][i]);
   center+=.5*(L[t][i]+R[t][i])*v[i];
  }
  for(int i=1;i<=n;i++)m.dyn[t][i]=m.H[t][i]>0.?m.qprice(v[i]-center):0;
 }
}
bool fit(int steps=5,double leak=.12){
 initialize(leak);
 double bound=1e100;
 for(int t=0;t<steps;t++){
  if(!pass())return false;
  if(dual>bound+1e-7)abort();
  if(t==0)m.first=m.last;
  bound=dual-drop;
  if(t+1<steps)update();
 }
 prices();return true;
}
}
