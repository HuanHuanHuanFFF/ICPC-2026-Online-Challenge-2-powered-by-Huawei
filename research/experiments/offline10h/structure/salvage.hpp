// Only rotations and separated single swaps that already passed the parent scan.
namespace Salvage {
constexpr bool verify=AUDIT_SALVAGE;
int mode,maxRisk;
Plan choice,reserve;
double gate,goal,record;
bool any;
ll feasibleTests,opened,raised,localHits,globalHits,records,fromFilter,fromSwap,stepsToHit;
bool nearFilter;
void init(){
 maxRisk=0;
 for(int i=0;i<=n;i++)for(int j=0;j<=n;j++)maxRisk=max(maxRisk,E[i][j].e);
 record=bestVal;reserve=best;
}
void start(double origin){
 goal=(mode>=3||verify)?origin:bestVal;any=false;
}
inline void prepare(){
 if(!mode)return;
 gate=cur.g?cur.g*(goal-cur.value())-abs(price-cur.g)*.000008*maxRisk-5.:-1.e100;
 if constexpr(verify)nearFilter=false;
}
[[gnu::noinline]]void hit(int a,int b,int c,int d,ll fee,int raw,bool pass){
 Move q{a,b,c,d};q.eval();
 if constexpr(verify){
  if(q.dc!=fee||cur.c+q.dc>B||abs(raw-(q.dx.g-.000002*price*q.dx.e))>(b==c?3.:4.)+.01)abort();
 }
 int g=cur.g+q.dx.g,e=cur.e+q.dx.e;
 double v=(g==0&&n>1?-60.:log(double(max(1,g))))-(cur.c+q.dc)*invB-.000002*e;
 if(v<=goal)return;
 if constexpr(verify){if(!pass)abort();}
 goal=v;any=true;++raised;
 choice=cur;
 if(b==c)rotate(choice.a+a+1,choice.a+b+1,choice.a+d+1);
 else swap(choice.a[b],choice.a[d]);
 choice.g=g;choice.e=e;choice.c+=q.dc;
 if constexpr(verify){
  if(nearFilter)++fromFilter;
  if(b!=c)++fromSwap;
  Plan p=choice;p.assess();
  if(p.c!=choice.c||p.g!=choice.g||p.e!=choice.e||p.c>B||p.value()!=goal)abort();
  int at[N]={};
  for(int i=1;i<=n;i++){
   int x=p.a[i];
   if(x<=0||x>n||at[x]||i<V[x].l||i>V[x].r)abort();
   at[x]=i;for(int y:V[x].pre)if(!at[y])abort();
  }
 }
}
inline void offer(int a,int b,int c,int d,ll fee,int raw,double coeff){
 if(!mode)return;
 bool pass=raw-fee*coeff>gate;
 if constexpr(verify)++feasibleTests;
 if(pass)++opened;
 if(pass||verify)hit(a,b,c,d,fee,raw,pass);
}
void finish(Plan& keep,double& peak,int& changed,int& lo,int& hi){
 if(!any||goal<=peak)return;
 ++localHits;
 if(goal>bestVal)++globalHits;
 if constexpr(verify){
  if(goal>record&&goal>bestVal){++records;stepsToHit=steps;record=goal;reserve=choice;}
  return;
 }
 if(mode==4)return;
 if(goal>bestVal){best=choice;bestVal=goal;}
 if(mode>=2){
  peak=goal;keep=choice;changed=max(1,changed);lo=0;hi=n;
 }
}
}
