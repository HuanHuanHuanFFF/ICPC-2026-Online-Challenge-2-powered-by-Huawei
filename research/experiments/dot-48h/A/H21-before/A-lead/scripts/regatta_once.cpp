// A H21. Standalone REGATTA reference check; not a contest solution.
#include "../regatta_reference.hpp"
#include <cstdio>
#include <numeric>
#include <cstdlib>
#include <sys/resource.h>
using namespace cf_regatta_v0;
using namespace std;
int fail=0,cases=0,cyclic=0,strict=0,dp=0,dm=0,tight=0;
void ck(bool ok,int line) {if(!ok && ++fail<=10)printf("FAIL line %d case %d\n",line,cases);}
#define CK(X) ck(bool(X),__LINE__)
Instance make(int n) {
 Instance d; d.n=n; d.initial=1;d.quality_milli=40000;d.budget=1000000000000000LL;
 d.O=d.p=d.q=Order(n,1); d.S=d.R=vector<Order>(n, Order(n,0));
 d.left=Order(n,0);d.right=Order(n,n-1);return d;
}
Order id(int n){Order x(n);iota(x.begin(),x.end(),0);return x;}
Order pos(const Order& P){Order a(P.size());for(int i=0;i<int(P.size());++i)a[P[i]]=i;return a;}
struct Eval{I c,h,r; Real v;};
Eval verify(const Instance& d,Order P){
 auto idx=P; sort(idx.begin(),idx.end()); if(idx!=id(d.n)){CK(false);return {};}
 auto a=pos(P); for(auto [i,j]:d.dag) CK(a[i]<a[j]);
 Eval e{0,d.quality_milli,0,0};
 for(int i=0;i<d.n;++i) {
   CK(a[i]>=d.left[i] && a[i]<=d.right[i]);
   e.c+=d.initial*d.p[i]+I(d.O[i])*d.q[i];
   for(int j=0;j<d.n;++j) if(a[j]>a[i]) {
    e.c+=I(d.O[i])*d.p[j];
    if(a[j]==a[i]+1) {e.h+=d.S[i][j];e.r+=d.R[i][j];}
   }
 }
 CK(e.h>0 && e.c<=d.budget);
 e.v=logl((long double)e.h)-e.r/500000.L-(long double)e.c/d.budget;return e;
}
Result test(const Instance& d,const Order& P,const Order& Q,vector<Order> donors,bool all) {
 ++cases; Options o;o.all_common_rows=all;
 auto z=blend(d,P,Q,donors,o);
 if(z.status!=Status::proposal){if(fail<10)printf("status=%d ",(int)z.status);CK(false);return z;}
 auto a=verify(d,P),b=verify(d,Q),p=verify(d,z.proposal),q=verify(d,z.best);
 auto check=[](Eval e,Measurement s){ CK(s.valid&&s.cost==e.c&&s.quality_milli==e.h&&s.risk_milli==e.r&&fabsl(e.v-s.objective)<1e-12L);};
 check(p,z.proposal_value);check(q,z.best_value);
 CK(z.table_cost<=d.budget && p.c<=z.table_cost && p.v+1.e-11L>=z.unrounded_lower);
 CK(z.unrounded_lower+1.e-8L>=max(a.v,b.v)); CK(fabsl(q.v-max({a.v,b.v,p.v}))<1.e-12L);
 if(all){auto x=pos(P),y=pos(Q),t=pos(z.proposal);
 for(int i=0;i<d.n;i++)for(int j=0;j<d.n;j++)if(x[i]<x[j]&&y[i]<y[j])CK(t[i]<t[j]);}
 cyclic+=z.cyclic;strict+=q.v>max(a.v,b.v)+1.e-9L;dp+=z.donor_paid;dm+=z.donor_fines;tight+=(d.budget==max(a.c,b.c));return z;
}
unsigned seed=32145977;unsigned rnd(unsigned m){seed^=seed<<13;seed^=seed>>17;seed^=seed<<5;return seed%m;}
int main(){
 setbuf(stdout,nullptr);
 auto d=make(4);d.budget=14;Order a=id(4),b{3,2,1,0},h{2,0,3,1};
 for(auto P:{a,b,h})for(int i=0;i<3;++i)d.S[P[i]][P[i+1]]=P==h?100000:1000;
 auto z=test(d,a,b,{h,h},false);CK(z.proposal==h&&z.donor_paid==3&&z.donor_signatures==3);
 printf("strict4 status=%d H=%lld fee=%lld paid=%d lower=%.12Lf true=%.12Lf\n",(int)z.status,(long long)z.best_value.quality_milli,(long long)z.best_value.cost,z.donor_paid,z.unrounded_lower,z.best_value.objective);
 Options o;o.max_flow_scans=1;CK(blend(d,a,b,{},o).status==Status::limited);o=Options{};o.max_forward_edges=1;CK(blend(d,a,b,{},o).status==Status::limited);
 CK(blend(d,a,a).status==Status::identical);CK(blend(d,a,{1,1,3,0}).status==Status::bad_parent);
 d.budget--;CK(blend(d,a,b).status==Status::bad_parent);d.budget=14;d.p[0]=0;CK(blend(d,a,b).status==Status::bad_input);
 printf("guards=6 cumulative_fail=%d\n",fail);
 d=make(6); d.O={0,50000,1,12500,3456,11};d.p={10000,1,9999,9999,67,14};
 int cycles=0,lower=0;
 for(int m=0;m<32768;++m){
   detail::Pivot pp(d);int k=0;I table=0;
   for(int i=0;i<6;i++){table+=d.p[i]*d.initial+d.O[i]*d.q[i];for(int j=i+1;j<6;j++){
    int u=i,v=j;if((m>>k++)&1)swap(u,v);pp.put(u,v);table+=I(d.O[u])*d.p[v];}}
   bool cyclicFlag=false;auto out=pp.solve(cyclicFlag);
   auto e=verify(d,out); CK(e.c<=table); cycles+=cyclicFlag;lower+=e.c<table;
 }
 CK(cycles==32768-720);printf("pivots6=32768 cyclic=%d lower=%d cumulative_fail=%d\n",cycles,lower,fail);
 int linked=0,base0=0,one=0,two=0,debts=0;
 auto P=id(4);
 do {auto Q=id(4);do {if(P==Q)continue;
  auto x=pos(P),y=pos(Q);d=make(4);
  int mode=rnd(4);d.quality_milli=mode?rnd(100000)+1:0;base0+=!mode;
  for(int i=0;i<4;++i){ d.p[i]=1+rnd(10000);d.O[i]=rnd(50001);d.q[i]=1+rnd(10000);
   d.left[i]=min(x[i],y[i]); d.right[i]=max(x[i],y[i]);
   for(int j=0;j<4;j++){
    if(x[i]<x[j]&&y[i]<y[j]&&rnd(2))d.dag.emplace_back(i,j);
    d.S[i][j]=(mode==1||mode==2&&x[j]==x[i]+1)?0:1+rnd(100000);
    d.R[i][j]=rnd(1001);
   }}
  linked+=!d.dag.empty();one+=mode==2;two+=mode==1;
  auto cp=verify(d,P).c,cq=verify(d,Q).c;
  d.budget=max(cp,cq); I high=cp;
  for(int i=0;i<4;++i)for(int j=0;j<4;++j)if(x[i]<x[j]&&y[i]>y[j]) high+=max<I>(0,I(d.O[j])*d.p[i]-I(d.O[i])*d.p[j]);
  debts+=high>d.budget;
  for(bool all:{false,true})test(d,P,Q,{h,h,Q,P},all);
 }while(next_permutation(Q.begin(),Q.end()));}while(next_permutation(P.begin(),P.end()));
 printf("parents4=552 x2 linked=%d base0=%d zeroP=%d zeroPQ=%d borrow=%d cumulative_fail=%d\n",linked,base0,one,two,debts,fail);
 d=make(500);d.initial=200000;d.quality_milli=50000000;P=id(500);auto Q=P;
 for(int i=0;i<500;++i){d.O[i]=50000;d.p[i]=d.q[i]=10000;d.left[i]=i&~1;d.right[i]=i|1;
 if(i>=2)d.dag.emplace_back(i-2,i);if(i&1)swap(Q[i],Q[i-1]);
 for(int j=0;j<500;++j){d.S[i][j]=rnd(100001);d.R[i][j]=rnd(1001);}}
 d.budget=verify(d,P).c;z=test(d,P,Q,{},false);
 printf("sparse500 nFree=%d edges=%d nodes=%d scans=%lld fee=%lld\n",z.free_pairs,z.forward_edges,z.nodes,(long long)z.flow_scans,(long long)z.table_cost);
 rusage u{}; getrusage(RUSAGE_SELF,&u);
 printf("blend=%d strict=%d cyclic=%d paid=%d fine=%d tight=%d rssKiB=%ld FAILURES=%d\n",cases,strict,cyclic,dp,dm,tight,u.ru_maxrss,fail);
 return fail?1:0;
}

