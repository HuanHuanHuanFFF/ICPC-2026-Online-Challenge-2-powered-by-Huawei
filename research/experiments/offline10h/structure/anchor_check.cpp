// In-memory synthetic checks. Use the solver's Plan::assess and exhaustive completion.
int main(){
 using namespace Anchors;
 unsigned s=169711u;
 auto randu=[&](int lim){s^=s<<13;s^=s>>17;s^=s<<5;return int(s%lim);};
 int cases=0,legal=0,exacts=0,wins=0,evals=0;
 for(int rep=0;rep<2200;rep++){
  int m=2+randu(6);n=2*m-1;
  Q=18000*n;Cbase=123;
  int ax=40+randu(41),ay=30+randu(41),u1=randu(7)-3,u2=randu(7)-3;
  for(int i=1;i<=n;i++){
   V[i]=Node{};
   int shift=randu(11);
   V[i].o=i%2?ax+u1*shift:randu(120);
   V[i].p=i%2?ay+u2*shift:randu(120)+1;
   Cbase+=7*V[i].p+V[i].o;
   V[i].l=i%2?1+randu(i):i;V[i].r=i%2?i+randu(n+1-i):i;
   // Keep all odd positions structurally mobile.
   if(V[i].l==V[i].r&&i%2)V[i].l=1,V[i].r=n;
   for(int j=1;j<=n;j++)E[i][j]={randu(100001),randu(1001)};
   for(int j=1;j<i;j++)if(rep%3&&randu(20)==0)V[j].suc.push_back(i),V[i].pre.push_back(j);
  }
  Plan p;
  for(int i=1;i<=n;i++)p.a[i]=i;
  p.assess();B=p.c+randu(100000);invB=1./B;
  assert(setup());Plan z;
  assert(minimize(p,z));
  I mx=0;
  int jobs[N];for(int i=0;i<m;i++)jobs[i]=2*i+1;
  double best=p.value();
  do{
   ++evals;
   Plan t=p;
   int pos[N];
   for(int i=0;i<m;i++)t.a[2*i+1]=jobs[i];
   for(int i=1;i<=n;i++)pos[t.a[i]]=i;
   bool ok=true;
   for(int i=1;i<=n;i+=2){
    if(pos[i]<V[i].l||pos[i]>V[i].r)ok=false;
    for(int j:V[i].pre)if(!(j%2)&&pos[i]<=j)ok=false;
    for(int j:V[i].suc)if(!(j%2)&&pos[i]>=j)ok=false;
   }
   if(!ok)continue;
   t.assess();
   I value=I(p.g)*(I(p.c-t.c)*500000+I(p.e-t.e)*B)+I(t.g-p.g)*B*500000;
   mx=max(mx,value);
   if(valid(t)){++legal;best=max(best,t.value());}
  }while(next_permutation(jobs,jobs+m));
  assert(mx==difference);double before=p.value();
  bool proof=solve(p,1.e8);
  assert(valid(p)&&p.value()>=before-1e-12);
  if(proof){++exacts;assert(abs(p.value()-best)<1.e-10);}
  wins+=p.value()>before+1.e-12;cases++;
 }
 printf("%d cases %d permutations %d legal %d exact %d improving\n",cases,evals,legal,exacts,wins);
}
