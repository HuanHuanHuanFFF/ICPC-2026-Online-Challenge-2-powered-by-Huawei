int main(){
 read();Trim::run();lists(Q+n*85000.);
 for(int i=1;i<=n;i++)cur.a[i]=Input::read();
 int pos[N]={};
 for(int t=1;t<=n;t++)pos[Input::read()]=t;
 cur.assess();reset();initW();
 auto& a=Bridge::m;
 namespace f=Bridge::LocalFlow;
 for(int mode=0;mode<6;mode++){
  double start=cpu();
  a.prepare(mode==1?.15:.25,mode==2?18:9,mode==3?0.:.44);
  if(!f::fit(mode==4?12:5,mode==5?1.5:.12)){
   printf("%d 0\n",mode);continue;
  }
  double dt=cpu()-start;
  double mu=0.,dyn=0.,drift=0.,leak=0.,mae=0.;
  for(int i=1;i<=n;i++){
   double den=0.,value=0.;
   for(int t=1;t<=n;t++){
    double v=.5*(f::R[t][i]+f::L[t][i]);
    den+=v;value+=v*t;
   }
   mae+=abs(value/den-pos[i]);
   mu+=abs(a.charge[i]);dyn+=abs(a.dyn[ix[i]][i]);drift+=abs(a.dyn[ix[i]][i]-a.dyn[pos[i]][i]);
  }
  for(int t=1;t<n;t++){
   auto x=a.F[t],y=a.G[t+1];
   double e=accumulate(x+1,x+n+1,0.)*accumulate(y+1,y+n+1,0.)*f::eps/n;
   double s=0.;
   for(int i=1;i<=n;i++)if(x[i]>0)for(auto q:a.adj[i])s+=x[i]*q.v*y[q.j];
   leak+=e/(s+e);
  }
  printf("%d 1 %.5f %d %.7f %.7f %.7f %.7f %.7f %.7f %.7f %.7f %.7f\n",mode,dt,a.arcs,a.first,a.last,a.worst,f::mismatch,mu/n/edgeScale,dyn/n/edgeScale,drift/n/edgeScale,mae/n,leak/(n-1));
 }
}
