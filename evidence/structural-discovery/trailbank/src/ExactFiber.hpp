#pragma once
#include "TrailFiber.hpp"
namespace tb {
using I=__int128_t;
inline std::string decimal(I a){if(a==0)return "0";bool neg=a<0;if(neg)a=-a;std::string s;while(a){s.push_back(char('0'+a%10));a/=10;}if(neg)s.push_back('-');std::reverse(s.begin(),s.end());return s;}
struct IR {bool terminal=false,exhausted=false;I h=0,sw=0,rw=0,cw=0;vector<int>w;Meter z;uint64_t states=0,trans=0;};
// Exact integer linear tangent for integer quality alpha and dyadic or other small rational
// budget multiplier mu=Nmu/Dmu. S and R are milli-integers. Strict hard C is checked only at end.
// For minFee set feeOnly: h=−(Cmin−C0), reconstructing an actual min-cost word.
inline IR exact(const Fiber&f,i64 alpha,int Nmu=0,int Dmu=1,bool feeOnly=false,double deadline=1e90){
 IR res;if(!f.valid)return res;if(alpha<=0||alpha>110000000||Nmu<0||Nmu>1000000||Dmu<=0||Dmu>1000000)throw std::invalid_argument("certificate scale");
 const Graph&d=f.d;res.sw=feeOnly?0:I(500000)*d.B*Dmu;res.rw=feeOnly?0:I(alpha)*d.B*Dmu;res.cw=feeOnly?1:I(alpha)*500000*(Dmu+Nmu);
 auto edge=[&](int x,int y){auto&q=d.arc(x,y);return res.sw*q.s-res.rw*q.r;};auto ex=[&](I a){return a==-(I(1)<<125);};
 int n=d.n,H=f.h,M=f.m,K=f.K,S=K+1;const I null=-(I(1)<<125);
 vector<i64>o(H);vector<int>l(H);for(int s=1;s<H;s++){int x=__builtin_ctz((unsigned)s)+1,t=s&(s-1);o[s]=o[t]+f.a[x].o;l[s]=l[t]+f.a[x].sz;}
 size_t layer=(size_t)H*S;vector<I>v[2]={vector<I>(layer,null),vector<I>(layer,null)};v[0][0]=0;
 vector<unsigned char>pa((size_t)(M+1)*layer,255);
 for(int j=0;j<=M;j++){
  if(cpu()>=deadline){res.exhausted=true;return res;}auto &cur=v[j&1],&nxt=v[(j^1)&1];if(j<M)std::fill(nxt.begin(),nxt.end(),null);
  for(int s=0;s<H;s++){int pos=j+l[s]+1; i64 op=f.Oo[j]+o[s];unsigned allow=0;I aw[10]{};for(unsigned m=~s&(H-1);m;m&=m-1){
   int k=__builtin_ctz(m)+1;auto&q=f.a[k];if(q.pre>j||(q.mask&~(unsigned)s)||q.l>pos||q.h<pos)continue;allow|=1u<<(k-1);
   aw[k]=res.sw*q.g-res.rw*q.r-res.cw*(q.ci+op*q.p);}
   int x=j<M?f.b[j+1]:0;bool can=x&&!(f.need[j+1]&~s)&&d.j[x].l<=pos&&pos<=d.j[x].r;I c=can?-res.cw*(op*d.j[x].p):0;
   size_t base=(size_t)s*S;
   for(int last=0;last<S;last++){I z=cur[base+last];if(z==null)continue;++res.states;int u=last?f.a[last].last:f.b[j];
    if(can){I h=z+c+edge(u,x);if(h>nxt[base]){nxt[base]=h;pa[(j+1)*layer+base]=last;}++res.trans;}
    for(unsigned m=allow;m;m&=m-1){int k=__builtin_ctz(m)+1,s2=s|(1<<(k-1));size_t q=(size_t)s2*S+k;I h=z+aw[k]+edge(u,f.a[k].first);if(h>cur[q]){cur[q]=h;pa[j*layer+q]=last;}++res.trans;}}}
  if(j==M){size_t base=(size_t)(H-1)*S;int k=std::max_element(cur.begin()+base,cur.begin()+base+S)-(cur.begin()+base);if(cur[base+k]==null)break;
   res.terminal=true;res.h=cur[base+k];int s=H-1,jj=M;vector<vector<int>>chunks;
   while(s||jj){unsigned char prev=pa[(size_t)jj*layer+(size_t)s*S+k];if(prev==255)throw std::logic_error("IR pointer");
    if(k){chunks.push_back(f.a[k].w);s^=1<<(k-1);}else chunks.push_back({f.b[jj--]});k=prev;}
   res.w={0};for(auto it=chunks.rbegin();it!=chunks.rend();++it)res.w.insert(res.w.end(),it->begin(),it->end());res.z=d.assess(res.w);
   if(res.h!=res.sw*(res.z.g-d.Q)-res.rw*res.z.r-res.cw*(res.z.c-d.C0))throw std::logic_error("certificate reconstruction");
  }}
 return res;
}
struct Cert {bool reachable=false,budgetImpossible=false,budgetUnknown=false,noGain=false,optimal=false,expired=false;int passes=0;I margin=0;double gap=1e99;Meter best;vector<int>w;};
inline Cert certify(const Fiber&f,const Meter&old,int cap=5,double deadline=1e90){
 Cert c;auto pass=[&](i64 a,int n,int d,bool fee){++c.passes;return exact(f,std::max<i64>(a,1),n,d,fee,deadline);};
 if(!old.legal||old.g<=0||!f.valid)return c;auto z=pass(old.g,0,1,false);if(z.exhausted){c.expired=true;return c;}if(!(c.reachable=z.terminal))return c;
 const Graph&g=f.d; c.margin=z.h-(z.sw*(old.g-g.Q)-z.rw*old.r-z.cw*(old.c-g.C0));c.noGain=c.margin<=0;
 long double ub=1e99L;
 auto book=[&](const IR&o,i64 a,int N,int D){if(!o.terminal)return;
  long double U=std::log((long double)a)-1+(long double)g.Q/a+(long double)o.h/((long double)o.sw*a)-(1+(long double)N/D)*(long double)g.C0/g.B+(long double)N/D;
  ub=std::min(ub,U);
  if(o.z.legal&&(!c.best.legal||o.z.val>c.best.val)){c.best=o.z;c.w=o.w;}
  if(o.z.legal&&o.z.g==a&&(N==0||o.z.c==g.B))c.optimal=true;};
 book(z,old.g,0,1);if(!z.z.legal&&c.passes<cap){auto mc=pass(old.g,0,1,true);if(mc.exhausted){c.expired=true;return c;}if(!mc.terminal||mc.z.c>g.B){c.budgetImpossible=true;c.noGain=true;return c;}
  if(mc.z.legal)c.best=mc.z,c.w=mc.w;}
 if(c.best.legal&&c.passes<cap&&!c.optimal){i64 a=std::max<i64>(c.best.g,1);auto re=pass(a,0,1,false);if(re.exhausted){c.expired=true;return c;}book(re,a,0,1);}
 // Test increasing rational cost prices only when unconstrained tangent wants an infeasible path.
 if(!z.z.legal&&!c.optimal)for(int N:{1,8,64}){if(c.passes>=cap)break;i64 a=std::max<i64>(c.best.legal?c.best.g:old.g,1);auto re=pass(a,N,16,false);if(re.exhausted){c.expired=true;break;}book(re,a,N,16);}
 if(c.best.legal)c.gap=std::max(0.,double(ub-c.best.val));c.budgetUnknown=!c.budgetImpossible&&!c.best.legal;return c;
}
}
