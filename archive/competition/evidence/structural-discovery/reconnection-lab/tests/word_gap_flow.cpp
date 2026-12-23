#include "../src/WordGapFlow.hpp"
using namespace std;
using word_gap_flow::I;
using word_gap_flow::inf;
int main(){
 mt19937 R(841305771);
 long long original=0,realShapes=0,abstract=0,opt=0,branches=0,cuts=0,phase=0,sparse=0,aug=0,wrong=0,exact=0;
 for(int u=0;u<3900;++u){
  int n=4+R()%5;
  ownedprobe::Input g;g.n=n;g.B=1e15;g.O.resize(n+1);g.P.resize(n+1);g.lo.resize(n+1,1);g.hi.resize(n+1,n);
  g.S.resize((n+1)*(n+1));g.R=g.S;
  vector<int>A(n),Y;
  iota(A.begin(),A.end(),1);Y=A;shuffle(Y.begin(),Y.end(),R);
  int a=0,k=1+R()%min(3,n-1);std::vector<std::vector<int>>W;
  for(int j=0;j<k;++j){
   int d=1+int(R()%max(1,min(3,n-a-(k-1-j))));
   W.emplace_back(Y.begin()+a,Y.begin()+a+d);a+=d;
  }
  assert(a<=n);
  vector<int>who(n+1,-1),pos(n+1,-1);
  for(int j=0;j<k;++j)for(int i=0;i<int(W[j].size());++i)who[W[j][i]]=j,pos[W[j][i]]=i;
  for(int i=1;i<=n;++i){
   g.O[i]=R()%31;g.P[i]=1+R()%16;
   if(u%4==1&&who[i]<0)g.O[i]=2*g.P[i];
   g.Cbase+=g.O[i]+g.P[i];
   if(u%3!=0){g.lo[i]=max(1,i-int(R()%n));g.hi[i]=min(n,i+int(R()%n));}
   if(u%5!=0)for(int j=1;j<i;++j)if(R()%10==0)g.arcs.emplace_back(j,i);
  }
  I seed=ownedprobe::full(g,A).c;
  g.B=seed+((u%5==0)?1000000:int(R()%170));
  rootless_word::Model M(g);assert(M.ok);
  word_gap_flow::Model F(M,W);
  auto model=g;model.B=1e15;
  I wanted=inf,wantedTrue=inf;auto p=A;
  long long valid=0;
  do{
   ++original;
   int knot=-1,nextWord=0;bool matches=true;
   vector<int>gap(n+1,-1);
   for(int j=0;j<n;){
    int x=p[j];
    if(who[x]<0){gap[x]=nextWord;++j;continue;}
    if(who[x]!=nextWord||pos[x]!=0){matches=false;break;}
    auto &w=W[nextWord];if(j+int(w.size())>n||!equal(w.begin(),w.end(),p.begin()+j)){matches=false;break;}
    j+=w.size();++nextWord;
   }
   if(!matches||nextWord!=k)continue;
   auto q=ownedprobe::full(model,p);
   if(q.reason)continue;
   assert(F.ok);I c=F.constant;
   for(int x:F.ext){assert(gap[x]>=0);c+=F.price[x][gap[x]];}
   assert(c<=q.c);if(F.exactFee)assert(c==q.c);
   wantedTrue=min(wantedTrue,q.c);
   if(c<=g.B)wanted=min(wanted,c);
   ++valid;
  }while(next_permutation(p.begin(),p.end()));
  realShapes+=valid;
  if(!F.ok){assert(!valid);continue;}
  auto d=F.bounds;if(!F.normalize(d)){assert(!valid);continue;}
  I relax=inf;std::vector<int>vol(k+1),v(n+1,-1);
  auto ge=[&](auto&self,int j,I c)->void{
   if(j==F.m){
    int t=0;for(int j=0;j<k;++j){t+=vol[j];if(t<d.L[j]||t>d.R[j])return;}
    ++abstract;relax=min(relax,c);return;
   }
   int x=F.ext[j];for(int t=d.gL[x];t<=d.gR[x];++t)if(!d.off[x].test(t)){
    ++vol[t];self(self,j+1,c+F.price[x][t]);--vol[t];
   }
  };
  ge(ge,0,F.constant);
  auto z=F.solveFlow(F.bounds,[]{return false;});assert(z.complete&&z.ok==(relax!=inf));
  if(z.ok)assert(z.fee==relax);
  auto q=F.solve(100000,[]{return false;});assert(q.complete&&q.ok==(wanted!=inf));
  if(q.ok){assert(q.fee==wanted);auto v=ownedprobe::full(model,q.plan.word);assert(!v.reason&&v.c>=q.fee);
   if(F.exactFee){assert(q.fee==wantedTrue);++exact;}++opt;
  }
  branches+=q.nodes;phase+=q.branchD;sparse+=q.branchDate;cuts+=q.branchHall;aug+=q.augment;
 }
 cout<<"3900 original calendars "<<original<<" literal permutations "<<realShapes<<" true word placements, "
  <<abstract<<" abstract slot volumes, "<<opt<<" exact physically admissible incident scores ("<<exact<<" true fee optima)\n"
  <<branches<<" labelled scopes "<<phase<<" original-DAG role rearrangements "<<sparse
  <<" actual date-capacity changes "<<cuts<<" roster/slot Hall debts "<<aug<<" exact prefix-volume flow augmentations\n";
}
