// Exact probability of touching the same vertex two transitions later in the relaxed law.
// Prefix and suffix are independently scaled at each layer, so use the matching two-step denominator.
double repeatMass(){
 auto& a=Bridge::m;
 static double K[N][N];double answer=0.;
 for(int i=1;i<=n;i++){
  fill(K[i]+1,K[i]+n+1,0.);
  for(auto e:a.adj[i])K[i][e.j]=e.v;
 }
 for(int t=2;t<n;t++){
  double x[N]={},y[N]={},h[N],v[N],top=0.,bottom=0.;
  for(int i=1;i<=n;i++){
   h[i]=a.H[t][i]*a.alpha[i];
   v[i]=a.H[t+1][i]*a.alpha[i]*a.G[t+1][i];
   for(auto e:a.adj[i])x[e.j]+=a.F[t-1][i]*e.v;
  }
  for(int i=1;i<=n;i++)for(auto e:a.adj[i]){
   y[i]+=e.v*v[e.j];
   top+=a.F[t-1][i]*e.v*h[e.j]*K[e.j][i]*v[i];
  }
  for(int i=1;i<=n;i++)bottom+=x[i]*h[i]*y[i];
  if(!(bottom>0))abort();
  answer+=top/bottom;
 }
 return answer;
}
