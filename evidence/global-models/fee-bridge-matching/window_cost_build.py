from pathlib import Path
import hashlib,json,sys
here=Path(__file__).resolve().parent;src=Path(sys.argv[1]).read_bytes();assert hashlib.sha256(src).hexdigest()=='4369083e601347c580df73e42ed4941310d8cb178702ff9295328e2a0ad72d63';s=src.decode();a='static bool pcReplayActive=false;';assert s.count(a)==1
s=s.replace(a,r'''static long long cfCostT1=100000;
static clock_t cfCostStart,cfCostFinish;static bool cfCostSet=false,cfCostDone=false;
static inline void cfCostTick(long long t){
 if(t==100000&&!cfCostSet){cfCostStart=clock();cfCostSet=true;}
 if(t==cfCostT1&&!cfCostDone){cfCostFinish=clock();cfCostDone=true;}
}
''' +a)
a='if(pcReplayActive&&aC>=pcReplayLimit)return;++aC;';assert s.count(a)==2
s=s.replace(a,'if(pcReplayActive&&aC>=pcReplayLimit)return;if(pcReplayActive&&(aC==100000||aC==cfCostT1))cfCostTick(aC);++aC;')
a='int main(int argc,char**argv){';assert s.count(a)==1
s=s.replace(a,a+'''cfCostT1=100000+atoll(getenv("CF_COST_EXTRA"));atexit([](){if(cfCostSet&&cfCostDone)fprintf(stderr,"MICROCOST ticks=%lld cps=%lld\\n",(long long)(cfCostFinish-cfCostStart),(long long)CLOCKS_PER_SEC);});''')
Path(sys.argv[2]).write_text(s)
cy=(here/'cyclic3.cpp').read_text();a='Cycles m(f,p,w);m.run();m.dump();return 0;';assert cy.count(a)==1
cy=cy.replace(a,'''clock_t t0=clock();Cycles m(f,p,w);m.run();m.dump();clock_t t1=clock();fprintf(stderr,"MICROCOST ticks=%lld cps=%lld\\n",(long long)(t1-t0),(long long)CLOCKS_PER_SEC);return 0;''')
Path(sys.argv[3]).write_text(cy)
print(json.dumps(dict(native_source_sha256=hashlib.sha256(src).hexdigest(),cost_native_sha256=hashlib.sha256(s.encode()).hexdigest(),cycle_sha256=hashlib.sha256((here/'cyclic3.cpp').read_bytes()).hexdigest(),cost_cycle_sha256=hashlib.sha256(cy.encode()).hexdigest())))
