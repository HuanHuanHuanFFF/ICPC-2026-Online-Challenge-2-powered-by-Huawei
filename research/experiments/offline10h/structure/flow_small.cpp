int main(){
 auto& a=Bridge::m;
 namespace f=Bridge::LocalFlow;
 long long checks=0,updates=0;double err=0.,bound=0.,miss0=0.,missN=0.;
 for(n=2;n<=13;n++)for(int seed=0;seed<50;seed++){
  double k[16][16]={};
  for(int i=1;i<=n;i++){
   a.adj[i].clear();a.start[i]=uni()+.01;a.finish[i]=uni()+.01;
   for(int j=1;j<=n;j++){
    if(i!=j&&pick(3)){
     k[i][j]=pow(10.,6*uni()-3);a.adj[i].push_back({j,k[i][j]});
    }
    a.H[i][j]=i==j||pick(5)?pow(10.,4*uni()-4):0.;
   }
  }
  a.tau=.25*(edgeScale=30000);
  f::initialize(seed%2?.01:1.);
  double prev=1e200,step=0.;
  for(int it=0;it<=50;it++){
   assert(f::pass());
   bound=max(bound,f::dual-prev+step);
   prev=f::dual;step=f::drop;
   if(it==0)miss0+=a.last+f::mismatch;
   if(it==50)missN+=a.last+f::mismatch;
   // Reconstruct complete transition tables independently, including the dense background.
   double dual=0.;
   for(int t=0;t<=n;t++){
    double x[16]={},y[16]={},z=0.;
    for(int i=t?1:0;i<=(t?n:0);i++)for(int j=t<n?1:0;j<=(t<n?n:0);j++){
     double q=t==0?a.start[j]*a.G[1][j]:t==n?a.finish[i]*a.F[n][i]:(k[i][j]+f::eps/n)*a.F[t][i]*a.G[t+1][j];
     x[i]+=q;y[j]+=q;z+=q;checks++;
    }
    dual+=log(z);
    for(int i=1;i<=n;i++){
     if(t)err=max(err,abs(f::R[t][i]-x[i]/z));
     if(t<n)err=max(err,abs(f::L[t+1][i]-y[i]/z));
    }
   }
   for(int i=1;i<=n;i++){
    dual-=2*a.level[i];
    for(int j=1;j<=n;j++)if(a.H[j][i]>0.)
     err=max(err,abs(log(a.F[j][i]*a.G[j][i]/a.H[j][i])-2*a.level[i]));
   }
   err=max(err,abs(dual-f::dual));
   if(it<50)f::update(),++updates;
  }
 }
 printf("600 cases %lld entries %lld updates, max abs %.3e bound violation %.3e mean initial %.6f final %.6f\n",checks,updates,err,bound,miss0/600.,missN/600.);
 assert(err<1e-9&&bound<1e-9);
}
