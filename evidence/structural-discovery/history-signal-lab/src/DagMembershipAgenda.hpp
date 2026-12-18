#pragma once
#include "DagDensity.hpp"
namespace density {
struct SetWordOpt {
 vector<int>w;
 int lo=1,hi=0,g=0,r=0;
};
struct SetSol {
 vector<int>word;
 tb::Meter real;
 bool globalBest=false;
 int groups=0,options=0,reason=0;
 uint64_t labels=0,tests=0;
};
inline bool localFeeInvariant(const Graph&d,const DagAtom&a){
 int head=0,positive=0;bool equal=true;
 for(int x:a.members){
  if(d.j[x].o){head=x;++positive;}
  equal&=I(a.P)*d.j[x].o==I(a.O)*d.j[x].p;
 }
 if(equal)return true;
 if(positive!=1)return false;
 for(int x:a.members)if(x!=head&&!d.anc[x][head])return false;
 return true;
}
inline vector<SetWordOpt> memberOptions(const Graph&d,const DagAtom&a,double end){
 int k=a.members.size();
 vector<SetWordOpt>A;vector<bool>here(d.n+1);
 for(int x:a.members)here[x]=true;
 vector<int>firsts,lasts;
 for(int x:a.members){
  bool f=true,l=true;
  for(int y:d.j[x].pre)f&=!here[y];
  for(int y:d.j[x].suc)l&=!here[y];
  if(f)firsts.push_back(x);
  if(l)lasts.push_back(x);
 }
 const double scale=.000002*(d.Q+59000LL*(d.n-1));
 auto weight=[&](int x,int y){auto e=d.arc(x,y);return e.s-scale*e.r;};
 auto first=[&](int x){double p=-1e10;for(int y=1;y<=d.n;y++)if(!here[y])p=std::max(p,weight(y,x));return p;};
 auto last=[&](int x){double p=-1e10;for(int y=1;y<=d.n;y++)if(!here[y])p=std::max(p,weight(x,y));return p;};
 std::sort(firsts.begin(),firsts.end(),[&](int x,int y){return std::pair{first(x),-x}>std::pair{first(y),-y};});
 std::sort(lasts.begin(),lasts.end(),[&](int x,int y){return std::pair{last(x),-x}>std::pair{last(y),-y};});
 if(firsts.size()>4)firsts.resize(4);if(lasts.size()>6)lasts.resize(6);
 firsts.insert(firsts.begin(),0);lasts.insert(lasts.begin(),0);
 std::set<vector<int>>seen;
 auto offer=[&](int f,int tail,int time){
  if(double(std::clock())/CLOCKS_PER_SEC>=end||(k>1&&f&&f==tail))return;
  vector<int>pre(d.n+1,-1),until(k),begin(k),due(d.n+1),w;
  if(time)for(int x:a.members){
   if(d.j[x].l>time+k-1||d.j[x].r<time)return;
   int s=std::min(k-1,d.j[x].r-time);due[x]=s;++until[s];
  }
  for(int x:a.members){pre[x]=0;for(int y:d.j[x].pre)pre[x]+=here[y];}
  int prev=0;
  for(int j=0;j<k;j++){
   int deadline=k-1;
   if(time){
    int already=0;for(int m=j;m<k;m++){
     already+=until[m];if(already>m-j+1)return;
     if(already==m-j+1){deadline=m;break;}
    }
   }
   double value=-1e100;int next=0;
   for(int x:a.members)if(!pre[x]){
    if(!j&&f&&x!=f)continue;
    if(tail&&(j+1==k?x!=tail:x==tail))continue;
    if(time&&(d.j[x].l>time+j||due[x]>deadline))continue;
    double p=weight(prev,x);if(!prev)p=0;
    if(p>value||(p==value&&x<next)){value=p;next=x;}
   }
   if(!next)return;
   if(time)--until[due[next]];
   pre[next]=-1;for(int y:d.j[next].suc)if(here[y])--pre[y];
   w.push_back(next);prev=next;
  }
  if(!seen.insert(w).second)return;
  SetWordOpt x;x.w=std::move(w);x.hi=d.n-k+1;
  prev=0;
  for(int t=0;t<k;t++){
   int y=x.w[t];x.lo=std::max(x.lo,d.j[y].l-t);x.hi=std::min(x.hi,d.j[y].r-t);auto e=d.arc(prev,y);x.g+=e.s;x.r+=e.r;prev=y;
  }
  if(x.lo>x.hi)return;
  for(auto&b:A)if(b.w.front()==x.w.front()&&b.w.back()==x.w.back()&&b.lo<=x.lo&&x.hi<=b.hi&&b.g>=x.g&&b.r<=x.r)return;
  std::erase_if(A,[&](auto&b){return b.w.front()==x.w.front()&&b.w.back()==x.w.back()&&x.lo<=b.lo&&b.hi<=x.hi&&x.g>=b.g&&x.r<=b.r;});
  A.push_back(std::move(x));
 };
 for(int x:firsts)for(int y:lasts)offer(x,y,0);
 if(A.empty()){
  int l=1,r=d.n-k+1;
  for(int x:a.members){l=std::max(l,d.j[x].l-k+1);r=std::min(r,d.j[x].r);}
  for(int j=0;j<=std::min(18,r-l);j++)offer(0,0,l+(r-l)*j/std::max(1,std::min(18,r-l)));
 }
 return A;
}
inline SetSol setAgenda(const DagAtoms&C,const DagAtomProof&P,double stop=1e90,int maxBlocks=15,int cap=180000){
 const auto&d=C.d;SetSol Z;
 const int K=C.words.size();Z.groups=K;
 if(P.impossible||P.exhausted||C.exhausted||K>maxBlocks||K>15||K<1){Z.reason=1;return Z;}
 std::set<vector<int>> whole;
 for(auto group:P.contiguous){std::sort(group.begin(),group.end());whole.insert(std::move(group));}
 for(auto&a:C.words){
  if(a.members.size()>1){auto q=a.members;std::sort(q.begin(),q.end());if(!whole.contains(q)){Z.reason=2;return Z;}}
  if(!localFeeInvariant(d,a)){Z.reason=3;return Z;}
 }
 if(P.base/density::scale!=P.lower/density::scale){Z.reason=4;return Z;}
 const auto rawMinimum=i64(P.base/density::scale);
 if(rawMinimum>d.B)throw std::logic_error("fee invariant member decoder closed original impossible graph");
 const int full=(1<<K)-1;
 struct Group{int pre=0,lo=INT_MAX,hi=0;vector<int> options;};
 struct Option{int group;SetWordOpt word;};
 vector<Group>A(K);vector<Option>options;
 for(int i=0;i<K;i++){
  const auto&a=C.words[i];auto&b=A[i];
  for(int x:a.members)for(int y:d.j[x].pre)if(C.owner[y]!=i)b.pre|=1<<C.owner[y];
  for(int j=0;j<K;j++)if(i!=j){
   const auto&w=C.words[j];I swap=I(a.O)*w.P-I(w.O)*a.P;
   if(swap>0){
    if(swap<=d.B-rawMinimum){Z.reason=4;return Z;}b.pre|=1<<j;
   }
  }
  auto Q=memberOptions(d,a,stop);if(Q.empty()){Z.reason=5;return Z;}
  for(auto&w:Q){
   b.lo=std::min(b.lo,w.lo);b.hi=std::max(b.hi,w.hi);b.options.push_back(options.size());options.push_back({i,std::move(w)});
  }
 }
 Z.options=options.size();
 vector<int>len(1<<K);for(int j=1;j<=full;j++){int r=std::countr_zero((unsigned)j);len[j]=len[j^(1<<r)]+C.words[r].members.size();}
 struct Label{int q,parent,g,r;};
 vector<Label>store{{-1,-1,0,0}};vector<vector<int>>rows(1<<K);rows[0]={0};
 int processed=0;
 for(int mask=0;mask<=full;mask++)if(!rows[mask].empty()){
  if(((++processed)&31)==1&&double(std::clock())/CLOCKS_PER_SEC>=stop){Z.reason=6;return Z;}
  const int start=1+len[mask];const auto&prev=rows[mask];
  for(int rem=full^mask;rem;rem&=rem-1){
   int k=std::countr_zero((unsigned)rem);auto&q=A[k];if(q.pre&~mask||start<q.lo||q.hi<start)continue;
   auto&r=rows[mask|(1<<k)];
   for(auto option:q.options){
    auto&a=options[option].word;if(start<a.lo||a.hi<start)continue;
    int x=a.w.front(),tail=a.w.back();
    for(int p:prev){
     ++Z.tests;auto v=store[p];int predecessor=v.q<0?0:options[v.q].word.w.back();auto c=d.arc(predecessor,x);
     int G=v.g+a.g+c.s,R=v.r+a.r+c.r;
     if(std::any_of(r.begin(),r.end(),[&](int j){auto&b=store[j];return options[b.q].word.w.back()==tail&&b.g>=G&&b.r<=R;}))continue;
     std::erase_if(r,[&](int j){auto&b=store[j];return options[b.q].word.w.back()==tail&&G>=b.g&&R<=b.r;});
     if((int)store.size()>=cap||(Z.tests%512==0&&double(std::clock())/CLOCKS_PER_SEC>=stop)){Z.reason=6;return Z;}
     r.push_back(store.size());store.push_back({option,p,G,R});
    }
   }
  }
 }
 Z.labels=store.size();if(rows[full].empty()){Z.reason=7;return Z;}
 for(int j:rows[full]){
  auto&v=store[j];double s=(v.g+d.Q>0?std::log(double(v.g+d.Q)):-1e10)-.000002*v.r-double(rawMinimum)/d.B;
  if(Z.real.legal&&s<=Z.real.val)continue;
  vector<int>w(d.n+1);int p=d.n;
  for(int i=j;i;i=store[i].parent){auto&u=options[store[i].q].word.w;for(auto x=u.rbegin();x!=u.rend();++x)w[p--]=*x;}
  auto M=d.assess(w);if(p||!M.legal||M.c!=rawMinimum||M.g!=v.g+d.Q||M.r!=v.r)throw std::logic_error("former atom placement is not physical");
  Z.real=M;Z.word=std::move(w);
 }
 Z.globalBest=Z.real.r==0&&Z.real.g==d.Q+100000*(d.n-1);
 return Z;
}
}
