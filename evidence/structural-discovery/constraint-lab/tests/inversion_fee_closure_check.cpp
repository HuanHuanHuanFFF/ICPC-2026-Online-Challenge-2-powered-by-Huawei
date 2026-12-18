#ifdef NDEBUG
#undef NDEBUG
#endif
#include "../src/InversionFeeClosure.hpp"
#include <cassert>
#include <iostream>
#include <random>
using namespace cutprice;
int main(){
 {
  Graph d(3);d.B=1e15;d.C0=12;d.O={0,5,3,1};d.P={0,1,1,1};d.arcs={{1,3}};
  std::vector<int>p{1,2,3},q{2,1,3},r{1,3,2};
  L c=assess(d,p).C;d.B=c;L trial=c-3;
  InversionFeeClosure X(d);InversionFeeClosure::Option o;o.audit=true;
  auto a=X.solve(p,p,{q,r},{},o);o.mode=1;auto b=X.solve(p,p,{q,r},{},o);
  assert(a.complete&&!a.impossible&&a.retained==1&&b.retained==0&&a.cheap==c-4&&a.lower==c-2&&b.lower==c-4&&a.lower>trial);
  std::cout<<"two individually cheap guide rents "<<c-2<<", falsely sum to "<<c-4
   <<"; hard literal 1 before 3 gives gauge closure "<<a.lower<<" tighter trial ceiling "<<trial<<'\n';
 }
 {
  Graph d(3);d.B=1e15;d.C0=12;d.O={0,5,0,3};d.P={0,1,1,1};d.arcs={{1,2}};
  std::vector<int>p{1,2,3},q{3,1,2};d.B=assess(d,p).C;
  InversionFeeClosure X(d);InversionFeeClosure::Option o;
  std::vector<InversionFeeClosure::Literal>r{{1,3,true}};
  auto a=X.solve(p,p,{q},r,o);assert(a.complete&&!a.impossible&&a.lower==d.B+1);
  std::cout<<"the negative request 3 before 1 must also pay 3 before 2; true minimum "<<a.lower<<" target B "<<d.B<<'\n';
 }
 {
  // S3 standard poset yields two optional triangles connected
  // by a matching. A temporal 2-color gauge cannot orient all
  // constraints, while split literals keep the whole binary set.
  Graph d(6);d.B=1e15;d.C0=1;d.O={0,7,8,9,1,2,3};d.P={0,1,1,1,1,1,1};
  std::vector<int>p{1,2,3,4,5,6};std::vector<std::vector<int>>Q;
  for(int i=1;i<=3;i++){
   std::vector<int>q;
   for(int j=1;j<=3;j++)if(j!=i){d.arcs.emplace_back(j,i+3);q.push_back(j);}
   q.push_back(i+3);q.push_back(i);
   for(int j=1;j<=3;j++)if(j!=i)q.push_back(j+3);
   Q.push_back(q);
  }
  d.B=assess(d,p).C;InversionFeeClosure X(d);InversionFeeClosure::Option o;o.audit=true;
  auto a=X.solve(p,p,Q,{},o);o.mode=4;auto b=X.solve(p,p,Q,{},o);
  assert(a.complete&&a.dropped>=1&&b.complete&&b.retained==b.binary&&b.lower>=a.lower);
  std::cout<<"S3 opposite-sign constraints cannot all fit one gauge: dropped "<<a.dropped
   <<" split-literal retained "<<b.retained<<" half bits "<<b.ambiguous<<" signed bounds "<<a.lower<<" -> "<<b.lower<<'\n';
 }
 std::mt19937_64 gen(3428110371875415067ull);auto r=[&](int x){return int(gen()%x);};
 L graphs=0,words=0,exact=0,closed=0,gauge=0,increase=0,excluded=0,proofs=0,parts=0,signDrop=0,impossible=0,noModel=0,halfProof=0,halfAmb=0,halfGain=0;
 for(int k=0;k<1700;k++){
  int n=4+r(4);Graph d(n);d.C0=23;d.B=1e14;
  std::vector<int>p(n);std::iota(p.begin(),p.end(),1);std::shuffle(p.begin(),p.end(),gen);
  std::vector<std::vector<int>>G(2+r(4),p);
  for(auto&w:G)if(k%2)std::shuffle(w.begin(),w.end(),gen);else{
   int j=1+r(n);for(int i=0;i<j;i++){int x=r(n-1);std::swap(w[x],w[x+1]);}
  }
  auto rank=[&](auto&w){std::vector<int>a(n+1);for(int i=0;i<n;i++)a[w[i]]=i;return a;};
  auto P=rank(p);
  std::vector<std::vector<int>>Q;for(auto&w:G)Q.push_back(rank(w));
  for(int i=0;i<n;i++){
   int x=p[i];d.O[x]=r(2000);d.P[x]=1+r(900);d.lo[x]=d.hi[x]=i;
   for(auto&q:Q){d.lo[x]=std::min(d.lo[x],q[x]);d.hi[x]=std::max(d.hi[x],q[x]);}
   if(r(2))d.lo[x]=0,d.hi[x]=n-1;
   for(int j=i+1;j<n;j++)if(r(3)==0){
    int y=p[j];bool yes=true;for(auto&a:Q)if(a[x]>a[y])yes=false;if(yes)d.arcs.emplace_back(x,y);
   }
  }
  d.B=assess(d,p).C+r(110000);
  auto cur=k%2?p:G[r(G.size())];auto s=rank(cur);
  std::vector<InversionFeeClosure::Literal>req;
  if(r(2)){int a=r(n-1),b=a+1+r(n-a-1);req.push_back({p[a],p[b],bool(r(2))});}
  InversionFeeClosure X(d);InversionFeeClosure::Option o;o.audit=true;
  auto a=X.solve(p,cur,G,req,o);o.mode=1;auto b=X.solve(p,cur,G,req,o);o.mode=4;auto h=X.solve(p,cur,G,req,o);
  assert(a.complete&&!a.stopped&&!a.capped&&a.lower>=a.reach&&a.reach>=a.cheap);
  assert(h.complete&&h.retained==h.binary&&(h.impossible||h.lower>=a.lower));
  if(a.impossible)assert(h.impossible);
  halfAmb+=h.ambiguous;halfGain+=h.lower>a.lower;
  if(!a.impossible&&!b.impossible)gauge+=a.lower>b.lower;
  signDrop+=a.dropped;impossible+=a.impossible;
  L best=1e15;
  std::vector<int>q(n);std::iota(q.begin(),q.end(),1);
  do{
   auto e=assess(d,q);if(e.badw||e.bade)continue;
   auto v=rank(q);bool open=true;
   for(auto l:req)open&=(v[l.x]>v[l.y])==l.reverse;
   for(int i=0;i<n;i++)for(int j=i+1;j<n;j++){
    int x=p[i],y=p[j];
    if(s[x]>s[y]&&v[x]<v[y])open=false;
    if(v[x]>v[y]){
     bool yes=false;for(auto&w:Q)if(w[x]>w[y])yes=true;
     if(!yes)open=false;
    }
   }
   if(!open)continue;
   ++words;assert(!a.impossible&&!b.impossible&&!h.impossible&&a.lower<=e.C&&b.lower<=e.C&&h.lower<=e.C);best=std::min(best,e.C);
   for(auto t:a.kept){
    auto x=a.pair[t.x],y=a.pair[t.y];
    assert(!((v[x.x]>v[x.y])==t.a&&(v[y.x]>v[y.y])==t.b));
   }
  }while(std::next_permutation(q.begin(),q.end()));
  if(a.lower>d.B||a.impossible){++excluded;assert(best>d.B);}
  if(a.lower==best)++exact;
  if(a.lower>a.cheap)++increase;
  if(a.reach>a.cheap)++closed;
  if(!a.impossible&&a.pair.size()<=18){
   L minimum=1e15;int m=a.pair.size();auto curE=assess(d,cur);
   for(unsigned t=0;t<(1u<<m);t++){
    bool ok=true;
    for(auto v:a.kept)if((t>>v.x&1)==v.a&&(t>>v.y&1)==v.b){ok=false;break;}
    if(!ok)continue;
    for(auto u:req){
     for(int i=0;i<m;i++)if(a.pair[i].x==u.x&&a.pair[i].y==u.y)if(bool(t>>i&1)!=u.reverse)ok=false;
    }
    if(!ok)continue;
    L y=curE.C;
    for(int i=0;i<m;i++)if(t>>i&1)y+=a.pair[i].dc;
    minimum=std::min(minimum,y);
   }
   assert(minimum==a.lower);++proofs;
   if(a.cut.size()==a.pair.size()&&best<1e15){
    std::vector<int8_t>Q0(n*n,-1);
    for(int i=0;i<m;i++){auto z=a.pair[i];Q0[P[z.x]*n+P[z.y]]=a.cut[i];}
    for(int i=0;i<n;i++)for(int j=i+1;j<n;j++)if(Q0[i*n+j]<0)Q0[i*n+j]=s[p[i]]>s[p[j]];
    bool valid=true;for(int i=0;i<n;i++)for(int j=i+1;j<n;j++)for(int k=j+1;k<n;k++){
     auto x=Q0[i*n+j],y=Q0[j*n+k],z=Q0[i*n+k];if(x==y&&z!=x)valid=false;
    }
    noModel+=!valid;
   }
  }
  if(!h.impossible&&h.pair.size()<=10){
   int m=h.pair.size();std::vector<int>w(m);L best2=std::numeric_limits<L>::max()/4;
   auto find=[&](auto&self,int i,L C)->void{
    if(i<m){
     for(int j=0;j<3;j++){w[i]=j;self(self,i+1,C+j*h.pair[i].dc);}return;
    }
    auto val=[&](int x,int a){return a?w[x]:2-w[x];};
    for(auto c:h.kept)if(val(c.x,c.a)+val(c.y,c.b)>2)return;
    for(auto u:req)for(int i=0;i<m;i++)if(u.x==h.pair[i].x&&u.y==h.pair[i].y&&w[i]!=2*int(u.reverse))return;
    best2=std::min(best2,C);
   };
   find(find,0,2*assess(d,cur).C);assert(best2/2+(best2>0&&best2%2)==h.lower);++halfProof;
  }
  ++graphs;
 }
 std::cout<<"local signed closure "<<graphs<<" true original words "<<words<<" higher than independent sign floor "<<increase
  <<" transitive gains "<<closed<<" complement vs implication stronger "<<gauge<<" exact actual "<<exact
  <<" original B negative "<<excluded<<" hard cone impossible "<<impossible<<" retained relaxed binary minimum audits "<<proofs
  <<" best assignment not transitive "<<noModel<<" dropped odd-incompatible "<<signDrop
  <<" full-literal LP exact half-integer brute "<<halfProof<<" ambiguous "<<halfAmb<<" stronger ceil floors "<<halfGain<<'\n';
}
