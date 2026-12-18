// Offline only. The original selected candidates, credit table, and RNG are untouched.
namespace Omitted {
double target,record=-1.e100;
ll hidden[3],paid,passed,strong,strict,extra,all,paidTag,canPay,canPass;
Plan item,answer;
inline void proposal(int a,int b,int d,int kind,int threshold,double guard){
 ++hidden[kind];
 int* p=cur.a;
 int x=W[p[a]][p[b+1]],y=W[p[b]][p[d+1]],z=W[p[d]][p[a+1]],weak=min(x,min(y,z));
 if(weak< -Ledger::S/2){
  int zero=0;
  if(Ledger::lift(x,y,z,zero,weak)<0||min(x,min(y,z))< -Ledger::S/2)return;
 }
 ++paid;
 Move q{a,b,b,d};q.eval();
 if(cur.c+q.dc>B)return;
 ++passed;
 if(weak< -Ledger::S/2)++paidTag;
 else{
  int i=kind==0?a:kind==1?d:b,j=kind==0?b:kind==1?a:d,k=kind==0?d:kind==1?b:a;
  int ci=oldW[p[i]],cj=oldW[p[j]],ck=oldW[p[k]];
  int upper=2*(threshold-1)-ci+W[p[j]][p[k+1]]-(cj-cj/2)-(ck-ck/2);
  int raw=x+y+z-ci-cj-ck;
  if(raw>upper)abort();
  double fee=(cur.g*invB)*q.dc;
  canPay+=upper-fee>guard;
  canPass+=raw-fee>guard;
 }
 int g=cur.g+q.dx.g,e=cur.e+q.dx.e;
 double value=(g==0&&n>1?-60.:log(double(max(1,g))))-(cur.c+q.dc)*invB-.000002*e;
 if(value<=target)return;
 ++strong;target=value;
 item=cur;item.g=g;item.e=e;item.c+=q.dc;
 rotate(item.a+a+1,item.a+b+1,item.a+d+1);
 Plan zq=item;zq.assess();
 if(zq.e!=e||zq.g!=g||zq.c!=item.c||zq.value()!=target)abort();
 int at[N]{};
 for(int i=1;i<=n;i++){
  int u=item.a[i];if(u<=0||u>n||at[u]||i<V[u].l||i>V[u].r)abort();
  for(int y:V[u].pre)if(!at[y])abort();
  at[u]=i;
 }
}
void end(double normal,double collected){
 if(target<=max(normal,collected))return;
 ++strict;
 if(target<=bestVal)return;
 ++extra;
 if(target>record){record=target;answer=item;++all;}
}
}
