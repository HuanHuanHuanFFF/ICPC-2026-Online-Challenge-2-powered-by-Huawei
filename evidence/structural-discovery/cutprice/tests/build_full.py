"""Exports single translation unit from explicitly staged owned baseline, without altering it."""
import hashlib
from pathlib import Path
b=Path(__file__).resolve().parents[1];ref=b.parent/'src/BaseOwned.cpp';raw=ref.read_bytes()
assert hashlib.sha256(raw).hexdigest()=='a4c7e191fc4acca0450b63cccebbfcef67fa69a8b4b0ec7528caacc7bcac8fd3'
src=raw.decode();inc=(b/'src/CutPrice.hpp').read_text().replace('#pragma once','')+'\n'+(b/'src/ConflictSeeds.hpp').read_text().replace('#pragma once','').replace('#include "CutPrice.hpp"','')
src=inc+'\n'+src
needle='void chained(double end){if(cpu()>=end)return;cur=best;reset();initW();Learn::init();';assert src.count(needle)==1
src=src.replace(needle,(b/'src/Bridge.inc').read_text()+'\n'+needle+'''
 int cpArm=1;double cpFire=.17,cpReserve=0;bool cpFired=false;
#ifdef CP_RESEARCH
 if(const char*v=std::getenv("CP_ARM"))cpArm=std::atoi(v);
#endif
''')
needle='double progress=(now-start)/(end-start);static bool weave=false;';assert src.count(needle)==1
src=src.replace(needle,'''double progress=(now-start)/(end-start);
 if(cpArm>=1&&!cpFired&&progress>=cpFire&&n>=7&&end-now>.60){
   cpFired=true;Plan cpQ,from=best;CutPriceBridge::Outcome log;
   bool won=CutPriceBridge::run(cpQ,from,std::min(end-.38,now+.120),log);
   if(won){cur=cpArm==1?cpQ:from;retain();reset();for(int jj=0;jj<=n;jj++)oldW[cur.a[jj]]=W[cur.a[jj]][cur.a[jj+1]];cpReserve=cpu()+.25;}
#ifdef CP_RESEARCH
   unsigned long long hh=1,hq=1;for(int jj=1;jj<=n;jj++){hh=(hh^from.a[jj])*1099511628211ULL;if(won)hq=(hq^cpQ.a[jj])*1099511628211ULL;}
   std::fprintf(stderr,"CPHOOK %.8f %d %d %d %d %lld %.8f %.12g %.12g %llu %llu\\n",now,cpArm,log.attempted,log.valid,log.secondary,log.nodes,log.t,log.rootV,log.altV,hh,hq);
#endif
   now=cpu();if(now>=end)return;progress=(now-start)/(end-start);
 }
 static bool weave=false;''')
needle='if((ctrl&8)&&cur.value()<bestVal-24.*T/price)';assert src.count(needle)==1;src=src.replace(needle,'if((ctrl&8)&&now>=cpReserve&&cur.value()<bestVal-24.*T/price)')
# Optional fixed-seed read is harness-only. Default behavior and public CF I/O unchanged.
needle='int main(){read();';assert src.count(needle)==1;src=src.replace(needle,'''int main(){
#ifdef CP_RESEARCH
 if(const char*v=std::getenv("CP_RNG"))seed=std::strtoull(v,nullptr,10);
#endif
 read();''')
out=b/'runs/CutPriceFull.cpp';out.write_text(src);print(out.name,len(src.encode()),hashlib.sha256(src.encode()).hexdigest())
