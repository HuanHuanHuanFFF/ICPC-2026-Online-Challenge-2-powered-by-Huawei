int main(){
 read();
 auto& a=Calendar::model;
 static double logscale=100./(Q+100000.*(n-1));
 for(int stage=0;stage<3;stage++){
  Plan p;
  for(int i=1;i<=n;i++)p.a[i]=Input::read();
  p.assess();
  for(int len=1;len<=3;len++)for(int rep=0;rep<6;rep++){
   int cap=rep%2?128:45;
   if(!a.begin(p,len,cap))continue;
   for(int radius:{0,2}){
    copy_n(a.home+1,a.k,a.slot+1);
    double tm=cpu();
    if(!a.prepare(radius))abort();
    double score=0,lin=0,error=0;
    int growth=0,real=0,bad=0,active=0,holes=0;
    while(a.augment()){
     Plan q;a.materialize(q);
     ll area=a.audit(q);
     if(q.c>B){++bad;continue;}
     double d=logscale*(exp(q.value())-exp(p.value()));
     double t=(q.g-p.g-p.g*((q.c-p.c-area*.5)*invB+.000002*(q.e-p.e)))/p.g;
     if(d>1e-10)++real;
     if(d>score) {
      score=d;
      lin=100*t*exp(p.value())/(Q+100000.*(n-1));
      error=.5*area*invB*exp(p.value())*logscale;
      active=holes=0;
      for(int i=1;i<=a.k;i++)active+=a.slot[i]!=a.home[i];
      for(int i=0;i<=a.m;i++)holes+=a.owner[i]&&!a.origin[i];
     }
     if(a.cycles>300)abort();
    }
    printf("%d %d %d %d %d %d %d %d %d %d %d %d %d %.10f %.10f %.10f %.5f\n",stage,len,rep,radius,a.k,a.cycles,a.largest,a.scans,a.iterations,real,bad,active,holes,score,lin,error,cpu()-tm);
   }
  }
 }
}
