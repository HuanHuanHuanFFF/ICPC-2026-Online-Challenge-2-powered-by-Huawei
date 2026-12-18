"""Compute both donor rankings from one generated pool. Keep equal-work controls."""
from pathlib import Path
import re
p=Path('src')
s=(p/'PrefixSalvage-live.cpp').read_text()
needle='namespace SignatureIdeal {\nusing Bset'
assert s.count(needle)==1
s=s.replace(needle,r'''namespace PrefixSalvage {bool recover(Plan&,const Plan&,const Plan&,int,double);}
namespace SignatureIdeal {
using Bset''')
needle='double epoch,delta;'
assert s.count(needle)==1
s=s.replace(needle,r'''double epoch,delta,projectedGain,positive;
int poolSize,projected,changedChoice,geometryDiff,candidateWins,baselineWins,loopSaved;
struct Donor{Plan plan,patch;int slot,k;double raw,best;};
Plan rawBest,mappedRaw,mappedBest;int rawCut,bestCut,rawClass,bestClass;''')
old=''' const double start=cpu();++gates;
 vector<int>P;'''
assert s.count(old)==1
s=s.replace(old,r''' const double start=cpu(),last=end;++gates;
 end=max(start+.008,end-.026);
 vector<int>P;''')
old=''' int used[N]={};int evaluated=0;double incumbent=-1e90;'''
assert s.count(old)==1
s=s.replace(old,''' int used[N]={};int evaluated=0;vector<Donor> shelf;''')
old='''       ++geometric;double z=w.value();
       if(z>incumbent){incumbent=z;out=w;cut=p;width=opt.num;}
    }
 }
 returned+=cut>0;epoch+=cpu()-start;return cut>0;'''
assert s.count(old)==1
s=s.replace(old,r'''       ++geometric;double z=w.value();
       shelf.push_back({w,w,p,opt.num,z,z});
    }
 }
 if(shelf.empty()){epoch+=cpu()-start;return false;}
 poolSize+=shelf.size();
 stable_sort(shelf.begin(),shelf.end(),[](const auto&x,const auto&y){return x.raw>y.raw;});
 size_t chosen=0;
 for(size_t j=0;j<shelf.size()&&cpu()+.0013<last;++j){
    auto&x=shelf[j];
    Plan other;++projected;
    if(PrefixSalvage::recover(other,a,x.plan,x.slot,min(last,cpu()+.0042))
       &&other.value()>x.raw+1.e-13)x.patch=other,x.best=other.value();
    if(x.best>shelf[chosen].best+1.e-13)chosen=j;
 }
 auto&base=shelf.front();
 auto&alt=shelf[chosen];
 rawBest=base.plan;mappedRaw=base.patch;mappedBest=alt.patch;
 rawCut=base.slot;bestCut=alt.slot;rawClass=base.k;bestClass=alt.k;
 changedChoice+=chosen!=0;
 const double diff=alt.best-base.best;
 projectedGain+=max(0.,diff);loopSaved+=base.best>base.raw+1.e-13;
 geometryDiff+=members(alt.patch,base.slot)!=members(base.patch,base.slot);
 candidateWins+=alt.best>a.value()+1.e-13;baselineWins+=base.best>a.value()+1.e-13;
 positive=max(positive,diff);
#if defined RELAY_RAW_ONLY
 cut=base.slot;width=base.k;out=base.plan;
#elif defined RELAY_RAW_RANK
 cut=base.slot;width=base.k;out=base.patch;
#else
 cut=alt.slot;width=alt.k;out=alt.patch;
#endif
 returned+=cut>0;epoch+=cpu()-start;return cut>0;''')
needle=''' Plan middle;const double shift=cpu();bool bridge=PrefixSalvage::recover(middle,ordinary,seed,cut,min(finish-.026,shift+.006));
#ifdef SALVAGE_HOLD
 (void)bridge;
#else
 if(bridge&&middle.value()>seed.value()+1.e-13)seed=middle;
#endif
'''
assert s.count(needle)==1
s=s.replace(needle,'')
needle='#ifdef TRACE_CWEIR'
assert s.count(needle)==1
s=s.replace(needle,r'''#ifdef TRACE_CWEIR
fprintf(stderr,"RELAYPOOL size %d paid %d changed %d geom %d improvedRaw %d matchedWins %d chosenWins %d avgPotential %.8f maxPotential %.8f\n",SignatureIdeal::poolSize,SignatureIdeal::projected,SignatureIdeal::changedChoice,SignatureIdeal::geometryDiff,SignatureIdeal::loopSaved,SignatureIdeal::baselineWins,SignatureIdeal::candidateWins,SignatureIdeal::projectedGain,SignatureIdeal::positive);''')
(p/'RelayChoice-live.cpp').write_text(s)
t,c=re.subn(r'^#ifdef TRACE_CWEIR\n.*?^#endif\n','',s,flags=re.M|re.S);assert c==1
(p/'RelayChoice-clean.cpp').write_text(t)
u=s.split('int main(){',1)[0]+r'''
int main(){read();Plan a[3],out;
for(auto&u:a){for(int i=1;i<=n;++i)u.a[i]=Input::read();u.assess();}
int fixed=Input::read(), p=0,k=0;
bool ok=SignatureIdeal::draw(out,p,k,a[0],a[1],a[2],cpu()+.17,fixed);
for(const auto*u:{&SignatureIdeal::rawBest,&SignatureIdeal::mappedRaw,&SignatureIdeal::mappedBest}){
   const auto& q=ok?*u:a[0];for(int i=1;i<=n;++i)printf("%d%c",q.a[i]," \n"[i==n]);
}
fprintf(stderr,"RELAYWORD %d %d %d %d %d %d %d %d %d\n",ok,SignatureIdeal::poolSize,SignatureIdeal::projected,
        SignatureIdeal::changedChoice,SignatureIdeal::geometryDiff,SignatureIdeal::rawCut,SignatureIdeal::bestCut,
        SignatureIdeal::baselineWins,SignatureIdeal::candidateWins);
}
'''
(p/'RelayChoice-replay.cpp').write_text(u)
