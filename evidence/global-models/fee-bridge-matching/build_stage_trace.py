from pathlib import Path
import hashlib,json,sys
p=Path(sys.argv[1]);dst=Path(sys.argv[2]);s=p.read_text();expected='4369083e601347c580df73e42ed4941310d8cb178702ff9295328e2a0ad72d63';assert hashlib.sha256(p.read_bytes()).hexdigest()==expected
a='static bool pcReplayActive=false;';assert s.count(a)==1;s=s.replace(a,'static void feeStageObserve(long long);'+a)
a='if(pcReplayActive&&aC>=pcReplayLimit)return;++aC;';assert s.count(a)==2;s=s.replace(a,'if(pcReplayActive&&aC>=pcReplayLimit)return;if(pcReplayActive&&(aC==25000LL||aC==100000LL||aC==500000LL||aC==1500000LL))feeStageObserve(aC);++aC;')
a='int main(int argc,char**argv){';assert s.count(a)==1;s=s.replace(a,'''static void feeStageObserve(long long t){static long long last=-1;if(last==t)return;last=t;char a[64],b[64];snprintf(a,sizeof(a),"k%llda",t);snprintf(b,sizeof(b),"k%llds",t);contact::dump(a,ah);contact::dump(b,bq::dz(ah));}
'''+a)
dst.write_text(s);print(json.dumps({'source_sha256':expected,'observer_source_sha256':hashlib.sha256(s.encode()).hexdigest(),'checkpoints':[25000,100000,500000,1500000],'total':3000000}))
