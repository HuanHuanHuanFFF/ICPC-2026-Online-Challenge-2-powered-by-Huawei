// Exhaustive feasible placements for the restricted linear model. All rows optional old slots.
int main(){
 auto& a=Calendar::model;
 int cases=0,changed=0,open=0,multi=0,remainders=0;
 ll count=0,leaf=0;
 for(n=1;n<=10;n++)for(int e=0;e<260;e++){
  Q=10000*n;Cbase=10000+n;B=10000000;invB=1./B;
  Plan p;
  for(int i=1;i<=n;i++){
   V[i]=Node{};p.a[i]=i;
   V[i].l=e%2?1+pick(i):1;V[i].r=e%2?i+pick(n+1-i):n;
   V[i].o=pick(1000);V[i].p=e%3?1+pick(250):1;
   if(e%3==0)V[i].o=9;
   for(int j=1;j<=n;j++)E[i][j]={pick(100001),pick(1001)};
   for(int j=1;j<i;j++)if(e%4&&pick(12)==0)V[j].suc.push_back(i),V[i].pre.push_back(j);
  }
  p.assess();
  int len=1+pick(min(n,3));
  if(!a.begin(p,len,1+pick(n)))abort();
  if(!a.prepare(pick(4)))abort();
  ll maximum=Calendar::Network::NEG,old=a.weight();int bestFree=-1;
  int used[N]={};
  auto rec=[&](auto&& f,int i)->void{
   if(i<=a.k){
    for(int v=0;v<a.cnt[i];v++){
     int t=a.to[i][v];if(used[t])continue;
     used[t]=1;a.slot[i]=t;f(f,i+1);used[t]=0;
    }
    return;
   }
   ++count;
   if(!a.refresh())return;
   ++leaf;Plan q;a.materialize(q);
   ll area=a.audit(q);
   if(e%3==0&&area)abort();
   remainders+=area!=0;
   if(a.weight()>maximum)maximum=a.weight();
  };
  rec(rec,1);copy_n(a.home+1,a.k,a.slot+1);if(!a.refresh())abort();
  while(a.augment()){Plan q;a.materialize(q);a.audit(q);}
  if(a.weight()!=maximum||a.change!=maximum-old)abort();
  if(a.change>0){
   ++changed;multi+=a.largest>=2;
   for(int t=0;t<=a.m;t++)if(a.owner[t]&&!a.origin[t]){open++;break;}
  }
  ++cases;
 }
 printf("%d cases %lld assignments %lld feasible %d improved %d multi %d new slots %d nonzero area\n",cases,count,leaf,changed,multi,open,remainders);
}
