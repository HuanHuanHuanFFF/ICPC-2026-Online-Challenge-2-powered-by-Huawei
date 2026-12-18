#pragma once
#include "GuardedWordSweep.hpp"
#include "DensityAtoms.hpp"
namespace orient {
struct ScoreShadow{
 bool certificate=false,possible=true,exhausted=false;
 i64 cap=0;
 tb::I upper=0,incumbent=0,den=0;
 uint64_t states=0;
 int guarded=0,bins=0;
};
inline tb::I floordiv(tb::I a,tb::I b){
 if(b<=0)throw std::invalid_argument("integer score tangent denominator");
 tb::I q=a/b;return q-(a%b<0);
}
inline ScoreShadow scoreShadow(const GuardChart&domain,const Meter&inc,int keep,double stop){
 ScoreShadow Z;Z.guarded=keep;Z.cap=domain.d.B;
 if(!inc.legal||inc.g<1||keep<0||keep>domain.K)return Z;
 auto Q=domain.solve(inc.g,0,1,false,stop,true);
 Z.states=Q.states;
 if(Q.why){Z.exhausted=true;return Z;}
 using I=tb::I;
 Z.certificate=true;Z.upper=-(I(1)<<122);
 for(int k=keep;k<=Q.guards;k++)if(Q.bin[k].terminal){++Z.bins;Z.upper=std::max(Z.upper,Q.bin[k].h);}
 if(!Z.bins){Z.possible=false;return Z;}
 Z.incumbent=I(500000)*(inc.g-domain.d.Q)-I(inc.g)*inc.r;Z.den=I(500000)*inc.g;
 I num=Z.den*inc.c+I(domain.d.B)*(Z.upper-Z.incumbent)-1;
 I bound=floordiv(num,Z.den);
 if(bound<LLONG_MIN){Z.cap=LLONG_MIN;Z.possible=false;}
 else if(bound<Z.cap)Z.cap=i64(bound);
 if(Z.cap<domain.d.C0)Z.possible=false;
 return Z;
}
constexpr const char*scoreShadowAttribution="necessary terminal improvement, not all feasible words and not continuation exhaustion";
}
