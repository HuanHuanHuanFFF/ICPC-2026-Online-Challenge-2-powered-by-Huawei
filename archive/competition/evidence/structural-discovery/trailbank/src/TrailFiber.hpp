#pragma once
#include "tb_graph.hpp"
namespace tb {
struct Atom{vector<int>w;int first=0,last=0,l=1,h=0; unsigned mask=0;int pre=0,sz=0; i64 o=0,p=0,ci=0;int g=0,r=0;};
struct FiberStats{uint64_t states=0,proposals=0;bool deadline=false,valid_domain=true,terminal=false,feasible_out=false;double optimum=neg;};
struct FiberResult {vector<int>word;Meter met;FiberStats st;};
inline double cpu(){return double(std::clock())/CLOCKS_PER_SEC;}
struct Fiber{
 const Graph&d;const Root&root;vector<Atom>a;vector<int> b,who,off,fix,need;
 bool valid=true;int h=0,m=0; vector<i64>Oo,Po;int K;
 Fiber(const Graph&D,const Root&R,vector<vector<int>> slots):d(D),root(R),K(slots.size()){
  int n=d.n;who.assign(n+1,0);off.assign(n+1,-1);fix.assign(n+1,0);a.resize(K+1);b.push_back(0);
  if(K<1||K>8){valid=false;return;}
  for(int t=1;t<=K;t++){Atom&q=a[t];q.w=std::move(slots[t-1]);q.h=n;q.sz=q.w.size();
   if(q.sz<1){valid=false;return;}q.first=q.w.front();q.last=q.w.back();
   for(int z=0,prev=0;z<q.sz;z++){const int x=q.w[z];if(x<1||x>n||who[x]){valid=false;return;}who[x]=t;off[x]=z;q.l=std::max(q.l,d.j[x].l-z);q.h=std::min(q.h,d.j[x].r-z);q.ci+=q.o*d.j[x].p;q.o+=d.j[x].o;q.p+=d.j[x].p;
    q.g+=d.arc(prev,x).s;q.r+=d.arc(prev,x).r;prev=x;}
   if(q.h<q.l){valid=false;return;}}
  for(int i=1;i<=n;i++){int x=root.w[i];if(!who[x]){fix[x]=b.size();b.push_back(x);}}
  m=b.size()-1;h=(1<<K);need.assign(m+1,0);Oo.assign(m+1,0);Po.assign(m+1,0);
  for(int j=1;j<=m;j++){int x=b[j];Oo[j]=Oo[j-1]+d.j[x].o;Po[j]=Po[j-1]+d.j[x].p;}
  for(int x=1;x<=n;x++)for(int z:d.j[x].pre){int tx=who[x],tz=who[z];
   if(!tx){if(tz)need[fix[x]]|=1<<(tz-1);else if(fix[z]>=fix[x])valid=false;}
   else if(tx==tz){if(off[z]>=off[x])valid=false;}
   else if(tz)a[tx].mask|=1<<(tz-1);else a[tx].pre=std::max(a[tx].pre,fix[z]);}
 }
 // For fixed weights and without the final hard budget, returns a linear-tangent maximizing
 // complete schedule in the domain, if uncapped. The nonlinear checked incumbent is separate.
 FiberResult solve(double alpha,double feeweight,double deadline=1e99)const{
  FiberResult res;if(!valid){res.st.valid_domain=false;return res;}const int n=d.n,H=h,M=m,S=K+1;auto&stat=res.st;
  vector<i64>O(H);vector<int>L(H),lastset(H);
  for(int s=1;s<H;s++){int v=__builtin_ctz((unsigned)s)+1,p=s&(s-1);O[s]=O[p]+a[v].o;L[s]=L[p]+a[v].sz;}
  size_t layer=(size_t)H*S;vector<double>val[2]={vector<double>(layer,neg),vector<double>(layer,neg)};
  vector<unsigned char>pa((size_t)(M+1)*layer,255);val[0][0]=0;
  auto eg=[&](int u,int v){const auto&e=d.arc(u,v);return e.s-.000002*alpha*e.r;};
  for(int j=0;j<=M;j++){if(cpu()>deadline){stat.deadline=true;return res;}
   auto&cur=val[j&1];auto&nxt=val[(j^1)&1];if(j<M)std::fill(nxt.begin(),nxt.end(),neg);
   for(int s=0;s<H;s++){int pos=j+L[s]+1; i64 orio=Oo[j]+O[s];int v=~s&(H-1);unsigned allowed=0;
    while(v){int bit=v&-v;v-=bit;int k=__builtin_ctz((unsigned)bit)+1;const auto&t=a[k];if((t.mask&~(unsigned)s)||t.pre>j||pos<t.l||pos>t.h)continue;allowed|=bit;}
    int nx=j<M?b[j+1]:0;bool canB=nx&&!(need[j+1]&~s)&&d.j[nx].l<=pos&&pos<=d.j[nx].r;
    size_t base=(size_t)s*S;
    double costB=canB?-(alpha/d.B*feeweight)*(orio*d.j[nx].p):0.;
    double wa[10]={};for(unsigned v2=allowed;v2;v2&=v2-1){int t=__builtin_ctz(v2)+1;auto&q=a[t];wa[t]=q.g-.000002*alpha*q.r-(alpha/d.B*feeweight)*(q.ci+orio*q.p);}
    for(int last=0;last<S;last++){double old=cur[base+last];if(old<neg/2)continue;++stat.states;int u=last?a[last].last:b[j];
     if(canB){double z=old+eg(u,nx)+costB;if(z>nxt[base]){nxt[base]=z;pa[(j+1)*layer+base]=last;}++stat.proposals;}
     for(unsigned v2=allowed;v2;v2&=v2-1){int t=__builtin_ctz(v2)+1,s2=s|(1<<(t-1));size_t id=(size_t)s2*S+t;double z=old+eg(u,a[t].first)+wa[t];if(z>cur[id]){cur[id]=z;pa[j*layer+id]=last;}++stat.proposals;}
    }}
   if(j==M){size_t base=(size_t)(H-1)*S;int last=-1;for(int k=0;k<=K;k++)if(cur[base+k]>stat.optimum){stat.optimum=cur[base+k];last=k;}
    if(last<0||stat.optimum<neg/2)break;stat.terminal=true;int jc=M,s=H-1;vector<vector<int>> chunks;
    while(jc||s){size_t idx=jc*layer+(size_t)s*S+last;int prev=pa[idx];if(prev==255)throw std::logic_error("missing pointer");
     if(last){chunks.push_back(a[last].w);s^=1<<(last-1);}else{if(!jc)throw std::logic_error("bad fixed");chunks.push_back({b[jc--]});}last=prev;}
    res.word={0};for(auto it=chunks.rbegin();it!=chunks.rend();++it)res.word.insert(res.word.end(),it->begin(),it->end());
    res.met=d.assess(res.word);stat.feasible_out=res.met.legal;}}
  return res;
 }
};
}
