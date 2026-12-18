int main(){
 read();Trim::run();lists(Q+n*85000.);
 for(int i=1;i<=n;i++)cur.a[i]=Input::read();
 int pos[N]={};for(int i=1;i<=n;i++)pos[Input::read()]=i;
 cur.assess();reset();initW();auto& a=Bridge::m;
 for(int arm=0;arm<9;arm++){
  double start=cpu();
  double temp=arm==2?.35:.25;
  int k=10;
  a.prepare(temp,k,.44);
  bool nb=arm>=1&&arm<=4;
  if(arm>=5)a.jump(arm==6?.08:arm==7?.4:.005);
  double eta=arm==3||arm==4||arm==8?.12:.36;
  int rounds=arm==4||arm==8?11:5;
  bool ok=nb?Bridge::back.fit(rounds,eta):a.fit(rounds,eta);
  double dt=cpu()-start;
  if(!ok){printf("%d 0\n",arm);continue;}
  int C=0;double g=0.,price=0.,delta=0.,maxm=0.,md=0.;
  for(int i=1;i<=n;i++){
   g+=abs(a.dyn[ix[i]][i]);price+=abs(a.charge[i]);delta+=abs(a.dyn[ix[i]][i]-a.dyn[pos[i]][i]);
   C+=a.mass[i]<.1;
   md+=max(0.,a.mass[i]-1.);
   maxm=max(maxm,a.mass[i]);
  }
  printf("%d 1 %.6f %d %d %.7f %.7f %.7f %.7f %d %.7f %.7f %.7f %.7f\n",arm,dt,a.arcs,nb?Bridge::back.width-1:0,a.first,a.last,a.worst,maxm,C,md/n,g/n/edgeScale,price/n/edgeScale,delta/n/edgeScale);
 }
}
